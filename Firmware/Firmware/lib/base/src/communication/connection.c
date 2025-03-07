/**
 * @file connection.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation of the vcalls for the connection interface and the base.
 * @version 0.1 2022-05-25 Initial implementation.
 * @version 0.2 2022-05-30 Fixed missing semicolon.
 * @date 2022-05-30
 *
 * @copyright Copyright (c) 2022
 *
 */

// System includes

// User includes
#include "base/communication/connection.h"
#include "base/sensor_base/error_code.h"
#include "base/communication/backend_message.h"

#include <stdio.h>


extern error_code_t connection_ctor(connection_handle_t connection)
{
    ERROR_CODE_CHECK_VALID_HANDLE(connection);

    connection->vtable.get_state = NULL;
    connection->vtable.send_message = NULL;
    connection->vtable.set_received_callback = NULL;
    connection->vtable.start_connect_to_network = NULL;
    return ERROR_CODE_OK;
}

extern void connection_dtor(connection_handle_t connection)
{
    if (IS_VALID_HANDLE(connection))
    {
        connection->vtable.get_state = NULL;
        connection->vtable.send_message = NULL;
        connection->vtable.set_received_callback = NULL;
        connection->vtable.start_connect_to_network = NULL;
    }
}

extern error_code_t connection_start_connect_to_network_vcall(connection_handle_t connection)
{
    ERROR_CODE_CHECK_VALID_HANDLE(connection);
    if (connection->vtable.start_connect_to_network == NULL)
    {
        return ERROR_CODE_INVALID_FUNCTION_CALL;
    }
    return connection->vtable.start_connect_to_network(connection);
}

extern error_code_t connection_get_connection_state_vcall(connection_handle_t connection, connection_state_t *state)
{
    ERROR_CODE_CHECK_VALID_HANDLE(connection);
    ERROR_CODE_CHECK_NOT_NULL(state, ERROR_CODE_INVALID_ARG);
    if (connection->vtable.get_state == NULL)
    {
        return ERROR_CODE_INVALID_FUNCTION_CALL;
    }
    return connection->vtable.get_state(connection, state);
}

extern error_code_t connection_send_message_vcall(connection_handle_t connection, const backend_message_t *message)
{
    ERROR_CODE_CHECK_VALID_HANDLE(connection);
    ERROR_CODE_CHECK_NOT_NULL(message, ERROR_CODE_INVALID_ARG);
    if (connection->vtable.send_message == NULL)
    {
        return ERROR_CODE_INVALID_FUNCTION_CALL;
    }
    return connection->vtable.send_message(connection, message);
}

extern error_code_t connection_set_message_received_callback_vcall(connection_handle_t connection, connection_message_received_c callback)
{
    ERROR_CODE_CHECK_VALID_HANDLE(connection);
    if (connection->vtable.set_received_callback == NULL)
    {
        return ERROR_CODE_INVALID_FUNCTION_CALL;
    }
    return connection->vtable.set_received_callback(connection, callback);
}
