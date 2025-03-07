/**
 * @file uart_communication.h
 * @author Juan Cunha (j.dacunha@student.fontys.nl)
 * @brief communication over uart to module sim7000
 * @version 0.1 2023-01-10 Initial version
 * @date 2023-01-10
 *
 * @copyright Copyright (c) 2023
 *
 */

// System includes
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "hal/uart_ll.h"
#include "soc/uart_struct.h"
#include "driver/uart.h"
#include "driver/gpio.h"
#include <time.h>
#include <string.h>

// User includes
#include "base/sensor_base/error_code.h"
#include "base/communication/backend_message.h"
#include "communication/sim_module/uart_communication.h"

//static const char* TAG = "uart c";

// Private function declarations
static void uartWriteBuf(uart_communication_struct_t* uart, uint8_t * data, size_t len);

static uint32_t uartAvailable(uart_communication_struct_t* uart);

static uint32_t uartAvailableForWrite(uart_communication_struct_t* uart);
static error_code_t uart_communication_begin(uart_communication_handle_t handle);
static void uartEnd(uart_communication_struct_t* uart);
// Public function
extern error_code_t uart_communication_ctor(uart_communication_handle_t uart_communication)
{
    ERROR_CODE_CHECK_VALID_HANDLE(uart_communication);
    // uart_communication->vtable.received_data = uart_communication_receive_data;
    // uart_communication->vtable.send_data = uart_communication_send_data;
    // uart_communication->vtable.check_command = checkSendCommand;
    return uart_communication_begin(uart_communication);
    // return ERROR_CODE_OK;
}

extern void uart_communication_dtor(uart_communication_handle_t uart_communication)
{
    if (IS_VALID_HANDLE(uart_communication))
    {

    }
}

extern uint32_t uart_communication_receive_data(uart_communication_struct_t *uart, uint8_t *msg)
{
    int len = uartAvailable(uart);
    if (len > 0)
    {
        len = uart_read_bytes(uart->num, msg, len, 200 / portTICK_RATE_MS);
    }
    return len;  
}

extern error_code_t uart_communication_send_data(uart_communication_struct_t *uart ,uint8_t *msg, int length)
{
    if(msg == NULL)
    {
        return ERROR_CODE_INVALID_ARG;
    }
    if (uartAvailableForWrite(uart)> length)
    {
        uartWriteBuf(uart, msg, length);
        return ERROR_CODE_OK;
    }
    return ERROR_CODE_FAILED_TO_SEND_MESSAGE;
}

extern error_code_t uart_clear_data_buffer(uart_communication_struct_t *uart)
{
    ERROR_CODE_CHECK_VALID_HANDLE(uart);

    UART_MUTEX_LOCK(uart);
    esp_err_t error = uart_flush_input(uart->num);
    UART_MUTEX_UNLOCK(uart);

    if (error == ESP_OK)
    {
        return ERROR_CODE_OK;
    }
    return ERROR_CODE_INTERNAL_FAILURE;;
}

//private functions
static void uartWriteBuf(uart_communication_struct_t* uart, uint8_t * data, size_t len)
{
    if(uart == NULL || data == NULL || len <= 0) 
    {
        return;
    }
    UART_MUTEX_LOCK(uart);
    uart_write_bytes(uart->num, data, len);
    UART_MUTEX_UNLOCK(uart);
}

static uint32_t uartAvailable(uart_communication_struct_t* uart)
{
    if (uart == NULL) 
    {
        return -1;
    }

    UART_MUTEX_LOCK(uart);
    size_t available;
    uart_get_buffered_data_len(uart->num, &available);
    UART_MUTEX_UNLOCK(uart);
    
    return available;
}

static uint32_t uartAvailableForWrite(uart_communication_struct_t* uart)
{
    if (uart == NULL) 
    {
        return 0;
    }
    UART_MUTEX_LOCK(uart);
    uint32_t available =  uart_ll_get_txfifo_len(UART_LL_GET_HW(uart->num));  
    size_t txRingBufferAvailable = 0;
    
    if (ESP_OK == uart_get_buffered_data_len(uart->num, &txRingBufferAvailable))
    {
        available += txRingBufferAvailable; 
    }
    UART_MUTEX_UNLOCK(uart);
    return available;
}

static void uartEnd(uart_communication_struct_t* uart)
{
    if(uart == NULL) 
    {
        return;
    }
   
    UART_MUTEX_LOCK(uart);
    uart_driver_delete(uart->num);
    UART_MUTEX_UNLOCK(uart);
}

static error_code_t uart_communication_begin(uart_communication_handle_t handle)
{
    uart_communication_struct_t* uart;
    uart = &handle->uart;
    uart->num = UART_PORT;
    if (uart_is_driver_installed(uart->num)) 
    {
        uartEnd(uart);
    }
    if (uart->lock == NULL) 
    {
        uart->lock = xSemaphoreCreateMutex();
        if(uart->lock == NULL) 
        {
            return ERROR_CODE_INTERNAL_FAILURE;
        }
    }

    UART_MUTEX_LOCK(uart);

    uart_config_t uart_config = {
        .baud_rate = BAUD_RATE,
        .data_bits = (SERIAL_8N1 & 0xc) >> 2,
        .parity = (SERIAL_8N1 & 0x3),
        .stop_bits = (SERIAL_8N1 & 0x30) >> 4,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .rx_flow_ctrl_thresh = RX_FLOW_CTRL_THRESH,
        .source_clk = UART_SCLK_APB,
    };
        
//    uart_intr_config_t intr_config = {
//         .intr_enable_mask = UART_RXFIFO_FULL_INT_ENA_M | UART_RXFIFO_TOUT_INT_ENA_M | UART_RXFIFO_OVF_INT_ENA_M,
//         .rxfifo_full_thresh = 100,
//         .rx_timeout_thresh = 10,
//         .txfifo_empty_intr_thresh = 10};

    ESP_ERROR_CHECK(uart_param_config(uart->num, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(uart->num, TX_PIN, RX_PIN, RTS, CTS));
    ESP_ERROR_CHECK(uart_driver_install(uart->num,  BUF_SIZE * 2, BUF_SIZE * 2, 20, &(uart->uart_event_queue), 0));
    // uart_enable_rx_intr(uart->num);
    // ESP_ERROR_CHECK(uart_enable_pattern_det_baud_intr(uart_nr, '+', 3, 9, 0, 0));
    // ESP_ERROR_CHECK(uart_pattern_queue_reset(uart_nr, 20));
    // uart_intr_config(uart->num, &intr_config);

    UART_MUTEX_UNLOCK(uart);

    return ERROR_CODE_OK;
}
