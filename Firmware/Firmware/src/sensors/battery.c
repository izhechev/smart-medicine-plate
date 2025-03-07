/**
 * @file battery-sensor.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief The sensor object API implementation declaration for the analog battery sensors.
 * @version 0.1 2022-06-15 Initial version
 * @date 2022-06-15
 *
 * @copyright Copyright (c) 2022
 *
 */
 // System includes
#include <stdint.h>
#include <esp_err.h>
#include <driver/adc.h>
#include <driver/gpio.h>
#include <freertos/FreeRTOSConfig.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/semphr.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor.h"
#include "base/sensor_base/sensor_message.h"
#include "sensors/battery.h"

// User defines
#define ADC_BIT_WIDTH ADC_WIDTH_BIT_12
#define ADC_ATTENUATION ADC_ATTEN_DB_11
#define ADC_OVERSAMPLE_COUNT 20

#define MEASURE_DELAY_TIME 3
#define MEASURE_INTERVAL 100
#define MEASURE_COUNT 4

// Private function declarations
static error_code_t raw_sample_adc(adc_unit_t unit, adc_channel_t channel, int *value);
static error_code_t oversample_adc(adc_unit_t unit, adc_channel_t channel, int *value);
static error_code_t take_measure(sensor_battery_handle_t handle, int *value);
static double map_to_voltage(sensor_battery_handle_t handle, int value);
static double map_voltage_to_percentage(double voltage);
static void send_done_message(sensor_battery_handle_t handle);
static error_code_t configure_gpio(gpio_num_t number);
void run_battery_task(void *args); // Can't mark static because we are giving it to FreeRTOS

// https://www.arduino.cc/reference/en/language/functions/math/map/
static double map(double x, double in_min, double in_max, double out_min, double out_max)
{
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

// Private globals
static const char *TAG = "BATTERY_SENS";

// Public functions.
extern error_code_t sensor_battery_ctor(sensor_battery_handle_t handle, sensor_instance_t instance, adc_unit_t adc_unit, adc_channel_t adc_channel, gpio_num_t enable_pin)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_RETURN(sensor_ctor((sensor_handle_t)handle, instance));
    handle->super.vtable.do_fast = (sensor_do_fast_work_m)sensor_battery_do_fast_work;
    handle->super.vtable.get_metrics = (sensor_get_supported_sensor_metrics_m)sensor_battery_get_supported_sensor_metrics;
    handle->super.vtable.go_to_sleep = (sensor_go_to_sleep_m)sensor_battery_go_to_sleep;
    handle->super.vtable.start_slow = (sensor_start_slow_m)sensor_battery_start_slow;
    esp_err_t gpio_reset_pin(gpio_num_t GPIO_NUM_23);                                   //REMOVE THIS WHEN A NEW BOARD IS MADE
    esp_err_t gpio_set_direction(gpio_num_t GPIO_NUM_23, gpio_mode_t GPIO_MODE_OUTPUT); // hard code for old board jumped pin 23 to 35
    esp_err_t gpio_intr_disable(gpio_num_t GPIO_NUM_23);
    esp_err_t gpio_pullup_dis(gpio_num_t GPIO_NUM_23);
    esp_err_t gpio_pulldown_dis(gpio_num_t GPIO_NUM_23);
    handle->enable_pin = enable_pin;
    handle->adc_channel = adc_channel;
    handle->adc_unit = adc_unit;
    if (adc_unit == ADC_UNIT_1)
    {
        if (adc1_config_width(ADC_BIT_WIDTH) != ESP_OK)
        {
            return ERROR_CODE_INTERNAL_FAILURE;
        }
        if (adc1_config_channel_atten(adc_channel, ADC_ATTENUATION) != ESP_OK)
        {
            return ERROR_CODE_INTERNAL_FAILURE;
        }
    }
    else if (adc_unit == ADC_UNIT_2)
    {
        if (adc2_config_channel_atten(adc_channel, ADC_ATTENUATION) != ESP_OK)
        {
            return ERROR_CODE_INTERNAL_FAILURE;
        }
    }
    else
    {
        return ERROR_CODE_INVALID_ARG;
    }
    ERROR_CODE_CHECK_RETURN(configure_gpio(handle->enable_pin));
    return ERROR_CODE_OK;
}

