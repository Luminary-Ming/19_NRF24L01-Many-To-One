#include "music_bar.h"
#include "FreeRTOS.h"
#include "task.h"
#include "music.h"

BAR_TypeDef bars[BAR_COUNT];
u32 animation_phase = 0;  // 全局相位变量
u8 current_text_index = 0;  // 当前显示的文字索引
u16 text_switch_counter = 0; // 文字切换计数器
u16 text_color_index = 0;    // 文字颜色索引

// 彩虹色数组
const u16 rainbow_colors[] = {
    0xF800,  // 红色
    0xFB00,  // 红橙
    0xFFE0,  // 黄色
    0x87E0,  // 黄绿
    0x07E0,  // 绿色
    0x07FF,  // 青色
    0x001F,  // 蓝色
    0x781F,  // 紫色
    0xF81F,  // 品红
    0xF800,  // 红色
};

// 文字数组
const u8* text_list[TEXT_COUNT] = {
    (u8*)"Music Melody",
    (u8*)" Happy Time ",
    (u8*)"Dance Night ",
    (u8*)" LET'S ROCK ",
    (u8*)"Electro Beat",
    (u8*)"  SING NOW  ",
    (u8*)" PARTY TIME ",
    (u8*)" Star Light "
};



// 随机数生成器
static u16 rand_range(u16 min, u16 max) 
{
    return min + rand() % (max - min + 1);
}

// 初始化柱状图
void MusicBars_Init(void) 
{
    u8 i;
    u16 start_x;
    u16 total_width;
    
    total_width = BAR_COUNT * (BAR_WIDTH + BAR_SPACING) - BAR_SPACING;
    
    // 计算起始X坐标（居中显示）
    start_x = (lcd_width - total_width) / 2;
    
    // 确保不会超出屏幕
    //if(start_x < 0) start_x = 0;
    
    for(i = 0; i < BAR_COUNT; i++) 
    {
        bars[i].x_start = start_x + i * (BAR_WIDTH + BAR_SPACING);
        bars[i].x_end = bars[i].x_start + BAR_WIDTH - 1;
        
        // 确保不超出屏幕
        if(bars[i].x_end >= lcd_width) 
        {
            bars[i].x_end = lcd_width - 1;
        }
        
        bars[i].current_height = BAR_MIN_HEIGHT;
        bars[i].target_height = BAR_MIN_HEIGHT + rand_range(0, 50);
        bars[i].color_index = i % (sizeof(rainbow_colors) / sizeof(rainbow_colors[0]));
        bars[i].speed = 1 + rand() % 4;
        bars[i].direction = 1;
    }
    
    animation_phase = 0;
    current_text_index = 0;
    text_switch_counter = 0;
    text_color_index = 0;
}

// 使用整数运算生成伪正弦波
static u16 pseudo_sine(u16 index, u16 phase, u16 amplitude) 
{
    u16 value;
    
    value = (index * 10 + phase) % 40;
    if(value < 20) 
    {
        return value * amplitude / 20;
    } 
    else 
    {
        return (40 - value) * amplitude / 20;
    }
}

