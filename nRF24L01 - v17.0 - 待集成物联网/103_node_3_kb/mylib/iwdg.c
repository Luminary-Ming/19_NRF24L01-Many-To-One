#include "iwdg.h"

void iwdg_init(int ms)
{
	IWDG_WriteAccessCmd(IWDG_WriteAccess_Enable);
	IWDG_SetPrescaler(IWDG_Prescaler_64);
	IWDG_SetReload(ms);
	IWDG_ReloadCounter();
	IWDG_Enable();
}

void iwdg_feed_dog(void)
{
IWDG_ReloadCounter();


}