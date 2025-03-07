/**
 * @file at_command.h
 * @author Juan Cunha (j.dacunha@student.fontys.nl)
 * @brief at commands library to send ar commands to sim module over uart
 * @version 0.1 2023-01-10 Initial version
 * @date 2023-01-10
 *
 * @copyright Copyright (c) 2023
 *
 */
#pragma once

// System includes
#include "freertos/queue.h"

// User includes
#include "base/error_code.h"
#include "base/communication/backend_message.h"
#include "base/communication/uart_communication.h"
//  Defines

//Server IP
#define COAP_SVR_IP "\"coap://217.105.58.245\""//Server_IP // <<--- TODO
//Set mode of modem
#define CMD_SET_FUNC "AT+CFUN"
 
//Get status of server
#define CMD_STATUS "AT+CREG"
//Generate local IP
#define CMD_GEN_IP "AT+CIICR"
//Get IP assigned
#define CMD_GET_IP "AT+CIFSR"
//Start task, set APN, UN, PW
#define CMD_STASK "AT+CSTT"
//SIM OFF
#define CMD_POW_OFF "AT+CPOWD=1"
//SIM Force shutdown
#define CMD_POW_OFF "AT+CPOWD=0"
//SIM reset
#define CMD_SIM_RES "AT+CFUN=1,1"
//Check on password protection
#define CMD_GET_PROT "AT+CPIN?"
//check state of the connection
#define CMD_CONNECTION_STATE "AT+CNACT?"
//start the connection
#define CMD_CONNECTION_START "AT+CNACT=1"
//check if  sim is atached to the network
#define CMD_ATTACH_STATE "AT+CGATT?"



/////////////////////////----->>>>> CoAP AT Commands <<<<<-----/////////////////////////

//Create CoAP Object
#define CMD_CSTART "AT+CCOAPINIT"
//Create CoAP Object TEST
#define CMD_CSTARTT "AT+CCOAPINIT=?"
//Configure CoAP URL
#define CMD_CCONF_URL "AT+CCOAPURL="
//Configure CoAP URL TEST
#define CMD_CCONF_URLT "AT+CCOAPURL=?"
//Assembling CoAP Data Packet
#define CMD_CDPACK "AT+CCOAPPARA="
//Assembling CoAP Data Packet TEST
#define CMD_CDPACKT "AT+CCOAPPARA=?"
//Operate CoAP Object
#define CMD_CACTION "AT+CCOAPACTION="
//Operate CoAP Object query
#define CMD_CACTION_QUERY "AT+CCOAPACTION=4"
//Operate CoAP Object TEST
#define CMD_CACTIONT "AT+CCOAPACTION=?"
// Operate CoAP Object EXECUTION
#define CMD_CACTIONE "AT+CCOAPACTION"
//Read head of CoAP packet    
#define CMD_CHEAD "AT+CCOAPHEAD="
//Read head of CoAP packet TEST
#define CMD_CHEADT "AT+CCOAPHEAD=?"
//Read Data of CoAP Packet
#define CMD_CREAD "AT+CCOAPREAD="
//Read Data of CoAP Packet TEST
#define CMD_CREADT "AT+CCOAPREAD=?"
//Delete CoAP Object
#define CMD_CDEL "AT+CCOAPTERM"
//Delete CoAP Object TEST
#define CMD_CDELT "AT+CCOAPTERM=?"

// Forward declare
typedef struct at_command at_command_t;

// Helper typedefs
typedef at_command_t *at_command_handle_t;





/**
 * @brief Represents the abstract interface to something that can act as a at_command to send and receive messages.
 * 
 */
typedef struct at_command
{
    uart_communication_t super;
    clock_t last_time;
    bool keep_data;
    char data[1024];
} at_command_t;

// Public functions
/**
 * @brief Initialize the given at_command.
 *
 * @param handle The at_command to initialize.
 * @return error_code_t The success code for initializing the communication object.
 */
extern error_code_t at_command_ctor(at_command_handle_t handle);

/**
 * @brief Destructs the given at_command.
 *
 * @param handle The at_command to cleanup.
 */
extern void at_command_dtor(at_command_handle_t handle);

extern error_code_t checkSendCommand(at_command_handle_t handle,const char* cmd, char* resp,int timeout);

/**
 * @brief Creates a CoAP Object.
 * 
 * @return ** void 
 */
extern error_code_t init_con(at_command_handle_t handle);

/**
 * @brief Configure the URL to connect to the server
 * 
 * @param options
 * 
 * Scheme: Always use "coap" as you cant use different ones.
 * host: server address
 * port: port to use
 * uri: resource
 * 
 * example value options: "coap://198.181.39.174:1833/<uri>"
 * 
 * uri and port could be omitted if not required
 * @return ** void 
 */
extern error_code_t conf_url(at_command_handle_t handle);


/**
 * @brief assemble the data packet to send. 
 * 
 * @param options 
 * 
 * example value options:
 * 
 * @return ** void 
 */
extern error_code_t assemble_data(at_command_handle_t handle,char* options);
/**
 * @brief send the data packet. 
 * 
 * @param mid message id of the data packet send 
 * 
 * 
 * @return ** void 
 */
extern error_code_t execute_cobj(at_command_handle_t handle,int *mid);

/**
 * @brief Query or delete receive queue
 * 
 * @param options format= type
 * 
 * Type:
 * 4: Query current receiving queue information
 * 5: Clear the receive queue
 *
 */
extern error_code_t operate_cobj(at_command_handle_t handle,char* options);

/**
 * @brief Read the head of the CoAP Packet
 * 
 * @param options param: mid,<val>
 * mid: Message ID
 * val: 0 = print raw, 1= print parsed
 */
extern error_code_t read_head(at_command_handle_t handle,char* options);

/**
 * @brief Read the data from a CoAP Packet
 * 
 * @param options 
 * mid: Message ID
 * 
 */
extern error_code_t read_data(at_command_handle_t handle,char* options);

/**
 * @brief Delete CoAP object.
 */
extern error_code_t del_obj(at_command_handle_t handle);

extern error_code_t network_registration_status(at_command_handle_t handle,const char* options);
