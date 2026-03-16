#include "led.h"
#include "buzzer.h"
#include "button.h"
#include "delay.h"
#include "eint.h"
#include "iwdg.h"
#include "usart1.h"
#include "stdio.h"
#include "stdlib.h"
#include "dht.h"
#include "eeprom.h"
#include "sht.h"
#include "oled.h"
#include "ldt.h"
#include "adj_res.h"
#include "rtc.h"
#include "nrf24l01.h"
#include "string.h"
#include "ds18b20.h"

// 管道配置
#define NODE_ID 1  // 当前管道ID

// 地址数据管道  LSByte is written first 低字节先写入
#if NODE_ID == 0
    u8 txAddr[] = {0x50, 0x40, 0x30, 0x20, 0x10};  // Pipe0 不用 0x7878787878 简单重复的地址
#elif NODE_ID == 1
    u8 txAddr[] = {0xF1, 0xB6, 0xB5, 0xB4, 0xB3};  // Pipe1 0xB3B4B5B6F1    
#elif NODE_ID == 2
    u8 txAddr[] = {0xCD, 0xB6, 0xB5, 0xB4, 0xB3};   // Pipe2 0xB3B4B5B6CD
#elif NODE_ID == 3
    u8 txAddr[] = {0xA3, 0xB6, 0xB5, 0xB4, 0xB3};   // Pipe3 0xB3B4B5B6A3
#elif NODE_ID == 4
    u8 txAddr[] = {0x0F, 0xB6, 0xB5, 0xB4, 0xB3};  // Pipe4 0xB3B4B5B60F
#elif NODE_ID == 5
    u8 txAddr[] = {0x05, 0xB6, 0xB5, 0xB4, 0xB3};  // Pipe5 0xB3B4B5B605
#else
    u8 txAddr[] = {0x50, 0x40, 0x30, 0x20, 0x10};  // 默认
#endif

