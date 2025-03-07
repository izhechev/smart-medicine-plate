/**
 * @file protocol_messenger.c
 * @author Jorrit van Triest
 * @author Giel Willemsen
 * @author Manuel Haulez
 * @brief Implementation of a messenger that can process data into messages.
 * @version 0.1 2022-06-22 Initial version
 * @version 0.2 2022-06-23 Actually take timestamp from message and not the now timestamp.
 * @version 0.3 2023-06-08 Data gets formatted in custom data type
 * @date 2023-06-08
 *
 * @copyright Copyright (c) 2023
 *
 */

// System includes
#include <time.h>
#include <sys/time.h>
#include <string.h>
#include <math.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/communication/messenger.h"
#include "communication/protocol/protocol_messenger.h"

// Macros
// The max_payload_length was originaly 14, but i changed it to 10, so later when the hex_payload is being made, it should be max 20 char long
#define MAX_PAYLOAD_LENGTH 10
// Added by Nataniel Itami
#define MAX_HEX_PAYLOAD_LENGTH 20

#define NIBBLE 4
#define BYTE 8

// Private function declarations
// static error_code_t send_sensor_value(connection_handle_t connection, const char *imei, time_stamp_t timestamp, sensor_instance_t instance, sensor_metric_t metric, sensor_value_t value);
// static error_code_t add_custom_data(sensor_metric_t metric, sensor_value_t value, uint8_t *payload);
// static void hex_string_from_array(uint8_t array[], int arraySize, char string[]);
long long check_if_value_correct(int index, sensor_value_packet_handle_t packets);

// Static globals
// static const char *TAG = "PROTO";

typedef struct
{
    uint16_t metricBitFlag;
    uint8_t numBits;
} SensorInfo;

// NEW SENSORINFO WITH NEW DATA FORMAT with total of 80 bits
SensorInfo mySensorInfo[] = {{SENSOR_METRIC_IMEI, 20}, {SENSOR_METRIC_EPOCH, 32},
                            {SENSOR_METRIC_UV_LIGHT, 4}, {SENSOR_METRIC_TEMPERATURE, 8}, 
                            {SENSOR_METRIC_HUMIDITY, 8}, {SENSOR_METRIC_BATTERY_LEVEL, 7}, 
                            {SENSOR_METRIC_ACCEL_GFORCE, 1}} ;


// public functions
extern error_code_t protocol_messenger_ctor(protocol_messenger_handle_t messenger, connection_handle_t connection)
{
    ERROR_CODE_CHECK_VALID_HANDLE(messenger);
    ERROR_CODE_CHECK_NOT_NULL(connection, ERROR_CODE_INVALID_ARG);
    // if (imei < 0)
    // {
    //     return ERROR_CODE_INVALID_ARG;
    // }
    // messenger->imei = imei;
    ERROR_CODE_CHECK_RETURN(messenger_ctor(&messenger->super));
    messenger->connection = connection;
    messenger->super.vtable.send_message = (messenger_send_message_m)protocol_messenger_send_message;
    return ERROR_CODE_OK;
}

extern void protocol_messenger_dtor(protocol_messenger_handle_t messenger)
{
    if (IS_VALID_HANDLE(messenger))
    {
        messenger->connection = NULL;
        messenger_dtor(&messenger->super);
    }
}

// Function to convert a single digit to its hexadecimal character representation
char digit_to_hex_char(int digit) {
    return (digit < 10) ? ('0' + digit) : ('A' + digit - 10);
}

void long_long_to_hex_payload(long long imei_value, long long epoch_value, long long uv_light, long long temperature, long long humidity, long long battery_lvl, long long gforce, char hexPayload[]) {
    int payload_index = 0;
    for (int i = 0; i < MAX_HEX_PAYLOAD_LENGTH + 1; i++)
    {
        hexPayload[i] = '0';
    }
    // Convert each nibble (4 bits) into hexadecimal character
    // First we parse the IMEI value what is 20 bits and that makes it the first 2.5 Byte
    for (int i = 4; i >= 0; i--) { // imei is 5 nibbles long
            int nibble = (imei_value >> (i * 4)) & 0xF;
            char nibbleoutput = digit_to_hex_char(nibble);
            ESP_LOGI("nibble output", "output:%c\n", nibbleoutput);
            hexPayload[payload_index] = nibbleoutput;
            payload_index++;
    }
    // Second we parse the Epoch value what is 32 bits and what makes it 4 bytes long (2.5 + 4 bytes is 6.5 bytes in)
    for (int i = 7; i >= 0; i--) { // epoch is 8 nibles long
            int nibble = (epoch_value >> (i * 4)) & 0xF;
            char nibbleoutput = digit_to_hex_char(nibble);
            ESP_LOGI("nibble output", "output:%c\n", nibbleoutput);
            hexPayload[payload_index] = nibbleoutput;
            payload_index++;
    }
    // Third we parse the uv_light value what is 4 bits and that makes it 0.5 byte (2.5 + 4 + 0.5 = 7 bytes long so far)
    for (int i = 0; i >= 0; i--) { // uv_light is 1 nibble long
            int nibble = (uv_light >> (i * 4)) & 0xF;
            char nibbleoutput = digit_to_hex_char(nibble);
            ESP_LOGI("nibble output", "output:%c\n", nibbleoutput);
            hexPayload[payload_index] = nibbleoutput;
            payload_index++;
    }
    // Fourth we parse the temperature value what is 8 bits and that makes it 1 byte (2.5 + 4 + 0.5 + 1 = 8 bytes long so far)
    for (int i = 1; i >= 0; i--) { // temperature is 2 nibbles long
            int nibble = (temperature >> (i * 4)) & 0xF;
            char nibbleoutput = digit_to_hex_char(nibble);
            ESP_LOGI("nibble output", "output:%c\n", nibbleoutput);
            hexPayload[payload_index] = nibbleoutput;
            payload_index++;
    }
    // Fourth we parse the humidity value what is 8 bits and that makes it 1 byte (2.5 + 4 + 0.5 + 1 + 1 = 9 bytes long so far)
    for (int i = 1; i >= 0; i--) { // humidity is 2 nibbles long
            int nibble = (humidity >> (i * 4)) & 0xF;
            char nibbleoutput = digit_to_hex_char(nibble);
            ESP_LOGI("nibble output", "output:%c\n", nibbleoutput);
            hexPayload[payload_index] = nibbleoutput;
            payload_index++;
    }
    // Step 1: Extract the last 7 bits from battery_lvl
    unsigned char last7BitsValue1 = battery_lvl & 0x7F; // 0x7F is 0111 1111 in binary
    // Step 2: Extract the last bit from gforce
    unsigned char lastBitValue2 = gforce & 0x01; // 0x01 is 0000 0001 in binary
    // Step 3: Combine the extracted bits to form a new byte battery_gfore_combined
    unsigned char battery_gfore_combined = (last7BitsValue1 << 1) | lastBitValue2;
    for (int i = 1; i >= 0; i--) { // battery + gforece 2 nibbles
            int nibble = (battery_gfore_combined >> (i * 4)) & 0xF;
            char nibbleoutput = digit_to_hex_char(nibble);
            ESP_LOGI("nibble output", "output:%c\n", nibbleoutput);
            hexPayload[payload_index] = nibbleoutput;
            payload_index++;
    }
    hexPayload[20] = '\0'; // Null-terminate the string
}

