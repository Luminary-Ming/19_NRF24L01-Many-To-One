#include "button.h"
#include "bitband.h"

void button_init(void)
{
	
		
	GPIO_InitTypeDef Gpio_Value;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOA, ENABLE);
	
	Gpio_Value.GPIO_Mode = GPIO_Mode_IPU;
	Gpio_Value.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_8;
	GPIO_Init(GPIOC,&Gpio_Value);
	
	Gpio_Value.GPIO_Mode = GPIO_Mode_IPD;
	Gpio_Value.GPIO_Pin = GPIO_Pin_0;
	GPIO_Init(GPIOA,&Gpio_Value);
	
	/*RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIOC_CRH &= ~(15<<4);
	GPIOC_CRH |= (2<<6);
	GPIOC_ODR |= (1<<9);

	GPIOC_CRH &= ~(15<<0);
	GPIOC_CRH |= (2<<2);
	GPIOC_ODR |= (1<<8);

	GPIOA_CRL &= ~(15<<0);
	GPIOA_CRL |= (2<<2);
	GPIOA_ODR |= (1<<0);
	*/
	PCIn(9) = 0;
	PCIn(8) = 0;
	PAIn(0) = 1;
}	


int button_status(int num)
{
	int ret =0;
	
	switch(num)
	{
		/*
		case 0 : ret =GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_9);break;
			
		case 1 : ret =GPIO_ReadInputDataBit(GPIOC,GPIO_Pin_8);break;
		case 2 : ret =GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0);ret = !ret;break;
		*/
		case 0 : ret = PCIn(9);break;
		case 1 : ret = PCIn(8);break;
		case 2 : ret = PAIn(0);ret=!ret;break;
		
		}

return !ret;




}





