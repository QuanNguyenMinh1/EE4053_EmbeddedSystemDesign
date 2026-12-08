/*
 * lcd1602_i2c.c
 *
 *  Created on: Nov 7, 2026
 *      Author: Quan
 */


#include "../devices/Inc/lcd1602_i2c.h"




static void lcd_delay_ms(uint32_t ms)
{
    for (volatile uint32_t i = 0; i < ms * USER_SYSTEM_CLOCK_IN_MHZ * 100U; i++);
}

static void lcd_write_i2c(lcd1602_handle_t *pLCD, uint8_t data)
{
	uint8_t tx_data = data | pLCD->backLight_mask;

	I2C_masterTxData_7bit(pLCD->pI2Cx, &tx_data, 1, pLCD->dev_addr);
}

// Tạo xung kích Enable (EN) để LCD chốt dữ liệu 4-bit (4 BITS: DATA7(MSB)|DATA6|DATA5|DATA4)
static void lcd_send_nibble(lcd1602_handle_t *pLCD, uint8_t nibble, uint8_t rs)	//	rs=0: Choose CMD reg, rs=1: Choose data reg
{
	//	<=> 			[DATA7(MSB)|DATA6|DATA5|DATA4|BACKLIGHT|EN|R/W|RS]
	uint8_t data = nibble & 0xF0;
	data |= rs;

	/*	Create EN PULSE to lock data	 */
	lcd_write_i2c(pLCD, data);
	for (volatile int i = 0; i < 200; i++);
	//	Rising Edge	(EN = 1)
	lcd_write_i2c(pLCD, data | (1 << LCD1602_EN_OFFSET));
	for (volatile int i = 0; i < 500; i++); // Pulse width > 450ns
	//	Falling Edge (EN = 0)
	lcd_write_i2c(pLCD, data & ~(1 << LCD1602_EN_OFFSET));
	for (volatile int i = 0; i < 500; i++); // Pulse width > 450ns
}

//	Send 1 byte = Send 2 nibbles continuosly
void lcd_send_byte(lcd1602_handle_t *pLCD, uint8_t byte, uint8_t rs)	//	rs=0: Choose CMD reg, rs=1: Choose data reg
{
	uint8_t high_nibble = byte & 0xF0;
	uint8_t low_nibble = (byte << 4) & 0xF0;

	lcd_send_nibble(pLCD, high_nibble, rs);
	lcd_send_nibble(pLCD, low_nibble, rs);
}

void lcd_send_cmd(lcd1602_handle_t *pLCD, uint8_t cmd)	//	rs always = 0: Always choose CMD register
{
	lcd_send_byte(pLCD, cmd, 0 << LCD1602_RS_OFFSET);

	if(cmd == LCD1602_CLEAR_DISPLAY_SCREEN || cmd == LCD1602_RETURN_HOME)
	{
		/*	CLEAR_DISPLAY and RETURN_HOME command:	need a delay > 1.53ms
		 *
			ref:	CFAH1602A-AGB-JP.PDF/11.Instruction Table	*/
		lcd_delay_ms(2);
	}
}

void lcd_send_data(lcd1602_handle_t *pLCD, uint8_t data)	//	rs always = 1: Always choose DATA register
{
	lcd_send_byte(pLCD, data, 1 << LCD1602_RS_OFFSET);
}


void lcd_set_backlight(lcd1602_handle_t *pLCD, uint8_t state)
{
	pLCD->backLight_mask = state ? (1 << LCD1602_BACKLIGHT_OFFSET) : 0x00;

	//	set backLight_mask to 0 -> light OFF
	lcd_write_i2c(pLCD, 0x00);
}

void lcd_init(lcd1602_handle_t *pLCD, I2C_RegDef_t *pI2Cx, uint8_t address)
{
	/*	Save LCD's configuration	*/
	pLCD->pI2Cx = pI2Cx;
	pLCD->dev_addr = address;
	pLCD->backLight_mask = 1 << LCD1602_BACKLIGHT_OFFSET;
	lcd_delay_ms(50);


	//	Set to MODE_8_BIT many times to make sure that lcd exit it's current session
	lcd_send_nibble(pLCD, LCD1602_MODE_8_BIT, (0 << LCD1602_RS_OFFSET));
	lcd_delay_ms(51);

	lcd_send_nibble(pLCD, LCD1602_MODE_8_BIT, (0 << LCD1602_RS_OFFSET));
	lcd_delay_ms(1);

	lcd_send_nibble(pLCD, LCD1602_MODE_8_BIT, (0 << LCD1602_RS_OFFSET));
	lcd_delay_ms(1);

	lcd_send_nibble(pLCD, LCD1602_MODE_8_BIT, (0 << LCD1602_RS_OFFSET));
	lcd_delay_ms(1);

	lcd_send_nibble(pLCD, LCD1602_MODE_4_BIT, (0 << LCD1602_RS_OFFSET));
	lcd_delay_ms(1);

	/*	Set LCD's configuration	*/
	lcd_send_cmd(pLCD, LCD1602_MODE_4_BIT_2_ROW_5X8);
	lcd_send_cmd(pLCD, LCD1602_DISPLAY_ON_CURSOR_OFF_BLINK_OFF);

	lcd_send_cmd(pLCD, LCD1602_CLEAR_DISPLAY_SCREEN);
	/*	CLEAR_DISPLAY and RETURN_HOME command:	need a delay > 1.53ms
	 *
		ref:	CFAH1602A-AGB-JP.PDF/11.Instruction Table	*/
	lcd_delay_ms(2);

	lcd_send_cmd(pLCD, LCD1602_INCREMENT_CURSOR);	//	shift cursor to right
}

void lcd_send_string(lcd1602_handle_t *pLCD, const char *str)
{
	while(*str)		lcd_send_data(pLCD, (uint8_t)(*str++));
}

void lcd_clear(lcd1602_handle_t *pLCD)
{
	lcd_send_cmd(pLCD, LCD1602_CLEAR_DISPLAY_SCREEN);
	/*	CLEAR_DISPLAY and RETURN_HOME command:	need a delay > 1.53ms
	 *
		ref:	CFAH1602A-AGB-JP.PDF/11.Instruction Table	*/
	lcd_delay_ms(2);
}
