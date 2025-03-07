/**
 * @file messenger.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation for the vcalls for the Messenger interface.
 * @version 0.1 2022-05-25 Initial implementation.
 * @version 0.1 2022-05-30 Implemented the setters for the callback.
 * @date 2022-05-30
 *
 * @copyright Copyright (c) 2022
 *
 */

// System includes

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/time_util.h"
#include "base/sensor_base/sensor_metric.h"
#include "base/sensor_base/sensor_value.h"
#include "base/storage/sensor_value_packet.h"
#include "base/communication/messenger.h"

// Public functions
extern error_code_t messenger_ctor(messenger_handle_t messenger)
{
    ERROR_CODE_CHECK_VALID_HANDLE(messenger);
    messenger->vtable.send_message = NULL;
    messenger->vtable.set_threshold_callback = messenger_set_threshold_message_callback;
    messenger->vtable.set_sleep_callback = messenger_set_sleep_interval_message_callback;
    messenger->callback_set_sleep_time = NULL;
    messenger->callback_set_threshold = NULL;
    messenger->callback_set_sleep_time_userdata = NULL;
    messenger->callback_set_threshold_userdata = NULL;
    return ERROR_CODE_OK;
}

extern void messenger_dtor(messenger_handle_t messenger)
{
    if (IS_VALID_HANDLE(messenger))
    {
        messenger->vtable.send_message = NULL;
        messenger->vtable.set_threshold_callback = NULL;
        messenger->vtable.set_sleep_callback = NULL;
        messenger->callback_set_sleep_time = NULL;
        messenger->callback_set_threshold = NULL;
        messenger->callback_set_sleep_time_userdata = NULL;
        messenger->callback_set_threshold_userdata = NULL;
    }
}

extern error_code_t messenger_set_threshold_message_callback(messenger_handle_t messenger, messenger_threshold_set_c callback, void *userdata)
{
    ERROR_CODE_CHECK_VALID_HANDLE(messenger);
    // No NOT_NULL check otherwise we can't clear the callback.
    messenger->callback_set_threshold = callback;
    messenger->callback_set_threshold_userdata = userdata;
    return ERROR_CODE_OK;
}

extern error_code_t messenger_set_sleep_interval_message_callback(messenger_handle_t messenger, messenger_sleep_option_set_c callback, void *userdata)
{
    ERROR_CODE_CHECK_VALID_HANDLE(messenger);
    // No NOT_NULL check otherwise we can't clear the callback.
    messenger->callback_set_sleep_time = callback;
    messenger->callback_set_sleep_time_userdata = userdata;
    return ERROR_CODE_OK;
}

// Virtual functions

extern error_code_t messenger_send_message_vcall(messenger_handle_t messenger, sensor_value_packet_handle_t packet)
{
    ERROR_CODE_CHECK_VALID_HANDLE(messenger);
    if (messenger->vtable.send_message == NULL)
    {
        return ERROR_CODE_INVALID_FUNCTION_CALL;
    }
    return messenger->vtable.send_message(messenger, packet);
}

extern error_code_t messenger_set_threshold_message_callback_vcall(messenger_handle_t messenger, messenger_threshold_set_c callback, void *userdata)
{
    ERROR_CODE_CHECK_VALID_HANDLE(messenger);
    if (messenger->vtable.set_threshold_callback == NULL)
    {
        return ERROR_CODE_INVALID_FUNCTION_CALL;
    }
    return messenger->vtable.set_threshold_callback(messenger, callback, userdata);
}

extern error_code_t messenger_set_sleep_interval_message_callback_vcall(messenger_handle_t messenger, messenger_sleep_option_set_c callback, void *userdata)
{
    ERROR_CODE_CHECK_VALID_HANDLE(messenger);
    if (messenger->vtable.set_sleep_callback == NULL)
    {
        return ERROR_CODE_INVALID_FUNCTION_CALL;
    }
    return messenger->vtable.set_sleep_callback(messenger, callback, userdata);
}
