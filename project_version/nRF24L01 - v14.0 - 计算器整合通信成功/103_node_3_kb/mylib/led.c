#include "led.h"
#include "bitband.h"

void led_init(void){
	GPIO_InitTypeDef Gpio_Value;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
	
	Gpio_Value.GPIO_Mode = GPIO_Mode_Out_PP;
	Gpio_Value.GPIO_Pin = GPIO_Pin_1 | GPIO_Pin_2 | GPIO_Pin_3;
	Gpio_Value.GPIO_Speed = GPIO_Speed_50MHz;
	
	GPIO_Init(GPIOC, &Gpio_Value);
	/*
	GPIO_ResetBits(GPIOC,GPIO_Pin_1);
	GPIO_ResetBits(GPIOC,GPIO_Pin_2);
	GPIO_ResetBits(GPIOC,GPIO_Pin_3);
	*/
	PCOut(1) = 0 ;
	PCOut(2) = 0 ;
	PCOut(3) = 0 ;
	
}

void led_on(int num){
	switch(num){
		/*
		case 0:GPIO_SetBits(GPIOC,GPIO_Pin_1); break;
		case 1:GPIO_SetBits(GPIOC,GPIO_Pin_2); break;
		case 2:GPIO_SetBits(GPIOC,GPIO_Pin_3); break;
			*/
		case 0 : PCOut(1)=1;break;
		case 1 : PCOut(2)=1;break;
		case 2 : PCOut(3)=1;break;
	}
}

void led_off(int num){
	switch(num){
		/*
		case 0:GPIO_ResetBits(GPIOC,GPIO_Pin_1); break;
		case 1:GPIO_ResetBits(GPIOC,GPIO_Pin_2); break;
		case 2:GPIO_ResetBits(GPIOC,GPIO_Pin_3); break;
		*/
		case 0 : PCOut(1)=0;break;
		case 1 : PCOut(2)=0;break;
		case 2 : PCOut(3)=0;break;
	}
}




