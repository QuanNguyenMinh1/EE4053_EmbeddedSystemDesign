/*
 * stm32f103xx_timer_driver.h
 *
 *  Created on: Oct 21, 2026
 *      Author: Quan
 */

#ifndef STM32F103XX_TIMER_DRIVER_H_
#define STM32F103XX_TIMER_DRIVER_H_



#include "../drivers/Inc/stm32f103xx.h"



typedef struct {
	uint16_t TIM_Prescaler;
	uint16_t TIM_Period;
	uint8_t  TIM_Mode;
	uint8_t  TIM_PWM_Channel;
	uint16_t TIM_Pulse;
} TIM_Config_t;

typedef struct {
	TIM_RegDef_t *pTIMx;
	TIM_Config_t TIM_config;
} TIM_Handle_t;


/*	Self-defined MACRO	*/

#define TIM_MODE_TIMEBASE    0
#define TIM_MODE_PWM         1
#define TIM_MODE_ENCODER     2

#define TIM_CHANNEL_1               1U
#define TIM_CHANNEL_2               2U
#define TIM_CHANNEL_3               3U
#define TIM_CHANNEL_4               4U
#define TIM_CHANNEL_ALL             0xFU



void TIM_periClockControl(TIM_RegDef_t *pTIMx, uint8_t EnableOrDisable);
void TIM_init(TIM_Handle_t *pTIMHandle);
void TIM_cmd(TIM_RegDef_t *pTIMx, uint8_t EnableOrDisable);


void TIM_setDuty(TIM_Handle_t *pTIMHandle, uint8_t channel, uint8_t duty_percent);
void TIM_setCompare(TIM_RegDef_t *pTIMx, uint8_t channel, uint16_t compare_value);


int16_t TIM_getEncoder(TIM_RegDef_t *pTIMx);
void TIM_resetEncoder(TIM_RegDef_t *pTIMx);


#endif /* STM32F103XX_TIMER_DRIVER_H_ */
