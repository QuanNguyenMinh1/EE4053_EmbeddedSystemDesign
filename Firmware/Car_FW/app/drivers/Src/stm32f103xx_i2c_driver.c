#include "../drivers/Inc/stm32f103xx_i2c_driver.h"
#include "../drivers/Inc/stm32f103xx_rcc_driver.h"

uint8_t i2c_flag_timeOut = 0;


void I2C_init(I2C_Handle_t *pI2CHandle)
{
	uint32_t temp_reg = 0;


	/*	For safety	*/
	if (pI2CHandle->I2C_config.I2C_SCLSpeed == 0)
	{
		pI2CHandle->I2C_config.I2C_SCLSpeed = I2C_SCL_SPEED_STANDARD; // 100000 Hz
	}

	pI2CHandle->pI2Cx->CR1 &= ~(1 << I2C_PE_OFFSET);

	/*	Config APB1 Clock	*/
	uint32_t pclk1_freq = RCC_getPCLK1Value() / 1000000UL; // Đơn vị: MHz

	temp_reg = pI2CHandle->pI2Cx->CR2;
	temp_reg &= ~(0x3F);                   // Clear old 6-bit FREQ
	temp_reg |= (pclk1_freq & 0x3F);       // write new FREQ configuration
	pI2CHandle->pI2Cx->CR2 = temp_reg;

	// bit 14 should always be kept at 1 by Software
	temp_reg = (1 << 14);	//	refer 26.6.3 I2C Own address register 1 (I2C_OAR1)
	temp_reg |= (pI2CHandle->I2C_config.I2C_deviceAddress << I2C_ADD_OFFSET);
	pI2CHandle->pI2Cx->OAR1 = temp_reg;

	/*	Config CCR value	*/
	uint16_t ccr_val = 0;
	temp_reg = 0;

	if (pI2CHandle->I2C_config.I2C_SCLSpeed <= I2C_SCL_SPEED_STANDARD)
	{
		//	Standard Mode (<= 100kHz) @ bit14 = 0 (Duty = 0)
		//	T_SCL = T_high + T_low = CCR x T_PCLK1 + CCR x T_PCLK1 = 2 x CCR x T_PCLK1
		//	1/f_SCL = 2 x CCR x 1/f_PCLK1	=> CCR = f_PCLK1 / (2 x f_SCL)
		ccr_val = RCC_getPCLK1Value() / (2 * pI2CHandle->I2C_config.I2C_SCLSpeed);
		temp_reg |= (ccr_val & 0xFFF);		//	CCR[11:0]	-	these 12 bits will determine f_SCL (I2C_SCLSpeed)
	}
	else
	{
		//	Fast Mode (400kHz) - Duty 2:1
		//	T_SCL = T_high + T_low = CCR x T_PCLK1 + 2 x CCR x T_PCLK1 = 3 x CCR x T_PCLK1
		//	1/f_SCL = 3 x CCR x 1/f_PCLK1	=> CCR = f_PCLK1 / (3 x f_SCL)
		temp_reg |= (1 << I2C_FS); 	//	Bit F/S = 1
		ccr_val = RCC_getPCLK1Value() / (3 * pI2CHandle->I2C_config.I2C_SCLSpeed);
		temp_reg |= (ccr_val & 0xFFF);		//	CCR[11:0]	-	these 12 bits will determine f_SCL (I2C_SCLSpeed)
	}
	pI2CHandle->pI2Cx->CCR = temp_reg;

	/*	Config T_rise
	 * 	T_rise = (T_rise_max / T_PCLK1) + 1 = T_rise_max x f_PCLK1 + 1
	 * */
	if(pI2CHandle->I2C_config.I2C_SCLSpeed <= I2C_SCL_SPEED_STANDARD)
	{
		//	"in Sm mode, the maximum allowed SCL rise time is 1000 ns" (ref: RM0008 Rev 21, page 783)
		//	T_rise = T_rise_max x f_PCLK1 + 1 = 1000x10^(-9) x pclk1_freq_in_MHz + 1 = 1000x10^(-9) x pclk1_freq x 1000000 + 1
		//	T_rise = 1000 x 10^(-3) x pclk1_freq + 1 = pclk1_freq + 1
		pI2CHandle->pI2Cx->TRISE = (pclk1_freq + 1) & 0x3F;
	}
	else
	{
		//	Fast-mode (400kHz): T_rise_max = 300 ns (ref: "UM10204: I2C-bus specification and user manual" (Philips/NXP))
		//	T_rise = T_rise_max x f_PCLK1 + 1 = 300x10^(-9) x pclk1_freq_in_MHz + 1 = 300x10^(-9) x pclk1_freq x 1000000 + 1
		//	T_rise = 300 x 10^(-3) x pclk1_freq + 1 = (300 / 1000) x pclk1_freq + 1
		pI2CHandle->pI2Cx->TRISE = ((300U * pclk1_freq) / 1000U + 1) & 0x3F;
	}


	/*	Prepare ACK bit	& Enable I2C	*/
	temp_reg = pI2CHandle->pI2Cx->CR1;
	temp_reg &= ~(1 << I2C_ACK_OFFSET);	// Clear old configuration
	temp_reg |= (pI2CHandle->I2C_config.I2C_ACKControl << I2C_ACK_OFFSET);	// shift I2C_ACK_ENABLE to the left unitl it reaches righ position
	pI2CHandle->pI2Cx->CR1 = temp_reg;	//	save to CR1 register

	pI2CHandle->pI2Cx->CR1 |= (1 << I2C_PE_OFFSET);	//  I2C Peripheral Enable

}

