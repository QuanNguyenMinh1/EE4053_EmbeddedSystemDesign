/*
 * stm32f103xx_usart_driver.c
 *
 *  Created on: Oct 24, 2026
 *      Author: Quan
 */


#include "../drivers/Inc/stm32f103xx_usart_driver.h"
#include "../drivers/Inc/stm32f103xx_rcc_driver.h"


void USART_periClockControl(USART_RegDef_t *pUSARTx, uint8_t EnableOrDisable)
{
	if(EnableOrDisable == 1)
	{
		if(pUSARTx == USART1)		RCC->APB2ENR |= (1 << RCC_USART1EN_OFFSET);
		else if(pUSARTx == USART2)	RCC->APB1ENR |= (1 << RCC_USART2EN_OFFSET);
		else if(pUSARTx == USART3)	RCC->APB1ENR |= (1 << RCC_USART3EN_OFFSET);
		else if(pUSARTx == UART4)	RCC->APB1ENR |= (1 << RCC_UART4EN_OFFSET);
		else if(pUSARTx == UART5)	RCC->APB1ENR |= (1 << RCC_UART5EN_OFFSET);
	}
	else
	{
		if(pUSARTx == USART1)		RCC->APB2ENR &= ~(1 << RCC_USART1EN_OFFSET);
		else if(pUSARTx == USART2)	RCC->APB1ENR &= ~(1 << RCC_USART2EN_OFFSET);
		else if(pUSARTx == USART3)	RCC->APB1ENR &= ~(1 << RCC_USART3EN_OFFSET);
		else if(pUSARTx == UART4)	RCC->APB1ENR &= ~(1 << RCC_UART4EN_OFFSET);
		else if(pUSARTx == UART5)	RCC->APB1ENR &= ~(1 << RCC_UART5EN_OFFSET);
	}
}


/*			DMA1_Channel3	-	RX (Circular mode)
 * 			DMA1_Channel2	-	TX (Normal mode)					*/
