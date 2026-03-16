#include "button.h"
#include "bitband.h"

void button_init(void)
{
	GPIO_InitTypeDef Button_Value;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE | RCC_AHB1Periph_GPIOF, ENABLE);
	
	Button_Value.GPIO_Mode = GPIO_Mode_IN;
	Button_Value.GPIO_Pin = GPIO_Pin_7 | GPIO_Pin_8 | GPIO_Pin_9;
	Button_Value.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOF, &Button_Value);
	
	Button_Value.GPIO_Pin = GPIO_Pin_6;
 	GPIO_Init(GPIOE, &Button_Value);
}

int button_state(int no)
{
	int ret = 0;
	switch(no)
	{
		case 0 : ret = PFIn(9); break;
		case 1 : ret = PFIn(8); break;
		case 2 : ret = PFIn(7); break;
		case 3 : ret = PEIn(6); break;
		default: break;
	}
	return !ret;
}






