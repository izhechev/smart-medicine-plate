/**
 * @file sensor_manager.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation for the abstract interface for something that can manage a list of sensors and coordinate the fast and slow work.
 * @version 0.1 2022-05-30 Initial version
 * @date 2022-05-30
 *
 * @copyright Copyright (c) 2022
 *
 */

// System includes
#include "freertos/FreeRTOSConfig.h"
#include "freertos/FreeRTOS.h"

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor.h"
#include "base/managers/sensor_manager.h"

// Public functions

extern error_code_t sensor_manager_ctor(sensor_manager_handle_t manager)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    manager->vtable.add_sensor = NULL;
    manager->vtable.do_fast = NULL;
    manager->vtable.start_slow = NULL;
    return ERROR_CODE_OK;
}

extern void sensor_manager_dtor(sensor_manager_handle_t manager)
{
    if (IS_VALID_HANDLE(manager))
    {
        manager->vtable.add_sensor = NULL;
        manager->vtable.do_fast = NULL;
        manager->vtable.start_slow = NULL;
    }
}

// Public virtual functions

extern error_code_t sensor_manager_add_sensor_vcall(sensor_manager_handle_t manager, sensor_handle_t sensor)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    ERROR_CODE_CHECK_NOT_NULL(manager->vtable.add_sensor, ERROR_CODE_INVALID_FUNCTION_CALL);
    return manager->vtable.add_sensor(manager, sensor);
}

extern error_code_t sensor_manager_do_fast_vcall(sensor_manager_handle_t manager, QueueHandle_t queue)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    ERROR_CODE_CHECK_VALID_FREERTOS_HANDLE(queue);
    ERROR_CODE_CHECK_NOT_NULL(manager->vtable.do_fast, ERROR_CODE_INVALID_FUNCTION_CALL);
    return manager->vtable.do_fast(manager, queue);
}

extern error_code_t sensor_manager_start_slow_vcall(sensor_manager_handle_t manager, QueueHandle_t queue)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    ERROR_CODE_CHECK_VALID_FREERTOS_HANDLE(queue);
    ERROR_CODE_CHECK_NOT_NULL(manager->vtable.start_slow, ERROR_CODE_INVALID_FUNCTION_CALL);
    return manager->vtable.start_slow(manager, queue);
}
extern error_code_t sensor_manager_mark_done_vcall(sensor_manager_handle_t manager, sensor_handle_t sensor)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    ERROR_CODE_CHECK_NOT_NULL(manager->vtable.mark_done, ERROR_CODE_INVALID_FUNCTION_CALL);
    return manager->vtable.mark_done(manager, sensor);
}

extern error_code_t sensor_manager_all_done_vcall(sensor_manager_handle_t manager, bool *done)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    ERROR_CODE_CHECK_NOT_NULL(done, ERROR_CODE_INVALID_ARG);
    ERROR_CODE_CHECK_NOT_NULL(manager->vtable.all_done, ERROR_CODE_INVALID_FUNCTION_CALL);
    return manager->vtable.all_done(manager, done);
}
