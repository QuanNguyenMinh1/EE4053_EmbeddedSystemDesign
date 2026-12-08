#include "../drivers/Inc/stm32f103xx_gpio_driver.h"

/*	Khởi tạo GPIO dựa trên cấu hình đã gán cho pGPIOHandle trong main.c	*/
/*
typedef struct {
	uint8_t GPIO_PinNumber;		// Pin 0 -> 15
	uint8_t GPIO_PinMode;		// Mode: Input, Output 10MHz, 2Mhz, 50MHz
	uint8_t GPIO_PinConfig;		// CNF: push-pull, Open-Drain, AF...
} GPIO_PinConfig_t;

typedef struct {
	GPIO_RegDef_t *pGPIOx;				// trỏ tới GPIOC, GPIOB ,...
	GPIO_PinConfig_t GPIO_PinConfig;	// Cấu hình Pin cụ thể
} GPIO_Handle_t;
 */
void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{
	uint8_t new_config = pGPIOHandle->GPIO_PinConfig.GPIO_PinCNF << 2;
	new_config |= pGPIOHandle->GPIO_PinConfig.GPIO_PinMode;			//	|	CNF[1:0]	|	MODE[1:0]	|
	// mask 0x0F = 0000 1111 -> temp AND 0x0F (to only keep 4 Least Significant Bits)
	new_config &= 0x0FUL;

	uint8_t bit_shift = (pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber % 8) * 4;

	if(pGPIOHandle->GPIO_PinConfig.GPIO_PinNumber < 8)
	{
		/*	CLEAR old configuration	*/
		pGPIOHandle->pGPIOx->CRL &= ~(0x0FUL << bit_shift);
		/*	OVERWRITE new configuration	*/
		pGPIOHandle->pGPIOx->CRL |= (new_config << bit_shift);
	}
	else
	{
		/*	CLEAR old configuration	*/
		pGPIOHandle->pGPIOx->CRH &= ~(0x0FUL << bit_shift);
		/*	OVERWRITE new configuration	*/
		pGPIOHandle->pGPIOx->CRH |= (new_config << bit_shift);
	}
}

void GPIO_Pin_Write(GPIO_RegDef_t *pGPIOx, uint8_t GPIO_PinNumber, uint8_t value)
{
	if(value == 1)
	{
		/*	Atomic method	*/
		pGPIOx->BSRR = (1UL << GPIO_PinNumber);
	}
	else
	{
		/*	Atomic method	*/
		pGPIOx->BRR = (1UL << GPIO_PinNumber);
	}
}

uint8_t GPIO_Pin_Read(GPIO_RegDef_t *pGPIOx, uint8_t GPIO_PinNumber)
{
	// Right shift 1 bit at PinNumber (in IDR register) until this bit reaches number 0.
	uint8_t value = (uint8_t)((pGPIOx->IDR >> GPIO_PinNumber) & 0x01);
	return value;
}

void GPIO_Pin_Toggle(GPIO_RegDef_t *pGPIOx, uint8_t GPIO_PinNumber)
{
	pGPIOx->ODR ^= (1UL << GPIO_PinNumber);
}
