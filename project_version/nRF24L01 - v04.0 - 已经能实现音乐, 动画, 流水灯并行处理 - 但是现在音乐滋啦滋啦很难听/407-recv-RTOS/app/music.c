/**
 * @file music.c
 * @brief 蜂鸣器音乐播放 - Alan Walker 电子音乐风格
 */

#include "music.h"
#include "buzzer.h"
#include "delay.h"
#include "FreeRTOS.h"
#include "task.h"

/* 音符频率定义 (扩展半音阶) */
#define NOTE_C2   65
#define NOTE_CS2  69
#define NOTE_D2   73
#define NOTE_DS2  78
#define NOTE_E2   82
#define NOTE_F2   87
#define NOTE_FS2  93
#define NOTE_G2   98
#define NOTE_GS2  104
#define NOTE_A2  110
#define NOTE_AS2  117
#define NOTE_B2  123

#define NOTE_C3  131
#define NOTE_CS3 139
#define NOTE_D3  147
#define NOTE_DS3 156
#define NOTE_E3  165
#define NOTE_F3  175
#define NOTE_FS3 185
#define NOTE_G3  196
#define NOTE_GS3 208
#define NOTE_A3  220
#define NOTE_AS3 233
#define NOTE_B3  247

#define NOTE_C4  262
#define NOTE_CS4 277
#define NOTE_D4  294
#define NOTE_DS4 311
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_FS4 370
#define NOTE_G4  392
#define NOTE_GS4 415
#define NOTE_A4  440
#define NOTE_AS4 466
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_CS5 554
#define NOTE_D5  587
#define NOTE_DS5 622
#define NOTE_E5  659
#define NOTE_F5  698
#define NOTE_FS5 740
#define NOTE_G5  784
#define NOTE_GS5 831
#define NOTE_A5  880
#define NOTE_AS5 932
#define NOTE_B5  988
#define NOTE_C6  1047

/* 休止符 */
#define SILENCE  0

typedef struct {
    uint16_t freq;
    uint16_t duration_ms;
} Note_t;

// music.c 中的 play_note 函数修改为分段播放
static void play_note(uint16_t freq, uint16_t duration_ms)
{
    if (freq == 0) {
        vTaskDelay(pdMS_TO_TICKS(duration_ms));
        return;
    }

    uint32_t half_period_us = 500000 / freq;
    uint32_t total_us = duration_ms * 1000;
    uint32_t segment_us = 10000; // 每个小段10ms
    uint32_t elapsed_us = 0;

    while (elapsed_us < total_us) {
        uint32_t remaining_us = total_us - elapsed_us;
        uint32_t this_segment_us = (remaining_us < segment_us) ? remaining_us : segment_us;
        uint32_t segment_end_us = elapsed_us + this_segment_us;

        // 在当前小段内连续翻转IO
        while (elapsed_us < segment_end_us) {
            buzzer_on();
            delay_us(half_period_us);
            buzzer_off();
            delay_us(half_period_us);
            elapsed_us += 2 * half_period_us;
        }

        // 让出CPU，等待下一小段
        vTaskDelay(pdMS_TO_TICKS(this_segment_us / 1000));
    }
}


