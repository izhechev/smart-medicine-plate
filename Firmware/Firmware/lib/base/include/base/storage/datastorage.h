/**
 * @file datastorage.h
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Public interface to something that can store sensor value data packets.
 * @version 0.1 2022-05-25 Initial version
 * @version 0.2 2022-05-30 Corrected incorrect function prototype used for some vcalls.
 * @date 2022-05-30
 *
 * @copyright Copyright (c) 2022
 *
 */

#pragma once
#ifndef BASE_INCLUDE_BASE_STORAGE_DATASTORAGE_H
#define BASE_INCLUDE_BASE_STORAGE_DATASTORAGE_H

// System includes
#include <stddef.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/storage/sensor_value_packet.h"

// Forward declarations
typedef struct datastorage datastorage_t;
typedef struct datastorage_vtable datastorage_vtable_t;

// Helper typedefs
typedef datastorage_t *datastorage_handle_t;

// Virtual function typedefs
typedef error_code_t (*datastorage_get_stored_packet_count_m)(datastorage_handle_t handle, size_t *count);
typedef error_code_t (*datastorage_get_oldest_packet_m)(datastorage_handle_t handle, sensor_value_packet_handle_t packet);
typedef error_code_t (*datastorage_pop_oldest_packet_m)(datastorage_handle_t handle);
typedef error_code_t (*datastorage_save_packet_m)(datastorage_handle_t handle, sensor_value_packet_handle_t packet);
 
// Structs
typedef struct datastorage_vtable
{
    datastorage_get_stored_packet_count_m get_count;    ///< The function to get the oldest packet stored in the store.
    datastorage_get_oldest_packet_m get_packet;         ///< The function to get the number of packets stored in this store.
    datastorage_pop_oldest_packet_m pop_oldest;         ///< The function to remove the oldest packet in this datastore.
    datastorage_save_packet_m save_packet;              ///< The function to save a new packet to the store.
} datastorage_vtable_t;

/**
 * @brief Represents something that can store previous sensor measurements for the long term.
 * 
 */
typedef struct datastorage
{
    datastorage_vtable_t vtable;
} datastorage_t;

// Public functions

/**
 * @brief Constructs the given datastorage instance.
 *
 * @param datastorage The datastore to initialize.
 * @return error_code_t The success code of the construction.
 */
extern error_code_t datastorage_ctor(datastorage_handle_t datastorage);

/**
 * @brief Destructs the given datastorage instance.
 *
 * @param datastorage The datastore to destruct.
 */
extern void datastorage_dtor(datastorage_handle_t datastorage);

// Public virtual functions

/**
 * @brief Retrieves the number of packets that are currently stored.
 * 
 * @param handle The store to get the count from.
 * @param count The count of the packets stored in the store.
 * @return error_code_t The success code of retrieving the count.
 */
extern error_code_t datastorage_get_stored_packet_count_vcall(datastorage_handle_t handle, size_t *count);

/**
 * @brief Saves the given data packet to the datastore.
 * 
 * @param handle The store to save to.
 * @param packet The packet to save in the datastore.
 * @return error_code_t The success code of saving the sensor value packet.
 */
extern error_code_t datastorage_save_packet_vcall(datastorage_handle_t handle, sensor_value_packet_handle_t packet);

/**
 * @brief Retrieve the oldest packet currently stored in the datastore.
 * 
 * @param handle The store to get the oldest packet from.
 * @param packet The resulting packet that was retrieved from the store.
 * @return error_code_t The success code of retrieving the packet.
 */
extern error_code_t datastorage_get_oldest_packet_vcall(datastorage_handle_t handle, sensor_value_packet_handle_t packet);

/**
 * @brief Removes the oldest packet stored in the datastore from the datastore.
 * 
 * @param handle The store to remove the oldest packet from.
 * @return error_code_t The success code of removing the oldest packet.
 */
extern error_code_t datastorage_pop_oldest_packet_vcall(datastorage_handle_t handle);

#endif // BASE_INCLUDE_BASE_STORAGE_DATASTORAGE_H
