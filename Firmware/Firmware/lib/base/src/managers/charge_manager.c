/**
 * @file charge_manager.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implemetation for base calls for a interface for a object that can manage the charging of the battery.
 * @version 0.1 2022-05-30 Initial version
 * @date 2022-05-30
 *
 * @copyright Copyright (c) 2022
 *
 */

// System include
#include <stddef.h>
#include <stdint.h>

// User include
#include "base/sensor_base/error_code.h"
#include "base/managers/charge_manager.h"

// Public functions

extern error_code_t charge_manager_ctor(charge_manager_handle_t manager)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    manager->vtable.acknowledge_voltage = NULL;
    manager->callback_arbitrate_started = NULL;
    manager->callback_arbitrate_started_userdata = NULL;
    manager->callback_charge_started = NULL;
    manager->callback_charge_started_userdata = NULL;
    manager->callback_charge_stopped = NULL;
    manager->callback_charge_stopped_userdata = NULL;
    return ERROR_CODE_OK;
}

extern void charge_manager_dtor(charge_manager_handle_t manager)
{
    if (IS_VALID_HANDLE(manager))
    {
        manager->vtable.acknowledge_voltage = NULL;
        manager->callback_arbitrate_started = NULL;
        manager->callback_arbitrate_started_userdata = NULL;
        manager->callback_charge_started = NULL;
        manager->callback_charge_started_userdata = NULL;
        manager->callback_charge_stopped = NULL;
        manager->callback_charge_stopped_userdata = NULL;
    }
}

extern error_code_t charge_manager_set_charge_stopped(charge_manager_handle_t manager, charge_manager_charge_started_c callback, void *userdata)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    manager->callback_charge_stopped = callback;
    manager->callback_charge_stopped_userdata = userdata;
    return ERROR_CODE_OK;
}

extern error_code_t charge_manager_set_charge_started(charge_manager_handle_t manager, charge_manager_charge_stopped_c callback, void *userdata)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    manager->callback_charge_started = callback;
    manager->callback_charge_started_userdata = userdata;
    return ERROR_CODE_OK;
}

extern error_code_t charge_manager_set_arbitrate_started(charge_manager_handle_t manager, charge_manager_arbitrate_start_c callback, void *userdata)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    manager->callback_arbitrate_started = callback;
    manager->callback_arbitrate_started_userdata = userdata;
    return ERROR_CODE_OK;
}

// Public virtual functions

extern error_code_t charge_manager_acknowledge_voltage_vcall(charge_manager_handle_t manager, uint8_t voltage)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    ERROR_CODE_CHECK_NOT_NULL(manager->vtable.acknowledge_voltage, ERROR_CODE_INVALID_FUNCTION_CALL);
    return manager->vtable.acknowledge_voltage(manager, voltage);
}