void music_play_dj(void)
{
    uint32_t i;
    uint32_t num_notes;

    /* ========== Alan Walker 风格乐谱 (A小调) ==========
     * 段落：Intro -> Build -> Drop -> Breakdown -> Final Drop
     */
    const Note_t melody[] = {

        /* ---------- Intro (氛围引入) ---------- */
        {NOTE_A2, 400}, {SILENCE, 200},
        {NOTE_C3, 400}, {SILENCE, 200},
        {NOTE_E3, 400}, {SILENCE, 200},
        {NOTE_A3, 400}, {NOTE_G3, 200}, {NOTE_E3, 200},
        {NOTE_C3, 600}, {SILENCE, 400},

        /* ---------- Build Up (能量累积) ---------- */
        {NOTE_A3, 200}, {NOTE_C4, 200}, {NOTE_E4, 200}, {NOTE_A4, 200},
        {NOTE_G4, 200}, {NOTE_E4, 200}, {NOTE_C4, 200}, {NOTE_A3, 200},
        {NOTE_A3, 200}, {NOTE_C4, 200}, {NOTE_E4, 200}, {NOTE_A4, 200},
        {NOTE_G4, 200}, {NOTE_E4, 200}, {NOTE_C4, 200}, {NOTE_A3, 200},
        /* 加速重复 */
        {NOTE_A3, 150}, {NOTE_C4, 150}, {NOTE_E4, 150}, {NOTE_A4, 150},
        {NOTE_G4, 150}, {NOTE_E4, 150}, {NOTE_C4, 150}, {NOTE_A3, 150},
        {NOTE_A3, 100}, {NOTE_C4, 100}, {NOTE_E4, 100}, {NOTE_A4, 100},
        {NOTE_G4, 100}, {NOTE_E4, 100}, {NOTE_C4, 100}, {NOTE_A3, 100},

        /* ---------- Drop (主旋律 - 洗脑Hook) ---------- */
        {NOTE_A4, 300}, {NOTE_C5, 150}, {NOTE_E5, 150}, {NOTE_A4, 300},
        {NOTE_G4, 150}, {NOTE_E4, 150}, {NOTE_C4, 300}, {NOTE_A3, 300},
        {NOTE_A4, 300}, {NOTE_C5, 150}, {NOTE_E5, 150}, {NOTE_A4, 300},
        {NOTE_G4, 150}, {NOTE_E4, 150}, {NOTE_C4, 600}, {SILENCE, 200},
        /* 第二次Drop更强烈 */
        {NOTE_A4, 200}, {NOTE_C5, 100}, {NOTE_E5, 100}, {NOTE_A4, 200}, {NOTE_C5, 100}, {NOTE_E5, 100},
        {NOTE_G4, 200}, {NOTE_E4, 200}, {NOTE_C4, 400}, {NOTE_A3, 200},
        {NOTE_A4, 200}, {NOTE_C5, 100}, {NOTE_E5, 100}, {NOTE_A4, 200}, {NOTE_C5, 100}, {NOTE_E5, 100},
        {NOTE_G4, 200}, {NOTE_E4, 200}, {NOTE_C4, 600}, {SILENCE, 400},

        /* ---------- Breakdown (情感释放) ---------- */
        {NOTE_A3, 500}, {NOTE_C4, 500}, {NOTE_E4, 500}, {NOTE_G4, 500},
        {NOTE_F4, 400}, {NOTE_E4, 400}, {NOTE_D4, 400}, {NOTE_C4, 400},
        {NOTE_A3, 600}, {SILENCE, 400},

        /* ---------- Final Drop (高潮) ---------- */
        {NOTE_A4, 250}, {NOTE_C5, 125}, {NOTE_E5, 125}, {NOTE_A4, 250}, {NOTE_C5, 125}, {NOTE_E5, 125},
        {NOTE_G4, 250}, {NOTE_E4, 125}, {NOTE_C4, 125}, {NOTE_A3, 250}, {NOTE_C4, 125}, {NOTE_E4, 125},
        {NOTE_A4, 250}, {NOTE_C5, 125}, {NOTE_E5, 125}, {NOTE_A4, 250}, {NOTE_C5, 125}, {NOTE_E5, 125},
        {NOTE_G4, 250}, {NOTE_E4, 125}, {NOTE_C4, 125}, {NOTE_A3, 500},
        {NOTE_A4, 250}, {NOTE_C5, 125}, {NOTE_E5, 125}, {NOTE_A4, 250}, {NOTE_C5, 125}, {NOTE_E5, 125},
        {NOTE_G4, 250}, {NOTE_E4, 125}, {NOTE_C4, 125}, {NOTE_A3, 250}, {NOTE_C4, 125}, {NOTE_E4, 125},
        {NOTE_A4, 300}, {NOTE_C5, 150}, {NOTE_E5, 150}, {NOTE_A4, 600},
        {NOTE_G4, 200}, {NOTE_E4, 200}, {NOTE_C4, 200}, {NOTE_A3, 600},
        {SILENCE, 800},
    };

    num_notes = sizeof(melody) / sizeof(melody[0]);
    for (i = 0; i < num_notes; i++) {
        play_note(melody[i].freq, melody[i].duration_ms);
    }
}

