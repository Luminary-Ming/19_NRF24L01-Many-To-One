#ifndef __USART1_H
#define __USART1_H

#include "stm32f10x_conf.h"

typedef void (*usart1_handler)(u8);//定义函数指针类型

extern void usart_1_init(void);

extern void usart_1_send_byte(u8 data);//通过串口1发送1byte的数据

extern void usart_1_send_data(u8 *buf);//通过串口1发送多个byte的数据

extern u8 usart_1_recv_byte(void);//通过串口1接收1byte的数据

extern u8 usart_1_recv_data(void);//通过串口1接收数据包

extern void set_usart1_handler(usart1_handler h);

#endif


