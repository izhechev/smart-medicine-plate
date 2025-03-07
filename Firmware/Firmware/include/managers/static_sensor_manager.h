/**
 * @file static_sensor_manager.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation of a sensor_manager that manages multiple sensors in a predefined storage space.
 * @version 0.1 2022-05-31 Initial version
 * @date 2022-05-31
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once
#ifndef MANAGERS_SENSOR_MANAGER_H
#define MANAGERS_SENSOR_MANAGER_H

// System includes
#include <stddef.h>
#include <stdbool.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor.h"
#include "base/managers/sensor_manager.h"

// Macros
#ifndef SENSOR_COLLECTION_MANAGER_MAX_SENSOR_COUNT
#define SENSOR_COLLECTION_MANAGER_MAX_SENSOR_COUNT 10
#endif // SENSOR_COLLECTION_MANAGER_MAX_SENSOR_COUNT

// Forward declare sensor
typedef struct static_sensor_manager static_sensor_manager_t;

// Helper typedefs
typedef static_sensor_manager_t* static_sensor_manager_handle_t;

// Structs

/**
 * @brief A manager for a collection of sensors (and the maximum sensors it can manage is defined in SENSOR_COLLECTION_MANAGER_MAX_SENSOR_COUNT).
 * 
 */
typedef struct static_sensor_manager
{
    sensor_manager_t super;                                                 ///< The sensor interface inheritance.
    sensor_handle_t sensors[SENSOR_COLLECTION_MANAGER_MAX_SENSOR_COUNT];    ///< The array of sensors that have to be registered.
    bool sensors_done[SENSOR_COLLECTION_MANAGER_MAX_SENSOR_COUNT];          ///< The array of booleans to indicate if a sensor was marked done or not.
    size_t sensors_in_use;                                                  ///< The number of sensors that are registered.
} static_sensor_manager_t;

// Public functions

/**
 * @brief Constructs a new static manager with the memory preallocated in the manager struct.
 * 
 * @param manager The manager to initialize.
 * @return error_code_t The success code of initializing the manager.
 */
extern error_code_t static_sensor_manager_ctor(static_sensor_manager_handle_t manager);

/**
 * @brief Destructs the given manager and cleans up any memory if needed.
 * 
 * @param manager The manager to deinit.
 */
extern void static_sensor_manager_dtor(static_sensor_manager_handle_t manager);

// Public virtual functions

/**
 * @brief (NOT VIRTUAL) Adds the given sensor to the manager.
 * 
 * @param manager The manager to add the sensor to.
 * @param sensor The sensor to add.
 * @return error_code_t The success code of adding the sensor to the manager.
 */
extern error_code_t static_sensor_manager_add_sensor(static_sensor_manager_handle_t manager, sensor_handle_t sensor);

/**
 * @brief (NOT VIRTUAL) Do the fast tasks for all the sensors that are registered.
 * 
 * @param manager The manager to list the sensors from to do the fast tasks for.
 * @param queue The queue to post the results from the fast messages to.
 * @return error_code_t The success code running all the fast tasks.
 */
extern error_code_t static_sensor_manager_do_fast(static_sensor_manager_handle_t manager, QueueHandle_t queue);

/**
 * @brief (NOT VIRTUAL) Start the slow tasks for all the sensors.
 * 
 * @param manager The manager to list the sensors from to start the slow tasks for.
 * @param queue The queue to post the results from the slow tasks to.
 * @return error_code_t The success code of starting all the slow tasks.
 */
extern error_code_t static_sensor_manager_start_slow(static_sensor_manager_handle_t manager, QueueHandle_t queue);

/**
 * @brief (NOT VIRTUAL) Marks the given sensor as done.
 * 
 * @param manager The manager to mark the sensor in.
 * @param sensor The sensor to mark as done.
 * @return error_code_t The success code of marking the sensor as donne.
 */
extern error_code_t static_sensor_manager_mark_done(static_sensor_manager_handle_t manager, sensor_handle_t sensor);

/**
 * @brief (NOT VIRTUAL) Checks if all the sensors are marked as done.
 * 
 * @param manager The manager to check the sensors from.
 * @param done The result if all sensors are marked as done.
 * @return error_code_t The success code of checking if all the sensors are done.
 */
extern error_code_t static_sensor_manager_all_done(static_sensor_manager_handle_t manager, bool *done);

#endif // MANAGERS_SENSOR_MANAGER_H
