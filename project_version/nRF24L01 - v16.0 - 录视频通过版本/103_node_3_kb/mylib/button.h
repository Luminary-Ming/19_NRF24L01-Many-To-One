#ifndef __BUTTON_H
#define __BUTTON_H

#include "stm32f10x_conf.h"
/*
#define GPIOA_CRL *(volatile unsigned int *) (GPIOA_BASE + 0x00)
#define GPIOA_IDR *(volatile unsigned int *) (GPIOA_BASE + 0x08)
#define GPIOA_ODR *(volatile unsigned int *) (GPIOA_BASE + 0x0C)

#define GPIOC_CRH *(volatile unsigned int *) (GPIOC_BASE + 0x04)
#define GPIOC_IDR *(volatile unsigned int *) (GPIOC_BASE + 0x08)
#define GPIOC_ODR *(volatile unsigned int *) (GPIOC_BASE + 0x0C)
	*/
extern void button_init(void);

int button_status(int num);


#endif



