#include "stm32f4xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "led.h"
#include "buzzer.h"
#include "delay.h"
#include "lcd.h"
#include "music_bar.h"
#include "music.h"

// 任务1：LED流水灯
TaskHandle_t Task1_Handle;
void Task1(void *p)
{
    uint8_t led_index = 1;
    
    while(1)
    {
        // 关闭所有LED
        led_off(1);
        led_off(2);
        led_off(3);  // 如果有第三个LED
        
        // 点亮当前LED
        led_on(led_index);
        
        // 切换到下一个LED
        led_index++;
        if(led_index > 3) led_index = 1;  // 循环，假设有3个LED
        
        vTaskDelay(200);  // 200ms切换一次
    }
}

// 任务2：控制蜂鸣器
TaskHandle_t Task2_Handle;
void Task2(void *p)
{
    // 等待其他硬件初始化完成
    vTaskDelay(100);
    
    while(1)
    {
        music_dj_style();   // 播放一段音乐
        // 如果希望循环播放，music_dj_play 内部已经循环了4遍，播放完后可再次调用
        // 或者让任务挂起一段时间再播，避免一直播放
        vTaskDelay(pdMS_TO_TICKS(1000)); // 间隔1秒再播
    }
}

// 任务3：LCD显示音乐柱状图
TaskHandle_t Task3_Handle;
void Task3(void *p)
{
    // 等待其他硬件初始化完成
    vTaskDelay(100);
     
    // 进入音乐柱状图主循环
    MusicBars_Main();
    
    // 正常情况下不会执行到这里
    while(1)
    {
        vTaskDelay(1000);
    }
}

int main(void)
{
    // 设置中断优先级分组
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
    
    // 初始化基本硬件
    led_init();
    buzzer_init();
	delay_init();  // 初始化延时函数
	
	// 初始化LCD为竖屏
    LCD_Init();
    
    // 关闭所有LED
    led_off(1);
    led_off(2);
	led_off(3);

    // 创建任务
    // 任务1：LED流水灯 - 优先级1
    xTaskCreate(Task1, "LED_Flow", 128, NULL, 1, &Task1_Handle);
    // 任务2：蜂鸣器音乐 - 优先级1
    xTaskCreate(Task2, "Buzzer_Music", 512, NULL, 1, &Task2_Handle);
    // 任务3：LCD音乐柱 - 优先级2（稍高一点，保证动画流畅）
    xTaskCreate(Task3, "LCD_MusicBar", 512, NULL, 2, &Task3_Handle);
    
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


