/**
 * @file ntp_time_provider.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation of the time provider that uses NTP.
 * @version 0.1 2022-06-27
 * @date 2022-06-27
 *
 * @copyright Copyright (c) 2022
 *
 */

// System includes
#include <string.h>
#include <time.h>
#include <sys/time.h>
#include <esp_log.h>
#include <esp_sntp.h>

// User includes
#include "base/error_code.h"
#include "base/time_provider.h"
#include "communication/wifi/npt_time_provider.h"
#include "communication/wifi/wifi_handler.h"

// Macros
#ifndef INET6_ADDRSTRLEN
#define INET6_ADDRSTRLEN 48
#endif
#define EG_FAILED_BIT BIT0
#define EG_SUCCESS_BIT BIT1
#define NTP_MAX_WAIT_TIME 5000

// Don't resync every time as the RTC will also keep
// time but is not every accurate
// https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/system/system_time.html#rtc-timer-clock-sources
// (see research document about this as well).
#define SYNC_AT_LEAST_COUNT 5

// Maximum difference of 2 minutes
// If it is more than either:
// - we skipped a sleep interval
// - or the RTC value is no longer valid
// - or the RTC lost the date from last
// All of these cases are bad and require
// a time resync.
#define MAX_TIME_DIFF_FROM_LAST_RTC_VALUE (2L * 60L * 1000L)

// Private globals
static const char *TAG = "NTP";
RTC_DATA_ATTR static int64_t last_dtor_time = INT64_MIN;
RTC_DATA_ATTR static int32_t no_sync_count = 0;

// Private function declaration
static void sync_time(ntp_time_provider_handle_t provider);
static void initialize_sntp(void);
static void sync_task(void *param);
static void kill_task(ntp_time_provider_handle_t provider);
static time_stamp_t get_mapped_timestamp(void);
static bool has_synced(ntp_time_provider_handle_t provider);
static void start_sync_if_needed(ntp_time_provider_handle_t provider);

// Public functions

extern error_code_t ntp_time_provider_ctor(ntp_time_provider_handle_t provider)
{
    ERROR_CODE_CHECK_VALID_HANDLE(provider);
    ERROR_CODE_CHECK_RETURN(time_provider_ctor((time_provider_handle_t)provider));
    ESP_LOGI(TAG, "Super CTOR.");
    provider->super.vtable.get_time = (time_provider_get_time_m)ntp_time_provider_get_time;
    ESP_LOGI(TAG, "Set super vtable.");
    provider->event_group = xEventGroupCreateStatic(&provider->event_group_data);
    ESP_LOGI(TAG, "Event group created.");
    start_sync_if_needed(provider);
    return ERROR_CODE_OK;
}

extern void ntp_time_provider_dtor(ntp_time_provider_handle_t provider)
{
    if (IS_VALID_HANDLE(provider))
    {
        if (has_synced(provider))
        {
            last_dtor_time = get_mapped_timestamp();
        }
        time_provider_dtor((time_provider_handle_t)provider);
    }
}

// Public virtual functions

extern error_code_t ntp_time_provider_get_time(ntp_time_provider_handle_t provider, time_stamp_t *now)
{
    ERROR_CODE_CHECK_VALID_HANDLE(provider);
    EventBits_t bits = xEventGroupWaitBits(provider->event_group, EG_FAILED_BIT | EG_SUCCESS_BIT, pdFALSE, pdFALSE, pdMS_TO_TICKS(NTP_MAX_WAIT_TIME));

    if ((bits & EG_SUCCESS_BIT) == EG_SUCCESS_BIT)
    {
        *now = get_mapped_timestamp();
        return ERROR_CODE_OK;
    }
    else if ((bits & EG_FAILED_BIT) == EG_FAILED_BIT)
    {
        return ERROR_CODE_INTERNAL_FAILURE;
    }
    else
    {
        return ERROR_CODE_TIMEOUT;
    }
}

// Private function definitions

static void sync_time(ntp_time_provider_handle_t provider)
{
    // wait for time to be set
    int retry = 0;
    const int wait_time = 20;
    const int total_wait_time_allowed = 7500;
    const int retry_count = total_wait_time_allowed / wait_time;
    while (sntp_get_sync_status() == SNTP_SYNC_STATUS_RESET && ++retry < retry_count)
    {
        ESP_LOGI(TAG, "Waiting for system time to be set... (%d/%d)", retry, retry_count);
        vTaskDelay(pdMS_TO_TICKS(20));
    }

    if (sntp_get_sync_status() == SNTP_SYNC_STATUS_COMPLETED)
    {
        xEventGroupSetBits(provider->event_group, EG_FAILED_BIT);
        return;
    }
    // Sync sync is successful reset the counter.
    no_sync_count = 0;

    time_t now;
    char strftime_buf[64];
    struct tm timeinfo;
    time(&now);
    gmtime_r(&now, &timeinfo);
    strftime(strftime_buf, sizeof(strftime_buf), "%c", &timeinfo);
    ESP_LOGI(TAG, "Sync time with SNTP to %s GMT.", strftime_buf);

    xEventGroupSetBits(provider->event_group, EG_SUCCESS_BIT);
}

