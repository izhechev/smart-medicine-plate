/**
 * @file dht22.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief The sensor object for a DHT22.
 * @version 0.1 2022-06-01 Inital porting from the example code.
 * @date 2022-06-01
 *
 * @copyright Copyright (c) 2022
 *
 */

// System includes
#include <stdint.h>
#include <driver/gpio.h>
#include <rom/ets_sys.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor.h"
#include "base/sensor_base/sensor_message.h"
#include "sensors/dht22.h"

// Struct
typedef struct dht_measurement_result
{
    double temperature;
    double humidity;
} dht_measurement_result_t;

// Private functions
void read_dht_task(void *parameter);
error_code_t read_dht(gpio_num_t pin, dht_measurement_result_t *result);

/**
 * @brief get next state of the gpio pin.
 *
 * @details
 * I don't like this logic. It needs some interrupt blocking / priority
 * to ensure it runs in realtime.
 */
static int get_signal_level(int usTimeOut, bool state, gpio_num_t pin);
static error_code_t wakeup_dht22(gpio_num_t gpio_pin);
static error_code_t read_data_dht22(gpio_num_t gpio_pin, uint8_t *data);

// Globals
static const char *TAG = "DHT22";

// Public functions
extern error_code_t sensor_dht22_ctor(sensor_dht22_handle_t handle, sensor_instance_t instance, gpio_num_t pin)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_RETURN(sensor_ctor(&handle->super, instance));
    handle->super.vtable.do_fast = (sensor_do_fast_work_m)sensor_dht22_do_fast_work;
    handle->super.vtable.get_metrics = (sensor_get_supported_sensor_metrics_m)sensor_dht22_get_supported_sensor_metrics;
    handle->super.vtable.get_thresholds = NULL;
    handle->super.vtable.go_to_sleep = (sensor_go_to_sleep_m)sensor_dht22_go_to_sleep;
    handle->super.vtable.set_threshold = NULL;
    handle->super.vtable.start_slow = (sensor_start_slow_m)sensor_dht22_start_slow;
    handle->gpio_pin = pin;
    return ERROR_CODE_OK;
}

extern void sensor_dht22_dtor(sensor_dht22_handle_t handle)
{
    if (IS_VALID_HANDLE(handle))
    {
        sensor_dtor((sensor_handle_t)handle);
    }
}

// Virtual functions implementations

extern error_code_t sensor_dht22_do_fast_work(sensor_dht22_handle_t sensor, QueueHandle_t queue)
{
    return ERROR_CODE_OK;
}

extern error_code_t sensor_dht22_get_supported_sensor_metrics(sensor_dht22_handle_t sensor, sensor_metric_t *metrics)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    ERROR_CODE_CHECK_NOT_NULL(metrics, ERROR_CODE_INVALID_ARG);
    *metrics = SENSOR_METRIC_TEMPERATURE | SENSOR_METRIC_HUMIDITY;
    return ERROR_CODE_OK;
}

extern error_code_t sensor_dht22_start_slow(sensor_dht22_handle_t sensor, QueueHandle_t queue)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    ERROR_CODE_CHECK_VALID_FREERTOS_HANDLE(queue);
    sensor->slow_queue = queue;
    sensor->task_handle = xTaskCreateStatic(
        read_dht_task,
        "Read DHT22",
        SENSOR_DHT22_TASK_STACK_SIZE,
        (void *)sensor,
        tskIDLE_PRIORITY,
        sensor->stack,
        &sensor->task);
    return ERROR_CODE_OK;
}

extern error_code_t sensor_dht22_go_to_sleep(sensor_dht22_handle_t sensor)
{
    return ERROR_CODE_OK;
}

// Private functions

int get_signal_level(int usTimeOut, bool state, gpio_num_t pin)
{

    int uSec = 0;
    while (gpio_get_level(pin) == state)
    {
        if (uSec > usTimeOut)
            return -1;

        ++uSec;
        ets_delay_us(1); // uSec delay
    }

    return uSec;
}

/*----------------------------------------------------------------------------
;
;	read DHT22 sensor
copy/paste from AM2302/DHT22 Docu:
DATA: Hum = 16 bits, Temp = 16 Bits, check-sum = 8 Bits
Example: MCU has received 40 bits data from AM2302 as
0000 0010 1000 1100 0000 0001 0101 1111 1110 1110
16 bits RH data + 16 bits T data + check sum
1) we convert 16 bits RH data from binary system to decimal system, 0000 0010 1000 1100 → 652
Binary system Decimal system: RH=652/10=65.2%RH
2) we convert 16 bits T data from binary system to decimal system, 0000 0001 0101 1111 → 351
Binary system Decimal system: T=351/10=35.1°C
When highest bit of temperature is 1, it means the temperature is below 0 degree Celsius.
Example: 1000 0000 0110 0101, T= minus 10.1°C: 16 bits T data
3) Check Sum=0000 0010+1000 1100+0000 0001+0101 1111=1110 1110 Check-sum=the last 8 bits of Sum=11101110
Signal & Timings:
The interval of whole process must be beyond 2 seconds.
To request data from DHT:
1) Sent low pulse for > 1~10 ms (MILI SEC)
2) Sent high pulse for > 20~40 us (Micros).
3) When DHT detects the start signal, it will pull low the bus 80us as response signal,
   then the DHT pulls up 80us for preparation to send data.
4) When DHT is sending data to MCU, every bit's transmission begin with low-voltage-level that last 50us,
   the following high-voltage-level signal's length decide the bit is "1" or "0".
    0: 26~28 us
    1: 70 us
;----------------------------------------------------------------------------*/

