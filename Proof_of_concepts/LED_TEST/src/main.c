
#include "esp_log.h"

#include "esp_system.h"
#include "esp_task.h"
#include "esp_timer.h"
#include "nvs_flash.h"
#include "driver/gpio.h"

#include "ESP32_LED_STRIP-master/components/led_strip/inc/led_strip/led_strip.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

#define LED_STRIP_LENGTH 1U
#define LED_STRIP_RMT_INTR_NUM 18U

static struct led_color_t led_strip_buf_1[LED_STRIP_LENGTH];
static struct led_color_t led_strip_buf_2[LED_STRIP_LENGTH]; //set up 2 buffers for double buffering

    struct led_strip_t led_strip = { // set up led strip settings
    .rgb_led_type = RGB_LED_TYPE_WS2812,
    .rmt_channel = RMT_CHANNEL_0,
    .rmt_interrupt_num = LED_STRIP_RMT_INTR_NUM,
    .gpio = GPIO_NUM_25,
    .led_strip_buf_1 = led_strip_buf_1,
    .led_strip_buf_2 = led_strip_buf_2,
    .led_strip_length = LED_STRIP_LENGTH
    };

extern void main_led_task(void *args); // declare main_led_task

void app_main()
{
        // ESP_LOGI("HELLO WORLD", "HELLO WORLD\n");
    led_strip.access_semaphore = xSemaphoreCreateBinary();
    bool led_init_ok = led_strip_init(&led_strip); // initialize led strip
    if (!led_init_ok) {
       ESP_LOGI("LED", "LED init failed");
    }
    else
    {
        ESP_LOGI("LED", "LED init success");
    }
    //nvs_flash_init();
    
    TaskHandle_t main_task_handle;
     BaseType_t task_created = xTaskCreate(main_led_task,        // create main_led_task
                                             "main_led_task",
                                            ESP_TASK_MAIN_STACK,
                                             NULL,
                                             ESP_TASK_MAIN_PRIO,
                                             &main_task_handle);
   
    (void)task_created;
    
    vTaskDelete(NULL);
    

}

void main_led_task(void *args)
{
    uint8_t red = 0U;
    uint8_t green = 0U;
    uint8_t blue = 0U;
    unsigned long int last_switch_time = esp_timer_get_time()/1000;
    for(;;)
    {
        if (esp_timer_get_time()/1000 - last_switch_time > 1000)
        {
            last_switch_time = esp_timer_get_time()/1000;
            if (red == 255U)
            {
                red = 0U;
                blue = 255U;
            }
            else
            {
                red = 255U;
                blue = 0U;
            }
            bool led_color_set = led_strip_set_pixel_color(&led_strip, 0, &(struct led_color_t){red, green, blue});     // set led color
            if (!led_color_set) {
                ESP_LOGI("LED", "LED color set failed");
            }
            else
            {
                ESP_LOGI("LED", "LED color set success");
            }
            bool led_swapped = led_strip_show(&led_strip);   // show led color (swap buffers)
            if (!led_swapped) {
                ESP_LOGI("LED", "LED swap failed");
            }
            else
            {
                ESP_LOGI("LED", "LED swap success");
            }
        }
    }
}