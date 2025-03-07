/**
 * @file backend_message.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation for a message that needs to be send/is received from the backend
 * @version 0.1 2022-05-23 Initial implementation
 * @version 0.2 2022-05-25 Remove const qualifier from new_topc in ctor_heap and dtor's message->topic.
 * @date 2022-05-25
 *
 * @copyright Copyright (c) 2022
 *
 */

// System includes
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

// User includes
#include "base/error_code.h"
#include "base/communication/backend_message.h"

extern error_code_t backend_message_ctor_heap(backend_message_handle_t message, const char *topic, uint8_t *payload, size_t payload_size)
{
    ERROR_CODE_CHECK_VALID_HANDLE(message);
    ERROR_CODE_CHECK_NOT_NULL(topic, ERROR_CODE_INVALID_ARG);
    if (payload_size != 0)
    {
        ERROR_CODE_CHECK_NOT_NULL(payload, ERROR_CODE_INVALID_ARG);
    }
    const size_t topic_length = strlen(topic);
    char *new_topic = malloc(topic_length);
    if (new_topic == NULL)
    {
        return ERROR_CODE_MEMORY_ALLOC_FAIL;
    }
    memcpy(new_topic, topic, topic_length);

    if (payload_size > 0)
    {
        message->payload_size = payload_size;
        message->payload = malloc(payload_size);
        if (message->payload == NULL)
        {
            free(new_topic);
            return ERROR_CODE_MEMORY_ALLOC_FAIL;
        }
    }
    else
    {
        message->payload = NULL;
        message->payload_size = 0;
    }
    memcpy(message->payload, payload, payload_size);

    // Only assign after payload malloc was success then the pointer never leaks to user should payload alloc fail.
    message->topic = new_topic;

    message->heap_alloc = true;
    return ERROR_CODE_OK;
}

extern error_code_t backend_message_ctor_static(backend_message_handle_t message, const char *topic, uint8_t *payload, size_t payload_size)
{
    ERROR_CODE_CHECK_VALID_HANDLE(message);
    ERROR_CODE_CHECK_NOT_NULL(topic, ERROR_CODE_INVALID_ARG);
    if (payload_size != 0)
    {
        ERROR_CODE_CHECK_NOT_NULL(payload, ERROR_CODE_INVALID_ARG);
    }
    message->topic = topic;
    message->payload = payload;
    message->payload_size = payload_size;
    message->heap_alloc = false;
    return ERROR_CODE_OK;
}

extern void backend_message_dtor(backend_message_handle_t message)
{
    if (IS_VALID_HANDLE(message))
    {
        if (message->heap_alloc)
        {
            if (message->payload != NULL)
            {
                free(message->payload);
            }
            free((char *)message->topic);
        }
        message->payload = NULL;
        message->topic = NULL;
    }
}
