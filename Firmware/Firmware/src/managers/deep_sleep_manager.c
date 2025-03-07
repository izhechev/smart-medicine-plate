/**
 * @file deep_sleep_manager.c
 * @author Giel Willemsen (g.willemsen@student.fontys.nl)
 * @brief Implementation of a sleep manager that puts the ESP32 in deepsleep.
 * @version 0.1 2022-06-21 Initial version
 * @date 2022-06-21
 *
 * @copyright Copyright (c) 2022
 *
 */
// System includes
#include <stddef.h>
#include <stdbool.h>
#include <esp_system.h>
#include <esp_err.h>
#include <esp_sleep.h>
#include <driver/gpio.h>
#include <driver/rtc_io.h>
// #include "ulp_main.h"

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/time_util.h"
#include "base/managers/sleep_manager.h"
#include "managers/deep_sleep_manager.h"
#include "communication/sim_module/at_command.h"

// Macros
#define ACCEL_GPIO_INTERRUPT_NUM 26
#define ACCEL_GPIO_INTERRUPT_NUM_PIN GPIO_NUM_26

// Forward declare

// Helper typedefs

// Structs

// Private globals
static const char *TAG = "DEEP_SLEEP_MANAGER";

// Private functions declarations
static error_code_t configure_accel_gpio();
static void configure_wakeup_sources(time_duration_ms_t sleep_interval);
static error_code_t init_ulp_program(void);

// Public functions

extern error_code_t deepsleep_manager_ctor(deepsleep_manager_handle_t manager, time_duration_ms_t default_interval)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    ERROR_CODE_CHECK_RETURN(sleep_manager_ctor((sleep_manager_handle_t)manager));
    manager->super.vtable.go_to_sleep = (sleep_manager_go_to_sleep_m)deepsleep_manager_go_to_sleep;
    manager->super.vtable.set_interval = (sleep_manager_set_sleep_interval_m)deepsleep_manager_set_sleep_interval;
    manager->sleep_interval = default_interval;

    ERROR_CODE_CHECK_RETURN(init_ulp_program());
    return ERROR_CODE_OK;
}

extern error_code_t deepsleep_manager_set_sleep_interval(deepsleep_manager_handle_t manager, time_duration_ms_t interval)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    manager->sleep_interval = interval;
    return ERROR_CODE_OK;
}

extern error_code_t deepsleep_manager_go_to_sleep(deepsleep_manager_handle_t manager)
{
    ERROR_CODE_CHECK_VALID_HANDLE(manager);
    ERROR_CODE_CHECK_RETURN_LOG_E(configure_accel_gpio(), TAG, "Failed to configure accelerometer GPIO for deep sleep wakeup.");

    configure_wakeup_sources(manager->sleep_interval);
    esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_FAST_MEM, ESP_PD_OPTION_ON); // Needed for RTC_DATA_ATTR variables

    // Log the time before going to sleep
    ESP_LOGI(TAG, "Going to sleep for %d milliseconds", manager->sleep_interval);
    // Send necessary AT commands

    return ERROR_CODE_INTERNAL_FAILURE;
}

// Private functions

static error_code_t configure_accel_gpio()
{
    if (rtc_gpio_init(ACCEL_GPIO_INTERRUPT_NUM_PIN) != ESP_OK)
    {
        return ERROR_CODE_INVALID_ARG;
    }
    if (rtc_gpio_set_direction(ACCEL_GPIO_INTERRUPT_NUM_PIN, RTC_GPIO_MODE_INPUT_ONLY) != ESP_OK)
    {
        return ERROR_CODE_INVALID_ARG;
    }
    if (rtc_gpio_pulldown_dis(ACCEL_GPIO_INTERRUPT_NUM_PIN) != ESP_OK)
    {
        return ERROR_CODE_INVALID_ARG;
    }
    if (rtc_gpio_pullup_dis(ACCEL_GPIO_INTERRUPT_NUM_PIN) != ESP_OK)
    {
        return ERROR_CODE_INVALID_ARG;
    }
    if (rtc_gpio_hold_en(ACCEL_GPIO_INTERRUPT_NUM_PIN) != ESP_OK)
    {
        return ERROR_CODE_INVALID_ARG;
    }
    if (rtc_gpio_isolate(ACCEL_GPIO_INTERRUPT_NUM_PIN) != ESP_OK)
    {
        return ERROR_CODE_INVALID_ARG;
    }
    return ERROR_CODE_OK;
}

