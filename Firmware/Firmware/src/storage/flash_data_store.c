/**
 * @file flash_data_store.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation of the flash datastorage component.
 * @version 0.1 2022-06-10 - 2022-06-23 Initial version
 * @date 2022-06-23
 *
 * @copyright Copyright (c) 2022
 *
 */

// System includes
#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#include <esp_err.h>
#include <esp_log.h>
#include <esp_spiffs.h>
#include <unistd.h>
#include <sys/errno.h>
#include <sys/types.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor.h"
#include "base/storage/datastorage.h"
#include "storage/flash_datastorage.h"

// Structs

/**
 * @brief Internal struct that is used in the file itself. Should be used by regular users.
 *
 */
typedef struct int_storage_frame
{
    time_stamp_t timestamp;
    uint16_t frame_size;
    uint16_t frame_used_size;
    bool used;
} int_storage_frame_t;

/**
 * @brief The user friendly version of the int_storage_frame_t that is used for frames that have been parsed.
 *
 */
typedef struct storage_frame
{
    time_stamp_t timestamp;
    uint16_t frame_size;
    uint16_t frame_used_size;
    uint32_t file_offset;
    uint32_t data_offset_from_frame_start;
    bool used;
} storage_frame_t;

/**
 * @brief Representation of the value packet in the file.
 *
 */
typedef struct storage_value_packet
{
    sensor_instance_t instance;
    sensor_metric_t metric;
    sensor_value_t value;
} storage_value_packet_t;

// Helper typedefs
typedef storage_value_packet_t *storage_value_packet_handle_t;

// Private function prototypes
static bool initialize_partition(void);
static FILE *open_database_file(const char *filename);
static error_code_t get_oldest_frame(FILE *file, storage_frame_t *frame);
static error_code_t count_frames_file(FILE *file, uint16_t *count);
static error_code_t load_frame(FILE *file, storage_frame_t frame, sensor_value_packet_handle_t packet);
static size_t calculate_frame_size(sensor_value_packet_handle_t packet);
static bool read_frame(FILE *file, storage_frame_t *frame);
static error_code_t mark_frame_as_unused(FILE *file, storage_frame_t frame);
static error_code_t find_reusable_frame(FILE *file, uint16_t min_frame_size, storage_frame_t *frame);
static error_code_t write_reused_frame(FILE *file, storage_frame_t old, sensor_value_packet_handle_t packet);
static error_code_t write_new_frame(FILE *file, sensor_value_packet_handle_t packet);
static error_code_t write_payload_to_file(FILE *file, sensor_value_packet_handle_t packet);
static long get_file_length(FILE *file);

// Static globals
static const char *TAG = "FLASH_DS";
static bool spiffs_inited = false;

static esp_vfs_spiffs_conf_t conf = {
    .base_path = "/data",
    .partition_label = "storage",
    .max_files = 5,
    .format_if_mount_failed = true};

// Public functions

extern error_code_t flash_datastorage_ctor(flash_datastorage_handle_t datastorage, const char *filename)
{
    ERROR_CODE_CHECK_VALID_HANDLE(datastorage);
    ERROR_CODE_CHECK_NOT_NULL(filename, ERROR_CODE_INVALID_ARG);
    ERROR_CODE_CHECK_RETURN_LOG_E(datastorage_ctor((datastorage_handle_t)datastorage), TAG, "Failed to constructor flash datastore because of internal construction error.");
    datastorage->super.vtable.get_count = (datastorage_get_stored_packet_count_m)flash_datastorage_get_stored_packet_count;
    datastorage->super.vtable.get_packet = (datastorage_get_oldest_packet_m)flash_datastorage_get_oldest_packet;
    datastorage->super.vtable.pop_oldest = (datastorage_pop_oldest_packet_m)flash_datastorage_pop_oldest_packet;
    datastorage->super.vtable.save_packet = (datastorage_save_packet_m)flash_datastorage_save_packet;

    if (initialize_partition() == false)
    {
        return ERROR_CODE_INTERNAL_FAILURE;
    }

    datastorage->db_file = open_database_file(filename);
    if (datastorage->db_file == NULL)
    {
        return ERROR_CODE_INTERNAL_FAILURE;
    }
    uint16_t count = 0;
    ERROR_CODE_CHECK_RETURN_LOG_E(count_frames_file(datastorage->db_file, &count), TAG, "Failed to retrieve initial db file frame count. RC: %u.", (int)__err);
    ESP_LOGI(TAG, "Initial DB file size: %lu. Frame count: %u.", get_file_length(datastorage->db_file), count);
    return ERROR_CODE_OK;
}

