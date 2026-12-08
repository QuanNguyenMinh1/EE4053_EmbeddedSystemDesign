/*
 * stm32f103xx_timer_driver.c
 *
 *  Created on: Oct 21, 2026
 *      Author: Quan
 */
#include "../drivers/Inc/stm32f103xx_timer_driver.h"


void TIM_periClockControl(TIM_RegDef_t *pTIMx, uint8_t EnableOrDisable)
{
	if(EnableOrDisable == 1)
	{
		if(pTIMx == TIM1)		RCC->APB2ENR |= (1 << RCC_TIM1EN_OFFSET);
		else if(pTIMx == TIM2)	RCC->APB1ENR |= (1 << RCC_TIM2EN_OFFSET);
		else if(pTIMx == TIM3)	RCC->APB1ENR |= (1 << RCC_TIM3EN_OFFSET);
		else if(pTIMx == TIM4)	RCC->APB1ENR |= (1 << RCC_TIM4EN_OFFSET);
	}
	else
	{
		if(pTIMx == TIM1)		RCC->APB2ENR &= ~(1 << RCC_TIM1EN_OFFSET);
		else if(pTIMx == TIM2)	RCC->APB1ENR &= ~(1 << RCC_TIM2EN_OFFSET);
		else if(pTIMx == TIM3)	RCC->APB1ENR &= ~(1 << RCC_TIM3EN_OFFSET);
		else if(pTIMx == TIM4)	RCC->APB1ENR &= ~(1 << RCC_TIM4EN_OFFSET);
	}
}
void TIM_init(TIM_Handle_t *pTIMHandle)
{
	TIM_periClockControl(pTIMHandle->pTIMx, 1);

	pTIMHandle->pTIMx->ARR = pTIMHandle->TIM_config.TIM_Period;
	pTIMHandle->pTIMx->PSC = pTIMHandle->TIM_config.TIM_Prescaler;

	/*	Basic Counter mode	*/
	if(pTIMHandle->TIM_config.TIM_Mode == TIM_MODE_TIMEBASE)	pTIMHandle->pTIMx->CR1 |= (1 << TIM_CR1_ARPE_OFFSET);
	/*	Pulse Width Modulation mode	*/
	else if(pTIMHandle->TIM_config.TIM_Mode == TIM_MODE_PWM)
	{
		if(pTIMHandle->TIM_config.TIM_PWM_Channel == TIM_CHANNEL_1)
		{
			/*
			 *	PWM mode 1 enable (OC1M=0b110=0x6)
			 * 	Preload register on TIMx_CCR1 enable (OC1PE=1)
			*/
			pTIMHandle->pTIMx->CCMR1 |= (0x6 << TIM_CCMR1_OC1M_OFFSET) | (1 << TIM_CCMR1_OC1PE_OFFSET);
			/*	Output enable	*/
			pTIMHandle->pTIMx->CCER |= (1 << TIM_CCER_CC1E_OFFSET);
			pTIMHandle->pTIMx->CCR1 = pTIMHandle->TIM_config.TIM_Pulse;
		}
		if(pTIMHandle->TIM_config.TIM_PWM_Channel == TIM_CHANNEL_2)
		{
			/*
			 *	PWM mode 1 enable (OC2M=0b110=0x6)
			 * 	Preload register on TIMx_CCR2 enable (OC2PE=1)
			*/
			pTIMHandle->pTIMx->CCMR1 |= (0x6 << TIM_CCMR1_OC2M_OFFSET) | (1 << TIM_CCMR1_OC2PE_OFFSET);
			/*	Output enable	*/
			pTIMHandle->pTIMx->CCER |= (1 << TIM_CCER_CC2E_OFFSET);
			pTIMHandle->pTIMx->CCR2 = pTIMHandle->TIM_config.TIM_Pulse;
		}
		if(pTIMHandle->TIM_config.TIM_PWM_Channel == TIM_CHANNEL_3)
		{
			/*
			 *	PWM mode 1 enable (OC3M=0b110=0x6)
			 * 	Preload register on TIMx_CCR3 enable (OC3PE=1)
			*/
			pTIMHandle->pTIMx->CCMR2 |= (0x6 << TIM_CCMR2_OC3M_OFFSET) | (1 << TIM_CCMR2_OC3PE_OFFSET);
			/*	Output enable	*/
			pTIMHandle->pTIMx->CCER |= (1 << TIM_CCER_CC3E_OFFSET);
			pTIMHandle->pTIMx->CCR3 = pTIMHandle->TIM_config.TIM_Pulse;
		}
		if(pTIMHandle->TIM_config.TIM_PWM_Channel == TIM_CHANNEL_4)
		{
			/*
			 *	PWM mode 1 enable (OC4M=0b110=0x6)
			 * 	Preload register on TIMx_CCR4 enable (OC4PE=1)
			*/
			pTIMHandle->pTIMx->CCMR2 |= (0x6 << TIM_CCMR2_OC4M_OFFSET) | (1 << TIM_CCMR2_OC4PE_OFFSET);
			/*	Output enable	*/
			pTIMHandle->pTIMx->CCER |= (1 << TIM_CCER_CC4E_OFFSET);
			pTIMHandle->pTIMx->CCR4 = pTIMHandle->TIM_config.TIM_Pulse;
		}

		pTIMHandle->pTIMx->CR1 |= (1 << TIM_CR1_ARPE_OFFSET);	//	Auto-Reload Preload Enable
		/*	TIM1 -> Set MOE bit to let PWM pulses flow outside
		 * 	Only TIM1 has MOE bit -> wrap
		*/
		if(pTIMHandle->pTIMx == TIM1)	pTIMHandle->pTIMx->BDTR |= (1 << TIM_BDTR_MOE_OFFSET);	//	Main output enable
	}
	else if(pTIMHandle->TIM_config.TIM_Mode == TIM_MODE_ENCODER)
	{
		/*	Encoder mode TI12
		 * 	14.4.3	TIM1 and TIM8 slave mode control register (TIMx_SMCR)
		 * 	bit SMS=0b011=0x3
		*/
		pTIMHandle->pTIMx->SMCR &= ~(0x7 << TIM_SMCR_SMS_OFFSET);	//	clear old configuration
		pTIMHandle->pTIMx->SMCR |= (0x3 << TIM_SMCR_SMS_OFFSET);	// 	config TI12 mode

		/*	14.4.7 		TIM1 and TIM8 capture/compare mode register 1 (TIMx_CCMR1)
		 * 	CC2S=01: CC2 channel is configured as input, IC2 is mapped on TI2
		 * 	CC1S=01: CC1 channel is configured as input, IC1 is mapped on TI1
		*/

		/*	Clear old Configuration	*/
		pTIMHandle->pTIMx->CCMR1 &= ~((0x3 << TIM_CCMR1_CC1S_OFFSET) | (0x3 << TIM_CCMR1_CC2S_OFFSET));
		/*	Config	*/
		pTIMHandle->pTIMx->CCMR1 |= (0x1 << TIM_CCMR1_CC1S_OFFSET) | (0x1 << TIM_CCMR1_CC2S_OFFSET);

		//	If user doesn't config ARR value -> push ARR value to the max limit
		if(pTIMHandle->TIM_config.TIM_Period == 0)	pTIMHandle->pTIMx->ARR = 0xFFFF;
	}

	//	Force Update Event to load shadow register's value immediately (Auto-Reload Preload Enable) & reset CNT to 0
	pTIMHandle->pTIMx->EGR |= (1 << TIM_EGR_UG_OFFSET);
}
void TIM_cmd(TIM_RegDef_t *pTIMx, uint8_t EnableOrDisable)
{
	if(EnableOrDisable == 1)	pTIMx->CR1 |= (1 << TIM_CR1_CEN_OFFSET);	//	set Counter Enable bit
	else						pTIMx->CR1 &= ~(1 << TIM_CR1_CEN_OFFSET);
}


