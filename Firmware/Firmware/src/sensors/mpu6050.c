/**
 * @file mpu6050.c
 * @author Terell Popo
 * @brief the sensor object for an MPU6050
 * @version 0.1 draft of framework adaptation
 * @date 2023-01-20
 *
 * @copyright Copyright (c) 2023
 *
 */

// System includes
#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include "driver/i2c.h"

// User includes
#include "base/sensor_base/error_code.h"
#include "base/sensor_base/sensor_metric.h"
#include "base/sensor_base/sensor_message.h"
#include "base/sensor_base/sensor_value.h"
#include "base/sensor_base/sensor.h"
#include "sensors/mpu6050.h"

// User defines
#define MPU6050_DEVICE 0x68

#define POWER_MANAGEMENT_REGISTER_1 0x6B
#define POWER_MANAGEMENT_REGISTER_2 0x6C
#define ACCELEROMETER_CONFIG 0x1C

#define POWER_MAN_1_MASK 0xBF
#define POWER_MAN_1_PATTERN 0x28

#define INT_STATUS 0x3A
#define XOUT_HIGH 0x3B
#define XOUT_LOW 0x3C
#define YOUT_HIGH 0x3D
#define YOUT_LOW 0x3E
#define ZOUT_HIGH 0x3F
#define ZOUT_LOW 0x40

#define SIGNAL_PATH_RESET 0x68
#define INT_PIN_CFG 0x37
#define MOT_THR 0x1F
#define MOT_DUR 0x20
#define MOT_DETECT_CTRL 0x69
#define INT_ENABLE 0x38

#define I2C_TIMEOUT_INTERVAL 0x64

#define I2C_MASTER_SCL_IO 0x16
#define I2C_MASTER_SDA_IO 0x15
#define I2C_MASTER_FREQ_HZ 400000

#define NO_RX_BUFFER 0x0
#define NO_TX_BUFFER 0x0

#define ACK_VAL true
#define NACK_VAL false

#define MINDIFF 2.25e-308 // use for convergence check

#define MPU6050_TC_OFFSET_BIT 6
#define MPU6050_TC_OFFSET_LENGTH 6

#define MPU6050_RA_XA_OFFS_H 0x06 //[15:0] XA_OFFS
#define MPU6050_RA_YA_OFFS_H 0x08 //[15:0] YA_OFFS
#define MPU6050_RA_ZA_OFFS_H 0x0A //[15:0] ZA_OFFS

#define MPU6050_RA_XG_OFFS_USRH 0x13 //[15:0] XG_OFFS_USR
#define MPU6050_RA_YG_OFFS_USRH 0x15 //[15:0] YG_OFFS_USR
#define MPU6050_RA_ZG_OFFS_USRH 0x17 //[15:0] ZG_OFFS_USR
#define I2CDEV_DEFAULT_READ_TIMEOUT 1000
#define MPU6050_RA_MOT_DETECT_STATUS    0x61



// Struct
typedef struct acceleration
{
    float x_axis;
    float y_axis;
    float z_axis;
} acceleration;

typedef struct gforce
{
    float x_gforce;
    float y_gforce;
    float z_gforce;
    float total_gforce;
} gforce;

// Globals
static const char *TAG = "MPU6050";

// Private functions
uint8_t ReadReg(uint8_t regAddress);
void writeWord(uint8_t regAddr, uint16_t data);
void SetReg(uint8_t regAddr, uint8_t val);
void writeBytes(uint8_t regAddr, uint8_t length, uint8_t *data);
int bitExtracted(int number, int k, int p);
void getAcceleration(int16_t* ax, int16_t* ay, int16_t* az);
void CalcGforce(gforce *output);
void i2c_master_init();
void readBytes(uint8_t regAddr, uint8_t length, uint8_t *data, uint16_t timeout);
void SelectRegister(uint8_t dev, uint8_t reg);
void setXAccelOffset(int16_t offset, uint8_t xoffsetaccel);
void setYAccelOffset(int16_t offset, uint8_t yoffsetaccel);
void setZAccelOffset(int16_t offset, uint8_t zoffsetaccel);
error_code_t mpu6050_init();
error_code_t setOffsets();
error_code_t enable_motion_interrupt();

