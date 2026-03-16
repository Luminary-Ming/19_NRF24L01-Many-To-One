#ifndef __RTC_H
#define __RTC_H

#include "stm32f4xx_conf.h"

struct time_st
{
	int Y;
	int M;
	int D;
	int W;
	int h;
	int m;
	int s;
};

extern void rtc_init(struct time_st *);

extern void set_time(struct time_st *);

extern void get_time(struct time_st *);

// 解析编译时间字符串
extern void parse_compile_time(struct time_st *t);


// 判断是否为闰年
extern u8 is_leap_year(u16 year);
// 获取某月的天数
extern u8 get_days_in_month(u16 year, u8 month);
// 蔡勒公式计算星期几 (0=Saturday, 1=Sunday, 2=Monday, ... 6=Friday)
// 返回 0-6，对应 Saturday 到 Friday
extern u8 zeller_weekday(u16 year, u8 month, u8 day);
// 获取星期几（星期日=0，星期一=1，... 星期六=6）方便显示
extern u8 get_weekday(u16 year, u8 month, u8 day);


#endif