static void initialize_sntp(void)
{
    ESP_LOGI(TAG, "Initializing SNTP");
    sntp_setoperatingmode(SNTP_OPMODE_POLL);

    /*
     * If 'NTP over DHCP' is enabled, we set dynamic pool address
     * as a 'secondary' server. It will act as a fallback server in case that address
     * provided via NTP over DHCP is not accessible
     */
#if LWIP_DHCP_GET_NTP_SRV && SNTP_MAX_SERVERS > 1
    sntp_setservername(1, "pool.ntp.org");

#if LWIP_IPV6 && SNTP_MAX_SERVERS > 2 // statically assigned IPv6 address is also possible
    ip_addr_t ip6;
    if (ipaddr_aton("2a01:3f7::1", &ip6))
    { // ipv6 ntp source "ntp.netnod.se"
        sntp_setserver(2, &ip6);
    }
#endif /* LWIP_IPV6 */

#else /* LWIP_DHCP_GET_NTP_SRV && (SNTP_MAX_SERVERS > 1) */
    // otherwise, use DNS address from a pool
    sntp_setservername(0, "pool.ntp.org");
#endif

    // sntp_set_time_sync_notification_cb(time_sync_notification_cb);
    sntp_set_sync_mode(SNTP_SYNC_MODE_IMMED);
    sntp_init();

    ESP_LOGI(TAG, "List of configured NTP servers:");

    for (uint8_t i = 0; i < SNTP_MAX_SERVERS; ++i)
    {
        if (sntp_getservername(i))
        {
            ESP_LOGI(TAG, "server %d: %s", i, sntp_getservername(i));
        }
        else
        {
            // we have either IPv4 or IPv6 address, let's print it
            char buff[INET6_ADDRSTRLEN];
            ip_addr_t const *ip = sntp_getserver(i);
            if (ipaddr_ntoa_r(ip, buff, INET6_ADDRSTRLEN) != NULL)
            {
                ESP_LOGI(TAG, "server %d: %s", i, buff);
            }
        }
    }
}

static void sync_task(void *param)
{
    ntp_time_provider_handle_t provider = (ntp_time_provider_handle_t)param;
    if (provider == NULL)
    {
        ESP_LOGE(TAG, "Sync task started with NULL param. Aborting.");
        return;
    }

    time_t now;
    char strftime_buf[64];
    struct tm timeinfo;
    time(&now);
    gmtime_r(&now, &timeinfo);
    strftime(strftime_buf, sizeof(strftime_buf), "%c", &timeinfo);
    ESP_LOGI(TAG, "Current unsynced time is %s GMT.", strftime_buf);

    wifi_handler_connection_state_t state = 0;
    error_code_t rc = wifi_handler_wait_until_result(portMAX_DELAY, &state);
    if (ERROR_CODE_IS_NOT_GOOD(rc))
    {
        ESP_LOGE(TAG, "Failed to wait for WiFi Handler to have a result. RC was: %i.", (int)rc);
        kill_task(provider);
    }

    if (state != WIFI_HANDLER_CONNECTION_STATE_CONNECTED)
    {
        ESP_LOGE(TAG, "Wait for WiFi handler to have a result, but result was not connected. State was: %i.", (int)state);
        xEventGroupSetBits(provider->event_group, EG_FAILED_BIT);
        kill_task(provider);
    }

    initialize_sntp();
    sync_time(provider);
    kill_task(provider);
}

static void kill_task(ntp_time_provider_handle_t provider)
{
    ESP_LOGI(TAG, "Sync task done");
    vTaskDelete(provider->task_handle); // Delete current task.
    vTaskDelay(portMAX_DELAY);
    while (1)
    {
    }
}

static time_stamp_t get_mapped_timestamp(void)
{
    // https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/system/system_time.html#get-current-time
    // But adapted for milliseconds
    struct timeval tv_now;
    gettimeofday(&tv_now, NULL);
    return (int64_t)tv_now.tv_sec * 1000L + ((int64_t)tv_now.tv_usec / 1000);
}

static bool has_synced(ntp_time_provider_handle_t provider)
{
    EventBits_t bits = xEventGroupGetBits(provider->event_group);

    if ((bits & EG_SUCCESS_BIT) == EG_SUCCESS_BIT)
    {
        return true;
    }
    else
    {
        return false;
    }
}

static void start_sync_if_needed(ntp_time_provider_handle_t provider)
{
    bool sync_count_required = (no_sync_count >= SYNC_AT_LEAST_COUNT);
    bool sync_diff_required = ((get_mapped_timestamp() - last_dtor_time) >= MAX_TIME_DIFF_FROM_LAST_RTC_VALUE);
    if (sync_count_required || sync_diff_required)
    {
        if (sync_count_required)
        {
            ESP_LOGI(TAG, "Sync required because too long ago that last NTP sync took place.");
        }
        if (sync_diff_required)
        {
            ESP_LOGI(TAG, "Sync required because difference current time and RTC stored time is more than %lu.",  MAX_TIME_DIFF_FROM_LAST_RTC_VALUE);
        }

        provider->task_handle = xTaskCreateStatic(
            sync_task,
            "NTP time sync",
            NTP_TIME_PROVIDER_STACK_SIZE,
            provider,
            tskIDLE_PRIORITY + 1, // We need to get this done ASAP when WiFi is up.
            provider->stack,
            &provider->task);
        ESP_LOGI(TAG, "Sync is needed. Task created.");
    }
    else
    {
        xEventGroupSetBits(provider->event_group, EG_SUCCESS_BIT);
        ESP_LOGI(TAG, "Sync is NOT needed (diff is minimal and last sync was %i boot's ago). Keeping time as is.", no_sync_count);
        no_sync_count++;
    }
}
