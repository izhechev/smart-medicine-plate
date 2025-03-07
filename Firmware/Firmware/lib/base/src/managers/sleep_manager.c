/**
 * @file sleep_manager.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation of some of the abstract calls for a sensor.
 * @version 0.1 2022-05-30 Initial version
 * @version 0.2 2022-06-21 Marked set_interval and go_to_sleep as extern.
 * @date 2022-06-21

 *
 * @copyright Copyright (c) 2022
 *
 */

// System includes
#include <stdlib.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/time_util.h"
#include "base/managers/sleep_manager.h"

// Public functions

extern error_code_t sleep_manager_ctor(sleep_manager_handle_t manager)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    manager->vtable.set_interval = NULL;
    manager->vtable.go_to_sleep = NULL;
    return ERROR_CODE_OK;
}

// Public virtual functions

extern error_code_t sleep_manager_set_sleep_interval_vcall(sleep_manager_handle_t manager, time_duration_ms_t interval)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    ERROR_CODE_CHECK_NOT_NULL(manager->vtable.set_interval, ERROR_CODE_INVALID_FUNCTION_CALL);
    return manager->vtable.set_interval(manager, interval);
}

extern error_code_t sleep_manager_go_to_sleep_vcall(sleep_manager_handle_t manager)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    ERROR_CODE_CHECK_NOT_NULL(manager->vtable.go_to_sleep, ERROR_CODE_INVALID_FUNCTION_CALL);
    return manager->vtable.go_to_sleep(manager);
}