extern void flash_datastorage_dtor(flash_datastorage_handle_t datastorage)
{
    if (IS_VALID_HANDLE(datastorage))
    {
        if (datastorage->db_file != NULL)
        {
            int success = fclose(datastorage->db_file);
            if (success != 0)
            {
                ESP_LOGE(TAG, "Failed to close database file. Still destructing other flash datastorage data.");
            }
            else
            {
                datastorage->db_file = NULL;
            }
        }

        esp_vfs_spiffs_unregister(conf.partition_label); // Only errors if already umounted so just ignore the error.
        datastorage_dtor((datastorage_handle_t)datastorage);
    }
}

// Public virtual functions

extern error_code_t flash_datastorage_get_stored_packet_count(flash_datastorage_handle_t handle, size_t *count)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_NOT_NULL(handle->db_file, ERROR_CODE_INVALID_STATE);
    ERROR_CODE_CHECK_NOT_NULL(count, ERROR_CODE_INVALID_ARG);
    uint16_t frame_count = 0;
    ERROR_CODE_CHECK_RETURN(count_frames_file(handle->db_file, &frame_count));
    *count = frame_count;
    return ERROR_CODE_OK;
}

extern error_code_t flash_datastorage_save_packet(flash_datastorage_handle_t handle, sensor_value_packet_handle_t packet)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_NOT_NULL(handle->db_file, ERROR_CODE_INVALID_STATE);
    storage_frame_t frame = {0};
    error_code_t ret = find_reusable_frame(handle->db_file, calculate_frame_size(packet), &frame);
    if (ret == ERROR_CODE_NOT_FOUND)
    {
        ERROR_CODE_CHECK_RETURN(write_new_frame(handle->db_file, packet));
        ESP_LOGI(TAG, "Wrote a new frame.");
    }
    else
    {
        ERROR_CODE_CHECK_RETURN_LOG_E(ret, TAG, "RC: %u.", (int)ret);
        ESP_LOGI(TAG, "Found reusable frame of size: %u. File offset: %u.", frame.frame_size, frame.file_offset);
        ERROR_CODE_CHECK_RETURN(write_reused_frame(handle->db_file, frame, packet));
        ESP_LOGI(TAG, "Reused old frame.");
    }
    return ERROR_CODE_OK;
}

extern error_code_t flash_datastorage_get_oldest_packet(flash_datastorage_handle_t handle, sensor_value_packet_handle_t packet)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_NOT_NULL(handle->db_file, ERROR_CODE_INVALID_STATE);
    ERROR_CODE_CHECK_NOT_NULL(packet, ERROR_CODE_INVALID_ARG);
    storage_frame_t storage_frame = {0};
    error_code_t rc = get_oldest_frame(handle->db_file, &storage_frame);
    if (rc == ERROR_CODE_END_OF_FILE)
    {
        return ERROR_CODE_NOT_FOUND;
    }
    ERROR_CODE_CHECK_RETURN(sensor_value_packet_set_time(packet, storage_frame.timestamp));
    ERROR_CODE_CHECK_RETURN_LOG_E(rc, TAG, "Failed to get the oldest frame with timestamp %llu. With RC: %i.", storage_frame.timestamp, (int)__err);
    ERROR_CODE_CHECK_RETURN_LOG_E(load_frame(handle->db_file, storage_frame, packet), TAG, "Failed to load the oldest frame into memory. With RC: %i.", (int)__err);
    return ERROR_CODE_OK;
}

