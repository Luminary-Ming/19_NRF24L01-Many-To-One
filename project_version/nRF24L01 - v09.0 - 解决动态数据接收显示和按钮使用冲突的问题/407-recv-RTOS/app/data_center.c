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

void DataCenter_UpdateTemp(u8 node_id, float sht_temp, float sht_hum, u32 dht_temp, u32 dht_hum)
{
    g_data_center.temp.sht_temp = sht_temp;
    g_data_center.temp.sht_hum = sht_hum;
    g_data_center.temp.dht_temp = dht_temp;
    g_data_center.temp.dht_hum = dht_hum;
    g_data_center.temp.node_id = node_id;
    g_data_center.temp.update_time = xTaskGetTickCount();
    g_data_center.update_flags |= DATA_FLAG_TEMP;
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

void DataCenter_UpdateCalc(u8 node_id, int32_t result, u8 operation)
{
    g_data_center.calc.result = result;
    g_data_center.calc.operation = operation;
    g_data_center.calc.node_id = node_id;
    g_data_center.calc.update_time = xTaskGetTickCount();
    g_data_center.update_flags |= DATA_FLAG_CALC;
}

void DataCenter_UpdateStopwatch(u8 node_id, u32 elapsed_ms, u8 status)
{
    g_data_center.stopwatch.elapsed_ms = elapsed_ms;
    g_data_center.stopwatch.status = status;
    g_data_center.stopwatch.node_id = node_id;
    g_data_center.stopwatch.update_time = xTaskGetTickCount();
    g_data_center.update_flags |= DATA_FLAG_STOPWATCH;
}

void DataCenter_UpdateServo(u8 node_id, u8 angle, u8 status)
{
    g_data_center.servo.angle = angle;
    g_data_center.servo.status = status;
    g_data_center.servo.node_id = node_id;
    g_data_center.servo.update_time = xTaskGetTickCount();
    g_data_center.update_flags |= DATA_FLAG_SERVO;
}

u8 DataCenter_GetUpdateFlags(void)
{
    return g_data_center.update_flags;
}

void DataCenter_ClearUpdateFlags(u8 flags)
{
    g_data_center.update_flags &= ~flags;
}

