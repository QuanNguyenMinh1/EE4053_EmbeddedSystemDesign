#ifndef STM32F103XX_DELAY_DRIVER
#define STM32F103XX_DELAY_DRIVER



#include "../drivers/Inc/stm32f103xx.h"
#include "../Inc/user_define.h"


void SysTick_init(uint32_t sys_clk_MHz);
void delay_ms_SysTick(uint32_t ms);
void delay_us_SysTick(uint32_t ms);
void delay_cycle_CPU(uint32_t CPU_clock_cycle);
void delay_ms_C_VolatileLoop(uint32_t ms);
void delay_ms_asm(uint32_t ms);


#endif