// Private function declarations

/**
 * @brief initialises i²C in master mode
 *
 */
void i2c_master_init()
{
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .master.clk_speed = I2C_MASTER_FREQ_HZ,
    };
    ESP_ERROR_CHECK(i2c_param_config(I2C_NUM_0, &conf));
    ESP_ERROR_CHECK(i2c_driver_install(I2C_NUM_0, conf.mode, NO_RX_BUFFER, NO_TX_BUFFER, 0));
}

/** Write single bit to a 16-bit device register.
 * @param regAddr Register address to write to
 * @param data New word value to write
 * @return Status of operation (true = success)
 */
void writeWord(uint8_t regAddr, uint16_t data)
{
    uint8_t data1[] = {(uint8_t)(data >> 8), (uint8_t)(data & 0xff)};
    writeBytes(regAddr, 2, data1);
}

/** Write multiple bytes to an 8-bit device register.
 * @param regAddr First register address to write to
 * @param length Number of bytes to write
 * @param data Buffer to copy new data from
 * @return Status of operation (true = success)
 */
void writeBytes(uint8_t regAddr, uint8_t length, uint8_t *data)
{
    i2c_cmd_handle_t cmd;

    cmd = i2c_cmd_link_create();
    ESP_ERROR_CHECK(i2c_master_start(cmd));
    ESP_ERROR_CHECK(i2c_master_write_byte(cmd, (MPU6050_DEVICE << 1) | I2C_MASTER_WRITE, 1));
    ESP_ERROR_CHECK(i2c_master_write_byte(cmd, regAddr, 1));
    ESP_ERROR_CHECK(i2c_master_write(cmd, data, length - 1, 0));
    ESP_ERROR_CHECK(i2c_master_write_byte(cmd, data[length - 1], 1));
    ESP_ERROR_CHECK(i2c_master_stop(cmd));
    ESP_ERROR_CHECK(i2c_master_cmd_begin(I2C_NUM_0, cmd, 100 / portTICK_PERIOD_MS));
    i2c_cmd_link_delete(cmd);
    /// return true;
}

/**
 * @brief writes the given value to the register of the given address
 * @param regAddr the register to write to
 * @param val the value to write to the register
 */
void SetReg(uint8_t regAddr, uint8_t val)
{
    i2c_cmd_handle_t cmd;

    cmd = i2c_cmd_link_create();
    ESP_ERROR_CHECK(i2c_master_start(cmd));
    ESP_ERROR_CHECK(i2c_master_write_byte(cmd, (MPU6050_DEVICE << 1) | I2C_MASTER_WRITE, 1));
    ESP_ERROR_CHECK(i2c_master_write_byte(cmd, regAddr, 1));
    ESP_ERROR_CHECK(i2c_master_write_byte(cmd, val, 1));
    ESP_ERROR_CHECK(i2c_master_stop(cmd));
    ESP_ERROR_CHECK(i2c_master_cmd_begin(I2C_NUM_0, cmd, 100 / portTICK_PERIOD_MS));
    i2c_cmd_link_delete(cmd);
}

/**
 * @brief Reads the register of the given address on the mpu6050
 *
 * @param regAddress the register to read
 * @return uint8_t the data that was read
 */
