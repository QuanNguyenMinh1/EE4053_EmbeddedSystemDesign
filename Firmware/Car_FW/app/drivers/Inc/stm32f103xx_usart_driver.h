/*
 * stm32f103xx_usart_driver.h
 *
 *  Created on: Oct 24, 2026
 *      Author: Quan
 */

#ifndef STM32F103XX_USART_DRIVER_H_
#define STM32F103XX_USART_DRIVER_H_

#include "../drivers/Inc/stm32f103xx.h"


#define USART_MODE_ONLY_TX          0U
#define USART_MODE_ONLY_RX          1U
#define USART_MODE_TX_RX            2U

#define USART_STD_BAUD_9600         9600UL
#define USART_STD_BAUD_19200        19200UL
#define USART_STD_BAUD_38400        38400UL
#define USART_STD_BAUD_57600        57600UL
#define USART_STD_BAUD_115200       115200UL

#define USART_DMA_DISABLE           0U
#define USART_DMA_ENABLE            1U


typedef struct {
	uint8_t USART_Mode;
	uint32_t USART_Baudrate;
	uint8_t  USART_enableDMA;
	uint8_t  *pRxBuffer;			//	point to the DMA buffer (Circular Ring buffer)
	uint16_t rxBuffer_size;
} USART_Config_t;

typedef struct {
	USART_RegDef_t *pUSARTx;
	USART_Config_t USART_config;
} USART_Handle_t;


void USART_periClockControl(USART_RegDef_t *pUSARTx, uint8_t EnableOrDisable);
void USART_init(USART_Handle_t *pUSARTHandle);
void USART_cmd(USART_RegDef_t *pUSARTx, uint8_t EnableOrDisable);

void USART_TX_DMA(USART_Handle_t *pUSARTx, uint8_t *pTxBuffer, uint16_t len);

uint16_t USART_RX_getHeadIndex(USART_Handle_t *pUSARTHandle);


#endif /* STM32F103XX_USART_DRIVER_H_ */
