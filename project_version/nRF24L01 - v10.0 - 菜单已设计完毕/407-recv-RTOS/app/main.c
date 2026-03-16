#include "stm32f4xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "led.h"
#include "buzzer.h"
#include "button.h"
#include "delay.h"
#include "lcd.h"
#include "rtc.h"
#include "stdio.h"
#include "stdlib.h" 
#include "eeprom.h"
#include "esp8266.h"
#include "iot.h"
#include "nrf24l01.h"
#include "string.h"
#include "image.h"
#include "music_bar.h"
#include "music.h"
#include "string.h"
#include "menu.h"
#include "data_center.h"

// ******************** 物联网 ********************
#define API_KEY "eyJpYXQiOjE3NzMyODA5NjEsImV4cCI6MjA4ODY0MDk2MSwiYWxnIjoiSFMyNTYifQ.eyJpZCI6NTc0OH0.GD23nld3ap5ZFowPx1bAcqpOTDhJxJIp4s4p8MoM3xg:";
#define DEVICE 5862  // 设备编号
#define TEMP_SENSOR 16559  // 温度传感器
#define HUM_SENSOR 16556  // 湿度传感器
#define BUTTON_SENSOR 16561  // 湿度传感器

// ******************** LCD 配置 ********************
#define CLEAR_COLOR BLACK  // 清屏填充色
#define PAINTBRUSH_COLOR RED  // 画笔颜色
#define BACKGROUND_COLOR BLACK  // 背景颜色

// ******************** 数据管道 ********************
#define PIPE 17  // 管道号
// 地址数据管道  LSByte is written first 低字节先写入
static u8 rxAddr0[] = {0x50, 0x40, 0x30, 0x20, 0x10};  // 不用 0x7878787878 简单重复的地址
static u8 rxAddr1[] = {0xF1, 0xB6, 0xB5, 0xB4, 0xB3};  // 0xB3B4B5B6F1 
static u8 rxAddr2[] = {0xCD, 0xB6, 0xB5, 0xB4, 0xB3};  // 0xB3B4B5B6CD
static u8 rxAddr3[] = {0xA3, 0xB6, 0xB5, 0xB4, 0xB3};  // 0xB3B4B5B6A3
static u8 rxAddr4[] = {0x0F, 0xB6, 0xB5, 0xB4, 0xB3};  // 0xB3B4B5B60F
static u8 rxAddr5[] = {0x05, 0xB6, 0xB5, 0xB4, 0xB3};  // 0xB3B4B5B605

// ******************** 其他  ********************
#define TASK_RUN_TIME_MS 5000  // 任务运行时间ms
struct time_st ct = {0};  // 当前时间  


// ******************** 函数  ********************
// WiFi 接收数据回调函数
void recv_handler(char *buf, int len)
{
	char *v = NULL;
	
	v = strstr(buf, "true");
	//if(v != NULL)
		//buzzer_on();
	//else
		//buzzer_off();
}

// Task 1：LED 流水灯
TaskHandle_t Task1_Handle;
void Task1(void *p)
{
    u8 led_index = 1;
    u16 dur;
    TickType_t delay_ticks;

    while(1)
    {
        dur = current_duration;
        if (dur == 0) {
            delay_ticks = pdMS_TO_TICKS(200);  // 无音符时默认200ms
        } else {
            // 将时长 100~600ms 映射到 20~200ms 延时（时长越短，延时越小）
            uint32_t ms = (dur < 100) ? 20 : (dur > 600) ? 200 : 200 - (dur - 100) * 180 / 500;
            delay_ticks = pdMS_TO_TICKS(ms);
        }

        led_off(1); led_off(2); led_off(3);
        led_on(led_index);
        led_index = (led_index % 3) + 1;
        vTaskDelay(delay_ticks);
    }
}

// Task 2：音乐 DJ
TaskHandle_t Task2_Handle;
void Task2(void *p)
{
    // 等待其他硬件初始化完成
    vTaskDelay(100);
    
    while(1)
    {
		music_play_dj();  // 播放音乐
    }
}

// Task 3：LCD 显示律动音乐柱
TaskHandle_t Task3_Handle;
void Task3(void *p)
{
    // 等待其他硬件初始化完成
    vTaskDelay(100);
     
    // 进入音乐柱主循环
    MusicBars_Main();
    
    // 正常情况下不会执行到这里
    while(1)
    {
        vTaskDelay(1000);
    }
}

void NRF_MainLoop(void *p);  // NRF 通信


TaskHandle_t NRF_Task_Handle;
void NRF_Task(void *p);
TaskHandle_t Menu_Task_Handle;
void Menu_Task(void *p)
{
    Menu_Main();  // 原有的菜单主循环，永不返回
}


// 监控任务函数
void MonitorTask(void *p)
{
    // 等待设定时间
    vTaskDelay(pdMS_TO_TICKS(TASK_RUN_TIME_MS));
	
	// 关闭可能仍在工作的外设
    buzzer_timer_stop();
    led_off(1);
    led_off(2);
    led_off(3);

    // 删除原先的三个任务
    if (Task1_Handle != NULL) vTaskDelete(Task1_Handle);
	if (Task2_Handle != NULL) vTaskDelete(Task2_Handle);
	if (Task3_Handle != NULL) vTaskDelete(Task3_Handle);

    // 创建两个独立的任务
    xTaskCreate(NRF_Task, "NRF_RX", 512, NULL, 2, &NRF_Task_Handle);
    xTaskCreate(Menu_Task, "Menu", 1024, NULL, 1, &Menu_Task_Handle);

    // 删除监控任务自身
    vTaskDelete(NULL);
}


