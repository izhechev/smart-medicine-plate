// System includes
#include <string.h>
#include "freertos/FreeRTOSConfig.h"
#include "freertos/FreeRTOS.h"
#include "esp_system.h"
#include "esp_event.h"
#include "esp_sleep.h"
#include "esp_log.h"
#include "nvs_flash.h"

#include "lwip/err.h"
#include "lwip/sys.h"

// User includes
#include "base/error_code.h"
#include "base/sensor_message.h"
#include "sensors/uv-sensor.h".
#include "sensors/dht22.h"
#include "sensors/mpu6050.h"
#include "sensors/battery.h"
#include "managers/static_sensor_manager.h"
#include "base/storage/sensor_value_packet.h"
#include "communication/wifi/wifi_connection.h"
#include "base/storage/datastorage.h"
#include "storage/flash_datastorage.h"
#include "communication/protocol_messenger.h"
#include "managers/deep_sleep_manager.h"
#include "communication/wifi/npt_time_provider.h"

// Defines
#define SENSOR_MESSAGE_QUEUE_LENGTH 20

// Private functions
static void initialise_all(void);
static void destruct_all(void);
static error_code_t initialise_sensors(void);
static error_code_t initialise_message_queue(void);
static void process_sensor_message(sensor_message_t message);
static esp_err_t error_code_to_esp_err(error_code_t err);
static error_code_t add_sensor_value_message_to_packet(sensor_message_t message);
static error_code_t print_sensor_value(sensor_instance_t instance, sensor_metric_t metric, sensor_value_t value);
static void load_as_much_from_storage_as_possible(datastorage_handle_t storage, messenger_handle_t messenger);

// Globals (Ugh)
struct
{
    static_sensor_manager_t static_manager; ///< The static sensor manager that can be used.
    sensor_manager_handle_t manager_handle; ///< Handle to manager that is being used.
    sensor_uv_light_t uv;                   ///< UV sensor 1
    sensor_dht22_t dht;                     ///< DHT22
    sensor_acceleration_t mpu;              ///< mpu6050
    sensor_battery_t bat;                     ///< Battery sensor
} sensor;

struct
{
    uint8_t workspace[SENSOR_MESSAGE_QUEUE_LENGTH * sizeof(sensor_message_t)];
    StaticQueue_t queue;
    QueueHandle_t handle;
} message_queue;

struct
{
    sensor_value_packet_t new_packet;
    flash_datastorage_t storage;
} long_term_storage;

struct
{
    wifi_connection_t wifi_connection;
    ntp_time_provider_t time_provider;
    protocol_messenger_t messenger;
} communication;

deepsleep_manager_t sleepmanager = {0};

static const char *TAG = "Smart Medicine";

