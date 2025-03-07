#include "managers/alarm_manager.h"
#include "freertos/task.h"
#include "base/actuators/led_strip.h"
#include <string.h>

#define LED_STRIP_LENGTH 1U
#define LED_STRIP_RMT_INTR_NUM 18U
#define NUMBEROFCOLORS 7

// RGB values for the LED
uint8_t red = 0U;
uint8_t green = 0U;
uint8_t blue = 0U;

// Task declarations
extern void main_led_task(void *args); 
extern void Blink_task(void *args);

long int last_switch_time;
int interval = 0;
bool blink;

uint8_t BackEndCode;
TaskHandle_t main_task_handle;
TaskHandle_t Blink_handle;
static struct led_color_t led_strip_buf_1[LED_STRIP_LENGTH];
static struct led_color_t led_strip_buf_2[LED_STRIP_LENGTH]; // set up 2 buffers for double buffering

struct led_strip_t led_strip = { // set up led strip settings
    .rgb_led_type = RGB_LED_TYPE_WS2812,
    .rmt_channel = RMT_CHANNEL_0,
    .rmt_interrupt_num = LED_STRIP_RMT_INTR_NUM,
    .gpio = GPIO_NUM_25,
    .led_strip_buf_1 = led_strip_buf_1,
    .led_strip_buf_2 = led_strip_buf_2,
    .led_strip_length = LED_STRIP_LENGTH};

// Structure for mapping color names to RGB values
struct ColorMapping
{
    const char *name;
    uint8_t red;
    uint8_t green;
    uint8_t blue;
};
// Array of predefined colors
struct ColorMapping colorMapping[NUMBEROFCOLORS] = {
    {"Red", 60, 0, 0},
    {"Green", 0, 60, 0},
    {"Blue", 0, 0, 60},
    {"Yellow", 60, 60, 0},
    {"Cyan", 0, 60, 60},
    {"Magenta", 60, 0, 60},
    {"White", 60, 60, 60}
    // Add more colors as needed
};

struct ColorMapping getColorByName(const struct ColorMapping *colorMapping, const char *name)
{
    for (size_t i = 0; i < NUMBEROFCOLORS; ++i)
    {
        if (strcmp(colorMapping[i].name, name) == 0)
        {
            return colorMapping[i];
        }
    }

    // Return a default struct or handle the case when the color name is not found
    struct ColorMapping notFound = {"NotFound", 0, 0, 0};
    return notFound;
}

extern error_code_t LEDInitilize()
{
    led_strip_init(&led_strip); // initialize led strip
    ESP_LOGI("LED", "LED initilized");
    ESP_LOGE("LED", "BlinkCreate");
    BaseType_t task_created = xTaskCreate(Blink_task, // create blink_task
                                          "Blink_task",
                                          ESP_TASK_MAIN_STACK,
                                          NULL,
                                          tskIDLE_PRIORITY + 3,
                                          &Blink_handle);
    (void)task_created;
    ESP_LOGE("LED", "LedCreate");
    BaseType_t task_created2 = xTaskCreate(main_led_task, // create main_led_task
                                          "main_led_task",
                                          ESP_TASK_MAIN_STACK,
                                          NULL,
                                          tskIDLE_PRIORITY + 3,
                                          &main_task_handle);
    (void)task_created2;

    return ERROR_CODE_OK;
}

void LEDSetColor(char *color)//Change the global RGB values based on the desired color
{
    red = getColorByName(colorMapping, color).red;
    green = getColorByName(colorMapping, color).green;
    blue = getColorByName(colorMapping, color).blue;
}

void SwitchOff()
{
    led_strip_clear(&led_strip);
    led_strip_show(&led_strip);
}

void Flash()
{
    led_strip_set_pixel_color(&led_strip, 0, &(struct led_color_t){red, green, blue});
    led_strip_show(&led_strip);
}

void Blink(bool IsFast)//change the interval depending on backendcode
{
    blink = true;
    if (IsFast == true)
    {
        interval = 100;
    }
    else
    {
        interval = 500;
    }
    
}
extern void LED_Handler(uint8_t code)
{
    BackEndCode = code;
    ESP_LOGI("LED", "Code taken: %i", code);
}

void Blink_task(void *args)
{
    bool on = false;
    int lasttrigger = esp_timer_get_time()/1000;
    for(;;)
    {
        if (blink == true)
        {
            if (esp_timer_get_time()/1000 - lasttrigger > interval)
            {
                if (on)
                {
                    led_strip_set_pixel_color(&led_strip, 0, &(struct led_color_t){red, green, blue});
                    led_strip_show(&led_strip);
                }
                else
                {
                    led_strip_clear(&led_strip);
                    led_strip_show(&led_strip);
                }
                on = !on;
                }
                vTaskDelay(50 / portTICK_PERIOD_MS);
        }
        vTaskDelay(100 / portTICK_PERIOD_MS);
     }
}
    
void main_led_task(void *args)
{
    blink = false;
    int previouscode = 0;
    for(;;)
    {
        if (previouscode != BackEndCode)
        {
            ESP_LOGI("Turning led on", "main led task");
            previouscode = BackEndCode;
            switch (BackEndCode)
            {
            case 0:
                SwitchOff();
                blink = false;
                break;

            case 10:
                LEDSetColor("Red");
                Flash();
                blink = false;
                break;

            case 11:
                LEDSetColor("Red");
                blink = false;
                break;

            case 12:
                LEDSetColor("Red");
                blink = true;
                break;

            case 20:
                LEDSetColor("Green");
                Flash();
                blink = false;
                break;

            case 21:
                LEDSetColor("Green");
                blink = false;
                break;

            case 22:
                LEDSetColor("Green");
                blink = true;
                break;

            case 30:
                LEDSetColor("Blue");
                Flash();
                blink = false;
                break;

            case 31:
                LEDSetColor("Blue");
                blink = false;
                break;

            case 32:
                //ESP_LOGI("LED", "Blink blue");//Used for debbuging
                LEDSetColor("Blue");
                blink = true;
                break;

            case 40:
                LEDSetColor("Yellow");
                Flash();
                blink = false;
                break;

            case 41:
                LEDSetColor("Yellow");
                blink = false;
                break;

            case 42:
                LEDSetColor("Yellow");
                blink = true;
                break;

            case 50:
                LEDSetColor("Cyan");
                Flash();
                blink = false;
                break;

            case 51:
                LEDSetColor("Cyan");
                blink = false;
                break;

            case 52:
                LEDSetColor("Cyan");
                Blink(true);
                break;

            case 60:
                LEDSetColor("Magenta");
                Flash();
                blink = false;
                break;

            case 61:
                LEDSetColor("Magenta");
                blink = false;
                break;

            case 62:
                LEDSetColor("Magenta");
                blink = true;
                break;

            case 70:
                LEDSetColor("White");
                Flash();
                blink = false;
                break;

            case 71:
                LEDSetColor("White");
                blink = false;
                break;

            case 72:
                LEDSetColor("White");
                blink = true;
                break;

            default:
                break;
            }
        }
        vTaskDelay(100/portTICK_PERIOD_MS);
    }
}

