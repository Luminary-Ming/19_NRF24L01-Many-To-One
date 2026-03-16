#include "sg90.h"
#include "delay.h"
static u16 angle_to_compare(u16 angle)
{
    if(angle > 180) angle = 180;
    return 500 + (angle * 2000 / 180);
}

void sg90_init(void)
{
    // 1. 使能时钟
    RCC->APB2ENR |= 1<<3;      // GPIOB时钟
    RCC->APB1ENR |= 1<<1;      // TIM3时钟
    
    // 2. 配置PB0和PB1为复用推挽输出 (GPIOB_CRL)
    GPIOB->CRL &= ~(0xF<<0);   // 清除PB0配置
    GPIOB->CRL &= ~(0xF<<4);   // 清除PB1配置
    GPIOB->CRL |= (0xB<<0);    // PB0: 1011 = 复用推挽输出 50MHz
    GPIOB->CRL |= (0xB<<4);    // PB1: 1011 = 复用推挽输出 50MHz
    
    // 3. 配置TIM3时基
    TIM3->PSC = 72 - 1;         // 预分频: 72MHz/72 = 1MHz (1us/计数)
    TIM3->ARR = 20000 - 1;      // 自动重装: 20000 = 20ms
    TIM3->CR1 |= 0x80;          // ARPE使能
    TIM3->CR1 |= 0x01;          // 使能计数器
    
    // 4. 配置通道3 (PB0)
    TIM3->CCMR2 |= (6<<4);      // OC3M = 110 (PWM模式1)
    TIM3->CCMR2 |= (1<<3);      // OC3PE = 1 (预装载使能)
    TIM3->CCER |= (1<<8);       // CC3E = 1 (输出使能)
    TIM3->CCR3 = 1500;          // 初始1.5ms (90度)
    
    // 5. 配置通道4 (PB1)
    TIM3->CCMR2 |= (6<<12);     // OC4M = 110 (PWM模式1)
    TIM3->CCMR2 |= (1<<11);     // OC4PE = 1 (预装载使能)
    TIM3->CCER |= (1<<12);      // CC4E = 1 (输出使能)
    TIM3->CCR4 = 1500;          // 初始1.5ms (90度)
    
    // 6. 生成更新事件，加载所有寄存器
    TIM3->EGR |= 0x01;
}
void sg90_set_angle1(u16 angle)
{
    if(angle > 180) angle = 180;
    TIM3->CCR3 = angle_to_compare(angle);
}

// PB1舵机角度设置 - 直接写入，立即响应
void sg90_set_angle2(u16 angle)
{
    if(angle > 180) angle = 180;
    TIM3->CCR4 = angle_to_compare(angle);
}