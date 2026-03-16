#include"beep.h"
#include"bitband.h"

void beep_init(void)
{
	GPIO_InitTypeDef Gpio_Value;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	Gpio_Value.GPIO_Mode = GPIO_Mode_Out_PP;
	Gpio_Value.GPIO_Pin = GPIO_Pin_7;
	
	GPIO_Init(GPIOC, &Gpio_Value);
	GPIO_ResetBits(GPIOC,GPIO_Pin_7);
	
	PCOut(7) =0;
}

void beep_on(void)
{
	//GPIO_SetBits(GPIOC,GPIO_Pin_7);
	PCOut(7) = 1;
	
}

void beep_off(void)
{
	//GPIO_ResetBits(GPIOC,GPIO_Pin_7);
	PCOut(7) =0;
	
}
	


