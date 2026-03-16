#include "stm32f4xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "queue.h"
#include "stream_buffer.h"
#include "semphr.h"
#include "led.h"  // 添加LED头文件

//宏定义 led1_task
BaseType_t retA;		
TaskHandle_t Pt_led1_Task_TaskHandle;
void led1_Task(void *p);
#define Led1_Task_Name 		  "led1"
#define Led1_Task_StackD  		128
#define Led1_Task_Priority		1

//宏定义 led2_task
BaseType_t retB;
TaskHandle_t Pt_led2_Task_TaskHandle;
void led2_Task(void *p);
#define Led2_Task_Name 		  "led2"
#define Led2_Task_StackD  		128
#define Led2_Task_Priority		1

void led1_Task(void *p)
{	
	while(1)
	{    
		led_on(1);		// LED1亮
		vTaskDelay(500);	// 延时500ms
		
		led_off(1);		// LED1灭
		vTaskDelay(500);	// 延时500ms
	}
}

void led2_Task(void *p)
{
	while(1)
	{
		led_on(2);		// LED2亮
		vTaskDelay(1000);	// 延时1000ms
		
		led_off(2);		// LED2灭
		vTaskDelay(1000);	// 延时1000ms
	}
}

int main(void)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	
	/* LED初始化 */
	led_init();
	
	/*创建LED1任务*/
	retA = xTaskCreate(	(TaskFunction_t)    led1_Task,
						(const char *)Led1_Task_Name,
						(uint16_t)Led1_Task_StackD,
						(void *)NULL,
						(UBaseType_t)Led1_Task_Priority,
						(TaskHandle_t *)&Pt_led1_Task_TaskHandle);
	
	/*创建LED2任务*/
	retB = xTaskCreate(	(TaskFunction_t)    led2_Task,
						(const char *)Led2_Task_Name,
						(uint16_t)Led2_Task_StackD,
						(void *)NULL,
						(UBaseType_t)Led2_Task_Priority,
						(TaskHandle_t *)&Pt_led2_Task_TaskHandle);
	
	/*开始调度*/
	vTaskStartScheduler();
	
	/*不会执行到这里*/
	while (1) {		
		;
	}
}


