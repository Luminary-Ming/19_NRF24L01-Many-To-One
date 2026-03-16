#include "debug.h"


#pragma import(__use_no_semihosting)

struct __FILE
{
    int handle;
};

FILE __stdout;

void _sys_exit(int x)
{ 
    x = x;
}


int fputc(int ch, FILE *f)
{
    while((USART1->SR & 0X40) == 0); 
    USART1->DR = (uint8_t)ch;
    return ch;
}


void Debug_Init(uint32_t bound_rate)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE); 
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);

    GPIO_PinAFConfig(GPIOA, GPIO_PinSource9, GPIO_AF_USART1);  
    GPIO_PinAFConfig(GPIOA, GPIO_PinSource10, GPIO_AF_USART1); 

    GPIO_InitStructure.GPIO_Pin    = GPIO_Pin_9 | GPIO_Pin_10;  
    GPIO_InitStructure.GPIO_Mode   = GPIO_Mode_AF;             
    GPIO_InitStructure.GPIO_Speed  = GPIO_Speed_100MHz;          
    GPIO_InitStructure.GPIO_OType  = GPIO_OType_PP;             
    GPIO_InitStructure.GPIO_PuPd   = GPIO_PuPd_UP;              
    GPIO_Init(GPIOA, &GPIO_InitStructure);                     

    USART_InitStructure.USART_BaudRate              = bound_rate;                      
    USART_InitStructure.USART_WordLength            = USART_WordLength_8b;              
    USART_InitStructure.USART_StopBits              = USART_StopBits_1;                 
    USART_InitStructure.USART_Parity                = USART_Parity_No;                  
    USART_InitStructure.USART_HardwareFlowControl   = USART_HardwareFlowControl_None;   
    USART_InitStructure.USART_Mode                  = USART_Mode_Rx | USART_Mode_Tx;   
    USART_Init(USART1, &USART_InitStructure);                                           
    USART_Cmd(USART1, ENABLE);                                                          
}
