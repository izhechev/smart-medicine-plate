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


#include <mqtt_client.h>

// User includes
#include "communication/wifi/wifi_handler.h"
#include "communication/wifi/mqtt_handler.h"
#include "communication/wifi/wifi_connection.h"

// Macros

#define CONNECT_FAILED_BIT          BIT10
#define CONNECT_IN_PROGRESS_BIT     BIT11
#define CONNECT_SUCCEEDED_BIT       BIT12

// Private globals
/* FreeRTOS event group to signal when we are connected*/
static const char* TAG = "WIFI CONN";

// Private function declarations

extern void wifi_task_runner(void* task);
static void end_wifi_task(wifi_connection_handle_t connection);

// Public functions

extern error_code_t wifi_connection_ctor(wifi_connection_handle_t handle)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_RETURN(connection_ctor((connection_handle_t)handle));

    handle->super.vtable.start_connect_to_network = (connection_start_connect_to_network_m)wifi_connection_start_connect_to_network;
    handle->super.vtable.send_message = (connection_send_message_m)wifi_connection_send_message;
    handle->super.vtable.get_state = (connection_get_connection_state_m)wifi_connection_get_connection_state;
    handle->event_group = xEventGroupCreateStatic(&handle->event_group_data);
    ERROR_CODE_CHECK_RETURN(wifi_handler_init());
    ERROR_CODE_CHECK_RETURN(mqtt_handler_ctor(&handle->mqtt));

    return ERROR_CODE_OK;
}


extern void wifi_connection_dtor(wifi_connection_handle_t handle)
{
    if (IS_VALID_HANDLE(handle) == false)
    {
        connection_dtor(handle);
        mqtt_handler_dtor(&handle->mqtt);
        wifi_handler_destroy();
    }
}

extern error_code_t wifi_connection_wait_until_connect_finished(wifi_connection_handle_t handle)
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
        (void*)connection,
        tskIDLE_PRIORITY,
        connection->stack,
        &connection->task);
    xEventGroupSetBits(connection->event_group, CONNECT_IN_PROGRESS_BIT);
    return ERROR_CODE_OK;
}

extern error_code_t wifi_connection_send_message(wifi_connection_handle_t connection, const backend_message_t* message)
{
    ERROR_CODE_CHECK_VALID_HANDLE(connection);
    ERROR_CODE_CHECK_NOT_NULL(message, ERROR_CODE_INVALID_ARG);
    ESP_LOGI(TAG, "Starting publish done.");
    ERROR_CODE_CHECK_RETURN(mqtt_handler_send_message(&connection->mqtt, message->topic, (const char*)message->payload, message->payload_size));
    ESP_LOGI(TAG, "Publish done.");
    return ERROR_CODE_OK;
}

extern error_code_t wifi_connection_get_connection_state(wifi_connection_handle_t connection, connection_state_t* state)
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

// Private functions

static void wifi_connect(wifi_connection_handle_t connection)
{
    wifi_handler_connection_state_t wifi_state;
    ESP_LOGI(TAG, "Getting wifi handler connection state.");
    error_code_t rc = wifi_handler_get_state(&wifi_state);
    if (ERROR_CODE_IS_NOT_GOOD(rc))
    {
        ESP_LOGE(TAG, "Failed to get for WiFi handler connection state.");
        xEventGroupSetBits(connection->event_group, CONNECT_FAILED_BIT);
        end_wifi_task(connection);
    }
    if (wifi_state != WIFI_HANDLER_CONNECTION_STATE_CONNECTED)
    {
        rc = wifi_handler_start_connect();
        if (ERROR_CODE_IS_NOT_GOOD(rc))
        {
            ESP_LOGE(TAG, "Failed to start for WiFi handler connect.");
            xEventGroupSetBits(connection->event_group, CONNECT_FAILED_BIT);
            end_wifi_task(connection);
        }
    }

    ESP_LOGI(TAG, "Waiting for wifi handler connect result.");

    rc = wifi_handler_wait_until_result(portMAX_DELAY, &wifi_state);
    if (ERROR_CODE_IS_NOT_GOOD(rc))
    {
        ESP_LOGE(TAG, "Failed to wait for WiFi handler connection result.");
        xEventGroupSetBits(connection->event_group, CONNECT_FAILED_BIT);
        end_wifi_task(connection);
    }
    if (wifi_state != WIFI_HANDLER_CONNECTION_STATE_CONNECTED)
    {
        ESP_LOGE(TAG, "WiFi handler connection resulted in a non connected state: %u.", (int)wifi_state);
        xEventGroupSetBits(connection->event_group, CONNECT_FAILED_BIT);
        end_wifi_task(connection);
    }

    ESP_LOGI(TAG, "WIFI connected.");
}

static void mqtt_connect(wifi_connection_handle_t connection)
{
    ESP_LOGI(TAG, "Getting MQTT connection state.");
    mqtt_handler_connection_state_t mqtt_state;
    error_code_t rc = mqtt_handler_get_connection_state(&connection->mqtt, &mqtt_state);
    if (ERROR_CODE_IS_NOT_GOOD(rc))
    {
        ESP_LOGE(TAG, "Failed to start for MQTT connection status.");
        xEventGroupSetBits(connection->event_group, CONNECT_FAILED_BIT);
        end_wifi_task(connection);
    }
    if (mqtt_state == MQTT_HANDLER_CONNECTION_STATE_CONNECTED)
    {
        ESP_LOGI(TAG, "MQTT already connected. Not reconnecting.");
        return;
    }
    ESP_LOGI(TAG, "Start MQTT connect.");

    rc = mqtt_handler_start_connect(&connection->mqtt);
    if (ERROR_CODE_IS_NOT_GOOD(rc))
    {
        ESP_LOGE(TAG, "Failed to start for MQTT connection result.");
        xEventGroupSetBits(connection->event_group, CONNECT_FAILED_BIT);
        end_wifi_task(connection);
    }

    ESP_LOGI(TAG, "Waiting MQTT handler connect result.");
    rc = mqtt_handler_wait_until_result(&connection->mqtt, portMAX_DELAY, &mqtt_state);
    if (ERROR_CODE_IS_NOT_GOOD(rc))
    {
        ESP_LOGE(TAG, "Failed to wait for MQTT connection result.");
        xEventGroupSetBits(connection->event_group, CONNECT_FAILED_BIT);
        end_wifi_task(connection);
    }
    if (mqtt_state != MQTT_HANDLER_CONNECTION_STATE_CONNECTED)
    {
        ESP_LOGE(TAG, "MQTT handler connection resulted in a non connected state: %u.", (int)mqtt_state);
        xEventGroupSetBits(connection->event_group, CONNECT_FAILED_BIT);
        end_wifi_task(connection);
    }
    ESP_LOGI(TAG, "MQTT connected.");
}

extern void wifi_task_runner(void* param)
{
    ESP_LOGI(TAG, "Starting connection.");
    wifi_connection_handle_t connection = (wifi_connection_handle_t)param;

    wifi_connect(connection);
    mqtt_connect(connection);

    xEventGroupSetBits(connection->event_group, CONNECT_SUCCEEDED_BIT);
    xEventGroupClearBits(connection->event_group, CONNECT_IN_PROGRESS_BIT);

    ESP_LOGI(TAG, "Connected.");
    end_wifi_task(connection);
}

static void end_wifi_task(wifi_connection_handle_t connection)
{
    ESP_LOGI(TAG, "Done");
    vTaskDelete(connection->task_handle); // Delete current task.
    vTaskDelay(portMAX_DELAY);
    while (1) {}
}
