#ifndef _LED_H
#define _LED_H

#include "stm32f4xx.h"

void LED_Config(void);

#define LED1_ON GPIO_ResetBits(GPIOC,GPIO_Pin_4)
#define LED2_ON GPIO_ResetBits(GPIOC,GPIO_Pin_5)
#define LED3_ON GPIO_ResetBits(GPIOB,GPIO_Pin_0)

#define LED1_OFF GPIO_SetBits(GPIOC,GPIO_Pin_4)
#define LED2_OFF GPIO_SetBits(GPIOC,GPIO_Pin_5)
#define LED3_OFF GPIO_SetBits(GPIOB,GPIO_Pin_0)

#define LED1_TUN GPIOC->ODR ^=(1<<4)
#define LED2_TUN GPIOC->ODR ^=(1<<5)
#define LED3_TUN GPIOB->ODR ^=(1<<0)

#endif
