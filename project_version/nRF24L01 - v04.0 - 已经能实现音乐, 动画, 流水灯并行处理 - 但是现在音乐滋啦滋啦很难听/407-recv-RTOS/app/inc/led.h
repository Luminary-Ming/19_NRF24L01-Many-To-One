#ifndef __LED_H
#define __LED_H

#include "stm32f4xx.h"
/*
	MODER		输出模式
	OTYPER	推挽输出
	OSPEEDR	50MHz
	PUPDR		无上拉无下拉
	ODR			0是亮1是灭
*/

#define GPIOE_MODER		(*(volatile unsigned int *)(GPIOE_BASE + 0x00))
#define GPIOE_OTYPER	(*(volatile unsigned int *)(GPIOE_BASE + 0x04))
#define GPIOE_OSPEEDR (*(volatile unsigned int *)(GPIOE_BASE + 0x08))
#define GPIOE_PUPDR 	(*(volatile unsigned int *)(GPIOE_BASE + 0x0C))
#define GPIOE_ODR		 	(*(volatile unsigned int *)(GPIOE_BASE + 0x14))

#define GPIOG_MODER		(*(volatile unsigned int *)(GPIOG_BASE + 0x00))
#define GPIOG_OTYPER	(*(volatile unsigned int *)(GPIOG_BASE + 0x04))
#define GPIOG_OSPEEDR (*(volatile unsigned int *)(GPIOG_BASE + 0x08))
#define GPIOG_PUPDR 	(*(volatile unsigned int *)(GPIOG_BASE + 0x0C))
#define GPIOG_ODR		 	(*(volatile unsigned int *)(GPIOG_BASE + 0x14))

extern void led_init(void);//初始化gpio

extern void led_on(int no);//亮灯

extern void led_off(int no);//灭灯

#endif





