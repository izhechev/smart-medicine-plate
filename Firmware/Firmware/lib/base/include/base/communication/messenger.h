/**
 * @file messenger.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Interface for something that can process messages.
 * @version 0.1 2022-05-25 Initial implementation.
 * @date 2022-05-25
 *
 * @copyright Copyright (c) 2022
 *
 */
#pragma once
#ifndef BASE_INCLUDE_BASE_COMMUNICATION_MESSENGER_H
#define BASE_INCLUDE_BASE_COMMUNICATION_MESSENGER_H

// System includes

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/time_util.h"
#include "base/sensor_base/sensor_metric.h"
#include "base/sensor_base/sensor_value.h"
#include "base/storage/sensor_value_packet.h"

// Forward declare
typedef struct messenger messenger_t;
typedef struct messenger_vtable messenger_vtable_t;

// Helper typedefs
typedef messenger_t *messenger_handle_t;

// Enums

/**
 * @brief The different type of results setting a new sleep time can have.
 * 
 */
typedef enum sleep_option_request_result
{
    SLEEP_OPTION_REQUEST_RESULT_OK,         ///< Setting the new sleep time was a success.
    SLEEP_OPTION_REQUEST_RESULT_TO_SHORT,   ///< Setting the new sleep time failed because the interval is too low.
    SLEEP_OPTION_REQUEST_RESULT_TO_LONG,    ///< Setting the new sleep time failed because the interval is too high.
} sleep_option_request_result_t;

/**
 * @brief The different types of results setting a new threshold value for a metric can have.
 * 
 */
typedef enum threshold_set_result
{
    THRESHOLD_SET_RESULT_OK,                ///< Setting the threshold was a sucess.
    THRESHOLD_SET_RESULT_INVALID_VALUE,     ///< Setting the threshold failed because the value itself is not valid.
    THRESHOLD_SET_RESULT_TO_HIGH,           ///< Setting the threshold failed because the value is to high.
    THRESHOLD_SET_RESULT_TO_LOW,            ///< Setting the threshold failed because the value is to low.
} threshold_set_result_t;

// Callbacks
typedef error_code_t (*messenger_sleep_option_set_c)(messenger_handle_t sender, time_duration_ms_t interval, void *userdata);
typedef error_code_t (*messenger_threshold_set_c)(messenger_handle_t sender, sensor_metric_t metric, sensor_value_t value, void *userdata);

// Virtual function typedefs
typedef error_code_t (*messenger_send_message_m)(messenger_handle_t sender, sensor_value_packet_handle_t packet);
typedef error_code_t (*messenger_set_threshold_set_message_m)(messenger_handle_t messenger, messenger_threshold_set_c callback, void *userdata);
typedef error_code_t (*messenger_set_sleep_option_message_m)(messenger_handle_t messenger, messenger_sleep_option_set_c callback, void *userdata);

// Structs
typedef struct messenger_vtable
{
    messenger_send_message_m send_message;                          ///< Handle for when connection should send a message.
    messenger_set_threshold_set_message_m set_threshold_callback;   ///< Method to call when a threshold set request message was received.
    messenger_set_sleep_option_message_m set_sleep_callback;        ///< Method to call when a sleep option request message was received.
} messenger_vtable_t;

/**
 * @brief Represents the abstract interface that can decode and encode messages from/to the backend.
 * 
 */
typedef struct messenger
{
    messenger_vtable_t vtable;
    messenger_threshold_set_c callback_set_threshold;       ///< The callback for when a threshold message is received.
    void *callback_set_threshold_userdata;                  ///< Optional userdata for the set threshold callback.
    messenger_sleep_option_set_c callback_set_sleep_time;   ///< The callback for when a sleep message is received.
    void *callback_set_sleep_time_userdata;                 ///< Optional userdata for the set sleep message callback.
} messenger_t;

// Public functions

/**
 * @brief Constructs the given messenger.
 * 
 * @param messenger The messenger instance to construct.
 * @return error_code_t The result code for constructing the messenger.
 */
extern error_code_t messenger_ctor(messenger_handle_t messenger);

/**
 * @brief Destructs the given messenger and free any memory if needed.
 * 
 * @param messenger The messenger to destruct.
 */
extern void messenger_dtor(messenger_handle_t messenger);

/**
 * @brief Sets the callback for when a threshold message is received.
 * 
 * @param messenger The messenger to set the callback for.
 * @param callback The callback itself to set.
 * @param userdata Optional userdata pointer passed to the callback.
 * @return error_code_t The success code for setting the callback.
 */
extern error_code_t messenger_set_threshold_message_callback(messenger_handle_t messenger, messenger_threshold_set_c callback, void *userdata);

/**
 * @brief Sets the callback for when a sleep interval option message is received.
 * 
 * @param messenger The messenger to set the callback for.
 * @param callback The callback itself to set.
 * @param userdata Optional userdata pointer passed to the callback when called.
 * @return error_code_t The success code for setting the callback.
 */
extern error_code_t messenger_set_sleep_interval_message_callback(messenger_handle_t messenger, messenger_sleep_option_set_c callback, void *userdata);

// Virtual functions

/**
 * @brief Sends the given value packet to the backend.
 * 
 * @param messenger The messenger to send the value packet with.
 * @param packet The packet to send.
 * @return error_code_t The success code for sending the message to the backend.
 */
extern error_code_t messenger_send_message_vcall(messenger_handle_t messenger, sensor_value_packet_handle_t packet);

/**
 * @brief Sets the callback for when a threshold message is received.
 * 
 * @param messenger The messenger to set the callback for.
 * @param callback The callback itself to set.
 * @param userdata Optional userdata pointer passed to the callback.
 * @return error_code_t The success code for setting the callback.
 */
extern error_code_t messenger_set_threshold_message_callback_vcall(messenger_handle_t messenger, messenger_threshold_set_c callback, void *userdata);

/**
 * @brief Sets the callback for when a sleep interval option message is received.
 * 
 * @param messenger The messenger to set the callback for.
 * @param callback The callback itself to set.
 * @param userdata Optional userdata pointer passed to the callback when called.
 * @return error_code_t The success code for setting the callback.
 */
extern error_code_t messenger_set_sleep_interval_message_callback_vcall(messenger_handle_t messenger, messenger_sleep_option_set_c callback, void *userdata);

#endif // BASE_INCLUDE_BASE_COMMUNICATION_MESSENGER_H
