#include "stm32f10x.h"
#include "bat_test.h"
#include "app_bat.h"
#include "app_button.h"
#include "app_pwm.h"
#include "pwm_test.h"
#include "encoder_test.h"
#include "mpu6050_test.h"
#include "app_motor.h"
#include "app_mpu6050.h"
#include "app_encoder.h"
#include "app_usart2.h"
#include "delay.h"
#include "task.h"
#include "app_control.h"
#include "app_rc.h"

//static void Usart2_proc(void);
int main(void)
{
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);
//	bat_Test();
//	Pwm_Test();  
//  encoder_Test();	
//	encoder_M_Test();
//	encoder_T_Test();
//	mpu6050_test();
//	mpu6050_proc_test();
	APP_BAT_Init();
	App_Button_Init();
	App_Motor_Init();
	App_MPU6050_Init();
	App_Encoder_Init();
	App_Usart2_Init();
	App_Pwm_Init();
	App_Control_Init();
	App_RC_Init();
	while(1)
	{
		App_Bat_Proc();
		App_Button_Proc();
		App_Motor_Proc();
		App_MPU6050_Proc();
		App_RC_Proc();
		App_Control_Proc();
	}
}

//static void Usart2_proc(void)
//{
//	PERIODIC(10);
//	float Omega_L= App_Encoder_GetOmega_L();
//	float Omega_R= App_Encoder_GetOmega_R();
//	
//	
//	My_USART_Printf(USART2,"%.3f,%.3f,%.3f\n",tagetOmega,Omega_L,Omega_R);
//}
