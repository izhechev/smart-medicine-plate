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
#pragma once
#ifndef SENSORS_DHT22_H
#define SENSORS_DHT22_H

// System includes
#include <stdint.h>
#include <driver/gpio.h>
#include <freertos/FreeRTOSConfig.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor.h"

// Macros
#define SENSOR_DHT22_TASK_STACK_SIZE 4000

// Forward declare sensor
typedef struct sensor_dht22 sensor_dht22_t;   ///< A sensor that measures the temperature and humidity.

// helper typedefs
typedef sensor_dht22_t* sensor_dht22_handle_t;    ///< A handle to a DHT22 sensor that can be passed around.

// Structs

/**
 * @brief An sensor that measure the temperature and humidity.
 * 
 */
typedef struct sensor_dht22
{
    sensor_t super;
    gpio_num_t gpio_pin;
    StackType_t stack[SENSOR_DHT22_TASK_STACK_SIZE];
    StaticTask_t task;
    QueueHandle_t slow_queue;
    TaskHandle_t task_handle;
} sensor_dht22_t;


// Public functions.
/**
 * @brief Constructs the given DHT22 instance.
 * 
 * @param handle The DHT22 to initialize.
 * @param instance The instance number for this sensor.
 * @param pin The GPIO pin the DHT22 is connected to.
 * @return error_code_t The success code for initializing this DHT22.
 */
extern error_code_t sensor_dht22_ctor(sensor_dht22_handle_t handle, sensor_instance_t instance, gpio_num_t pin);

/**
 * @brief Destructs the given sensor.
 * 
 * @param handle The DHT22 top STOP and free the resources used.
 */
extern void sensor_dht22_dtor(sensor_dht22_handle_t handle);

// Virtual functions implementations
/**
 * @brief Do nothing (since the temperature/humidity needs to wake up first.)
 * 
 * @return error_code_t Always returns ERROR_CODE_OK immediately.
 */
extern error_code_t sensor_dht22_do_fast_work(sensor_dht22_handle_t sensor, QueueHandle_t queue);

/**
 * @brief Get the metrics that this sensor supports (temperature & humidity).
 * 
 * @param sensor The sensor instance to get the supported metrics from.
 * @param metrics The returned bit flag for the supported metrics.
 * @return error_code The success code for the retrieval.
 */
extern error_code_t sensor_dht22_get_supported_sensor_metrics(sensor_dht22_handle_t sensor, sensor_metric_t* metrics);

/**
 * @brief Start the task that boots the sensor and then waits for X time for it to initialize and take the measurement and then post that.
 * 
 * @param sensor The DHT22 to start.
 * @param queue The queue to have the new task post message to.
 * @return error_code_t The success of starting the slow task.
 */
extern error_code_t sensor_dht22_start_slow(sensor_dht22_handle_t sensor, QueueHandle_t queue);

/**
 * @brief Put the sensor in deepsleep mode.
 * 
 * @param sensor The sensor to put to sleep.
 * @return error_code_t The success of putting the sensor in sleep.
 */
extern error_code_t sensor_dht22_go_to_sleep(sensor_dht22_handle_t sensor);

#endif // SENSORS_DHT22_H
