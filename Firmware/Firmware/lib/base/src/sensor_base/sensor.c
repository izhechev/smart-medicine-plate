/**
 * @file sensor.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation of some of the abstract calls for a sensor.
 * @version 0.1 2022-05-10 Initial version with do_fast, get supported metrics, go to sleep and start slow.
 * @version 0.2 2022-05-11 Made the vtable a pointer so now only 1 vtable per type is needed instead of a vtable copy per sensor instance.
 * @version 0.3 2022-05-11 Added sensor instance number to part of the base.
 * @version 0.4 2022-05-15 Reversed V0.2 because that means that when the UV sensor changes the vtable it also changes for the Battery sensor.
 * @version 0.5 2022-05-15 Addition of get threshold supported and set threshold value methods.
 * @date 2022-05-15
 *
 * @copyright Copyright (c) 2022
 *
 */
// System includes
#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor_metric.h"
#include "base/sensor_base/sensor.h"

// Public functions

extern error_code_t sensor_ctor(sensor_handle_t sensor, sensor_instance_t instance)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    sensor->vtable.do_fast = NULL;
    sensor->vtable.get_metrics = NULL;
    sensor->vtable.get_thresholds = NULL;
    sensor->vtable.go_to_sleep = NULL;
    sensor->vtable.set_threshold = NULL;
    sensor->vtable.start_slow = NULL;
    sensor->instance = instance;
    return ERROR_CODE_OK;
}

extern void sensor_dtor(sensor_handle_t sensor)
{
    if (IS_VALID_HANDLE(sensor))
    {
        sensor->vtable.do_fast = NULL;
        sensor->vtable.get_metrics = NULL;
        sensor->vtable.get_thresholds = NULL;
        sensor->vtable.go_to_sleep = NULL;
        sensor->vtable.set_threshold = NULL;
        sensor->vtable.start_slow = NULL;
        sensor->instance = 0;
    }
}

extern error_code_t sensor_get_instance(sensor_handle_t sensor, sensor_instance_t *instance)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    ERROR_CODE_CHECK_NOT_NULL(instance, ERROR_CODE_INVALID_ARG);

    *instance = sensor->instance;
    return ERROR_CODE_OK;
}

extern error_code_t sensor_get_supported_sensor_metrics_vcall(sensor_handle_t sensor, sensor_metric_t *metrics)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);

    if (sensor->vtable.get_metrics == NULL)
    {
        return ERROR_CODE_INVALID_FUNCTION_CALL;
    }
    else
    {
        return sensor->vtable.get_metrics(sensor, metrics);
    }
}

extern error_code_t sensor_start_slow_vcall(sensor_handle_t sensor, QueueHandle_t queue)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    ERROR_CODE_CHECK_VALID_FREERTOS_HANDLE(queue);

    if (sensor->vtable.start_slow == NULL)
    {
        return ERROR_CODE_INVALID_FUNCTION_CALL;
    }
    else
    {
        return sensor->vtable.start_slow(sensor, queue);
    }
}

extern error_code_t sensor_do_fast_work_vcall(sensor_handle_t sensor, QueueHandle_t queue)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    ERROR_CODE_CHECK_VALID_FREERTOS_HANDLE(queue);

    if (sensor->vtable.do_fast == NULL)
    {
        return ERROR_CODE_INVALID_FUNCTION_CALL;
    }
    else
    {
        return sensor->vtable.do_fast(sensor, queue);
    }
}

extern error_code_t sensor_go_to_sleep_vcall(sensor_handle_t sensor)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);

    if (sensor->vtable.go_to_sleep == NULL)
    {
        return ERROR_CODE_INVALID_FUNCTION_CALL;
    }
    else
    {
        return sensor->vtable.go_to_sleep(sensor);
    }
}
extern error_code_t sensor_get_threshold_supported_vcall(sensor_handle_t sensor, sensor_metric_t *metrics)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    ERROR_CODE_CHECK_NOT_NULL(metrics, ERROR_CODE_INVALID_ARG);

    if (sensor->vtable.get_thresholds == NULL)
    {
        return ERROR_CODE_INVALID_FUNCTION_CALL;
    }
    else
    {
        return sensor->vtable.get_thresholds(sensor, metrics);
    }
}

extern error_code_t sensor_set_threshold_value_vcall(sensor_handle_t sensor, sensor_metric_t metric, sensor_value_t value)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);

    if (sensor->vtable.set_threshold == NULL)
    {
        return ERROR_CODE_INVALID_FUNCTION_CALL;
    }
    else
    {
        return sensor->vtable.set_threshold(sensor, metric, value);
    }
}