int main(void)
{
	// 定义变量
	u32 random_delay = 0;  // 随机延迟, 避免多个管道同时发送, 产生数据碰撞
	u8 ret = 0;  // 接受是否成功连接的结果
	struct nrf_msg_st tx_msg;  // 数据包结构体
	u8 OLED_Buf[32] = {0};  // OLED 显示缓冲区
	
    char Dht_Data[5] = {0};  // 存储 DHT11 采集的数据
    double Sht_Data[2] = {0};  // 存储 SHT30 采集的数据
	int Adj_Res_Value = 0;  // 存储 AD 转换之后的结果
	short temp_raw = 0;   // 存储 DS18B20 返回的放大 100 倍的温度值
    u8 show_buf[4] = {0}; // 数码管显示缓冲区
    u8 i = 0;
	
    // 初始化外设
    led_init();
    buzzer_init();
    button_init();
    delay_init();
    eint_init();
    usart_1_init();
    dht_init();
    eeprom_init();
    sht_init();
    OLED_Init();
    ldt_init();
    adj_res_init();
    SPI_NRF_Init();
    ds18b20_init();  // 初始化 DS18B20
	
	// 随机种子
	srand(get_adj_res_value());
    
    OLED_Clear();  // 清屏
    
    // 显示管道信息
	sprintf((char *)OLED_Buf, "Pipe %d Data", NODE_ID);
    OLED_ShowString(0, 0, OLED_Buf, 12);
    
    // 检查 NRF 模块
    ret = NRF_Check();
    if (ret == SUCCESS)
    {
        OLED_ShowString(0, 2, (u8 *)"NRF24L01 OK", 12);
    } 
    else 
    {
        OLED_ShowString(0, 2, (u8 *)"NRF Error!", 12);
        while(1);
    }
 
    sht_write_mode();  // 配置 sht30 的读取速率
    delay_ms(2000);
    OLED_Clear();
	
	// 设置为发送模式
	NRF_TX_Mode(txAddr, 17);  // 使用当前管道的地址作为目标地址（对应接收端的管道地址）
    
    while(1)
    {
		u8 *p;
		u8 sum = 0;
		
		memset(&tx_msg, 0, sizeof(tx_msg));
		
		tx_msg.node_id = NODE_TEMP_HUM;  // 温湿度
		tx_msg.seq++;  // 序列号递增
		// reserved 区域可保持为 0
		
		// 计算校验和（前 30 字节求和）
		p = (u8 *)&tx_msg;
		for (i = 0; i < 30; i++) sum += p[i];
		tx_msg.checksum = sum;
			
        // 采集传感器数据
        get_dht_value(Dht_Data);  // 获取 DHT11 采集的数据
        sht_write_read_cmd();  // 写入读 SHT30 数据的命令
        sht_read_data(Sht_Data);  // 获取 SHT30 采集的数据
        Adj_Res_Value = get_adj_res_value();  // 获取 AD 转换之后的结果	
        //temp_raw = ds18b20_get_temp();  // 获取温度 (假设 ds18b20_get_temp 返回 2556 代表 25.56度)
        
        // 打包数据
		tx_msg.data.temp_hum.dht11_temp = (u8)Dht_Data[2];  // DHT11 温度
        tx_msg.data.temp_hum.dht11_hum = (u8)Dht_Data[0];  // DHT11 湿度
        tx_msg.data.temp_hum.sht30_temp = (float)Sht_Data[0];  // SHT30 温度
        tx_msg.data.temp_hum.sht30_hum  = (float)Sht_Data[1];  // SHT30 湿度
		//tx_msg.data.temp_hum.ds18b20_temp = (float)temp_raw / 100;  // DS18B20 温度
		tx_msg.data.temp_hum.ds18b20_temp = 25.1f;
        sprintf((char *)tx_msg.data.temp_hum.reserved, "%d", Adj_Res_Value);  // ADC 电压值转数值		

		
		

		// 数据拆解与数码管逻辑处理
//        if (temp_raw >= 0) {
//            // 正数显示逻辑：例如 25.56 度 -> 显示 "25.5"
//            show_buf[0] = temp_raw / 1000;          // 十位：2
//            show_buf[1] = (temp_raw % 1000) / 100;  // 个位：5 (带小数点)
//            show_buf[2] = (temp_raw % 100) / 10;    // 十分位：5
//            show_buf[3] = temp_raw % 10;  
//            
//            // 调用数码管显示函数，注意：你需要修改 ldt_display 支持小数点
//            // 这里假设你的 ldt_display(位置, 数值, 是否点亮小数点)
//			for(i = 0; i < 250; i++)
//			{
//				ldt_display(0, show_buf[0], 0); 
//				ldt_display(1, show_buf[1], 1); // 第二位点亮小数点
//				ldt_display(2, show_buf[2], 0);
//				ldt_display(3, show_buf[3], 0);
//			}
//           
//        } 
//        else {
//            // 负数显示逻辑：例如 -12.34 度 -> 显示 "-12.3"
//            short abs_temp = -temp_raw;
//            show_buf[0] = 16;                       // 16 是负号 '-'
//            show_buf[1] = abs_temp / 1000;          // 十位
//            show_buf[2] = (abs_temp % 1000) / 100;  // 个位 (带小数点)
//            show_buf[3] = (abs_temp % 100) / 10;    // 十分位
//            
//			for(i = 0; i < 250; i++)
//			{
//				ldt_display(0, 16, 0);          // 显示负号
//				ldt_display(1, show_buf[1], 0);
//				ldt_display(2, show_buf[2], 1); // 小数点
//				ldt_display(3, show_buf[3], 0);
//			} 
//        }
			
        // OLED 显示数据
		sprintf((char *)OLED_Buf, "Pipe %d", NODE_ID);
		OLED_ShowString(0, 0, OLED_Buf, 12);    
		
		sprintf((char *)OLED_Buf, "DHT:%d/%d", tx_msg.data.temp_hum.dht11_temp, tx_msg.data.temp_hum.dht11_hum);
        OLED_ShowString(0, 2, OLED_Buf, 12);
		
        sprintf((char *)OLED_Buf, "SHT:%.2f/%.2f", tx_msg.data.temp_hum.sht30_temp, tx_msg.data.temp_hum.sht30_hum );
        OLED_ShowString(0, 4, OLED_Buf, 12);

		sprintf((char *)OLED_Buf, "DS18B20:%.2f", tx_msg.data.temp_hum.ds18b20_temp);
        OLED_ShowString(0, 6, OLED_Buf, 12);
		
		// 随机延时 100~499ms  避免多个管道同时发送
		random_delay = rand() % 400 + 100;
		delay_ms(random_delay);
        
        // 发送数据
        ret = NRF_Tx_Dat((u8 *)&tx_msg, sizeof(tx_msg));
        if(ret == TX_DS)
        {
            OLED_ShowString(60, 0, (u8 *)"Tx OK  ", 12);
            led_on(0);
            delay_ms(100);
            led_off(0);
        }
		
        else
        {
            OLED_ShowString(60, 0, (u8 *)"Tx FAIL", 12);
            led_on(1);
            delay_ms(100);
            led_off(1);
        }
        
        delay_ms(1000);  // 每秒发送一次
    }
}

