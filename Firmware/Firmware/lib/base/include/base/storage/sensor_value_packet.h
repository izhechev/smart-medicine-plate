/**
 * @file sensor_value_packet.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Container to store sensor values in for a specific time stamp.
 * @version 0.1 2022-05-25 Public definitions but no implementation yet.
 * @version 0.2 2022-06-08 Implemented actual storing and also parser/formatters for external binary storage.
 * @version 0.3 2022-06-10 Added get_time to retrieve the timestamp in the packet.
 * @version 0.4 2022-06-15 Removed to_binary, from_binary and get_binary size and replaced with get_datapoint and get_datapoint_count.
 * @date 2022-06-15
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once
#ifndef BASE_INCLUDE_BASE_STORAGE_SENSOR_VALUE_PACKET_H
#define BASE_INCLUDE_BASE_STORAGE_SENSOR_VALUE_PACKET_H

// System include
#include <stdint.h>

// User include
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor_value.h"
#include "base/sensor_base/sensor_metric.h"
#include "base/sensor_base/sensor.h"
#include "base/sensor_base/time_util.h"

// Forward declare
typedef struct sensor_value_packet sensor_value_packet_t;

// Helper typedefs
typedef sensor_value_packet_t *sensor_value_packet_handle_t;
typedef struct packet packet_t;

// Enum

// Structs
/**
 * @brief Represent a set of sensor values and a timestamp that needs to be send to the backend.
 * 
 */
typedef struct sensor_value_packet
{
    packet_t* packets;
    time_stamp_t time;
    // This epoch is since 1 jan 2024
    int32_t epoch;
    int64_t date;
    size_t packet_count;
    int index;
} sensor_value_packet_t;

// Public functions

/**
 * @brief Constructs the given sensor value packet.
 * 
 * @param handle The packet to construct.
 * @return error_code_t The result code for constructing the packet.
 */
extern error_code_t sensor_value_packet_ctor(sensor_value_packet_handle_t handle);

/**
 * @brief Destructs the given sensor value packet and free any related memory.
 * 
 * @param handle The packet to destruct.
 */
extern void sensor_value_packet_dtor(sensor_value_packet_handle_t handle);

/**
 * @brief Sets the timestamp for when the measurement of the sensor values was.
 * 
 * @param handle The packet to set the timestamp for.
 * @param time The timestamp that the sensor values were recorded.
 * @return error_code_t The result code for setting the timestamp on the packet.
 */
extern error_code_t sensor_value_packet_set_time(sensor_value_packet_handle_t handle, time_stamp_t time);

/**
 * @brief Sets the timestamp for when the measurement of the sensor values was.
 * 
 * @param handle The packet to set the timestamp for.
 * @param time The timestamp that the sensor values were recorded.
 * @return error_code_t The result code for setting the timestamp on the packet.
 */
extern error_code_t sensor_value_packet_set_date_time(sensor_value_packet_handle_t handle, time_stamp_t time, int64_t date, int32_t epoch);

/**
 * @brief Retrieves the time set for the packet.
 * 
 * @param handle The packet to get the timestamp from.
 * @param time The time that was set in the packet.
 * @return error_code_t The result code retrieving the timestamp of the packet.
 */
extern error_code_t sensor_value_packet_get_time(sensor_value_packet_handle_t handle, time_stamp_t* time);

/**
 * @brief Retrieves the date set for the packet.
 * 
 * @param handle The packet to get the date from.
 * @param time The date that was set in the packet.
 * @return error_code_t The result code retrieving the date of the packet.
 */
extern error_code_t sensor_value_packet_get_date(sensor_value_packet_handle_t handle, int64_t *date);

/**
 * @brief Retrieves the epoch set for the packet.
 * 
 * @param handle The packet to get the epoch from.
 * @param time The epoch that was set in the packet.
 * @return error_code_t The result code retrieving the epoch of the packet.
 */
extern error_code_t sensor_value_packet_get_epoch(sensor_value_packet_handle_t handle, int32_t *epoch);

/**
 * @brief Adds a sensor value to the packet to be send at some point.
 * 
 * @param handle The packet to add the value to.
 * @param instance The sensor instance this value came from.
 * @param metric The metric type of this value.
 * @param value The measured value of the sensor to add to the packet.
 * @return error_code_t The success code for adding a new value to the packet.
 */
extern error_code_t sensor_value_packet_add_value(sensor_value_packet_handle_t handle, sensor_instance_t instance, sensor_metric_t metric, sensor_value_t value);

/**
 * @brief Retrieve the values of the index'th data point that was added.
 * 
 * @param handle The packet to check in.
 * @param index The index of the packet (max is get_count() - 1).
 * @param instance The instance to store the instance of the found data point in.
 * @param metric The metric to store the datapoint's metric in.
 * @param value The value to store the datapoint's value in.
 * @return error_code_t The success code of retrieving the datapoint at index.
 */
extern error_code_t sensor_value_packet_get_datapoint(sensor_value_packet_handle_t handle, sensor_metric_t metricToFind, sensor_instance_t *instance, sensor_value_t *value);

/**
 * @brief Retrieve the total number of data points. Is also the maximum index + 1
 * 
 * @param handle The packet to get the count for.
 * @param count The instance to store the number of data points in.
 * @return error_code_t The success code of retrieving the data point count.
 */
extern error_code_t sensor_value_packet_get_datapoint_count(sensor_value_packet_handle_t handle, uint8_t* count);

#endif // BASE_INCLUDE_BASE_STORAGE_SENSOR_VALUE_PACKET_H
