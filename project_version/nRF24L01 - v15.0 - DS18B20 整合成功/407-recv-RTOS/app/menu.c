#include "menu.h"
#include "data_center.h"
#include "rtc.h"

#define KEY_DEBOUNCE_TICKS  pdMS_TO_TICKS(20)  // 去抖时间
#define KEY_LONG_PRESS_TICKS pdMS_TO_TICKS(1000) // 长按时间（可选）

typedef enum {
    KEY_STATE_IDLE,
    KEY_STATE_PRESS_DETECTED,
    KEY_STATE_PRESSED,
    KEY_STATE_RELEASE_DETECTED
} KeyState;

static void DrawMenuItem(u8 index, u8 selected);
static void DrawMenu(void);
static u8 KEY_Scan(void);

// 显示温度数据的函数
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
    
    LCD_Clear(BLACK);
    
    // 显示标题
    LCD_DisplayString_color(80, 20, 24, (u8*)"Temperature", GREEN, BLACK);
    
    // 显示节点信息
    sprintf((char*)lcd_buf, "Node ID: %d", dc->temp.node_id);
    LCD_DisplayString_color(20, 60, 16, lcd_buf, YELLOW, BLACK);
    
    // 显示 SHT30 数据
    LCD_DisplayString_color(20, 90, 16, (u8*)"SHT30:", CYAN, BLACK);
    sprintf((char*)lcd_buf, "Temp: %.2f C", dc->temp.sht30_temp);
    LCD_DisplayString_color(30, 110, 16, lcd_buf, WHITE, BLACK);
    sprintf((char*)lcd_buf, "Hum : %.2f %%", dc->temp.sht30_hum);
    LCD_DisplayString_color(30, 130, 16, lcd_buf, WHITE, BLACK);
    
    // 显示 DHT11 数据
    LCD_DisplayString_color(20, 160, 16, (u8*)"DHT11:", CYAN, BLACK);
    sprintf((char*)lcd_buf, "Temp: %d C", dc->temp.dht11_temp);
    LCD_DisplayString_color(30, 180, 16, lcd_buf, WHITE, BLACK);
    sprintf((char*)lcd_buf, "Hum : %d %%", dc->temp.dht11_hum);
    LCD_DisplayString_color(30, 200, 16, lcd_buf, WHITE, BLACK);
    
    // 显示 DS18B20 数据
    LCD_DisplayString_color(20, 220, 16, (u8*)"DS18B20:", CYAN, BLACK);
    sprintf((char*)lcd_buf, "Temp: %.2f C", dc->temp.ds18b20_temp);
    LCD_DisplayString_color(30, 240, 16, lcd_buf, WHITE, BLACK);
    
    // 显示更新时间
    //u32 elapsed = (xTaskGetTickCount() - dc->temp.update_time) * portTICK_PERIOD_MS;
    //sprintf((char*)lcd_buf, "Update: %ud ms ago", elapsed);
	sprintf((char*)lcd_buf, "Time: %d-%02d-%02d %02d:%02d:%02d", year, month, day, hour, minute, second);
    LCD_DisplayString_color(20, 270, 12, lcd_buf, GRAY, BLACK);
    
    // 显示提示信息
    LCD_DisplayString_color(40, 300, 16, (u8*)"Press KEY0 to exit", YELLOW, BLACK);
}

// 显示舵机数据的函数
static void DisplayServoData(void)
{
    DataCenter *dc = DataCenter_Get();
    u8 lcd_buf[64];
	u16 year = dc->calendar.year;
    u8 month = dc->calendar.month;
    u8 day = dc->calendar.day;
    u8 hour = dc->calendar.hour;
    u8 minute = dc->calendar.minute;
    u8 second = dc->calendar.second;
    
    LCD_Clear(BLACK);
    
    LCD_DisplayString_color(100, 20, 24, (u8*)"Servo", GREEN, BLACK);
    
    sprintf((char*)lcd_buf, "Node ID: %d", dc->servo.node_id);
    LCD_DisplayString_color(20, 60, 16, lcd_buf, YELLOW, BLACK);
    
    sprintf((char*)lcd_buf, "Roll: %.2f deg", dc->servo.roll);
    LCD_DisplayString_color(20, 100, 24, lcd_buf, WHITE, BLACK);
    
    sprintf((char*)lcd_buf, "Pitch: %.2f deg", dc->servo.pitch);
    LCD_DisplayString_color(20, 140, 24, lcd_buf, WHITE, BLACK);
    
    //u32 elapsed = (xTaskGetTickCount() - dc->servo.update_time) * portTICK_PERIOD_MS;
    //sprintf((char*)lcd_buf, "Update: %ud ms ago", elapsed);
	sprintf((char*)lcd_buf, "Time: %d-%02d-%02d %02d:%02d:%02d", year, month, day, hour, minute, second);
    LCD_DisplayString_color(20, 200, 12, lcd_buf, GRAY, BLACK);
    
    LCD_DisplayString_color(40, 280, 16, (u8*)"Press KEY0 to exit", YELLOW, BLACK);
}

