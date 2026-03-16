#include "rtc.h"

void rtc_init(struct time_st *t)
{
	RTC_InitTypeDef Rtc_Value;
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);
	PWR_BackupAccessCmd(ENABLE);
	if(RTC_ReadBackupRegister(RTC_BKP_DR10) != 0x1234)
	{
		RCC_LSEConfig(RCC_LSE_ON);
		while(RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET);
		RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
		RCC_RTCCLKCmd(ENABLE);
		Rtc_Value.RTC_AsynchPrediv = 127;
		Rtc_Value.RTC_HourFormat = RTC_HourFormat_24;
		Rtc_Value.RTC_SynchPrediv = 255;
		RTC_Init(&Rtc_Value);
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


