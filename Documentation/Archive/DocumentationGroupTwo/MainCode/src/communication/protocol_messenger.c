/**
 * @file protocol_messenger.c
 * @author Jorrit van Triest
 * @author Giel Willemsen
 * @brief Implementation of a messenger that can process data into messages.
 * @version 0.1 2022-06-22 Initial version
 * @version 0.2 2022-06-23 Actually take timestamp from message and not the now timestamp.
 * @date 2022-06-23
 *
 * @copyright Copyright (c) 2022
 *
 */

// System includes
#include <time.h>
#include <sys/time.h>
#include <string.h>

// User includes
#include "base/error_code.h"
#include "base/communication/messenger.h"
#include "communication/protocol_messenger.h"

// Macros
#define MAX_TOPIC_LENGTH 100
#define MAX_PAYLOAD_LENGTH 300

// Private function declarations
static error_code_t send_sensor_value(connection_handle_t connection, const char *imei, time_stamp_t timestamp, sensor_instance_t instance, sensor_metric_t metric, sensor_value_t value);

// Static globals
static const char* TAG = "PROTO";

// public functions

extern error_code_t protocol_messenger_ctor(protocol_messenger_handle_t messenger, connection_handle_t connection, const char *imei)
{
    ERROR_CODE_CHECK_VALID_HANDLE(messenger);
    ERROR_CODE_CHECK_NOT_NULL(connection, ERROR_CODE_INVALID_ARG);
    ERROR_CODE_CHECK_NOT_NULL(imei, ERROR_CODE_INVALID_ARG);
    ERROR_CODE_CHECK_RETURN(messenger_ctor(&messenger->super));
    if (strlen(imei) > IMEI_MAX_LENGTH)
    {
        return ERROR_CODE_INVALID_ARG;
    }
    messenger->connection = connection;
    strncpy(messenger->imei, imei, IMEI_MAX_LENGTH + 1);
    messenger->super.vtable.send_message = (messenger_send_message_m)protocol_messenger_send_message;
    return ERROR_CODE_OK;
}

extern void protocol_messenger_dtor(protocol_messenger_handle_t messenger)
{
    if (IS_VALID_HANDLE(messenger))
    {
        memset(messenger->imei, 0, IMEI_MAX_LENGTH);
        messenger->connection = NULL;
        messenger_dtor(&messenger->super);
    }
}

extern error_code_t protocol_messenger_send_message(protocol_messenger_handle_t messenger, sensor_value_packet_handle_t packet)
{
    ERROR_CODE_CHECK_VALID_HANDLE(messenger);

    time_stamp_t timestamp = 0;
    ERROR_CODE_CHECK_RETURN_LOG_E(sensor_value_packet_get_time(packet, &timestamp), TAG, "Failed to get time from message that needed sending. RC: %u.", (int)__err);

    uint8_t count = 0;
    ERROR_CODE_CHECK_RETURN_LOG_E(sensor_value_packet_get_datapoint_count(packet, &count), TAG, "Failed to get point count from message that needed sending. RC: %u.", (int)__err);
    for (uint8_t i = 0; i < count; i++)
    {
        sensor_instance_t instance = 0;
        sensor_metric_t metric = (sensor_metric_t)0;
        sensor_value_t value = {0};
        ERROR_CODE_CHECK_RETURN_LOG_E(sensor_value_packet_get_datapoint(packet, i, &instance, &metric, &value), TAG, "Failed to retrieve datapoint of index: %u with RC: %u.", i, (int)__err);
        ERROR_CODE_CHECK_RETURN_LOG_E(send_sensor_value(messenger->connection, messenger->imei, timestamp, instance, metric, value), TAG, "Failed to send sensor value. RC: %u.", (int)__err);
    }
    return ERROR_CODE_OK;
}

static error_code_t send_sensor_value(connection_handle_t connection, const char *imei, time_stamp_t timestamp, sensor_instance_t instance, sensor_metric_t metric, sensor_value_t value)
{
    sensor_value_type_t metric_type = (sensor_value_type_t)0;
    ERROR_CODE_CHECK_RETURN(sensor_metric_get_value_type(metric, &metric_type));

    char topic_buffer[MAX_TOPIC_LENGTH] = {0};
    char payload_buffer[MAX_PAYLOAD_LENGTH] = {0};
    const char *topic_template = "plate/%s/sensors/%s/%u\0";
    const char *time_template = "%Y-%m-%dT%H-%M-%SZ;";

    snprintf(topic_buffer, MAX_TOPIC_LENGTH, topic_template, imei, sensor_metric_to_string(metric), instance);

    time_t rawtime = (time_t) (timestamp / 1000); // time_t is in seconds while timestamp is in MS.
    struct tm *time;
    time = gmtime(&rawtime);

    size_t str_pos = strftime(payload_buffer, MAX_PAYLOAD_LENGTH, time_template, time);
    char *print_start = payload_buffer + str_pos;
    size_t left_size = MAX_PAYLOAD_LENGTH - str_pos;

    // A little trick I know with macros and strings.
    // If you put multiple "" behind each other the compiler will make one big "" from it.
    // If you use this with a 2 layer macro (1 layer to actually stringify, but because value expansion
    // only takes place on parameter substitution you need a extra macro layer) then you can create a
    // printf who's %s gets a precision modifier that is exactly the length of the IMEI_MAX_LENGTH.
    // So the printf prints never more than can fit in the buffer (in case the buffer ever ends up not
    // being null terminated).
#define X1(x) #x
#define X(x) X1(x)
    const char *imei_format = "%." X(IMEI_MAX_LENGTH) "s";
#undef X
#undef X1
    switch (metric_type)
    {
    case SENSOR_VALUE_TYPE_INTEGER:
        str_pos += snprintf(print_start, left_size, "%ui", value.integer);
        break;
    case SENSOR_VALUE_TYPE_DOUBLE:
        str_pos += snprintf(print_start, left_size, "%f", value.decimal.value);
        break;
    case SENSOR_VALUE_TYPE_TIME:
        str_pos += snprintf(print_start, left_size, "%lldi", value.time);
        break;
    case SENSOR_VALUE_TYPE_DURATION:
        str_pos += snprintf(print_start, left_size, "%ui", value.duration);
        break;
    case SENSOR_VALUE_TYPE_STRING:

        str_pos += snprintf(print_start, left_size, imei_format, value.string);
        break;
    default:
        return ERROR_CODE_INTERNAL_FAILURE;
        break;
    }
    backend_message_t msg = {0};
    ERROR_CODE_CHECK_RETURN(backend_message_ctor_static(&msg, topic_buffer, (uint8_t *)payload_buffer, str_pos));
    ERROR_CODE_CHECK_RETURN(connection_send_message_vcall(connection, &msg));
    ESP_LOGI("PROTO", "Sending message on topic: %s with payload: %s", topic_buffer, payload_buffer);
    backend_message_dtor(&msg);
    return ERROR_CODE_OK;
}
