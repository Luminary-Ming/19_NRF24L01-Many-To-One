#include "usart1.h"
#include "stdio.h"

usart1_handler u1_h;

/*int fputc(int c,FILE *fp)//使用串口1重新实现fputc
{
	usart_1_send_byte(c);
	return c;
}
*/

//禁用半主机模式
#pragma import(__use_no_semihosting)
struct __FILE
{
	int a;
};
FILE __stdout;
FILE __stdin;

void _sys_exit(void)
{

}

int fputc(int c,FILE *fp)
{
	usart_1_send_byte(c);
	return c;
}


void usart_1_init(void)
{
	GPIO_InitTypeDef Gpio_Value;
	USART_InitTypeDef USART_Value;
	NVIC_InitTypeDef Nvic_value;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA | RCC_APB2Periph_USART1,ENABLE);
	
	Gpio_Value.GPIO_Mode = GPIO_Mode_AF_PP;
	Gpio_Value.GPIO_Pin = GPIO_Pin_9;
	Gpio_Value.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &Gpio_Value);
	
	Gpio_Value.GPIO_Mode = GPIO_Mode_IN_FLOATING;
	Gpio_Value.GPIO_Pin = GPIO_Pin_10;
	GPIO_Init(GPIOA, &Gpio_Value);
	
	USART_Value.USART_BaudRate = 115200;
	USART_Value.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART_Value.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART_Value.USART_Parity = USART_Parity_No;
	USART_Value.USART_StopBits = USART_StopBits_1;
	USART_Value.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART1, &USART_Value);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	Nvic_value.NVIC_IRQChannel = USART1_IRQn;
	Nvic_value.NVIC_IRQChannelCmd = ENABLE;
	Nvic_value.NVIC_IRQChannelPreemptionPriority = 2;
	Nvic_value.NVIC_IRQChannelSubPriority = 2;
	NVIC_Init(&Nvic_value);
	
	USART_ITConfig(USART1,USART_IT_RXNE,ENABLE);//使能了usart1接收数据的中断
	
	USART_Cmd(USART1, ENABLE);
}


void usart_1_send_byte(u8 data)//通过串口1发送1byte的数据
{
	USART1->SR;
	USART_SendData(USART1, data);
	while(USART_GetFlagStatus(USART1, USART_FLAG_TC) == RESET);
	USART_ClearFlag(USART1, USART_FLAG_TC);

}

void usart_1_send_data(u8 *buf)//通过串口发送多个字节数据
{
	while (*buf != '\0')
    {
		 usart_1_send_byte(*buf++); 
	}
}


void USART1_IRQHandler(void)
{
 if(USART_GetITStatus(USART1,USART_IT_RXNE) == SET)
 {
	u1_h(USART_ReceiveData(USART1));
 USART_ClearITPendingBit(USART1,USART_IT_RXNE);
	 
 }
}




u8 usart_1_recv_byte(void)//通过串口1接收1byte的数据
{
  u8 data = 0;
	if(USART_GetFlagStatus(USART1, USART_FLAG_RXNE) == SET){
		data = USART_ReceiveData(USART1);
		USART_ClearFlag(USART1, USART_FLAG_RXNE);
	}
	return data;
}



void set_usart1_handler(usart1_handler h)
{
	u1_h = h;
}	




