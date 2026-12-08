#ifndef STM32F103XX_GPIO_DRIVER
#define STM32F103XX_GPIO_DRIVER

#include "../drivers/Inc/stm32f103xx.h"

typedef struct {
	uint8_t GPIO_PinNumber;		// Pin 0 -> 15
	uint8_t GPIO_PinMode;		// Mode: Input, Output 10MHz, 2Mhz, 50MHz
	uint8_t GPIO_PinCNF;		// CNF: push-pull, Open-Drain, AF...
} GPIO_PinConfig_t;

typedef struct {
	GPIO_RegDef_t *pGPIOx;				// trỏ tới GPIOC, GPIOB ,...
	GPIO_PinConfig_t GPIO_PinConfig;	// Cấu hình Pin cụ thể
} GPIO_Handle_t;


/*	MACRO Pin Number*/
#define GPIO_PIN_0		0
#define GPIO_PIN_1		1
#define GPIO_PIN_2		2
#define GPIO_PIN_3		3
#define GPIO_PIN_4		4
#define GPIO_PIN_5		5
#define GPIO_PIN_6		6
#define GPIO_PIN_7		7
#define GPIO_PIN_8		8
#define GPIO_PIN_9		9
#define GPIO_PIN_10		10
#define GPIO_PIN_11		11
#define GPIO_PIN_12		12
#define GPIO_PIN_13		13
#define GPIO_PIN_14		14
#define GPIO_PIN_15		15

/*	MACRO Mode	*/
#define GPIO_MODE_INPUT					0x0
#define GPIO_MODE_OUTPUT_10MHz			0x1	// Output mode, max speed 10 MHz
#define GPIO_MODE_OUTPUT_2MHz			0x2	// Output mode, max speed 2 MHz
#define GPIO_MODE_OUTPUT_50MHz			0x3	// Output mode, max speed 50 MHz
/*	 MACRO CNF	*/
#define GPIO_CNF_GP_OUT_PUSH_PULL		0x0
#define GPIO_CNF_GP_OUT_OPEN_DRAIN		0x1
#define GPIO_CNF_AF_OUT_PUSH_PULL		0x2
#define GPIO_CNF_AF_OUT_OPEN_DRAIN		0x3

#define GPIO_CNF_IN_ANALOG_MODE			0x0
#define GPIO_CNF_IN_FLOATING_INPUT		0x1
#define GPIO_CNF_IN_PULL_UP_DOWN		0x2


void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_Pin_Write(GPIO_RegDef_t *pGPIOx, uint8_t GPIO_PinNumber, uint8_t value);
uint8_t GPIO_Pin_Read(GPIO_RegDef_t *pGPIOx, uint8_t GPIO_PinNumber);
void GPIO_Pin_Toggle(GPIO_RegDef_t *pGPIOx, uint8_t GPIO_PinNumber);



#endif
