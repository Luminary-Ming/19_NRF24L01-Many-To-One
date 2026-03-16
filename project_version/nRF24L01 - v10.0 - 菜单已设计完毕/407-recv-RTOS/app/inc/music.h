#ifndef __MUSIC_H
#define __MUSIC_H

#include "stm32f4xx.h"

extern volatile u16 current_freq;   // 当前播放的音符频率，0 表示无声
extern volatile u16 current_duration;   // 当前音符持续时间，0表示休止符

void music_play_dj(void);

#endif


