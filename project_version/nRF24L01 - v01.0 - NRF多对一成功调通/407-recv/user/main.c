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
#include "nrf24l01.h"
#include "string.h"
     
int main(void)
{	
	// 地址数据管道  LSByte is written first 低字节先写入
	u8 rxAddr0[] = {0x50, 0x40, 0x30, 0x20, 0x10};  // 不用 0x7878787878 简单重复的地址
	u8 rxAddr1[] = {0xF1, 0xB6, 0xB5, 0xB4, 0xB3};  // 0xB3B4B5B6F1 
	u8 rxAddr2[] = {0xCD, 0xB6, 0xB5, 0xB4, 0xB3};  // 0xB3B4B5B6CD
	u8 rxAddr3[] = {0xA3, 0xB6, 0xB5, 0xB4, 0xB3};  // 0xB3B4B5B6A3
	u8 rxAddr4[] = {0x0F, 0xB6, 0xB5, 0xB4, 0xB3};  // 0xB3B4B5B60F
	u8 rxAddr5[] = {0x05, 0xB6, 0xB5, 0xB4, 0xB3};  // 0xB3B4B5B605
	
	// 显示缓冲区
	char LCD_buf[50];
	u32 sys_tick = 0;
	
    u8 ret;
    struct nrf_msg_st msg;
	struct nrf_msg_st data0;
	char ret_str[64] = {0};
	char Dht_Temp_str[64] = {0};
	

	
	
    
    led_init();
    delay_init();
    LCD_Init();

    SPI_NRF_Init();

    LCD_Display_Dir(L2R_U2D);
    LCD_Clear(0xf800);
    
    BRUSH_COLOR = 0xfff0;
    BACK_COLOR = 0xf800;
    
    // 检查NRF模块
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

    
	NRF_RX_Mode(0, rxAddr0, 17, sizeof(struct nrf_msg_st));
    NRF_RX_Mode(1, rxAddr1, 17, sizeof(struct nrf_msg_st));
    NRF_RX_Mode(2, rxAddr2, 17, sizeof(struct nrf_msg_st));
    NRF_RX_Mode(3, rxAddr3, 17, sizeof(struct nrf_msg_st));
    NRF_RX_Mode(4, rxAddr4, 17, sizeof(struct nrf_msg_st));
    NRF_RX_Mode(5, rxAddr5, 17, sizeof(struct nrf_msg_st));
	
	
	
    LCD_DisplayString(10, 40, 16, (u8 *)"Multi-Channel RX");
    LCD_DisplayString(10, 80, 16, (u8 *)"Waiting for nodes...");
    
    while(1) 
    {
		ret = NRF_Rx_Dat((u8 *) & msg, sizeof(struct nrf_msg_st));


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
			
			sprintf(LCD_buf, "Node %d Data:", msg.f_num);
			LCD_DisplayString(20, 150, 16, (u8 *)LCD_buf);
			
			sprintf(LCD_buf, "DHT:%d,%d", msg.Dht_Hum, msg.Dht_Temp);
			LCD_DisplayString(20, 180, 16, (u8 *)LCD_buf);
			
			sprintf(LCD_buf, "SHT:%.2f,%.2f", msg.Sht_Temp, msg.Sht_Hum);
			LCD_DisplayString(20, 210, 16, (u8 *)LCD_buf);
			
			sprintf(LCD_buf, "BUF:%s", msg.buf);
			LCD_DisplayString(20, 240, 16, (u8 *)LCD_buf);
        }
        else 
		{
            LCD_DisplayString(20, 260, 24, (u8 * )"rx_error");;
        }
        sys_tick++;
        delay_ms(10);
    }
}