void USART_init(USART_Handle_t *pUSARTHandle)
{
	USART_periClockControl(pUSARTHandle->pUSARTx, 1);

	/*	Config mode TX / RX	*/
	if(pUSARTHandle->USART_config.USART_Mode == USART_MODE_ONLY_TX)
	{
		pUSARTHandle->pUSARTx->CR1 |= (1 << USART_CR1_TE_OFFSET);
	}
	else if(pUSARTHandle->USART_config.USART_Mode == USART_MODE_ONLY_RX)
	{
		pUSARTHandle->pUSARTx->CR1 |= (1 << USART_CR1_RE_OFFSET);
	}
	else if(pUSARTHandle->USART_config.USART_Mode == USART_MODE_TX_RX)
	{
		pUSARTHandle->pUSARTx->CR1 |= (1 << USART_CR1_TE_OFFSET) | (1 << USART_CR1_RE_OFFSET);
	}

	/*	Calculate Baudrate Configuration	*/
	uint32_t pclk = RCC_getPCLK1Value();	//	Assign default value for not wasting machine_cycle in branching

	if(pUSARTHandle->pUSARTx == USART1)		pclk = RCC_getPCLK2Value();

	/*	27.3.4 Fractional baud rate generation
	 * 	baud = f_CK / (16*USARTDIV)
	 *	USARTDIV is an unsigned fixed point number -> coded in the USART_BRR register
	 *	-> seperate USARTDIV into 2 parts: DIV_Mantissa, and DIV_Fraction
	 *	This transformation is: x10, x100, x1000
	 *	However, in terms of storage, a uint32_t variable only stores a value (from 0 to 2^32-1)
	 *	=> USARTDIV < 2^32-1 = 4294967295
	 *	we have: USARTDIV_max = [f_CK_max/(16baud)] x alias_coefficiency_max
	 *	f_CK_max is related to config RCC (max = 72MHz); alias_coefficiency_max is chosen by User
	 *	=> USARTDIV_max = 72MHz/16 x alias_coefficiency_max
	 *	But, 	USARTDIV_max  						< 	4294967295
	 *	So, 	72MHz/16 x alias_coefficiency_max	< 	4294967295
	 *	<=>		alias_coefficiency_max 				< 	954.4372
	 * I choose alias_coefficiency_max = 100
	 *
	 * 	On the other hand, field DIV_Fraction in BRR register is 4-bit field
	 * 	So, "100" is a sweet spot.
	 *
	 *	The formula is shown below:
	*/

//	uint32_t usartdiv = (100 * pclk) / (16 * pUSARTHandle->USART_config.USART_Baudrate);
	uint32_t usartdiv = (25 * pclk) / (4 * pUSARTHandle->USART_config.USART_Baudrate);	//	Using 25/4 instead of 100/16 for faster calculation and avoiding Integer overflow
	//	For example, if we have USARTDIV = 0d25.62 -> usartdiv = USARTDIV * 100 = 2562
	//	-> DIV_Mantissa = (uint32_t)(2562/100) = 25 => mantissa = usartdiv / 100
	//	and DIV_Fraction = 2562 - (25*100) = 62		=> fraction = usartdiv - (mantissa * 100)
	uint32_t mantissa = usartdiv / 100;
	uint32_t fraction = usartdiv - (mantissa * 100);
	//	To store fraction in fraction field of the BRR register, we have to convert it to 4-bit Hex
	//	fraction's range is any value from 0 to 99; 4-bit Hex: from 0 to 15
	// 	transformer: 	(x16/100)
	//	but we have to round the fraction term before finishing rounding it to the the nearest integer number
	//	-> +50 for rounding
	fraction = (fraction * 16) + 50;
	fraction /= 100;

	pUSARTHandle->pUSARTx->BRR = (mantissa << USART_BRR_DIV_MANTISSA_OFFSET) | ((fraction & 0X0F) << USART_BRR_DIV_FRACTION_OFFSET);

	/*	DMA Hardware Stream Configuration
	 *
	 * 	reference:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
	 * 				RM0008 — Chapter 13.3.7: DMA1 request mapping (Table 78)
	 * 				RM0008 — Chapter 27.3.13: USART continuous communication using DMA
	 * 				RM0008 — Chapter 7.3.7:	 AHB peripheral clock enable register (RCC_AHBENR)
	 * 																							*/
	if(pUSARTHandle->USART_config.USART_enableDMA == 1)
	{
		/*	Enable clock for DMA1 (AHB bus)
		 *
		 * 	ref:	RM0008 — Chapter 7.3.7: AHB peripheral clock enable register (RCC_AHBENR)
		 * 																						*/
		RCC->AHBENR |= (1 << RCC_DMA1EN_OFFSET);

		/*	Enable DMA from USART side
		 *
		 * 	ref:	"DMA mode can be enabled for transmission by setting DMAT bit in the USART_CR3 register."
		 *		from RM0008 — Chapter 27.3.13: USART continuous communication using DMA\Transmission using DMA
		 * 																							*/
		pUSARTHandle->pUSARTx->CR3 |= (1 << USART_CR3_DMAT_OFFSET);
		/*	Enable DMA from USART side
		 *
		 * 	ref:	"DMA mode can be enabled for reception by setting the DMAR bit in USART_CR3 register."
		 *		from RM0008 — Chapter 27.3.13: USART continuous communication using DMA\Reception using DMA
		 * 																							*/
		pUSARTHandle->pUSARTx->CR3 |= (1 << USART_CR3_DMAR_OFFSET);

		/*				Config DMA mode for USART3 (A.Circular mode and B.Normal mode)
		 *
		 * 	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
		 * 																							*/
		if(pUSARTHandle->pUSARTx == USART3)
		{
			/*					A. Config DMA_Channel3 USART3_RX (Circular mode)				*/

			/*	Disable the channel to write new configuration
			 *																					*/
			DMA1_Channel3->CCR &= ~(1 << DMA_CCR_EN_OFFSET);

			/*	"1. Set the peripheral register address in the DMA_CPARx register. The data will be
			 *	moved from/ to this address to/ from the memory after the peripheral event."
			 *
			 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
			 *																					*/
			DMA1_Channel3->CPAR = (uint32_t)(&(pUSARTHandle->pUSARTx->DR));

			/*	"2. Set the memory address in the DMA_CMARx register. The data will be written to or
			 * 	read from this memory after the peripheral event."
			 *
			 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
			 *																					*/
			DMA1_Channel3->CMAR = (uint32_t)pUSARTHandle->USART_config.pRxBuffer;

			/*	"3. Configure the total number of data to be transferred in the DMA_CNDTRx register.
			 * 	After each peripheral event, this value will be decremented."
			 *
			 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
			 *																					*/
			DMA1_Channel3->CNDTR = pUSARTHandle->USART_config.rxBuffer_size;

			/*	"4. Configure the channel priority using the PL[1:0] bits in the DMA_CCRx register"
			 *
			 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
			 *																					*/
			DMA1_Channel3->CCR |= (0x2 << DMA_CCR_PL_OFFSET);	//	PL = 10b (High Priority)																				*/

			/*	"5. Configure data transfer direction, circular mode, peripheral & memory incremented
			 * 	mode, peripheral & memory data size, and interrupt after half and/or full transfer in the
			 * 	DMA_CCRx register."
			 *
			 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
			 *																					*/
			DMA1_Channel3->CCR |= (1 << DMA_CCR_MINC_OFFSET);	//	MINC = 1
			DMA1_Channel3->CCR |= (1 << DMA_CCR_CIRC_OFFSET);	//	CIRC = 1 (Circular mode)
			DMA1_Channel3->CCR &= ~(1 << DMA_CCR_DIR_OFFSET);	//	DIR = 0 (RX: Peripheral -> Memory)

			/*	"6. Activate the channel by setting the ENABLE bit in the DMA_CCRx register."
			 *
			 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
			 *																					*/
			DMA1_Channel3->CCR |= (1 << DMA_CCR_EN_OFFSET);



			/*						B. Config DMA_Channel2 USART3_TX (Normal mode)
			 *
			 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
			 *																					*/

			/*	Disable the channel to write new configuration
			 *																					*/
			DMA1_Channel2->CCR &= ~(1 << DMA_CCR_EN_OFFSET);

			/*	"1. Set the peripheral register address in the DMA_CPARx register. The data will be
			 *	moved from/ to this address to/ from the memory after the peripheral event."
			 *
			 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
			 *																					*/
			DMA1_Channel2->CPAR = (uint32_t)(&(pUSARTHandle->pUSARTx->DR));

			/*	"2. Set the memory address in the DMA_CMARx register. The data will be written to or
			 * 	read from this memory after the peripheral event."
			 *
			 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
			 *																					*/
			//	I use many different buffers for TX (txBuffer is not fixed) -> create another function
//			DMA1_Channel2->CMAR = (uint32_t)pUSARTHandle->USART_config.pRxBuffer;//Do this later in USART_TX_DMA();

			/*	"3. Configure the total number of data to be transferred in the DMA_CNDTRx register.
			 * 	After each peripheral event, this value will be decremented."
			 *
			 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
			 *																					*/
			//	I use many different buffers for TX -> len is not a fixed value	-> create another function
//			DMA1_Channel2->CNDTR = pUSARTHandle->USART_config.rxBuffer_size;//Do this later in USART_TX_DMA();

			/*	"4. Configure the channel priority using the PL[1:0] bits in the DMA_CCRx register"
			 *
			 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
			 *																					*/
			DMA1_Channel2->CCR |= (0x2 << DMA_CCR_PL_OFFSET);	//	PL = 10b (High Priority)																				*/

			/*	"5. Configure data transfer direction, circular mode, peripheral & memory incremented
			 * 	mode, peripheral & memory data size, and interrupt after half and/or full transfer in the
			 * 	DMA_CCRx register."
			 *
			 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
			 *																					*/
			DMA1_Channel2->CCR |= (1 << DMA_CCR_MINC_OFFSET);	//	MINC = 1
			DMA1_Channel2->CCR &= ~(1 << DMA_CCR_CIRC_OFFSET);	//	CIRC = 0 (Normal mode)
			DMA1_Channel2->CCR |= (1 << DMA_CCR_DIR_OFFSET);	//	DIR = 1 (TX: Memory -> Peripheral)

			/*	"6. Activate the channel by setting the ENABLE bit in the DMA_CCRx register."
			 *
			 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
			 *																					*/
			//	I dont always transmit message -> Just enable when really need to transmit
//			DMA1_Channel2->CCR |= DMA_CCR_EN_OFFSET;	//	Do this later in USART_TX_DMA();
		}
	}

	/* Xóa cờ lỗi rác ORE/FE/NE trước khi Bật USART */
	(void)pUSARTHandle->pUSARTx->SR;
	(void)pUSARTHandle->pUSARTx->DR;
	/*	Enable USART module after configuration's done	*/
	pUSARTHandle->pUSARTx->CR1 |= (1 << USART_CR1_UE_OFFSET);
}


