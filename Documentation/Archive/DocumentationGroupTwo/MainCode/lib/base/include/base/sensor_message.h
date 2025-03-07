/**
 * @file sensor_message.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief The container for a sensor to communicate with the main task.
 * @version 0.1 2022-05-11 Initial version.
 * @version 0.2 2022-05-11 Added sensor metric together with sensor value.
 * @version 0.3 2022-05-11 Added sensor instance number to message.
 * @version 0.4 2022-05-13 Removed double union for sensor message value.
 * @date 2022-05-13
 *
 * @copyright Copyright (c) 2022
 *
 */
#pragma once
#ifndef BASE_INCLUDE_BASE_SENSOR_MESSAGE_H
#define BASE_INCLUDE_BASE_SENSOR_MESSAGE_H

 // User includes
#include "base/sensor_value.h"
#include "base/sensor_metric.h"
#include "base/sensor.h"

// Enums

/**
 * @brief The different types of messages a sensor can send.
 *
 */
typedef enum sensor_message_type
{
    /**
     * @brief The sensor wants to give a new value.
     *
     */
    SENSOR_MESSAGE_TYPE_VALUE,

    /**
     * @brief The sensor is done sending all it sensor values.
     *
     */
     SENSOR_MESSAGE_TYPE_DONE,
} sensor_message_type_t;

// Structs

/**
 * @brief Container for a sensor value with the metric it is for.
 *
 */
typedef struct sensor_message_value
{
    /**
     * @brief The kind of sensor value.
     *
     */
    sensor_metric_t metric;

    /**
     * @brief The sensor value itself.
     *
     */
    sensor_value_t value;
} sensor_message_value_t;

/**
 * @brief A container representing a message relating to sensor values send from a sensor.
 *
 */
typedef struct sensor_message
{
    /**
     * @brief The type of the message from the sensor.
     *
     */
    sensor_message_type_t type;
    
    /**
     * @brief The origin of this sensor message.
     * 
     */
    sensor_handle_t origin;

    /**
     * @brief Contains the value for a sensor metric message if the message was of the sensor value type.
     * 
     */
    sensor_message_value_t value;
} sensor_message_t;

#endif // BASE_INCLUDE_BASE_SENSOR_MESSAGE_H