extern error_code_t flash_datastorage_pop_oldest_packet(flash_datastorage_handle_t handle)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_NOT_NULL(handle->db_file, ERROR_CODE_INVALID_STATE);
    storage_frame_t storage_frame = {0};
    ERROR_CODE_CHECK_RETURN(get_oldest_frame(handle->db_file, &storage_frame));
    ESP_LOGI(TAG, "Marking frame at %u with timestamp %llu as done.", storage_frame.file_offset, storage_frame.timestamp);
    ERROR_CODE_CHECK_RETURN(mark_frame_as_unused(handle->db_file, storage_frame));
    return ERROR_CODE_OK;
}

// Private functions

bool initialize_partition(void)
{
    if (spiffs_inited)
    {
        return true;
    }

    // Use settings defined above to initialize and mount SPIFFS filesystem.
    // Note: esp_vfs_spiffs_register is an all-in-one convenience function.
    esp_err_t ret = esp_vfs_spiffs_register(&conf);

    if (ret != ESP_OK)
    {
        if (ret == ESP_FAIL)
        {
            ESP_LOGE(TAG, "Failed to mount or format filesystem");
        }
        else if (ret == ESP_ERR_NOT_FOUND)
        {
            ESP_LOGE(TAG, "Failed to find SPIFFS partition");
        }
        else
        {
            ESP_LOGE(TAG, "Failed to initialize SPIFFS (%s)", esp_err_to_name(ret));
        }
        return false;
    }

#ifdef CONFIG_SPIFFS_CHECK_ON_START
    ESP_LOGI(TAG, "Performing SPIFFS_check(). This might take a while");
    ret = esp_spiffs_check(conf.partition_label);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "SPIFFS_check() failed (%s)", esp_err_to_name(ret));
        return;
    }
    else
    {
        ESP_LOGI(TAG, "SPIFFS_check() successful");
    }
#endif

    size_t total = 0, used = 0;
    ret = esp_spiffs_info(conf.partition_label, &total, &used);
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Failed to get SPIFFS partition information (%s). Formatting...", esp_err_to_name(ret));
        esp_spiffs_format(conf.partition_label);
        return false;
    }
    else
    {
        ESP_LOGI(TAG, "Partition size: total: %d, used: %d", total, used);
    }
    spiffs_inited = true;
    return true;
}

static FILE *open_database_file(const char *filename)
{
    const size_t base_length = strlen(conf.base_path);
    const size_t file_length = strlen(filename);
    char fname[file_length + base_length + 1]; // +1 For when conf.base_path doesn't end with /
    strcpy(fname, conf.base_path);
    size_t filename_copy_to = base_length;
    if (conf.base_path[base_length - 1] != '/')
    {
        fname[base_length] = '/';
        filename_copy_to++;
    }
    strcpy(fname + filename_copy_to, filename);

    // remove(fname);

    // If file doesn't exist, forcefully create one
    FILE *check = fopen(fname, "r");
    if (check == NULL)
    {
        FILE *write_file = fopen(fname, "w");
        fclose(write_file);
    }
    else
    {
        fclose(check);
    }
    // Open file in RW mode without truncating or appending.
    FILE *file = fopen(fname, "r+");
    if (file == NULL)
    {
        return NULL;
    }

    // There doesn't seem to be a good way to truncate the file since the system call
    // truncate actually returns ENOSYS and does nothing. Other means have also been
    // tried and have failed so we just got to query the whole file every time we
    // want to know the file size.
    return file;
}

static error_code_t count_frames_file(FILE *file, uint16_t *count)
{
    int res = fseek(file, 0, SEEK_SET);
    if (res != 0 && feof(file) == 0)
    {
        ESP_LOGI(TAG, "Failed to set file position to 0.");
        return ERROR_CODE_FILE_OPERATION_FAILURE;
    }

    long size = get_file_length(file);
    uint16_t frame_count = 0;
    while (ftell(file) < size)
    {
        storage_frame_t frame = {0};
        if (read_frame(file, &frame))
        {
            if (frame.used)
            {
                frame_count++;
            }
        }
        else
        {
            ESP_LOGI(TAG, "Read frame failed.");
            break;
        }
    }
    *count = frame_count;
    return ERROR_CODE_OK;
}