uint8_t ReadReg(uint8_t regAddress)
{
    i2c_cmd_handle_t cmd = i2c_cmd_link_create();
    ESP_ERROR_CHECK_WITHOUT_ABORT(i2c_master_start(cmd));
    ESP_ERROR_CHECK_WITHOUT_ABORT(i2c_master_write_byte(cmd, (MPU6050_DEVICE << 1) | I2C_MASTER_WRITE, ACK_VAL));
    ESP_ERROR_CHECK_WITHOUT_ABORT(i2c_master_write_byte(cmd, regAddress, ACK_VAL));
    ESP_ERROR_CHECK_WITHOUT_ABORT(i2c_master_start(cmd));
    uint8_t result = 0;
    ESP_ERROR_CHECK_WITHOUT_ABORT(i2c_master_write_byte(cmd, (MPU6050_DEVICE << 1) | I2C_MASTER_READ, ACK_VAL));
    ESP_ERROR_CHECK_WITHOUT_ABORT(i2c_master_read_byte(cmd, &result, ACK_VAL));
    ESP_ERROR_CHECK_WITHOUT_ABORT(i2c_master_stop(cmd));
    ESP_ERROR_CHECK_WITHOUT_ABORT(i2c_master_cmd_begin(I2C_NUM_0, cmd, I2C_TIMEOUT_INTERVAL / portTICK_PERIOD_MS));
    i2c_cmd_link_delete(cmd);
    return result;
}

/**
 * @brief initialises the mpu6050, disabling Temperature and gyros
 * @return error_code_t the successcode of initialising the mpu6050
 */
error_code_t mpu6050_init()
{
    SetReg(SIGNAL_PATH_RESET, (uint8_t)0b00000111);
    SetReg(POWER_MANAGEMENT_REGISTER_1, (uint8_t)0b00001000); // bit3= disable temperature

    SetReg(POWER_MANAGEMENT_REGISTER_2, (uint8_t)0b00000111); // bit0,1,2,= z,y,x are on standby

    //Check if gyros are in standby and if temperature is disabled    
    if (((uint8_t)ReadReg(POWER_MANAGEMENT_REGISTER_1) != (uint8_t)0b00001000) || ((uint8_t)ReadReg(POWER_MANAGEMENT_REGISTER_2) != (uint8_t)0b00000111))
    {
        return ERROR_CODE_INTERNAL_FAILURE;
    }
    
    //Set the accelerometer to highest sensitivity and enable DHPF
    SetReg(ACCELEROMETER_CONFIG, (uint8_t)0b00000001); // bit 3+4 =0(+-2g), =1(+-4g), =2(+-8g), =3(+-16g) / bit 1+2+3(DHPF configuration) = 1 (5 Hz)


    return ERROR_CODE_OK;
}

/**
 * @brief Sets the Offsets of the X, Y and Z axis of accelerometer
 * @return error_code_t the successcode of setting the offsets
 */
error_code_t setOffsets()
{
    int16_t offsetX = 0;
    int16_t offsetY = 0;
    int16_t offsetZ = 0;

    //Input offset values after calibrations
    //-1882  -1577 571 78  -54 45
    offsetX = -1882;
    offsetY = -1577;
    offsetZ = 571;

    setXAccelOffset(offsetX, MPU6050_RA_XA_OFFS_H);
    setYAccelOffset(offsetY, MPU6050_RA_YA_OFFS_H);
    setZAccelOffset(offsetZ, MPU6050_RA_ZA_OFFS_H);

    if (offsetX == 0 || offsetY == 0 || offsetZ == 0)
    {
        return ERROR_CODE_INTERNAL_FAILURE;
    }

    return ERROR_CODE_OK;
}

// XA_OFFS_* register

void setXAccelOffset(int16_t offset, uint8_t xoffsetaccel)
{
    writeWord(xoffsetaccel, offset);
}

// YA_OFFS_* register

void setYAccelOffset(int16_t offset, uint8_t yoffsetaccel)
{
    writeWord(yoffsetaccel, offset);
}

// ZA_OFFS_* register

void setZAccelOffset(int16_t offset, uint8_t zoffsetaccel)
{
    writeWord(zoffsetaccel, offset);
}

/**
 * @brief enables the motion threshold interrupt
 *
 */

