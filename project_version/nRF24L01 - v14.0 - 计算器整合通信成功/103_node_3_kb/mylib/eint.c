#include "eint.h"

eint_handlar e_h0, e_h1, e_h2;

void eint_init(void)
{
	GPIO_InitTypeDef Gpio_Value;
	NVIC_InitTypeDef Nvic_value;
	EXTI_InitTypeDef Exti_Value;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOA, ENABLE);
	
	Gpio_Value.GPIO_Mode = GPIO_Mode_IPU;
	Gpio_Value.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_8;
	GPIO_Init(GPIOC,&Gpio_Value);
	
	Gpio_Value.GPIO_Mode = GPIO_Mode_IPD;
	Gpio_Value.GPIO_Pin = GPIO_Pin_0;
	GPIO_Init(GPIOA,&Gpio_Value);
	
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource9);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC,GPIO_PinSource8);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOA,GPIO_PinSource0);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//选择抢占优先级和响应优先级的比例2：2
	Nvic_value.NVIC_IRQChannel = EXTI9_5_IRQn;
	Nvic_value.NVIC_IRQChannelCmd = ENABLE;
	Nvic_value.NVIC_IRQChannelPreemptionPriority = 2;
	Nvic_value.NVIC_IRQChannelSubPriority = 2;
	NVIC_Init(&Nvic_value);
	
	Nvic_value.NVIC_IRQChannel = EXTI0_IRQn;
	NVIC_Init(&Nvic_value);
	
	Exti_Value.EXTI_Line = EXTI_Line9 | EXTI_Line8;
	Exti_Value.EXTI_LineCmd =ENABLE;
	Exti_Value.EXTI_Mode =EXTI_Mode_Interrupt;
	Exti_Value.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_Init(&Exti_Value);
	
	Exti_Value.EXTI_Line = EXTI_Line0;
	Exti_Value.EXTI_Trigger = EXTI_Trigger_Rising;
	EXTI_Init(&Exti_Value);
	
}


void EXTI9_5_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line9) ==  SET)//判读是否是EXTI9触发的中断
	{
		e_h0();//调用客户指定的函数功能
		EXTI_ClearITPendingBit(EXTI_Line9);//清楚exti9的中断标志位
	}
	if(EXTI_GetITStatus(EXTI_Line8) ==  SET)//判读是否是EXTI9触发的中断
	{
		e_h1();//调用客户指定的函数功能
		EXTI_ClearITPendingBit(EXTI_Line8);
	
	}

}

void EXTI0_IRQHandler(void)
{
	if(EXTI_GetITStatus(EXTI_Line0) ==  SET)//判读是否是EXTI9触发的中断
	{
		e_h2();//调用客户指定的函数功能
		EXTI_ClearITPendingBit(EXTI_Line0);
	
	}
}


void set_eint_handlar(eint_handlar h0,eint_handlar h1,eint_handlar h2)
{
	e_h0 = h0;
  e_h1 = h1;
  e_h2 = h2;

}	





