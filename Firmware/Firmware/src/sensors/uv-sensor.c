/**
 * @file uv-sensor.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation of the UV light sensor.
 * @version 0.1 2022-05-11 Initial version with no mapping or calibration, just reading.
 * @version 0.2 2022-05-13 Vtable is now per instance bcause otherwise when the UV sensor changes the vtable it also changes for the Battery sensor.
 * @date 2022-05-13
 *
 * @copyright Copyright (c) 2022
 *
 */

// System includes
#include <stdint.h>
#include <stdbool.h>
#include <driver/adc.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include "esp_adc_cal.h"

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor_metric.h"
#include "base/sensor_base/sensor_message.h"
#include "base/sensor_base/sensor_value.h"
#include "base/sensor_base/sensor.h"
#include "sensors/uv-sensor.h"

// User defines
#define ADC_BIT_WIDTH ADC_WIDTH_BIT_12
#define ADC_ATTENUATION ADC_ATTEN_DB_11
#define ADC_OVERSAMPLE_COUNT 20

// local typedefs
typedef uint16_t adc_value_t; ///< Abstract the exact type of the ADC measuremnt and make it more meaningfull than just uint16_t.
typedef double uv_value_t;    ///< Abstract the exact type of the UV light value and make it more meaningfull than just uint32_t.

// Private function prototypes
static adc_value_t resample_adc(sensor_uv_light_handle_t sensor);
static adc_value_t sample_adc(sensor_uv_light_handle_t sensor, adc_value_t *uvVal, adc_value_t *refVal);
uv_value_t getUvIntensity(sensor_uv_light_handle_t sensor);
//static uv_value_t map_adc_value_to_uv_strength(adc_value_t adc_value);
// The Arduino Map function but for floats
double mapdecimal(double x, double in_min, double in_max, double out_min, double out_max);

// Public functions
extern error_code_t sensor_uv_light_ctor(sensor_uv_light_handle_t handle, ulp_variable_handle_t ulp_value, ulp_variable_handle_t ulp_threshold, sensor_instance_t instance, adc_unit_t adc_unit, adc_channel_t uvOut, adc_channel_t uvRef)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    // ERROR_CODE_CHECK_NOT_NULL(ulp_value, ERROR_CODE_INVALID_ARG);
    // ERROR_CODE_CHECK_NOT_NULL(ulp_threshold, ERROR_CODE_INVALID_ARG);
    ERROR_CODE_CHECK_RETURN(sensor_ctor((sensor_handle_t)handle, instance));

    handle->super.vtable.do_fast = (sensor_do_fast_work_m)sensor_uv_light_do_fast_work;
    handle->super.vtable.get_metrics = (sensor_get_supported_sensor_metrics_m)sensor_uv_light_get_supported_sensor_metrics;
    handle->super.vtable.go_to_sleep = (sensor_go_to_sleep_m)sensor_uv_light_go_to_sleep;
    handle->super.vtable.start_slow = (sensor_start_slow_m)sensor_uv_light_start_slow;
    handle->value = ulp_value;
    handle->threshold = ulp_threshold;
    handle->adc_unit = adc_unit;
    handle->uvOut = uvOut;
    handle->uvRef = uvRef;

    if (adc_unit == ADC_UNIT_1)
    {
        if (adc1_config_width(ADC_BIT_WIDTH) != ESP_OK)
        {
            return ERROR_CODE_INTERNAL_FAILURE;
        }
        if (adc1_config_channel_atten(uvOut, ADC_ATTENUATION) != ESP_OK)
        {
            return ERROR_CODE_INTERNAL_FAILURE;
        }
        if (adc1_config_channel_atten(uvRef, ADC_ATTENUATION) != ESP_OK)
        {
            return ERROR_CODE_INTERNAL_FAILURE;
        }
    }
    else
    {
        if (adc2_config_channel_atten(uvOut, ADC_ATTENUATION) != ESP_OK)
        {
            return ERROR_CODE_INTERNAL_FAILURE;
        }
        if (adc2_config_channel_atten(uvRef, ADC_ATTENUATION) != ESP_OK)
        {
            return ERROR_CODE_INTERNAL_FAILURE;
        }
    }

    return ERROR_CODE_OK;
}

extern void sensor_uv_light_dtor(sensor_uv_light_handle_t handle)
{
    if (IS_VALID_HANDLE(handle))
    {
        sensor_dtor((sensor_handle_t)handle);
    }
}

// Public virtual functions

static esp_adc_cal_characteristics_t adc1_chars;
static esp_adc_cal_characteristics_t adc2_chars;

