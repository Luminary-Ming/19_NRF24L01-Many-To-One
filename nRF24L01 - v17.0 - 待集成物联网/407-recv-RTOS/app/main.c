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
#define SIZE 2
#define API_KEY "eyJpYXQiOjE3NzMyODA5NjEsImV4cCI6MjA4ODY0MDk2MSwiYWxnIjoiSFMyNTYifQ.eyJpZCI6NTc0OH0.GD23nld3ap5ZFowPx1bAcqpOTDhJxJIp4s4p8MoM3xg:"
#define DEVICE "5862"  // 设备编号
#define TEMP_SENSOR 16559  // SHT30 温度传感器
#define HUM_SENSOR 16556  // SHT30 湿度传感器
#define BUTTON_SENSOR "16561"  // 按钮

typedef enum 
{
	STATE_UPLOAD,  // 上传状态：向服务器发送传感器数值
    STATE_POLLING  // 轮询状态：不断检查服务器是否有控制指令
} SystemState;


SystemState current_state = STATE_UPLOAD;  // 初始状态设为上传
int check_counter = 0;  // 用于累计时间切换到上传状态
int sensor_id_arrary[SIZE] = {TEMP_SENSOR, HUM_SENSOR};
double sht30_data[2] = {0};  // 存储 SHT30 的温度湿度


// ******************** LCD 配置 ********************
#define CLEAR_COLOR BLACK  // 清屏填充色
#define PAINTBRUSH_COLOR RED  // 画笔颜色
#define BACKGROUND_COLOR BLACK  // 背景颜色
char lcd_buf[64];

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
#define TASK_RUN_TIME_MS 10000  // 任务运行时间ms
struct time_st ct = {0};  // 当前时间  
char LCD_Buf[64];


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