void app_main()
{
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    //suppress boot message
    esp_deep_sleep_disable_rom_logging();
    ESP_LOGI(TAG, "[APP] IDF version: %s", esp_get_idf_version());

    initialise_all();
    MAPPED_ESP_ERROR_CHECK(wifi_connection_start_connect_to_network(&communication.wifi_connection));
    MAPPED_ESP_ERROR_CHECK(sensor_manager_start_slow_vcall(sensor.manager_handle, message_queue.handle));
    MAPPED_ESP_ERROR_CHECK(sensor_manager_do_fast_vcall(sensor.manager_handle, message_queue.handle));

    bool done = false;
    while (done == false)
    {
        sensor_message_t msg = {0};
        BaseType_t result = xQueueReceive(message_queue.handle, &msg, pdMS_TO_TICKS(10));
        if (result == pdTRUE)
        {
            process_sensor_message(msg);
        }
        else
        {
            // Only sleep a bit when there were no messages received to.
            // also allow other tasks to do some processing.
            // If we sleep to long we might fill up the queue too much
            // And if we sleep while we are receiving messages then we might
            // get too much backlog.
            vTaskDelay(pdMS_TO_TICKS(10));
        }
        bool new_done = false;
        if (sensor_manager_all_done_vcall(sensor.manager_handle, &new_done) == ERROR_CODE_OK)
        {
            done = new_done;
        }
    }
    ESP_LOGI(TAG, "Received all messages. Done gathering sensor data.");

    uint8_t count = 0;
    MAPPED_ESP_ERROR_CHECK(sensor_value_packet_get_datapoint_count(&long_term_storage.new_packet, &count));
    for (uint8_t i = 0; i < count; i++)
    {
        sensor_instance_t instance = 0;
        sensor_metric_t metric = (sensor_metric_t)0;
        sensor_value_t value = {0};
        MAPPED_ESP_ERROR_CHECK(sensor_value_packet_get_datapoint(&long_term_storage.new_packet, i, &instance, &metric, &value));
        print_sensor_value(instance, metric, value);

    }

    MAPPED_ESP_ERROR_CHECK(wifi_connection_wait_until_connect_finished(&communication.wifi_connection));

    connection_state_t connection_state;
    MAPPED_ESP_ERROR_CHECK(connection_get_connection_state_vcall((connection_handle_t)&communication.wifi_connection, &connection_state));
    if (connection_state != CONNECTION_STATE_CONNECTED)
    {
        ESP_LOGE(TAG, "Failed to connect to the backend. Connection state was: %u.", (int)connection_state);
        ESP_ERROR_CHECK(ESP_FAIL);
    }

    time_stamp_t current_time = 0;
    MAPPED_ESP_ERROR_CHECK(ntp_time_provider_get_time(&communication.time_provider, &current_time));
    MAPPED_ESP_ERROR_CHECK(sensor_value_packet_set_time(&long_term_storage.new_packet, current_time));

    error_code_t rc = protocol_messenger_send_message(&communication.messenger, &long_term_storage.new_packet);
    if (ERROR_CODE_IS_NOT_GOOD(rc))
    {
        MAPPED_ESP_ERROR_CHECK(datastorage_save_packet_vcall((datastorage_handle_t) &long_term_storage.storage, &long_term_storage.new_packet));
    }
    load_as_much_from_storage_as_possible((datastorage_handle_t)&long_term_storage.storage, (messenger_handle_t)&communication.messenger);
    
    destruct_all();

    ESP_LOGI(TAG, "Cycle completed. Going to sleep.");
    sleep_manager_go_to_sleep_vcall((sleep_manager_handle_t)&sleepmanager);

    // Post data?
    while (1)
    {
        vTaskDelay(portMAX_DELAY);
    }
}

static void initialise_all(void)
{
    MAPPED_ESP_ERROR_CHECK(wifi_connection_ctor(&communication.wifi_connection));
    MAPPED_ESP_ERROR_CHECK(deepsleep_manager_ctor(&sleepmanager, 10000));

    MAPPED_ESP_ERROR_CHECK(flash_datastorage_ctor(&long_term_storage.storage, "helloworld.txt"));
    MAPPED_ESP_ERROR_CHECK(protocol_messenger_ctor(&communication.messenger, (connection_handle_t)&communication.wifi_connection, "1234"));
    MAPPED_ESP_ERROR_CHECK(ntp_time_provider_ctor(&communication.time_provider));
    MAPPED_ESP_ERROR_CHECK(initialise_sensors());
    MAPPED_ESP_ERROR_CHECK(initialise_message_queue());
}

static void destruct_all(void)
{
    
    sensor_battery_dtor(&sensor.bat);
    sensor_acceleration_dtor(&sensor.mpu);
    sensor_dht22_dtor(&sensor.dht);
    sensor_uv_light_dtor(&sensor.uv);
    static_sensor_manager_dtor(&sensor.static_manager);

    ntp_time_provider_dtor(&communication.time_provider);
    protocol_messenger_dtor(&communication.messenger);
    flash_datastorage_dtor(&long_term_storage.storage);
    wifi_connection_dtor(&communication.wifi_connection);
}

