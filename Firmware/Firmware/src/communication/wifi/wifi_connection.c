/**
 * @file connection.c
 * @author Rolf Moerland (rolf.moerland@student.fontys.nl)
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation of the connection that use Wifi.
 * @version 0.1 2022-06-24 Initial version
 * @date 2022-06-26
 *
 * @copyright Copyright (c) 2022
 *
 */

// System includes
#include <freertos/FreeRTOS.h>
#include <freertos/event_groups.h>
#include <esp_system.h>
#include <esp_wifi.h>
#include <esp_event.h>
#include <esp_log.h>
#include <esp_err.h>
#include <esp_netif.h>

// User includes
#include "communication/wifi/wifi_connection.h"

// Macros
#define CONNECT_FAILED_BIT BIT10
#define CONNECT_IN_PROGRESS_BIT BIT11
#define CONNECT_SUCCEEDED_BIT BIT12

// Private globals
/* FreeRTOS event group to signal when we are connected*/
static const char *TAG = "WIFI CONN";

// Private function declarations

extern void wifi_task_runner(void *task);
static void end_wifi_task(wifi_connection_handle_t connection);
static error_code_t format_ntp_values(wifi_connection_handle_t connection, int *time, int *date, int *epoch);

// Public functions

extern error_code_t wifi_connection_ctor(wifi_connection_handle_t handle)       //setup wifi connection handler
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_RETURN(connection_ctor((connection_handle_t)handle));
    handle->status_code = 0;

    handle->super.vtable.start_connect_to_network = (connection_start_connect_to_network_m)wifi_connection_start_connect_to_network;
    handle->super.vtable.send_message = (connection_send_message_m)wifi_connection_send_message;
    handle->super.vtable.get_state = (connection_get_connection_state_m)wifi_connection_get_connection_state;
    handle->event_group = xEventGroupCreateStatic(&handle->event_group_data);

    return ERROR_CODE_OK;
}

extern void wifi_connection_dtor(wifi_connection_handle_t handle)          //destroy stuff (might want to take a look at this when implementing a sleep mode)
{
    if (IS_VALID_HANDLE(handle) == false)
    {
        at_command_dtor(&handle->coap);
        connection_dtor(&handle->super);
    }
}

extern error_code_t wifi_connection_wait_until_connect_finished(wifi_connection_handle_t handle)        //make sure that main loop does not continue running until system is actually connected to network
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);

    xEventGroupWaitBits(handle->event_group,
                        CONNECT_FAILED_BIT | CONNECT_SUCCEEDED_BIT,
                        pdFALSE,
                        pdFALSE,
                        portMAX_DELAY);
    return ERROR_CODE_OK;
}

// Public virtual functions

extern error_code_t wifi_connection_start_connect_to_network(wifi_connection_handle_t connection)
{
    ERROR_CODE_CHECK_VALID_HANDLE(connection);
    connection->task_handle = xTaskCreateStatic(
        wifi_task_runner,
        "Wifi connection",
        WIFI_CONNECTION_STACK_SIZE,
        (void *)connection,
        tskIDLE_PRIORITY + 1,
        connection->stack,
        &connection->task);
    xEventGroupSetBits(connection->event_group, CONNECT_IN_PROGRESS_BIT);
    return ERROR_CODE_OK;
}

extern error_code_t wifi_connection_send_message(wifi_connection_handle_t connection, const backend_message_handle_t message)
{
    ERROR_CODE_CHECK_VALID_HANDLE(connection);
    ERROR_CODE_CHECK_NOT_NULL(message, ERROR_CODE_INVALID_ARG);
    ESP_LOGI(TAG, "Starting publish done.");
    ERROR_CODE_CHECK_RETURN_LOG_E(assemble_data(&connection->coap, message), TAG, "Failed to assemble data.");
    ERROR_CODE_CHECK_RETURN_LOG_E(checkSendCommandString(&connection->coap, CMD_CACTIONE, ACK_RESPONSE, RESPONSE_TIME), TAG, "Failed to send data.");
    connection->status_code = get_status_code(&connection->coap);
    ESP_LOGI(TAG, "Publish done. Status code is %u", connection->status_code);
    return ERROR_CODE_OK;
}