// 显示计算器数据的函数
static void DisplayCalcData(void)
{
    DataCenter *dc = DataCenter_Get();
    u8 lcd_buf[64];
	u16 year = dc->calendar.year;
    u8 month = dc->calendar.month;
    u8 day = dc->calendar.day;
    u8 hour = dc->calendar.hour;
    u8 minute = dc->calendar.minute;
    u8 second = dc->calendar.second;
    
    LCD_Clear(BLACK);
    
    LCD_DisplayString_color(80, 20, 24, (u8*)"Calculator", GREEN, BLACK);
    
    sprintf((char*)lcd_buf, "Node ID: %d", dc->calc.node_id);
    LCD_DisplayString_color(20, 60, 16, lcd_buf, YELLOW, BLACK);
    
    sprintf((char*)lcd_buf, "Expr: %s", dc->calc.expression);
    LCD_DisplayString_color(20, 100, 16, lcd_buf, WHITE, BLACK);
    
    sprintf((char*)lcd_buf, "Result: %.2f", dc->calc.result);
    LCD_DisplayString_color(20, 140, 24, lcd_buf, WHITE, BLACK);
    
    //u32 elapsed = (xTaskGetTickCount() - dc->calc.update_time) * portTICK_PERIOD_MS;
    //sprintf((char*)lcd_buf, "Update: %ud ms ago", elapsed);
	sprintf((char*)lcd_buf, "Time: %d-%02d-%02d %02d:%02d:%02d", year, month, day, hour, minute, second);
    LCD_DisplayString_color(20, 200, 12, lcd_buf, GRAY, BLACK);
    
    LCD_DisplayString_color(40, 280, 16, (u8*)"Press KEY0 to exit", YELLOW, BLACK);
}

// 显示日历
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

    // 计算当月天数和第一天星期几
    u8 days = get_days_in_month(year, month);
    u8 first_weekday = get_weekday(year, month, 1);  // 0=星期日
	u8 start_col = (first_weekday + 6) % 7;  // 转换为周一为0，周日为6

    LCD_Clear(BLACK);

    // 第一行：年月
    sprintf((char*)lcd_buf, "%04d-%02d", year, month);
    //LCD_DisplayString_color(90, 10, 24, (u8*)lcd_buf, GREEN, BLACK);
	LCD_DisplayString_color(70, 15, 24, (u8*)lcd_buf, GREEN, BLACK);

    // 第二行：星期缩写
    const char *week_abbr[] = {"Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    for (int i = 0; i < 7; i++) {
        //LCD_DisplayString_color(10 + i * 34, 35, 12, (u8*)week_abbr[i], YELLOW, BLACK);
		LCD_DisplayString_color(10 + i * 34 - 5, 45, 16, (u8*)week_abbr[i], YELLOW, BLACK);
    }

    // 绘制日期格子
    int row = 0, col = start_col;  // col 0~6
    for (int d = 1; d <= days; d++) {
		int x = 10 + col * 34;
        int y = 55 + row * 25 + 10;
        sprintf((char*)lcd_buf, "%2d", d);
        if (d == day) {
            // 高亮当天：白色背景黑色字（假设背景色可单独设置，若无则加边框）
            // 这里简单用白色文字加下划线示意，您可按需修改
            LCD_DisplayString_color(x, y, 16, (u8*)"   ", WHITE, BLACK); // 背景色填充
            LCD_DisplayString_color(x, y, 16, (u8*)lcd_buf, BLACK, WHITE);
        } else {
            LCD_DisplayString_color(x, y, 16, (u8*)lcd_buf, WHITE, BLACK);
        }
        col++;
        if (col >= 7) 
		{
            col = 0;
            row++;
        }
    }

    // 底部显示当前时间
    sprintf((char*)lcd_buf, "%02d:%02d:%02d", hour, minute, second);
    LCD_DisplayString_color(70, 220, 24, (u8*)lcd_buf, CYAN, BLACK);
	LCD_DisplayString_color(40, 280, 16, (u8*)"Press KEY0 to exit", YELLOW, BLACK);
}