static error_code_t get_oldest_frame(FILE *file, storage_frame_t *frame)
{
    int res = fseek(file, 0, SEEK_SET);
    if (res != 0)
    {
        if (feof(file) != 0)
        {
            ESP_LOGI(TAG, "Failed to set file position to 0 because end of file.");
            return ERROR_CODE_END_OF_FILE;
        }
        ESP_LOGI(TAG, "Failed to set file position to 0.");
        return ERROR_CODE_FILE_OPERATION_FAILURE;
    }

    storage_frame_t oldest = {
        .timestamp = 0,
        .frame_size = 0,
        .frame_used_size = 0,
        .used = false,
        .file_offset = 0};
    bool oldest_set = false;

    long size = get_file_length(file);
    while (ftell(file) < size)
    {
        storage_frame_t ready_frame = {0};
        bool success = read_frame(file, &ready_frame);
        if (success == false)
        {
            ESP_LOGI(TAG, "Failed to read frame in db file.");
            return ERROR_CODE_FILE_OPERATION_FAILURE;
        }

        if (ready_frame.used && (oldest_set == false || ready_frame.timestamp <= oldest.timestamp))
        {
            oldest_set = true;
            oldest = ready_frame;
        }
    }
    if (oldest_set == false)
    {
        ESP_LOGI(TAG, "NOT FOUND.");
        return ERROR_CODE_END_OF_FILE;
    }
    *frame = oldest;
    return ERROR_CODE_OK;
}

static bool read_frame(FILE *file, storage_frame_t *frame)
{
    if (file == NULL || frame == NULL)
    {
        ESP_LOGE(TAG, "NULL error");
        return false;
    }

    int_storage_frame_t new_frame = {0};
    long offset = ftell(file);
    size_t read = fread(&new_frame, sizeof(int_storage_frame_t), 1, file);
    if (read == 1)
    {
        frame->data_offset_from_frame_start = sizeof(int_storage_frame_t);
        frame->file_offset = offset;
        frame->frame_size = new_frame.frame_size;
        frame->frame_used_size = new_frame.frame_used_size;
        frame->timestamp = new_frame.timestamp;
        frame->used = new_frame.used;

        int seeked = fseek(file, new_frame.frame_size, SEEK_CUR);
        if (seeked != 0 && feof(file) != 0)
        {
            ESP_LOGI(TAG, "Failed to advance frame by %i because end of file reached.", new_frame.frame_size);
            return false;
        }
        return true;
    }
    else
    {
        if (feof(file) != 0)
        {
            ESP_LOGI(TAG, "Failed to read because end of file reached.");
            return false;
        }
        ESP_LOGE(TAG, "Read size error. %tu.", read);
        return false;
    }
}

static error_code_t load_frame(FILE *file, storage_frame_t frame, sensor_value_packet_handle_t packet)
{
    int seek_result = fseek(file, frame.file_offset + frame.data_offset_from_frame_start, SEEK_SET);
    if (seek_result != 0)
    {
        ESP_LOGE(TAG, "Failed to seek to frame data start. File offset: %u. Frame size: %u (used: %u). Start offset: %u", frame.file_offset, frame.frame_size, frame.frame_used_size, frame.data_offset_from_frame_start);
        return ERROR_CODE_END_OF_FILE;
    }

    long length = get_file_length(file);
    long start_position = ftell(file);
    // ESP_LOGI(TAG, "Started: %lu. Length: %lu.", start_position, length);

    uint32_t bytesRead = 0;
    while (bytesRead < frame.frame_used_size)
    {
        const size_t obj_size = sizeof(storage_value_packet_t);
        storage_value_packet_t storage_packet = {0};
        size_t read = fread(&storage_packet, 1, obj_size, file);
        if (read != obj_size)
        {
            ESP_LOGE(TAG, "Failed to read storage value packet. StartOffset: %lu. File size: %lu, Read: %tu. Size: %tu. BytesRead: %tu. FrameSize: %tu. EOF: %u.", start_position, length, read, obj_size, bytesRead, frame.frame_used_size, feof(file));
            return ERROR_CODE_END_OF_FILE;
        }
        bytesRead += read;
        // ESP_LOGI(TAG, "Loaded value with instance: %u and metric: %u. Read: : %u. At position: %lu.", (int)storage_packet.instance, (int)storage_packet.metric, bytesRead, length + bytesRead - read);
        ERROR_CODE_CHECK_RETURN_LOG_E(sensor_value_packet_add_value(packet, storage_packet.instance, storage_packet.metric, storage_packet.value), TAG, "Failed to add read storage packet to sensor value packet.");
    }
    return ERROR_CODE_OK;
}

