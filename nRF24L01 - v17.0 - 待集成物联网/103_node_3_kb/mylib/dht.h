#ifndef __HDT_H
#define __HDT_H

#include "stm32f10x_conf.h"

extern void dht_init(void);

extern void get_dht_value(u8 data[5]);//获取DHT11采集的数据


#endif




