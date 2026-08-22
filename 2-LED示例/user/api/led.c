#include "led.h"

/*
Function name:LED_Config
Description:LED初始化函数
param:None
retval:None
Remarks:
LED1--PC4
LED2--PC5
LED3--PB0
给低亮
*/
void LED_Config(void)
{
	GPIO_InitTypeDef gpio_InitTypeDef={0};
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB,ENABLE);
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC,ENABLE);
	
	gpio_InitTypeDef.GPIO_Mode=GPIO_Mode_OUT;//通用输出模式
	gpio_InitTypeDef.GPIO_OType=GPIO_OType_PP;//推挽
	gpio_InitTypeDef.GPIO_Pin=GPIO_Pin_0;//引脚
	gpio_InitTypeDef.GPIO_PuPd=GPIO_PuPd_NOPULL;//上下拉
	gpio_InitTypeDef.GPIO_Speed=GPIO_Fast_Speed;//速度
	GPIO_Init(GPIOB,&gpio_InitTypeDef);
	
	gpio_InitTypeDef.GPIO_Pin=GPIO_Pin_4|GPIO_Pin_5;//引脚
	GPIO_Init(GPIOC,&gpio_InitTypeDef);
	
	GPIO_SetBits(GPIOB,GPIO_Pin_0);
	GPIO_SetBits(GPIOC,GPIO_Pin_4);
	GPIO_SetBits(GPIOC,GPIO_Pin_5);
}








