#ifndef __EINT_H
#define __EINT_H

/*
	KEY0  PC9
	KEY1  PC8
	KEY2  PA0
	PC9 PC8 配置为上拉输入
	PA0 配置为下拉输入
*/

#include "stm32f10x_conf.h"

typedef void (*eint_handlar)(void);//定义函数指针类型

extern void eint_init(void);

extern void set_eint_handlar(eint_handlar h0,eint_handlar h1,eint_handlar h2); 



#endif

