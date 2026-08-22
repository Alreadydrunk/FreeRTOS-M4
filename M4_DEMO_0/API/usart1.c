#include "usart1.h"

//备注：PA9 -- RX   PA10 -- TX
void USART1_Init(uint32_t BaudRate)
{
	float USARTDIV = 0;
	uint8_t OVER8  = 0;
	uint32_t DIV_Mantissa = 0;
	uint32_t DIV_Fraction = 0;
	
	/*
	RCC_ClocksTypeDef     RCC_Clocks;
  RCC_GetClocksFreq(&RCC_Clocks);
	*/
	
	//1.打开串口所用端口的时钟
	RCC->AHB1ENR |= (0x1<<0);
	//1.打开串口1所用时钟
	RCC->APB2ENR |= (0x1<<4);
	
	//2.PA9复用模式   复用成串口1引脚
	GPIOA->MODER &= ~(0x3<<(2*9));
	GPIOA->MODER |=  (0x2<<(2*9));
	
	
	/*端口 x 的复用功能选择  (PIN_NUM = 8..15) AF_NUM = (0000 - 1111)*/
  GPIOA->AFR[1]    &= ~(0xf<<(4*(9-8)));
  GPIOA->AFR[1]    |=  ((0x7)<<(4*(9-8)));
	
	
	//2.PA10复用模式   复用成串口1引脚
	GPIOA->MODER &= ~(0x3<<(2*10));
	GPIOA->MODER |=  (0x2<<(2*10));
	
	/*端口 x 的复用功能选择  (PIN_NUM = 8..15) AF_NUM = (0000 - 1111)*/
  GPIOA->AFR[1]    &= ~(0xf<<(4*(10-8)));
  GPIOA->AFR[1]    |=  ((0x7)<<(4*(10-8)));

  USART1->CR1 &= ~(0x1<<15);//过采样配置0
	USART1->CR1 &= ~(0x1<<12);//数据位配置8
	USART1->CR1 &= ~(0x1<<10);//禁止校验使能
	
	USART1->CR1 |= (0x1<<3);  //发送使能
	USART1->CR1 |= (0x1<<2);  //接收使能
	
	
	USART1->CR2 &= ~(0x3<<12);//停止位配置0
	
	
	//串口波特率设置
	 OVER8 = (USART1->CR1 &(0x1<<15)>>15);
	 USARTDIV =  (84* 1000*1000) / (8 * (2 - OVER8 ) * BaudRate);
	 DIV_Mantissa = USARTDIV;                      //整数
	 DIV_Fraction = (USARTDIV - DIV_Mantissa) * 16; 
	 
	 USART1->BRR = ((DIV_Mantissa << 4) | DIV_Fraction);
	
	 USART1->CR1 |= (0x1<<13);
	
}

int fputc(int data ,FILE * stream)
{
	while(!(USART1->SR & (1<<7))); // 发送数据寄存器送到移位寄存器了
	USART1->DR = data;
	return data;
}










