/**
 * @file protocol_messenger.h
 * @author Jorrit van Triest
 * @author Giel Willemsen
 * @brief Implementation of a messenger that can process data into messages.
 * @version 0.1 2022-06-22 Initial version
 * @date 2022-06-22
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once
#ifndef COMMUNICATION_PROTOCOL_MESSENGER_H
#define COMMUNICATION_PROTOCOL_MESSENGER_H

// System includes

// User includes
#include "base/communication/messenger.h"
#include "base/communication/connection.h"

// Macros
#define IMEI_MAX_LENGTH 20

// Forward declare sensor
typedef struct protocol_messenger protocol_messenger_t;

// Helper typedefs
typedef protocol_messenger_t* protocol_messenger_handle_t;

// Structs

/**
 * @brief A messenger for communication
 * 
 */
typedef struct protocol_messenger
{
    messenger_t super;                  ///< The messenger interface inheritance.
    connection_handle_t connection;     ///< The connection instance to use.
    // long long int *imei;                 ///< A copy of the IMEI ID to use. 
} protocol_messenger_t;

// Public functions
/**
 * @brief Constructs a new messenger.
 * 
 * @param messenger the messenger to initialise
 * @return error_code_t the success code for initialising the messenger
 */
extern error_code_t protocol_messenger_ctor(protocol_messenger_handle_t messenger, connection_handle_t connection);

/**
 * @brief destructs the given messenger
 * 
 * @param messenger the messenger to destruct
 */
extern void protocol_messenger_dtor(protocol_messenger_handle_t messenger);

// Public virtual functions

/**
 * @brief (NOT VIRTUAL) Reformats the given packet and sends it to the backend.
 * 
 * @param messenger the messenger to send the packet with
 * @param packet the packet to send
 * @return error_code_t the success code for the sending of the packet
 */
extern error_code_t protocol_messenger_send_message(protocol_messenger_handle_t messenger, sensor_value_packet_handle_t packet);

extern error_code_t format_message_data(sensor_value_packet_handle_t packet, uint8_t payload[], long long imei);

#endif // COMMUNICATION_PROTOCOL_MESSENGER_H