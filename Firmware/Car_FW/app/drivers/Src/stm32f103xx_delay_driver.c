#include "../drivers/Inc/stm32f103xx_delay_driver.h"


static uint32_t g_sys_clk_MHz = 72;


void SysTick_init(uint32_t sys_clk_MHz)
{
	g_sys_clk_MHz = sys_clk_MHz;	//	Save configuration to a var (but deliver it to reg when call delay_ms(...))

	SYSTICK->STK_CTRL |= (1UL << SYSTICK_CLKSOURCE_OFFSET);	//	Use AHB as CLKsource
}

void delay_ms_SysTick(uint32_t ms)
{
	for(uint32_t i = 0; i < ms; i++)
	{
		/*	CPU uses AHB (Processor CLK), SysTick also use AHB as CLKSOURCE, so:
		 * 	1 SysTick (HW count) = 1 CPU Cycle, if CLKSOURCE = 1 (AHB)
		 * 	1 SysTick (HW count) = 8 CPU Cycle, if CLKSOURCE = 0 (AHB/8)
		 *
		 * 	f_AHB = g_sys_clk_MHz
		 * 	CPU uses AHB => f_CLK(CPU) = f_AHB = g_sys_clk_MHz
		 *
		 * 	CLKSOURCE = 1:	f_SysTick = f_AHB = g_sys_clk_MHz
		 * 	CLKSOURCE = 0:	f_SysTick = f_AHB/8 = g_sys_clk_MHz/8
		 *
		 * 	if systick_init(uint32_t sys_clk_MHz = 72) => f_AHB = 72MHz
		 *	=>	f_CLK(CPU) = 72MHz
		 *	and f_Systick = 72MHz if CLKSOURCE=1
		 *	=> in 1s, we have 72x10^6 ticks
		 *
		 *	=> in 1ms, we have 72x10^6 x 10x10^(-3) = 72x10_3 = 72.000 ticks
		 */
		SYSTICK->STK_LOAD = (g_sys_clk_MHz * 1000UL) - 1UL;	//LOAD=71.999 -> Store value in LOAD to VAL when ENABLE=1 or the counter reaches 0.
		SYSTICK->STK_VAL = 0UL;	//	Contains the current value of the SysTick counter. Store any value to reset this register
		SYSTICK->STK_CTRL |= (1 << SYSTICK_ENABLE_OFFSET);	//count from (SYSTICK->STK_LOAD) to 0

		//	4.5.1	SysTick control and status register (STK_CTRL)
		//	Now we read SYSTICK->STK_CTRL to clear COUNTFLAG bit to 0 (by Hardware)
		while(!(SYSTICK->STK_CTRL & (1UL << SYSTICK_COUNTFLAG_OFFSET)));	// in order to know that counter reaches 0 (because COUNTFLAG=1)
	}
	SYSTICK->STK_CTRL &= ~(1UL << SYSTICK_ENABLE_OFFSET);	//	Counter OFF after done
}

/*	AHB = 72MHz
 *	f_SysTick = f_CLK(SysTick) = f_AHB = 72MHz
 * 	=> 	1s	:	72x10^6 Ticks
 * 		1us	:	?
 *	=> ? = 72x10^6 x 10^(-6) / 1	=	72 Ticks
 *	In conclusion, we have 72 Ticks/ 1us
 */
void delay_us_SysTick(uint32_t us)
{
	/*	CPU uses AHB (Processor CLK), SysTick also use AHB as CLKSOURCE, so:
	 * 	1 SysTick (HW count) = 1 CPU Cycle, if CLKSOURCE = 1 (AHB)
	 * 	1 SysTick (HW count) = 8 CPU Cycle, if CLKSOURCE = 0 (AHB/8)
	 *
	 * 	f_AHB = g_sys_clk_MHz
	 * 	CPU uses AHB => f_CLK(CPU) = f_AHB = g_sys_clk_MHz
	 *
	 * 	CLKSOURCE = 1:	f_SysTick = f_AHB = g_sys_clk_MHz
	 * 	CLKSOURCE = 0:	f_SysTick = f_AHB/8 = g_sys_clk_MHz/8
	 *
	 * 	if systick_init(uint32_t sys_clk_MHz = 72) => f_AHB = 72MHz
	 *	=>	f_CLK(CPU) = 72MHz
	 *	and f_Systick = 72MHz if CLKSOURCE=1
	 *	=> in 1s, we have 72x10^6 ticks
	 *
	 *	=> in 1us, we have 72x10^6 x 1x10^(-6) = 72 ticks
	 */
	SYSTICK->STK_LOAD = g_sys_clk_MHz * us - 1UL;	//	Store value in LOAD to VAL when ENABLE=1 or the counter reaches 0.
	SYSTICK->STK_VAL = 0UL;	//	Contains the current value of the SysTick counter. Store any value to reset this register
	SYSTICK->STK_CTRL |= (1 << SYSTICK_ENABLE_OFFSET);	//count from (SYSTICK->STK_LOAD) to 0

	//	4.5.1	SysTick control and status register (STK_CTRL)
	//	Now we read SYSTICK->STK_CTRL to clear COUNTFLAG bit to 0 (by Hardware)
	while(!(SYSTICK->STK_CTRL & (1UL << SYSTICK_COUNTFLAG_OFFSET)));	// in order to know that counter reaches 0 (because COUNTFLAG=1)
	SYSTICK->STK_CTRL &= ~(1UL << SYSTICK_ENABLE_OFFSET);	//	Counter OFF after done
}

void delay_cycle_CPU(uint32_t CPU_clock_cycle)
{
	for(volatile uint32_t i = 0; i < CPU_clock_cycle; i++);
}

void delay_ms_C_VolatileLoop(uint32_t ms)
{
	for(volatile uint32_t i = 0; i < ms * USER_SYSTEM_CLOCK_IN_MHZ * 100; i++);
}

void delay_ms_asm(uint32_t ms)
{
    for(uint32_t i = 0; i < ms; i++)
    {
        __asm volatile (
            "mov	r0, %0     \n\t" //	r0 <- (USER_SYSTEM_CLOCK_IN_MHZ * 1000 / 3)
            "1:             \n\t"
            "subs	r0, r0, #1\n\t" //	1 cycle
            "bne	1b         \n\t" //	2 cycles
            :
            : "r" (USER_SYSTEM_CLOCK_IN_MHZ * 1000UL / 3UL)
            : "r0", "cc"
        );
    }
}

