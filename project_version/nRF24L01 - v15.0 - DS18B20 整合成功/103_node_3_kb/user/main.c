#include "button.h"
#include "led.h"
#include "beep.h"
#include "bitband.h"
#include "delay.h"
#include "ldt.h"
#include "dht.h"
#include "eint.h"
#include "iwdg.h"
#include "usart1.h"
#include "stdio.h"
#include "kb.h"
#include "oled.h"
#include "calculator.h"
#include "stopwatch.h"
#include "nrf24l01.h"
#include "string.h"
#include "adj_res.h"


// 管道配置
#define NODE_ID 3  // 当前管道ID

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



extern uint32_t sys_tick;


int main(void)
{
	
	// 定义变量
	u32 random_delay = 0;  // 随机延迟, 避免多个管道同时发送, 产生数据碰撞
	u8 ret = 0;  // 接受是否成功连接的结果
	struct nrf_msg_st tx_msg;  // 数据包结构体
	
	
    uint8_t key;
    uint8_t last_key = 0;
    Stopwatch_t sw;
	uint32_t last_display = 0; 
	uint32_t last_time = 0;
	uint32_t last_scan;
	Calculator_t calc;
	
    delay_init();
    kb_init();
    OLED_Init();
	adj_res_init();
    SPI_NRF_Init();


    OLED_Init();//调用初始化OLED的函数
	calc_init(&calc);
	
	// 随机种子
	srand(get_adj_res_value());

	OLED_Clear();
	  
	OLED_ShowString(0, 0, (unsigned char *)"Calculator", 16);
    OLED_ShowString(0, 2, (unsigned char *)"0", 16);
    OLED_ShowString(0, 6, (unsigned char *)"#:Clear", 16);
	
	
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
	
	// 设置为发送模式
	NRF_TX_Mode(txAddr, 17);  // 使用当前管道的地址作为目标地址（对应接收端的管道地址）
    
    while(1)
    {
		int i = 0;
		u8 *p;
		u8 sum = 0;
		
		memset(&tx_msg, 0, sizeof(tx_msg));
		
		tx_msg.node_id = NODE_CALC;
		tx_msg.seq++;  // 序列号递增
		
		// 计算校验和（前 30 字节求和）
		p = (u8 *)&tx_msg;
		for (i = 0; i < 30; i++) sum += p[i];
		tx_msg.checksum = sum;
		
		
		
        // 获取按键
        key = kb_get_key();

		// 处理按键
        calc_process_key(&calc, key);


		sprintf(tx_msg.data.calc.expression, "%ld %c %ld = %ld", calc.num1, calc.oper ,calc.num2, calc.result);
		tx_msg.data.calc.result = calc.result;
		
		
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



