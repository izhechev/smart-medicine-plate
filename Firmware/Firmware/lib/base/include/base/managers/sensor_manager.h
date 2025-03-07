/**
 * @file sensor_manager.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Interface for something that can manage a list of sensors and coordinate the fast and slow work.
 * @version 0.1 2022-05-30 Initial version
 * @version 0.2 2022-06-01 Sensor managers now also keep track of what sensor is done and which one is not.
 * @date 2022-06-01
 *
 * @copyright Copyright (c) 2022
 *
 */
#pragma once
#ifndef BASE_INCLUDE_BASE_MANAGERS_SENSOR_MANAGER_H
#define BASE_INCLUDE_BASE_MANAGERS_SENSOR_MANAGER_H

// System includes
#include "freertos/FreeRTOSConfig.h"
#include "freertos/FreeRTOS.h"

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor.h"

// Forward declares
typedef struct sensor_manager sensor_manager_t;
typedef struct sensor_manager_vtable sensor_manager_vtable_t;

// Helper typedefs
typedef sensor_manager_t *sensor_manager_handle_t;

// Virtual function typedefs
typedef error_code_t (*sensor_manager_add_sensor_m)(sensor_manager_handle_t manager, sensor_handle_t sensor);
typedef error_code_t (*sensor_manager_do_fast_m)(sensor_manager_handle_t manager, QueueHandle_t queue);
typedef error_code_t (*sensor_manager_start_slow_m)(sensor_manager_handle_t manager, QueueHandle_t queue);
typedef error_code_t (*sensor_manager_mark_done_m)(sensor_manager_handle_t manager, sensor_handle_t sensor);
typedef error_code_t (*sensor_manager_all_done_m)(sensor_manager_handle_t manager, bool *done);

// Structs
typedef struct sensor_manager_vtable 
{
    sensor_manager_add_sensor_m add_sensor;     ///< The function to call to add another sensor to the manager
    sensor_manager_do_fast_m do_fast;           ///< The function to call to do the fast things for the sensors.
    sensor_manager_start_slow_m start_slow;     ///< The function to call to start all the slow things for all the sensors.
    sensor_manager_mark_done_m mark_done;       ///< The function to call to mark a sensor as done.
    sensor_manager_all_done_m all_done;         ///< The function to call to check if all the sensors are marked as done.
} sensor_manager_vtable_t;

/**
 * @brief Represents the interface to an object that can manage a collection of sensors.
 * 
 */
typedef struct sensor_manager
{
    sensor_manager_vtable_t vtable;     ///< The virtual function table to use.
} sensor_manager_t;

// Public functions

/**
 * @brief Constructs the base for the sensor manager.
 * 
 * @param manager The manager to initialize.
 * @return error_code_t The success code of initializing the manager.
 */
extern error_code_t sensor_manager_ctor(sensor_manager_handle_t manager);

/**
 * @brief Destructs the given manager and frees any memory if needed.
 * 
 * @param manager The manager to de-init.
 */
extern void sensor_manager_dtor(sensor_manager_handle_t manager);

// Public virtual functions

/**
 * @brief Adds the given sensor to manager.
 * 
 * @param manager The manager to add the sensor to.
 * @param sensor The sensor to add to the manager.
 * @return error_code_t The success code of adding a new sensor to be managed.
 */
extern error_code_t sensor_manager_add_sensor_vcall(sensor_manager_handle_t manager, sensor_handle_t sensor);

/**
 * @brief Do the fast works for the sensors that are registered.
 * 
 * @param manager The manager with the collection of sensors to do the fast work for.
 * @param queue The queue to post the messages to.
 * @return error_code_t The success code of doing the fast work for all the sensors.
 */
extern error_code_t sensor_manager_do_fast_vcall(sensor_manager_handle_t manager, QueueHandle_t queue);

/**
 * @brief Start all the slow work tasks for the sensors that are in this manager.
 * 
 * @param manager The manager with the collection of sensors to start the slow work for.
 * @param queue The queue to have the tasks post the messages to.
 * @return error_code_t The success code of starting all the slow tasks.
 */
extern error_code_t sensor_manager_start_slow_vcall(sensor_manager_handle_t manager, QueueHandle_t queue);

/**
 * @brief Marks the given sensor as done.
 * 
 * @param manager The manager to mark the sensor in.
 * @param sensor The sensor to mark as done.
 * @return error_code_t The success code of marking the sensor as donne.
 */
extern error_code_t sensor_manager_mark_done_vcall(sensor_manager_handle_t manager, sensor_handle_t sensor);

/**
 * @brief Checks if all the sensors are marked as done.
 * 
 * @param manager The manager to check the sensors from.
 * @param done The result if all sensors are marked as done.
 * @return error_code_t The success code of checking if all the sensors are done.
 */
extern error_code_t sensor_manager_all_done_vcall(sensor_manager_handle_t manager, bool *done);

#endif // BASE_INCLUDE_BASE_MANAGERS_SENSOR_MANAGER_H
