/**
 * @file backend_message.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Container for a message to be send to/received received from the backend.
 * @version 0.1 2022-05-23 Initial version
 * @date 2022-05-23
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once
#ifndef BASE_INCLUDE_BASE_COMMUNICATION_BACKEND_MESSAGE_H
#define BASE_INCLUDE_BASE_COMMUNICATION_BACKEND_MESSAGE_H

// System includes
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

// User includes
#include "base/sensor_base/error_code.h"

// Defines
#define MAX_MESSAGE_SIZE 200

// Forward declare message
typedef struct backend_message backend_message_t;

// Helper typedefs
typedef backend_message_t* backend_message_handle_t;

// Structs

/**
 * @brief A message that can be send to the backend.
 * 
 */
typedef struct backend_message
{
    uint8_t payload[MAX_MESSAGE_SIZE];       ///< The payload of the message.
    size_t payload_size;    ///< The length of the payload of the message.
} backend_message_t __attribute__((aligned(4)));

// Public functions

/**
 * @brief Create a new backend message from a byte array.
 * 
 * @param message The message to construct.
 * @param payload The payload of the message.
 * @param payload_size The length of the payload.
 * @return error_code_t The success code for initializing the message.
 */
extern void backend_message_ctor(backend_message_handle_t message, uint8_t *payload, size_t payload_size);

/**
 * @brief Create a new backend message from a string.
 * 
 * @param message The message to construct.
 * @param string The string to put into the payload.
 * @return error_code_t The success code for initializing the message.
 */
extern void backend_message_ctor_string(backend_message_handle_t message, char string[]);

/**
 * @brief Clean's up the backend message and free's memory alloacted for the message if needed.
 * 
 * @param message The message to destruct.
 */
extern void backend_message_dtor(backend_message_handle_t message);

extern bool compare_messages(backend_message_handle_t in1, backend_message_handle_t in2);

extern void add_to_message(backend_message_handle_t out, backend_message_handle_t in1, backend_message_handle_t in2);

extern bool split_message(backend_message_handle_t in, backend_message_handle_t out1, backend_message_handle_t out2, uint8_t split);

extern void filter_message (backend_message_handle_t message, uint8_t c);

extern void string_from_message(backend_message_handle_t message, char string[]);

#endif // BASE_INCLUDE_BASE_COMMUNICATION_BACKEND_MESSAGE_H
