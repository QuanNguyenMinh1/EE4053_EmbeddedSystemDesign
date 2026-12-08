/*
 * stm32f103xx_iwdg_driver.h
 *
 *  Created on: Oct 25, 2026
 *      Author: Quan
 */

#ifndef STM32F103XX_IWDG_DRIVER_H_
#define STM32F103XX_IWDG_DRIVER_H_


#include "../drivers/Inc/stm32f103xx.h"


#define IWDG_PRESCALER_4	0x0U
#define IWDG_PRESCALER_8	0x01U
#define IWDG_PRESCALER_16	0x02U
#define IWDG_PRESCALER_32	0x03U
#define IWDG_PRESCALER_64	0x04U
#define IWDG_PRESCALER_128	0x05U
#define IWDG_PRESCALER_256	0x06U



typedef struct {
    uint8_t  IWDG_Prescaler;  // Chọn giá trị IWDG_PRESCALER_x (4 đến 256)
    uint16_t IWDG_Reload;     // Giá trị đếm lùi (0 đến 4095)
} IWDG_Config_t;

typedef struct {
    IWDG_RegDef_t *pIWDGx;
    IWDG_Config_t  IWDG_Config;
} IWDG_Handle_t;


void IWDG_init(IWDG_Handle_t *pIWDGHandle);
void IWDG_init_timeOut_ms(IWDG_Handle_t *pIWDGHandle, uint32_t timeout_ms);
void IWDG_refresh(IWDG_Handle_t *pIWDGHandle);


#endif /* STM32F103XX_IWDG_DRIVER_H_ */
