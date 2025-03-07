/**
 * @file sensor_value_packet.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation of the sensor value packet object.
 * @version 0.1 2022-05-25 Initial empty version.
 * @version 0.2 2022-06-08 Implemented actual storing and also parser/formatters for external binary storage.
 * @version 0.3 2022-06-10 Added get_time to retrieve the timestamp in the packet.
 * @version 0.4 2022-06-22 Removed to_binary, from_binary and get_binary size and replaced with get_datapoint and get_datapoint_count.
 * @version 0.5 2022-06-22 Bugfix where get_datapoint didn't reach the current index as it was never incremented.
 * @date 2022-06-22
 *
 * @copyright Copyright (c) 2022
 *
 */
// System include
#include <stdint.h>
#include <string.h>

// User include
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor_value.h"
#include "base/sensor_base/sensor_metric.h"
#include "base/sensor_base/sensor.h"
#include "base/sensor_base/time_util.h"
#include "base/storage/sensor_value_packet.h"

// Forward declare
typedef struct storage_packet storage_packet_t;

// Typedefs
typedef packet_t *packet_handle_t;
typedef storage_packet_t *storage_packet_handle_t;

// Structs
typedef struct packet
{
    int index;
    sensor_instance_t instance;
    sensor_metric_t metric;
    sensor_value_t value;
    packet_handle_t next;
} packet_t;

// Public functions

extern error_code_t sensor_value_packet_ctor(sensor_value_packet_handle_t handle)
{
    handle->packets = NULL;
    handle->time = 0;
    handle->date = 0;
    handle->packet_count = 0;
    handle->index = 0;
    return ERROR_CODE_OK;
}

extern void sensor_value_packet_dtor(sensor_value_packet_handle_t handle)
{
    if (IS_VALID_HANDLE(handle))
    {
        packet_handle_t packet = handle->packets;
        while (packet != NULL)
        {
            packet_handle_t current_handle = packet;
            packet = packet->next;
            free(current_handle);
        }
    }
}

extern error_code_t sensor_value_packet_set_time(sensor_value_packet_handle_t handle, time_stamp_t time)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    handle->time = time;
    return ERROR_CODE_OK;
}

extern error_code_t sensor_value_packet_set_date_time(sensor_value_packet_handle_t handle, time_stamp_t time, int64_t date, int32_t epoch)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    handle->time = time;
    handle->date = date;
    handle->epoch = epoch;
    return ERROR_CODE_OK;
}

extern error_code_t sensor_value_packet_get_time(sensor_value_packet_handle_t handle, time_stamp_t *time)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_NOT_NULL(time, ERROR_CODE_INVALID_ARG);
    *time = handle->time;
    return ERROR_CODE_OK;
}

extern error_code_t sensor_value_packet_get_date(sensor_value_packet_handle_t handle, int64_t *date)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_NOT_NULL(date, ERROR_CODE_INVALID_ARG);
    *date = handle->date;
    return ERROR_CODE_OK;
}

extern error_code_t sensor_value_packet_get_epoch(sensor_value_packet_handle_t handle, int32_t *epoch)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_NOT_NULL(epoch, ERROR_CODE_INVALID_ARG);
    *epoch = handle->epoch;
    return ERROR_CODE_OK;
}

extern error_code_t sensor_value_packet_add_value(sensor_value_packet_handle_t handle, sensor_instance_t instance, sensor_metric_t metric, sensor_value_t value)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    packet_handle_t new_packet = (packet_handle_t)malloc(sizeof(packet_t));
    ERROR_CODE_CHECK_NOT_NULL(new_packet, ERROR_CODE_MEMORY_ALLOC_FAIL);
    new_packet->instance = instance;
    new_packet->metric = metric;
    new_packet->value = value;
    new_packet->next = NULL;
    if (handle->packets == NULL)
    {
        handle->packets = new_packet;
    }
    else
    {
        packet_handle_t packet = handle->packets;
        while (packet->next != NULL)
        {
            packet = packet->next;
        }
        packet->next = new_packet;
    }
    handle->packet_count++;
    return ERROR_CODE_OK;
}

extern error_code_t sensor_value_packet_get_datapoint(sensor_value_packet_handle_t handle, sensor_metric_t metricToFind, sensor_instance_t *instance, sensor_value_t *value)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_NOT_NULL(instance, ERROR_CODE_INVALID_ARG);
    ERROR_CODE_CHECK_NOT_NULL(value, ERROR_CODE_INVALID_ARG);
    packet_handle_t packet = handle->packets;
    while (packet != NULL && packet->metric != metricToFind)
    {
        packet = packet->next;
    }
    if (packet == NULL)
    {
        ESP_LOGE("PAC", "packet not found");
        return ERROR_CODE_NOT_FOUND;
    }
    *instance = packet->instance;
    *value = packet->value;
    return ERROR_CODE_OK;
}

extern error_code_t sensor_value_packet_get_datapoint_count(sensor_value_packet_handle_t handle, uint8_t *count)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_NOT_NULL(count, ERROR_CODE_INVALID_ARG);
    *count = handle->packet_count;
    return ERROR_CODE_OK;
}