// 获取系统启动后经过的毫秒数（用于秒表等）
u32 get_system_ms(void)
{
    return xTaskGetTickCount() * portTICK_PERIOD_MS;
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

// 秒表任务
TaskHandle_t Stopwatch_Task_Handle;
void Stopwatch_Task(void *p)
{
    uint32_t start_tick = 0;
    uint32_t paused_elapsed = 0;
    uint8_t state = 0; // 0停止 1运行 2暂停
    uint8_t last_key3 = 0;
    uint8_t last_key2 = 0;
    uint8_t key3, key2;

    while(1)
    {
        key3 = button_state(3); // KEY3 开始/暂停
        key2 = button_state(2); // KEY2 复位

        // 检测 KEY3 按下瞬间（上升沿）
        if (key3 && !last_key3) {
            vTaskDelay(pdMS_TO_TICKS(20)); // 简单去抖
            key3 = button_state(3);
            if (key3) {
                if (state == 0) {          // 停止 -> 运行
                    start_tick = xTaskGetTickCount();
                    state = 1;
                } else if (state == 1) {   // 运行 -> 暂停
                    paused_elapsed = (xTaskGetTickCount() - start_tick) * portTICK_PERIOD_MS;
                    state = 2;
                } else {                    // 暂停 -> 运行
                    start_tick = xTaskGetTickCount() - paused_elapsed / portTICK_PERIOD_MS;
                    state = 1;
                }
            }
        }
        last_key3 = key3;

        // 检测 KEY2 按下瞬间
        if (key2 && !last_key2) {
            vTaskDelay(pdMS_TO_TICKS(20));
            key2 = button_state(2);
            if (key2) {
                state = 0;
                paused_elapsed = 0;
            }
        }
        last_key2 = key2;

        // 计算当前时间
        uint32_t elapsed_ms = 0;
        if (state == 1) {
            elapsed_ms = (xTaskGetTickCount() - start_tick) * portTICK_PERIOD_MS;
        } else if (state == 2) {
            elapsed_ms = paused_elapsed;
        }

        DataCenter_UpdateStopwatch(0, elapsed_ms, state);
        vTaskDelay(pdMS_TO_TICKS(50)); // 每50ms更新一次显示
    }
}




// 软件时钟任务句柄
TaskHandle_t SoftwareClock_Handle;
void SoftwareClock_Task(void *p)
{
    TickType_t last_wake_time = xTaskGetTickCount();
    const TickType_t period = pdMS_TO_TICKS(1000); // 1秒周期

    while(1)
    {
        vTaskDelayUntil(&last_wake_time, period);

        // 增加一秒
        ct.s++;
        if (ct.s >= 60) {
            ct.s = 0;
            ct.m++;
            if (ct.m >= 60) {
                ct.m = 0;
                ct.h++;
                if (ct.h >= 24) {
                    ct.h = 0;
                    // 日期加一天
                    u8 days = get_days_in_month(ct.Y, ct.M);
                    ct.D++;
                    if (ct.D > days) {
                        ct.D = 1;
                        ct.M++;
                        if (ct.M > 12) {
                            ct.M = 1;
                            ct.Y++;
                        }
                    }
                }
            }
        }

        // 重新计算星期几
        ct.W = get_weekday(ct.Y, ct.M, ct.D);

        // 更新数据中心，供日历菜单显示
        DataCenter_UpdateCalendar(0, ct.Y, ct.M, ct.D, ct.h, ct.m, ct.s);
    }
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

    // 创建任务
    xTaskCreate(SoftwareClock_Task, "SoftClock", 256, NULL, 1, &SoftwareClock_Handle);  // 时钟
    xTaskCreate(NRF_Task, "NRF_RX", 512, NULL, 2, &NRF_Task_Handle);  // NRF 通信
    xTaskCreate(Menu_Task, "Menu", 1024, NULL, 1, &Menu_Task_Handle);  // 菜单
	xTaskCreate(Stopwatch_Task, "Stopwatch", 256, NULL, 1, &Stopwatch_Task_Handle); // 秒表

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
    TIM_TimeBaseStructure.TIM_Prescaler = 84 - 1; // APB1时钟为84MHz，预分频后为1MHz
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseStructure.TIM_Period = 1000 - 1; // 1MHz计数到1000，正好是1ms
    TIM_TimeBaseStructure.TIM_ClockDivision = 0;
    TIM_TimeBaseInit(TIM6, &TIM_TimeBaseStructure);

    // 配置中断优先级，确保它能被内核安全调用
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
    NVIC_InitStructure.NVIC_IRQChannel = TIM6_DAC_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = configLIBRARY_LOWEST_INTERRUPT_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    // 使能定时器更新中断并启动定时器
    TIM_ITConfig(TIM6, TIM_IT_Update, ENABLE);
    TIM_Cmd(TIM6, ENABLE);
}


// 计算校验和（对前 30 字节求和，排除 checksum 字段）
static u8 calculate_checksum(struct nrf_msg_st *msg)
{
    u8 *p = (u8 *)msg;
    u8 sum = 0;
    for (int i = 0; i < 30; i++) {   // node_id(1) + seq(1) + union[28] = 30
        sum += p[i];
    }
    return sum;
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
	//esp8266_link_wifi("xinming", "11451111");  // 连接 WiFi
	//vTaskDelay(pdMS_TO_TICKS(500));
	delay_ms(500);
	led_off(0);
	
	set_wifi_recv_handler(recv_handler);  // 设置回调函数
	
	LCD_Clear(CLEAR_COLOR);  // 清屏
	
	// 关闭蜂鸣器 (初始蜂鸣器是响的)
    buzzer_timer_stop(); 

	// 工作任务
    // 让需要流畅显示的任务（LCD、LED）优先级较高，音乐播放任务优先级较低
	// 这样高优先级任务就绪时可立即抢占低优先级任务
    xTaskCreate(Task1, "LED_Flow", 256, NULL, 2, &Task1_Handle);
	xTaskCreate(Task2, "Buzzer_Music", 1024, NULL, 1, &Task2_Handle);
    xTaskCreate(Task3, "LCD_MusicBar", 1024, NULL, 2, &Task3_Handle);
	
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
//    NRF_RX_Mode(0, rxAddr0, PIPE, sizeof(struct nrf_msg_st));
//    NRF_RX_Mode(1, rxAddr1, PIPE, sizeof(struct nrf_msg_st));
//    NRF_RX_Mode(2, rxAddr2, PIPE, sizeof(struct nrf_msg_st));
//    NRF_RX_Mode(3, rxAddr3, PIPE, sizeof(struct nrf_msg_st));
//    NRF_RX_Mode(4, rxAddr4, PIPE, sizeof(struct nrf_msg_st));
//    NRF_RX_Mode(5, rxAddr5, PIPE, sizeof(struct nrf_msg_st));
	
	// 多通道接收模式初始化
	NRF_Multi_RX_Mode(rxAddr0, rxAddr1, rxAddr2, rxAddr3, rxAddr4, rxAddr5, PIPE, sizeof(struct nrf_msg_st));
    
    LCD_Clear(CLEAR_COLOR);
	
     while(1) 
    {        
		// 多通道接收数据
        pipe_num = NRF_Rx_Dat_Multi((u8 *)&msg, sizeof(struct nrf_msg_st));
		
        if(pipe_num != 0xFF)
        {
            // 校验 checksum
//            u8 cal_checksum = calculate_checksum(&msg);
//            if (cal_checksum != msg.checksum) {
//                // 校验失败，丢弃该包
//                continue;
//            }state


            // 根据节点 ID 更新数据中心
            switch (msg.node_id) 
            {
                case NODE_TEMP_HUM:  // 温湿度节点
                    DataCenter_UpdateTemp(
                        msg.node_id,
                        msg.data.temp_hum.sht30_temp,
                        msg.data.temp_hum.sht30_hum,
                        msg.data.temp_hum.dht11_temp,
                        msg.data.temp_hum.dht11_hum,
                        msg.data.temp_hum.ds18b20_temp
                    );
                    break;
                    
                case NODE_SERVO:  // 舵机节点
                    DataCenter_UpdateServo(
                        msg.node_id,
                        msg.data.servo.roll,
                        msg.data.servo.pitch
                    );
                    break;
                    
                case NODE_CALC:  // 计算器节点
                    DataCenter_UpdateCalc(
                        msg.node_id,
                        msg.data.calc.expression,
                        msg.data.calc.result
                    );
                    break;
                    
                default:
                    break;
            }
			
//			sht30_data[0] = msg.data.temp_hum.sht30_temp;
//			sht30_data[1] = msg.data.temp_hum.sht30_hum;
//			sprintf(lcd_buf, "sht30_data: %0.2f %0.2f", sht30_data[0], sht30_data[1]);
//			LCD_DisplayString_color(20, 60, 16, (u8*)lcd_buf, YELLOW, BLACK);
			
//			switch(current_state) 
//			{
//				case STATE_UPLOAD:
//					// 上传传感器数据
//					upload_device_datas("119.29.98.16", DEVICE, API_KEY, sensor_id_arrary, sht30_data, SIZE);
//					
//					// 闪烁一下 LED 表示刚刚上传过数据
//					led_on(0);
//					vTaskDelay(pdMS_TO_TICKS(100));
//					led_off(0);

//					check_counter = 0;  // 清零计数器
//					current_state = STATE_POLLING;
//					break;
//					
//				case STATE_POLLING:
//					// 检查云端开关状态（下发指令）
//					// 这一行执行完后，recv_handler 会被自动调用
//					download_sensor_status("119.29.98.16", DEVICE, BUTTON_SENSOR, API_KEY);
//					
//					// 这里的 delay 控制查询频率
//					// 延时 500ms，意味着每秒检查 2 次指令，响应会非常快
//					vTaskDelay(pdMS_TO_TICKS(500));
//					
//					check_counter++;
//					
//					// 控制上传数据的频率
//					// 如果每 500ms 检查一次指令，16 次就是 8 秒
//					if(check_counter >= 16) { 
//						current_state = STATE_UPLOAD;
//					}
//					break;
//				}
	
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}


