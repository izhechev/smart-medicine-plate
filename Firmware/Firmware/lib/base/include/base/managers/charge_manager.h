/**
 * @file charge_manager.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Interface for a object that can manage the charging of the battery.
 * @version 0.1 2022-05-30 Initial version
 * @date 2022-05-30
 *
 * @copyright Copyright (c) 2022
 *
 */
#pragma once
#ifndef BASE_INCLUDE_BASE_MANAGER_CHARGE_MANAGER_H
#define BASE_INCLUDE_BASE_MANAGER_CHARGE_MANAGER_H

// System include
#include <stddef.h>
#include <stdint.h>

// User include
#include "base/sensor_base/error_code.h"

// Forward declares
typedef struct charge_manager charge_manager_t;
typedef struct charge_manager_vtable charge_manager_vtable_t;

// Helper typedefs
typedef charge_manager_t *charge_manager_handle_t;

// Callback typedefs
/**
 * @brief The callback for when a charge is started.
 * 
 * @param manager The manager that this callback originated from.
 * @param userdata Optional userdata that was passed when the callback was set.
 */
typedef void (*charge_manager_charge_started_c)(charge_manager_handle_t manager, void *userdata);

/**
 * @brief The callback for when a charge is stopped.
 * 
 * @param manager The manager that this callback originated from.
 * @param userdata Optional userdata that was passed when the callback was set.
 */
typedef void (*charge_manager_charge_stopped_c)(charge_manager_handle_t manager, void *userdata);

/**
 * @brief The callback for when a arbitration is started.
 * 
 * @param manager The manager that this callback originated from.
 * @param voltages The array of all the voltages that can be used for charging.
 * @param voltages_size The number of voltages in the array.
 * @param userdata Optional userdata that was passed when the callback was set.
 */
typedef void (*charge_manager_arbitrate_start_c)(charge_manager_handle_t manager, const uint8_t *voltages, size_t voltages_size, void *userdata);

// Virtual function typedefs
typedef error_code_t (*charge_manager_acknowledge_voltage_m)(charge_manager_handle_t manager, uint8_t voltage);

// Structs
typedef struct charge_manager_vtable
{
    charge_manager_acknowledge_voltage_m acknowledge_voltage; ///< The function to call to acknowledge a voltage being used for charging.
} charge_manager_vtable_t;

/**
 * @brief Represents the interface to a object that can manage a collection of sensors.
 *
 */
typedef struct charge_manager
{
    charge_manager_vtable_t vtable; ///< The virtual function table to use.
    charge_manager_charge_stopped_c callback_charge_stopped;
    void *callback_charge_stopped_userdata;
    charge_manager_charge_started_c callback_charge_started;
    void *callback_charge_started_userdata;
    charge_manager_arbitrate_start_c callback_arbitrate_started;
    void *callback_arbitrate_started_userdata;
} charge_manager_t;

// Public functions

/**
 * @brief Constructs the base for the charge manager.
 *
 * @param manager The manager to initialize.
 * @return error_code_t The success code of initializing the manager.
 */
extern error_code_t charge_manager_ctor(charge_manager_handle_t manager);

/**
 * @brief Destructs the given manager and frees any memory if needed.
 *
 * @param manager The manager to de-init.
 */
extern void charge_manager_dtor(charge_manager_handle_t manager);

/**
 * @brief Set the callback that is called when the charging is stopped.
 *
 * @param manager The manager to set the callback on.
 * @param callback The new callback (NULL if the callback is to be disabled).
 * @param userdata Optional user data to pass to callback when called.
 * @return error_code_t The success code setting the new callback.
 */
extern error_code_t charge_manager_set_charge_stopped(charge_manager_handle_t manager, charge_manager_charge_started_c callback, void *userdata);

/**
 * @brief Set the callback that is called when the charging starts.
 *
 * @param manager The manage to set the callback on.
 * @param callback The new callback (NULL if the callback is to be disabled).
 * @param userdata Optional user data to pass to callback when called.
 * @return error_code_t The success code setting the new callback.
 */
extern error_code_t charge_manager_set_charge_started(charge_manager_handle_t manager, charge_manager_charge_stopped_c callback, void *userdata);

/**
 * @brief Set the callback that is called when the voltage arbitration starts.
 *
 * @param manager The manage to set the callback on.
 * @param callback The new callback (NULL if the callback is to be disabled).
 * @param userdata Optional user data to pass to callback when called.
 * @return error_code_t The success code setting the new callback.
 */
extern error_code_t charge_manager_set_arbitrate_started(charge_manager_handle_t manager, charge_manager_arbitrate_start_c callback, void *userdata);

// Public virtual functions

/**
 * @brief Acknowledges to the station that a certain voltage should be used for charging.
 *
 * @param manager The manager to use for acknowledging.
 * @param voltage The voltage to use.
 * @return error_code_t The success code for acknowledging the voltage.
 */
extern error_code_t charge_manager_acknowledge_voltage_vcall(charge_manager_handle_t manager, uint8_t voltage);

#endif // BASE_INCLUDE_BASE_MANAGER_CHARGE_MANAGER_H
