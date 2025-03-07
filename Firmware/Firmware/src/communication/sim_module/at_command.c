/**
 * @file at_command.h
 * @author Juan Cunha (j.dacunha@student.fontys.nl)
 * @author Manuel Haulez (m.haulez@student.fontys.nl)
 * @brief at commands library to send ar commands to sim module over uart
 * @version 0.2 2023-01-10 Initial version
 * @date 2023-11-5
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
#include "communication/sim_module/at_command.h"

static const char* TAG = "AT_COMMANDS";

// Private function declarations
static bool SendCmd(at_command_handle_t uart, backend_message_handle_t cmd);
static void AddToString(char *src, const char* value, const char* addValue);
static error_code_t CheckCmd(at_command_handle_t uart, backend_message_handle_t resp, int timeout);
static void ReceiveCmdTask(void *pvParameters);

// Public functions
extern error_code_t at_command_ctor(at_command_handle_t at_command)
{
    ERROR_CODE_CHECK_VALID_HANDLE(at_command);
    uart_communication_ctor(&at_command->super);
    at_command->message_queue = xQueueCreate(MAX_QUEUE_LENGTH, sizeof(backend_message_t));
    xTaskCreate(ReceiveCmdTask, "receive_cmd_task", 6000, at_command, tskIDLE_PRIORITY + 2, at_command->receive_task);
    return ERROR_CODE_OK;
}

extern void at_command_dtor(at_command_handle_t at_command)
{
    if (IS_VALID_HANDLE(at_command))
    {
        checkSendCommandString(at_command, CMD_CDEL, ACK_RESPONSE, RESPONSE_TIME);
        checkSendCommandString(at_command, CMD_SIM_CONNECTION_DIS, ACK_RESPONSE, RESPONSE_TIME);
        uart_communication_dtor(&at_command->super);
    }
}

static void AddToString(char *src, const char* value, const char* addValue)
{
    sprintf(src, "%s%s", value, addValue);
}


extern error_code_t checkSendCommand(at_command_handle_t handle, backend_message_handle_t cmd, backend_message_handle_t resp, int timeout)
{
    uart_clear_data_buffer((uart_communication_struct_t *)handle);
    xQueueReset(handle->message_queue);
    SendCmd(handle, cmd);
    return CheckCmd(handle, resp, timeout);
}

extern error_code_t checkSendCommandString(at_command_handle_t handle, char cmd[], char resp[], int timeout)
{
    // Log the AT command that is about to be sent
    ESP_LOGI(TAG, "Sending AT CMD: %s", cmd);

    backend_message_t cmdMessage;
    backend_message_t respMessage;

    backend_message_ctor_string(&cmdMessage, cmd);
    backend_message_ctor_string(&respMessage, resp);

    return checkSendCommand(handle, &cmdMessage, &respMessage, timeout);
}

extern error_code_t RetryCheckSendCommand(at_command_handle_t handle, backend_message_handle_t cmd, backend_message_handle_t resp, int timeout, int tries)
{
    error_code_t error = ERROR_CODE_TIMEOUT;
    int i = 0;

    while (i < tries && error != ERROR_CODE_OK)
    {
        error = checkSendCommand(handle, cmd, resp, timeout);
        i++;
    }
    return error;
}

extern error_code_t RetryCheckSendCommandString(at_command_handle_t handle, char cmd[], char resp[], int timeout, int tries)
{
    backend_message_t cmdMessage;
    backend_message_t respMessage;

    backend_message_ctor_string(&cmdMessage, cmd);
    backend_message_ctor_string(&respMessage, resp);

    return RetryCheckSendCommand(handle, &cmdMessage, &respMessage, timeout, tries);
}

static error_code_t CheckCmd(at_command_handle_t handle, backend_message_handle_t resp, int timeout)
{
    long long int timeoutInMicro = timeout * 1000;
    long long int startTime = esp_timer_get_time();
    while (esp_timer_get_time() < startTime + timeoutInMicro)
    {
        if (uxQueueMessagesWaiting(handle->message_queue) > 0)
        {
            backend_message_t newMessage;
            xQueueReceive(handle->message_queue, &newMessage, (TickType_t) 10);
            char info[200];
            string_from_message(&newMessage, info);
            ESP_LOGI("AT RES", "New message: %s", info);
            if (resp->payload_size > 0 && compare_messages(resp, &newMessage))
            {
                return ERROR_CODE_OK;
            }
            else if (handle->keep_data)
            {
                *handle->data = newMessage;
            }
        }
        vTaskDelay((TickType_t) 10);
    }
    return ERROR_CODE_TIMEOUT;
}

static error_code_t GetMessage(at_command_handle_t handle, backend_message_handle_t target, int timeout, size_t target_length)
{
    long long int timeoutInMicro = timeout * 1000;
    long long int startTime = esp_timer_get_time();
    while (esp_timer_get_time() < startTime + timeoutInMicro)
    {
        if (uxQueueMessagesWaiting(handle->message_queue) > 0)
        {
            backend_message_t newMessage;
            xQueueReceive(handle->message_queue, &newMessage, (TickType_t) 10);
            if (newMessage.payload_size == target_length)
            {
                memcpy(target, &newMessage, sizeof(newMessage));
                return ERROR_CODE_OK;
            }
        }
        vTaskDelay((TickType_t) 10);
    }
    return ERROR_CODE_TIMEOUT;
}

static bool SendCmd(at_command_handle_t handle, backend_message_handle_t cmd)
{
    backend_message_t ending;
    backend_message_ctor_string(&ending, "\r\n");
    add_to_message(cmd, cmd, &ending);
    uart_communication_send_data(&handle->super.uart, cmd->payload, cmd->payload_size);
    
    
  return true;
}

static void ReceiveCmdTask(void *pvParameters)
{
    at_command_handle_t handle = (at_command_handle_t)pvParameters;
    backend_message_t buffer;
    buffer.payload_size = 0;
    backend_message_t newBytes;
    newBytes.payload_size = 0;
    backend_message_t command;
    command.payload_size = 0;
    char info[200];
    for (;;)
    {
       newBytes.payload_size = uart_communication_receive_data(&(handle->super.uart), newBytes.payload);
       if (newBytes.payload_size > 0 && newBytes.payload_size + buffer.payload_size < MAX_MESSAGE_SIZE)
       {
            add_to_message(&buffer, &buffer, &newBytes);
            filter_message(&buffer, '\r');
       }
            
       if (split_message(&buffer, &buffer, &command, '\n') && command.payload_size > 0)
       {
        
            xQueueSend(handle->message_queue, &command, (TickType_t) 10);
            string_from_message(&command, info);
            command.payload_size = 0;
       }
       vTaskDelay((TickType_t) 10);
    }
}

extern error_code_t conf_APN(at_command_handle_t handle)
{   
    checkSendCommandString(handle, "AT&F", "OK", RESPONSE_TIME);                           // reset to factory settings
    checkSendCommandString(handle, "AT", "OK", RESPONSE_TIME);                             // AT to check connection
    checkSendCommandString(handle, "ATE0", "OK", RESPONSE_TIME);                           // echo off
    checkSendCommandString(handle, "AT+CFUN=0", "+CPIN: NOT READY", RESPONSE_TIME);        // flight mode on
    checkSendCommandString(handle, "AT+COPS=1,2,\"20404\",7", "OK", RESPONSE_TIME);        // CATM1 VF
    checkSendCommandString(handle, "AT+CNMP=38", "OK", RESPONSE_TIME);                     // use LTE network only
    checkSendCommandString(handle, "AT+CMNB=1", "OK", RESPONSE_TIME);                      // 1 is for CATM1, 2 is for NB-IoT
    checkSendCommandString(handle, "AT+CFUN=1", "SMS Ready", 5000);                        // flight mode on, start network search
    while(checkSendCommandString(handle, "AT+CREG?", "+CREG: 0,1", 1000) != ERROR_CODE_OK) ;              // check network registration status
    checkSendCommandString(handle, "AT+CAPNMODE=0", "OK", RESPONSE_TIME);                  // get APN defintions from the network!
    checkSendCommandString(handle, "AT+CGATT?", "OK", RESPONSE_TIME);                      // check attach status
    checkSendCommandString(handle, "AT+CNACT?", "OK", 5000);                               // check PDP context status
    checkSendCommandString(handle, "AT+CNACT=1", "+APP PDP: A", 5000);                     // activate PDPcontext
    checkSendCommandString(handle, "AT+CNACT?", "OK", 5000);                               // check PDP context status
    return ERROR_CODE_OK;
}

extern error_code_t conf_ntp(at_command_handle_t handle)
{
    char apnBuff[100];
    char ntpBuff[100];
    AddToString(apnBuff, CMD_NTP_CONF_APN, APN);                                            //build full apn command string
    AddToString(ntpBuff, CMD_SET_NTP_URL, NTP_URL);
    checkSendCommandString(handle, CMD_NTP_CONF_GPRS, ACK_RESPONSE, RESPONSE_TIME);
    RetryCheckSendCommandString(handle, apnBuff, ACK_RESPONSE, RESPONSE_TIME, 2);
    checkSendCommandString(handle, CMD_OPEN_GPRS, ACK_RESPONSE, RESPONSE_TIME);
    checkSendCommandString(handle, CMD_SET_NTP, ACK_RESPONSE, RESPONSE_TIME);
    checkSendCommandString(handle, ntpBuff, ACK_RESPONSE, RESPONSE_TIME);
    checkSendCommandString(handle, CMD_SET_NTP_SYNC, ACK_RESPONSE, RESPONSE_TIME);
    return ERROR_CODE_OK;
}

extern error_code_t get_current_time(at_command_handle_t handle)
{
    handle->keep_data = true;
    ERROR_CODE_CHECK_RETURN(checkSendCommandString(handle, CMD_GET_NTP_TIME, ACK_RESPONSE, RESPONSE_TIME));
    handle->keep_data = false;
    return ERROR_CODE_OK;
}

extern error_code_t init_con(at_command_handle_t handle)
{
    uart_clear_data_buffer(&handle->super.uart);
    if(checkSendCommandString(handle, CMD_CSTART, ACK_RESPONSE, RESPONSE_TIME))                                 //try to create new coap object
    {
        ERROR_CODE_CHECK_RETURN(checkSendCommandString(handle, CMD_CDEL, ACK_RESPONSE, RESPONSE_TIME));         //delete old coap object if it exists
        ERROR_CODE_CHECK_RETURN(checkSendCommandString(handle, CMD_CSTART, ACK_RESPONSE, RESPONSE_TIME));       //create coap object
    }
    return ERROR_CODE_OK;
}

extern error_code_t conf_url(at_command_handle_t handle)
{
    char cmdBuff[200];
    AddToString(cmdBuff, CMD_CCONF_URL, COAP_SVR_IP);
    ERROR_CODE_CHECK_RETURN(checkSendCommandString(handle, cmdBuff, ACK_RESPONSE, RESPONSE_TIME));              //configure destination IP + port
    return ERROR_CODE_OK;
}

extern error_code_t assemble_data(at_command_handle_t handle, backend_message_handle_t options)
{
    backend_message_t cmd;
    backend_message_t cmdAddons;
    backend_message_t response;
    backend_message_ctor_string(&cmdAddons, CMD_CDPACK_1);
    add_to_message(&cmd, &cmdAddons, options);
    backend_message_ctor_string(&cmdAddons, CMD_CDPACK_2);
    add_to_message(&cmd, &cmd, &cmdAddons);
    backend_message_ctor_string(&response, ACK_RESPONSE);
    checkSendCommand(handle, &cmd, &response, RESPONSE_TIME);
    
    return ERROR_CODE_OK;
}

extern error_code_t execute_cobj(at_command_handle_t handle, int *mid)
{
    handle->keep_data = true;
    checkSendCommandString(handle, CMD_CACTIONE, ACK_RESPONSE, RESPONSE_TIME);
    //check if the coap is sended and get the coap message id
    // char *result =strstr(handle->data,"+CCOAPACTION: 0,");
    // if (result) {
    //     int id = result - handle->data + 16; 
    //     *mid = handle->data[id] - '0';
    //     /* ... */
    // }
    handle->keep_data = false;
    return ERROR_CODE_OK;
}
extern error_code_t operate_cobj(at_command_handle_t handle, char* options)
{
    char cmdBuff[200];
    AddToString(cmdBuff,CMD_CACTION,options);
    checkSendCommandString(handle,cmdBuff, ACK_RESPONSE, RESPONSE_TIME);
    return ERROR_CODE_OK;
}