// 更新目标高度
void MusicBars_UpdateTarget(void)
{
    u8 i;
    u16 new_target;
    u16 wave1, wave2, wave3;
    u16 base;                     // 频率贡献的基础高度

    animation_phase += 2;

    // 根据当前频率计算基础高度
    if (current_freq == 0) {
        base = BAR_MIN_HEIGHT;    // 无音乐时保持最小高度
    } else {
        // 将频率映射到 0 ~ (BAR_MAX_HEIGHT - BAR_MIN_HEIGHT) 之间
        // 频率范围 65~1047，映射到 0~50（假设 BAR_MAX_HEIGHT - BAR_MIN_HEIGHT = 50）
        base = BAR_MIN_HEIGHT + (current_freq - 65) * 50 / (1047 - 65);
        if (base > BAR_MAX_HEIGHT) base = BAR_MAX_HEIGHT;
    }

    for(i = 0; i < BAR_COUNT; i++)
    {
        wave1 = pseudo_sine(i, animation_phase, 60);
        wave2 = pseudo_sine(i * 2, animation_phase * 2, 40);
        wave3 = pseudo_sine(i * 3, animation_phase * 3 / 2, 30);

        // 新目标高度 = 频率基础 + 波动
        new_target = base + wave1 + wave2 + wave3;
        if (new_target > BAR_MAX_HEIGHT) new_target = BAR_MAX_HEIGHT;
        if (new_target < BAR_MIN_HEIGHT) new_target = BAR_MIN_HEIGHT;

        // 随机峰值效果（可保留或去掉）
        if(rand() % 100 < 20) {
            new_target = BAR_MAX_HEIGHT - rand_range(0, 20);
            bars[i].color_index = (bars[i].color_index + 2) % (sizeof(rainbow_colors)/sizeof(rainbow_colors[0]));
        }

        // 随机微调
        if(rand() % 100 < 30) {
            new_target += (rand() % 20) - 10;
            if(new_target < BAR_MIN_HEIGHT) new_target = BAR_MIN_HEIGHT;
            if(new_target > BAR_MAX_HEIGHT) new_target = BAR_MAX_HEIGHT;
        }

        bars[i].target_height = new_target;
    }
}

// 平滑更新柱子高度
void MusicBars_UpdateHeights(void) 
{
    u8 i;
    s16 diff;
    
    for(i = 0; i < BAR_COUNT; i++) 
    {
        diff = bars[i].target_height - bars[i].current_height;
        
        if(diff > 0) 
        {
            bars[i].current_height += bars[i].speed;
            if(bars[i].current_height > bars[i].target_height) 
            {
                bars[i].current_height = bars[i].target_height;
            }
        } 
        else if(diff < 0) 
        {
            bars[i].current_height -= bars[i].speed;
            if(bars[i].current_height < bars[i].target_height) 
            {
                bars[i].current_height = bars[i].target_height;
            }
        }
        
        // 颜色流动效果
        if(i % 3 == 0 && rand() % 100 < 10) 
        {
            bars[i].color_index = (bars[i].color_index + 1) % (sizeof(rainbow_colors) / sizeof(rainbow_colors[0]));
        }
    }
}

// 绘制单个柱子
void MusicBars_DrawBar(u8 index) 
{
    u16 y_start, y_end;
    u16 color_main;
    u16 x, y;
    u16 darker_color;
    
    y_start = BAR_BASE_Y - bars[index].current_height;
    y_end = BAR_BASE_Y;
    
    // 确保坐标有效
    //if(y_start < 0) y_start = 0;   // 无符号整数永远不可能是负数
    if(y_end >= lcd_height) y_end = lcd_height - 1;
    
    // 主颜色
    color_main = rainbow_colors[bars[index].color_index];
    darker_color = color_main & 0x7BEF;  // 变暗
    
    // 绘制柱子主体
    for(y = y_start; y <= y_end; y++) 
    {
        for(x = bars[index].x_start; x <= bars[index].x_end; x++) 
        {
            // 简单的垂直渐变效果
            if(y == y_start) 
            {
                // 顶部亮一点
                LCD_Color_DrawPoint(x, y, WHITE);
            } 
            else if(y > y_end - 3) 
            {
                // 底部暗一点
                LCD_Color_DrawPoint(x, y, darker_color);
            } 
            else 
            {
                // 主体
                LCD_Color_DrawPoint(x, y, color_main);
            }
        }
    }
    
    // 添加顶部亮点
    //if(y_start > 0) 
    //{
        LCD_Color_DrawPoint(bars[index].x_start + BAR_WIDTH/2, y_start, WHITE);
   // }
}

// 清除旧柱子
void MusicBars_ClearBars(void) 
{
    u8 i;
    
    for(i = 0; i < BAR_COUNT; i++) 
    {
        LCD_Fill_onecolor(bars[i].x_start, 
                         BAR_BASE_Y - BAR_MAX_HEIGHT - 5,
                         bars[i].x_end,
                         BAR_BASE_Y + 5,
                         BLACK);
    }
}

