/**
 * @file time_provider.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation of the interface ctor/dtor and vcalls.
 * @version 0.1 2022-05-25 Initial version.
 * @date 2022-05-25
 *
 * @copyright Copyright (c) 2022
 *
 */

// System includes
#include <stddef.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/time_util.h"
#include "base/sensor_base/time_provider.h"

// Public functions

extern error_code_t time_provider_ctor(time_provider_handle_t provider)
{
    ERROR_CODE_CHECK_VALID_HANDLE(provider);
    provider->vtable.get_time = NULL;
    return ERROR_CODE_OK;
}

extern void time_provider_dtor(time_provider_handle_t provider)
{
    if (IS_VALID_HANDLE(provider))
    {
        provider->vtable.get_time = NULL;
    }
}

// Virtual functions

extern error_code_t time_provider_get_time_vcall(time_provider_handle_t provider, time_stamp_t *now)
{
    ERROR_CODE_CHECK_VALID_HANDLE(provider);
    ERROR_CODE_CHECK_NOT_NULL(now, ERROR_CODE_INVALID_ARG);

    if (provider->vtable.get_time == NULL)
    {
        return ERROR_CODE_INVALID_FUNCTION_CALL;
    }
    return provider->vtable.get_time(provider, now);
}