#include "main.h"

#define START_TASK_PRIO 1            /* 开始任务优先级 */
#define START_STK_SIZE 128           /* 开始任务堆栈大小 */
TaskHandle_t StartTask_Handler;      /* 开始任务任务句柄 */
void Start_task(void *pvParameters); /* 开始任务入口函数 */


#define LED1_TASK_PRIO 4             /* LED1 任务优先级 */
#define LED1_STK_SIZE 128            /* LED1 任务堆栈大小 */
TaskHandle_t LED1Task_Handler;       /* LED1 任务任务句柄 */
void Led1_task(void *pvParameters);  /* LED1 任务入口函数 */

#define LED2_TASK_PRIO 3             /* LED2 任务优先级 */
#define LED2_STK_SIZE 128            /* LED3 任务堆栈大小 */
TaskHandle_t LED2Task_Handler;       /* LED4 任务任务句柄 */
void Led2_task(void *pvParameters);  /* LED2 任务入口函数 */


#define FLOAT_TASK_PRIO 2            /* 浮点运算任务优先级 */
#define FLOAT_STK_SIZE 256           /* 浮点运算任务堆栈大小 */
TaskHandle_t FLOATTask_Handler;      /* 浮点运算任务句柄 */
void Float_task(void *pvParameters); /* 浮点运算入口函数*/ 

int main(void)
{
	LED1_Init();
	LED2_Init();
	BEEP_Init();
	USART1_Init(9600);
  BaseType_t xReturn = 0;
		/* 创建开始任务 */
		xReturn = xTaskCreate((TaskFunction_t )Start_task,
													(const char* )"start_task",
													(uint16_t )START_STK_SIZE,
													(void* )NULL,
													(UBaseType_t )START_TASK_PRIO,
													(TaskHandle_t* )&StartTask_Handler); 
		if(xReturn == pdPASS)
		{
			printf("开始任务创建成功!\r\n");
		}
													
		/* 开启任务调度器 */ 
		vTaskStartScheduler();
}
/* 开始任务函数 */
void Start_task(void *pvParameters)
{
	BaseType_t xReturn = 0;
	/* 进入临界区 */
	taskENTER_CRITICAL();
	/* 创建 LED1 任务*/
	xReturn = xTaskCreate((TaskFunction_t )Led1_task,
												(const char* )"Led1_task",
												(uint16_t )LED1_STK_SIZE,
												(void* )NULL,
												(UBaseType_t )LED1_TASK_PRIO,
												(TaskHandle_t* )&LED1Task_Handler); 
																					
	if(xReturn == pdPASS)
	{
		printf("LED1任务创建成功!\r\n");
	}
	/* 创建 LED2 任务*/
	xReturn = xTaskCreate((TaskFunction_t )Led2_task, 
											  (const char* )"Led2_task", 
											  (uint16_t )LED2_STK_SIZE,
											  (void* )NULL,
											  (UBaseType_t )LED1_TASK_PRIO,
											  (TaskHandle_t* )&LED2Task_Handler); 
	if(xReturn == pdPASS)
	{
		printf("LED2任务创建成功!\r\n");
	}											
	/* 创建浮点运算任务 */
	xReturn = xTaskCreate((TaskFunction_t )Float_task, 
												(const char* )"float_task",
												(uint16_t )FLOAT_STK_SIZE,
												(void* )NULL,
												(UBaseType_t )FLOAT_TASK_PRIO,
												(TaskHandle_t* )&FLOATTask_Handler); 
	if(xReturn == pdPASS)
	{
		printf("浮点运算任务创建成功!\r\n");
	}												
												
	/* 删除开始任务 */
	vTaskDelete(StartTask_Handler);
	/* 退出临界区 */
	taskEXIT_CRITICAL();
}

/* LED1 任务函数 */
void Led1_task(void *pvParameters)
{
	while(1)
	{
	LED_Tog(1);
	printf("LED1 Toggle\r\n");
	vTaskDelay(500);
	} 
}
/* LED2 任务函数 */
void Led2_task(void *pvParameters)
{
	while(1)
	{
	LED_Tog(2);
	printf("LED2 Toggle\r\n");
	vTaskDelay(100);
	} 
}
/* 浮点运算任务函数*/
void Float_task(void *pvParameters)
{
	static float float_num=0.00;
	while(1)
	{
		float_num+=0.01f;
		printf("float_num = %.4f\r\n",float_num);
		vTaskDelay(1000);
	}	 
}
