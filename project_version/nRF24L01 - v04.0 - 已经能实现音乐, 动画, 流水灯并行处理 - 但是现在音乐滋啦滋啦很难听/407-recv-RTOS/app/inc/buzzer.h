#ifndef __BUZZER_H
#define __BUZZER_H

#include "stm32f4xx.h"

#define GPIOD_MODER		(*(volatile unsigned int *)(GPIOD_BASE + 0x00))
#define GPIOD_OTYPER	(*(volatile unsigned int *)(GPIOD_BASE + 0x04))
#define GPIOD_OSPEEDR (*(volatile unsigned int *)(GPIOD_BASE + 0x08))
#define GPIOD_PUPDR 	(*(volatile unsigned int *)(GPIOD_BASE + 0x0C))
#define GPIOD_ODR		 	(*(volatile unsigned int *)(GPIOD_BASE + 0x14))

extern void buzzer_init(void);

extern void buzzer_on(void);

extern void buzzer_off(void);

#endif