error_code_t enable_motion_interrupt()
{    
    uint8_t motionThreshold = 0;
    uint8_t motionDuration = 0;

    motionThreshold = 24;
    motionDuration = 3;
    SetReg(MOT_THR, (uint8_t)motionThreshold);     
    SetReg(MOT_DUR, (uint8_t)motionDuration);     

    //Check if motion Duration and motion theshold are set
    if (motionThreshold ==0 || motionDuration ==0)              
    {
        return ERROR_CODE_INTERNAL_FAILURE;
    }

    SetReg(INT_PIN_CFG, (uint8_t)0b00100000);   //bit 7=0 makes INT PIN active HIGH, bit 6=0 makes INT PIN push-pull, bit 5=1 makes INT pin high until it is cleared by reading,bit 4 = 0 cleans the INT pin when reading the INT_STATUS register (0x3A)    
    SetReg(MOT_DETECT_CTRL, (uint8_t)0b00110001);   //optional?
    SetReg(INT_ENABLE, (uint8_t)0b01000000);    //enable motion interupt pin
    
    return ERROR_CODE_OK;
}

/**
 * @brief Calculates the square root of a number
 * @param square the number that is square rooted
 */
double sqroot(double square)
{
    double root = square / 3, last, diff = 1;
    if (square <= 0)
        return 0;
    do
    {
        last = root;
        root = (root + square / root) / 2;
        diff = root - last;
    } while (diff > MINDIFF || diff < -MINDIFF);
    return root;
}

/**
 * @brief Extracts required bits from byte
 * @param number byte to extract from
 * @param amount the amount of bits extracted
 * @param position starting position of the extraction
 */
int bitExtracted(int number, int amount, int position)
{
    return (((1 << amount) - 1) & (number >> (position - 1)));
}


void readBytes(uint8_t regAddr, uint8_t length, uint8_t *data, uint16_t timeout) {
	i2c_cmd_handle_t cmd;
	SelectRegister(MPU6050_DEVICE, regAddr);

	cmd = i2c_cmd_link_create();
	ESP_ERROR_CHECK(i2c_master_start(cmd));
	ESP_ERROR_CHECK(i2c_master_write_byte(cmd, (MPU6050_DEVICE << 1) | I2C_MASTER_READ, 1));

	if(length>1)
		ESP_ERROR_CHECK(i2c_master_read(cmd, data, length-1, I2C_MASTER_ACK));

	ESP_ERROR_CHECK(i2c_master_read_byte(cmd, data+length-1, I2C_MASTER_NACK));

	ESP_ERROR_CHECK(i2c_master_stop(cmd));
	ESP_ERROR_CHECK(i2c_master_cmd_begin(I2C_NUM_0, cmd, 1000/portTICK_PERIOD_MS));
	i2c_cmd_link_delete(cmd);
}

void SelectRegister(uint8_t dev, uint8_t reg){
	i2c_cmd_handle_t cmd;

	cmd = i2c_cmd_link_create();
	ESP_ERROR_CHECK(i2c_master_start(cmd));
	ESP_ERROR_CHECK(i2c_master_write_byte(cmd, (dev << 1) | I2C_MASTER_WRITE, 1));
	ESP_ERROR_CHECK(i2c_master_write_byte(cmd, reg, 1));
	ESP_ERROR_CHECK(i2c_master_stop(cmd));
	ESP_ERROR_CHECK(i2c_master_cmd_begin(I2C_NUM_0, cmd, 1000/portTICK_PERIOD_MS));
	i2c_cmd_link_delete(cmd);
}

void getAcceleration(int16_t* ax, int16_t* ay, int16_t* az)
{
    uint8_t buffer[6];
    readBytes(XOUT_HIGH, 6, buffer, I2CDEV_DEFAULT_READ_TIMEOUT);
    *ax = (((int16_t)buffer[0]) << 8) | buffer[1];
    *ay = (((int16_t)buffer[2]) << 8) | buffer[3];
    *az = (((int16_t)buffer[4]) << 8) | buffer[5];
}

/**
 * @brief calculates the the gforce values to output
 * @param output the output data
 */
