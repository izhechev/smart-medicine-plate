/**
 * @file uv-sensor.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief The sensor object API implementation declaration for the analog UV sensors.
 * @version 0.1 2022-05-11 Initial version with no mapping or calibration, just reading.
 * @date 2022-05-11
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once
#ifndef SENSORS_UV_SENSOR_H
#define SENSORS_UV_SENSOR_H

// System includes
#include <stdint.h>
#include <driver/adc.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor.h"

// Forward declare sensor
typedef struct sensor_uv_light sensor_uv_light_t;   ///< A analog sensor that measure the amount of UV light that hits the sensor.

// helper typedefs
typedef sensor_uv_light_t* sensor_uv_light_handle_t;    ///< A handle to a UV light sensor that can be passed around without having to copy the entire UV light sensor object each time.
typedef uint32_t* ulp_variable_handle_t;                ///< A pointer to a variable that is used in the ULP program.

// Structs

/**
 * @brief An analog sensor that measure the amount of UV light that hits the sensor.
 * 
 */
// typedef struct sensor_uv_light
// {
//     sensor_t super;
//     ulp_variable_handle_t value;
//     ulp_variable_handle_t threshold;
//     adc_unit_t adc_unit;
//     adc_channel_t adc_channel;
// } sensor_uv_light_t;
typedef struct sensor_uv_light
{
    sensor_t super;
    ulp_variable_handle_t value;
    ulp_variable_handle_t threshold;
    adc_unit_t adc_unit;
    adc_channel_t uvOut; 
    adc_channel_t uvRef;
} sensor_uv_light_t;

// Public functions.
/**
 * @brief Constructs the given UV sensor instance.
 * 
 * @param handle The UV sensor to initialize.
 * @param ulp_value The pointer to the ULP variable that holds the last measured ULP value.
 * @param ulp_threshold The pointer to the ULP variable that holds the threshold value for waking up the ESP when reached.
 * @param instance THe instance number of this UV sensor.
 * @param adc_unit The ADC unit that is used for sampling the UV sensor.
 * @param adc_channel The channel on the ADC to use for sampling.
 * @return error_code_t The successcode for initializing this UV sensor.
 */
extern error_code_t sensor_uv_light_ctor(sensor_uv_light_handle_t handle, ulp_variable_handle_t ulp_value, ulp_variable_handle_t ulp_threshold, sensor_instance_t instance, adc_unit_t adc_unit, adc_channel_t uvOut, adc_channel_t uvRef);

/**
 * @brief Destructs the given uv sensor instance
 * 
 * @param handle the uv sensor to cleanup.
 */
extern void sensor_uv_light_dtor(sensor_uv_light_handle_t handle);

// Virtual functions implementations
/**
 * @brief Do the sensor readouts that don't take a lot of time (things like ADC read's etc).
 * 
 * @param sensor The sensor to work with.
 * @param queue The queue to post the sensor value messages to.
 * @return error_code_t The success of doing the local measurements and posting them to the backend.
 */
extern error_code_t sensor_uv_light_do_fast_work(sensor_uv_light_handle_t sensor, QueueHandle_t queue);

/**
 * @brief Construct the given sensor.
 * 
 * @param sensor The sensor instance to initialize.
 * @return error_code The successcode for the initialization.
 */
extern error_code_t sensor_uv_light_get_supported_sensor_metrics(sensor_uv_light_handle_t sensor, sensor_metric_t* metrics);

/**
 * @brief Optionally start a new task to do long running task and have it post messages to its given queue.
 * 
 * @param sensor The sensor to start.
 * @param queue The queue to have the new task post message to.
 * @return error_code_t The success of starting the slow task (should return OK if no long running task is needed).
 */
extern error_code_t sensor_uv_light_start_slow(sensor_uv_light_handle_t sensor, QueueHandle_t queue);

/**
 * @brief Put the sensor in deepsleep mode.
 * 
 * @param sensor The sensor to put to sleep.
 * @return error_code_t The success of putting the sensor in sleep.
 */
extern error_code_t sensor_uv_light_go_to_sleep(sensor_uv_light_handle_t sensor);

#endif // SENSORS_UV_SENSOR_H
