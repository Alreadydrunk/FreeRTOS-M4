#ifndef __LED_H_
#define __LED_H_

#include "stm32f4xx.h"

void LED1_Init(void);
void LED2_Init(void);
void LED3_Init(void);
void LED4_Init(void);

void LED_On(uint8_t num);
void LED_Off(uint8_t num);
void LED_Tog(uint8_t num);
#endif