void I2C_masterTxData_7bit(I2C_RegDef_t *pI2Cx, uint8_t *pTxBuf, uint8_t len, uint8_t slaveAddress)
{
	/*
	 * 	From EV5 to EV9: Refered Figure 273. Transfer sequence diagram for master transmitter
	*/

	uint32_t timeOut_val = 0;

	/*	EV5	start	*/
	pI2Cx->CR1 |= (1 << I2C_START_OFFSET);
	// 	26.6.6 I2C Status register 1 (I2C_SR1)
	//	bit0 = 1 when Start condition generated
	timeOut_val = USER_I2C_TIMEOUT_VALUE;
	while(!(pI2Cx->SR1 & (1 << I2C_SB_OFFSET)))	//check if start is sent
	{
		//	Timeout Handle
		if(--timeOut_val == 0)
		{
			i2c_flag_timeOut = 1;

			return;
		}
	}
	/*	Address	*/
	uint8_t data = slaveAddress;
	uint8_t message = (data << 1) & ~(1UL);		// message = data + bit Write (=0)
	pI2Cx->DR = message;
	/*	EV5	end	*/


	/*	EV6	start	*/
	timeOut_val = USER_I2C_TIMEOUT_VALUE;
	while(!(pI2Cx->SR1 & (1 << I2C_ADDR_OFFSET)))	// check if address is sent (end of transmission AND rx ACK from Slave)
	{
		//	Timeout Handle
		if(--timeOut_val == 0)
		{
			i2c_flag_timeOut = 1;
			return;
		}
	}
	uint32_t dummy = pI2Cx->SR1;
	dummy = pI2Cx->SR2;
	(void)dummy;
	/*	EV6 end	*/

	/*	EV8_1 start	*/
	for (uint32_t i = 0; i < len; i++)
	{
		while(!(pI2Cx->SR1 & (1 << I2C_TxE_OFFSET)));	// check if Data Register is empty
		//	Clear by write Data1 in DR
		pI2Cx->DR = *pTxBuf;
	/*	EV8_1 end	*/
		pTxBuf++;			// shift 8-bit to reach the next data byte
	}


	/*	EV8_2 start	*/
	while(!(pI2Cx->SR1 & (1 << I2C_TxE_OFFSET)));	// check if Data Register is empty

	timeOut_val = USER_I2C_TIMEOUT_VALUE;
	while(!(pI2Cx->SR1 & (1 << I2C_BTF_OFFSET)))	// check if Shift Register transmitted completely
	{
		//	Timeout Handle
		if(--timeOut_val == 0)
		{
			i2c_flag_timeOut = 1;
			return;
		}
	};

	pI2Cx->CR1 |= (1 << I2C_STOP_OFFSET);			// Send STOP condition
	/*	EV8_2 end	*/
}

