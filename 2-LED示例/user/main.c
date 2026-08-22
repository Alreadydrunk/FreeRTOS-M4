#include "main.h"
#include "FreeRTOS.h"
#include "task.h"

/* LED任务: 周期性翻转LED1 */
void vLED1Task(void *pvParameters)
{
    for (;;)
    {
        LED1_TUN;
        vTaskDelay(500);  /* 500ms */
    }
}

/* LED任务: 周期性翻转LED2 */
void vLED2Task(void *pvParameters)
{
    for (;;)
    {
        LED2_TUN;
        vTaskDelay(1000); /* 1000ms */
    }
}

/* LED任务: 周期性翻转LED3 */
void vLED3Task(void *pvParameters)
{
    for (;;)
    {
        LED3_TUN;
        vTaskDelay(2000); /* 2000ms */
    }
}

int main(void)
{
    LED_Config();  /* LED初始化 */

    /* 创建3个LED任务,优先级相同 */
    xTaskCreate(vLED1Task, "LED1", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1, NULL);
    xTaskCreate(vLED2Task, "LED2", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1, NULL);
    xTaskCreate(vLED3Task, "LED3", configMINIMAL_STACK_SIZE, NULL, tskIDLE_PRIORITY + 1, NULL);

    /* 启动调度器 */
    vTaskStartScheduler();

    /* 正常不会执行到这里 */
    for (;;);
}

/* FreeRTOS 钩子函数: 内存分配失败 */
void vApplicationMallocFailedHook(void)
{
    for (;;);
}

/* FreeRTOS 钩子函数: 栈溢出检测 */
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    (void)xTask;
    (void)pcTaskName;
    for (;;);
}
