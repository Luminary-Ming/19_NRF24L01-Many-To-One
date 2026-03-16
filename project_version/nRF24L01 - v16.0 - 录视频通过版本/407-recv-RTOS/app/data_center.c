#include "data_center.h"

static DataCenter g_data_center;

void DataCenter_Init(void)
{
    memset(&g_data_center, 0, sizeof(DataCenter));
}

DataCenter* DataCenter_Get(void)
{
    return &g_data_center;
}

void DataCenter_UpdateTemp(u8 node_id, float sht30_temp, float sht30_hum, u8 dht11_temp, u8 dht11_hum, float ds18b20_temp)
{
    g_data_center.temp.sht30_temp = sht30_temp;
    g_data_center.temp.sht30_hum  = sht30_hum;
    g_data_center.temp.dht11_temp = dht11_temp;
    g_data_center.temp.dht11_hum  = dht11_hum;
    g_data_center.temp.ds18b20_temp = ds18b20_temp;
    g_data_center.temp.node_id    = node_id;
    g_data_center.temp.update_time = xTaskGetTickCount();
    g_data_center.temp.sensor_mask = 0x07;           // 三个传感器均有数据
    g_data_center.update_flags |= DATA_FLAG_TEMP;
}

void DataCenter_UpdateServo(u8 node_id, float roll, float pitch)
{
    g_data_center.servo.roll = roll;
    g_data_center.servo.pitch = pitch;
    g_data_center.servo.node_id = node_id;
    g_data_center.servo.update_time = xTaskGetTickCount();
    g_data_center.update_flags |= DATA_FLAG_SERVO;
}

void DataCenter_UpdateCalc(u8 node_id, char *expression, float result)
{
    strncpy(g_data_center.calc.expression, expression, sizeof(g_data_center.calc.expression)-1);
    g_data_center.calc.expression[sizeof(g_data_center.calc.expression)-1] = '\0';
    g_data_center.calc.result = result;
    g_data_center.calc.node_id = node_id;
    g_data_center.calc.update_time = xTaskGetTickCount();
    g_data_center.update_flags |= DATA_FLAG_CALC;
}

void DataCenter_UpdateCalendar(u8 node_id, u16 year, u8 month, u8 day, u8 hour, u8 minute, u8 second)
{
    g_data_center.calendar.year = year;
    g_data_center.calendar.month = month;
    g_data_center.calendar.day = day;
    g_data_center.calendar.hour = hour;
    g_data_center.calendar.minute = minute;
    g_data_center.calendar.second = second;
    g_data_center.calendar.node_id = node_id;
    g_data_center.calendar.update_time = xTaskGetTickCount();
    g_data_center.update_flags |= DATA_FLAG_CALENDAR;
}

void DataCenter_UpdateStopwatch(u8 node_id, u32 elapsed_ms, u8 status)
{
    g_data_center.stopwatch.elapsed_ms = elapsed_ms;
    g_data_center.stopwatch.status = status;
    g_data_center.stopwatch.node_id = node_id;
    g_data_center.stopwatch.update_time = xTaskGetTickCount();
    g_data_center.update_flags |= DATA_FLAG_STOPWATCH;
}

u8 DataCenter_GetUpdateFlags(void)
{
    return g_data_center.update_flags;
}

void DataCenter_ClearUpdateFlags(u8 flags)
{
    g_data_center.update_flags &= ~flags;
}