// 为 FreeRTOS 和 delay.c 分配不同的硬件定时器
// 让 FreeRTOS 使用 TIM6 通用定时器
void vPortSetupTimerInterrupt(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    // 使能定时器时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM6, ENABLE);

    // 配置定时器
    TIM_TimeBaseStructure.TIM_Prescaler = 84 - 1; // 假设APB1时钟为84MHz，预分频后为1MHz
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseStructure.TIM_Period = 1000 - 1; // 1MHz计数到1000，正好是1ms
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseInit(TIM6, &TIM_TimeBaseStructure);

    // 配置中断优先级，这个很重要！要确保它能被内核安全调用
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4); // 通常在main最前面设置
    NVIC_InitStructure.NVIC_IRQChannel = TIM6_DAC_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = configLIBRARY_LOWEST_INTERRUPT_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // 使能定时器更新中断并启动定时器
    TIM_ITConfig(TIM6, TIM_IT_Update, ENABLE);
    TIM_Cmd(TIM6, ENABLE);
}




int main(void)
{	
	// 获取当前系统时间
	parse_compile_time(&ct); 
	
    // 设置中断优先级分组
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
    
    // 初始化
    led_init();
    buzzer_init();
	delay_init(); 
    LCD_Init();
	buzzer_timer_init();
    delay_init();
    LCD_Init();
    SPI_NRF_Init();
	rtc_init(&ct);
	eeprom_init();
	esp8266_init();
	DataCenter_Init();
	
	// LCD 设置
    LCD_Display_Dir(L2R_U2D);  // 设置 LCD 竖屏显示   
	LCD_Clear(CLEAR_COLOR);  // 清屏
	BRUSH_COLOR = PAINTBRUSH_COLOR;  // 画笔颜色
	BACK_COLOR = BACKGROUND_COLOR;  // 背景颜色
	
	// 开机连接 WiFi
	led_on(0);
	LCD_Draw_Picture(0, 0, 239, 319, (u16 *)gImage_image);  // 开机图片
	//esp8266_link_wifi("xinming", "114511");  // 连接 WiFi
	delay_ms(500);
	led_off(0);
	//delay_ms(1500);
	
	set_wifi_recv_handler(recv_handler);  // 设置回调函数
	
	LCD_Clear(CLEAR_COLOR);  // 清屏
	
	// 关闭蜂鸣器 (初始蜂鸣器是响的)
    buzzer_timer_stop(); 

	// 工作任务
    // 让需要流畅显示的任务（LCD、LED）优先级较高，音乐播放任务优先级较低
	// 这样高优先级任务就绪时可立即抢占低优先级任务
    //xTaskCreate(Task1, "LED_Flow", 256, NULL, 2, &Task1_Handle);
    //xTaskCreate(Task2, "Buzzer_Music", 1024, NULL, 1, &Task2_Handle);
    //xTaskCreate(Task3, "LCD_MusicBar", 1024, NULL, 2, &Task3_Handle);
	
	// 监控任务
	xTaskCreate(MonitorTask, "Monitor", 256, NULL, 3, NULL);  
    
    // 启动调度器
    vTaskStartScheduler();
	
	while(1);
}

// NRF Task
void NRF_Task(void *p)
{
    u8 ret = 0;
    struct nrf_msg_st msg = {0};
	u8 pipe_num = 0;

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
    
    // 配置并进入接收模式
    NRF_RX_Mode(0, rxAddr0, PIPE, sizeof(struct nrf_msg_st));
    NRF_RX_Mode(1, rxAddr1, PIPE, sizeof(struct nrf_msg_st));
    NRF_RX_Mode(2, rxAddr2, PIPE, sizeof(struct nrf_msg_st));
    NRF_RX_Mode(3, rxAddr3, PIPE, sizeof(struct nrf_msg_st));
    NRF_RX_Mode(4, rxAddr4, PIPE, sizeof(struct nrf_msg_st));
    NRF_RX_Mode(5, rxAddr5, PIPE, sizeof(struct nrf_msg_st));
    
    LCD_Clear(CLEAR_COLOR);
    
    while(1) 
    {		
        pipe_num = NRF_Rx_Dat_Multi((u8 *)&msg, sizeof(struct nrf_msg_st));
        get_time(&ct);

        if(ret == RX_DR)
        {
            // 根据节点号更新数据中心
            switch (pipe_num) 
            {
                 case 1: // 节点1：温湿度
                    DataCenter_UpdateTemp(
                        pipe,  // 可以用管道号作为node_id
                        msg.node1.sht_temp,
                        msg.node1.sht_hum,
                        msg.node1.dht_temp,
                        msg.node1.dht_hum
                    );
                    break;
                case 2: // 节点2：舵机
                    DataCenter_UpdateServo(
                        msg,
                        msg.node2.angle,
                        msg.node2.status
                    );
                    break;
                case 3: // 节点3：计算器
                    DataCenter_UpdateCalc(
                        msg,
                        msg.node3.result,
                        msg.node3.operation
                    );
                    break;
                default:
                    break;
            }
            
            // 可选的接收提示（注意多个任务同时操作LCD可能需要保护，建议用信号量）
            // LCD_DisplayString(10, 5, 16, (u8 *)"Receiving...    ");
        }
        
        vTaskDelay(pdMS_TO_TICKS(10)); // 小延时，避免独占CPU
    }
}





