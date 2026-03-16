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
    u8 led_index = 1;
    u16 dur;
    TickType_t delay_ticks;

    while(1)
    {
        dur = current_duration;
        if (dur == 0) {
            delay_ticks = pdMS_TO_TICKS(200);      // 无音符时默认200ms
        } else {
            // 将时长 100~600ms 映射到 20~200ms 延时（时长越短，延时越小）
            uint32_t ms = (dur < 100) ? 20 : (dur > 600) ? 200 : 200 - (dur - 100) * 180 / 500;
            delay_ticks = pdMS_TO_TICKS(ms);
        }

        led_off(1); led_off(2); led_off(3);
        led_on(led_index);
        led_index = (led_index % 3) + 1;
        vTaskDelay(delay_ticks);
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
      music_play_dj();   // 播放一段音乐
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

// 为 FreeRTOS 和 delay.c 分配不同的硬件定时器
// 让 FreeRTOS 使用 TIM6 通用定时器
void vPortSetupTimerInterrupt( void )
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 1. 使能定时器时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6, ENABLE);

    // 2. 配置定时器
    TIM_TimeBaseStructure.TIM_Prescaler = 84 - 1; // 假设APB1时钟为84MHz，预分频后为1MHz
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseStructure.TIM_Period = 1000 - 1; // 1MHz计数到1000，正好是1ms
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseInit(TIM6, &TIM_TimeBaseStructure);

    // 3. 配置中断优先级，这个很重要！要确保它能被内核安全调用
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4); // 通常在main最前面设置
    NVIC_InitStructure.NVIC_IRQChannel = TIM6_DAC_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = configLIBRARY_LOWEST_INTERRUPT_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // 4. 使能定时器更新中断并启动定时器
    TIM_ITConfig(TIM6, TIM_IT_Update, ENABLE);
    TIM_Cmd(TIM6, ENABLE);
}


int main(void)
{
    // 设置中断优先级分组
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
    
    // 初始化基本硬件
    led_init();
    buzzer_init();
	delay_init(); 
    LCD_Init();
	buzzer_timer_init();      // 新增：初始化定时器
    
    // 关闭所有LED
    led_off(1);
    led_off(2);
	led_off(3);

    // 让需要流畅显示的任务（LCD、LED）优先级较高，音乐播放任务优先级较低，这样高优先级任务就绪时可立即抢占低优先级任务
    // 任务1：LED流水灯 - 优先级1
    xTaskCreate(Task1, "LED_Flow", 256, NULL, 2, &Task1_Handle);
    // 任务2：蜂鸣器音乐 - 优先级1
    xTaskCreate(Task2, "Buzzer_Music", 1024, NULL, 1, &Task2_Handle);
    // 任务3：LCD音乐柱 - 优先级2（稍高一点，保证动画流畅）
    xTaskCreate(Task3, "LCD_MusicBar", 1024, NULL, 2, &Task3_Handle);
    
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


