#include "pm.h"
#include "adc.h"
#include "bitband.h"
#include "delay.h"
//PC13
void pm_init(void)
{
	GPIO_InitTypeDef Gpio_Value;

	adc_init();
	Gpio_Value.GPIO_Mode = GPIO_Mode_OUT;
	Gpio_Value.GPIO_OType = GPIO_OType_PP;
	Gpio_Value.GPIO_Pin =GPIO_Pin_13;
	Gpio_Value.GPIO_PuPd = GPIO_PuPd_NOPULL;
	Gpio_Value.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &Gpio_Value);	
	
	PCOut(13) = 1;
}

int get_pm_value(void)
{
	int value;
	
	PCOut(13) = 0;
	delay_us(280);
	adc_start();
	adc_wait();
	value = adc_get_value();
	delay_us(40);
	PCOut(13) = 1;
	delay_us(9680);
	
	return value;
}






