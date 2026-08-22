#include "beep.h"

/*
备注：PE0 -- 高电平响
*/
void BEEP_Init(void)
{
	/* PE4时钟使能 */
	RCC->AHB1ENR |= 1 << 4; 
	
	GPIOE->MODER &= ~(0x3 << (2 * 0)); 
	GPIOE->MODER |=  (0x1 << (2 * 0));   //推挽模式
	
	GPIOE->OTYPER &= ~(1 << 0);          //输出类型
	
	/*10：50 MHz（快速） */
	GPIOE->OSPEEDR &= ~(0x3<<(2*0));
	GPIOE->OSPEEDR |=  (0x2<<(2*0));
	
	
	GPIOE->PUPDR &= ~(3 << (2 * 0));
	
	GPIOE->ODR &= ~(1 << 0);
	
}

