#ifndef STM32F103XX_I2C_DRIVER
#define STM32F103XX_I2C_DRIVER

#include "../drivers/Inc/stm32f103xx.h"
#include "../Inc/user_define.h"


#define I2C_ACK_DISABLE         0
#define I2C_ACK_ENABLE          1

#define I2C_SCL_SPEED_STANDARD	100000UL  //	Standard Mode: 100 kHz
#define I2C_SCL_SPEED_FASTMODE	400000UL  //	Fast Mode: 400 kHz


typedef struct {
	uint32_t I2C_SCLSpeed;
	uint8_t	I2C_deviceAddress;  // Địa chỉ của STM32 khi làm Slave
	uint8_t I2C_ACKControl;
} I2C_Config_t;

typedef struct {
	I2C_RegDef_t *pI2Cx;
	I2C_Config_t I2C_config;
} I2C_Handle_t;

extern uint8_t i2c_flag_timeOut;


void I2C_init(I2C_Handle_t *pI2CHandle);

void I2C_masterTxData_7bit(I2C_RegDef_t *pI2Cx, uint8_t *pTxBuf, uint8_t len, uint8_t slaveAddress);
void I2C_masterRxData_7bit(I2C_RegDef_t *pI2Cx, uint8_t *pRxBuf, uint8_t len, uint8_t slaveAddress);

void I2C_readReg(I2C_RegDef_t *pI2Cx, uint8_t slaveAddr, uint8_t regAddr, uint8_t *pRxBuf, uint8_t len);
void I2C_writeReg(I2C_RegDef_t *pI2Cx, uint8_t slaveAddr, uint8_t regAddr, uint8_t *pTxBuf, uint8_t len);
void I2C_writeReg8(I2C_RegDef_t *pI2Cx, uint8_t slaveAddr, uint8_t regAddr, uint8_t val);
void I2C1_clearBus(void);


#endif