extern error_code_t del_obj(at_command_handle_t handle)
{
    ERROR_CODE_CHECK_RETURN(checkSendCommandString(handle,CMD_CDEL, ACK_RESPONSE, RESPONSE_TIME));
    return ERROR_CODE_OK;
}

extern error_code_t network_registration_status(at_command_handle_t handle, const char* options)
{
  char tempRcv[24];
  AddToString(tempRcv,"+CREG: 0,",options);
  ESP_LOGD(TAG,"status: %s",tempRcv);
  //return checkSendCmd(CMD_STATUS,tempRcv);
  return 0;
}

extern error_code_t get_imei(at_command_handle_t handle, char imei[])
{
    // checkSendCommandString(handle,CMD_SIM_GET_IMEI, ACK_RESPONSE, RESPONSE_TIME);
    // strcpy(imei, (char*)(handle->data->array));
    backend_message_t imeiMessage;
    backend_message_ctor_string(&imeiMessage, CMD_SIM_GET_IMEI);
    error_code_t code = ERROR_CODE_NOT_FOUND;
    backend_message_t result;
    while (code != ERROR_CODE_OK)
    {
        SendCmd(handle, &imeiMessage);
        code = GetMessage(handle, &result, RESPONSE_TIME, IMEI_LENGTH);
    }
    string_from_message(&result, imei);
    return ERROR_CODE_OK;
}

