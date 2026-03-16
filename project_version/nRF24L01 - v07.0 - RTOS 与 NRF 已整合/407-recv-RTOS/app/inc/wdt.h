#ifndef __WDT_H
#define __WDT_H

#include "stm32f4xx_conf.h"

extern void wdt_init(int ms);

extern void feed_dog(void);

#endif










