#include "eeprom.h"
#include "gpio_iic.h"
#include "delay.h"

void eeprom_init(void)
{
	IIC_Init();
}

void eeprom_write_byte(u8 daddr, u8 waddr, u8 data)
{
	IIC_Start();
	IIC_Send_Byte(daddr);
	IIC_Wait_Ack();
	IIC_Send_Byte(waddr);
	IIC_Wait_Ack();
	IIC_Send_Byte(data);
	IIC_Wait_Ack();
	IIC_Stop();
	delay_ms(10);
}

u8 eeprom_read_byte(u8 daddr, u8 waddr)
{
	u8 data;
	
	IIC_Start();
	IIC_Send_Byte(daddr);
	IIC_Wait_Ack();
	IIC_Send_Byte(waddr);
	IIC_Wait_Ack();
	IIC_Start();
	IIC_Send_Byte(daddr | 1);
	IIC_Wait_Ack();
	data = IIC_Read_Byte(0);
	IIC_Stop();
	
	return data;
}