#define MAXdhtData 5 // to complete 40 = 5*8 Bits

void read_dht_task(void *parameter)
{
    sensor_dht22_handle_t handle = (sensor_dht22_handle_t)parameter;
    dht_measurement_result_t result = {0};
    error_code_t res = read_dht(handle->gpio_pin, &result);
    if (res != ERROR_CODE_OK)
    {
        ESP_LOGI(TAG, "Failed on DHT read. RC: %i.", (int)res);
        vTaskDelete(handle->task_handle); // Delete current task.
        vTaskDelay(portMAX_DELAY);
        while (1)
        {
        }
    }
    sensor_message_t msg = {0};
    msg.origin = (sensor_handle_t)handle;

    msg.type = SENSOR_MESSAGE_TYPE_VALUE;
    msg.value.metric = SENSOR_METRIC_TEMPERATURE;
    msg.value.value.decimal.decimalPrecision = 2;
    msg.value.value.decimal.value = result.temperature;

    xQueueSend(handle->slow_queue, &msg, pdMS_TO_TICKS(100));

    msg.value.metric = SENSOR_METRIC_HUMIDITY;
    msg.value.value.decimal.value = result.humidity;
    xQueueSend(handle->slow_queue, &msg, pdMS_TO_TICKS(100));

    msg.type = SENSOR_MESSAGE_TYPE_DONE;
    msg.value = (sensor_message_value_t){0};
    xQueueSend(handle->slow_queue, &msg, pdMS_TO_TICKS(100));

    ESP_LOGI(TAG, "Done");
    vTaskDelete(handle->task_handle); // Delete current task.
    vTaskDelay(portMAX_DELAY);
    while (1)
    {
    }
}

error_code_t read_dht(gpio_num_t pin, dht_measurement_result_t *result)
{
    uint8_t dhtData[MAXdhtData] = {0};

    // == Send start signal to DHT sensor ===========

    error_code_t rc = wakeup_dht22(pin);
    ERROR_CODE_CHECK_RETURN_LOG_E(rc, TAG, "Failed to wakeup DHT22. RC: %i.", (int)rc);

    rc = read_data_dht22(pin, dhtData);
    ERROR_CODE_CHECK_RETURN_LOG_E(rc, TAG, "Failed to read data from DHT22. RC: %i.", (int)rc);

    // == get humidity from Data[0] and Data[1] ==========================

    double humidity = 0.0;
    humidity = dhtData[0];
    humidity *= 0x100; // >> 8
    humidity += dhtData[1];
    humidity /= 10; // get the decimal

    // == get temp from Data[2] and Data[3]

    double temperature = 0.0;
    temperature = dhtData[2] & 0x7F;
    temperature *= 0x100; // >> 8
    temperature += dhtData[3];
    temperature /= 10;

    if (dhtData[2] & 0x80) // negative temp, brrr it's freezing
        temperature *= -1;

    // == verify if checksum is ok ===========================================
    // Checksum is the sum of Data 8 bits masked out 0xFF

    if (dhtData[4] != ((dhtData[0] + dhtData[1] + dhtData[2] + dhtData[3]) & 0xFF))
    {
        // Checksum failure
        ESP_LOGE(TAG, "Checksum failure for DHT22 data.");
        return ERROR_CODE_CHECKSUM_FAILURE;
    }
    result->humidity = humidity;
    result->temperature = temperature;
    return ERROR_CODE_OK;
}

static error_code_t read_data_dht22(gpio_num_t gpio_pin, uint8_t *data)
{
    uint8_t byteInx = 0;
    uint8_t bitInx = 7;
    // == Read the 40 data bits ================
    for (int k = 0; k < 40; k++)
    {
        // -- starts new data transmission with >50us low signal
        int uSec = get_signal_level(56, 0, gpio_pin);
        if (uSec < 0)
            return ERROR_CODE_INTERNAL_FAILURE;
        // -- check to see if after >70us rx data is a 0 or a 1
        uSec = get_signal_level(75, 1, gpio_pin);
        if (uSec < 0)
            return ERROR_CODE_INTERNAL_FAILURE;

        // add the current read to the output data
        // since all dhtData array where set to 0 at the start,
        // only look for "1" (>28us us)

        if (uSec > 40)
        {
            data[byteInx] |= (1 << bitInx);
        }

        // index to next byte

        if (bitInx == 0)
        {
            bitInx = 7;
            ++byteInx;
        }
        else
            bitInx--;
    }
    return ERROR_CODE_OK;
}

static error_code_t wakeup_dht22(gpio_num_t gpio_pin)
{
    gpio_set_direction(gpio_pin, GPIO_MODE_OUTPUT);

    // pull down for 3 ms for a smooth and nice wake up
    gpio_set_level(gpio_pin, 0);
    ets_delay_us(3000);

    // pull up for 25 us for a gentile asking for data
    gpio_set_level(gpio_pin, 1);
    ets_delay_us(25);

    gpio_set_direction(gpio_pin, GPIO_MODE_INPUT); // change to input mode

    // == DHT will keep the line low for 80 us and then high for 80us ====

    int uSec = get_signal_level(85, 0, gpio_pin);
    //	ESP_LOGI( TAG, "Response = %d", uSec );
    if (uSec < 0)
        return ERROR_CODE_INTERNAL_FAILURE;

    // -- 80us up ------------------------

    uSec = get_signal_level(85, 1, gpio_pin);
    //	ESP_LOGI( TAG, "Response = %d", uSec );
    if (uSec < 0)
        return ERROR_CODE_INTERNAL_FAILURE;
    return ERROR_CODE_OK;
}