extern error_code_t get_ntp(at_command_handle_t handle, char ntp[])
{
    backend_message_t ntpMessage;
    backend_message_ctor_string(&ntpMessage, CMD_GET_NTP_TIME);
    error_code_t code = ERROR_CODE_NOT_FOUND;
    backend_message_t result;
    while (code != ERROR_CODE_OK)
    {
        SendCmd(handle, &ntpMessage);
        code = GetMessage(handle, &result, RESPONSE_TIME, NTP_LENGTH);
    }
    string_from_message(&result, ntp);
    return ERROR_CODE_OK;
}

extern uint8_t get_status_code(at_command_handle_t handle)
{
    if (checkSendCommandString(handle, "AT+CCOAPACTION=4", "++CCOAPRECV: 1,8,1", 2000) != ERROR_CODE_OK)
    {
        return 10;
    }
    backend_message_t reqMessage;
    backend_message_ctor_string(&reqMessage, "AT+CCOAPREAD=1");
    error_code_t error = ERROR_CODE_NOT_FOUND;
    backend_message_t result;
    while (error != ERROR_CODE_OK)
    {
        SendCmd(handle, &reqMessage);
        error = GetMessage(handle, &result, RESPONSE_TIME, 15);
    }
    return result.payload[14];

}

extern error_code_t disconnect(at_command_handle_t handle)
{
    ERROR_CODE_CHECK_RETURN(checkSendCommandString(handle, CMD_SIM_CONNECTION_DIS, ACK_RESPONSE, RESPONSE_TIME));
    return ERROR_CODE_OK;
}

extern error_code_t restart_hardware(at_command_handle_t handle)
{
    ERROR_CODE_CHECK_RETURN(RetryCheckSendCommandString(handle, RESTART_MODULE, RESTART_RES, RESPONSE_TIME, 2));
    return ERROR_CODE_OK;
}