static error_code_t initialise_sensors(void)
{
    // Create the manager and update the handle.
    ERROR_CODE_CHECK_RETURN_LOG_E(static_sensor_manager_ctor(&sensor.static_manager), TAG, "Failed to initialize collection manager.");
    sensor.manager_handle = (sensor_manager_handle_t) & (sensor.static_manager);

    // CTOR sensors
    ERROR_CODE_CHECK_RETURN_LOG_E(sensor_uv_light_ctor(&sensor.uv, NULL, NULL, 1, ADC_UNIT_1, ADC_CHANNEL_5, ADC2_CHANNEL_6), TAG, "Failed to init UV sensor.");
    //gpio_set_pull_mode(GPIO_NUM_18, GPIO_PULLUP_ONLY);
    ERROR_CODE_CHECK_RETURN_LOG_E(sensor_dht22_ctor(&sensor.dht, 2, GPIO_NUM_18), TAG, "Failed to init DHT22 sensor.");
    ERROR_CODE_CHECK_RETURN_LOG_E(sensor_acceleration_ctor(&sensor.mpu, 3, GPIO_NUM_22, GPIO_NUM_21, GPIO_NUM_26), TAG, "Failed to init acceleration sensor.");
    ERROR_CODE_CHECK_RETURN_LOG_E(sensor_battery_ctor(&sensor.bat, 4, ADC_UNIT_1, ADC_CHANNEL_4, GPIO_NUM_23), TAG, "Failed to init battery sensor.");

    // Add sensors to the manager
    ERROR_CODE_CHECK_RETURN_LOG_E(sensor_manager_add_sensor_vcall(sensor.manager_handle, (sensor_handle_t)&sensor.uv), TAG, "Failed add uv sensor to manager.");
    ERROR_CODE_CHECK_RETURN_LOG_E(sensor_manager_add_sensor_vcall(sensor.manager_handle, (sensor_handle_t)&sensor.dht), TAG, "Failed add DHT sensor to manager.");
    ERROR_CODE_CHECK_RETURN_LOG_E(sensor_manager_add_sensor_vcall(sensor.manager_handle, (sensor_handle_t)&sensor.mpu), TAG, "Failed add acceleration sensor to manager.");
    ERROR_CODE_CHECK_RETURN_LOG_E(sensor_manager_add_sensor_vcall(sensor.manager_handle, (sensor_handle_t)&sensor.bat), TAG, "Failed add battery sensor to manager.");
    return ERROR_CODE_OK;
}

static error_code_t initialise_message_queue(void)
{
    message_queue.handle =
        xQueueCreateStatic(
            SENSOR_MESSAGE_QUEUE_LENGTH,
            sizeof(sensor_message_t),
            message_queue.workspace,
            &message_queue.queue);
    ERROR_CODE_CHECK_VALID_FREERTOS_HANDLE(message_queue.handle);
    return ERROR_CODE_OK;
}

static void process_sensor_message(sensor_message_t message)
{
    if (message.type == SENSOR_MESSAGE_TYPE_DONE)
    {
        ESP_LOGI(TAG, "Got messages from: %p indicating it is done reading.", message.origin);
        error_code_t err = sensor_manager_mark_done_vcall(sensor.manager_handle, message.origin); // TODO figure out what to do with error?
        if (err != ERROR_CODE_OK)
        {
            ESP_LOGE(TAG, "Failed to mark sensor as done. Continuing as nothing happened, ignoring the error.");
        }
    }
    else
    {
        sensor_instance_t instance = 0;
        error_code_t err = sensor_get_instance(message.origin, &instance);
        if (err != ERROR_CODE_OK)
        {
            ESP_LOGE(TAG, "Failed to retrieve sensor instance. Bailing on processing sensor message.");
            return;
        }

        ESP_LOGI(TAG, "Got message from: %p indicating a new measurement of type %i was found.", message.origin, (int)message.value.metric);
        err = print_sensor_value(instance, message.value.metric, message.value.value);
        if (err != ERROR_CODE_OK)
        {
            ESP_LOGE(TAG, "Failed to print sensor packet value. Ignoring this error to at least process it.");
        }
        err = add_sensor_value_message_to_packet(message);
        if (err != ERROR_CODE_OK)
        {
            ESP_LOGE(TAG, "Add message to sensor value packet. RC %i.", (int)err);
        }
    }
}

static error_code_t add_sensor_value_message_to_packet(sensor_message_t message)
{
    sensor_instance_t instance = 0;
    error_code_t rc = sensor_get_instance(message.origin, &instance);
    ERROR_CODE_CHECK_RETURN_LOG_E(rc, TAG, "Failed to get sensor instance. RC %i.", (int)rc);
    rc = sensor_value_packet_add_value(&long_term_storage.new_packet, instance, message.value.metric, message.value.value);
    ERROR_CODE_CHECK_RETURN_LOG_E(rc, TAG, "Failed to add sensor value to the value packet instance. RC %i.", (int)rc);
    return ERROR_CODE_OK;
}

static esp_err_t error_code_to_esp_err(error_code_t err)
{
    switch (err)
    {
    case ERROR_CODE_OK:
        return ESP_OK;
    case ERROR_CODE_INVALID_HANDLE:
        return ESP_ERR_INVALID_ARG;
    case ERROR_CODE_INVALID_ARG:
        return ESP_ERR_INVALID_ARG;
    case ERROR_CODE_INVALID_FUNCTION_CALL:
        return ESP_ERR_NOT_SUPPORTED;
    case ERROR_CODE_FAILED_TO_SEND_MESSAGE:
        return ESP_FAIL;
    case ERROR_CODE_INTERNAL_FAILURE:
        return ESP_FAIL;
    case ERROR_CODE_MEMORY_ALLOC_FAIL:
        return ESP_ERR_NO_MEM;
    case ERROR_CODE_OUT_OF_MEMORY:
        return ESP_ERR_NO_MEM;
    case ERROR_CODE_NOT_FOUND:
        return ESP_ERR_NOT_FOUND;
    default:
        return ESP_FAIL;
    }
}

