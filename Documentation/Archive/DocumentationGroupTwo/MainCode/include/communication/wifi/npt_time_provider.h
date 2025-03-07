/**
 * @file npt_time_provider.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Declaration of a time provider that uses NTP.
 * @version 0.1 2022-06-27
 * @date 2022-06-27
 * 
 * @copyright Copyright (c) 2022
 * 
 */

#ifndef COMMUNICATION_WIFI_NTP_TIME_PROVIDER_H
#define COMMUNICATION_WIFI_NTP_TIME_PROVIDER_H

// System includes
#include <freertos/FreeRTOS.h>
#include <freertos/event_groups.h>

// User includes
#include "base/error_code.h"
#include "base/time_provider.h"

// Macros
#define NTP_TIME_PROVIDER_STACK_SIZE 4000

// Forward declares
typedef struct ntp_time_provider ntp_time_provider_t;

// Helper typedefs
typedef ntp_time_provider_t* ntp_time_provider_handle_t;

// Structs
typedef struct ntp_time_provider 
{
    time_provider_t super;
    EventGroupHandle_t event_group;
    StaticEventGroup_t event_group_data;
    StackType_t stack[NTP_TIME_PROVIDER_STACK_SIZE];
    StaticTask_t task;
    TaskHandle_t task_handle;
} ntp_time_provider_t;

// Public functions

/**
 * @brief Construct the given provider.
 * 
 * @param provider The time provider to construct.
 * @return error_code_t The success code for initializing the given provider.
 */
extern error_code_t ntp_time_provider_ctor(ntp_time_provider_handle_t provider);

/**
 * @brief Destruct the given provider.
 * 
 * @param provider The time provider to destruct.
 */
extern void ntp_time_provider_dtor(ntp_time_provider_handle_t provider);

// Public virtual functions

/**
 * @brief Get the current as seen by this time provider.
 * 
 * @param provider The provider to get the time from.
 * @param now The current time.
 * @return error_code_t The success code for retrieving the time.
 */
extern error_code_t ntp_time_provider_get_time(ntp_time_provider_handle_t provider, time_stamp_t *now);

#endif // COMMUNICATION_WIFI_NTP_TIME_PROVIDER_H
