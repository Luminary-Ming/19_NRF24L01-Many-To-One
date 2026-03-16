#include "stopwatch.h"
#include "ldt.h"
#include "delay.h"
#include "stopwatch.h"
#include "oled.h"
#include "delay.h"

// 获取系统tick
extern uint32_t sys_tick;
 static uint8_t first_display = 1;

uint32_t GetTick(void)
{
    return sys_tick;
}

void stopwatch_init(Stopwatch_t *sw)
{
    sw->time_ms = 0;
    sw->running = 0;
    sw->last_tick = 0;
}

void stopwatch_start(Stopwatch_t *sw)
{
    if(!sw->running)
    {
        sw->running = 1;
        sw->last_tick = GetTick();
    }
}

void stopwatch_pause(Stopwatch_t *sw)
{
    if(sw->running)
    {
        sw->running = 0;
        stopwatch_update(sw);
    }
}

void stopwatch_clear(Stopwatch_t *sw)
{
    sw->time_ms = 0;
    sw->running = 0;
    sw->last_tick = 0;
    stopwatch_display(sw);  // 显示更新
}

void stopwatch_update(Stopwatch_t *sw)
{
    if(sw->running)
    {
        uint32_t current_tick = GetTick();
        uint32_t elapsed = current_tick - sw->last_tick;
			
				sw->time_ms += elapsed;
        sw->last_tick = current_tick;
        
        // 防止溢出
         if(sw->time_ms > 360000000) { 
            sw->time_ms = 0;
    }
}
}



void stopwatch_display(Stopwatch_t *sw)
{
    uint32_t time = sw->time_ms;
    uint16_t ms = time % 1000;
    uint16_t s = (time / 1000) % 60;
    uint16_t m = (time / 60000) % 60;
    uint16_t h = (time / 3600000);
    uint8_t x=0;
   
    
    // 显示时间格式:HH:MM:SS.ms
	
    // 小时
    if(h < 10) {
        OLED_ShowChar(0, 3, '0', 16);
						x += 8;
        OLED_ShowNum(8, 3, h, 1, 16);
						x += 8;
    } else {
        OLED_ShowNum(0, 3, h, 2, 16);
						x += 16;
    }
    OLED_ShowChar(16, 3, ':', 16);
						x += 8;
    
    // 分钟
    if(m < 10) {
        OLED_ShowChar(24, 3, '0', 16);
						x += 8;
        OLED_ShowNum(32, 3, m, 1, 16);
						x += 8;
    } else {
        OLED_ShowNum(24, 3, m, 2, 16);
						x += 16;
    }
    OLED_ShowChar(40, 3, ':', 16);
					x += 8;
    
    //秒
    if(s < 10) {
        OLED_ShowChar(48, 3, '0', 16);
						x += 8;
        OLED_ShowNum(56, 3, s, 1, 16);
						x += 8;
    } else {
        OLED_ShowNum(48, 3, s, 2, 16);
						x +=16;
    }
    OLED_ShowChar(64, 3, '.', 16);
						x += 8;
    
		
		//毫秒
    ms = ms / 10;  
    if(ms < 10) {
        OLED_ShowChar(72, 3, '0', 16);
						x += 8;
        OLED_ShowNum(80, 3, ms, 1, 16);
    } else {
        OLED_ShowNum(72, 3, ms, 2, 16);
    }
    
    // 显示状态
    if(sw->running) {
        OLED_ShowString(0, 5, (unsigned char *)"RUNNING", 16);
    } else {
        if(sw->time_ms == 0) {
            OLED_ShowString(0, 5, (unsigned char *)"READY", 16);
        } else {
            OLED_ShowString(0, 5, (unsigned char *)"PAUSED", 16);
        }
    }
    
    // 操作提示
		
		 
    if(first_display) {
    OLED_ShowString(0, 7, (unsigned char *)"0:Start/Pause #:Clear", 12);
		first_display = 0;	
}



}



