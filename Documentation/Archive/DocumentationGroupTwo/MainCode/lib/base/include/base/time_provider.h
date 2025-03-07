/**
 * @file time_provider.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Interface for a object that provides time.
 * @version 0.1 2022-05-25 Initial version.
 * @date 2022-05-25
 *
 * @copyright Copyright (c) 2022
 *
 */

#pragma once
#ifndef BASE_INCLUDE_BASE_TIME_PROVIDER_H
#define BASE_INCLUDE_BASE_TIME_PROVIDER_H

// System includes

// User includes
#include "base/error_code.h"
#include "base/time_util.h"

// Forward declares
typedef struct time_provider time_provider_t;
typedef struct time_provider_vtable time_provider_vtable_t;

// Helper typedefs
typedef time_provider_t *time_provider_handle_t;

// Virtual function definitions
typedef error_code_t (*time_provider_get_time_m) (time_provider_handle_t provider, time_stamp_t *now);

// Structs
typedef struct time_provider_vtable
{
    time_provider_get_time_m get_time;  ///< Method to call to get the current time.
} time_provider_vtable_t;

/**
 * @brief Represent the abstract interface to something that can provide a timestamp.
 * 
 */
typedef struct time_provider
{
    time_provider_vtable_t vtable;
} time_provider_t;

// Public functions

/**
 * @brief Construct the given provider.
 * 
 * @param provider The time provider to construct.
 * @return error_code_t The success code for initializing the given provider.
 */
extern error_code_t time_provider_ctor(time_provider_handle_t provider);

/**
 * @brief Destruct the given provider.
 * 
 * @param provider The time provider to destruct.
 */
extern void time_provider_dtor(time_provider_handle_t provider);

// Virtual functions

/**
 * @brief Get the current as seen by this time provider.
 * 
 * @param provider The provider to get the time from.
 * @param now The current time.
 * @return error_code_t The success code for retrieving the time.
 */
extern error_code_t time_provider_get_time_vcall(time_provider_handle_t provider, time_stamp_t *now);

#endif // BASE_INCLUDE_BASE_TIME_PROVIDER_H
