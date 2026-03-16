#include "wdt.h"

void wdt_init(int ms)
{
	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
	IWDG_SetPrescaler(IWDG_Prescaler_32); 
	IWDG_SetReload(ms);
	IWDG_ReloadCounter();
	IWDG_Enable();
}

void feed_dog(void)
{
	IWDG_ReloadCounter();
}


