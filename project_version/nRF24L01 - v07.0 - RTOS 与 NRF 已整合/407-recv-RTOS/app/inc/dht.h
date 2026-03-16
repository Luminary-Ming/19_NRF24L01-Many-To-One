#ifndef __DHT_H
#define __DHT_H

#include "stm32f4xx_conf.h"

extern void dht_output_state(int state);

extern int dht_input_state(void);

extern void dht_init(void);

extern void dht_get_data(char *buf);

#endif







