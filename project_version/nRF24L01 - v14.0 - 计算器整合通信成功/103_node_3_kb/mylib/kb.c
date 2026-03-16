#include "kb.h"
#include "delay.h"
#include "stm32f10x.h"          
#include "stm32f10x_gpio.h"       
#include "stm32f10x_rcc.h"  

int c=0,r=0;

static const uint8_t key_map[4][4] = {
    {'/', '=', '0', '#'},
    {'*', '9', '8', '7'},
    {'-', '6', '5', '4'},
    {'+', '3', '2', '1'}
};


void kb_init(void)
{
	GPIO_InitTypeDef Gpio_Value;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
	
	
	Gpio_Value.GPIO_Mode = GPIO_Mode_IPU;
	Gpio_Value.GPIO_Pin =  GPIO_Pin_8 | GPIO_Pin_9 | GPIO_Pin_10 | GPIO_Pin_11;
	GPIO_Init(GPIOB,&Gpio_Value);
	
	Gpio_Value.GPIO_Mode = GPIO_Mode_Out_PP;
	Gpio_Value.GPIO_Speed = GPIO_Speed_50MHz;
	
	Gpio_Value.GPIO_Pin =  GPIO_Pin_0 | GPIO_Pin_1;
	GPIO_Init(GPIOB,&Gpio_Value);
	
	Gpio_Value.GPIO_Pin =  GPIO_Pin_13;
	GPIO_Init(GPIOC,&Gpio_Value);
	
  Gpio_Value.GPIO_Pin =  GPIO_Pin_15;
	GPIO_Init(GPIOA,&Gpio_Value);
	
  GPIO_SetBits(GPIOB, GPIO_Pin_0 | GPIO_Pin_1 | GPIO_Pin_10 | GPIO_Pin_11);
	GPIO_SetBits(GPIOC, GPIO_Pin_13);
  GPIO_SetBits(GPIOA, GPIO_Pin_15);
}




uint8_t kb_scan(void)
{
		int c, r;
    
    // 列引脚数组：PB0, PB1, PC13, PA15
    uint16_t col_pin[4] = {GPIO_Pin_0, GPIO_Pin_1, GPIO_Pin_13, GPIO_Pin_15};
    GPIO_TypeDef* col_port[4] = {GPIOB, GPIOB, GPIOC, GPIOA};
    
    // 行引脚数组：PB8, PB9, PB10, PB11
    uint16_t row_pin[4] = {GPIO_Pin_8, GPIO_Pin_9, GPIO_Pin_10, GPIO_Pin_11};
    GPIO_TypeDef* row_port[4] = {GPIOB, GPIOB, GPIOB, GPIOB};
    
    for(c = 0; c < 4; c++)
    {
        // 先将所有列置高
        GPIO_SetBits(GPIOB, GPIO_Pin_0 | GPIO_Pin_1);
        GPIO_SetBits(GPIOC, GPIO_Pin_13);
        GPIO_SetBits(GPIOA, GPIO_Pin_15);
        
        // 当前列输出低电平
        GPIO_ResetBits(col_port[c], col_pin[c]);
        
        // 短延时，等待电平稳定
        delay_us(100);
        
        // 检测所有行
        for(r = 0; r < 4; r++)
        {
            if(GPIO_ReadInputDataBit(row_port[r], row_pin[r]) == Bit_RESET)
            {
                // 等待按键释放
                while(GPIO_ReadInputDataBit(row_port[r], row_pin[r]) == Bit_RESET);
                
                // 返回按键值
                return key_map[r][c];
            }
        }
    }
    
    return 0;
}

//等待按键，返回键值
uint8_t kb_get_key(void)
{
    uint8_t key = 0;
    uint8_t last_key = 0;
    
    while(1)
    {
        key = kb_scan();
        if(key != 0 && key != last_key)
        {
            return key;
        }
        last_key = key;
        delay_ms(10);
    }
}

//获取输入的数字
uint8_t kb_get_number(void)
{
    uint8_t key;
    
    while(1)
    {
        key = kb_get_key();
        if(key >= '0' && key <= '9')
        {
            return key - '0';  // 0-9
        }
       
    }
}

//获取输入的运算符（+ - * /)
uint8_t kb_get_operator(void)
{
    uint8_t key;
    
    while(1)
    {
        key = kb_get_key();
        if(key == '+' || key == '-' || key == '*' || key == '/')
        {
            return key;
        }
      
				
    }
}





