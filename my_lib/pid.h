#ifndef _PID_H_
#define _PID_H_

#include "stm32f10x.h"                  // Device header

typedef struct
{
	float Kp;
	float Ki;
	float Kd;
	float Sp;
	uint64_t t_k_1; //上次运行pid的时间
	float err_k_1; //上次运行pid误差值
	float err_int_k_1;//上次运行pid的积分值
	
	float UpperLimit;
	float LowerLimit;
}pid_typedef;

void PID_Init(pid_typedef *PID,float Kp,float Ki,float Kd);
void PID_LimitConfig(pid_typedef *PID,float UpperLimit,float LowerLimit);
void PID_ChangeSp(pid_typedef *PID,float Sp);
float PID_Compute(pid_typedef *PID,float FB);
void PID_Reset(pid_typedef *PID);

#endif