extern error_code_t protocol_messenger_send_message(protocol_messenger_handle_t messenger, sensor_value_packet_handle_t packet)
{
    ERROR_CODE_CHECK_VALID_HANDLE(messenger);
    ERROR_CODE_CHECK_VALID_HANDLE(packet);
    // imei
    long long ex_six_digit_imei = messenger->connection->vtable.imei / 10;
    long long six_digit_imei = ex_six_digit_imei % 1000000;
    ESP_LOGI("six_digit", "Six digit number from imei: %lld\n", six_digit_imei);
    // epoch
    long long epoch_value = packet->epoch;
    ESP_LOGI("epoch_digit", "epoch value: %lld\n", epoch_value);
    // uv_light
    long long uv_light = check_if_value_correct(2, packet);
    ESP_LOGI("uv_light_digit", "uv_light value: %lld\n", uv_light);
    // temperature
    long long temperature = check_if_value_correct(3, packet);
    ESP_LOGI("temperature_digit", "temperature value: %lld\n", temperature);
    // humidity
    long long humidity = check_if_value_correct(4, packet);
    ESP_LOGI("humidity_digit", "humidity value: %lld\n", humidity);
    // battery_lvl
    long long battery_lvl = check_if_value_correct(5, packet);
    ESP_LOGI("battery_lvl_digit", "battery_lvl value: %lld\n", battery_lvl);
    // gforce
    long long gforce = check_if_value_correct(6, packet);
    ESP_LOGI("gforce_digit", "gforce value: %lld\n", gforce);

    // Dummy data to test the hex_payload
    // long long uv_light = 12; // 4 bit (between 0 and 15)
    // long long temperature = 127; // 8 bits (0 = -20C, 255 = 80C).
    // long long humidity = 127; // 8 bits (0 = 0%, 255 = 100%).
    // long long battery_lvl = 100; // 7 bits (0 = 0%, 100 = 100%).
    // long long gforce = 1; // 1 bit (0 = not breached, 1 = threshold breached).


    uint8_t hex_payload[MAX_PAYLOAD_LENGTH * 2 + 1];
    long_long_to_hex_payload(six_digit_imei, epoch_value, uv_light, temperature, humidity, battery_lvl, gforce, (char*)hex_payload);

    backend_message_t payload;
    backend_message_ctor(&payload, hex_payload, MAX_HEX_PAYLOAD_LENGTH);
    ERROR_CODE_CHECK_RETURN(connection_send_message_vcall(messenger->connection, &payload));
    ESP_LOGI("PROTO", "Sending message with payload:\n%s\n", hex_payload);

    return ERROR_CODE_OK;
}

long long check_if_value_correct(int index, sensor_value_packet_handle_t packets)
{
    ERROR_CODE_CHECK_VALID_HANDLE(packets);
    sensor_instance_t instance;
    sensor_value_t value;
    sensor_value_packet_get_datapoint(packets, mySensorInfo[index].metricBitFlag, &instance, &value);
    if (index == 2 && value.decimal.value >= 0 && value.decimal.value <= 15)
    {
        return (long long)value.decimal.value;
    }
    else if (index == 3 && value.decimal.value >= -20 && value.decimal.value <= 80)
    {
        // Calculate the temperature using the formula
        long long temperature_value = round(((double)(value.decimal.value - -20) / (80 - -20)) * (255 - 0) + 0);
        return temperature_value;
    }
    else if (index == 4 && value.decimal.value >= 0 && value.decimal.value <= 100)
    {
        // Calculate the humidity using the formula
        long long humidity_value = round(((double)(value.decimal.value - 0) / (100 - 0)) * (255 - 0) + 0);
        return humidity_value;
    }
    else if (index == 5 && value.decimal.value >= 0 && value.decimal.value <= 100)
    {
        return value.decimal.value;
    }
    else if (index == 6 && value.integer >= 0 && value.integer <= 100)
    {
        if (value.integer == 100)
        {
            return 1;
        }
        else return 0;
    }
    else 
    {
        return 0;
    }
}
