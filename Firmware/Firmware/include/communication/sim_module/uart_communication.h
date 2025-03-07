/**
 * @file uart_communication.h
 * @author Juan Cunha (j.dacunha@student.fontys.nl)
 * @author Manuel Haulez (m.haulez@student.fontys.nl)
 * @brief communication over uart to module sim7000
 * @version 0.1 2023-06-08 Initial version
 * @date 2023-06-08
 *
 * @copyright Copyright (c) 2023
 *
 */
#pragma once

// System includes

// User includes
#include "base/sensor_base/error_code.h"
#include "base/communication/backend_message.h"
#include "freertos/queue.h"

//  Defines

#define SERIAL_8N1 0x800001c
#define HW_FLOWCTRL_DISABLE   0x0       // disable HW Flow Control
#define RTS (UART_PIN_NO_CHANGE)
#define CTS (UART_PIN_NO_CHANGE)
#define BAUD_RATE     (115200)
#define STACK_SIZE    (2048)
#define RX_FLOW_CTRL_THRESH (112)
#define BUF_SIZE (1024)
#define UART_PORT 2
#define RX_PIN 16
#define TX_PIN 17

#define UART_MUTEX_LOCK( field )    do {} while (xSemaphoreTake(field->lock, portMAX_DELAY) != pdPASS)
#define UART_MUTEX_UNLOCK( field)  xSemaphoreGive(field->lock)

// Forward declare
typedef struct uart_communication uart_communication_t;
// typedef struct uart_communication_vtable uart_communication_vtable_t;

// Helper typedefs
typedef uart_communication_t *uart_communication_handle_t;

// Structs
typedef struct uart_struct_t {
    xSemaphoreHandle lock;
    uint8_t num;
    QueueHandle_t uart_event_queue;
}uart_communication_struct_t;

/**
 * @brief Represents the abstract interface to something that can act as a uart_communication to send and receive messages.
 * 
 */
typedef struct uart_communication
{
    // uart_communication_vtable_t vtable; ///< The vtable for this specific sensor instance.
    uart_communication_struct_t uart;
   
} uart_communication_t;

// Public functions
/**
 * @brief Initialize the given uart_communication.
 *
 * @param handle The uart_communication to initialize.
 * @return error_code_t The success code for initializing the communication object.
 */
extern error_code_t uart_communication_ctor(uart_communication_handle_t handle);

/**
 * @brief Destructs the given uart_communication.
 *
 * @param handle The uart_communication to cleanup.
 */
extern void uart_communication_dtor(uart_communication_handle_t handle);

// Virtual functions
/**
 * @brief Start uart_communication to the network.
 *
 * @param uart_communication The uart_communication to use for uart_communication.
 * @return error_code_t The success code of starting the uart_communication handshake
 */

extern uint32_t uart_communication_receive_data(uart_communication_struct_t *uart, uint8_t *msg);

extern error_code_t uart_communication_send_data(uart_communication_struct_t *uart, uint8_t *msg, int length);

extern error_code_t uart_clear_data_buffer(uart_communication_struct_t *uart);

