#include "menu.h"
#include "data_center.h"
#include "rtc.h"
#include "lcd.h"

#define KEY_DEBOUNCE_TICKS  pdMS_TO_TICKS(20)
#define KEY_LONG_PRESS_TICKS pdMS_TO_TICKS(1000)

// 按键状态机枚举
typedef enum {
    KEY_STATE_IDLE,
    KEY_STATE_PRESS_DETECTED,
    KEY_STATE_PRESSED,
    KEY_STATE_RELEASE_DETECTED
} KeyState;

// 当前选中的菜单索引
u8 current_index = 0;

// 菜单项绘制函数声明
static void DrawMenuItem(u8 index, u8 selected);
static void DrawMenu(void);
static u8 KEY_Scan(void);

// ---------- 辅助宏：设置画笔颜色并自动恢复 ----------
#define SET_PEN_COLOR(color)        \
    do {                             \
        u16 old_pen = BRUSH_COLOR;   \
        BRUSH_COLOR = (color);

#define RESTORE_PEN_COLOR()          \
        BRUSH_COLOR = old_pen;       \
    } while(0)
	
	
#define WITH_PEN_COLOR(color, code) \
do { \
	u16 old_pen = BRUSH_COLOR; \
	BRUSH_COLOR = (color); \
	{ code; } \
	BRUSH_COLOR = old_pen; \
} while(0)

// ---------- 全新温湿度显示（赛博朋克风格）----------
static void DisplayTempData(void)
{
    DataCenter *dc = DataCenter_Get();
    u8 lcd_buf[64];
    u16 year = dc->calendar.year;
    u8 month = dc->calendar.month;
    u8 day = dc->calendar.day;
    u8 hour = dc->calendar.hour;
    u8 minute = dc->calendar.minute;
    u8 second = dc->calendar.second;

    // 1. 黑色背景
    LCD_Clear(BLACK);

    // 2. 紫色霓虹边框 (设置画笔颜色为品红)
    SET_PEN_COLOR(MAGENTA);  // MAGENTA = 0xF81F
    LCD_Draw_Rectangle(2, 2, 237, 317);
    RESTORE_PEN_COLOR();

    // 3. 大标题（荧光绿，带阴影效果：先画蓝色错位）
    LCD_DisplayString_color(32, 17, 24, (u8*)"CLIMATE NEXUS", BLUE, BLACK);   // 阴影
    LCD_DisplayString_color(30, 15, 24, (u8*)"CLIMATE NEXUS", GREEN, BLACK);  // 前景

    // 4. 传感器卡片（每个卡片用不同荧光色边框，内部文字同色）
    // SHT30 卡片 (荧光粉红)
    SET_PEN_COLOR(MAGENTA);
    LCD_Draw_Rectangle(10, 50, 230, 110);
    RESTORE_PEN_COLOR();
    LCD_DisplayString_color(20, 55, 16, (u8*)"[ SHT30 ]", MAGENTA, BLACK);
    sprintf((char*)lcd_buf, "Temp: %.2f C", dc->temp.sht30_temp);
    LCD_DisplayString_color(30, 75, 16, lcd_buf, MAGENTA, BLACK);
    sprintf((char*)lcd_buf, "Hum : %.2f %%", dc->temp.sht30_hum);
    LCD_DisplayString_color(30, 95, 16, lcd_buf, MAGENTA, BLACK);

    // DHT11 卡片 (荧光青，使用 GBLUE 0x07FF)
    SET_PEN_COLOR(GBLUE);
    LCD_Draw_Rectangle(10, 115, 230, 175);
    RESTORE_PEN_COLOR();
    LCD_DisplayString_color(20, 120, 16, (u8*)"[ DHT11 ]", GBLUE, BLACK);
    sprintf((char*)lcd_buf, "Temp: %d C", dc->temp.dht11_temp);
    LCD_DisplayString_color(30, 140, 16, lcd_buf, GBLUE, BLACK);
    sprintf((char*)lcd_buf, "Hum : %d %%", dc->temp.dht11_hum);
    LCD_DisplayString_color(30, 160, 16, lcd_buf, GBLUE, BLACK);

    // DS18B20 卡片 (荧光橙，无宏，使用数值 0xFD20)
    #define ORANGE 0xFD20
    SET_PEN_COLOR(ORANGE);
    LCD_Draw_Rectangle(10, 180, 230, 235);
    RESTORE_PEN_COLOR();
    LCD_DisplayString_color(20, 185, 16, (u8*)"[ DS18B20 ]", ORANGE, BLACK);
    sprintf((char*)lcd_buf, "Temp: %.2f C", dc->temp.ds18b20_temp);
    LCD_DisplayString_color(30, 210, 16, lcd_buf, ORANGE, BLACK);

    // 5. 底部时间区（黄色24点阵）
    sprintf((char*)lcd_buf, "%02d:%02d:%02d", hour, minute, second);
    LCD_DisplayString_color(45, 255, 24, (u8*)lcd_buf, YELLOW, BLACK);

}

