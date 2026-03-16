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

// 管道配置
#define NODE_ID 2  // 当前管道ID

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
	// 随机种子
	srand(get_adj_res_value());  // todo: 将来改成 系统时间
	
	// 定义变量
	u32 random_delay = 0;  // 随机延迟, 避免多个管道同时发送, 产生数据碰撞
	u8 ret = 0;  // 接受是否成功连接的结果
	
    char Dht_Data[5] = {0};  // 存储 DHT11 采集的数据
    double Sht_Data[2] = {0};  // 存储 SHT30 采集的数据
	int Adj_Res_Value = 0;  // 存储 AD 转换之后的结果
	
	struct nrf_msg_st msg;  // 数据包结构体
	
	u8 OLED_Buf[32] = {0};  // OLED 显示缓冲区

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
    
    while(1)
    {
        // 采集传感器数据
        get_dht_value(Dht_Data);  // 获取 DHT11 采集的数据
        sht_write_read_cmd();  // 写入读 SHT30 数据的命令
        sht_read_data(Sht_Data);  // 获取 SHT30 采集的数据
        Adj_Res_Value = get_adj_res_value();  // 获取 AD 转换之后的结果
        
        // 打包数据
        msg.Dht_Hum = (u8)Dht_Data[0];  // DHT11 湿度
        msg.Dht_Temp = (u8)Dht_Data[2];  // DHT11 温度
        msg.Sht_Temp = (float)Sht_Data[0];  // SHT30 温度
        msg.Sht_Hum = (float)Sht_Data[1];  // SHT30 湿度
        sprintf((char *)msg.buf, "%d", Adj_Res_Value);  // ADC 电压值转数值
		
		msg.f_num = NODE_ID; // todo: 后面不要了删掉   几号板子发数据，传几
        
        // OLED 显示数据
		sprintf((char *)OLED_Buf, "Pipe %d Data", NODE_ID);
        OLED_ShowString(0, 0, OLED_Buf, 12);
		sprintf((char *)OLED_Buf, "DHT:%d/%d", msg.Dht_Temp, msg.Dht_Hum);
        OLED_ShowString(0, 2, OLED_Buf, 12);     
        sprintf((char *)OLED_Buf, "SHT:%.2f/%.2f", msg.Sht_Temp, msg.Sht_Hum);
        OLED_ShowString(0, 4, OLED_Buf, 12);
		
		// 随机延时 100~499ms  避免多个管道同时发送
		random_delay = rand() % 400 + 100;
		delay_ms(random_delay);
        
        // 设置为发送模式
		NRF_TX_Mode(txAddr, 17);  // 使用当前管道的地址作为目标地址（对应接收端的管道地址）
        delay_ms(1);
        
        // 发送数据
        ret = NRF_Tx_Dat((u8 *)&msg, sizeof(msg));      
        if(ret == TX_DS)
        {
            OLED_ShowString(0, 6, (u8 *)"TX OK  ", 12);
            led_on(0);
            delay_ms(100);
            led_off(0);
        }
        else
        {
            OLED_ShowString(0, 6, (u8 *)"TX FAIL", 12);
            led_on(1);
            delay_ms(100);
            led_off(1);
        }
        
        delay_ms(1000);  // 每秒发送一次
    }
}

