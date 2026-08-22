#include "led.h"
/*PC4*/
void LED1_Init(void)
{
	/*打开C端口时钟*/
	RCC->AHB1ENR |= (0x1<<2);
	
  /*01：通用输出模式*/
  GPIOC->MODER   &= ~(0x3<<(2*4));
  GPIOC->MODER   |=  (0x1<<(2*4));
	
  /*0：输出推挽（复位状态）*/
  GPIOC->OTYPER  &= ~(0x1<<4);
  GPIOC->OTYPER  |=  (0x0<<4);

  /*10：50 MHz（快速） */
  GPIOC->OSPEEDR &= ~(0x3<<(2*4));
  GPIOC->OSPEEDR |=  (0x2<<(2*4));
	
 /*复位输出寄存器值使其为0*/
  GPIOC->ODR     &= ~(0x1<<4);
  GPIOC->ODR     |=  (0x0<<4);

}
/*PC5*/
void LED2_Init(void)
{
	/*打开C端口时钟*/
	RCC->AHB1ENR |= (0x1<<2);
	
  /*01：通用输出模式*/
  GPIOC->MODER   &= ~(0x3<<(2*5));
  GPIOC->MODER   |=  (0x1<<(2*5));
	
  /*0：输出推挽（复位状态）*/
  GPIOC->OTYPER  &= ~(0x1<<5);
  GPIOC->OTYPER  |=  (0x0<<5);

  /*10：50 MHz（快速） */
  GPIOC->OSPEEDR &= ~(0x3<<(2*5));
  GPIOC->OSPEEDR |=  (0x2<<(2*5));
	
 /*复位输出寄存器值使其为0*/
  GPIOC->ODR     &= ~(0x1<<5);
  GPIOC->ODR     |=  (0x0<<5);

}
/*PC6*/
void LED3_Init(void)
{
	/*打开C端口时钟*/
	RCC->AHB1ENR |= (0x1<<2);
	
  /*01：通用输出模式*/
  GPIOC->MODER   &= ~(0x3<<(2*6));
  GPIOC->MODER   |=  (0x1<<(2*6));
	
  /*0：输出推挽（复位状态）*/
  GPIOC->OTYPER  &= ~(0x1<<6);
  GPIOC->OTYPER  |=  (0x0<<6);

  /*10：50 MHz（快速） */
  GPIOC->OSPEEDR &= ~(0x3<<(2*6));
  GPIOC->OSPEEDR |=  (0x2<<(2*6));
	
 /*复位输出寄存器值使其为0*/
  GPIOC->ODR     &= ~(0x1<<6);
  GPIOC->ODR     |=  (0x0<<6);

}
/*PC7*/
void LED4_Init(void)
{
	/*打开C端口时钟*/
	RCC->AHB1ENR |= (0x1<<2);
	
  /*01：通用输出模式*/
  GPIOC->MODER   &= ~(0x3<<(2*7));
  GPIOC->MODER   |=  (0x1<<(2*7));
	
  /*0：输出推挽（复位状态）*/
  GPIOC->OTYPER  &= ~(0x1<<7);
  GPIOC->OTYPER  |=  (0x0<<7);

  /*10：50 MHz（快速） */
  GPIOC->OSPEEDR &= ~(0x3<<(2*7));
  GPIOC->OSPEEDR |=  (0x2<<(2*7));
	
 /*复位输出寄存器值使其为0*/
  GPIOC->ODR     &= ~(0x1<<7);
  GPIOC->ODR     |=  (0x0<<7);

}

void LED_On(uint8_t num)
{
	switch(num)
  {
  	case 1: GPIOC->ODR &= ~(0x1<<4);break;
  	case 2: GPIOC->ODR &= ~(0x1<<5);break;
		case 3: GPIOC->ODR &= ~(0x1<<6);break;
		case 4: GPIOC->ODR &= ~(0x1<<7);break;
  	default:
  		break;
  }
}
void LED_Off(uint8_t num)
{
	switch(num)
  {
  	case 1: GPIOC->ODR |= (0x1<<4);break;
  	case 2: GPIOC->ODR |= (0x1<<5);break;
		case 3: GPIOC->ODR |= (0x1<<6);break;
		case 4: GPIOC->ODR |= (0x1<<7);break;
  	default:
  		break;
  }
}

void LED_Tog(uint8_t num)
{
	switch(num)
  {
  	case 1: GPIOC->ODR ^= (0x1<<4);break;
  	case 2: GPIOC->ODR ^= (0x1<<5);break;
		case 3: GPIOC->ODR ^= (0x1<<6);break;
		case 4: GPIOC->ODR ^= (0x1<<7);break;
  	default:
  		break;
  }
}
