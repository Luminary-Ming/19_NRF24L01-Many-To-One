#ifndef __LDT_H
#define __LDT_H

#include "stm32f10x_conf.h"

extern void ldt_init(void);//初始化数码管使用的gpio管脚

extern void hc138_out_data(u8 data);//通过74H138选择数码管的公共端

extern void hc595_send_data(u8 data);//通过74H595把串行的编码转换成并行的数据

extern void digit_show_data(int data);//把形参的数字通过四位数码管显示






#endif