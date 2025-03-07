/**
 * @file static_tsensor_manager.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation of the sensor manager that can manage a couple of sensors at a time.
 * @version 0.1 2022-05-31 Initial version
 * @date 2022-05-31
 * 
 * @copyright Copyright (c) 2022
 * 
 */

// System includes
#include <stddef.h>
#include <stdbool.h>
#include <string.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor.h"
#include "base/managers/sensor_manager.h"
#include "managers/static_sensor_manager.h"

// Public functions

extern error_code_t static_sensor_manager_ctor(static_sensor_manager_handle_t manager)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    ERROR_CODE_CHECK_RETURN(sensor_manager_ctor(&manager->super));
    manager->super.vtable.add_sensor = (sensor_manager_add_sensor_m)static_sensor_manager_add_sensor;
    manager->super.vtable.all_done= (sensor_manager_all_done_m)static_sensor_manager_all_done;
    manager->super.vtable.do_fast = (sensor_manager_do_fast_m)static_sensor_manager_do_fast;
    manager->super.vtable.mark_done = (sensor_manager_mark_done_m)static_sensor_manager_mark_done;
    manager->super.vtable.start_slow = (sensor_manager_start_slow_m)static_sensor_manager_start_slow;
    manager->sensors_in_use = 0;
    for (size_t i = 0; i < SENSOR_COLLECTION_MANAGER_MAX_SENSOR_COUNT; i++)
    {
        manager->sensors[i] = NULL; 
        manager->sensors_done[i] = false;
    }
    return ERROR_CODE_OK;
}

extern void static_sensor_manager_dtor(static_sensor_manager_handle_t manager)
{
    if (IS_VALID_HANDLE(manager))
    {
        manager->sensors_in_use = 0;
        memset(manager->sensors, 0, sizeof(manager->sensors));
        memset(manager->sensors_done, 0, sizeof(manager->sensors_done));
        sensor_manager_dtor((sensor_manager_handle_t) manager);
    }
}

// Public virtual functions

extern error_code_t static_sensor_manager_add_sensor(static_sensor_manager_handle_t manager, sensor_handle_t sensor)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    if (manager->sensors_in_use == SENSOR_COLLECTION_MANAGER_MAX_SENSOR_COUNT)
    {
        return ERROR_CODE_OUT_OF_MEMORY;
    }
    manager->sensors[manager->sensors_in_use] = sensor;
    manager->sensors_done[manager->sensors_in_use] = false;
    manager->sensors_in_use++;
    return ERROR_CODE_OK;
}

extern error_code_t static_sensor_manager_do_fast(static_sensor_manager_handle_t manager, QueueHandle_t queue)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    ERROR_CODE_CHECK_VALID_FREERTOS_HANDLE(queue);
    
    for(size_t i = 0; i < manager->sensors_in_use; i++)
    {
        ERROR_CODE_CHECK_RETURN(sensor_do_fast_work_vcall(manager->sensors[i], queue));
    }
    return ERROR_CODE_OK;
}

extern error_code_t static_sensor_manager_start_slow(static_sensor_manager_handle_t manager, QueueHandle_t queue)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    ERROR_CODE_CHECK_VALID_FREERTOS_HANDLE(queue);
    for(size_t i = 0; i < manager->sensors_in_use; i++)
    {
        ERROR_CODE_CHECK_RETURN(sensor_start_slow_vcall(manager->sensors[i], queue));
    }
    return ERROR_CODE_OK;
}

extern error_code_t static_sensor_manager_mark_done(static_sensor_manager_handle_t manager, sensor_handle_t sensor)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    bool found = false;
    for(size_t i = 0; i < manager->sensors_in_use; i++)
    {
        if (manager->sensors[i] == sensor)
        {
            manager->sensors_done[i] = true;
            found = true;
        }
    }
    return found ? ERROR_CODE_OK : ERROR_CODE_NOT_FOUND;
}

extern error_code_t static_sensor_manager_all_done(static_sensor_manager_handle_t manager, bool *done)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    ERROR_CODE_CHECK_NOT_NULL(done, ERROR_CODE_INVALID_ARG);
    bool all_true = true;
    for(size_t i = 0; i < manager->sensors_in_use; i++)
    {
        if (manager->sensors_done[i] == false)
        {
            all_true = false;
        }
    }
    *done = all_true;
    return ERROR_CODE_OK;
}
