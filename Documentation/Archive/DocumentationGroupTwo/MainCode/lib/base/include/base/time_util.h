/**
 * @file time_util.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Some helper utilities for working with time.
 * @version 0.1 2022-05-25 Initial implementation with TIME_SECONDS_TO_MS, time_duration and time_stamp
 * @date 2022-05-25
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once
#ifndef BASE_INCLUDE_BASE_TIME_UTIL_H
#define BASE_INCLUDE_BASE_TIME_UTIL_H

// System include
#include <stdint.h>

// User include

// Macros
#define TIME_SECONDS_TO_MS(x) (x * 1000)

// Helper typedefs

/**
 * @brief Duration of time measured in milliseconds.
 * 
 */
typedef uint32_t time_duration_ms_t;

/**
 * @brief Time in milliseconds since 1970-01-01 00:00:00. (Unix EPOCH).
 * 
 */
typedef int64_t time_stamp_t;

// Public functions

#endif // BASE_INCLUDE_BASE_TIME_UTIL_H
