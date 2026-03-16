#ifndef __KB_H
#define __KB_H

#include "stm32f10x_conf.h"

extern void kb_init(void);

extern uint8_t kb_scan(void);

//获取按键
extern uint8_t kb_get_key(void);

//获取按键数字
extern uint8_t kb_get_number(void);

//获取运算符(+ - * /)
extern uint8_t kb_get_operator(void);


#endif