void CalcGforce(gforce *output)
{
    const float EARTH_GFORCE = 1;
    float gforceX = 0, gforceY = 0, gforceZ = 0; // acceleration values sensitivity adjusted
    float scale2g = 16384, scale4g = 8192, scale8g = 4096, scale16g = 2048;
    int16_t ax=0, ay=0, az=0; // neccessary for events
    getAcceleration(&ax, &ay, &az);
    uint8_t accelconfig = ReadReg(ACCELEROMETER_CONFIG);
    accelconfig = bitExtracted(accelconfig, 2, 2);  //extracts AFS_SEL 
    ESP_LOGI(TAG,"The config is:%u",accelconfig);

    // adjusts sensitivity
    if (accelconfig == 0) // AFS_SEL =0 +-2g
    {
        gforceX = (float)ax / scale2g;
        gforceY = (float)ay / scale2g;
        gforceZ = (float)az / scale2g;
    }
    if (accelconfig == 1) // AFS_SEL =1 +-4g
    {
        gforceX = (float)ax / scale4g;
        gforceY = (float)ay / scale4g;
        gforceZ = (float)az / scale4g;
    }
    if (accelconfig == 2) // AFS_SEL =2 +-8g
    {
        gforceX = (float)ax / scale8g;
        gforceY = (float)ay / scale8g;
        gforceZ = (float)az / scale8g;
    }

    if (accelconfig == 3) // AFS_SEL =3 +-16g
    {
        gforceX = (float)ax / scale16g;
        gforceY = (float)ay / scale16g;
        gforceZ = (float)az / scale16g;
    }

    //calucates gforce
    output->x_gforce = gforceX;
    output->y_gforce = gforceY;
    output->z_gforce = gforceZ;

    ESP_LOGI(TAG,"Gforce on X is:%f", gforceX);
    ESP_LOGI(TAG,"Gforce on Y is:%f", gforceY);
    ESP_LOGI(TAG,"Gforce on Z is:%f", gforceZ);

    output->total_gforce = sqroot((output->x_gforce * output->x_gforce) + (output->y_gforce * output->y_gforce) + (output->z_gforce * output->z_gforce)) - EARTH_GFORCE;
}

void read_acceleration_task(void *parameter)
{
    sensor_acceleration_handle_t handle = (sensor_acceleration_handle_t)parameter;

    gforce force = {0};
    CalcGforce(&force);
    sensor_message_t msg = {0};
    msg.origin = (sensor_handle_t)handle;

    msg.type = SENSOR_MESSAGE_TYPE_VALUE;
    msg.value.metric = SENSOR_METRIC_GFORCE_INT;
    msg.value.value.decimal.decimalPrecision = 6;
    msg.value.value.decimal.value = force.total_gforce;
    xQueueSend(handle->slow_queue,&msg,pdMS_TO_TICKS(100));
    ESP_LOGI(TAG,"Total g-force is:%f",force.total_gforce);
    //msg.value.value.decimal.value = force.total_gforce;
    uint8_t intstatus = ReadReg(INT_STATUS);
    intstatus = bitExtracted(intstatus,1,6);
    if(intstatus > 0)
    {
        //sends 1 showing interupt pin triggered.
        msg.value.value.decimal.value = 1;
        xQueueSend(handle->slow_queue, &msg, pdMS_TO_TICKS(100));
    }
    else
    {
        msg.value.value.decimal.value = 0;
        xQueueSend(handle->slow_queue, &msg, pdMS_TO_TICKS(100));
    }
    

    // msg.value.metric = SENSOR_METRIC_ACCEL_X;
    // msg.value.value.decimal.decimalPrecision = 6;
    // msg.value.value.decimal.value = force.x_gforce;
    // xQueueSend(handle->slow_queue, &msg, pdMS_TO_TICKS(100));

    // msg.value.metric = SENSOR_METRIC_ACCEL_Y;
    // msg.value.value.decimal.decimalPrecision = 6;
    // msg.value.value.decimal.value = force.y_gforce;
    // xQueueSend(handle->slow_queue, &msg, pdMS_TO_TICKS(100));

    // msg.value.metric = SENSOR_METRIC_ACCEL_Z;
    // msg.value.value.decimal.decimalPrecision = 6;
    // msg.value.value.decimal.value = force.z_gforce;
    // xQueueSend(handle->slow_queue, &msg, pdMS_TO_TICKS(100));

    msg.type = SENSOR_MESSAGE_TYPE_DONE;
    msg.value.value.integer = 0;
    xQueueSend(handle->slow_queue, &msg, pdMS_TO_TICKS(100));

    ESP_LOGI(TAG, "Done");
    vTaskDelete(handle->task_handle); // Delete current task.
    vTaskDelay(portMAX_DELAY);
    while (1)
    {
    }
}

