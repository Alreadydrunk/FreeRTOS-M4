#include "main.h"

static TaskHandle_t p_task1 = NULL;
static TaskHandle_t p_task2 = NULL;
static QueueHandle_t xQueue = NULL;

//LED1灯状态翻转一次
static void Led1Task( void * pvParameters )
{
	uint32_t send_data = 1;
	BaseType_t xRETURN;
 
  //往消息队列里面发送信息	
	xRETURN=xQueueSend(xQueue,&send_data,0);
	if(xRETURN == pdPASS)
	{
	    LED1_OFF;
	}
	
	
  while(1)
  {  
	 //挂起任务1
     vTaskSuspend(p_task1);	  
	  
      LED1_ON;
      vTaskDelay(1000);
	  LED1_OFF;
	  vTaskDelay(1000); 
  }
}


static void Led1Task2( void * pvParameters )
{
  //消息队列接收函数
  BaseType_t xReturn = pdTRUE;
  uint32_t r_queue;	//接收变量
	
  //接收信号量的信息	
  xReturn = xQueueReceive(xQueue,&r_queue,portMAX_DELAY);
  if(xReturn == pdTRUE)
  {
     LED2_OFF;
	 LED3_OFF;
  }
	
  while(1)
  {  
     //延时函数
	  vTaskDelay(500);
	 //取消挂起
     vTaskResume(p_task1);
  }
}



int main()
{   
	//定义变量
	BaseType_t xRETURN;
	
	LED_Config();//灯的初始化
	
	//创建消息队列
	xQueue=xQueueCreate(4,4);
	if(xQueue !=NULL)
	{
	     LED2_ON;
	}
	
	
	//创建任务函数1
	xRETURN = xTaskCreate(Led1Task,"LED1",256,NULL,1,(TaskHandle_t *)&p_task1);
	if(xRETURN == pdTRUE)
	{
	    
		 LED3_ON;
	}
	
	//创建任务函数2
	xRETURN = xTaskCreate(Led1Task2,"LED2",256,NULL,1,(TaskHandle_t *)&p_task2);
	if(xRETURN == pdTRUE)
	{
	     LED2_ON;
		 LED3_ON;
	}
	
	//启动调度器
	vTaskStartScheduler(); 
	
	while(1)
	{
		
	}
}