// ---------- 全新日历显示（原设计已OK，仅微调）----------
static void DisplayCalendarData(void)
{
    DataCenter *dc = DataCenter_Get();
    u8 lcd_buf[32];
    u16 year = dc->calendar.year;
    u8 month = dc->calendar.month;
    u8 day = dc->calendar.day;
    u8 hour = dc->calendar.hour;
    u8 minute = dc->calendar.minute;
    u8 second = dc->calendar.second;

    u8 days = get_days_in_month(year, month);
    u8 first_weekday = get_weekday(year, month, 1);
    u8 start_col = (first_weekday + 6) % 7;  // 周一为0

    // 深灰色背景
    LCD_Clear(0x39E7);

    // 年月（亮黄）
    sprintf((char*)lcd_buf, "%04d-%02d", year, month);
    LCD_DisplayString_color(80, 15, 24, (u8*)lcd_buf, YELLOW, 0x39E7);

    // 星期（亮绿）
    const char *week_abbr[] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    for (int i = 0; i < 7; i++) {
        LCD_DisplayString_color(10 + i * 34 - 5, 45, 16, (u8*)week_abbr[i], GREEN, 0x39E7);
    }

    // 日期格子
    int row = 0, col = start_col;
    for (int d = 1; d <= days; d++) {
        int x = 10 + col * 34;
        int y = 55 + row * 25 + 10;
        sprintf((char*)lcd_buf, "%2d", d);

        if (d == day) {
            // 当天：白色文字，红色背景
            LCD_DisplayString_color(x, y, 16, (u8*)"  ", WHITE, RED);
            LCD_DisplayString_color(x, y, 16, (u8*)lcd_buf, WHITE, RED);
        } else {
            // 普通日期：黄色文字，深灰色背景
            LCD_DisplayString_color(x, y, 16, (u8*)lcd_buf, YELLOW, 0x39E7);
        }

        col++;
        if (col >= 7) {
            col = 0;
            row++;
        }
    }
}

// ---------- 全新秒表显示（超大数码管风格）----------
static void DisplayStopwatchData(void)
{
    DataCenter *dc = DataCenter_Get();
    u8 lcd_buf[64];
    uint32_t ms = dc->stopwatch.elapsed_ms;
    uint32_t minutes = ms / 60000;
    uint32_t seconds = (ms % 60000) / 1000;
    uint32_t milliseconds = ms % 1000;

    // 1. 纯黑背景
    LCD_Clear(BLACK);

    // 2. 亮绿色边框
    SET_PEN_COLOR(GREEN);
    LCD_Draw_Rectangle(5, 5, 234, 314);
    RESTORE_PEN_COLOR();

    // 3. 标题（艺术字效果）
    LCD_DisplayString_color(70, 20, 24, (u8*)"CHRONO", GREEN, BLACK);
    SET_PEN_COLOR(GREEN);
    LCD_Draw_Line(70, 45, 170, 45);
    RESTORE_PEN_COLOR();

    // 4. 时间显示（由于最大字体24，分钟:秒用24点阵两行模拟大效果）
    // 第一行：分钟
    sprintf((char*)lcd_buf, "%02u", minutes);
    LCD_DisplayString_color(20, 80, 24, (u8*)lcd_buf, YELLOW, BLACK);
    // 冒号
    LCD_DisplayString_color(20 + 24*2, 80, 24, (u8*)":", YELLOW, BLACK);
    // 第二行：秒
    sprintf((char*)lcd_buf, "%02u", seconds);
    LCD_DisplayString_color(20 + 24*3, 80, 24, (u8*)lcd_buf, YELLOW, BLACK);
    // 毫秒（24点阵）
    sprintf((char*)lcd_buf, ".%03u", milliseconds);
    LCD_DisplayString_color(20 + 24*6, 120, 16, (u8*)lcd_buf, GBLUE, BLACK);

    // 5. 状态指示灯（矩形色块+文字）
    const char *status_str = "";
    u16 status_color = BLACK;
    if (dc->stopwatch.status == 1) { // Running
        status_str = "RUNNING";
        status_color = GREEN;
    } else if (dc->stopwatch.status == 2) { // Paused
        status_str = "PAUSED";
        status_color = YELLOW;
    } else {
        status_str = "STOPPED";
        status_color = RED;
    }
    // 画色块
    SET_PEN_COLOR(status_color);
    LCD_Draw_Rectangle(30, 200, 50, 220);
    RESTORE_PEN_COLOR();
    LCD_DisplayString_color(60, 200, 16, (u8*)status_str, status_color, BLACK);
}