void USART_cmd(USART_RegDef_t *pUSARTx, uint8_t EnableOrDisable)
{
	if(EnableOrDisable == 1)	pUSARTx->CR1 |= (1 << USART_CR1_UE_OFFSET);
	else						pUSARTx->CR1 &= ~(1 << USART_CR1_UE_OFFSET);
}


void USART_TX_DMA(USART_Handle_t *pUSARTx, uint8_t *pTxBuffer, uint16_t len)
{
	if(pUSARTx->pUSARTx == USART3)
	{
		/*	"In order to reload a new number of data items to be transferred into the DMA_CNDTRx register,
		 * the DMA channel must be disabled."
		 *
		 *	ref:	RM0008 — Chapter 13.3.3: DMA channels
		 *																					*/
		DMA1_Channel2->CCR &= ~(1 << DMA_CCR_EN_OFFSET);

		/*	"2. Set the memory address in the DMA_CMARx register. The data will be written to or
		 * 	read from this memory after the peripheral event."
		 *
		 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
		 *																					*/
		DMA1_Channel2->CMAR = (uint32_t)pTxBuffer;	//	"Do this later in USART_TX_DMA();" - from USART_init()

		/*	"3. Configure the total number of data to be transferred in the DMA_CNDTRx register.
		 * 	After each peripheral event, this value will be decremented."
		 *
		 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
		 *																					*/
		DMA1_Channel2->CNDTR = len;	//	"Do this later in USART_TX_DMA();" - from USART_init()

		/*	"As soon as the channel is enabled, it can serve any DMA request from the peripheral
		 * 	connected on the channel. Once half of the bytes are transferred, the half-transfer flag (HTIF) is set
		 * 	and an interrupt is generated if the Half-Transfer Interrupt Enable bit (HTIE) is set.
		 * 	At the end of the transfer, the Transfer Complete Flag (TCIF) is set
		 * 	and an interrupt is generated if the Transfer Complete Interrupt Enable bit (TCIE) is set."
		 *
		 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
		 *																					*/
		DMA1->IFCR |= (1 << DMA_IFCR_CTCIF2_OFFSET);	//	Clears the corresponding Transfer Complete Clear Flag (TCIF) in the DMA_ISR register


		/*	"6. Activate the channel by setting the ENABLE bit in the DMA_CCRx register."
		 *
		 *	ref:	RM0008 — Chapter 13.3.3: DMA channels\Channel configuration procedure
		 *																					*/
		DMA1_Channel2->CCR |= (1 << DMA_CCR_EN_OFFSET);	//	"Do this later in USART_TX_DMA();" - from USART_init()
	}
}


/*							Return current pointer in Ring Buffer (RX)						*/
uint16_t USART_RX_getHeadIndex(USART_Handle_t *pUSARTHandle)
{
	if(pUSARTHandle->pUSARTx == USART3)
	{
		/*	"Bits 15:0 NDT[15:0]: Number of data to transfer (0 up to 65535).
		 * 	This register can only be written when the channel is disabled.
		 * 	Once the channel is enabled, this register is read-only, indicating the remaining bytes to be transmitted.
		 * 	This register decrements after each DMA transfer."
		 *
		 *	ref:	RM0008 Rev 21 — Chapter 13.4.4: DMA channel x number of data register (DMA_CNDTRx)
		 *																									*/

		/*	"In circular mode, after the last transfer, the DMA_CNDTRx register is automatically reloaded
		 * 	with the initially programmed value."
		 *
		 *	ref:	RM0008 Rev 21 — Chapter 13.3.3: DMA channels\Pointer incrementation\Note
		 *																									*/

		return (pUSARTHandle->USART_config.rxBuffer_size - (uint16_t)DMA1_Channel3->CNDTR);
	}
	return 0;
}


