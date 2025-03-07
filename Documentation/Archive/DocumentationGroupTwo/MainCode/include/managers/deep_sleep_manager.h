/**
 * @file deep_sleep_manager.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Declaration of a sleep manager that puts the ESP32 in deepsleep.
 * @version 0.1 2022-06-21 Initial version
 * @date 2022-06-21
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once
#ifndef MANAGERS_DEEP_SLEEP_MANAGER_H
#define MANAGERS_DEEP_SLEEP_MANAGER_H


// System includes
#include <stddef.h>
#include <stdbool.h>

// User includes
#include "base/error_code.h"
#include "base/time_util.h"
#include "base/managers/sleep_manager.h"

// Forward declare
typedef struct deepsleep_manager deepsleep_manager_t;

// Helper typedefs
typedef deepsleep_manager_t *deepsleep_manager_handle_t;

// Structs

/**
 * @brief Represents the implementation of the manager that puts the ESP32 into deepsleep.
 * 
 */
typedef struct deepsleep_manager
{
    sleep_manager_t super;
    time_duration_ms_t sleep_interval;
} deepsleep_manager_t;

// Public functions

/**
 * @brief Initialize the deepsleep manager components.
 * 
 * @param manager The manager to initialize.
 * @param default_interval The interval of the sleep mechanism to start with.
 * @return error_code_t The success code of initializing the manager.
 */
extern error_code_t deepsleep_manager_ctor(deepsleep_manager_handle_t manager, time_duration_ms_t default_interval);

/**
 * @brief Sets a new sleep interval for the deepsleep wake interval.
 * 
 * @param manager The manager to set the new sleep interval for.
 * @param interval The new sleep interval to set.
 * @return error_code_t The success code of updating the sleep interval.
 */
extern error_code_t deepsleep_manager_set_sleep_interval(deepsleep_manager_handle_t manager, time_duration_ms_t interval);

/**
 * @brief Puts the system into deepsleep.
 * Does not return if the system was put in sleep successfully.
 * 
 * @param manager The deepsleep manager to ask to put the system into sleep.
 * @return error_code_t The error code for putting the system into sleep mode.
 */
extern error_code_t deepsleep_manager_go_to_sleep(deepsleep_manager_handle_t manager);

#endif // MANAGERS_DEEP_SLEEP_MANAGER_H
