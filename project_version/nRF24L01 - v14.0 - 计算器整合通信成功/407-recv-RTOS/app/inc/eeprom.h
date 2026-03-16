#ifndef __EEPROM_H
#define __EEPROM_H

#include "stm32f4xx_conf.h"

extern void eeprom_init(void);

extern void eeprom_write_byte(u8 daddr, u8 waddr, u8 data);

extern u8 eeprom_read_byte(u8 daddr, u8 waddr);

#endif










