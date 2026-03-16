#include "uart.h"

usartrecvhandler handler;

void uart_init(void)
{
	GPIO_InitTypeDef Gpio_Value;
	USART_InitTypeDef Usart_Value;
	NVIC_InitTypeDef Nvic_Value;
	
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
	
	Gpio_Value.GPIO_Mode = GPIO_Mode_AF;
	Gpio_Value.GPIO_OType = GPIO_OType_PP;
	Gpio_Value.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10;
	Gpio_Value.GPIO_PuPd = GPIO_PuPd_NOPULL;
	Gpio_Value.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOA, &Gpio_Value);
	
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource9, GPIO_AF_USART1);
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource10, GPIO_AF_USART1);
	
	Usart_Value.USART_BaudRate = 115200;
	Usart_Value.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	Usart_Value.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	Usart_Value.USART_Parity = USART_Parity_No;
	Usart_Value.USART_StopBits = USART_StopBits_1;
	Usart_Value.USART_WordLength = USART_WordLength_8b;
	USART_Init(USART1, &Usart_Value);
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	Nvic_Value.NVIC_IRQChannel = USART1_IRQn;
	Nvic_Value.NVIC_IRQChannelCmd = ENABLE;
	Nvic_Value.NVIC_IRQChannelPreemptionPriority = 2;
	Nvic_Value.NVIC_IRQChannelSubPriority = 2;
	NVIC_Init(&Nvic_Value);
	
	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);
	USART_Cmd(USART1, ENABLE);
}

void uart_send(unsigned char c)
{
	USART_SendData(USART1, (uint16_t)c);
	while(USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);
	USART_ClearFlag(USART1, USART_FLAG_TXE);
}

unsigned char uart_recv(void)
{
	return 0;
}

void USART1_IRQHandler(void)
{
	if(USART_GetITStatus(USART1, USART_IT_RXNE) == SET)
	{
		handler((unsigned char)USART_ReceiveData(USART1));
		USART_ClearITPendingBit(USART1, USART_IT_RXNE);
	}
}

void set_recv_handler(usartrecvhandler h)
{
	handler = h;
}



