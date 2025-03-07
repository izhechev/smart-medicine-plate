/**
 * @file mpu6050.h
 * @author Jorrit van Triest
 * @brief the sensor object for an MPU6050
 * @version 0.1 2022-06-15 first draft of framework adaptation
 * @date 2022-06-15
 * 
 * @copyright Copyright (c) 2022
 * 
 */

#pragma once
#ifndef SENSORS_MPU6050_H 
#define SENSORS_MPU6050_H 

// System includes

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor.h"

// Macros
#define SENSOR_MPU6050_TASK_STACK_SIZE 4000
#define SENSOR_METRIC_GFORCE_INT 10

// Forward declarations
typedef struct sensor_acceleration sensor_acceleration_t;   ///< A sensor that measure the amount of acceleration experienced by the tray.

// helper typedefs
typedef sensor_acceleration_t* sensor_acceleration_handle_t;    ///< A handle to an acceleration sensor that can be passed around without having to copy the acceleration sensor object each time.

// Structs
/**
 * @brief An sensor that measures the acceleration.
 * 
 */
typedef struct sensor_acceleration
{
    sensor_t super;
    gpio_num_t gpio_scl_pin;
    gpio_num_t gpio_sda_pin;
    gpio_num_t gpio_int_pin;
    StackType_t stack[SENSOR_MPU6050_TASK_STACK_SIZE];
    StaticTask_t task;
    QueueHandle_t slow_queue;
    TaskHandle_t task_handle;
} sensor_acceleration_t;


// Public functions
/**
 * @brief constructs the given accelerometer instance
 * 
 * @param handle the accelerometer to initialise
 * @param instance the instance number for this sensor
 * @param scl_pin the gpio pin connected to the I²C SCL bus
 * @param sda_pin the gpio pin connected to the I²C SDA bus
 * @param int_pin the gpio pin connected to the accelerometer interrupt line
 * @return error_code_t the successcode of initialising the sensor
 */
extern error_code_t sensor_acceleration_ctor(sensor_acceleration_handle_t handle, sensor_instance_t instance, gpio_num_t scl_pin, gpio_num_t sda_pin, gpio_num_t int_pin);

/**
 * @brief Destructs the given accelerometer instance
 * 
 * @param handle the accelerometer to cleanup.
 */
extern void sensor_acceleration_dtor(sensor_acceleration_handle_t handle);

// Public virtual functions
/**
 * @brief Do the sensor readouts that don't take a lot of time.
 * 
 * @param sensor The sensor to work with.
 * @param queue The queue to post the sensor value messages to.
 * @return error_code_t The success of doing the local measurements and posting them to the backend.
 */
extern error_code_t sensor_acceleration_do_fast_work(sensor_acceleration_handle_t sensor, QueueHandle_t queue);

/**
 * @brief Get the metrics that this sensor supports (acceleration: x, y, and z).
 * 
 * @param sensor The sensor instance to get the supported metrics from.
 * @param metrics The returned bit flag for the supported metrics.
 * @return error_code The success code for the retrieval.
 */
extern error_code_t sensor_acceleration_get_supported_sensor_metrics(sensor_acceleration_handle_t sensor, sensor_metric_t* metrics);

/**
 * @brief Start the task that boots the sensor and then waits for X time for it to initialize and take the measurement and then post that.
 * 
 * @param sensor The MPU6050 to start.
 * @param queue The queue to have the new task post message to.
 * @return error_code_t The success of starting the slow task.
 */
extern error_code_t sensor_acceleration_start_slow(sensor_acceleration_handle_t sensor, QueueHandle_t queue);

/**
 * @brief Put the sensor in deepsleep mode.
 * 
 * @param sensor The sensor to put to sleep.
 * @return error_code_t The success of putting the sensor in sleep.
 */
extern error_code_t sensor_acceleration_go_to_sleep(sensor_acceleration_handle_t sensor);


#endif // SENSORS_MPU6050_H