// 显示秒表数据的函数
static void DisplayStopwatchData(void)
{
    DataCenter *dc = DataCenter_Get();
    u8 lcd_buf[64];
    uint32_t ms = dc->stopwatch.elapsed_ms;
    uint32_t minutes = ms / 60000;
    uint32_t seconds = (ms % 60000) / 1000;
    uint32_t milliseconds = ms % 1000;
	u16 year = dc->calendar.year;
    u8 month = dc->calendar.month;
    u8 day = dc->calendar.day;
    u8 hour = dc->calendar.hour;
    u8 minute = dc->calendar.minute;
    u8 second = dc->calendar.second;
    
    LCD_Clear(BLACK);
    
    LCD_DisplayString_color(80, 20, 24, (u8*)"Stopwatch", GREEN, BLACK);
    
    sprintf((char*)lcd_buf, "Node ID: %d", dc->stopwatch.node_id);
    LCD_DisplayString_color(20, 60, 16, lcd_buf, YELLOW, BLACK);
    
    // 显示时间
    sprintf((char*)lcd_buf, "%02ud:%02ud.%03ud", minutes, seconds, milliseconds);
    LCD_DisplayString_color(30, 100, 24, lcd_buf, WHITE, BLACK);
    
    // 显示状态
    const char *status_str = "Stopped";
    if (dc->stopwatch.status == 1) status_str = "Running";
    else if (dc->stopwatch.status == 2) status_str = "Paused";
    
    sprintf((char*)lcd_buf, "Status: %s", status_str);
    LCD_DisplayString_color(20, 140, 16, lcd_buf, WHITE, BLACK);
    
    //sprintf((char*)lcd_buf, "Update: %ud ms ago", (xTaskGetTickCount() - dc->stopwatch.update_time) * portTICK_PERIOD_MS);
	sprintf((char*)lcd_buf, "Time: %d-%02d-%02d %02d:%02d:%02d", year, month, day, hour, minute, second);
    LCD_DisplayString_color(20, 200, 12, lcd_buf, GRAY, BLACK);
    
    LCD_DisplayString_color(40, 280, 16, (u8*)"Press KEY0 to exit", YELLOW, BLACK);
}

