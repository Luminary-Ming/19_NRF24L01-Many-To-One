// buzzer.c
#include "buzzer.h"
#include "bitband.h"
#include "FreeRTOS.h"
#include "task.h"

// 使用 TIM3，蜂鸣器引脚 PD7
#define BUZZER_TIM               TIM3
#define BUZZER_TIM_CLK            RCC_APB1Periph_TIM3
#define BUZZER_TIM_IRQn           TIM3_IRQn
#define BUZZER_TIM_IRQHandler     TIM3_IRQHandler

void buzzer_init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);

    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_7;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOD, &GPIO_InitStruct);

    // 初始关闭
    PDOut(7) = 0;
}

void buzzer_timer_init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 使能定时器时钟
    RCC_APB1PeriphClockCmd(BUZZER_TIM_CLK, ENABLE);

    // 定时器基础配置：计数时钟为 1MHz（便于计算频率）
    // 假设 TIM3 时钟为 84MHz（APB1 时钟 42MHz，但 TIM 时钟 = 2*42 = 84MHz）
    TIM_TimeBaseStructure.TIM_Prescaler = 84 - 1;      // 84MHz/84 = 1MHz
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseStructure.TIM_Period = 1000 - 1;       // 默认 1ms (1kHz 中断)
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInit(BUZZER_TIM, &TIM_TimeBaseStructure);

    // 使能更新中断
    TIM_ITConfig(BUZZER_TIM, TIM_IT_Update, ENABLE);

    // 中断优先级：设为最低，以免影响 FreeRTOS 调度
    NVIC_InitStructure.NVIC_IRQChannel = BUZZER_TIM_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = configLIBRARY_LOWEST_INTERRUPT_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // 默认不启动
    TIM_Cmd(BUZZER_TIM, DISABLE);
	PDOut(7) = 0;
}

void buzzer_timer_start(uint16_t freq)
{
    // 每个周期中断两次（一次翻转），所以中断周期 = 半周期
    // 计数时钟 1MHz，所以半周期计数值 = 500000 / freq
    uint32_t half_period = 500000 / freq;
    if (half_period < 2) half_period = 2; // 防止溢出

    // 设置自动重装值（半周期）
    BUZZER_TIM->ARR = half_period - 1;
    BUZZER_TIM->CNT = 0;          // 清空计数器
    TIM_ClearFlag(BUZZER_TIM, TIM_FLAG_Update);
    TIM_Cmd(BUZZER_TIM, ENABLE);  // 启动定时器
}

void buzzer_timer_stop(void)
{
    TIM_Cmd(BUZZER_TIM, DISABLE);
    // 确保引脚拉低（防止一直高电平）
    PDOut(7) = 0;
}