// 绘制背景 - 可变大小的星星
// 绘制背景 - 可调节星星大小
void Draw_Background(void) 
{
    static u8 star_init = 0;
    static u16 stars_x[STAR_COUNT], stars_y[STAR_COUNT];
    static u8 star_size[STAR_COUNT];      // 星星大小 (1-STAR_MAX_SIZE)
    static u8 star_type[STAR_COUNT];      // 星星类型
    u8 i, dx, dy;
    u16 x, y;
    u8 size_factor;
    
    if(!star_init) 
    {
        for(i = 0; i < STAR_COUNT; i++) 
        {
            stars_x[i] = rand() % (lcd_width - STAR_MAX_SIZE * 2);
            stars_y[i] = rand() % (BAR_BASE_Y - STAR_MAX_SIZE * 2 - 10);
            star_size[i] = 1 + rand() % STAR_MAX_SIZE;   // 1 到 STAR_MAX_SIZE
            star_type[i] = rand() % 3;                    // 0, 1, 2 不同形状
        }
        star_init = 1;
    }
    
    // 绘制星星
    for(i = 0; i < STAR_COUNT; i++) 
    {
        x = stars_x[i];
        y = stars_y[i];
        size_factor = star_size[i];
        
        // 根据大小绘制
        if(size_factor == 1)  // 小星星
        {
            LCD_Color_DrawPoint(x, y, GRAY);
        }
        else if(size_factor == 2)  // 中星星
        {
            if(star_type[i] == 0) 
            {
                // 2x2方块
                LCD_Color_DrawPoint(x, y, GRAY);
                LCD_Color_DrawPoint(x+1, y, GRAY);
                LCD_Color_DrawPoint(x, y+1, GRAY);
                LCD_Color_DrawPoint(x+1, y+1, GRAY);
            } 
            else 
            {
                // 十字形
                LCD_Color_DrawPoint(x, y, WHITE);
                LCD_Color_DrawPoint(x-1, y, GRAY);
                LCD_Color_DrawPoint(x+1, y, GRAY);
                LCD_Color_DrawPoint(x, y-1, GRAY);
                LCD_Color_DrawPoint(x, y+1, GRAY);
            }
        }
        else  // 大星星 (size >= 3)
        {
            // 根据size_factor绘制不同大小的星星
            for(dy = 0; dy < size_factor; dy++) 
            {
                for(dx = 0; dx < size_factor; dx++) 
                {
                    // 计算中心点
                    u8 center = size_factor / 2;
                    
                    if(dx == center && dy == center) 
                    {
                        LCD_Color_DrawPoint(x+dx, y+dy, WHITE);  // 中心最亮
                    } 
                    else if(dx == center || dy == center) 
                    {
                        LCD_Color_DrawPoint(x+dx, y+dy, YELLOW);  // 十字较亮
                    } 
                    else 
                    {
                        LCD_Color_DrawPoint(x+dx, y+dy, GRAY);    // 对角较暗
                    }
                }
            }
        }
        
        // 随机闪烁效果
        if(rand() % 100 < 10 && size_factor > 1) 
        {
            // 让大星星偶尔闪烁
            LCD_Color_DrawPoint(x + size_factor/2, y + size_factor/2, WHITE);
        }
    }
}

