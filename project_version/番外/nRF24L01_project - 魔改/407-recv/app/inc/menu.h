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

// 菜单项数量（温度、日历、秒表、重启）
#define MENU_ITEMS  4

// 菜单功能函数声明
extern void func_show_temp(void);
extern void func_show_cal(void);
extern void func_show_Stopwatch(void);
extern void func_reboot(void);

// 菜单项索引枚举
typedef enum {
    MENU_TEMP,       // 温度
    MENU_CALENDAR,   // 日历
    MENU_STOPWATCH,  // 秒表
    MENU_REBOOT,     // 重启
    MENU_COUNT
} MenuIndex;

// 菜单项结构（图片字段保留但赋值为 NULL）
typedef struct {
    const char *name;      // 显示名称
    const unsigned char *gImage;  // 不再使用，固定为 NULL
    void (*func)(void);    // 进入后执行的函数
} MenuItem;

// 菜单项定义（gImage 全部设为 NULL）
static const MenuItem menu_items[MENU_ITEMS] = {
    {"Temperature", NULL, func_show_temp},
    {"Calendar",    NULL, func_show_cal},
    {"Stopwatch",   NULL, func_show_Stopwatch},
    {"Reboot",      NULL, func_reboot}
};

// 当前选中菜单索引（由 menu.c 定义，此处 extern 声明）
extern u8 current_index;

// 函数声明
extern void Menu_Init(void);
extern void Menu_Main(void);

#endif

