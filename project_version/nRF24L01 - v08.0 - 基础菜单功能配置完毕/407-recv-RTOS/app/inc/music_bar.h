/******************************************************************
 * 炫酷彩虹色跳动音乐柱状图
 * 效果：彩虹色渐变柱状图，模拟音乐节奏跳动
 ******************************************************************/
#ifndef __MUSIC_BAR_H
#define __MUSIC_BAR_H

#include "lcd.h"
#include "delay.h"
#include "stdlib.h"

// 柱状图参数配置
#define BAR_COUNT           20      // 柱子的数量
#define BAR_WIDTH           8       // 每个柱子的宽度
#define BAR_SPACING         4       // 柱子间距
#define BAR_MAX_HEIGHT      150     // 柱子最大高度
#define BAR_MIN_HEIGHT      10      // 柱子最小高度
#define BAR_BASE_Y          230     // 柱子底部的Y坐标

#define STAR_MAX_SIZE       5       // 星星最大尺寸 (1-5)
#define STAR_COUNT          30      // 星星数量

// 动画参数
#define ANIMATION_SPEED      3      // 动画速度

// 文字切换相关
#define TEXT_COUNT           8      // 文字数量
#define TEXT_SWITCH_FRAMES   20     // 切换帧数 (20帧 * 50ms = 1秒)

// 柱子数据结构
typedef struct {
    u16 current_height;      // 当前高度
    u16 target_height;       // 目标高度
    u16 x_start;             // 起始X坐标
    u16 x_end;               // 结束X坐标
    u8 color_index;          // 颜色索引
    s8 speed;                // 变化速度
    s8 direction;            // 变化方向
} BAR_TypeDef;


// 文字数组
extern const u8* text_list[TEXT_COUNT];
	
	// 彩虹色数组
extern const u16 rainbow_colors[];

// 初始化柱状图
extern void MusicBars_Init(void);

// 更新目标高度
extern void MusicBars_UpdateTarget(void);

// 平滑更新柱子高度
extern void MusicBars_UpdateHeights(void);

// 绘制单个柱子
extern void MusicBars_DrawBar(u8 index);

// 清除旧柱子
extern void MusicBars_ClearBars(void);

// 绘制背景 - 可调节星星大小
extern void Draw_Background(void);

// 绘制底部文字（带切换效果）
extern void Draw_BottomText(void);

// 主函数
extern void MusicBars_Main(void);

#endif