static error_code_t mark_frame_as_unused(FILE *file, storage_frame_t frame)
{
    int seek_result = fseek(file, frame.file_offset, SEEK_SET);
    if (seek_result != 0)
    {
        if (feof(file) != 0)
        {
            ESP_LOGE(TAG, "Failed to seek to file offset: %u to mark frame as unused. End of file reached.", frame.file_offset);
            return ERROR_CODE_END_OF_FILE;
        }
        ESP_LOGE(TAG, "For unkown reason failed to seek to file offset: %u to mark frame as unused.", frame.file_offset);
        return ERROR_CODE_END_OF_FILE;
    }
    int_storage_frame_t storage_frame = {0};
    storage_frame.frame_size = frame.frame_size;
    storage_frame.frame_used_size = frame.frame_used_size;
    storage_frame.timestamp = frame.timestamp;
    storage_frame.used = false;
    size_t written = fwrite(&storage_frame, sizeof(int_storage_frame_t), 1, file);
    if (written != 1)
    {
        return ERROR_CODE_FILE_OPERATION_FAILURE;
    }
    return ERROR_CODE_OK;
}

static error_code_t find_reusable_frame(FILE *file, uint16_t min_frame_size, storage_frame_t *frame)
{
    int res = fseek(file, 0, SEEK_SET);
    if (res != 0)
    {
        if (feof(file) != 0)
        {
            ESP_LOGI(TAG, "Failed to set file position to 0 because end of file.");
            return ERROR_CODE_NOT_FOUND;
        }
        ESP_LOGI(TAG, "Failed to set file position to 0.");
        return ERROR_CODE_FILE_OPERATION_FAILURE;
    }

    long size = get_file_length(file);
    storage_frame_t current_fit = {0};
    bool current_fit_found = false;
    while (ftell(file) < size)
    {
        storage_frame_t ready_frame = {0};
        if (read_frame(file, &ready_frame) == false)
        {
            break;
        }
        if (ready_frame.used == false && ready_frame.frame_size >= min_frame_size)
        {
            if (current_fit_found)
            {
                if (ready_frame.frame_size <= current_fit.frame_size)
                {
                    current_fit = ready_frame;
                }
            }
            else
            {
                current_fit = ready_frame;
                current_fit_found = true;
            }
        }
    }
    if (current_fit_found)
    {
        *frame = current_fit;
        return ERROR_CODE_OK;
    }
    else
    {
        return ERROR_CODE_NOT_FOUND;
    }
}

static error_code_t write_reused_frame(FILE *file, storage_frame_t old, sensor_value_packet_handle_t packet)
{
    int seek_result = fseek(file, old.file_offset, SEEK_SET);
    if (seek_result != 0)
    {
        ESP_LOGE(TAG, "Failed to add file_offset to the curren position.");
        return ERROR_CODE_FILE_OPERATION_FAILURE;
    }

    time_stamp_t time = 0;
    ERROR_CODE_CHECK_RETURN(sensor_value_packet_get_time(packet, &time));

    int_storage_frame_t new_frame = {
        .frame_size = old.frame_size,
        .frame_used_size = calculate_frame_size(packet),
        .timestamp = time,
        .used = true};
    size_t written = fwrite(&new_frame, sizeof(int_storage_frame_t), 1, file);
    if (written != 1)
    {
        ESP_LOGE(TAG, "Failed to overwrite frame header.");
        return ERROR_CODE_FILE_OPERATION_FAILURE;
    }
    ERROR_CODE_CHECK_RETURN(write_payload_to_file(file, packet));
    return ERROR_CODE_OK;
}

static size_t calculate_frame_size(sensor_value_packet_handle_t packet)
{
    uint8_t count = 0;
    error_code_t ret = sensor_value_packet_get_datapoint_count(packet, &count);
    if (ret != ERROR_CODE_OK)
    {
        return 0;
    }
    return count * sizeof(storage_value_packet_t);
}