extern void sensor_battery_dtor(sensor_battery_handle_t handle)
{
    if (IS_VALID_HANDLE(handle))
    {
        sensor_dtor((sensor_handle_t)handle);
    }
}

// Virtual functions implementations
extern error_code_t sensor_battery_do_fast_work(sensor_battery_handle_t sensor, QueueHandle_t queue)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    ERROR_CODE_CHECK_VALID_FREERTOS_HANDLE(queue);
    return ERROR_CODE_OK;
}

extern error_code_t sensor_battery_get_supported_sensor_metrics(sensor_battery_handle_t sensor, sensor_metric_t *metrics)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    ERROR_CODE_CHECK_NOT_NULL(metrics, ERROR_CODE_INVALID_ARG);
    *metrics = SENSOR_METRIC_BATTERY_LEVEL | SENSOR_METRIC_BATTERY_LEVEL_ADC;
    return ERROR_CODE_OK;
}

extern error_code_t sensor_battery_start_slow(sensor_battery_handle_t sensor, QueueHandle_t queue)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    ERROR_CODE_CHECK_VALID_FREERTOS_HANDLE(queue);
    sensor->slow_queue = queue;
    sensor->task_handle = xTaskCreateStatic(
        run_battery_task,
        "Battery sensor",
        BATTERY_TASK_STACK_SIZE,
        (void *)sensor,
        tskIDLE_PRIORITY,
        sensor->stack_data,
        &sensor->task);
    return ERROR_CODE_OK;
}

extern error_code_t sensor_battery_go_to_sleep(sensor_battery_handle_t sensor)
{
    return ERROR_CODE_OK;
}

// Private functions
static error_code_t raw_sample_adc(adc_unit_t unit, adc_channel_t channel, int *value)
{
    ERROR_CODE_CHECK_NOT_NULL(value, ERROR_CODE_INVALID_ARG);
    if (unit == ADC_UNIT_1)
    {
        int read = adc1_get_raw(channel);
        if (read == -1)
        {
            return ERROR_CODE_INTERNAL_FAILURE;
        }
        *value = read;
        return ERROR_CODE_OK;
    }
    else if (unit == ADC_UNIT_2)
    {
        esp_err_t rc = adc2_get_raw(channel, ADC_BIT_WIDTH, value);
        if (rc != ESP_OK)
        {
            return ERROR_CODE_INTERNAL_FAILURE;
        }
        return ERROR_CODE_OK;
    }
    return ERROR_CODE_INVALID_ARG;
}

static error_code_t oversample_adc(adc_unit_t unit, adc_channel_t channel, int *value)
{
    ERROR_CODE_CHECK_NOT_NULL(value, ERROR_CODE_INVALID_ARG);
    int total = 0;
    for (int i = 0; i < ADC_OVERSAMPLE_COUNT; i++)
    {
        int single_value = 0;
        ERROR_CODE_CHECK_RETURN(raw_sample_adc(unit, channel, &single_value));
        total += single_value;
    }
    *value = (total / ADC_OVERSAMPLE_COUNT);
    return ERROR_CODE_OK;
}

void run_battery_task(void *args)
{
    sensor_battery_handle_t sensor = (sensor_battery_handle_t)args;
    vTaskDelay(pdMS_TO_TICKS(MEASURE_DELAY_TIME));

    int measurement = 0;
    error_code_t rc = take_measure(sensor, &measurement);
    if (ERROR_CODE_IS_NOT_GOOD(rc))
    {
        ESP_LOGE(TAG, "Failed to take measure of battery voltage. Sending done and aborting.");
        send_done_message(sensor);
        return;
    }

    sensor_message_t msg = {
        .type = SENSOR_MESSAGE_TYPE_VALUE,
        .origin = (sensor_handle_t)sensor
    };
    
    msg.value.metric = SENSOR_METRIC_BATTERY_LEVEL_ADC;
    msg.value.value.integer = measurement;
    xQueueSend(sensor->slow_queue, &msg, pdMS_TO_TICKS(100));

    double measurement_voltage = map_to_voltage(sensor, measurement);
    ESP_LOGI(TAG, "Mapped measurement of %u to voltage: %f.", measurement, measurement_voltage);
    double percentage = map_voltage_to_percentage(measurement_voltage);
    ESP_LOGI(TAG, "Mapped measurement of voltage: %f to percentage: %f.", measurement_voltage, percentage);

    msg.value.metric = SENSOR_METRIC_BATTERY_LEVEL;
    msg.value.value.decimal.decimalPrecision = 2; // It probably isn't too precise + we only have 12 bits of ADC
    msg.value.value.decimal.value = percentage;

    xQueueSend(sensor->slow_queue, &msg, pdMS_TO_TICKS(100));

    send_done_message(sensor);

    ESP_LOGI(TAG, "Done");
    vTaskDelete(sensor->task_handle); // Delete current task.
    vTaskDelay(portMAX_DELAY);
    while (1)
    {
    }
}

