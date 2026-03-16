#include "led.h"
#include "delay.h"
#include "usart1.h"
#include "stdio.h"
#include "oled.h"
#include "mpu6050.h"
#include "sg90.h"
#include "math.h"
#include "nrf24l01.h"
#include "string.h"
#include "adj_res.h"


// 管道配置
#define NODE_ID 1  // 当前管道ID

// 地址数据管道  LSByte is written first 低字节先写入
#if NODE_ID == 0
    u8 txAddr[] = {0x50, 0x40, 0x30, 0x20, 0x10};  // Pipe0 不用 0x7878787878 简单重复的地址
#elif NODE_ID == 1
    u8 txAddr[] = {0xF1, 0xB6, 0xB5, 0xB4, 0xB3};  // Pipe1 0xB3B4B5B6F1    
#elif NODE_ID == 2
    u8 txAddr[] = {0xCD, 0xB6, 0xB5, 0xB4, 0xB3};   // Pipe2 0xB3B4B5B6CD
#elif NODE_ID == 3
    u8 txAddr[] = {0xA3, 0xB6, 0xB5, 0xB4, 0xB3};   // Pipe3 0xB3B4B5B6A3
#elif NODE_ID == 4
    u8 txAddr[] = {0x0F, 0xB6, 0xB5, 0xB4, 0xB3};  // Pipe4 0xB3B4B5B60F
#elif NODE_ID == 5
    u8 txAddr[] = {0x05, 0xB6, 0xB5, 0xB4, 0xB3};  // Pipe5 0xB3B4B5B605
#else
    u8 txAddr[] = {0x50, 0x40, 0x30, 0x20, 0x10};  // 默认
#endif



#define FILTER_SIZE 5
typedef struct {
    float roll;   // 横滚角 (绕X轴)
    float pitch;  // 俯仰角 (绕Y轴)
    float jaw;    // 偏航角 (绕Z轴) - 需要磁力计，这里不用
} Euler_Angle;

// 互补滤波参数
#define FILTER_KP 0.8f  // 滤波系数 (0.8表示80%信任加速度计，20%信任陀螺仪积分)

static u32 timer_count = 0;

void timer_inc(void)
{
    timer_count++;
}

// 获取当前毫秒数
u32 millis(void)
{
    return timer_count;
}

