#include "ldt.h"
#include "bitband.h"
#include "delay.h"


#define HC138_A0    PCOut(11)
#define HC138_A1    PCOut(12)
#define HC138_A2    PDOut(2)
#define HC595_DATA  PBOut(3)
#define HC595_SCLK  PBOut(5)
#define HC595_LCLK  PBOut(4)


void ldt_init(void)  //初始化数码管使用的gpio管脚
{
	GPIO_InitTypeDef GPIO_Value;
	
  RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_GPIOC | RCC_APB2Periph_GPIOD | RCC_APB2Periph_AFIO,ENABLE);

	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);//把pb3管脚进行重映射，失能SWJ_JTAG

  GPIO_Value.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Value.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5;
	GPIO_Value.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_Value);

	GPIO_Value.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Value.GPIO_Pin = GPIO_Pin_11 | GPIO_Pin_12;
	GPIO_Value.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOC, &GPIO_Value);
	
	GPIO_Value.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_Value.GPIO_Pin = GPIO_Pin_2;
	GPIO_Value.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOD, &GPIO_Value);
}


void hc138_out_data(u8 data)  //通过74H138选择数码管的公共端
{
		switch(data)
		{
			case 0 : HC138_A2=0;HC138_A1=0;HC138_A0=0;break;//让CH1公共端有效
			case 1 : HC138_A2=0;HC138_A1=0;HC138_A0=1;break;//让CH2公共端有效
			case 2 : HC138_A2=0;HC138_A1=1;HC138_A0=0;break;//让CH3公共端有效
			case 3 : HC138_A2=0;HC138_A1=1;HC138_A0=1;break;//让CH4公共端有效
		
		}

}


void hc595_send_data(u8 data)  //通过74H595把串行的编码转换成并行的数据
{
	u8 i=0;
	
	for(i=0;i<8;i++)
	{
		HC595_SCLK =0;//拉低移位寄存器的时钟线
		  if(data & 0x80)//取形参最高位数据
				HC595_DATA = 1 ;//通过串行数据线输入1
			else
				HC595_DATA = 0 ;
			data <<= 1 ;//让data的每一位左移一位（取次高位）
			HC595_SCLK = 1 ;//
	}
	HC595_LCLK = 0 ;//拉低存储寄存器的时钟线
	HC595_LCLK = 1 ;//拉高存储寄存器的时钟线

}


void digit_show_data(int data)//把形参通过四位数码管显示
{
	unsigned char ledcode[] = {0x3f,0x06,0x5b,0x4f,   //0,1,2,3
	                           0x66,0x6d,0x7d,0x07,   //4,5,6,7
	                           0x7f,0x6f,0x77,0x7c,   //8,9,A,B
	                           0x39,0x5e,0x79,0x71};  //C,D E,F
	u8 d[4] = {0};
	u8 i = 0;
	//把data每一位取出来存在d数组中
	d[0]=data/1000;
	d[1]= data/100%10;
	d[2]=data/10%10;
	d[3]=data%10;
	for(i=0;i<4;i++)
	{
		hc138_out_data(i);//循环选择公共端有效
		hc595_send_data(ledcode[d[i]]);//把该位置上的编码转换成并行数据
	  delay_ms(5);
		hc595_send_data(0);//手动清空74HC595
	}
	
}