static void configure_wakeup_sources(time_duration_ms_t sleep_interval)
{
    // error_code_t error = checkSendCommandString(at_command_handle, "AT+CEDRXS=0", "OK", RESPONSE_TIME);
    // if (error != ERROR_CODE_OK) {
    //     ESP_LOGE(TAG, "Failed to disable eDRX.");
    // }

    // esp_err_t err = esp_sleep_enable_ulp_wakeup();
    // if (err != ESP_OK)
    // {
    //     ESP_LOGE(TAG, "Failed to enable ULP as wakeup source.");
    // }

    // err = esp_sleep_enable_timer_wakeup(sleep_interval * 1000); // milliseconds to microseconds
    // if (err != ESP_OK)
    // {
    //     ESP_LOGE(TAG, "Failed to enable timer as wakeup source.");
    // }

    // // ESP32 REV 0 & 1 don't support ext0 while also using ULP.
    // // https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/system/sleep_modes.html#_CPPv428esp_sleep_enable_ext0_wakeup10gpio_num_ti
    // // https://esp32.com/viewtopic.php?t=14039
    // err = esp_sleep_enable_ext1_wakeup((1 << ACCEL_GPIO_INTERRUPT_NUM),  ESP_EXT1_WAKEUP_ANY_HIGH);
    // if (err != ESP_OK)
    // {
    //     ESP_LOGE(TAG, "Failed to enable accelerometer as wakeup source.");
    // }
}

static error_code_t init_ulp_program(void)
{
    esp_sleep_wakeup_cause_t cause = esp_sleep_get_wakeup_cause();
    switch (cause)
    {
    case ESP_SLEEP_WAKEUP_ULP:
        ESP_LOGI(TAG, "Wakeup by ULP.");
        break;
    case ESP_SLEEP_WAKEUP_EXT0:
        ESP_LOGI(TAG, "Wakeup by EXT10.");
        break;
    case ESP_SLEEP_WAKEUP_EXT1:
        ESP_LOGI(TAG, "Wakeup by EXT1.");
        break;
    case ESP_SLEEP_WAKEUP_TIMER:
        ESP_LOGI(TAG, "Wakeup by timer.");
        break;
    case ESP_SLEEP_WAKEUP_TOUCHPAD:
        ESP_LOGI(TAG, "Wakeup by touch.");
        break;
    case ESP_SLEEP_WAKEUP_UNDEFINED:
        ESP_LOGI(TAG, "Wakeup because undefined.");
        break;
    default:
        ESP_LOGI(TAG, "Wakeup because reason %i (unmapped).", (int)cause);
        break;
    }

    if (cause != ESP_SLEEP_WAKEUP_ULP)
    {
        ESP_LOGI(TAG, "Not ULP wakeup, initializing ULP\n");
        // esp_err_t err = ulp_load_binary(0, ulp_main_bin_start, (ulp_main_bin_end - ulp_main_bin_start) / sizeof(uint32_t));
        // if (err != ESP_OK)
        // {
        //     ESP_LOGE(TAG, "Failed to load ULP binary with: %u.", (int)err);
        //     return ERROR_CODE_INTERNAL_FAILURE;
        // }
    }
    else
    {
        ESP_LOGI(TAG, "ULP wakeup. No double init of ULP.\n");
    }
    return ERROR_CODE_OK;
}

void toggle_psm()
{
    TickType_t start_time;
    TickType_t end_time;
    TickType_t delay_duration;
    esp_err_t ret;

    start_time = xTaskGetTickCount();
    vTaskDelay(pdMS_TO_TICKS(1500));
    end_time = xTaskGetTickCount();
    delay_duration = end_time - start_time;
    ESP_LOGI(GPIO_TAG, "Actual delay before setting HIGH: %u ticks (%.2f seconds)", delay_duration, delay_duration / portTICK_PERIOD_MS / 1000.0);

    // Set GPIO 13 to LOW
    gpio_set_level(GPIO_NUM_13, 0);
    ESP_LOGI(GPIO_TAG, "Pin %d set to LOW", GPIO_NUM_13);

    // Log the actual delay before setting HIGH
    start_time = xTaskGetTickCount();
    vTaskDelay(pdMS_TO_TICKS(1500));
    end_time = xTaskGetTickCount();
    delay_duration = end_time - start_time;
    ESP_LOGI(GPIO_TAG, "Actual delay before setting HIGH: %u ticks (%.2f seconds)", delay_duration, delay_duration / portTICK_PERIOD_MS / 100.0);

    // Set GPIO 13 to HIGH
    ret = gpio_set_level(GPIO_NUM_13, 1);
    if (ret != ESP_OK)
    {
        ESP_LOGE(GPIO_TAG, "gpio_set_level to HIGH failed: %s", esp_err_to_name(ret));
    }
    else
    {
        ESP_LOGI(GPIO_TAG, "Pin %d set to HIGH", GPIO_NUM_13);
    }

    // Log the actual delay
    start_time = xTaskGetTickCount();
    vTaskDelay(pdMS_TO_TICKS(1500));
    end_time = xTaskGetTickCount();
    delay_duration = end_time - start_time;
    ESP_LOGI(GPIO_TAG, "Actual delay before setting HIGH: %u ticks (%.2f seconds)", delay_duration, delay_duration / portTICK_PERIOD_MS / 1000.0);
}