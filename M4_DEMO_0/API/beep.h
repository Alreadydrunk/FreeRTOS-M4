#ifndef __BEEP_H_
#define __BEEP_H_

#include "stm32f4xx.h"


#define BEEP(X)  X?(GPIOE->ODR |=(0x1<<0)):(GPIOE->ODR &= ~(0x1<<0))


void BEEP_Init(void);

#endif