// ---------- 功能函数（进入后循环显示，按KEY0返回）----------
void func_show_temp(void)
{
    while(1) {
        DisplayTempData();
        for (int i = 0; i < 20; i++) {
            vTaskDelay(pdMS_TO_TICKS(50));
            if (KEY_Scan() == 1) {
                DrawMenu();
                return;
            }
        }
    }
}

void func_show_cal(void)
{
    while(1) {
        DisplayCalendarData();
        for (int i = 0; i < 20; i++) {
            vTaskDelay(pdMS_TO_TICKS(50));
            if (KEY_Scan() == 1) {
                DrawMenu();
                return;
            }
        }
    }
}

void func_show_Stopwatch(void)
{
    while(1) {
        DisplayStopwatchData();
        for (int i = 0; i < 20; i++) {
            vTaskDelay(pdMS_TO_TICKS(50));
            if (KEY_Scan() == 1) {
                DrawMenu();
                return;
            }
        }
    }
}

void func_reboot(void)
{
    NVIC_SystemReset();
}

// ---------- 菜单绘制（垂直文字列表，高对比度）----------
static void DrawMenuItem(u8 index, u8 selected)
{
    u16 y_start = 70;
    u16 line_height = 40;
    u16 x = 30;
    u16 y = y_start + index * line_height;
    u8 buf[20];
    sprintf((char*)buf, " %d. %s", index+1, menu_items[index].name);

    if (selected) {
        LCD_DisplayString_color(x, y, 16, buf, WHITE, 0x1D7B); // 字体改为16
    } else {
        LCD_DisplayString_color(x, y, 16, buf, WHITE, BLACK);
    }
}

static void DrawMenu(void)
{
    LCD_Clear(BLACK);  // 黑色背景
    // 画一个炫酷标题
    LCD_DisplayString_color(80, 20, 24, (u8*)"=== MENU ===", GBLUE, BLACK); // 亮青色

    for (u8 i = 0; i < MENU_ITEMS; i++) {
        DrawMenuItem(i, (i == current_index));
    }

    // 底部操作指南
    LCD_DisplayString_color(10, 300, 12, (u8*)"KEY1:Enter  KEY2:Down  KEY3:Up", GRAY, BLACK);
}

// ---------- 按键扫描（保持不变）----------
static u8 KEY_Scan(void)
{
    static KeyState state[4] = {KEY_STATE_IDLE, KEY_STATE_IDLE, KEY_STATE_IDLE, KEY_STATE_IDLE};
    static TickType_t press_time[4] = {0};
    u8 cur_state;
    u8 key_return = 0;

    for (u8 i = 0; i < 4; i++) {
        cur_state = button_state(i);

        switch (state[i]) {
            case KEY_STATE_IDLE:
                if (cur_state == 1) {
                    state[i] = KEY_STATE_PRESS_DETECTED;
                    press_time[i] = xTaskGetTickCount();
                }
                break;

            case KEY_STATE_PRESS_DETECTED:
                if (cur_state == 1) {
                    if ((xTaskGetTickCount() - press_time[i]) >= KEY_DEBOUNCE_TICKS) {
                        state[i] = KEY_STATE_PRESSED;
                        key_return = i + 1;
                    }
                } else {
                    state[i] = KEY_STATE_IDLE;
                }
                break;

            case KEY_STATE_PRESSED:
                if (cur_state == 0) {
                    state[i] = KEY_STATE_RELEASE_DETECTED;
                    press_time[i] = xTaskGetTickCount();
                }
                break;

            case KEY_STATE_RELEASE_DETECTED:
                if (cur_state == 0) {
                    if ((xTaskGetTickCount() - press_time[i]) >= KEY_DEBOUNCE_TICKS) {
                        state[i] = KEY_STATE_IDLE;
                    }
                } else {
                    state[i] = KEY_STATE_PRESSED;
                }
                break;
        }
    }
    return key_return;
}

// ---------- 菜单初始化----------
void Menu_Init(void)
{
    current_index = 0;
    DrawMenu();
}

// ---------- 菜单主循环----------
void Menu_Main(void)
{
    u8 key;

    Menu_Init();

    while (1) {
        key = KEY_Scan();
        switch (key) {
            case 4:   // KEY3：上一个
                if (current_index > 0) {
                    DrawMenuItem(current_index, 0);
                    current_index--;
                    DrawMenuItem(current_index, 1);
                }
                break;
            case 3:   // KEY2：下一个
                if (current_index < MENU_ITEMS - 1) {
                    DrawMenuItem(current_index, 0);
                    current_index++;
                    DrawMenuItem(current_index, 1);
                }
                break;
            case 2:   // KEY1：确定进入
                // 短暂显示功能名称后进入
                LCD_Clear(BLACK);

                if (menu_items[current_index].func != NULL) {
                    menu_items[current_index].func();
                } else {
                    DrawMenu();
                }
                break;
            case 1:   // KEY0：在菜单层忽略
            default:
                break;
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}

