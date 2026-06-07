#include "app_motor.h"
#include "pid.h"
#include "task.h"
#include "app_encoder.h"
#include "app_bat.h"
#include "app_pwm.h"

static pid_typedef pid_L_struct;
static pid_typedef pid_R_struct;

void App_Motor_Init(void)
{
	PID_Init(&pid_L_struct,0.5,7,0);
	PID_LimitConfig(&pid_L_struct,+8.4f,-8.4f);
	PID_Init(&pid_R_struct,0.5,7,0);
	PID_LimitConfig(&pid_R_struct,+8.4f,-8.4f);
}

void App_Motor_Proc(void)
{
	PERIODIC(1);
	float Omega_L = App_Encoder_GetOmega_L();
	float Omega_R = App_Encoder_GetOmega_R();
	
	float oc_L = PID_Compute(&pid_L_struct,Omega_L);
	float oc_R = PID_Compute(&pid_R_struct,Omega_R);
	
	float Ua_L=oc_L;
	float Ua_R=oc_R;
	
	float vbat = App_Bat_Get();
	
	float duty_L=Ua_L/vbat *100.0f;
	float duty_R=Ua_R/vbat *100.0f;
	
	App_Pwm_Set_L(duty_L);
	App_Pwm_Set_R(duty_R);
}

//设置左电机的转速
void App_Motor_SetOmega_L(float omega)
{
	PID_ChangeSp(&pid_L_struct,omega);
}

//设置右电机的转速
void App_Motor_SetOmega_R(float omega)
{
	PID_ChangeSp(&pid_R_struct,omega);
}

void App_Motor_Cmd(uint8_t ON)
{
	App_Pwm_Cmd(ON);
	PID_Reset(&pid_L_struct);
	PID_Reset(&pid_R_struct);
}
