/**
 * @file wifi_connection.h
 * @author Rolf Moerland (rolf.moerland@student.fontys.nl)
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Declaration of the connection that use Wifi.
 * @version 0.1 2022-06-24 Initial version
 * @date 2022-06-26
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef WIFI_CONNECTION_H
#define WIFI_CONNECTION_H

 // System includes
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/event_groups.h>
#include <mqtt_client.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/communication/connection.h"
#include "communication/sim_module/at_command.h"

// Defines
#define WIFI_CONNECTION_STACK_SIZE 4000
#define HOUR 60
#define DAY 24

// Forward declare
typedef struct wifi_connection wifi_connection_t;

// Helper typedefs
typedef wifi_connection_t* wifi_connection_handle_t;

// Structs
typedef struct wifi_connection
{
    connection_t super;
    EventGroupHandle_t event_group;
    StaticEventGroup_t event_group_data;
    StackType_t stack[WIFI_CONNECTION_STACK_SIZE];
    StaticTask_t task;
    TaskHandle_t task_handle;
    at_command_t coap;
    uint8_t status_code;
    long long int imei;
} wifi_connection_t;

typedef struct 
{
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;
    int timezone;
} DateTime;

// Public functions

/**
 * @brief Initialize the given wifi connection object.
 *
 * @param handle The connection to initialize.
 * @return error_code_t The success code for initializing the wifi coms object.
 */
extern error_code_t wifi_connection_ctor(wifi_connection_handle_t handle);

/**
 * @brief Destruct (and free) the given wifi connection object.
 *
 * @param handle The connection to destruct.
 */
extern void wifi_connection_dtor(wifi_connection_handle_t handle);

/**
 * @brief Blocks until the given connection has finished it's current attempt.
 *
 * @param handle The WiFi connection to wait for.
 * @return error_code_t The success code for waiting.
 */
extern error_code_t wifi_connection_wait_until_connect_finished(wifi_connection_handle_t handle);

// Public virtual functions
/**
 * @brief Start connection to the network and the server.
 *
 * @param connection The connection to start.
 * @return error_code_t The success code of starting the connection.
 */
extern error_code_t wifi_connection_start_connect_to_network(wifi_connection_handle_t connection);

/**
 * @brief Attempts to send the given message to the backend.
 *
 * @param connection The connection to use.
 * @param message The message instance to send.
 * @return error_code_t The success code for sending the message.
 */
extern error_code_t wifi_connection_send_message(wifi_connection_handle_t connection, backend_message_handle_t message);

/**
 * @brief Retrieves the current connection state of this instance.
 *
 * @param connection The connection to get the state from.
 * @param state The connection state result.
 * @return error_code_t The success code of retrieving the connection state.
 */
extern error_code_t wifi_connection_get_connection_state(wifi_connection_handle_t connection, connection_state_t* state);

extern error_code_t wifi_connection_get_ntp_values(wifi_connection_handle_t connection, int64_t* time, int64_t* date, int32_t* epoche_value);

extern error_code_t configure_deep_sleep(wifi_connection_handle_t connection);

#endif // WIFI_CONNECTION_H
