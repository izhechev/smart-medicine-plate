/**
 * @file flash_datastorage.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation of the datastorage API using the SPIFFS component.
 * @version 0.1 2022-06-10 - 2022-06-23 Initial version
 * @date 2022-06-23
 * 
 * @copyright Copyright (c) 2022
 * 
 */
#pragma once
#ifndef STORAGE_FLASH_DATASTORAGE_H
#define STORAGE_FLASH_DATASTORAGE_H

// System includes
#include <stddef.h>
#include <stdbool.h>
#include <stdio.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor.h"
#include "base/storage/datastorage.h"

// Forward declare sensor
typedef struct flash_datastorage flash_datastorage_t;

// Helper typedefs
typedef flash_datastorage_t* flash_datastorage_handle_t;

// Structs
typedef struct flash_datastorage
{
    datastorage_t super;
    FILE* db_file;
} flash_datastorage_t;

// Public functions

/**
 * @brief Constructs the given datastorage instance.
 *
 * @param datastorage The datastore to initialize.
 * @param filename The name of the database file to use.
 * @return error_code_t The success code of the construction.
 */
extern error_code_t flash_datastorage_ctor(flash_datastorage_handle_t datastorage, const char* filename);

/**
 * @brief Destructs the given datastorage instance.
 *
 * @param datastorage The datastore to destruct.
 */
extern void flash_datastorage_dtor(flash_datastorage_handle_t datastorage);

// Public virtual functions

/**
 * @brief Retrieves the number of packets that are currently stored.
 * 
 * @param handle The store to get the count from.
 * @param count The count of the packets stored in the store.
 * @return error_code_t The success code of retrieving the count.
 */
extern error_code_t flash_datastorage_get_stored_packet_count(flash_datastorage_handle_t handle, size_t *count);

/**
 * @brief Saves the given data packet to the datastore.
 * 
 * @param handle The store to save to.
 * @param packet The packet to save in the datastore.
 * @return error_code_t The success code of saving the sensor value packet.
 */
extern error_code_t flash_datastorage_save_packet(flash_datastorage_handle_t handle, sensor_value_packet_handle_t packet);

/**
 * @brief Retrieve the oldest packet currently stored in the datastore.
 * 
 * @param handle The store to get the oldest packet from.
 * @param packet The resulting packet that was retrieved from the store.
 * @return error_code_t The success code of retrieving the packet.
 */
extern error_code_t flash_datastorage_get_oldest_packet(flash_datastorage_handle_t handle, sensor_value_packet_handle_t packet);

/**
 * @brief Removes the oldest packet stored in the datastore from the datastore.
 * 
 * @param handle The store to remove the oldest packet from.
 * @return error_code_t The success code of removing the oldest packet.
 */
extern error_code_t flash_datastorage_pop_oldest_packet(flash_datastorage_handle_t handle);

#endif // STORAGE_FLASH_DATASTORAGE_H
