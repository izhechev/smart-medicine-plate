/**
 * @file mqtt_handler.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation of the module that handles MQTT (assumes the WiFi network connection is already established).
 * @version 0.1
 * @date 2022-06-27
 * 
 * @copyright Copyright (c) 2022
 * 
 */

// System includes
#include <freertos/FreeRTOS.h>
#include <freertos/event_groups.h>
#include <esp_log.h>
#include <esp_err.h>
#include <mqtt_client.h>

// User includes
#include "base/error_code.h"
#include "communication/wifi/mqtt_handler.h"

// Defines
#define MQTT_CONNECTING_BIT         BIT0
#define MQTT_CONNECTED_BIT          BIT1
#define MQTT_FAIL_BIT               BIT2

// Private globals
static const char* TAG = "MQTT_HAND";

// Private functions
void mqtt_event_handler(void* handle_args, esp_event_base_t base, int32_t event_id, void* event_data);
static mqtt_handler_connection_state_t map_event_bits_to_state(EventBits_t bits);

// Public functions

extern error_code_t mqtt_handler_ctor(mqtt_handler_handle_t handle)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    handle->event_group = xEventGroupCreateStatic(&handle->event_group_data);
    handle->mqtt_was_inited = false;
    return ERROR_CODE_OK;
}

extern void mqtt_handler_dtor(mqtt_handler_handle_t handle)
{
    if (IS_VALID_HANDLE(handle))
    {
        if (handle->mqtt_was_inited)
        {
            // Keep inited true so that if dtor is called multiple times it will attempt to dtor
            // multiple times if the last destroy call failed.
            handle->mqtt_was_inited = (esp_mqtt_client_destroy(handle->client) != ESP_OK);
        }
    }
}

extern error_code_t mqtt_handler_start_connect(mqtt_handler_handle_t handle)
{   
    ERROR_CODE_CHECK_VALID_HANDLE(handle);

    esp_mqtt_client_config_t mqtt_cfg = { 0 };
    mqtt_cfg.uri = "mqtt://broker.emqx.io";
    mqtt_cfg.port = 1883;
    mqtt_cfg.protocol_ver = MQTT_PROTOCOL_V_3_1_1;
    mqtt_cfg.keepalive = 30;

    handle->client = esp_mqtt_client_init(&mqtt_cfg);
    ERROR_CODE_CHECK_NOT_NULL(handle->client, ERROR_CODE_INTERNAL_FAILURE);
    handle->mqtt_was_inited = true;

    /* The last argument may be used to pass data to the event handler, in this example mqtt_event_handler */
    xEventGroupSetBits(handle->event_group, MQTT_CONNECTING_BIT);
    ESP_ERROR_CHECK(esp_mqtt_client_register_event(handle->client, ESP_EVENT_ANY_ID, mqtt_event_handler, handle));
    ESP_ERROR_CHECK(esp_mqtt_client_start(handle->client));
    
    return ERROR_CODE_OK;
}

extern error_code_t mqtt_handler_send_message(mqtt_handler_handle_t handle, const char* topic, const char* payload, size_t payload_size)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_NOT_NULL(topic, ERROR_CODE_INVALID_ARG);
    
    int res = esp_mqtt_client_publish(handle->client, topic, payload, payload_size, 1, 0);
    if (res == -1)
    {
        ESP_LOGI(TAG, "Publish failed.");
        return ERROR_CODE_INTERNAL_FAILURE;
    }
    return ERROR_CODE_OK;
}

extern error_code_t mqtt_handler_get_connection_state(mqtt_handler_handle_t handle, mqtt_handler_connection_state_t* state)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    *state= map_event_bits_to_state(xEventGroupGetBits(handle->event_group));
    return ERROR_CODE_OK;
}

