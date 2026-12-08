#ifndef RCC_DRIVER_H
#define RCC_DRIVER_H

#include "../drivers/Inc/stm32f103xx.h"


void systemClock_config_72MHz(void);
uint32_t RCC_getPCLK1Value(void);
uint32_t RCC_getPCLK2Value(void);


#endif
