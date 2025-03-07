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
#include "base/error_code.h"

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
    const char* topic;      ///< The topic string of the message.
    uint8_t* payload;       ///< The payload of the message.
    size_t payload_size;    ///< The length of the payload of the message.
    bool heap_alloc;        ///< Internal use (is the message allocated on the heap or not).
} backend_message_t;

// Public functions

/**
 * @brief Create a new backend message and copy the topic and payload to a new buffer allocated from the heap.
 * 
 * @param message The message to initialize.
 * @param topic The topic string of the message (copied).
 * @param payload The payload of the message (copied).
 * @param payload_size The size of the payload.
 * @return error_code_t The success code of initializing the message and allocating the memory on the heap.
 */
extern error_code_t backend_message_ctor_heap(backend_message_handle_t message, const char* topic, uint8_t *payload, size_t payload_size);

/**
 * @brief Create a new backend message but don't allocate a new buffer for the payload and topic. Use the pointers as is.
 * You are responsible for lifetime management then!
 * 
 * @param message The message to initialize.
 * @param topic The topic of the message.
 * @param payload The payload of the message.
 * @param payload_size The length of the payload.
 * @return error_code_t The success code for initializing the message.
 */
extern error_code_t backend_message_ctor_static(backend_message_handle_t message, const char* topic, uint8_t *payload, size_t payload_size);

/**
 * @brief Clean's up the backend message and free's memory alloacted for the message if needed.
 * 
 * @param message The message to destruct.
 */
extern void backend_message_dtor(backend_message_handle_t message);

#endif // BASE_INCLUDE_BASE_COMMUNICATION_BACKEND_MESSAGE_H
