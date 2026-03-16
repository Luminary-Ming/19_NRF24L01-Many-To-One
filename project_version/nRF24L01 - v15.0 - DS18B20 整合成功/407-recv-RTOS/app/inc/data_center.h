#ifndef DATA_CENTER_H
#define DATA_CENTER_H

#include "stm32f4xx.h"
#include "FreeRTOS.h"
#include "task.h"
#include "nrf24l01.h"
#include "string.h"

// 数据更新标志
typedef enum 
{
    DATA_FLAG_NONE = 0,
    DATA_FLAG_TEMP = 0x01,      // 温度数据更新
    DATA_FLAG_CALENDAR = 0x02,   // 日历数据更新
    DATA_FLAG_CALC = 0x04,       // 计算器数据更新
    DATA_FLAG_STOPWATCH = 0x08,  // 秒表数据更新
    DATA_FLAG_SERVO = 0x10,      // 舵机数据更新
    DATA_FLAG_ALL = 0xFF
} DataFlag;

// 温度计模块数据结构
typedef struct 
{
    // SHT30数据
    float sht30_temp;
    float sht30_hum;
    
    // DHT11数据
    u8 dht11_temp;
    u8 dht11_hum;
    
    // DS18B20数据
    float ds18b20_temp;
    
    u8 node_id;  // 节点ID
    u32 update_time;  // 更新时间戳
    u8 sensor_mask;  // 哪些传感器有数据：0x01=SHT30,0x02=DHT11,0x04=DS18B20
} TempData;

// 舵机模块数据结构
typedef struct 
{
    float roll;
    float pitch;
    u8 node_id;
    u32 update_time;
} ServoData;

// 计算器模块数据结构
typedef struct 
{
    char expression[24];
    float result;
    u8 node_id;
    u32 update_time;
} CalcData;

// 日历模块数据结构
typedef struct 
{
    u16 year;
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
    u8 node_id;
    u32 update_time;
} CalendarData;

// 秒表模块数据结构
typedef struct 
{
    u32 elapsed_ms;
    u8 status;      // 0-停止 1-运行 2-暂停
    u8 node_id;
    u32 update_time;
} StopwatchData;

// 数据中心结构体
typedef struct 
{
	TempData temp;
    CalendarData calendar;
    CalcData calc;
    StopwatchData stopwatch;
    ServoData servo;
    u8 update_flags;  // 位标志，表示哪些数据被更新了
} DataCenter;


// 全局数据访问接口
void DataCenter_Init(void);
DataCenter* DataCenter_Get(void);

// 数据更新接口
void DataCenter_UpdateTemp(u8 node_id, float sht30_temp, float sht30_hum, u8 dht11_temp, u8 dht11_hum, float ds18b20_temp);
void DataCenter_UpdateCalendar(u8 node_id, u16 year, u8 month, u8 day, u8 hour, u8 minute, u8 second);
void DataCenter_UpdateCalc(u8 node_id, char *expression, float result);
void DataCenter_UpdateStopwatch(u8 node_id, u32 elapsed_ms, u8 status);
void DataCenter_UpdateServo(u8 node_id, float roll, float pitch);

// 数据查询接口
u8 DataCenter_GetUpdateFlags(void);
void DataCenter_ClearUpdateFlags(u8 flags);

#endif

