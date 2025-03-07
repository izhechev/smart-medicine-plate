/**
 * @file battery-sensor.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief The sensor object API implementation declaration for the analog battery sensors.
 * @version 0.1 2022-06-15 Initial version
 * @date 2022-06-15
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once
#ifndef BATTERY_SENSOR_H
#define BATTERY_SENSOR_H

// System includes
#include <stdint.h>
#include <driver/adc.h>
#include <driver/gpio.h>
#include <freertos/FreeRTOSConfig.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <freertos/task.h>
#include <freertos/semphr.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor.h"

// Defines
#define BATTERY_TASK_STACK_SIZE 4000

// Forward declare sensor
typedef struct sensor_battery sensor_battery_t;   ///< An analog sensor that measure the amount of battery voltage and does some calculation for it.

// helper typedefs
typedef sensor_battery_t* sensor_battery_handle_t;    ///< A handle to a battery sensor that can be passed around without having to copy the entire battery sensor object each time.

// Structs

/**
 * @brief An analog sensor that measure the amount of battery voltage and does some calculation for it.
 * 
 */
typedef struct sensor_battery
{
    sensor_t super;
    adc_unit_t adc_unit;
    adc_channel_t adc_channel;
    gpio_num_t enable_pin;
    StackType_t stack_data[BATTERY_TASK_STACK_SIZE];
    StaticTask_t task;
    QueueHandle_t slow_queue;
    TaskHandle_t task_handle;
} sensor_battery_t;

// Public functions.
/**
 * @brief Constructs the given battery sensor instance.
 * 
 * @param handle The battery sensor to initialize.
 * @param instance The sensor instance number of this battery sensor.
 * @param adc_unit The ADC unit that is used for sampling the battery voltages.
 * @param adc_channel The channel on the ADC to use for sampling.
 * @param enable_pin The pin that must be pulled high to enable the measurement.
 * @return error_code_t The success code for initializing this UV sensor.
 */
extern error_code_t sensor_battery_ctor(sensor_battery_handle_t handle, sensor_instance_t instance, adc_unit_t adc_unit, adc_channel_t adc_channel, gpio_num_t enable_pin);

/**
 * @brief Destructs the given sensor.
 * 
 * @param handle The battery sensor to STOP and free the resources used.
 */
extern void sensor_battery_dtor(sensor_battery_handle_t handle);


// Virtual functions implementations
/**
 * @brief Do the sensor readouts that don't take a lot of time are don't need to wait on long tasks (things like simple ADC read's etc).
 * 
 * @param sensor The sensor to work with.
 * @param queue The queue to post the sensor value messages to.
 * @return error_code_t The success of doing the local measurements and posting them to the backend.
 */
extern error_code_t sensor_battery_do_fast_work(sensor_battery_handle_t sensor, QueueHandle_t queue);

/**
 * @brief Get the sensor metrics that this sensor generates.
 * 
 * @param sensor The sensor instance to get the info from.
 * @param metrics The instance to place the bitfield in of the supported metrics.
 * @return error_code The success code for the initialization.
 */
extern error_code_t sensor_battery_get_supported_sensor_metrics(sensor_battery_handle_t sensor, sensor_metric_t* metrics);

/**
 * @brief Optionally start a new task to do long running task and have it post messages to its given queue.
 * 
 * @param sensor The battery sensor to start.
 * @param queue The queue to have the battery task post message to.
 * @return error_code_t The success of starting the slow task (should return OK if no long running task is needed).
 */
extern error_code_t sensor_battery_start_slow(sensor_battery_handle_t sensor, QueueHandle_t queue);

/**
 * @brief Put the sensor in deep sleep mode.
 * 
 * @param sensor The battery sensor to put to sleep.
 * @return error_code_t The success of putting the battery sensor in sleep.
 */
extern error_code_t sensor_battery_go_to_sleep(sensor_battery_handle_t sensor);

#endif // BATTERY_SENSOR_H