extern error_code_t wifi_connection_get_connection_state(wifi_connection_handle_t connection, connection_state_t *state)
{
    ERROR_CODE_CHECK_VALID_HANDLE(connection);
    ERROR_CODE_CHECK_NOT_NULL(state, ERROR_CODE_INVALID_ARG);

    EventBits_t bits = xEventGroupGetBits(connection->event_group);

    if ((bits & CONNECT_SUCCEEDED_BIT) == CONNECT_SUCCEEDED_BIT)
    {
        *state = CONNECTION_STATE_CONNECTED;
    }
    else if ((bits & CONNECT_FAILED_BIT) == CONNECT_FAILED_BIT)
    {
        *state = CONNECTION_STATE_DISCONNECTED;
    }
    else if ((bits & CONNECT_IN_PROGRESS_BIT) == CONNECT_IN_PROGRESS_BIT)
    {
        *state = CONNECTION_STATE_CONNECTING;
    }
    else
    {
        *state = CONNECTION_STATE_UNINITED;
    }
    return ERROR_CODE_OK;
}

extern error_code_t wifi_connection_get_ntp_values(wifi_connection_handle_t connection, int64_t *time, int64_t *date, int32_t *epoche_value)
{
    ERROR_CODE_CHECK_VALID_HANDLE(connection);
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    // connection->coap.keep_data = true;
    // ERROR_CODE_CHECK_RETURN(checkSendCommandString(&connection->coap, CMD_GET_NTP_TIME, ACK_RESPONSE, RESPONSE_TIME));
    // connection->coap.keep_data = false;

    int timeValue = 0;
    int dateValue = 0;
    int epochValue = 0;
    int *thisTime = &timeValue;
    int *thisDate = &dateValue;
    int *thisEpochValue = &epochValue;
    ERROR_CODE_CHECK_RETURN(format_ntp_values(connection, thisTime, thisDate, thisEpochValue));
    *time = *thisTime;
    *date = *thisDate;
    *epoche_value = *thisEpochValue;

    return ERROR_CODE_OK;
}

// Private functions

static error_code_t format_ntp_values(wifi_connection_handle_t connection, int *time, int *date, int *epoch)
{
    ESP_LOGI(TAG, "DOING FORMAT NTP VALUES NOW");
    char tempMessage[NTP_LENGTH + 1];
    // char *index = strchr(connection->coap.data, '"');
    // strncpy(tempMessage, index + 1, 17);
    // tempMessage[17] = '\0';
    get_ntp(&connection->coap, tempMessage);
    
    char timeMessage[18];
    memcpy(&timeMessage[0], &tempMessage[8], 17 * sizeof(char));
    timeMessage[17] = '\0';
    ESP_LOGI(TAG, "time = %s", timeMessage);

    DateTime dateTime;
    sscanf(timeMessage, "%d/%d/%d,%d:%d:%d", &dateTime.year, &dateTime.month, &dateTime.day, &dateTime.hour, &dateTime.minute, &dateTime.second);
    // Define the start time since 1 January 2024, 00:00:00
    struct tm start_time;
    start_time.tm_year = 2024;
    start_time.tm_mon = 0;
    start_time.tm_mday = 1;
    start_time.tm_hour = 0;
    start_time.tm_min = 0;
    start_time.tm_sec = 0;
    start_time.tm_isdst = -1;

    struct tm target_time;
    target_time.tm_year = (dateTime.year + 2000);
    ESP_LOGI(TAG, "time = %i", (dateTime.year + 2000));
    target_time.tm_mon = dateTime.month - 1;
    ESP_LOGI(TAG, "time = %i", dateTime.month);
    target_time.tm_mday = dateTime.day;
    ESP_LOGI(TAG, "time = %i", dateTime.day);
    target_time.tm_hour = dateTime.hour;
    ESP_LOGI(TAG, "time = %i", dateTime.hour);
    target_time.tm_min = dateTime.minute;
    ESP_LOGI(TAG, "time = %i", dateTime.minute);
    target_time.tm_sec = dateTime.second;
    ESP_LOGI(TAG, "time = %i", dateTime.second);
    target_time.tm_isdst = -1;

    // Convert both times now to epoch time
    time_t start_epoch = mktime(&start_time);
    time_t target_epoch = mktime(&target_time);

    // Calculate the difference in seconds
    uint32_t seconds_since_start = difftime(target_epoch, start_epoch);

    ESP_LOGI("TIME DIFFERENCE", "seconds:  %i\n", seconds_since_start);

    dateTime.minute += 30;
    dateTime.hour += 1;

    if (dateTime.minute >= HOUR)
    {
        dateTime.hour += 1;
        dateTime.minute = dateTime.minute % HOUR;
    }

    if (dateTime.hour >= 24)
    {
        dateTime.day += 1;
        dateTime.hour = dateTime.hour % DAY;
    }

    uint16_t newDate = 0;
    newDate |= ((uint16_t)dateTime.day << 11);
    newDate |= ((uint16_t)dateTime.month << 7);
    newDate |= (uint16_t)dateTime.year;
    uint32_t newTime = 0;
    newTime |= ((uint32_t)dateTime.hour << 12);
    newTime |= ((uint32_t)dateTime.minute << 6);
    newTime |= (uint32_t)dateTime.second;
    

    *date = newDate;
    *time = newTime;
    *epoch = seconds_since_start;
    return ERROR_CODE_OK;
}

