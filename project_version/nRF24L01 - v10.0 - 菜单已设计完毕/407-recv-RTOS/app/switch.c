#include "switch.h"
#include "bitband.h"

void switch_init(void)
{
	GPIO_InitTypeDef Switch_Value;

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB | RCC_AHB1Periph_GPIOG, ENABLE);
	
	Switch_Value.GPIO_Mode = GPIO_Mode_OUT;
	Switch_Value.GPIO_OType = GPIO_OType_PP;
	Switch_Value.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
	Switch_Value.GPIO_PuPd = GPIO_PuPd_NOPULL;
	Switch_Value.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &Switch_Value);
	
	Switch_Value.GPIO_Pin = GPIO_Pin_7;
	GPIO_Init(GPIOG, &Switch_Value);
	
	PBOut(6) = 0;
	PBOut(7) = 0;
	PGOut(7) = 0;
}

void switch_on(int no)
{
	switch(no)
	{
		case 0 : PBOut(6) = 1; break;
		case 1 : PBOut(7) = 1; break;
		case 2 : PGOut(7) = 1; break;
		default: break;
	}
}

void switch_off(int no)
{
	switch(no)
	{
		case 0 : PBOut(6) = 0; break;
		case 1 : PBOut(7) = 0; break;
		case 2 : PGOut(7) = 0; break;
		default: break;
	}	
}