static error_code_t print_sensor_value(sensor_instance_t instance, sensor_metric_t metric, sensor_value_t value)
{
    sensor_value_type_t type = SENSOR_VALUE_TYPE_INTEGER;
    error_code_t convert_success = sensor_metric_get_value_type(metric, &type);
    if (convert_success != ERROR_CODE_OK)
    {
        ESP_LOGE(TAG, "Failed to map sensor value metric %i (%s) into a sensor value type with RC %i.", (int)metric, sensor_metric_to_string(metric), (int)convert_success);
        return convert_success;
    }
    else
    {
        switch (type)
        {
        case SENSOR_VALUE_TYPE_DOUBLE:
            ESP_LOGI(TAG, "Value was %f (double) with %i precision for metric %u (%s), instance %u.", value.decimal.value, value.decimal.decimalPrecision, (int)metric, sensor_metric_to_string(metric), (int)instance);
            break;
        case SENSOR_VALUE_TYPE_DURATION:
            ESP_LOGI(TAG, "Value was %i (duration ms) for metric %u (%s), instance %u.", value.duration, (int)metric, sensor_metric_to_string(metric), (int)instance);
            break;
        case SENSOR_VALUE_TYPE_INTEGER:
            ESP_LOGI(TAG, "Value was %i (integer) for metric %u (%s), instance %u.", value.integer, (int)metric, sensor_metric_to_string(metric), (int)instance);
            break;
        case SENSOR_VALUE_TYPE_STRING:
            ESP_LOGI(TAG, "Value was %s (string) for metric %u (%s), instance %u.", value.string, (int)metric, sensor_metric_to_string(metric), (int)instance);
            break;
        case SENSOR_VALUE_TYPE_TIME:
            ESP_LOGI(TAG, "Value was %lli (time) for metric %u (%s), instance %u.", value.time, (int)metric, sensor_metric_to_string(metric), (int)instance);
            break;
        default:
            ESP_LOGI(TAG, "Sensor metric mapped to unkown value type.");
            break;
        }
        return ERROR_CODE_OK;
    }
}

static void load_as_much_from_storage_as_possible(datastorage_handle_t storage, messenger_handle_t messenger)
{
    if (IS_VALID_HANDLE(storage) == false || IS_VALID_HANDLE(messenger) == false)
    {
        return;
    }

    bool has_count = false;
    bool has_problem = false;
    do
    {
        has_problem = true;
        has_count = false;
        size_t count = 0;
        error_code_t rc = datastorage_get_stored_packet_count_vcall(storage, &count);
        if (ERROR_CODE_IS_NOT_GOOD(rc))
        {
            ESP_LOGI(TAG, "Failed to get datastorage count for backlog catchup. Bailing backlog catchup. RC: %i.", (int)rc);
            has_problem = false;
            break;
        }

        has_count = (count > 0);
        if (has_count)
        {
            ESP_LOGI(TAG, "Catching up on packet.");
            sensor_value_packet_t packet = {0};
            ERROR_CODE_CHECK_BREAK_LOG_E(sensor_value_packet_ctor(&packet), TAG, "Failed to get construct sensor value packet for datastorage catchup. RC: %i.", (int)rc);
            ERROR_CODE_CHECK_BREAK_LOG_E(datastorage_get_oldest_packet_vcall(storage, &packet), TAG, "Failed to get oldest packet whilst there should be one available. RC: %i.", (int)rc);
            ERROR_CODE_CHECK_BREAK_LOG_E(messenger_send_message_vcall(messenger, &packet), TAG, "Failed to send oldest pending message. Aborting catchup. RC: %i.", (int)rc);
            ERROR_CODE_CHECK_BREAK_LOG_E(datastorage_pop_oldest_packet_vcall(storage), TAG, "Failed to pop oldest pending message. Aborting catchup. RC: %i.", (int)rc);
            sensor_value_packet_dtor(&packet);
            ESP_LOGI(TAG, "Catching up ONE packet done.");
        }
        else
        {
            ESP_LOGI(TAG, "Nothing left to catch up from backlog.");
        }
        has_problem = false;
    } while (has_count && !has_problem);
}
