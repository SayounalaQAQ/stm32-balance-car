#include "mpu6050_test.h"
#include "app_mpu6050.h"
#include "app_usart2.h"
#include "delay.h"
#include "task.h"

void mpu6050_test(void)
{
	App_MPU6050_Init();
	App_Usart2_Init();
    while(1)
    {
		App_MPU6050_Update();
	    float ax = App_MPU6050_GetAx();
		float ay = App_MPU6050_GetAy();
		float az = App_MPU6050_GetAz();
		float temp = App_MPU6050_GetTemp();
		float gx = App_MPU6050_GetGx();
		float gy = App_MPU6050_GetGy();
		float gz = App_MPU6050_GetGz();
		My_USART_Printf(USART2,"%f,%f,%f,%f,%f,%f,%f\n",ax,ay,az,temp,gx,gy,gz);
		Delay(10);
	}
}

static void Usart2_Proc(void);

void mpu6050_proc_test(void)
{
	App_MPU6050_Init();
	App_Usart2_Init();
	while(1)
    {
		App_MPU6050_Proc();
		Usart2_Proc();
	}
}

static void Usart2_Proc(void)
{
	PERIODIC(10);
	float ax = App_MPU6050_GetAx();
	float ay = App_MPU6050_GetAy();
	float az = App_MPU6050_GetAz(); 
	float temp = App_MPU6050_GetTemp( );	
	float gx = App_MPU6050_GetGx();
	float gy = App_MPU6050_GetGy();
	float gz = App_MPU6050_GetGz();
	float yaw =App_MPU6050_GetYaw();
    float pitch=App_MPU6050_GetPitch();
    float roll =App_MPU6050_GetRoll();
	My_USART_Printf(USART2,"%f,%f,%f,%f,%f,%f,%f,%f,%f,%f\n",ax,ay,az,temp,gx,gy,gz,yaw,pitch,roll);
}