void I2C_masterRxData_7bit(I2C_RegDef_t *pI2Cx, uint8_t *pRxBuf, uint8_t len, uint8_t slaveAddress)
{
	/*	From EV5 to EV6: Refered Figure 274. Method 1: transfer sequence diagram for master receiver,
	 *	Figure 275. Method 2: transfer sequence diagram for master receiver when N>2
	 * */
	uint32_t timeOut_val = 0;


	/*	EV5	(both methods) start	*/
	pI2Cx->CR1 |= (1 << I2C_START_OFFSET);
	// 	26.6.6 I2C Status register 1 (I2C_SR1)
	//	bit 0 = 1 when Start condition generated
	timeOut_val = USER_I2C_TIMEOUT_VALUE;
	while(!(pI2Cx->SR1 & (1 << I2C_SB_OFFSET)))	//check if start is sent
	{
		//	Timeout Handle
		if(--timeOut_val == 0)
		{
			i2c_flag_timeOut = 1;
			return;
		}
	}
	/*	Address	*/
	uint8_t data = slaveAddress;
	uint8_t message = (data << 1) | 1UL;		// message = data + bit Read (=1)
	pI2Cx->DR = message;
	/*	EV5	(both methods) end	*/


	/*	EV6	(both methods) start*/
	timeOut_val = USER_I2C_TIMEOUT_VALUE;
	while(!(pI2Cx->SR1 & (1 << I2C_ADDR_OFFSET)))	// check if address is sent (end of transmission AND rx ACK from Slave)
	{
		//	Timeout Handle
		if(--timeOut_val == 0)
		{
			i2c_flag_timeOut = 1;
			return;
		}
	}
	//	rx ACK from Slave -> HARDWARE set ADDR=1 -> SCL = LOW until SW clear ADDR flag -> Slave may write 1 bit on SDA bus but this bit will be seen as dead data
	//	Idea of ST - Clock Stretching: freeze bus for CPU to prepare (N)ACK, DMA configuration) before rx data on SDA bus.



	if(len == 1)
	{
		/*	Reset ACK bit to inform Master RECEIVED ENOUGH data (by sending ACK bit to Slave) -> then clear ADDR flag	*/
		// 	Reset ACK bit to ignore 2nd Byte
		pI2Cx->CR1 &= ~(1 << I2C_ACK_OFFSET);
		//	Idea: Loose SCL bus -> then SCL bus will BE PULLED TO +VCC due to pull-up resistor (return CLK bus to normal state).
		//	Action: Clear ADRR bit by reading SR1 register followed reading SR2
		uint32_t dummy = pI2Cx->SR1;
		dummy = pI2Cx->SR2;
		(void)dummy;
	/*	EV6	(both methods) end	*/


	/*	EV6_1 (Figure 274. Method 1) start
	 * 	EV6_1: Received only 1 byte
	 * 	There is no flag -> must write code to handle
	 * */

		/*	Transmit STOP condition	*/
		// STOP = 1: Stop generation after the current byte transfer or after the current Start condition is sent.
		pI2Cx->CR1 |= (1 << I2C_STOP_OFFSET);
	/*	EV6_1 (Figure 274. Method 1) end	*/


		/*	EV7 (Figure 274. Method 1) start	*/
		timeOut_val = USER_I2C_TIMEOUT_VALUE;
		while(!(pI2Cx->SR1 & (1 << I2C_RxNE_OFFSET)))	// check if Data Register Not Empty (RxNE=1)
		{
			//	Timeout Handle
			if(--timeOut_val == 0)
			{
				i2c_flag_timeOut = 1;
				return;
			}
		}
		// Data Register Not Empty <=> DR register has data -> save data
		*pRxBuf = (uint8_t)pI2Cx->DR;	// read DR 8-bit register to SAVE data to pRxBuf in order to CLEAR RxNE=1
		/*	EV7 (Figure 274. Method 1) end	*/
	}

	else if(len > 1)
	{
		//	a message from Slave includes Data + ACK (+ Stop)
		//	-> ACK bit MUST BE '1' to inform that Master HASN'T RECEIVED ENOUGH data
		pI2Cx->CR1 |= (1 << I2C_ACK_OFFSET);
		//	Loose SCL bus -> then SCL bus will BE PULLED TO +VCC due to pull-up resistor (return CLK bus to normal state).
		//	Action: Clear ADRR bit by reading SR1 register followed reading SR2
		uint32_t dummy = pI2Cx->SR1;
		dummy = pI2Cx->SR2;
		(void)dummy;
	/*	EV6	(both methods) end	*/


		for(uint32_t i = len; i > 0; i--)
		{
	/*	EV7 (Figure 275. Method 2) start
	 * 	EV7: Received N byte, N>2
	 * 	There is no flag -> must write code to handle
	 * */
	// Data procedure
			timeOut_val = USER_I2C_TIMEOUT_VALUE;
			while(!(pI2Cx->SR1 & (1 << I2C_RxNE_OFFSET)))	// check if Data Register Not Empty (RxNE=1)
			{
				//	Timeout Handle
				if(--timeOut_val == 0)
				{
					i2c_flag_timeOut = 1;
					return;
				}
			}
	/*	EV7 (Figure 275. Method 2) end	*/


	/*	EV7_2 (Figure 275. Method 2) start
	 * 		STOP Procedure
	 * */
			if(i == 2)
			{
				//	Clear ACK flag to inform that Master RECEIVED ENOUGH data (by sending NACK bit (ACK=0) to Slave)
				pI2Cx->CR1 &= ~(1 << I2C_ACK_OFFSET);
				//	Transmit STOP condition to Slave
				pI2Cx->CR1 |= (1 << I2C_STOP_OFFSET);
			}
			//	Save data to RxBuffer (byte to byte)
			*pRxBuf = (uint8_t)pI2Cx->DR;
			pRxBuf++;	//	Has just received 1 byte -> shift Buffer's address to 8 bit (1 byte)
	/*	EV7_2 (Figure 275. Method 2) stop	*/
		}
	}

	/*	EV9	- ONLY FOR 10-bit I2C	(both methods) start	*/
	/*	EV9	- ONLY FOR 10-bit I2C	(both methods) stop	*/


	/*	Set ACK=1 to continue next transmission	*/
	pI2Cx->CR1 |= (1 << I2C_ACK_OFFSET);
}







