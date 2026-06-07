#ifndef _app_bat_h
#define _app_bat_h

#include "stm32f10x.h"                  // Device header

void APP_BAT_Init(void);
float App_Bat_Get(void);
void App_Bat_Proc(void);
#endif
