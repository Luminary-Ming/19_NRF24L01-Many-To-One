#include "menu.h"

void func_show_temp(void)
{
			
		ret = NRF_Rx_Dat((u8 *) & msg, sizeof(struct nrf_msg_st));
		get_time(&ct);

		switch (msg.f_num) 
		{
			case 1:
				data0.Sht_Temp = msg.Sht_Temp;
				data0.Sht_Hum = msg.Sht_Hum;;
				break;
			case 2:
				data0.Dht_Temp = msg.Dht_Temp;
				data0.Dht_Hum = msg.Dht_Hum;;
				break;
			case 3:
				data0.Dht_Temp = msg.Dht_Temp;
				data0.Dht_Hum = msg.Dht_Hum;;
				break;
        }
		
        
        if(ret == RX_DR)
        {
           // 显示接收到的数据
			LCD_DisplayString(10, 120, 16, (u8 *)"Received OK!   ");
			
			sprintf((char *)LCD_buf, "Node %d Data:", msg.f_num);
			LCD_DisplayString(20, 150, 16, LCD_buf);
			
			sprintf((char *)LCD_buf, "DHT:%d,%d", msg.Dht_Hum, msg.Dht_Temp);
			LCD_DisplayString(20, 180, 16, LCD_buf);
			
			sprintf((char *)LCD_buf, "SHT:%.2f,%.2f", msg.Sht_Temp, msg.Sht_Hum);
			LCD_DisplayString(20, 210, 16, LCD_buf);
			
			sprintf((char *)LCD_buf, "BUF:%s", msg.buf);
			LCD_DisplayString(20, 240, 16, LCD_buf);
			
			sprintf((char *)LCD_buf, "%d-%02d-%02d %d", 2026, ct.M, ct.D, 7);
			LCD_DisplayString(20, 270, 16, LCD_buf);
			sprintf((char *)LCD_buf, "%02d:%02d:%02d", ct.h, ct.m, ct.s);
			LCD_DisplayString(20, 300, 16, LCD_buf);
        }
        else 
		{
            LCD_DisplayString(20, 260, 24, (u8 * )"rx_error");;
        }

        delay_ms(10);
    }
}

void func_show_cal(void)
{
}

void func_show_calculator(void)
{
}

void func_show_Stopwatch(void)
{
}

void func_show_Servo(void)
{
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
    static u8 last_state[4] = {0,0,0,0};   // 上一次按键状态
    static u32 last_time[4] = {0,0,0,0};   // 上一次状态变化时间
    u8 cur_state;
    
    for (u8 i = 0; i < 4; i++) {
        cur_state = button_state(i);        // 按下为1，松开为0
        if (cur_state != last_state[i]) {
            last_time[i] = xTaskGetTickCount();
            last_state[i] = cur_state;
        }
        if (cur_state == 1 && (xTaskGetTickCount() - last_time[i]) > pdMS_TO_TICKS(20)) {
            // 按键稳定按下，等待释放后再返回（避免长按重复触发）
            while (button_state(i) == 1) {
                vTaskDelay(pdMS_TO_TICKS(10));
            }
            return i + 1;   // KEY0 -> 1, KEY1 -> 2, KEY2 -> 3, KEY3 -> 4
        }
    }
    return 0;
}

// 菜单主函数（在 NRF_MainLoop 中调用）
void Menu_Main(void)
{
    u8 key;
    
    DrawMenu();   // 初始绘制
    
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