// 绘制底部文字（带切换效果）
void Draw_BottomText(void) 
{
    u16 center_x;
    u8 text_x;
    u16 current_color;
    
    center_x = lcd_width / 2 - 30;
    text_x = center_x - 35;
    
    // 确保文字不超出屏幕
    //if(text_x < 0) text_x = 0;
    if(text_x + 70 >= lcd_width) text_x = lcd_width - 70;
    
    // 清除旧文字区域
    LCD_Fill_onecolor(text_x - 5, lcd_height - 60, 
                      text_x + 75, lcd_height - 40, BLACK);
    
    // 获取当前文字颜色（彩虹色循环）
    current_color = rainbow_colors[text_color_index];
    
    // 显示当前文字
    LCD_DisplayString_color(text_x, lcd_height - 50, 24, 
                           (u8*)text_list[current_text_index], 
                           current_color, BLACK);
    
    // 绘制几个装饰点
    LCD_Draw_Circle_color(center_x - 45, lcd_height - 25, 2, RED);
    LCD_Draw_Circle_color(center_x + 45, lcd_height - 25, 2, GREEN);
    
    // 更新计数器
    text_switch_counter++;
    if(text_switch_counter >= TEXT_SWITCH_FRAMES) 
    {
        text_switch_counter = 0;
        // 切换到下一个文字
        current_text_index++;
        if(current_text_index >= TEXT_COUNT) 
        {
            current_text_index = 0;
        }
        // 随机切换文字颜色
        text_color_index = rand() % (sizeof(rainbow_colors) / sizeof(rainbow_colors[0]));
    }
    
    // 让文字颜色也慢慢变化
    if(text_switch_counter % 5 == 0) 
    {
        text_color_index = (text_color_index + 1) % (sizeof(rainbow_colors) / sizeof(rainbow_colors[0]));
    }
}

// 主函数
void MusicBars_Main(void) 
{
    u32 frame_count;
    u8 j;
    u16 i;
    u16 x, y;
    u8 color_idx;
    
    frame_count = 0;
    
    // 设置为竖屏显示
    LCD_Display_Dir(0);  // 0表示竖屏
    
    // 初始化
    MusicBars_Init();
    
    // 清屏为黑色
    LCD_Clear(BLACK);
    
    // 先绘制一次背景
    Draw_Background();
    Draw_BottomText();
    
    // 主循环
    while(1) 
    {
		uint16_t dur = current_duration;
        // 根据时长调整动画相位增量（时长越短，增量越大，波动越快）
        if (dur > 0 && dur < 200) {
            animation_phase += 6;   // 快节奏
        } else if (dur >= 200 && dur < 400) {
            animation_phase += 4;   // 中速
        } else {
            animation_phase += 2;   // 慢速或无音符
        }
		
		
		
        // 更新目标高度
        MusicBars_UpdateTarget();
        
        // 平滑更新
        for(j = 0; j < ANIMATION_SPEED; j++) 
        {
            MusicBars_UpdateHeights();
        }
        
        // 清除旧柱子
        MusicBars_ClearBars();
        
        // 绘制新柱子
        for(i = 0; i < BAR_COUNT; i++) 
        {
            MusicBars_DrawBar(i);
        }
        
        // 定期更新背景和文字
        if(frame_count % 20 == 0) 
        {
            Draw_Background();
        }
        
        // 每次循环都更新文字（内部处理切换逻辑）
        Draw_BottomText();
        
        // 添加一些随机光点
        if(frame_count % 10 == 0) 
        {
            x = rand() % lcd_width;
            y = rand() % (BAR_BASE_Y - 30);
            color_idx = rand() % 8;
            LCD_Draw_Circle_color(x, y, 1, rainbow_colors[color_idx]);
        }
        
        // 延时
		// delay_ms(50);  // 约20fps
		// delay_ms(50) 替换为 vTaskDelay(pdMS_TO_TICKS(50))，让出CPU给低优先级任务
        vTaskDelay(pdMS_TO_TICKS(50));  
		
        frame_count++;
        
        // 防止溢出
        if(frame_count > 10000) 
        {
            frame_count = 0;
        }
		
		
		
		// 根据时长调整帧延时
        uint32_t delay_ms;
        if (dur == 0) {
            delay_ms = 50;
        } else {
            delay_ms = 50 - (dur - 65) * 30 / (1047 - 65); // 也可以用时长的映射
            if (delay_ms < 20) delay_ms = 20;
        }
        vTaskDelay(pdMS_TO_TICKS(delay_ms));

        frame_count++;
    }
}


