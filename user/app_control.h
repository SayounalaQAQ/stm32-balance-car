#ifndef _APP_CONTROL_H_
#define _APP_CONTROL_H_

#include "stm32f10x.h"                  // Device header

void App_Control_Init(void);
void App_Control_Proc(void);
void App_Control_Reset(void);
void App_Control_SetRunSpeed(float runspeed);
void App_Control_SetTurnSpeed(float Turnspeed);

#endif
