/**
 * @file sensor_value.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief The container for the value of a sensor.
 * @version 0.1 2022-05-11 Initial version with just integer, decimal (value + precision) and time
 * @date 2022-05-11
 *
 * @copyright Copyright (c) 2022
 *
 */
#pragma once
#ifndef BASE_INCLUDE_BASE_SENSOR_VALUE_H
#define BASE_INCLUDE_BASE_SENSOR_VALUE_H

// User defines
#define SENSOR_VALUE_MAX_STRING_LENGTH 20

// System includes
#include <stdint.h>

// Enums

/**
 * @brief Different possible types that a sensor value can be.
 *
 */
typedef enum sensor_value_type
{
    SENSOR_VALUE_TYPE_INTEGER,  ///< The sensor value represents a 32-bit signed integer number.
    SENSOR_VALUE_TYPE_DOUBLE,   ///< The sensor value represents a double floating point.
    SENSOR_VALUE_TYPE_TIME,     ///< The sensor value represents a time in milliseconds since the unix-epoch.
    SENSOR_VALUE_TYPE_DURATION, ///< The sensor value represents a duration in milliseconds.
    SENSOR_VALUE_TYPE_STRING,   ///< The sensor value represents a string.
    SENSOR_VALUE_TYPE_LONG_LONG, ///< The sensor value represents a 64bit integer number.
} sensor_value_type_t;

// Structs

/**
 * @brief A container for representing a decimal value with a decimal precision.
 *
 */
typedef struct sensor_value_decimal
{
    /**
     * @brief The actual value of the decimal.
     *
     */
    double value;

    /**
     * @brief The precision of the decimal part of the value.
     *
     */
    int decimalPrecision;
} sensor_value_decimal_t;

/**
 * @brief A union for possible sensor value types.
 *
 */
typedef union sensor_value
{
    /**
     * @brief If the value is a integer, then this is the value as a signed 32-bit integer.
     *
     */
    int32_t integer;

    /**
     * @brief If the value is a decimal, then this contains the decimal (floating point) value.
     *
     */
    sensor_value_decimal_t decimal;

    /**
     * @brief If the value represents time than this is the milliseconds since the UNIX-epoch.
     *
     */
    int64_t time;

    /**
     * @brief If the value represents duration than this is the timespan in milliseconds.
     *
     */
    uint32_t duration;

    /**
     * @brief If the value represnts a string than this is the optionally null terminated string.
     *
     * @details Only null terminated if the string length is less than the entire buffer.
     *
     */
    char string[SENSOR_VALUE_MAX_STRING_LENGTH];

    /**
     * @brief If the value is a big integer, then this is the value as a signed 64-bit integer.
     *
     */
    long long int bigValue;
} sensor_value_t;

#endif // BASE_INCLUDE_BASE_SENSOR_VALUE_H
