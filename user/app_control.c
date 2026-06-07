#include "app_control.h"
#include "pid.h"
#include "task.h"
#include "app_mpu6050.h"
#include "qmath.h"
#include "app_motor.h"
#include "delay.h"
#include "app_encoder.h"

static pid_typedef Control_theta={0};
static pid_typedef Control_theta_dot={0};
static pid_typedef Control_speed={0};
static pid_typedef Control_turn={0};
static float seita=0.0f;
static float seita_dot=0.0f;
static float omega_ref=0.0;
static const float g = 9.8;
static const float lp = 0.062; //电池重心到轮胎的距离
static const float Rw = 0.032; //luntai 半径
static uint64_t lasttime =0;

void App_Control_Init(void)
{
	PID_Init(&Control_theta,4.0f,0.0f,0.0f);
	PID_LimitConfig(&Control_theta,+12.57f,-12.57f);
	PID_Init(&Control_theta_dot,10.0f,10.0f,0.0f);
	PID_LimitConfig(&Control_theta_dot,+125.7f,-125.7f);
	PID_Init(&Control_speed,10.0f,1.0f,0.0f);
	PID_LimitConfig(&Control_speed,0.5*g,-0.5*g);
	PID_Init(&Control_turn,1.0f,0.0f,0.0f);
	PID_LimitConfig(&Control_turn,+15.0f,-15.0f);
}

void App_Control_Proc(void)
{
	PERIODIC(5);
	uint64_t T=GetUs();
	float deltaT =(T-lasttime)*1.0e-6f;
	
	//-1.改变速度环的设定值
//	PID_ChangeSp(&Control_speed,0.0f);
	//-2.读取角速度，
	float Omega_L = App_Encoder_GetOmega_L();
	float Omega_R = App_Encoder_GetOmega_R();
	seita=App_MPU6050_GetPitch()*0.017453f;
	seita_dot=App_MPU6050_GetGx()*0.017453f;
	//-3.计算返回值线速度，w1=w-w2
	float Omega = 0.5*(Omega_L+Omega_R);
	float Omega_2=-seita_dot*(lp+Rw)/Rw;
	float Omega_1=Omega-Omega_2;
	float x_dot=Omega_1*Rw;
	//-4.执行pid运算
	float seita_ref= qatan(PID_Compute(&Control_speed,x_dot)/g);
	//1、给seitaPID赋规定值
	PID_ChangeSp(&Control_theta,seita_ref);
	//3、将角度传给seitaPID
	float seita_dot_ref=PID_Compute(&Control_theta,seita);
	//4、将seita_dot_ref和seita_dot给PID第二个
	PID_ChangeSp(&Control_theta_dot,seita_dot_ref);
	float seita_dot_dot_ref=PID_Compute(&Control_theta_dot,seita_dot);
	//5、倒立摆的逆解算 由角加速度解算出位移加速度
	float x_dot_dot_ref =(g*qsin(seita)-seita_dot_dot_ref*lp)/qcos(seita);
	//6.加速度解算为角速度
	if(lasttime!=0)
	{
		omega_ref += 1.0f/Rw*x_dot_dot_ref*deltaT;
	}
	//限幅
	if(omega_ref > 20.0f) omega_ref = 20.0f;
	if(omega_ref < -20.0f) omega_ref = -20.0f;
	
	//设置转向环
	float gz=App_MPU6050_GetGz()*0.017453f;
	float diff_ref= PID_Compute(&Control_turn,gz);
	//7.设置轮胎转速
	App_Motor_SetOmega_L(omega_ref+diff_ref);
	App_Motor_SetOmega_R(omega_ref-diff_ref);
	lasttime=T;
}

void App_Control_Reset(void)
{
	omega_ref=0.0f;
	lasttime=0;
    PID_Reset(&Control_speed);
	PID_Reset(&Control_theta);
	PID_Reset(&Control_theta_dot);
}

void App_Control_SetRunSpeed(float runspeed)
{
	PID_ChangeSp(&Control_speed,runspeed);
}

void App_Control_SetTurnSpeed(float Turnspeed)
{
	PID_ChangeSp(&Control_turn,Turnspeed);
}
