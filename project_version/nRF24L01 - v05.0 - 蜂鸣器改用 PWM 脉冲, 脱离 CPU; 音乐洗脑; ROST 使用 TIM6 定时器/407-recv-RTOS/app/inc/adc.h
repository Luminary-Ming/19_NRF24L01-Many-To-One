#ifndef __ADC_H
#define __ADC_H
// PC0	ADC123 In10
#include "stm32f4xx_conf.h"

extern void adc_init(void);

extern void adc_start(void);

extern void adc_wait(void);

extern int adc_get_value(void);

#endif








