#include "led.h"
#include "buzzer.h"
#include "switch.h"
#include "button.h"
#include "delay.h"
#include "eint.h"
#include "wdt.h"
#include "uart.h" 
#include "lcd.h"
#include "ds18b20.h"
#include "dht.h"
#include "pm.h"
#include "rtc.h"
#include "stdio.h"
#include "eeprom.h"
#include "esp8266.h"
#include "iot.h"
#include "nrf24l01.h"
#include "string.h"
#include "image.h"
#include "music_bar.h"

// 宏定义
#define CLEAR_COLOR BLACK  // 清屏填充色
#define PAINTBRUSH_COLOR RED  // 画笔颜色
#define BACKGROUND_COLOR BLACK  // 背景颜色
#define PIPE 17  // 管道号

// 物联网
#define API_KEY "eyJpYXQiOjE3NzMyODA5NjEsImV4cCI6MjA4ODY0MDk2MSwiYWxnIjoiSFMyNTYifQ.eyJpZCI6NTc0OH0.GD23nld3ap5ZFowPx1bAcqpOTDhJxJIp4s4p8MoM3xg:";
#define DEVICE 5862  // 设备编号
#define TEMP_SENSOR 16559  // 温度传感器
#define HUM_SENSOR 16556  // 湿度传感器
#define BUTTON_SENSOR 16561  // 湿度传感器


// WiFi 接收数据回调函数
void recv_handler(char *buf, int len)
{
	char *v = NULL;
	
	v = strstr(buf, "true");
	if(v != NULL)
		buzzer_on();
	else
		buzzer_off();
}

int main(void)
{
	// 地址数据管道  LSByte is written first 低字节先写入
	u8 rxAddr0[] = {0x50, 0x40, 0x30, 0x20, 0x10};  // 不用 0x7878787878 简单重复的地址
	u8 rxAddr1[] = {0xF1, 0xB6, 0xB5, 0xB4, 0xB3};  // 0xB3B4B5B6F1 
	u8 rxAddr2[] = {0xCD, 0xB6, 0xB5, 0xB4, 0xB3};  // 0xB3B4B5B6CD
	u8 rxAddr3[] = {0xA3, 0xB6, 0xB5, 0xB4, 0xB3};  // 0xB3B4B5B6A3
	u8 rxAddr4[] = {0x0F, 0xB6, 0xB5, 0xB4, 0xB3};  // 0xB3B4B5B60F
	u8 rxAddr5[] = {0x05, 0xB6, 0xB5, 0xB4, 0xB3};  // 0xB3B4B5B605
	
	// 定义变量
	u8 LCD_buf[64];  // 显示缓冲区
    u8 ret = 0;  // 返回结果
    struct nrf_msg_st msg = {0};  // 数据包结构体
	struct nrf_msg_st data0 = {0};  // 数据包结构体
	
	// 当前时间
	struct time_st ct = {0};  
	parse_compile_time(&ct);  // 获取当前系统时间
	
	// 初始化外设
    led_init();
	buzzer_init();
	switch_init();
	button_init();
    delay_init();
    LCD_Init();
    SPI_NRF_Init();
	rtc_init(&ct);
	eeprom_init();
	esp8266_init();
	
	// LCD 设置
    LCD_Display_Dir(L2R_U2D);  // 设置 LCD 竖屏显示   
	LCD_Clear(CLEAR_COLOR);  // 清屏
	BRUSH_COLOR = PAINTBRUSH_COLOR;  // 画笔颜色
	BACK_COLOR = BACKGROUND_COLOR;  // 背景颜色
	
	// 开机连接 WiFi
	led_on(0);
	led_on(1);
	led_on(2);
	LCD_Draw_Picture(0, 0, 239, 319, (u16 *)gImage_image);  // 开机图片
	//esp8266_link_wifi("xinming", "114511");  // 连接 WiFi
	delay_ms(500);
	//led_off(0);
	//delay_ms(1500);
	
	set_wifi_recv_handler(recv_handler);  // 设置回调函数
	
	LCD_Clear(CLEAR_COLOR);  // 清屏

	// 开机载入
	MusicBars_Main();
	
	LCD_Clear(CLEAR_COLOR);  // 清屏

    // 检查 NRF 模块
    ret = NRF_Check();
    if (ret == SUCCESS) 
    {
        LCD_DisplayString(10, 5, 24, (u8 *)"NRF24L01 OK");
    } 
    else 
    {
        LCD_DisplayString(10, 5, 24, (u8 *)"NRF24L01 Error");
        while(1);
    }

    // 配置并进入接收模式
	NRF_RX_Mode(0, rxAddr0, PIPE, sizeof(struct nrf_msg_st));
    NRF_RX_Mode(1, rxAddr1, PIPE, sizeof(struct nrf_msg_st));
    NRF_RX_Mode(2, rxAddr2, PIPE, sizeof(struct nrf_msg_st));
    NRF_RX_Mode(3, rxAddr3, PIPE, sizeof(struct nrf_msg_st));
    NRF_RX_Mode(4, rxAddr4, PIPE, sizeof(struct nrf_msg_st));
    NRF_RX_Mode(5, rxAddr5, PIPE, sizeof(struct nrf_msg_st));
 
    while(1) 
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