static error_code_t write_new_frame(FILE *file, sensor_value_packet_handle_t packet)
{
    long eof = get_file_length(file);
    int seek_result = fseek(file, eof, SEEK_SET);
    if (seek_result != 0 && feof(file) == 0)
    {
        ESP_LOGI(TAG, "Can't seek to end.");
        return ERROR_CODE_FILE_OPERATION_FAILURE;
    }

    time_stamp_t time = 0;
    ERROR_CODE_CHECK_RETURN_LOG_E(sensor_value_packet_get_time(packet, &time), TAG, "Retrieving time for write from sensor_value_packet failed with RC:%i.", (int)__err);

    size_t p_size = calculate_frame_size(packet);
    // ESP_LOGI(TAG, "Writing frame of size: %tu. File size was: %lu.",p_size, eof);

    int_storage_frame_t new_frame = {
        .frame_size = p_size,
        .frame_used_size = p_size,
        .timestamp = time,
        .used = true};
    size_t written = fwrite(&new_frame, sizeof(int_storage_frame_t), 1, file);
    if (written != 1)
    {
        ESP_LOGE(TAG, "fwrite resulted in %tu objects written.", written);
        return ERROR_CODE_FILE_OPERATION_FAILURE;
    }
    ERROR_CODE_CHECK_RETURN_LOG_E(write_payload_to_file(file, packet), TAG, "Failed to write payload of frame.");
    ESP_LOGI(TAG, "Write new frame at: %lu. New position at: %lu. Tell: %lu. Expected: %tu.", eof, get_file_length(file), ftell(file), calculate_frame_size(packet));
    return ERROR_CODE_OK;
}

static error_code_t write_payload_to_file(FILE *file, sensor_value_packet_handle_t packet)
{
    uint8_t count = 0;
    ERROR_CODE_CHECK_RETURN(sensor_value_packet_get_datapoint_count(packet, &count));
    for (uint8_t i = 0; i < count; i++)
    {
        sensor_instance_t instance = 0;
        sensor_metric_t metric = (sensor_metric_t)0;
        sensor_value_t value = (sensor_value_t)0;
        // ERROR_CODE_CHECK_RETURN_LOG_E(sensor_value_packet_get_datapoint(packet, i, &instance, &metric, &value), TAG, "Failed to get datapoint at index %i. RC: %i.", i, (int)__err);
        storage_value_packet_t storage_packet = {
            .instance = instance,
            .metric = metric,
            .value = value};
        size_t written = fwrite(&storage_packet, sizeof(storage_value_packet_t), 1, file);
        if (written != 1)
        {
            ESP_LOGI(TAG, "fwrite resulted in %tu objects written.", written);
            return ERROR_CODE_FILE_OPERATION_FAILURE;
        }
        ESP_LOGI(TAG, "Write value with timestamp %llu, instance: %u and metric %u.", packet->time, (int)instance, (int)metric);
    }
    return ERROR_CODE_OK;
}

static long get_file_length(FILE *file)
{
    long it = ftell(file);

    int res = fseek(file, 0, SEEK_SET);
    if (res != 0)
    {
        if (feof(file) != 0)
        {
            ESP_LOGI(TAG, "Failed to set file position to 0 because end of file reached.");
            return 0;
        }
        ESP_LOGI(TAG, "Failed to set file position to 0.");
        return 0;
    }

    if (fseek(file, 0L, SEEK_END) != 0)
    {
        return 0;
    }
    long size = ftell(file);
    if (fseek(file, 0, SEEK_SET) != 0)
    {
        return 0;
    }

    long ftel = ftell(file);
    while (ftel < size)
    {
        storage_frame_t frame = {0};
        bool success = read_frame(file, &frame);
        if (success == false)
        {
            ESP_LOGI(TAG, "Read frame failed.");
            return ftel;
        }
        // ESP_LOGI(TAG, "Found frame at: %u. Length of %u.", frame.file_offset, frame.frame_size + frame.data_offset_from_frame_start);
        ftel = ftell(file);
    }
    long actual_length = ftell(file);
    if (fseek(file, it, SEEK_SET) != 0)
    {
        return 0;
    }
    return actual_length;
}
