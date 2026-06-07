#ifndef _APP_PWM_H
#define _APP_PWM_H

#include "stm32f10x.h"                  // Device header

void App_Pwm_Init(void);
void App_Pwm_Cmd(uint8_t on);
void App_Pwm_Set_L(float Duty);
void App_Pwm_Set_R(float Duty);
	
#endif
