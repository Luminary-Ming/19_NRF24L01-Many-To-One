#ifndef __SWITCH_H
#define __SWITCH_H
/*
Relay_CNT1	PB6
Relay_CNT2	PB7
Relay_CNT3	PG7
高电平继电器工作	灯亮
低电平继电器复位	灯灭
*/
#include "stm32f4xx_conf.h"

#define GPIOB_MODER		(*(volatile unsigned int *)(GPIOB_BASE + 0x00))
#define GPIOB_OTYPER	(*(volatile unsigned int *)(GPIOB_BASE + 0x04))
#define GPIOB_OSPEEDR (*(volatile unsigned int *)(GPIOB_BASE + 0x08))
#define GPIOB_PUPDR 	(*(volatile unsigned int *)(GPIOB_BASE + 0x0C))
#define GPIOB_ODR		 	(*(volatile unsigned int *)(GPIOB_BASE + 0x14))

#define GPIOG_MODER		(*(volatile unsigned int *)(GPIOG_BASE + 0x00))
#define GPIOG_OTYPER	(*(volatile unsigned int *)(GPIOG_BASE + 0x04))
#define GPIOG_OSPEEDR (*(volatile unsigned int *)(GPIOG_BASE + 0x08))
#define GPIOG_PUPDR 	(*(volatile unsigned int *)(GPIOG_BASE + 0x0C))
#define GPIOG_ODR		 	(*(volatile unsigned int *)(GPIOG_BASE + 0x14))

extern void switch_init(void);

extern void switch_on(int no);

extern void switch_off(int no);

#endif







