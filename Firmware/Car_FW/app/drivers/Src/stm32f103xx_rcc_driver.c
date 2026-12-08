#include "../drivers/Inc/stm32f103xx_rcc_driver.h"


void systemClock_config_72MHz(void)
{
	/*	[OSC_IN / OSC_OUT] ---> (HSE) ---> [PLLSRC & PLLMUL] ---> (PLLCLK) ---> [Mux SW] ---> (SYSCLK) ---> [AHB / APB Prescalers]	*/


	/*	1.	[OSC_IN / OSC_OUT] ---> (HSE)	*/
	    RCC->CR |= (1 << RCC_HSEON_OFFSET);				//	Use External Quartz
	    while (!(RCC->CR & (1 << RCC_HSERDY_OFFSET)));	// wait until HSE is stable
	/*	(HSE) ---> ... ---> Flash	(ref M0008 Rev 21: Figure 11. Clock tree, Bits 7:4 HPRE[3:0] (Note) page 136)	*/
	    FLASH->ACR |= (2 << FLASH_LATENCY_OFFSET) | (1 << FLASH_PRFTBE_OFFSET); // LATENCY = 010 (2 Wait States for 72MHz) + Set Prefetch Buffer

	/*	2.	(SYSCLK) ---> [AHB / APB Prescalers]	*/
	    RCC->CFGR &= ~(0xF << RCC_HPRE_OFFSET); 	 // AHB Prescaler = /1 		->	(HCLK = 72MHz)
	    RCC->CFGR |=  (0x4 << RCC_PPRE1_OFFSET); 	 // APB1 Prescaler = /2		-> (PCLK1 = 36MHz Max)
	    RCC->CFGR &= ~(0x7 << RCC_PPRE2_OFFSET); 	// APB2 Prescaler = /1 		-> (PCLK2 = 72MHz)

	/*	3.	(HSE) ---> [PLLSRC & PLLMUL]	*/
	    RCC->CFGR |= (1 << RCC_PLLSRC_OFFSET) | (0x7 << RCC_PLLMUL_OFFSET); // Bit 16 (PLLSRC = 1: Select HSE as PLLSRC); Bits 21:18 (PLLMUL = 0111: multiply 9)
	    RCC->CR |= (1 << RCC_PLLON_OFFSET);                	 // PLLON = 1
	    while (!(RCC->CR & (1 << RCC_PLLRDY_OFFSET)));       // PLLRDY = 1: Wait until PLL is stable

	/*	4.	(PLLCLK) ---> [Mux SW] ---> (SYSCLK)	*/
	    RCC->CFGR &= ~(0x3 << 0);	// clear SW bit
	    RCC->CFGR |=  (0x2 << 0);	// Bits 1:0 (SW = 10: Select PLLCLK as SYSCLK)

	    //	System Clock Switch Status): Wait until Mux SW is stable
	    while ((RCC->CFGR & (0x3 << 2)) != (0x2 << 2));
}


uint32_t RCC_getPCLK1Value(void)
{
    return 36000000UL;
}


uint32_t RCC_getPCLK2Value(void)
{
    return 72000000UL;
}
