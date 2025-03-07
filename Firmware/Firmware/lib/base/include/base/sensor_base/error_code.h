/**
 * @file error_code.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Different error codes that code can return.
 * @version 0.1 2022-05-09 Initial version with OK, Invalid Handle, Invalid Arg.
 * @version 0.2 2022-05-11 Addition of INVALID_FUNCTION_CALL.
 * @version 0.3 2022-05-11 Addition of NOT_NULL check.
 * @version 0.4 2022-05-11 Addition of FAILED_TO_SEND_MESSAGE and INTERNAL_FAILURE.
 * @version 0.4 2022-05-30 Place ERROR_CODE_RETURN_IF in a do {} while(0) so a semicolon is required at the end (to enforce consistent style).
 * @version 0.5 2022-06-21 Bugfix for ESP_LOGX being after return in ERROR_CODE_CHECK_RETURN_LOG_X and thus never actually logging anything.
 * @version 0.6 2022-06-23 Refactor to have separate macros for IS_VALID_HANDLE, ERROR_CODE_IS_GOOD etc.
 * @version 0.7 2022-06-23 Addition of ERROR_CODE_CHECK_BREAK* macros
 * @version 0.8 2022-06-25 Addition of timeout error code.
 * @date 2022-06-25
 *
 * @copyright Copyright (c) 2022
 *
 */

#pragma once
#ifndef BASE_INCLUDE_BASE_ERROR_CODE_H
#define BASE_INCLUDE_BASE_ERROR_CODE_H

// System includes
#include <esp_log.h>
#include <stdbool.h>

// User defines
#define IS_VALID_HANDLE(handle) ((handle) != NULL)
#define IS_VALID_FREERTOS_HANDLE(handle) ((handle) != NULL)
#define IS_NOT_NULL(value) ((value) != NULL)
#define ERROR_CODE_IS_GOOD(err) ((err) == ERROR_CODE_OK)
#define ERROR_CODE_IS_NOT_GOOD(err) (ERROR_CODE_IS_GOOD(err) == false)

#define ERROR_CODE_RETURN_IF_NOT(expr, ret) do { if ((expr) == false) { return (ret); } } while(0)
#define ERROR_CODE_CHECK_VALID_HANDLE(handle) ERROR_CODE_RETURN_IF_NOT(IS_VALID_HANDLE(handle), ERROR_CODE_INVALID_HANDLE)
#define ERROR_CODE_CHECK_VALID_FREERTOS_HANDLE(handle) ERROR_CODE_RETURN_IF_NOT(IS_VALID_HANDLE(handle), ERROR_CODE_INVALID_HANDLE)
#define ERROR_CODE_CHECK_NOT_NULL(handle, error) ERROR_CODE_RETURN_IF_NOT(IS_NOT_NULL(handle), (error))

#define ERROR_CODE_CHECK_RETURN(caller) do { error_code_t __err = (caller); if (ERROR_CODE_IS_NOT_GOOD(__err)) { return __err; }} while(0)
#define ERROR_CODE_CHECK_RETURN_LOG_I(caller, tag, ...) do { error_code_t __err = (caller); if (ERROR_CODE_IS_NOT_GOOD(__err)) { ESP_LOGI(tag, __VA_ARGS__); return __err; }} while(0)
#define ERROR_CODE_CHECK_RETURN_LOG_E(caller, tag, ...) do { error_code_t __err = (caller); if (ERROR_CODE_IS_NOT_GOOD(__err)) { ESP_LOGE(tag, __VA_ARGS__); return __err; }} while(0)

#define ERROR_CODE_CHECK_IGNORE_LOG_I(caller, tag, ...) do { error_code_t __err = (caller); if (ERROR_CODE_IS_NOT_GOOD(__err)) { ESP_LOGI(tag, __VA_ARGS__); }} while(0)
#define ERROR_CODE_CHECK_IGNORE_LOG_E(caller, tag, ...) do { error_code_t __err = (caller); if (ERROR_CODE_IS_NOT_GOOD(__err)) { ESP_LOGE(tag, __VA_ARGS__); }} while(0)

#define ERROR_CODE_CHECK_BREAK(caller) if (ERROR_CODE_IS_NOT_GOOD((caller))) { break; }
#define ERROR_CODE_CHECK_BREAK_LOG_I(caller, tag, ...) { error_code_t __err = (caller); if (ERROR_CODE_IS_NOT_GOOD(__err)) { ESP_LOGI(tag, __VA_ARGS__); break; } }
#define ERROR_CODE_CHECK_BREAK_LOG_E(caller, tag, ...) { error_code_t __err = (caller); if (ERROR_CODE_IS_NOT_GOOD(__err)) { ESP_LOGE(tag, __VA_ARGS__); break; } }

#define MAPPED_ESP_ERROR_CHECK(ret)  ESP_ERROR_CHECK(error_code_to_esp_err(ret))

// Enum

/**
 * @brief Different types of errors that can occur.
 *
 */
typedef enum error_code
{
    ERROR_CODE_OK,                      ///< No errors occurred.    
    ERROR_CODE_INVALID_HANDLE,          ///< A invalid handle was given.
    ERROR_CODE_INVALID_ARG,             ///< A invalid argument was given.
    ERROR_CODE_INVALID_FUNCTION_CALL,   ///< The virtual function is not set and therefore could not be called.
    ERROR_CODE_INVALID_STATE,           ///< The operation was called on a object that wasn't in a valid state.
    ERROR_CODE_FAILED_TO_SEND_MESSAGE,  ///< Failed to send a message on the queue.
    ERROR_CODE_INTERNAL_FAILURE,        ///< Unkown internal failure (AKA something happened but we don't know what).
    ERROR_CODE_MEMORY_ALLOC_FAIL,       ///< Failed to allocate the memory required for the operation.    
    ERROR_CODE_OUT_OF_MEMORY,           ///< Failed because not enough memory for the operation.
    ERROR_CODE_NOT_FOUND,               ///< Failed to either locate a specific resource.
    ERROR_CODE_CHECKSUM_FAILURE,        ///< Failed to verify the received data.
    ERROR_CODE_FILE_OPERATION_FAILURE,  ///< Failed to do a operation on a file.
    ERROR_CODE_END_OF_FILE,             ///< Reached the end of the file before the complete operation could be finished.
    ERROR_CODE_TIMEOUT,                 ///< A timeout on some wait operation has elapsed.
} error_code_t;

#endif // BASE_INCLUDE_BASE_ERROR_CODE_H
