/**
 * @file at_command.c
 * @author Juan Cunha (g.willemsen@student.fontys.nl)
 * @brief Implementation of the vcalls for the at_command interface and the base.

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
#include "base/error_code.h"
#include "base/communication/backend_message.h"
#include "base/communication/at_commands.h"


static const char* TAG = "AT COMMANDS";

// Private function declarations

static bool sendCmd(at_command_handle_t uart,const char* cmd);
static void AddToString(char *src, const char* value, const char* addValue);
static error_code_t checkCmd(at_command_handle_t uart,const char* resp,int timeout);
static bool Delay2(at_command_handle_t uart,int milli_seconds);
static void StartCounter(at_command_handle_t uart);
// Public function
extern error_code_t at_command_ctor(at_command_handle_t at_command)
{
    ERROR_CODE_CHECK_VALID_HANDLE(at_command);
    uart_communication_ctor(&at_command->super);

    return ERROR_CODE_OK;
    // return ERROR_CODE_OK;
}

extern void at_command_dtor(at_command_handle_t at_command)
{
    if (IS_VALID_HANDLE(at_command))
    {

    }
}


static void AddToString(char *src,const char* value, const char* addValue){
    sprintf(src, "%s%s", value, addValue);
}

extern error_code_t checkSendCommand(at_command_handle_t handle,const char* cmd, char* resp,int timeout)
{
//   char respBuffer[200];
//   cleanBuffer(respBuffer,200);
//   AddToString(respBuffer,resp,"\r\n");
  sendCmd(handle,cmd);
  return checkCmd(handle,resp,timeout);
  
}

static error_code_t checkCmd(at_command_handle_t handle,const char* resp,int timeout){
    int count=0;

    char SIMbuffer[200];
//   cleanBuffer(SIMbuffer,200);
    StartCounter(handle);
    while(1){
        int len =0;
        if((count) >timeout){
            ESP_LOGD(TAG,"   timeout \n received: %s\n expected: %s \n",SIMbuffer,resp);
            return ERROR_CODE_TIMEOUT;
        }
        else if(Delay2(handle,(timeout/10))){
            count++;
            len= uart_communication_receive_data(&handle->super.uart,SIMbuffer);
            
        }
        if(len>0){
            if(NULL != strstr(SIMbuffer,resp)){
                ESP_LOGD(TAG," done");
                if(handle->keep_data){
                    strcpy(handle->data,SIMbuffer);
                }   
                return ERROR_CODE_OK;
            }else if(NULL != strstr(SIMbuffer,"ERROR\r\n")){
                ESP_LOGD(TAG," err");
                return ERROR_CODE_FAIL;
            }
        }
    }
}
static bool Delay2(at_command_handle_t handle,int milli_seconds){
  clock_t start_time = clock();
  if(start_time - handle->last_time > milli_seconds){
    handle->last_time = start_time;
    return true;
  }
  
  return false;
}
static void StartCounter(at_command_handle_t handle){
  clock_t start_time = clock();
  handle->last_time = start_time;
}

static bool sendCmd(at_command_handle_t handle,const char* cmd)
{
  int length = strlen(cmd) + 3;
  char cmdBuff[length];
  AddToString(cmdBuff,cmd,"\r\n");
  uart_communication_send_data(&handle->super.uart,cmdBuff);
  
  return true;
}

extern error_code_t init_con(at_command_handle_t handle){
    checkSendCommand(handle,CMD_CSTART, "OK", 100);
}
extern error_code_t init_con(at_command_handle_t handle)
{
    // printf(CMD_CSTART);
    checkSendCommand(handle,CMD_CSTART, "OK", 100);
    return ERROR_CODE_OK;
}

extern error_code_t conf_url(at_command_handle_t handle)
{
    // printf(CMD_CCONF_URL + options);
    char cmdBuff[200];
    AddToString(cmdBuff,CMD_CCONF_URL,COAP_SVR_IP);
    ERROR_CODE_CHECK_RETURN(checkSendCommand(handle,cmdBuff, "OK", 100));
    return ERROR_CODE_OK;
}

extern error_code_t assemble_data(at_command_handle_t handle,char* options)
{
    char cmdBuff[200];
    AddToString(cmdBuff,CMD_CDPACK,options);
    
    checkSendCommand(handle,cmdBuff, "OK", 100);
    
    return ERROR_CODE_OK;
}

extern error_code_t execute_cobj(at_command_handle_t handle,int *mid)
{
    handle->keep_data = true;
    checkSendCommand(handle,CMD_CACTIONE, "OK", 100);
    //check if the coap is sended and get the coap message id
    char *result =strstr(handle->data,"+CCOAPACTION: 0,");
    if (result) {
        int id = result - handle->data+16; 
        *mid = handle->data[id] - '0';
        /* ... */
    }
    handle->keep_data = false;
    return ERROR_CODE_OK;
}
extern error_code_t operate_cobj(at_command_handle_t handle,char* options)
{
    char cmdBuff[200];
    AddToString(cmdBuff,CMD_CACTION,options);
    checkSendCommand(handle,cmdBuff, "OK", 100);
    return ERROR_CODE_OK;
}

extern error_code_t read_head(at_command_handle_t handle,char* options)
{
    char cmdBuff[200];
    AddToString(cmdBuff,CMD_CHEAD,options);
    checkSendCommand(handle,cmdBuff, "OK", 100);
    return ERROR_CODE_OK;
}

extern error_code_t read_data(at_command_handle_t handle,char* options)
{
    char cmdBuff[200];
    AddToString(cmdBuff,CMD_CREAD,options);
    checkSendCommand(handle,cmdBuff, "OK", 100);
    return ERROR_CODE_OK;
}

extern error_code_t del_obj(at_command_handle_t handle)
{
    checkSendCommand(handle,CMD_CDEL, "OK", 100);
    return ERROR_CODE_OK;
}
extern error_code_t network_registration_status(at_command_handle_t handle,const char* options){
  char tempRcv[24];
  AddToString(tempRcv,"+CREG: 0,",options);
  ESP_LOGD(TAG,"status: %s",tempRcv);
  return checkSendCmd(CMD_STATUS,tempRcv);
}
