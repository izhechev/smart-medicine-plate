/**
 * @file sensor_metric.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @author Manuel Haulez (m.haulez@student.fontys.nl)
 * @brief Enum for the different types of sensor metrics
 * @version 0.1 2022-05-09 Initial version (Temperature, humidity, accel XYZ)
 * @version 0.2 2022-05-11 Added UV, IMEI, Batter (ADC, Level, Time to Empty).
 * @version 0.3 2023-05-08 Added G-force, time, date
 * @date 2023-05-08
 *
 * @copyright Copyright (c) 2022
 *
 */
#pragma once
#ifndef BASE_INCLUDE_BASE_SENSOR_METRIC_H
#define BASE_INCLUDE_BASE_SENSOR_METRIC_H

// User includes
#include "sensor_value.h"
#include "error_code.h"

// Enums

/**
 * @brief The different types of metrics a sensor can provide as a bit flag.
 *
 */
typedef enum sensor_metric
{
    SENSOR_METRIC_TEMPERATURE = 0x001, ///< The sensor can provide temperature values.
    SENSOR_METRIC_HUMIDITY = 0x002, ///< The sensor can provide humidity values.
    SENSOR_METRIC_ACCEL_GFORCE = 0x003, //< The sensor can provide g-force values.
    SENSOR_METRIC_ACCEL_X = 0x004, ///< The sensor can provide acceleration for the X direction.
    SENSOR_METRIC_ACCEL_Y = 0x008, ///< The sensor can provide acceleration for the Y direction.
    SENSOR_METRIC_ACCEL_Z = 0x010, ///< The sensor can provide acceleration for the Z direction.
    SENSOR_METRIC_UV_LIGHT = 0x020, ///< The sensor can provide UV light intensity values.

    // Use a separate starting point for the battery to separate if from the 'regular' values.
    SENSOR_METRIC_BATTERY_LEVEL = 0x100, ///< The sensor can provide the battery level.
    SENSOR_METRIC_BATTERY_LEVEL_ADC = 0x110, ///< The sensor can provide the raw ADC measurement for battery voltage.
    SENSOR_METRIC_BATTER_TIME_TO_EMPTY = 0x120, ///< The sensor can provide the time to empty for the battery.

    SENSOR_METRIC_EPOCH = 0x237, ///< The sensor can provide the EPOCH  of the network connection.
    SENSOR_METRIC_DATE = 0x238,  ///< The sensor can provide the DATE  of the network connection.
    SENSOR_METRIC_TIME = 0x239, ///< The sensor can provide the TIME of the network connection.
    SENSOR_METRIC_IMEI = 0x240, ///< The sensor can provide the IMEI of the network connection.
} sensor_metric_t;

// Helper functions

/**
 * @brief Maps the given metric to a sensor value type.
 *
 * @param metric The metric to map.
 * @param value The resulting value type.
 * @return error_code_t The success of the mapping.
 */
extern error_code_t sensor_metric_get_value_type(sensor_metric_t metric, sensor_value_type_t* value);

/**
 * @brief Returns pointer to static string representing the metric name (so DON'T FREE).
 * If the metric isn't mapped a empty string ("") is returned.
 *
 * @param metric The metric to convert.
 * @return const char* The char pointer to a statically allocated string. Empty string ("") if not a valid metric.
 */
extern const char *sensor_metric_to_string(sensor_metric_t metric);

#endif // BASE_INCLUDE_BASE_SENSOR_METRIC_H
