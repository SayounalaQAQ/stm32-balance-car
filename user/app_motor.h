#ifndef _APP_MOTOR_H_
#define _APP_MOTOR_H_

#include "stm32f10x.h"                  // Device header

void App_Motor_Init(void);
void App_Motor_Proc(void);
void App_Motor_SetOmega_L(float omega);
void App_Motor_SetOmega_R(float omega);
void App_Motor_Cmd(uint8_t ON);

#endif
