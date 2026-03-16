#ifndef MENU_H
#define MENU_H

#include "stm32f4xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "button.h"
#include "stdio.h"
#include "string.h"
#include "stdlib.h"
#include "lcd.h"
#include "image_temp.h"
#include "image_cal.h"
#include "image_calculatur.h"
#include "image_stopwatch.h"
#include "image_servo.h"
#include "image_reboot.h"

#define MENU_ITEMS 6  // 菜单项数量

// 菜单功能函数声明
extern void func_show_temp(void);
extern void func_show_cal(void);
extern void func_show_calculator(void);
extern void func_show_Stopwatch(void);
extern void func_show_Servo(void);
extern void func_reboot(void);

typedef enum  // 菜单项索引枚举 
{
    MENU_TEMP,       // 温度计
    MENU_CALENDAR,   // 日历
    MENU_CALC,       // 计算器
    MENU_STOPWATCH,  // 秒表
    MENU_SERVO,      // 舵机
    MENU_REBOOT,     // 重启
    MENU_COUNT
} MenuIndex;

typedef struct  // 菜单项结构  
{
    const char *name;      // 显示名称
	const unsigned char *gImage;  // 图片
    void (*func)(void);    // 进入后执行的函数（暂为空，您后续实现）
} MenuItem;

static const MenuItem menu_items[MENU_ITEMS] = {  // 菜单项定义
    {"Temperature", gImage_temp, func_show_temp},
    {"Calendar", gImage_cal, func_show_cal},
    {"Calculator", gImage_calculatur, func_show_calculator},
    {"Stopwatch", gImage_stopwatch, func_show_Stopwatch},
    {"Servo", gImage_servo, func_show_Servo},
    {"Reboot", gImage_reboot, func_reboot}
};

static u8 current_index = 0;  // 当前选中的菜单索引（0 ~ 5）


extern void Menu_Init(void);  // 菜单显示相关的初始化
extern void func_show_temp_display(void);  // 温度计显示函数的具体实现
extern void Menu_Main(void);

#endif

