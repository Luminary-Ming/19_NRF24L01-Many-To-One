#include "stm32f4xx_conf.h"
#include "usart.h"
#include "esp8266.h"

void UART4_IRQHandler(void)
{
	uint8_t c;

	if (USART_GetITStatus(UART4, USART_IT_RXNE) == SET) 
	{
		c = USART_ReceiveData(UART4);
		dataHandler(c);
		USART_ClearITPendingBit(UART4, USART_IT_RXNE);
	}
}
/*
void USART_IRQHandler(void)
{
	if(USART_GetFlagStatus(UART4,USART_IT_RXNE) == SET)//判断是否是由USART4的接收数据触发的中断
	{
		dataHandler(USART_ReceiveData(UART4));//接收USART4的数据，并把接收到的数据以传参的形式传递给回调函数
		USART_ClearITPendingBit(UART4, USART_IT_RXNE);//清除USART2接收数据的中断标志
	}
}
*/

void usart_init(void)
{
	GPIO_InitTypeDef GPIOA_Config_Value;
	USART_InitTypeDef USART4_Config_Value;
	NVIC_InitTypeDef NVIC_Config_Value;
	
	//1.打开GPIOA组和UART4的时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_UART4, ENABLE);
	
	//2.配置PA0和PA1为复用功能(串口4)
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource0, GPIO_AF_UART4);
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource1, GPIO_AF_UART4);

	GPIOA_Config_Value.GPIO_Mode = GPIO_Mode_AF;
	GPIOA_Config_Value.GPIO_OType = GPIO_OType_PP;
	GPIOA_Config_Value.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
	GPIOA_Config_Value.GPIO_PuPd = GPIO_PuPd_UP;
	GPIOA_Config_Value.GPIO_Speed = GPIO_Speed_100MHz;
	GPIO_Init(GPIOA, &GPIOA_Config_Value);

	//3.配置串口
	USART4_Config_Value.USART_BaudRate = 115200;//ESP8266规定波特率必须是115200
	USART4_Config_Value.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	USART4_Config_Value.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
	USART4_Config_Value.USART_Parity = USART_Parity_No;
	USART4_Config_Value.USART_StopBits = USART_StopBits_1;
	USART4_Config_Value.USART_WordLength = USART_WordLength_8b;
	USART_Init(UART4, &USART4_Config_Value);
	
	//4.使能uart4的接收中断
	USART_ITConfig(UART4, USART_IT_RXNE, ENABLE);
	
	//5.配置中断
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);
	
	NVIC_Config_Value.NVIC_IRQChannel = UART4_IRQn;
	NVIC_Config_Value.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Config_Value.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_Config_Value.NVIC_IRQChannelSubPriority = 3;
	NVIC_Init(&NVIC_Config_Value);	
	
	//6.使能uart4
	USART_Cmd(UART4, ENABLE);
}

void usart_send(uint8_t c)
{	
	USART_SendData(UART4, c);
	while (USART_GetFlagStatus(UART4, USART_FLAG_TXE) != SET);
	USART_ClearFlag(UART4, USART_FLAG_TC);
}

void usart_send_data(char *buf)
{
	while(*buf != '\0') 
	{
		usart_send(*buf);
		buf++;
	}
}