extern error_code_t sensor_uv_light_do_fast_work(sensor_uv_light_handle_t sensor, QueueHandle_t queue)
{
    uv_value_t uvIntensity = getUvIntensity(sensor);

    sensor_message_t message = {
        .type = SENSOR_MESSAGE_TYPE_VALUE,
        .origin = (sensor_handle_t)sensor,
        .value = {
            .metric = SENSOR_METRIC_UV_LIGHT,
            .value = {
                .decimal = {
                    .decimalPrecision = 4,
                    //.value = kUlpValue > kNewValue ? kUlpValue : kNewValue
                    .value =uvIntensity
                }}}};
    // Wait at most 50 ms for the value to post.
    BaseType_t result = xQueueSendToBack(queue, &message, pdMS_TO_TICKS(50));
    if (result != pdTRUE)
    {
        return ERROR_CODE_FAILED_TO_SEND_MESSAGE;
    }

    sensor_message_t done_message = {
        .type = SENSOR_MESSAGE_TYPE_DONE,
        .origin = (sensor_handle_t)sensor};
    // Wait at most 50 ms for the value to post.
    result = xQueueSendToBack(queue, &done_message, (50 / portTICK_PERIOD_MS));
    if (result != pdTRUE)
    {
        return ERROR_CODE_FAILED_TO_SEND_MESSAGE;
    }

    return ERROR_CODE_OK;
}

extern error_code_t sensor_uv_light_get_supported_sensor_metrics(sensor_uv_light_handle_t sensor, sensor_metric_t *metrics)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    ERROR_CODE_CHECK_NOT_NULL(metrics, ERROR_CODE_INVALID_ARG);
    *metrics = SENSOR_METRIC_UV_LIGHT;
    return ERROR_CODE_OK;
}

extern error_code_t sensor_uv_light_start_slow(sensor_uv_light_handle_t sensor, QueueHandle_t queue)
{
    sensor_message_t msg = {
        .origin = (sensor_handle_t)sensor,
        .type = SENSOR_MESSAGE_TYPE_DONE,
        .value = {0}};

    xQueueSend(queue, &msg, pdMS_TO_TICKS(100));

    // Nothing to setup for slow start. All is ADC readings in do_fast.
    return ERROR_CODE_OK;
}

extern error_code_t sensor_uv_light_go_to_sleep(sensor_uv_light_handle_t sensor)
{
    // Nothing to do. ULP should be started by sleep mananger anyway.
    return ERROR_CODE_OK;
}

uv_value_t getUvIntensity(sensor_uv_light_handle_t sensor)
{
    adc_value_t uvLevel;
    adc_value_t refLevel;
    sample_adc(sensor, &uvLevel, &refLevel);
    
    uv_value_t outputVoltage = 3.3 / refLevel * uvLevel;
    uv_value_t uvIntensity = mapdecimal(outputVoltage, 1.03, 2.8, 0.0, 15.0); //Convert the voltage to a UV intensity level

    return uvIntensity;
}

// Private functions

static adc_value_t resample_adc(sensor_uv_light_handle_t sensor)
{
    if (sensor->adc_unit == ADC_UNIT_1)
    {
        uint32_t value = 0;
        for (uint16_t i = 0; i < ADC_OVERSAMPLE_COUNT; i++)
        {
            value += adc1_get_raw(sensor->uvOut);
        }
        return value / ADC_OVERSAMPLE_COUNT;
    }
    else
    {
        uint32_t value = 0;
        bool error = false;
        for (uint16_t i = 0; i < ADC_OVERSAMPLE_COUNT; i++)
        {
            int raw_value = 0;
            if (adc2_get_raw(sensor->uvOut, ADC_WIDTH_BIT_12, &raw_value) != ESP_OK)
            {
                raw_value = 0;
            }
        }
        if (error)
        {
            return 0;
        }
        else
        {
            return value / ADC_OVERSAMPLE_COUNT;
        }
    }
}

static adc_value_t sample_adc(sensor_uv_light_handle_t sensor, adc_value_t *uvVal, adc_value_t *refVal)
{
    //uvLevel (adc1)
    esp_adc_cal_characterize(ADC_UNIT_1, ADC_ATTEN_DB_11, ADC_WIDTH_BIT_DEFAULT, 0, &adc1_chars);
    adc1_config_width(ADC_WIDTH_BIT_DEFAULT);
    adc1_config_channel_atten(sensor->uvOut, ADC_ATTEN_DB_11);
    int uvLevel = adc1_get_raw(sensor->uvOut);
    uvLevel = esp_adc_cal_raw_to_voltage(uvLevel, &adc1_chars);
    *uvVal = uvLevel;

    //refLevel (adc2)
    esp_adc_cal_characterize(ADC_UNIT_1, ADC_ATTEN_DB_11, ADC_WIDTH_BIT_DEFAULT, 0, &adc2_chars);
    adc2_config_channel_atten(sensor->uvRef, ADC_ATTEN_DB_11);
    int refValue = 0;
    adc2_get_raw(sensor->uvRef, ADC_WIDTH_BIT_12, &refValue);
    refValue = esp_adc_cal_raw_to_voltage(refValue, &adc2_chars);
    *refVal = refValue;
    return 1;
}


// The Arduino Map function but for double
// From: http://forum.arduino.cc/index.php?topic=3922.0
double mapdecimal(double x, double in_min, double in_max, double out_min, double out_max)
{
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

