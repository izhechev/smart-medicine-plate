/**
 * @file sensor_metric.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Helpers for the enum that define the different type of sensor values a sensor can post.
 * @version 0.1 2022-05-11 Initial version that just maps current sensor metric values to a sane default for now.
 * @date 2022-05-11
 *
 * @copyright Copyright (c) 2022
 *
 */
// System includes
#include <stdlib.h>
#include <stdbool.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor_value.h"
#include "base/sensor_base/sensor_metric.h"

// Public functions

extern error_code_t sensor_metric_get_value_type(sensor_metric_t metric, sensor_value_type_t* value)
{
    if (value == NULL)
    {
        return ERROR_CODE_INVALID_ARG;
    }

    bool is_set = true;
    switch (metric)
    {
    case SENSOR_METRIC_TEMPERATURE:
        *value = SENSOR_VALUE_TYPE_DOUBLE;
        break;
    case SENSOR_METRIC_HUMIDITY:
        *value = SENSOR_VALUE_TYPE_DOUBLE;
        break;
    case SENSOR_METRIC_ACCEL_X:
        *value = SENSOR_VALUE_TYPE_DOUBLE;
        break;
    case SENSOR_METRIC_ACCEL_Y:
        *value = SENSOR_VALUE_TYPE_DOUBLE;
        break;
    case SENSOR_METRIC_ACCEL_Z:
        *value = SENSOR_VALUE_TYPE_DOUBLE;
        break;
    case SENSOR_METRIC_UV_LIGHT:
        *value = SENSOR_VALUE_TYPE_DOUBLE;
        break;
    case SENSOR_METRIC_BATTERY_LEVEL:
        *value = SENSOR_VALUE_TYPE_DOUBLE;
        break;
    case SENSOR_METRIC_BATTERY_LEVEL_ADC:
        *value = SENSOR_VALUE_TYPE_INTEGER;
        break;
    case SENSOR_METRIC_BATTER_TIME_TO_EMPTY:
        *value = SENSOR_VALUE_TYPE_DURATION;
        break;
    case SENSOR_METRIC_EPOCH:
        *value = SENSOR_VALUE_TYPE_INTEGER;
        break;
    case SENSOR_METRIC_DATE:
        *value = SENSOR_VALUE_TYPE_LONG_LONG;
        break;
    case SENSOR_METRIC_TIME:
        *value = SENSOR_VALUE_TYPE_LONG_LONG;
        break;
    case SENSOR_METRIC_IMEI:
        *value = SENSOR_VALUE_TYPE_LONG_LONG;
        break;
    default:
        is_set = false;
        break;
    }
    if (is_set)
    {
        return ERROR_CODE_OK;
    }
    else
    {
        return ERROR_CODE_INVALID_ARG;
    }
}

extern const char *sensor_metric_to_string(sensor_metric_t metric)
{
    const char *topic = "";
    switch (metric)
    {
    case SENSOR_METRIC_TEMPERATURE:
        topic = "temperature";
        break;
    case SENSOR_METRIC_HUMIDITY:
        topic = "humidity";
        break;
    case SENSOR_METRIC_ACCEL_X:
        topic = "acceleration_x";
        break;
    case SENSOR_METRIC_ACCEL_Y:
        topic = "acceleration_y";
        break;
    case SENSOR_METRIC_ACCEL_Z:
        topic = "acceleration_z";
        break;
    case SENSOR_METRIC_UV_LIGHT:
        topic = "uv_light";
        break;
    case SENSOR_METRIC_BATTERY_LEVEL:
        topic = "battery_level";
        break;
    case SENSOR_METRIC_BATTERY_LEVEL_ADC:
        topic = "battery_level_adc";
        break;
    case SENSOR_METRIC_BATTER_TIME_TO_EMPTY:
        topic = "battery_time_left";
        break;
    case SENSOR_METRIC_IMEI:
        topic = "imei";
        break;
    default:
        topic = "";
        break;
    }
    return topic;
}
