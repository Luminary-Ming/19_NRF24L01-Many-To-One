#ifndef __UART_H
#define __UART_H

#include "stm32f4xx_conf.h"

typedef void (*usartrecvhandler)(unsigned char);

extern void uart_init(void);

extern void uart_send(unsigned char c);

extern unsigned char uart_recv(void);

extern void set_recv_handler(usartrecvhandler h);

#endif








