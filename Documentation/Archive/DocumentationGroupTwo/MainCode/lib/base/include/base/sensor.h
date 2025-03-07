/**
 * @file sensor.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Abstract sensor object definition
 * @version 0.1 2022-05-10 Initial version with do_fast, get supported metrics, go to sleep and start slow.
 * @version 0.2 2022-05-11 Made the vtable a pointer so now only 1 vtable per type is needed instead of a vtable copy per sensor instance.
 * @version 0.3 2022-05-11 Added sensor instance number to part of the base.
 * @version 0.4 2022-05-13 Reversed V0.2 because that means that when the UV sensor changes the vtable it also changes for the Battery sensor.
 * @version 0.5 2022-05-15 Addition of get threshold supported and set threshold value methods.
 * @date 2022-05-15
 *
 * @copyright Copyright (c) 2022
 *
 */

#pragma once
#ifndef BASE_INCLUDE_BASE_SENSOR_H
#define BASE_INCLUDE_BASE_SENSOR_H

 // System includes
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

// User includes
#include "base/sensor_metric.h"
#include "base/sensor_value.h"
#include "base/error_code.h"

// Forward declare sensor
typedef struct sensor sensor_t;                 ///< Abstract base type for a sensor.
typedef struct sensor_vtable sensor_vtable_t;   ///< The virtual table for the virtual functions of a sensor.

// Helper typedefs
typedef uint32_t sensor_instance_t;                 ///< The type of the number used to identify a instance of a sensor.
typedef sensor_t* sensor_handle_t;                  ///< Represent a handle to a sensor that can be passed around without having to copy the sensor object itself.

// Virtual function typedefs
typedef error_code_t(*sensor_do_fast_work_m)(sensor_handle_t sensor, QueueHandle_t queue);
typedef error_code_t(*sensor_get_supported_sensor_metrics_m)(sensor_handle_t sensor, sensor_metric_t* metrics);
typedef error_code_t(*sensor_go_to_sleep_m)(sensor_handle_t sensor);
typedef error_code_t(*sensor_start_slow_m)(sensor_handle_t sensor, QueueHandle_t queue);
typedef error_code_t(*sensor_get_threshold_supported_m)(sensor_handle_t sensor, sensor_metric_t* metrics);
typedef error_code_t(*sensor_set_threshold_m)(sensor_handle_t sensor, sensor_metric_t metric, sensor_value_t value);

// Structs

/**
 * @brief The virtual function table for a sensor.
 *
 */
typedef struct sensor_vtable
{
    sensor_do_fast_work_m do_fast;                      ///< The function that handles do_fast_work calls.
    sensor_get_supported_sensor_metrics_m get_metrics;  ///< The function that handles retrieving supported sensor metrics.
    sensor_go_to_sleep_m go_to_sleep;                   ///< The function that handles setting the sensor in sleep mode.
    sensor_start_slow_m start_slow;                     ///< The function that starts the slow things for the sensor.
    sensor_get_threshold_supported_m get_thresholds;    ///< The function that retrieves the supported modifiable thresholds for a sensor.
    sensor_set_threshold_m set_threshold;               ///< The function that sets the threshold of a specific metric for a sensor.
} sensor_vtable_t;

/**
 * @brief Abstract base type for a sensor.
 *
 */
typedef struct sensor
{
    sensor_vtable_t vtable;  ///< The handle to the vtable for the virtual functions that can be called.
    sensor_instance_t instance;     ///< The instance of this sensor in it's given type.
} sensor_t;

//Public functions

/**
 * @brief Construct the given sensor.
 *
 * @param sensor The sensor instance to initialize.
 * @param instance The instance number for this sensor.
 * @return error_code The successcode for the initialization.
 */
extern error_code_t sensor_ctor(sensor_handle_t sensor, sensor_instance_t instance);

/**
 * @brief Destructs the given sensor.
 *
 * @param sensor The sensor instance to cleanup.
 */
extern void sensor_dtor(sensor_handle_t sensor);

/**
 * @brief Get the instance number of the sensor.
 *
 * @param sensor The sensor to get the instance number from.
 * @param instance The retrieved instance number of the sensor.
 * @return error_code_t The successcode for retrieving the sensor instance number.
 */
extern error_code_t sensor_get_instance(sensor_handle_t sensor, sensor_instance_t* instance);

// Public virtual functions
/**
 * @brief Do the sensor readouts that don't take a lot of time (things like ADC read's etc).
 *
 * @param sensor The sensor to work with.
 * @param queue The queue to post the sensor value messages to.
 * @return error_code_t The success of doing the local measurements and posting them to the backend.
 */
extern error_code_t sensor_do_fast_work_vcall(sensor_handle_t sensor, QueueHandle_t queue);

/**
 * @brief Construct the given sensor.
 *
 * @param sensor The sensor instance to initialize.
 * @return error_code The successcode for the initialization.
 */
extern error_code_t sensor_get_supported_sensor_metrics_vcall(sensor_handle_t sensor, sensor_metric_t* metrics);

/**
 * @brief Optionally start a new task to do long running task and have it post messages to its given queue.
 *
 * @param sensor The sensor to start.
 * @param queue The queue to have the new task post message to.
 * @return error_code_t The success of starting the slow task (should return OK if no long running task is needed).
 */
extern error_code_t sensor_start_slow_vcall(sensor_handle_t sensor, QueueHandle_t queue);

/**
 * @brief Put the sensor in deepsleep mode.
 *
 * @param sensor The sensor to put to sleep.
 * @return error_code_t The success of putting the sensor in sleep.
 */
extern error_code_t sensor_go_to_sleep_vcall(sensor_handle_t sensor);

/**
 * @brief Retrieves the metrics that support setting the threshold value for a spike wakeup.
 * 
 * @param sensor The sensor to retrieve the supported thresholds from.
 * @param metrics The metrics that support setting the thresholds.
 * @return error_code_t The success of retrieving the supported metrics.
 */
extern error_code_t sensor_get_threshold_supported_vcall(sensor_handle_t sensor, sensor_metric_t* metrics);

/**
 * @brief Set the threshold for a metric to signify as spike.
 * 
 * @param sensor The sensor to set the thresholds for.
 * @param metrics The metrics that the threshold is for.
 * @param value The value of the threshold.
 * @return error_code_t The success of retrieving the supported metrics.
 */
extern error_code_t sensor_set_threshold_value_vcall(sensor_handle_t sensor, sensor_metric_t metric, sensor_value_t value);

#endif // BASE_INCLUDE_BASE_SENSOR_H
