/*
 * lcd1602_i2c.h
 *
 *  Created on: Nov 7, 2026
 *      Author: Quan
 */

#ifndef INC_LCD1602_I2C_H_
#define INC_LCD1602_I2C_H_

#include "../drivers/Inc/stm32f103xx_i2c_driver.h"


/*	Register Address	*/
//	Since we control LCD1602 via it's expander (IC PCF8574T), we actually don't need to communicate with many registers.
#define LCD1602_I2C_ADDRESS		0x27		//	7-bit address of PCF8574T
//#define LCD1602_I2C_ADDRESS		0x3F		//	7-bit address of PCF8574AT


/*	OFFSET of PCF8574T	*/

//	OFFSET for controlling
#define	LCD1602_RS_OFFSET			0U	//	quasi-bidirectional I/O 0 - P0 of PCF8574T controller	(connects with RS pin of LCD)
#define	LCD1602_RW_OFFSET			1U	//	quasi-bidirectional I/O 1 - P1 of PCF8574T controller	(connects with RW pin of LCD)
#define	LCD1602_EN_OFFSET			2U	//	quasi-bidirectional I/O 2 - P2 of PCF8574T controller	(connects with EN pin of LCD)
#define	LCD1602_BACKLIGHT_OFFSET	3U	//	quasi-bidirectional I/O 3 - P3 of PCF8574T controller	(connects with Backlight pin of LCD)

//	OFFSET for 4-bit Data bus
#define	LCD1602_D4_OFFSET			4U	//	quasi-bidirectional I/O 4 - P4 of PCF8574T controller	 (connects with D4 pin of LCD)
#define	LCD1602_D5_OFFSET			5U	//	quasi-bidirectional I/O 5 - P5 of PCF8574T controller	 (connects with D5 pin of LCD)
#define	LCD1602_D6_OFFSET			6U	//	quasi-bidirectional I/O 6 - P6 of PCF8574T controller	 (connects with D6 pin of LCD)
#define	LCD1602_D7_OFFSET			7U	//	quasi-bidirectional I/O 7 - P7 of PCF8574T controller	 (connects with D7 pin of LCD)


/*	Command to LCD Instruction
 *
	ref:	CFAH1602A-AGB-JP.PDF/11.Instruction Table	*/
#define LCD1602_CLEAR_DISPLAY_SCREEN				0x01
#define LCD1602_RETURN_HOME							0x02
#define LCD1602_DECREMENT_CURSOR					0x04	//	Shift cursor to left
#define LCD1602_INCREMENT_CURSOR					0x06	//	Shift cursor to right


		/*	<=> 			[DATA7(MSB)|DATA6|DATA5|DATA4|BACKLIGHT|EN|R/W|RS]
			<=> 			[    0	   |  0	 |  0  |  0  |    1    |D | C |B ]

							Set display (D), cursor (C ), and blinking of cursor (B) on/off control bit.
		*/
//display ON (D=1) + cursor OFF (C=0) + blinking OFF (B=0) = 0b00001100 = 0x0C
#define LCD1602_DISPLAY_ON_CURSOR_OFF_BLINK_OFF		0x0C	//	No Blinking at cursor's position + No "_" at cursor's position
//display ON (D=1) + cursor OFF (C=0) + blinking OFF (B=1) = 0b00001101 = 0x0D
#define LCD1602_DISPLAY_ON_CURSOR_OFF_BLINK_ON		0x0D	//	Blinking at cursor's position but there's no "_" at cursor's position
//display ON (D=1) + cursor ON  (C=1) + blinking OFF (B=0) = 0b00001110 = 0x0E
#define LCD1602_DISPLAY_ON_CURSOR_ON_BLINK_OFF		0x0E	//	There's just "_" at cursor's position
//display ON (D=1) + cursor ON  (C=1) + blinking ON  (B=1) = 0b00001111 = 0x0F
#define LCD1602_DISPLAY_ON_CURSOR_ON_BLINK_ON		0x0F	//	Blinking at cursor's position  + "_" at cursor's position


#define LCD1602_MODE_4_BIT							0x20	//	Change to 4-bit mode
#define LCD1602_MODE_4_BIT_2_ROW_5X8				0x28	//	Change to 4-bit mode, 2 rows, 5x8
#define LCD1602_MODE_8_BIT							0x30	//	LCD may be in 4-bit mode and waiting for full 4-bit command -> Force 8-bit mode to avoid LCD floating

#define LCD1602_FORCE_CURSOR_1ST_LINE				0x80	//	Force the cursor to move to the first line
#define LCD1602_FORCE_CURSOR_2ND_LINE				0xC0	//	Force the cursor to move to the second line

//	Frame: [START] -> [Slave Address (7-bit) + R/W=0] -> [ACK] -> [DATA TO PORT (8-bit)] -> [ACK] -> [STOP]
//	DATA TO PORT 	[P7(MSB)|P6|P5|P4|P3|P2|P1|P0(LSB)]
//	<=> 			[DATA7(MSB)|DATA6|DATA5|DATA4|BACKLIGHT|EN|R/W|RS]



//	LCD REGISTER DEF
typedef struct {
    I2C_RegDef_t *pI2Cx;  	// Con trỏ tới ngoại vi I2C (I2C1 hoặc I2C2)
    uint8_t dev_addr;     	// 7-bit address (0x28 or 0x29)
    uint8_t backLight_mask; // Page hiện tại (0x00 hoặc 0x01)
    uint8_t is_connected;	// State flag
} lcd1602_handle_t;


//	APIs
//void lcd_delay_ms(uint8_t systemClock_MHz, uint32_t ms);
void lcd_init(lcd1602_handle_t *pLCD, I2C_RegDef_t *pI2Cx, uint8_t address);
void lcd_send_cmd(lcd1602_handle_t *pLCD, uint8_t cmd);
void lcd_send_data(lcd1602_handle_t *pLCD, uint8_t data);
void lcd_send_string(lcd1602_handle_t *pLCD, const char *str);
void lcd_set_cursor(lcd1602_handle_t *pLCD, uint8_t row, uint8_t col);
void lcd_clear(lcd1602_handle_t *pLCD);
void lcd_set_backlight(lcd1602_handle_t *pLCD, uint8_t state);


#endif /* INC_LCD1602_I2C_H_ */
