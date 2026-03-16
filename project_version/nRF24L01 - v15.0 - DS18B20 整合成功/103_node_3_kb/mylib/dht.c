#include "dht.h"
#include "bitband.h"
#include "delay.h"

static void set_dht_gpio_output(void)  //°ÑgpioÊ¹ÓÃµÄ¹Ü½Å³õÊ¼»¯ÎªÍÆÍìÊä³ö
{
	GPIO_InitTypeDef Gpio_Value;
	Gpio_Value.GPIO_Mode = GPIO_Mode_Out_PP;
	Gpio_Value.GPIO_Pin = GPIO_Pin_10;
}

static void set_dht_gpio_input(void)//°ÑgpioÊ¹ÓÃµÄ¹Ü½Å³õÊ¼»¯Îª¸¡¿ÕÊäÈë
{
	GPIO_InitTypeDef Gpio_Value;
	Gpio_Value.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	Gpio_Value.GPIO_Pin = GPIO_Pin_10;
	GPIO_Init(GPIOC,&Gpio_Value);
}

static void dht_output_status(int state)  //¿ØÖÆÊı¾İÏßÊä³ö¸ßµÍµçÆ½
{
		set_dht_gpio_output();
		if(state == 0)
			PCOut(10) = 0;
		else
			PCOut(10) = 1;
	
}

static int dht_input_status(void)
{
	set_dht_gpio_input();
	return PCIn(10);
}

void dht_init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
}

void get_dht_value(u8 data[5])  //»ñÈ¡DHT11²É¼¯µÄÊı¾İ
{
	u8 flag =0;
	u8 time =0;
	u8 tmp =0;
	u8 res =0x80;
	int i =0,j=0;
	
	dht_output_status(1);//À­¸ßÊı¾İÏß
	dht_output_status(0);//À­µÍÊı¾İÏß
	delay_ms(20);
	dht_output_status(1);
	//·½·¨1£ºÒÔËÀµÈµÄ·½Ê½µÈ´ıÊı¾İÏß±»À­µÍ  while(dht_input_status());Í
	//·½·¨2£º³¬Ê±´¦Àí
	do
	{
		flag = dht_input_status();
		delay_us(2);
		time++;
	}while(flag ==1 && time <=20);
	
	if(time > 20)//ÅĞ¶ÏÊÇ·ñ³¬Ê±
		return ;//ÓÉÓÚ³¬Ê±£¬½áÊøº¯Êı
	while(!dht_input_status());
	//Ñ­»·½ÓÊÕ40bitÊı¾İ£¬¸ßÎ»ÏÈ³ö  
for(i = 0; i < 40; i++)
{
    while(!dht_input_status());
    while(!dht_input_status());
    delay_us(40);
    tmp <<= 1;
    if(dht_input_status())
        tmp |= 1;
    if((i + 1) % 8 == 0)
    {
        data[i / 8] = tmp;
        tmp = 0;
    }
}
dht_output_status(1);

}