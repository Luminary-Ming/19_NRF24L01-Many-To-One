#include "dht.h"
#include "bitband.h"
#include "delay.h"
//PA4
void set_dht_gpio_output(void)
{
	GPIO_InitTypeDef Gpio_Value;
		
	Gpio_Value.GPIO_Mode = GPIO_Mode_OUT;
	Gpio_Value.GPIO_OType = GPIO_OType_PP;
	Gpio_Value.GPIO_Pin = GPIO_Pin_4;
	Gpio_Value.GPIO_PuPd = GPIO_PuPd_NOPULL;
	Gpio_Value.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &Gpio_Value);
}

void set_dht_gpio_input(void)
{
	GPIO_InitTypeDef Gpio_Value;
	
	Gpio_Value.GPIO_Mode = GPIO_Mode_IN;
	Gpio_Value.GPIO_Pin = GPIO_Pin_4;
	Gpio_Value.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOA, &Gpio_Value);	
}

void dht_output_state(int state)
{
	set_dht_gpio_output();
	if(state)
		PAOut(4) = 1;
	else
		PAOut(4) = 0;
}

int dht_input_state(void)
{
	set_dht_gpio_input();
	return PAIn(4);
}

void dht_init(void)
{
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);	
}

void dht_get_data(char *buf)
{
	int i;
	char data = 0;
	int flag = 0;
	int time = 0;

	dht_output_state(1);
	dht_output_state(0);
	delay_ms(20);
	dht_output_state(1);
	
	//while(dht_input_state());
	do
	{
		flag = dht_input_state();
		time++;
		delay_us(2);
	}while(flag == 1 && time < 20);
	
	if(time == 20)
		return;
	
	while(!dht_input_state());
	
	for(i =0; i < 40; i++)
	{
		while(dht_input_state());
		while(!dht_input_state());
		delay_us(40);
		data <<= 1;
		if(dht_input_state())
		{
			data |= 1;
		}
		if((i + 1)% 8 == 0)
		{
			buf[i / 8] = data;
			data = 0;
		}
	}
	dht_output_state(1);	
}






