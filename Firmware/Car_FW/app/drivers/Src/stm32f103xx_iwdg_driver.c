/*
 * stm32f103xx_iwdg_driver.c
 *
 *  Created on: Oct 25, 2026
 *      Author: Quan
 */

#include "../drivers/Inc/stm32f103xx_iwdg_driver.h"


	/*	Independent Watchdog Configuration
	 *
	 * 	references:	RM0008 Rev 21 — Chapter 19.3.1 Hardware watchdog
	 * 				RM0008 Rev 21 — Chapter 19.4.1: Key register (IWDG_KR)
	 * 				RM0008 Rev 21 — Chapter 19.3.2: Register access protection
	 * 				RM0008 Rev 21 — Chapter 19.3: IWDG functional description
	 * 																							*/
void IWDG_init(IWDG_Handle_t *pIWDGHandle)
{
	/*	"If the “Hardware watchdog” feature is enabled through the device option bits,
	 * 	the watchdog is automatically enabled at power-on, and will generate a reset
	 * 	unless the Key register is written by the software before the counter reaches end of count"
	 *
	 *	ref:	RM0008 Rev 21 — 19.3.1 Hardware watchdog
	 *																					*/

	/*	"Writing the key value CCCCh starts the watchdog (except if the hardware watchdog option is selected)."
	 *
	 *	ref:	RM0008 Rev 21 — Chapter 19.4.1: Key register (IWDG_KR)
	 *																					*/
	pIWDGHandle->pIWDGx->KR |= (0xCCCC << IWDG_KR_KEY_OFFSET);	//	Starts the Independent Watchdog

	/*	"Writing the key value 5555h to enable access to the IWDG_PR and IWDG_RLR registers (see Section 19.3.2)
	 *
	 * 	ref:	RM0008 Rev 21 — Chapter 19.4.1: Key register (IWDG_KR)
	 * 																					*/

	/*	"Write access to the IWDG_PR and IWDG_RLR registers is protected.
	 * 	To modify them, first write the code 0x5555 in the IWDG_KR register"
	 *
	 * 	ref:	RM0008 Rev 21 — Chapter 19.3.2: Register access protection				*/
	pIWDGHandle->pIWDGx->KR |= (0x5555 << IWDG_KR_KEY_OFFSET);	//	Writes key to modify IWDG_PR and IWDG_RLR registers

	/*	"They are written by software to select the prescaler divider feeding the counter clock.
	 * 	PVU bit of IWDG_SR must be reset in order to be able to change the prescaler divider.
	 *	000: divider /4
	 * 	001: divider /8
	 * 	010: divider /16
	 * 	011: divider /32
	 * 	100: divider /64
	 * 	101: divider /128
	 * 	110: divider /256
	 * 	111: divider /256"
	 *
	 * 	ref:	RM0008 Rev 21 — Chapter 19.4.2: Prescaler register (IWDG_PR)				*/
	pIWDGHandle->pIWDGx->PR |= (pIWDGHandle->IWDG_Config.IWDG_Prescaler & 0x07);	//	Maximum 3 bit -> Use  111 bit mask

	/*	"The watchdog counter counts down from this value"
	 *
	 * 	ref:	RM0008 Rev 21 — Chapter 19.4.3: Reload register (IWDG_RLR)
	 * 																				*/
	pIWDGHandle->pIWDGx->RLR |= (pIWDGHandle->IWDG_Config.IWDG_Reload & 0x0FFF);	//	Maximum 12 bit -> Use 0x0FFF bit mask

	/*	"This bit is set by hardware to indicate that an update of the reload value is ongoing"
	 *
	 * 	ref: 	RM0008 Rev 21 — Chapter 19.4.4: Status register (IWDG_SR)\Bit 1 RVU
	 * 			RM0008 Rev 21 — Chapter 19.4.4: Status register (IWDG_SR)\Bit 0 PVU
	 * 																				*/

	/*	"it is mandatory to wait until RVU bit is reset before changing the reload value and to wait until PVU bit is reset
	 * 	before changing the prescaler value."
	 *
	 * 	ref:	RM0008 Rev 21 — Chapter 19.4.4: Status register (IWDG_SR)\Note
	 * 																														*/
	while(pIWDGHandle->pIWDGx->SR & ((1 << IWDG_SR_PVU_OFFSET) | (1 << IWDG_SR_RVU_OFFSET)));	//	Wait until PVU and RVU are 0

	/*	"Whenever the key value 0xAAAA is written in the IWDG_KR register,
	 * 	the IWDG_RLR value is reloaded in the counter and the watchdog reset is prevented."
	 *
	 * 	ref:	RM0008 Rev 21 — Chapter 19.3: IWDG functional description
	 * 																														*/
	pIWDGHandle->pIWDGx->KR |= (0xAAAA << IWDG_KR_KEY_OFFSET);
}

