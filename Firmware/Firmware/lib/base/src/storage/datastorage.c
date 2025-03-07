/**
 * @file datastorage.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation for the vcalls and base c&dtors for the datastorage interface.
 * @version 0.1 2022-05-30 Initial version
 * @date 2022-05-30
 *
 * @copyright Copyright (c) 2022
 *
 */

// System includes
#include <stddef.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/storage/sensor_value_packet.h"
#include "base/storage/datastorage.h"

// Public functions

extern error_code_t datastorage_ctor(datastorage_handle_t datastorage)
{
    ERROR_CODE_CHECK_VALID_HANDLE(datastorage);
    datastorage->vtable.get_count = NULL;
    datastorage->vtable.get_packet = NULL;
    datastorage->vtable.pop_oldest = NULL;
    datastorage->vtable.save_packet = NULL;
    return ERROR_CODE_OK;
}

extern void datastorage_dtor(datastorage_handle_t datastorage)
{
    if (IS_VALID_HANDLE(datastorage))
    {
        datastorage->vtable.get_count = NULL;
        datastorage->vtable.get_packet = NULL;
        datastorage->vtable.pop_oldest = NULL;
        datastorage->vtable.save_packet = NULL;
    }
}

// Public virtual functions

extern error_code_t datastorage_get_stored_packet_count_vcall(datastorage_handle_t handle, size_t *count)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_NOT_NULL(count, ERROR_CODE_INVALID_ARG);
    ERROR_CODE_CHECK_NOT_NULL(handle->vtable.get_count, ERROR_CODE_INVALID_FUNCTION_CALL);
    return handle->vtable.get_count(handle, count);
}

extern error_code_t datastorage_save_packet_vcall(datastorage_handle_t handle, sensor_value_packet_handle_t packet)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_NOT_NULL(handle->vtable.get_count, ERROR_CODE_INVALID_FUNCTION_CALL);
    return handle->vtable.save_packet(handle, packet);
}

extern error_code_t datastorage_get_oldest_packet_vcall(datastorage_handle_t handle, sensor_value_packet_handle_t packet)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_NOT_NULL(packet, ERROR_CODE_INVALID_ARG);
    ERROR_CODE_CHECK_NOT_NULL(handle->vtable.get_count, ERROR_CODE_INVALID_FUNCTION_CALL);
    return handle->vtable.get_packet(handle, packet);
}

extern error_code_t datastorage_pop_oldest_packet_vcall(datastorage_handle_t handle)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_NOT_NULL(handle->vtable.pop_oldest, ERROR_CODE_INVALID_FUNCTION_CALL);
    return handle->vtable.pop_oldest(handle);
}