void TIM_setCompare(TIM_RegDef_t *pTIMx, uint8_t channel, uint16_t compare_value)
{
	/*	Set CCR value	*/
	switch(channel) {
		case TIM_CHANNEL_1:
			pTIMx->CCR1 = compare_value;
			break;
		case TIM_CHANNEL_2:
			pTIMx->CCR2 = compare_value;
			break;
		case TIM_CHANNEL_3:
			pTIMx->CCR3 = compare_value;
			break;
		case TIM_CHANNEL_4:
			pTIMx->CCR4 = compare_value;
			break;
		default:
			break;
	}
}


void TIM_setDuty(TIM_Handle_t *pTIMHandle, uint8_t channel, uint8_t duty_percent)
{
	/*	Set CCR value using TIM_setCompare API	*/
	if(duty_percent > 100)	duty_percent = 100;	//	clamp

	uint16_t captureCompare_val = (pTIMHandle->TIM_config.TIM_Period * duty_percent) / 100;	//	ARR x duty_percent/100
	TIM_setCompare(pTIMHandle->pTIMx, channel, captureCompare_val);
}


int16_t TIM_getEncoder(TIM_RegDef_t *pTIMx)
{
	//	Set range for CNT runs from 0 to (2^16 - 1)
	return (uint16_t)pTIMx->CNT;	//	Encoder's register has only 16 bits -> cast from uint32_t to uint16_t
}
void TIM_resetEncoder(TIM_RegDef_t *pTIMx)
{
	pTIMx->CNT = 0;
}

