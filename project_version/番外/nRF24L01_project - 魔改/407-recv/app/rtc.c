#include "rtc.h"
#include "string.h"
#include "stdio.h"
#include "delay.h"

void rtc_init(struct time_st *t)
{
	RTC_InitTypeDef Rtc_Value;
	uint32_t timeout = 0xFFFFFF;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);
	PWR_BackupAccessCmd(ENABLE);
	if(RTC_ReadBackupRegister(RTC_BKP_DR10) != 0x1234)
	{
		RCC_LSEConfig(RCC_LSE_ON);
		while(RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET)
        {
            if(--timeout == 0) break;  // 超时处理
        }
		if(timeout == 0)  // LSE未就绪，改用LSI
        {
            RCC_LSICmd(ENABLE);
            while(RCC_GetFlagStatus(RCC_FLAG_LSIRDY) == RESET);
            RCC_RTCCLKConfig(RCC_RTCCLKSource_LSI);
        }
        else
        {
            RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
        }
		RCC_RTCCLKCmd(ENABLE);
		
		while(RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET);
		RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
		RCC_RTCCLKCmd(ENABLE);
		Rtc_Value.RTC_AsynchPrediv = 127;
		Rtc_Value.RTC_HourFormat = RTC_HourFormat_24;
		Rtc_Value.RTC_SynchPrediv = 255;
		RTC_Init(&Rtc_Value);
		delay_ms(10);
		set_time(t);
		RTC_WriteBackupRegister(RTC_BKP_DR10, 0x1234);
	}
	PWR_BackupAccessCmd(DISABLE);	
}


void set_time(struct time_st *t)
{
	RTC_DateTypeDef Date_Value;
	RTC_TimeTypeDef Time_Value;
	
	Date_Value.RTC_Year = t->Y;
	Date_Value.RTC_Month = t->M;
	Date_Value.RTC_Date = t->D;
	Date_Value.RTC_WeekDay = t->W;
	
	Time_Value.RTC_Hours = t->h;
	Time_Value.RTC_Minutes = t->m;
	Time_Value.RTC_Seconds = t->s;
	Time_Value.RTC_H12 = RTC_H12_AM;  // 24小时制
	
	RTC_SetDate(RTC_Format_BIN, &Date_Value);
	RTC_SetTime(RTC_Format_BIN, &Time_Value);
}

void get_time(struct time_st *t)
{
	RTC_DateTypeDef Date_Value;
	RTC_TimeTypeDef Time_Value;
		
	RTC_GetDate(RTC_Format_BIN, &Date_Value);
	RTC_GetTime(RTC_Format_BIN, &Time_Value);
	
	t->Y = Date_Value.RTC_Year; 
	t->M = Date_Value.RTC_Month;
	t->D = Date_Value.RTC_Date;
	t->W = Date_Value.RTC_WeekDay;
	
	t->h = Time_Value.RTC_Hours;
	t->m = Time_Value.RTC_Minutes;
	t->s = Time_Value.RTC_Seconds;
}


// 解析编译时间字符串
void parse_compile_time(struct time_st *t)
{
	// __DATE__ 格式: "Mar 10 2026"
    // __TIME__ 格式: "14:30:25"
    char month_str[4];
    int year, day, hour, minute, second;
	// 月份转换
    const char *months[] = {"Jan","Feb","Mar","Apr","May","Jun",
                            "Jul","Aug","Sep","Oct","Nov","Dec"};
	u8 i= 0;
    
    // 解析日期
    sscanf(__DATE__, "%s %d %d", month_str, &day, &year);

    for(i = 0; i < 12; i++)
    {
        if(strcmp(month_str, months[i]) == 0)
        {
            t->M = i + 1;
            break;
        }
    }
    
    t->Y = year;
    t->D = day;
    
    // 解析时间
    sscanf(__TIME__, "%d:%d:%d", &hour, &minute, &second);
    t->h = hour;
    t->m = minute;
    t->s = second;
}




// 判断是否为闰年
u8 is_leap_year(u16 year)
{
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// 获取某月的天数
u8 get_days_in_month(u16 year, u8 month)
{
    const u8 days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && is_leap_year(year))
        return 29;
    return days[month - 1];
}

// 蔡勒公式计算星期几 (0=Saturday, 1=Sunday, 2=Monday, ... 6=Friday)
// 返回 0-6，对应 Saturday 到 Friday
u8 zeller_weekday(u16 year, u8 month, u8 day)
{
    if (month < 3) {
        month += 12;
        year -= 1;
    }
    u16 c = year / 100;
    u16 y = year % 100;
    u8 w = (day + (13 * (month + 1)) / 5 + y + y / 4 + c / 4 + 5 * c) % 7;
    // 调整返回值：0=Saturday, 1=Sunday, ..., 6=Friday
    return w;
}

// 获取星期几（星期日=0，星期一=1，... 星期六=6）方便显示
u8 get_weekday(u16 year, u8 month, u8 day)
{
    u8 w = zeller_weekday(year, month, day);
    // 将 Saturday(0) 转为 6，Sunday(1) 转为 0，Monday(2) 转为 1，...
    return (w + 6) % 7;  // 使 Sunday=0, Monday=1, ..., Saturday=6
}




