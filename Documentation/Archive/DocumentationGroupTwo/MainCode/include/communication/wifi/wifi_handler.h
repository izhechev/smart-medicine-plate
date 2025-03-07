/**
 * @file wifi.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Declarations of a the module that handles configuring the WiFi connection.
 * @version 0.1 2022-06-27 Initial version 
 * @date 2022-06-27
 *
 * @copyright Copyright (c) 2022
 *
 */
#pragma once
#ifndef COMMUNICATION_WIFI_WIFI_H
#define COMMUNICATION_WIFI_WIFI_H

 // System includes
#include <freertos/FreeRTOS.h>
#include <freertos/event_groups.h>

 // User includes
#include "base/error_code.h"

// Enums
/**
 * @brief Different states that the Wifi network connection can be in.
 * 
 */
typedef enum wifi_handler_connection_state
{
    WIFI_HANDLER_CONNECTION_STATE_CONNECTING,   ///< The connection is in progress.
    WIFI_HANDLER_CONNECTION_STATE_DISCONNECTED, ///< Never tried to connect.
    WIFI_HANDLER_CONNECTION_STATE_FAILED,       ///< Attempted to connect and failed after 10 attempts.
    WIFI_HANDLER_CONNECTION_STATE_CONNECTED,    ///< Connection is successful.
} wifi_handler_connection_state_t;

// Public functions

/**
 * @brief Initializes the wifi module. Only call this init ONCE for the entire application.
 * 
 * @return error_code_t The success code for initializing the module
 */
extern error_code_t wifi_handler_init(void);

/**
 * @brief Destroys the wifi handler that was inited.
 * 
 */
extern void wifi_handler_destroy(void);

/**
 * @brief Start connecting to the network.
 * 
 * @return error_code_t The success of starting a network connection.
 */
extern error_code_t wifi_handler_start_connect(void);

/**
 * @brief Retrieves the current connection status.
 * 
 * @param state The resulting state of the connection.
 * @return error_code_t The success of retrieving the internal state of the wifi network connection.
 */
extern error_code_t wifi_handler_get_state(wifi_handler_connection_state_t* state);

/**
 * @brief Blocks until the wifi state either gets to connected, disconnected or the timeout has passed.
 * 
 * @param wait_time The maximum amount of time to wait for the state to change.
 * @param state The state that the connection finished in.
 * @return error_code_t The success of waiting for the connection state change and then returning that state is went into.
 */
extern error_code_t wifi_handler_wait_until_result(TickType_t wait_time, wifi_handler_connection_state_t* state);

#endif // COMMUNICATION_WIFI_WIFI_H