/* Đọc N-byte từ thanh ghi bất kỳ của I2C Slave */
void I2C_readReg(I2C_RegDef_t *pI2Cx, uint8_t slaveAddr, uint8_t regAddr, uint8_t *pRxBuf, uint8_t len)
{
    // Bước 1: Gửi địa chỉ thanh ghi muốn đọc sang Slave
    I2C_masterTxData_7bit(pI2Cx, &regAddr, 1, slaveAddr);

    // Bước 2: Nhận N byte dữ liệu trả về
    I2C_masterRxData_7bit(pI2Cx, pRxBuf, len, slaveAddr);
}

/* Ghi N-byte dữ liệu vào thanh ghi bất kỳ của I2C Slave */
void I2C_writeReg(I2C_RegDef_t *pI2Cx, uint8_t slaveAddr, uint8_t regAddr, uint8_t *pTxBuf, uint8_t len)
{
    // Gom [regAddr, data_0, data_1, ...] thành 1 mảng để bắn liên tục trong 1 khung Tx
    uint8_t buffer[len + 1];
    buffer[0] = regAddr;
    for (uint8_t i = 0; i < len; i++)
    {
        buffer[i + 1] = pTxBuf[i];
    }

    I2C_masterTxData_7bit(pI2Cx, buffer, len + 1, slaveAddr);
}

/* Ghi 1 byte duy nhất vào thanh ghi (Hàm tiện ích tiện lợi) */
void I2C_writeReg8(I2C_RegDef_t *pI2Cx, uint8_t slaveAddr, uint8_t regAddr, uint8_t val)
{
    uint8_t tx_buf[2] = {regAddr, val};
    I2C_masterTxData_7bit(pI2Cx, tx_buf, 2, slaveAddr);
}

void I2C1_clearBus(void)
{
    // 1. Tắt ngoại vi I2C1
    I2C1->CR1 &= ~(1 << I2C_PE_OFFSET);

    // 2. Chuyển tạm PB8 (SCL) và PB9 (SDA) sang GPIO Output Open-Drain 10MHz (CNF=01, MODE=01 -> 0x5)
    GPIOB->CRH &= ~((0xF << 0) | (0xF << 4)); // Clear PB8, PB9
    GPIOB->CRH |=  ((0x5 << 0) | (0x5 << 4)); // General Purpose Open-Drain

    // Kéo cả 2 chân lên HIGH
    GPIOB->ODR |= (1 << 8) | (1 << 9);

    // 3. Nhấp nháy SCL 9 lần để ép Slave (BNO055) nhả đường SDA
    for (int i = 0; i < 9; i++)
    {
        GPIOB->ODR &= ~(1 << 8); // SCL = LOW
        for (volatile int d = 0; d < 100; d++);

        GPIOB->ODR |= (1 << 8);  // SCL = HIGH
        for (volatile int d = 0; d < 100; d++);
    }

    // 4. Tạo tín hiệu STOP thủ công: SDA chuyển từ LOW lên HIGH trong khi SCL đang HIGH
    GPIOB->ODR &= ~(1 << 9); // SDA = LOW
    for (volatile int d = 0; d < 100; d++);
    GPIOB->ODR |= (1 << 8);  // SCL = HIGH
    for (volatile int d = 0; d < 100; d++);
    GPIOB->ODR |= (1 << 9);  // SDA = HIGH
    for (volatile int d = 0; d < 100; d++);

    // 5. Cấu hình trả PB8, PB9 về lại Alternate Function Open-Drain 2MHz (CNF=11, MODE=10 -> 0xE) cho I2C1
    GPIOB->CRH &= ~((0xF << 0) | (0xF << 4));
    GPIOB->CRH |=  ((0xE << 0) | (0xE << 4));
}
