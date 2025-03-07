/**
 * @file mqtt_handler.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Declaration of a module that handles MQTT (assumes the WiFi network connection is already established).
 * @version 0.1 2022-06-27 Initial version
 * @date 2022-06-27
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#ifndef COMMUNICATION_WIFI_MQTT_HANDLER_H
#define COMMUNICATION_WIFI_MQTT_HANDLER_H

// System includes
#include <freertos/FreeRTOS.h>
#include <freertos/event_groups.h>
#include <mqtt_client.h>

// User includes
#include "base/error_code.h"

// Defines

// Forward declare
typedef struct mqtt_handler mqtt_handler_t; ///< (Instance) State data for the MQTT connection.

// Helper typedefs
typedef mqtt_handler_t* mqtt_handler_handle_t; ///< A pointer to a MQTT connection handler.

// Enums

/**
 * @brief Different connecting states the MQTT connection can be in.
 * 
 */
typedef enum mqtt_handler_connection_state
{
    MQTT_HANDLER_CONNECTION_STATE_CONNECTING,       ///< In the process of connected.
    MQTT_HANDLER_CONNECTION_STATE_DISCONNECTED,     ///< Never tried to connect.
    MQTT_HANDLER_CONNECTION_STATE_FAILED,           ///< After trying to connect the connect attempt failed (auto-reconnect will kick in every 10 seconds by default).
    MQTT_HANDLER_CONNECTION_STATE_CONNECTED,        ///< The connection is established and active.
} mqtt_handler_connection_state_t;

// Structs

/**
 * @brief (Instance) State data for the MQTT connection.
 * 
 */
typedef struct mqtt_handler
{
    esp_mqtt_client_handle_t client;
    EventGroupHandle_t event_group;
    StaticEventGroup_t event_group_data;
    bool mqtt_was_inited;
} mqtt_handler_t;

// Public functions

/**
 * @brief Initialize the given MQTT handler.
 * 
 * @param handle The handler to initialize.
 * @return error_code_t The success code for initializing the handler.
 */
extern error_code_t mqtt_handler_ctor(mqtt_handler_handle_t handle);

/**
 * @brief Destructs the given MQTT handler.
 * 
 * @param handle The handler to cleanup.
 */
extern void mqtt_handler_dtor(mqtt_handler_handle_t handle);

/**
 * @brief Start connecting to the broker. Assumes the network connection is established.
 * 
 * @param handle The MQTT connection to start.
 * @return error_code_t The success code for starting the connect attempt to the broker.
 */
extern error_code_t mqtt_handler_start_connect(mqtt_handler_handle_t handle);

/**
 * @brief Sends the given message to the broker.
 * 
 * @param handle The handler to publish the messages with.
 * @param topic The topic of the message to publish.
 * @param payload The payload itself to publish.
 * @param payload_size The length of the payload.
 * @return error_code_t The success of publishing the message.
 */
extern error_code_t mqtt_handler_send_message(mqtt_handler_handle_t handle, const char* topic, const char* payload, size_t payload_size);

/**
 * @brief Retrieves the status of the MQTT connection.
 * 
 * @param handle The MQTT connection to get the state from.
 * @param state The state that the MQTT connection is in.
 * @return error_code_t The success code of retrieving the current state.
 */
extern error_code_t mqtt_handler_get_connection_state(mqtt_handler_handle_t handle, mqtt_handler_connection_state_t* state);

/**
 * @brief Waits for the connection to be either connected or failed
 * 
 * @param handle The MQTT connection to wait for.
 * @param wait_time The maximum time to wait for the state change.
 * @param state The state that the MQTT connection ended up in.
 * @return error_code_t The success code for waiting for the state change.
 */
extern error_code_t mqtt_handler_wait_until_result(mqtt_handler_handle_t handle, TickType_t wait_time, mqtt_handler_connection_state_t* state);

#endif // COMMUNICATION_WIFI_MQTT_HANDLER_H
