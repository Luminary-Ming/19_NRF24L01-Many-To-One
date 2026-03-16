#include "stm32f4xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "led.h"
#include "buzzer.h"
#include "delay.h"
#include "lcd.h"

// 任务1：控制LED闪烁
TaskHandle_t Task1_Handle;
void Task1(void *p)
{
    while(1)
    {
        led_on(1);
        vTaskDelay(200);
        led_off(1);
        vTaskDelay(200);
    }
}

// 任务2：控制蜂鸣器
TaskHandle_t Task2_Handle;
void Task2(void *p)
{
    uint8_t count = 0;
    
    while(1)
    {
        count++;
        if(count % 10 == 0)
        {
            buzzer_on();
            vTaskDelay(50);
            buzzer_off();
        }
        vTaskDelay(100);
    }
}

// 任务3：简单的LCD测试（只开背光）
TaskHandle_t Task3_Handle;
void Task3(void *p)
{
    while(1)
    {
        // 只是让LED3闪烁表示LCD任务在运行
        led_on(2);
        vTaskDelay(500);
        led_off(2);
        vTaskDelay(500);
    }
}

int main(void)
{
    // 设置中断优先级分组
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
    
    // 初始化基本硬件
    led_init();
    buzzer_init();
    
    // 关闭所有LED
    led_off(1);
    led_off(2);
    
    // 用LED指示初始化进度
    led_on(1);  // 开始初始化
    
    // 只初始化LCD的GPIO和FSMC，但不执行复杂的初始化序列
    // 你需要修改LCD_Init函数，或者创建一个简化版
    
    // 简单点亮背光
    // 初始化背光引脚（PD3）
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
    
    GPIO_InitTypeDef GPIO_InitStructure;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(GPIOD, &GPIO_InitStructure);
    
    // 点亮背光
    PDOut(3) = 1;
    
    led_off(1);  // 初始化完成
    
    // 创建任务
    xTaskCreate(Task1, "LED1", 128, NULL, 1, &Task1_Handle);
    xTaskCreate(Task2, "BUZZ", 128, NULL, 1, &Task2_Handle);
    xTaskCreate(Task3, "LCD", 128, NULL, 1, &Task3_Handle);
    
    // 启动调度器
    vTaskStartScheduler();
    
    // 如果到这里，说明调度器启动失败
    while(1)
    {
        led_on(1);
        led_on(2);
        delay_ms(50);
        led_off(1);
        led_off(2);
        delay_ms(50);
    }
}