void func_show_temp(void)
{
    while(1) {
        DisplayTempData();  // 每次刷新显示最新数据
        
        // 等待 1s，期间检测 KEY0 按下
        for (int i = 0; i < 20; i++) {  // 20 * 50ms = 1000ms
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
	while(1)
    {
        DisplayCalendarData();  // 刷新显示
        for (int i = 0; i < 20; i++)  // 20 * 50ms = 1s，可调整
        {
            vTaskDelay(pdMS_TO_TICKS(50));
            if (KEY_Scan() == 1)  // KEY0按下退出
            {
                DrawMenu();
                return;
            }
        }
    }
}

void func_show_calculator(void)
{
	while(1)
    {
        DisplayCalcData();  // 刷新显示
        for (int i = 0; i < 20; i++)  // 20 * 50ms = 1s，可调整
        {
            vTaskDelay(pdMS_TO_TICKS(50));
            if (KEY_Scan() == 1)  // KEY0按下退出
            {
                DrawMenu();
                return;
            }
        }
    }
}

void func_show_Stopwatch(void)
{
	while(1)
    {
        DisplayStopwatchData();  // 刷新显示
        for (int i = 0; i < 20; i++)  // 20 * 50ms = 1s，可调整
        {
            vTaskDelay(pdMS_TO_TICKS(50));
            if (KEY_Scan() == 1)  // KEY0按下退出
            {
                DrawMenu();
                return;
            }
        }
    }
}

void func_show_Servo(void)
{
	while(1)
    {
        DisplayServoData();  // 刷新显示
        for (int i = 0; i < 20; i++)  // 20 * 50ms = 1s，可调整
        {
            vTaskDelay(pdMS_TO_TICKS(50));
            if (KEY_Scan() == 1)  // KEY0按下退出
            {
                DrawMenu();
                return;
            }
        }
    }
}


void func_reboot(void)
{
    NVIC_SystemReset();  // 软复位
}

// 绘制单个菜单格子
static void DrawMenuItem(u8 index, u8 selected)
{
    u8 col = index % 2;  // 列：0左，1右
    u8 row = index / 2;  // 行：0上，1中，2下
    u16 x0 = col * (lcd_width / 2);
    u16 y0 = row * (lcd_height / 3);
    u16 x1 = (col + 1) * (lcd_width / 2) - 1;
    u16 y1 = (row + 1) * (lcd_height / 3) - 1;
    
    // 绘制白色边框（可选）
    LCD_Draw_Rectangle(x0, y0, x1, y1);
    
    // 绘制图片区域（暂用蓝色填充矩形代替，尺寸可调整）
    u16 img_w = 60, img_h = 50;
    u16 img_x = x0 + (lcd_width/4) - img_w/2;
    u16 img_y = y0 + (lcd_height/6) - img_h/2;
	LCD_Draw_Picture(img_x, img_y, img_x + img_w - 1, img_y + img_h - 1, (u16 *)(menu_items[index].gImage));  // 开机图片
    
    // 绘制底部文字
	u16 text_color = selected ? GREEN : RED;
	u8 text_len = strlen(menu_items[index].name);
	u16 text_x = img_x + img_w/2 - (text_len * 8)/2; // 水平居中于蓝色矩形
	u16 text_y = img_y + img_h + 5; // 蓝色矩形下方5像素
	// 确保不超出格子范围（可选）
	if (text_x < x0) text_x = x0;
	if (text_x + text_len*8 > x1) text_x = x1 - text_len*8;
	LCD_DisplayString_color(text_x, text_y, 16, (u8*)menu_items[index].name, text_color, BLACK);
}

// 绘制整个菜单
static void DrawMenu(void)
{
    LCD_Clear(BLACK);  // 清屏
    for (u8 i = 0; i < MENU_ITEMS; i++) {
        DrawMenuItem(i, (i == current_index));
    }
}

// 按键扫描，返回按键号：1=KEY0, 2=KEY1, 3=KEY2, 4=KEY3，0=无按键
static u8 KEY_Scan(void)
{
    static KeyState state[4] = {KEY_STATE_IDLE, KEY_STATE_IDLE, KEY_STATE_IDLE, KEY_STATE_IDLE};
    static TickType_t press_time[4] = {0};
    u8 cur_state;
    u8 key_return = 0;
    
    for (u8 i = 0; i < 4; i++) {
        cur_state = button_state(i);  // 1:按下, 0:松开
        
        switch (state[i]) {
            case KEY_STATE_IDLE:
                if (cur_state == 1) {
                    // 检测到按下，进入去抖状态
                    state[i] = KEY_STATE_PRESS_DETECTED;
                    press_time[i] = xTaskGetTickCount();
                }
                break;
                
            case KEY_STATE_PRESS_DETECTED:
                if (cur_state == 1) {
                    // 持续按下超过去抖时间，确认为有效按下
                    if ((xTaskGetTickCount() - press_time[i]) >= KEY_DEBOUNCE_TICKS) {
                        state[i] = KEY_STATE_PRESSED;
                        // 返回按键号（只返回一次，类似边沿触发）
                        key_return = i + 1;
                    }
                } else {
                    // 抖动消失，回到空闲
                    state[i] = KEY_STATE_IDLE;
                }
                break;
                
            case KEY_STATE_PRESSED:
                if (cur_state == 0) {
                    // 检测到释放，进入释放去抖
                    state[i] = KEY_STATE_RELEASE_DETECTED;
                    press_time[i] = xTaskGetTickCount();
                }
                // 可以在这里处理长按逻辑，如果需要
                break;
                
            case KEY_STATE_RELEASE_DETECTED:
                if (cur_state == 0) {
                    if ((xTaskGetTickCount() - press_time[i]) >= KEY_DEBOUNCE_TICKS) {
                        // 释放确认，回到空闲
                        state[i] = KEY_STATE_IDLE;
                    }
                } else {
                    // 释放过程中又按下，回到按下状态
                    state[i] = KEY_STATE_PRESSED;
                }
                break;
        }
    }
    
    return key_return;
}


// 菜单初始化函数
void Menu_Init(void)
{
    current_index = 0;
    DrawMenu();
}

// 菜单主函数（在 NRF_MainLoop 中调用）
void Menu_Main(void)
{
    u8 key;
    
	Menu_Init();  // 使用初始化函数
    
    while (1) {
        key = KEY_Scan();
        switch (key) {
            case 4:   // KEY3：上一个
                if (current_index > 0) {
                    DrawMenuItem(current_index, 0);   // 取消原选中高亮
                    current_index--;
                    DrawMenuItem(current_index, 1);   // 绘制新选中高亮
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
                // 清屏并显示功能名称
				// todo 将来在显示一下图片和顶部文字
                LCD_Clear(BLACK);
                LCD_DisplayString(50, 150, 24, (u8*)menu_items[current_index].name);
                vTaskDelay(pdMS_TO_TICKS(1000));   // 显示1秒
                
                // 调用对应的功能函数（如果有）
                if (menu_items[current_index].func != NULL) {
                    menu_items[current_index].func();
                } else {
                    // 暂无功能，返回菜单
                    DrawMenu();
                }
                break;
            case 1:   // KEY0：退出当前功能（在菜单层忽略）
                // 按需求，KEY0 是在进入功能后返回菜单用，在菜单层按下不做处理
                break;
            default:
                break;
        }
        vTaskDelay(pdMS_TO_TICKS(50));   // 避免空转
    }
}


