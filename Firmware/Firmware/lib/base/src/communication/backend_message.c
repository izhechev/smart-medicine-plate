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
#include "base/sensor_base/error_code.h"
#include "base/communication/backend_message.h"

extern bool compare_messages(backend_message_handle_t in1, backend_message_handle_t in2)
{
    if (in1->payload_size != in2->payload_size)
    {
        return false;
    }
    for (int i = 0;i < in1->payload_size; i++)
    {
        if (in1->payload[i] != in2->payload[i])
        {
            return false;
        }
    }
    return true;
}

extern void add_to_message(backend_message_handle_t out, backend_message_handle_t in1, backend_message_handle_t in2)
{
    for (int i = 0; i < in1->payload_size; i++)
    {
        out->payload[i] = in1->payload[i];
    }
    for (int i = 0; i < in2->payload_size; i++)
    {
        out->payload[i + in1->payload_size] = in2->payload[i];
    }
    out->payload_size = in1->payload_size + in2->payload_size;
}

extern bool split_message(backend_message_handle_t in, backend_message_handle_t out1, backend_message_handle_t out2, uint8_t split)
{
    bool splitFound = false;
    int splitLength = 0;
    for (int i = 0; i < in->payload_size && !splitFound; i++)
    {
        if (in->payload[i] == split)
        {
            splitFound = true;
        }
        else
        {
            splitLength++;
        }
    }
    if (!splitFound)
    {
        return false;
    }
    for (int i = 0; i < splitLength; i++)
    {
        out2->payload[i] = in->payload[i];
    }
    out2->payload_size = splitLength;
    for (int i = splitLength + 1; i < in->payload_size; i++)
    {
        out1->payload[i - splitLength - 1] = in->payload[i];
    }
    out1->payload_size = in->payload_size - splitLength - 1;
    return true;
}

extern void backend_message_ctor_string(backend_message_handle_t message, char string[])
{
    message->payload_size = strlen(string);
    for (int i = 0; i < message->payload_size; i++)
    {
        message->payload[i] = string[i];
    }
}

extern void backend_message_ctor(backend_message_handle_t message, uint8_t *payload, size_t payload_size)
{
    message->payload_size = payload_size;
    for (int i = 0; i < payload_size; i++)
    {
        message->payload[i] = payload[i];
    }
}

extern void filter_message (backend_message_handle_t message, uint8_t c)
{
  int increment = 0;
  for (int i = 0; i < message->payload_size; i++)
    {
      if (message->payload[i] != c)
	{
	  message->payload[increment] = message->payload[i];
	  increment++;
	}
    }
  message->payload_size = increment;
}

extern void string_from_message(backend_message_handle_t message, char string[])
{
    for (int i = 0; i < message->payload_size; i++)
    {
        string[i] = message->payload[i];
    }
    string[message->payload_size] = '\0';
}


extern void backend_message_dtor(backend_message_handle_t message)
{
    
}