extern error_code_t mqtt_handler_wait_until_result(mqtt_handler_handle_t handle, TickType_t wait_time, mqtt_handler_connection_state_t* state)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    EventBits_t bits = xEventGroupWaitBits(handle->event_group, MQTT_CONNECTED_BIT | MQTT_FAIL_BIT, pdFALSE, pdFALSE, wait_time);
    *state= map_event_bits_to_state(bits);
    return ERROR_CODE_OK;
}

// Private functions

void mqtt_event_handler(void* handle_args, esp_event_base_t base, int32_t event_id, void* event_data)
{
    ESP_LOGD(TAG, "Event dispatched from event loop base=%s, event_id=%d", base, event_id);
    mqtt_handler_handle_t connection = (mqtt_handler_handle_t)handle_args;
    if (connection == NULL)
    {
        ESP_LOGE(TAG, "MQTT even handler called without handle_args. Aborting handler.");
        return;
    }

    esp_mqtt_event_handle_t event = event_data;
    esp_mqtt_client_handle_t client = event->client;
    int msg_id;
    switch ((esp_mqtt_event_id_t)event_id)
    {
    case MQTT_EVENT_CONNECTED:
        ESP_LOGI(TAG, "MQTT_EVENT_CONNECTED");
        // msg_id = esp_mqtt_client_publish(client, "/topic/qos1", "data_3", 4, 1, 0);
        // ESP_LOGI(TAG, "sent publish successful, msg_id=%d", msg_id);
        xEventGroupSetBits(connection->event_group, MQTT_CONNECTED_BIT);
        break;
    case MQTT_EVENT_DISCONNECTED:
        xEventGroupSetBits(connection->event_group, MQTT_FAIL_BIT);
        ESP_LOGI(TAG, "MQTT_EVENT_DISCONNECTED. ET: %u, CRC %u, ERRNO: %u.", (int)event->error_handle->error_type, (int)event->error_handle->connect_return_code, (int)event->error_handle->esp_transport_sock_errno);
        break;

    case MQTT_EVENT_SUBSCRIBED:
        ESP_LOGI(TAG, "MQTT_EVENT_SUBSCRIBED, msg_id=%d", event->msg_id);
        msg_id = esp_mqtt_client_publish(client, "/topic/qos0", "data", 4, 0, 0);
        ESP_LOGI(TAG, "sent publish successful, msg_id=%d", msg_id);
        break;
    case MQTT_EVENT_UNSUBSCRIBED:
        ESP_LOGI(TAG, "MQTT_EVENT_UNSUBSCRIBED, msg_id=%d", event->msg_id);
        break;
    case MQTT_EVENT_PUBLISHED:
        ESP_LOGI(TAG, "MQTT_EVENT_PUBLISHED, msg_id=%d", event->msg_id);
        break;
    case MQTT_EVENT_DATA:
        ESP_LOGI(TAG, "MQTT_EVENT_DATA");
        printf("TOPIC=%.*s\r\n", event->topic_len, event->topic);
        printf("DATA=%.*s\r\n", event->data_len, event->data);
        break;
    case MQTT_EVENT_ERROR:
        ESP_LOGI(TAG, "MQTT_EVENT_ERROR");
        break;
    default:
        ESP_LOGI(TAG, "Other event id:%d", event->event_id);
        break;
    }
}

static mqtt_handler_connection_state_t map_event_bits_to_state(EventBits_t bits)
{
    if ((bits & MQTT_CONNECTED_BIT) == MQTT_CONNECTED_BIT)
    {
        return MQTT_HANDLER_CONNECTION_STATE_CONNECTED;
    }
    else if ((bits & MQTT_FAIL_BIT) == MQTT_FAIL_BIT)
    {
        return MQTT_HANDLER_CONNECTION_STATE_FAILED;
    }
    else if ((bits & MQTT_CONNECTING_BIT) == MQTT_CONNECTING_BIT)
    {
        return MQTT_HANDLER_CONNECTION_STATE_CONNECTING;
    }
    else
    {
        return MQTT_HANDLER_CONNECTION_STATE_DISCONNECTED;
    }
}
