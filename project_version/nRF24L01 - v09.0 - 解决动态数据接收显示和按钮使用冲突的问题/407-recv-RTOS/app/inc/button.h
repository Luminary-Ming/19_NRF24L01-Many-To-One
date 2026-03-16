#ifndef __BUTTON_H
#define __BUTTON_H
/*
KEY0	PF9
KEY1	PF8
KEY2	PF7
KEY3	PE6
按下是低电平	0
抬起是高电平	1
*/
#include "stm32f4xx_conf.h"

#define GPIOE_MODER		(*(volatile unsigned int *)(GPIOE_BASE + 0x00))
#define GPIOE_PUPDR 	(*(volatile unsigned int *)(GPIOE_BASE + 0x0C))
#define GPIOE_IDR		 	(*(volatile unsigned int *)(GPIOE_BASE + 0x10))

#define GPIOF_MODER		(*(volatile unsigned int *)(GPIOF_BASE + 0x00))
#define GPIOF_PUPDR 	(*(volatile unsigned int *)(GPIOF_BASE + 0x0C))
#define GPIOF_IDR		 	(*(volatile unsigned int *)(GPIOF_BASE + 0x10))

extern void button_init(void);

extern int button_state(int no);

#endif







