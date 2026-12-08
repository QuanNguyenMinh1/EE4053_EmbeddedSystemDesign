/*
 * Serial.h
 *
 *  Created on: Jul 26, 2024
 *      Author: Quan
 */

#ifndef USERCODE_SERIAL_SERIAL_H_
#define USERCODE_SERIAL_SERIAL_H_

#include "../Inc/user_define.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "../drivers/Inc/stm32f103xx_usart_driver.h"


#define MAX_LEN 128

typedef enum
{
  NONE = 0,
  VTUN,
  PTUN,
  STOP,
  SPID,
  RSET,
} PROCESS_t;


void serial_write_com_DMA_Odometry(uint8_t *buf, const char *scmd, float factual_1, float fkp_1, float fki_1, float fkd_1, float factual_2, float fkp_2, float fki_2, float fkd_2);


#endif /* USERCODE_SERIAL_SERIAL_H_ */
