/**
 * @file connection.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Abstract communication interface definition.
 * @version 0.1 2022-05-25 Initial version
 * @date 2022-05-25
 *
 * @copyright Copyright (c) 2022
 *
 */
#pragma once
#ifndef BASE_INCLUDE_BASE_CONNECTION_H
#define BASE_INCLUDE_BASE_CONNECTION_H

// System includes

// User includes
#include "base/sensor_base/error_code.h"
#include "base/communication/backend_message.h"

// Forward declare
typedef struct connection connection_t;
typedef struct connection_vtable connection_vtable_t;

// Helper typedefs
typedef connection_t *connection_handle_t;

// Enums
/**
 * @brief The different states a connection can be in with regards to being connected or not.
 * 
 */
typedef enum connection_state
{
    CONNECTION_STATE_CONNECTED,     ///< The connection is ready and connected
    CONNECTION_STATE_DISCONNECTED,  ///< The connection is not ready and disconnected.
    CONNECTION_STATE_CONNECTING,    ///< The connection is not ready and but the connecting is in progress.
    CONNECTION_STATE_UNINITED,      ///< The connection is not started yet.
} connection_state_t;

// Callbacks
typedef error_code_t (*connection_message_received_c)(connection_handle_t sender, const backend_message_t *msg);

// Virtual function typedefs
typedef error_code_t (*connection_start_connect_to_network_m)(connection_handle_t connection);
typedef error_code_t (*connection_get_connection_state_m)(connection_handle_t connection, connection_state_t *state);
typedef error_code_t (*connection_send_message_m)(connection_handle_t connection, const backend_message_t *message);
typedef error_code_t (*connection_set_message_received_callback_m)(connection_handle_t connection, connection_message_received_c callback);

// Structs

typedef struct connection_vtable
{
    connection_start_connect_to_network_m start_connect_to_network;   ///< Method to call to start connecting to the network.
    connection_get_connection_state_m get_state;                      ///< Method to call to retrieve the current connection state.
    connection_send_message_m send_message;                           ///< Method to call to send a message to backend.
    connection_set_message_received_callback_m set_received_callback; ///< Method to call when a message is received.
    long long int imei;
} connection_vtable_t;

/**
 * @brief Represents the abstract interface to something that can act as a connection to send and receive messages.
 * 
 */
typedef struct connection
{
    connection_vtable_t vtable; ///< The vtable for this specific sensor instance.
} connection_t;

// Public functions
/**
 * @brief Initialize the given connection.
 *
 * @param handle The connection to initialize.
 * @return error_code_t The success code for initializing the communication object.
 */
extern error_code_t connection_ctor(connection_handle_t handle);

/**
 * @brief Destructs the given connection.
 *
 * @param handle The connection to cleanup.
 */
extern void connection_dtor(connection_handle_t handle);

// Virtual functions
/**
 * @brief Start connection to the network.
 *
 * @param connection The connection to use for connection.
 * @return error_code_t The success code of starting the connection handshake
 */
extern error_code_t connection_start_connect_to_network_vcall(connection_handle_t connection);

/**
 * @brief Retrieves the current connection state of this instance.
 *
 * @param connection The connection to get the state from.
 * @param state The connection state result.
 * @return error_code_t The success code of retrieving the connection state.
 */
extern error_code_t connection_get_connection_state_vcall(connection_handle_t connection, connection_state_t *state);

/**
 * @brief Attempts to send the given message to the backend.
 *
 * @param connection The connection to use.
 * @param message The message instance to send.
 * @return error_code_t The success code for sending the message.
 */
extern error_code_t connection_send_message_vcall(connection_handle_t connection, const backend_message_t *message);

/**
 * @brief Sets the callback that is called when a message is received from the backend.
 *
 * @param connection The connection to set the callback for.
 * @param callback The callback that should be called when a message is received.
 * @return error_code_t The success code for setting the callback.
 */
extern error_code_t connection_set_message_received_callback_vcall(connection_handle_t connection, connection_message_received_c callback);

#endif // BASE_INCLUDE_BASE_CONNECTION_H
