#include "stm32f4xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "led.h"
#include "buzzer.h"
#include "delay.h"
#include "lcd.h"
#include "music_bar.h"  // 添加音乐柱头文件
#include "music.h"      // 添加音乐头文件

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

// 任务2：蜂鸣器播放音乐
TaskHandle_t Task2_Handle;
void Task2(void *p)
{
    uint8_t music_choice = 0;
    
    while(1)
    {
        // 轮流播放不同的音乐风格
        switch(music_choice)
        {
            case 0:
                music_dj_play();    // 动次打次基础节奏
                break;
            case 1:
                music_dj_mix();      // 混合节奏
                break;
            case 2:
                music_dj_style();    // 风格化节奏
                break;
        }
        
        music_choice++;
        if(music_choice > 2) music_choice = 0;
        
        // 播放完一首后休息2秒再播下一首
        vTaskDelay(2000);
    }
}

// 任务3：LCD显示音乐柱状图
TaskHandle_t Task3_Handle;
void Task3(void *p)
{
    // 等待其他硬件初始化完成
    vTaskDelay(100);
    
    // 初始化LCD为竖屏
    LCD_Init();
    LCD_Display_Dir(0);  // 0表示竖屏
    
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
    
    // 关闭所有LED
    led_off(1);
    led_off(2);
    led_off(3);
    
    // 用LED指示初始化进度
    led_on(1);  // 开始初始化
    
    // 初始化LCD的背光引脚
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
    // 任务1：LED流水灯 - 优先级1
    xTaskCreate(Task1, "LED_Flow", 128, NULL, 1, &Task1_Handle);
    
    // 任务2：蜂鸣器音乐 - 优先级1
    xTaskCreate(Task2, "Buzzer_Music", 256, NULL, 1, &Task2_Handle);
    
    // 任务3：LCD音乐柱 - 优先级2（稍高一点，保证动画流畅）
    xTaskCreate(Task3, "LCD_MusicBar", 512, NULL, 2, &Task3_Handle);
    
    // 启动调度器
    vTaskStartScheduler();
    
    // 如果到这里，说明调度器启动失败
    while(1)
    {
        // 错误指示：所有LED快速闪烁
        led_on(1);
        led_on(2);
        led_on(3);
        delay_ms(50);
        led_off(1);
        led_off(2);
        led_off(3);
        delay_ms(50);
    }
}

