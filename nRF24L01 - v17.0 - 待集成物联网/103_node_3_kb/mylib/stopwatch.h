#ifndef __STOPWATCH_H
#define __STOPWATCH_H

#include "stm32f10x.h"

// 秒表状态
typedef struct {
    uint32_t time_ms;      // 当前时间
    uint8_t running;       // 运行状态 0暂停1启动
    uint32_t last_tick;    // 上次更新时间
} Stopwatch_t;

extern void stopwatch_init(Stopwatch_t *sw);
extern void stopwatch_start(Stopwatch_t *sw);
extern void stopwatch_pause(Stopwatch_t *sw);
extern void stopwatch_clear(Stopwatch_t *sw);
extern void stopwatch_update(Stopwatch_t *sw);
extern void stopwatch_display(Stopwatch_t *sw);//oled显示函数

#endif