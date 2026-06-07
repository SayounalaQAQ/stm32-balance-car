#ifndef _APP_ENCODER_H
#define _APP_ENCODER_H

#include "stm32f10x.h"                  // Device header

void App_Encoder_Init(void);
float App_Encoder_GetPos_L(void);
float App_Encoder_GetPos_R(void);
float App_Encoder_GetOmega_L(void);
float App_Encoder_GetOmega_R(void);

#endif
