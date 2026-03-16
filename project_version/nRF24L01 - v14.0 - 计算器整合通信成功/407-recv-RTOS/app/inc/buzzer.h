// buzzer.h
#ifndef __BUZZER_H
#define __BUZZER_H

#include "stm32f4xx.h"

void buzzer_init(void);               // 原 GPIO 初始化
void buzzer_timer_init(void);         // 初始化定时器（TIM3）
void buzzer_timer_start(uint16_t freq); // 启动定时器，设置频率
void buzzer_timer_stop(void);         // 停止定时器，拉低引脚

#endif