static error_code_t take_measure(sensor_battery_handle_t handle, int *value)
{
    long total = 0;
    for (int i = 0; i < MEASURE_COUNT; i++)
    {
        vTaskDelay(pdMS_TO_TICKS(MEASURE_INTERVAL));
        int value = 0;
        error_code_t rc = oversample_adc(handle->adc_unit, handle->adc_channel, &value);
        if (ERROR_CODE_IS_NOT_GOOD(rc))
        {
            ESP_LOGE(TAG, "Failed to sample ADC %i'th time. Exiting. RC: %u.", i, (int)rc);
            return rc;
        }
        total += value;
    }
    *value = (total / MEASURE_COUNT);
    return ERROR_CODE_OK;
}

static void send_done_message(sensor_battery_handle_t handle)
{
    sensor_message_t msg = {
        .type = SENSOR_MESSAGE_TYPE_DONE,
        .origin = (sensor_handle_t)handle };
    xQueueSend(handle->slow_queue, &msg, pdMS_TO_TICKS(100));
}

static double map_to_voltage(sensor_battery_handle_t handle, int value)
{
#if ADC_ATTENUATION != ADC_ATTEN_DB_11
#error "The mapping to voltage doesn't work anymore with the currently selected attenuation. Please fix this."
#endif
    return 2*(map(value, 0, 4095, 0, 3.300)+0.1); // this mapping actually transforms the input to the max of 2.1v measurement * devider // the +.1 is for the measured offset between esp measurement and physical measurement
                                                // maybe calibrate this better in the future
}

static double map_voltage_to_percentage(double voltage)
{
    // Educated guess for mapping the percentage from voltage.
    // I'm not that good at math so I have no idea how to translate
    // the curve into a proper formula but I can do linear translations
    // so we'll just have to do with a approximation and some 'ball park'
    // numbers

    //make sure to calibrate this in the future

    const double k_100_p_cutoff_voltage = 4.0; // So high that we can't do any proper determination yet because this is like 99%+ capacity.
    // const double k_actual_max_voltage = 4.2;
    // const double k_undervoltage = 2.5;
    const double k_tipping_point_voltage = 3.1;
    // const double k_tipping_point_percentage = 5;

    if (voltage > k_100_p_cutoff_voltage)
    {
        return 100;
    }
    else if (voltage < k_tipping_point_voltage)
    {
        return 0;
    }
    else
    {
        return map(voltage, k_tipping_point_voltage, k_100_p_cutoff_voltage, 0, 100);
    }
}

static error_code_t configure_gpio(gpio_num_t pin)
{
    esp_err_t rc = gpio_reset_pin(pin);
    if (rc != ESP_OK)
    {
        return ERROR_CODE_INVALID_ARG;
    }
    rc = gpio_intr_disable(pin);
    if (rc != ESP_OK)
    {
        return ERROR_CODE_INVALID_ARG;
    }
    rc = gpio_set_direction(pin, GPIO_MODE_OUTPUT);
    if (rc != ESP_OK)
    {
        return ERROR_CODE_INTERNAL_FAILURE;
    }
    rc = gpio_pulldown_dis(pin);
    if (rc != ESP_OK)
    {
        return ERROR_CODE_INTERNAL_FAILURE;
    }
    rc = gpio_pullup_dis(pin);
    if (rc != ESP_OK)
    {
        return ERROR_CODE_INTERNAL_FAILURE;
    }
    rc = gpio_set_level(pin, 1);
    if (rc != ESP_OK)
    {
        return ERROR_CODE_INTERNAL_FAILURE;
    }
    return ERROR_CODE_OK;
}
