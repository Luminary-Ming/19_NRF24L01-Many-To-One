#ifndef __CALCULATOR_H
#define __CALCULATOR_H

#include "stm32f10x.h"

//计算机状态
typedef struct {
    long num1;
    long num2;
    long result;
    uint8_t oper;
	uint8_t step; //0:输入第一个数，1:输入运算符，2:输入第二个数，3:显示结果 
} Calculator_t;

// 初始化计算机
extern void calc_init(Calculator_t *calc);

// 处理按键
extern void calc_process_key(Calculator_t *calc, uint8_t key);

// 执行计算
extern void calc_compute(Calculator_t *calc);

// 清除重置
extern void calc_clear(Calculator_t *calc);

#endif