/**
 * @file wifi_handler.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Module that handles setting up WiFi and getting and IP.
 * @version 0.1 2022-06-27 Initial version
 * @version 0.2 2022-06-27 Addition of NTP time server to be retrieved from DHCP.
 * @date 2022-06-27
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
#include <esp_sntp.h>

// User includes
#include "base/error_code.h"
#include "communication/wifi/wifi_handler.h"

// Defines
#define WIFI_STARTED_BIT            BIT0
#define WIFI_CONNECTED_BIT          BIT1
#define WIFI_FAIL_BIT               BIT2

#define WIFI_SSID      "juanCunha"
#define WIFI_PASS      "12345678"
#define MAXIMUM_WIFI_RETRY  10
#define WIFI_SCAN_AUTH_MODE_THRESHOLD WIFI_AUTH_WEP

// Private globals
static const char* TAG = "WIFI_HAND";
static EventGroupHandle_t event_group;
static StaticEventGroup_t event_group_data;
static int retry_num;

// Private function declarations
void wifi_event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data);
static wifi_handler_connection_state_t map_event_bits(EventBits_t bits);

// Public functions

extern error_code_t wifi_handler_init(void)
{
    event_group = xEventGroupCreateStatic(&event_group_data);
    retry_num = 0;
    return ERROR_CODE_OK;
}

extern void wifi_handler_destroy(void)
{
    // These API's return errors in case they weren't inited. Just ignore them.

    esp_netif_deinit(); // While not supported, it will be used when supported. Just ignore errors coming out of it.
    esp_wifi_deinit();
}

extern error_code_t wifi_handler_start_connect(void)
{
    xEventGroupSetBits(event_group, WIFI_STARTED_BIT);
    xEventGroupClearBits(event_group, WIFI_CONNECTED_BIT | WIFI_FAIL_BIT);

    ESP_ERROR_CHECK(esp_netif_init());

    ESP_ERROR_CHECK(esp_event_loop_create_default());
    esp_netif_create_default_wifi_sta();

    /**
     * NTP server address could be aquired via DHCP,
     * see following menuconfig options:
     * 'LWIP_DHCP_GET_NTP_SRV' - enable STNP over DHCP
     * 'LWIP_SNTP_DEBUG' - enable debugging messages
     *
     * NOTE: This call should be made BEFORE esp acquires IP address from DHCP,
     * otherwise NTP option would be rejected by default.
     */
#ifdef LWIP_DHCP_GET_NTP_SRV
    sntp_servermode_dhcp(1);      // accept NTP offers from DHCP server, if any
#endif

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    esp_event_handler_instance_t instance_any_id;
    esp_event_handler_instance_t instance_got_ip;
    ESP_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT,
        ESP_EVENT_ANY_ID,
        wifi_event_handler,
        NULL,
        &instance_any_id));
    ESP_ERROR_CHECK(esp_event_handler_instance_register(IP_EVENT,
        IP_EVENT_STA_GOT_IP,
        wifi_event_handler,
        NULL,
        &instance_got_ip));

    wifi_config_t wifi_config = {
        .sta = {
            .ssid = WIFI_SSID,
            .password = WIFI_PASS,
            /* Setting a password implies station will connect to all security modes including WEP/WPA.
             * However these modes are deprecated and not advisable to be used. Incase your Access point
             * doesn't support WPA2, these mode can be enabled by commenting below line */
            .threshold.authmode = WIFI_SCAN_AUTH_MODE_THRESHOLD,
        },
    };
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wifi_config));
    ESP_ERROR_CHECK(esp_wifi_start());
    ESP_ERROR_CHECK(esp_wifi_set_max_tx_power(8));

    ESP_LOGI(TAG, "wifi_init_sta finished.");

    return ERROR_CODE_OK;
}

extern error_code_t wifi_handler_get_state(wifi_handler_connection_state_t* state)
{
    EventBits_t bits = xEventGroupGetBits(event_group);
    *state = map_event_bits(bits);
    return ERROR_CODE_OK;
}

extern error_code_t wifi_handler_wait_until_result(TickType_t wait_time, wifi_handler_connection_state_t* state)
{
    EventBits_t bits = xEventGroupWaitBits(event_group, WIFI_CONNECTED_BIT | WIFI_FAIL_BIT, pdFALSE, pdFALSE, wait_time);
    *state = map_event_bits(bits);
    return ERROR_CODE_OK;
}

// Private functions

void wifi_event_handler(void* handle_args, esp_event_base_t event_base, int32_t event_id, void* event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START)
    {
        esp_wifi_connect();
    }
    else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED)
    {
        if (retry_num < MAXIMUM_WIFI_RETRY)
        {
            esp_wifi_connect();
            retry_num++;
            ESP_LOGI(TAG, "Retry to connect to the AP");
        }
        else
        {
            xEventGroupSetBits(event_group, WIFI_FAIL_BIT);
            xEventGroupClearBits(event_group, WIFI_STARTED_BIT | WIFI_CONNECTED_BIT);
        }
        ESP_LOGI(TAG, "Connect to the AP fail");
    }
    else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_CONNECTED)
    {
        ESP_LOGI(TAG, "Connected to AP.");
    }
    else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP)
    {
        ip_event_got_ip_t* event = (ip_event_got_ip_t*)event_data;
        ESP_LOGI(TAG, "Got ip:" IPSTR, IP2STR(&event->ip_info.ip));
        retry_num = 0;
        xEventGroupSetBits(event_group, WIFI_CONNECTED_BIT);
        xEventGroupClearBits(event_group, WIFI_STARTED_BIT | WIFI_FAIL_BIT);
    }
}

static wifi_handler_connection_state_t map_event_bits(EventBits_t bits)
{
    if ((bits & WIFI_FAIL_BIT) == WIFI_FAIL_BIT)
    {
        return WIFI_HANDLER_CONNECTION_STATE_FAILED;
    }
    else if ((bits & WIFI_CONNECTED_BIT) == WIFI_CONNECTED_BIT)
    {
        return WIFI_HANDLER_CONNECTION_STATE_CONNECTED;
    }
    else if ((bits & WIFI_STARTED_BIT) == WIFI_STARTED_BIT)
    {
        return WIFI_HANDLER_CONNECTION_STATE_CONNECTING;
    }
    else
    {
        return WIFI_HANDLER_CONNECTION_STATE_DISCONNECTED;
    }
}