void IWDG_init_timeOut_ms(IWDG_Handle_t *pIWDGHandle, uint32_t timeout_ms)
{
	/*	"These timings are given for a 40 kHz clock but the microcontroller internal RC frequency can vary.
	 * 	Refer to the LSI oscillator characteristics table in the device datasheet for maximum and minimum values."
	 *
	 * 	ref:	RM0008 Rev 21 — Chapter 19.3.3: Debug mode\Note\Table 96. Min/max IWDG timeout period (in ms) at 40 kHz (LSI)(1)
	 * 																														*/

	//	f_LSI / Prescaler_Divider = f_tick(IWDG) => T_tick(IWDG) = Prescaler_Divider / f_LSI = Prescaler_Divider / 40.000 [giây]
	//	T_tick(IWDG) = (Prescaler_Divider / 40.000) x 1000 [ms]
	//	IWDG counter counts down [Reload] times until it reaches 0
	//	=> Timeout [ms] = Reload x T_tick(IWDG)[ms] = Reload x (Prescaler_Divider / 40)
	uint8_t prescaler = IWDG_PRESCALER_64;
	uint32_t divider = 64;

	/*	"000: divider /4
	 * 	001: divider /8
	 * 	010: divider /16
	 * 	011: divider /32
	 * 	100: divider /64
	 * 	101: divider /128
	 *	110: divider /256
	 *	111: divider /256"
	 *
	 * 	ref:	RM0008 Rev 21 — Chapter 19.4.2: Prescaler register (IWDG_PR))
	 * 																														*/

	if (timeout_ms <= 409) {
		prescaler = IWDG_PRESCALER_4;
		divider = 4;
	} else if (timeout_ms <= 819) {
		prescaler = IWDG_PRESCALER_8;
		divider = 8;
	} else if (timeout_ms <= 1638) {
		prescaler = IWDG_PRESCALER_16;
		divider = 16;
	} else if (timeout_ms <= 3276) {
		prescaler = IWDG_PRESCALER_32;
		divider = 32;
	} else if (timeout_ms <= 6553) {
		prescaler = IWDG_PRESCALER_64;
		divider = 64;
	} else if (timeout_ms <= 13107) {
		prescaler = IWDG_PRESCALER_128;
		divider = 128;
	} else {
		prescaler = IWDG_PRESCALER_256;
		divider = 256;
	}

	//	Calculate Reload	(	Reload = Timeout[ms] / (Prescaler_Divider / 40)	)
	uint32_t reload = (timeout_ms * 40) / divider;
	//	Clamp upper lim
	if(reload > 4095)	reload = 4095;

	/*	Config PSC and Reload	*/
	pIWDGHandle->IWDG_Config.IWDG_Prescaler = prescaler;
	pIWDGHandle->IWDG_Config.IWDG_Reload = (uint16_t)reload;

	IWDG_init(pIWDGHandle);
}

void IWDG_refresh(IWDG_Handle_t *pIWDGHandle)
{
	pIWDGHandle->pIWDGx->KR |= (0xAAAA << IWDG_KR_KEY_OFFSET);
}
