/**
 * @file sleep_manager.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Define the interface to something that arranges putting the device in sleep mode.
 * @version 0.1 2022-05-30 Initial version.
 * @version 0.2 2022-06-21 Marked set_interval and go_to_sleep as extern.
 * @date 2022-06-21
 *
 * @copyright Copyright (c) 2022
 *
 */
#pragma once
#ifndef BASE_INCLUDE_BASE_MANAGER_SLEEP_MANAGER_H
#define BASE_INCLUDE_BASE_MANAGER_SLEEP_MANAGER_H

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/time_util.h"

// Forward declare
typedef struct sleep_manager sleep_manager_t;
typedef struct sleep_manager_vtable sleep_manager_vtable_t;

// Helper typedefs
typedef sleep_manager_t *sleep_manager_handle_t;

// Virtual function typedefs
typedef error_code_t (*sleep_manager_set_sleep_interval_m)(sleep_manager_handle_t manager, time_duration_ms_t interval);
typedef error_code_t (*sleep_manager_go_to_sleep_m)(sleep_manager_handle_t manager);

// Enums

// Structs
typedef struct sleep_manager_vtable
{
    sleep_manager_go_to_sleep_m go_to_sleep;            ///< The function to call when this manager is commanded to put the system into sleep.
    sleep_manager_set_sleep_interval_m set_interval;    ///< The function to call a new sleep interval for this manager should be set.
} sleep_manager_vtable_t;

/**
 * @brief Represents the abstract interface to something that manage the sleep modes of the device.
 * 
 */
typedef struct sleep_manager
{
    sleep_manager_vtable_t vtable;  ///< The vtable for the virtual function calls to this manager.
} sleep_manager_t;

// Public functions

/**
 * @brief Initialize the sleep manager interface base components.
 * 
 * @param manager The manager interface to initialize.
 * @return error_code_t The success code of initializing the manager.
 */
extern error_code_t sleep_manager_ctor(sleep_manager_handle_t manager);

// Public virtual functions

/**
 * @brief Sets a new sleep interval for this manager.
 * 
 * @param manager The manager to set the new sleep interval for.
 * @param interval The new sleep interval to set.
 * @return error_code_t The success code of updating the sleep interval.
 */
extern error_code_t sleep_manager_set_sleep_interval_vcall(sleep_manager_handle_t manager, time_duration_ms_t interval);

/**
 * @brief Puts the system into sleep mode by using this manager.
 * Does not return if the system was put in sleep successfully.
 * 
 * @param manager The manager to ask to put the system into sleep.
 * @return error_code_t The error code for putting the system into sleep mode.
 */
extern error_code_t sleep_manager_go_to_sleep_vcall(sleep_manager_handle_t manager);

#endif // BASE_INCLUDE_BASE_MANAGER_SLEEP_MANAGER_H