// Public functions
extern error_code_t sensor_acceleration_ctor(sensor_acceleration_handle_t handle, sensor_instance_t instance, gpio_num_t scl_pin, gpio_num_t sda_pin, gpio_num_t int_pin)
{
    ERROR_CODE_CHECK_VALID_HANDLE(handle);
    ERROR_CODE_CHECK_RETURN(sensor_ctor((sensor_handle_t)handle, instance));

    handle->super.vtable.do_fast = (sensor_do_fast_work_m)sensor_acceleration_do_fast_work;
    handle->super.vtable.get_metrics = (sensor_get_supported_sensor_metrics_m)sensor_acceleration_get_supported_sensor_metrics;
    handle->super.vtable.go_to_sleep = (sensor_go_to_sleep_m)sensor_acceleration_go_to_sleep;
    handle->super.vtable.start_slow = (sensor_start_slow_m)sensor_acceleration_start_slow;
    handle->super.vtable.get_thresholds = NULL;
    handle->super.vtable.set_threshold = NULL;
    handle->gpio_scl_pin = scl_pin;
    handle->gpio_sda_pin = sda_pin;
    handle->gpio_int_pin = int_pin;

    i2c_master_init();
    ERROR_CODE_CHECK_RETURN(mpu6050_init());
    ERROR_CODE_CHECK_RETURN(setOffsets());
    //ERROR_CODE_CHECK_RETURN(enable_motion_interrupt());
    return ERROR_CODE_OK;
}

extern void sensor_acceleration_dtor(sensor_acceleration_handle_t handle)
{
    if (IS_VALID_HANDLE(handle))
    {
        sensor_dtor((sensor_handle_t)handle);
    }
}

extern error_code_t sensor_acceleration_do_fast_work(sensor_acceleration_handle_t sensor, QueueHandle_t queue)
{
    return ERROR_CODE_OK;
}

extern error_code_t sensor_acceleration_get_supported_sensor_metrics(sensor_acceleration_handle_t sensor, sensor_metric_t *metrics)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    ERROR_CODE_CHECK_NOT_NULL(metrics, ERROR_CODE_INVALID_ARG);
    //*metrics = SENSOR_METRIC_ACCEL_X | SENSOR_METRIC_ACCEL_Y | SENSOR_METRIC_ACCEL_Z;
    //*metrics = SENSOR_METRIC_GFORCE|SENSOR_METRIC_ACCEL_X | SENSOR_METRIC_ACCEL_Y | SENSOR_METRIC_ACCEL_Z;
    *metrics = SENSOR_METRIC_GFORCE_INT;
    return ERROR_CODE_OK;
}

extern error_code_t sensor_acceleration_start_slow(sensor_acceleration_handle_t sensor, QueueHandle_t queue)
{
    ERROR_CODE_CHECK_VALID_HANDLE(sensor);
    ERROR_CODE_CHECK_VALID_FREERTOS_HANDLE(queue);
    sensor->slow_queue = queue;
    sensor->task_handle = xTaskCreateStatic(
        read_acceleration_task,
        "Read acceleration",
        SENSOR_MPU6050_TASK_STACK_SIZE,
        (void *)sensor,
        tskIDLE_PRIORITY,
        sensor->stack,
        &sensor->task);
    return ERROR_CODE_OK;
}
extern error_code_t sensor_acceleration_go_to_sleep(sensor_acceleration_handle_t sensor)
{
    return ERROR_CODE_OK;
}
