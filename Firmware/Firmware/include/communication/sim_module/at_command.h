/**
 * @file at_command.h
 * @author Juan Cunha (j.dacunha@student.fontys.nl)
 * @author Manuel Haulez (m.haulez@student.fontys.nl)
 * @brief at commands library to send ar commands to sim module over uart
 * @version 0.2 2023-01-10 Initial version
 * @version 0.3 2023-06-14 Added NTP commands
 * @date 2023-06-14
 *
 * @copyright Copyright (c) 2023
 *
 */
#pragma once

// System includes
#include "freertos/queue.h"

// User includes
#include "base/sensor_base/error_code.h"
#include "base/communication/backend_message.h"
#include "communication/sim_module/uart_communication.h"
#include "communication/sim_module/at_command.h"

//  Defines

//Ericsson IP
//144.178.123.231
//144.21.41.151
//146.190.236.46

//Server IP
#define COAP_SVR_IP "\"coap://144.178.123.231:5683\""
//SIM APN
#define APN "\"live.vodafone.com\""
//SIM module confirmation response
#define ACK_RESPONSE "OK"
//SIM module error response
#define NACK_RESPONSE "ERROR"
//Restart module response
#define RESTART_RES "NORMAL POWER"
//Time in which the module responds (ms)
#define RESPONSE_TIME 2000
#define IMEI_LENGTH 15
#define NTP_LENGTH 29
#define MAX_QUEUE_LENGTH 100


///////////////////////////----->>>>> SIM AT Commands <<<<<-----///////////////////////////

//Enable command echo
#define CMD_EN_CMD_ECHO "ATE1"
//Disable command echo
#define CMD_DIS_CMD_ECHO "ATE0"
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
//SIM Force shutdown
#define CMD_POW_OFF "AT+CPOWD=0"
//SIM reset
#define CMD_SIM_RESET "AT+CFUN=1,1"
//Check SIM card status
#define CMD_SIM_STATUS "AT+CPIN?"
//Enable RF
#define CMD_SIM_EN_RF "AT+CFUN=1"
//Disable RF
#define CMD_SIM_DIS_RF "AT+CFUN=0"
//Check RF signal
#define CMD_SIM_GET_RF "AT+CSQ"
//Set the APN manually
#define CMD_SIM_SET_APN "AT+CGDCONT=1,\"IP\","
//Check if SIM is attached to the network
#define CMD_SIM_GET_PS_SERVICE "AT+CGATT?"
//Query Network information, operator and network (Automatic).
#define CMD_SIM_QUERY_NETWORK_AUT "AT+COPS?"
//Query the APN delivered by the network after CAT-M or NB-IOT network is successfully registered.
#define CMD_SIM_QUERY_NETWORK "AT+CGNAPN"
//Enable connection
#define CMD_SIM_CONNECTION_EN "AT+CNACT=1"
//Disable connection
#define CMD_SIM_CONNECTION_DIS "AT+CNACT=0"
//Get local IP
#define CMD_SIM_GET_IP "AT+CNACT?"
//Restarts the SIM7000 module
#define RESTART_MODULE "AT+CPOWND=1"
//Request the IMEI
#define CMD_SIM_GET_IMEI "AT+GSN"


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
#define CMD_CDPACK_1 "AT+CCOAPPARA=code,1,uri-path,0,\"home/query\",payload,1,\""
//Second part
#define CMD_CDPACK_2 "\""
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

//////////////////////////////----->>>>> NTP Commands <<<<<-----//////////////////////////////

//NTP service URL
#define NTP_URL "\"nl.pool.ntp.org\",2"
//Configure bearer profile 1
#define CMD_NTP_CONF_GPRS "AT+SAPBR=3,1,\"Contype\",\"GPRS\""
//Network address used to access the provider's mobile data network.
#define CMD_NTP_CONF_APN "AT+SAPBR=3,1,\"APN\","
//Open a GPRS context
#define CMD_OPEN_GPRS "AT+SAPBR=1,1"
//Set NTP Use bear profile 1
#define CMD_SET_NTP "AT+CNTPCID=1"
//Set NTP service URL and local time zone
#define CMD_SET_NTP_URL "AT+CNTP="
//Start Sync Network Time
#define CMD_SET_NTP_SYNC "AT+CNTP"
//Query local time
#define CMD_GET_NTP_TIME "AT+CCLK?"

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
    xQueueHandle message_queue;
    xTaskHandle receive_task;
    backend_message_handle_t data;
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

extern error_code_t checkSendCommand(at_command_handle_t handle, backend_message_handle_t cmd, backend_message_handle_t resp, int timeout);
extern error_code_t checkSendCommandString(at_command_handle_t handle, char cmd[], char resp[], int timeout);
extern error_code_t RetryCheckSendCommand(at_command_handle_t handle, backend_message_handle_t cmd, backend_message_handle_t resp, int timeout, int tries);
extern error_code_t RetryCheckSendCommandString(at_command_handle_t handle, char cmd[], char resp[], int timeout, int tries);

/**
 * @brief Configures the APN settings of the SIM module
 * 
 * @return ** void 
 */
extern error_code_t conf_APN(at_command_handle_t handle);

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
 * @brief Configure the URL to connect to the ntp server
 * 
 * Sheme: APN must already be connected
 * 
 */
extern error_code_t conf_ntp(at_command_handle_t handle);

/**
 * @brief Gets current time of NTP server
 * 
 * Sheme: APN must already be connected
 * 
 */
extern error_code_t get_current_time(at_command_handle_t handle);

/**
 * @brief assemble the data packet to send. 
 * 
 * @param options 
 * 
 * example value options:
 * 
 * @return ** void 
 */
extern error_code_t assemble_data(at_command_handle_t handle, backend_message_handle_t options);
/**
 * @brief send the data packet. 
 * 
 * @param mid message id of the data packet send 
 * 
 * 
 * @return ** void 
 */
extern error_code_t execute_cobj(at_command_handle_t handle, int *mid);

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
extern error_code_t operate_cobj(at_command_handle_t handle, char* options);

/**
 * @brief Delete CoAP object.
 */
extern error_code_t del_obj(at_command_handle_t handle);

/**
 * @brief Retrieve the SIM modules imei
 * 
 * @param imei
 * string buffer to copy the imei to
*/
extern error_code_t get_imei(at_command_handle_t handle, char imei[]);

extern error_code_t get_ntp(at_command_handle_t handle, char ntp[]);

extern uint8_t get_status_code(at_command_handle_t handle);


extern error_code_t disconnect(at_command_handle_t handle);

extern error_code_t network_registration_status(at_command_handle_t handle,const char* options);


/**
 * @brief Restarts the SIM7000 module
 * 
 */
extern error_code_t restart_hardware(at_command_handle_t handle);