static void coap_connect(wifi_connection_handle_t connection)
{

    vTaskDelay(3000/portTICK_PERIOD_MS);
    ESP_LOGI(TAG, "Checking UART bus.");
    error_code_t error = at_command_ctor(&connection->coap);
    if (error != ERROR_CODE_OK)
    {
        ESP_LOGI(TAG, "UART connection failed.");
        xEventGroupSetBits(connection->event_group, CONNECT_FAILED_BIT);
        end_wifi_task(connection);
    }
    vTaskDelay(3000/portTICK_PERIOD_MS);

    ESP_LOGI(TAG, "Connecting to APN");
    error = conf_APN(&connection->coap);

    if (error != ERROR_CODE_OK)
    {
        ESP_LOGI(TAG, "Failed to connect to APN.");
        xEventGroupSetBits(connection->event_group, CONNECT_FAILED_BIT);
        end_wifi_task(connection);
    }
    ESP_LOGI(TAG, "Making CoAP handle.");
    
    error = init_con(&connection->coap);

    if (error != ERROR_CODE_OK)
    {
        ESP_LOGI(TAG, "Failed to make CoAP handle.");
        ESP_LOGI(TAG, "Restarting SIM module.");
        restart_hardware(&connection->coap);
        xEventGroupSetBits(connection->event_group, CONNECT_FAILED_BIT);
        end_wifi_task(connection);
    }

    ESP_LOGI(TAG, "Configuring CoAP url.");
    error = conf_url(&connection->coap);
    if (error != ERROR_CODE_OK)
    {
        ESP_LOGI(TAG, "Failed to configure CoAP url.");
        xEventGroupSetBits(connection->event_group, CONNECT_FAILED_BIT);
        end_wifi_task(connection);
    }

    ESP_LOGI(TAG, "APN Connected.");

    error = conf_ntp(&connection->coap);
    if (error != ERROR_CODE_OK)
    {
        ESP_LOGI(TAG, "Failed to configure ntp url.");
        xEventGroupSetBits(connection->event_group, CONNECT_FAILED_BIT);
        end_wifi_task(connection);
    }

    ESP_LOGI(TAG, "NTP Connected.");

        ESP_LOGI(TAG, "Retrieving IMEI");
    char imeiBuf[200];
    char *endptr;
    error = get_imei(&connection->coap, imeiBuf);
    long long int imei = strtoll(imeiBuf, &endptr, 10);
    if (error != ERROR_CODE_OK)
    {
        ESP_LOGI(TAG, "IMEI retrieval failed.");
        xEventGroupSetBits(connection->event_group, CONNECT_FAILED_BIT);
        end_wifi_task(connection);
    }
    connection->super.vtable.imei = imei;
    ESP_LOGI(TAG, "IMEI is: %lld", connection->super.vtable.imei);

    xEventGroupSetBits(connection->event_group, CONNECT_SUCCEEDED_BIT);
    // end_wifi_task(connection);
}

extern error_code_t configure_deep_sleep(wifi_connection_handle_t connection) {
    error_code_t error = checkSendCommandString(&connection->coap, "AT+CEDRXS=1,5,\"0000\"", "OK", RESPONSE_TIME);
    if (error != ERROR_CODE_OK) {
        ESP_LOGE(TAG, "Failed to configure eDRX.");
        return error;
    }

    error = checkSendCommandString(&connection->coap, "AT&W", "OK", RESPONSE_TIME);
    if (error != ERROR_CODE_OK) {
        ESP_LOGE(TAG, "Failed to save configuration.");
        return error;
    }

    return ERROR_CODE_OK;
}

extern void wifi_task_runner(void *param)
{
    ESP_LOGI(TAG, "Starting connection.");
    wifi_connection_handle_t connection = (wifi_connection_handle_t)param;

    coap_connect(connection);

    xEventGroupSetBits(connection->event_group, CONNECT_SUCCEEDED_BIT);
    xEventGroupClearBits(connection->event_group, CONNECT_IN_PROGRESS_BIT);

    ESP_LOGI(TAG, "Connected to backend");

    // Configure deep sleep after successful connection
    ERROR_CODE_CHECK_RETURN_LOG_E(configure_deep_sleep(connection), TAG, "Failed to configure deep sleep.");

    end_wifi_task(connection);
}

static void end_wifi_task(wifi_connection_handle_t connection)
{
    ESP_LOGI(TAG, "Done");
    vTaskDelete(connection->task_handle); // Delete current task.
    vTaskDelay(portMAX_DELAY);
    /*
    while (1)
    {
    }
    */
}