int main(void)
{	
	// 定义变量
	u32 random_delay = 0;  // 随机延迟, 避免多个管道同时发送, 产生数据碰撞
	u8 ret = 0;  // 接受是否成功连接的结果
	struct nrf_msg_st tx_msg;  // 数据包结构体
	u8 OLED_Buf[32] = {0};  // OLED 显示缓冲区
	
	
    MPU6050_Data mpu_data;
    u8 mpu_init_status;
    char display_buf[30]; // 用于暂存格式化后的字符串
	Euler_Angle angle = {0, 0, 0};
    float dt = 0.01f;  // 时间间隔，假设100Hz (实际需要精确计算)
    
    // 上一次的时间
    u32 last_time = 0;
    u32 current_time;
    
    // 加速度计计算的倾角
    float accel_roll, accel_pitch;
    
    // 陀螺仪零偏
    int gyro_offset_x = 0, gyro_offset_y = 0, gyro_offset_z = 0;
    int cali_count = 0;
	
	//Filter_t filter_x, filter_y;
    //filter_init(&filter_x);
    //filter_init(&filter_y);
	
    //float smooth_factor = 0.5;
    //// 目标角度和当前角度（用于平滑过渡）
    //float target_angle1 = 90;
    //float target_angle2 = 90;
    //float current_angle1 = 90;
    //float current_angle2 = 90;

    delay_init();
    usart1_init(); 
    OLED_Init(); 
    OLED_Clear(); 
	adj_res_init();
	SPI_NRF_Init();
	
	// 随机种子
	srand(get_adj_res_value());
	
	//picture_1();  // 开机页面
	//delay_ms(1000);
	sg90_init();
    sg90_set_angle1(0);
    sg90_set_angle2(90);
	
    mpu_init_status = MPU6050_Init();
    
    if(mpu_init_status == 0) {
        OLED_Clear();
        OLED_ShowString(0, 0, (u8*)"Init OK!", 16);
        delay_ms(1000);
    } else {
        OLED_Clear();
        sprintf(display_buf, "Err Status:%d", mpu_init_status);
        OLED_ShowString(0, 0, (u8*)display_buf, 12);
        while(1); // 初始化失败停止
    }
	
	// 检查 NRF 模块
    ret = NRF_Check();
    if (ret == SUCCESS)
    {
        OLED_ShowString(0, 2, (u8 *)"NRF24L01 OK", 12);
    } 
    else 
    {
        OLED_ShowString(0, 2, (u8 *)"NRF Error!", 12);
        while(1);
    }
    
    OLED_Clear();
    last_time = millis(); 
	
	// 设置为发送模式
	NRF_TX_Mode(txAddr, 17);  // 使用当前管道的地址作为目标地址（对应接收端的管道地址）
    
	
	
    while(1)
    {
		int i = 0;
		u8 *p;
		u8 sum = 0;
		
		memset(&tx_msg, 0, sizeof(tx_msg));
		
		tx_msg.node_id = NODE_SERVO;  // 舵机
		tx_msg.seq++;  // 序列号递增
	
		// 计算校验和（前 30 字节求和）
		p = (u8 *)&tx_msg;
		for (i = 0; i < 30; i++) sum += p[i];
		tx_msg.checksum = sum;
		
		MPU6050_Get_Data(&mpu_data);
        
        // 2. 计算时间间隔 dt (秒)
        current_time = millis();
        dt = (current_time - last_time) / 1000.0f;
        if(dt > 0.05f) dt = 0.01f;  // 限制最大dt，防止积分漂移
		if(dt < 0.001f) dt = 0.01f;
        last_time = current_time;
        
        // 3. 去除陀螺仪零偏
        float gx = (mpu_data.gyro_x - gyro_offset_x) / 32.8f;  // 转换为 °/s (假设量程±2000)
        float gy = (mpu_data.gyro_y - gyro_offset_y) / 32.8f;
        float gz = (mpu_data.gyro_z - gyro_offset_z) / 16.4f;
        
        // 4. 由加速度计计算倾角 (单位：度)
        // ax, ay, az 单位是g (16384 LSB/g)
        float ax = mpu_data.accel_x / 16384.0f;
        float ay = mpu_data.accel_y / 16384.0f;
        float az = mpu_data.accel_z / 16384.0f;
        
        // 计算横滚角 roll (绕X轴) 和 俯仰角 pitch (绕Y轴)
        accel_roll = atan2(ay, az) * 180 / 3.14159f;
        accel_pitch = atan2(-ax, sqrt(ay*ay + az*az)) * 180 / 3.14159f;
        
        // 5. 互补滤波融合
        // 陀螺仪积分角度
        angle.roll += gx * dt;
        angle.pitch += gy * dt;
        
        // 与加速度计角度融合 (高通滤波陀螺仪，低通滤波加速度计)
        angle.roll = FILTER_KP * (angle.roll + gx * dt) + (1 - FILTER_KP) * accel_roll;
        angle.pitch = FILTER_KP * (angle.pitch + gy * dt) + (1 - FILTER_KP) * accel_pitch;
        
        // 6. 限制角度范围 (防止超出舵机行程)
        if(angle.roll < -45) angle.roll = -45;
        if(angle.roll > 45) angle.roll = 45;
        if(angle.pitch < -60) angle.pitch = -60;
        if(angle.pitch > 90) angle.pitch = 60;
        
        // 7. 将角度映射到舵机 (假设-90°到90°映射到0°到180°)
        u16 servo1_angle = (u16)(45 + angle.roll);  // 横滚角控制舵机1
        
		u16 servo2_angle = (u16)(90 + angle.pitch); // 俯仰角控制舵机2
        if(servo1_angle > 135) servo1_angle = 135;
        if(servo2_angle > 180) servo2_angle = 180;
        // 8. 设置舵机
        sg90_set_angle1(servo1_angle);
        sg90_set_angle2(servo2_angle);
        /*
		// 2. 显示加速度
        // 使用 sprintf 处理负数和格式化
		
        sprintf(display_buf, "AX:%0.2f AY:%0.2f", mpu_data.accel_x/16384.0f, mpu_data.accel_y/16384.0f);
        OLED_ShowString(0, 0, (u8*)display_buf, 12);
        
        sprintf(display_buf, "AZ:%0.2f", mpu_data.accel_z/16384.0f);
        OLED_ShowString(0, 2, (u8*)display_buf, 12);
        
        // 3. 显示陀螺仪
        sprintf(display_buf, "GX:%d GY:%d", mpu_data.gyro_x, mpu_data.gyro_y);
        OLED_ShowString(0, 4, (u8*)display_buf, 12);
        
        sprintf(display_buf, "GZ:%d", mpu_data.gyro_z);
        OLED_ShowString(0, 5, (u8*)display_buf, 12);

        // 4. 显示温度
        sprintf(display_buf, "Temp:%.2f C", mpu_data.temp_value);
        OLED_ShowString(0, 7, (u8*)display_buf, 12);
        */
		
		
		// 打包数据
		tx_msg.data.servo.roll = angle.roll;
		tx_msg.data.servo.pitch = angle.pitch;


		sprintf(display_buf, "R:%5.1f P:%5.1f", angle.roll, angle.pitch);
        OLED_ShowString(0, 0, (u8*)display_buf, 12);
        
        sprintf(display_buf, "S1:%3d S2:%3d", servo1_angle, servo2_angle);
        OLED_ShowString(0, 2, (u8*)display_buf, 16);
        
        sprintf(display_buf, "GX:%4d GY:%4d", mpu_data.gyro_x, mpu_data.gyro_y);
        OLED_ShowString(0, 4, (u8*)display_buf, 12);
        
        sprintf(display_buf, "AX:%.2f AY:%.2f", ax, ay);
        OLED_ShowString(0, 6, (u8*)display_buf, 12);
		
		
		// 随机延时 100~499ms  避免多个管道同时发送
		random_delay = rand() % 400 + 100;
		delay_ms(random_delay);
        
        // 发送数据
        ret = NRF_Tx_Dat((u8 *)&tx_msg, sizeof(tx_msg));
        if(ret == TX_DS)
        {
            led_on(0);
            delay_ms(100);
            led_off(0);
        }
		
        else
        {
            led_on(1);
            delay_ms(100);
            led_off(1);
        }
		 
       
        delay_ms(1000);  // 每秒发送一次
        
    }
}
 