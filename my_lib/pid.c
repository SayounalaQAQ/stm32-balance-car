#include "pid.h"
#include "delay.h"

//初始化pid系数。
void PID_Init(pid_typedef *PID,float Kp,float Ki,float Kd)
{
	PID->Kp =Kp; //比例系数
	PID->Ki =Ki; //积分系数
	PID->Kd =Kd; //微分系数
	PID->Sp =0.0f; //用户设定值
	PID->t_k_1 =0;
	PID->err_k_1=0;
	PID->err_int_k_1=0;
	PID->UpperLimit=3.4e+38f;
	PID->LowerLimit=-3.4e+38f;
}

//修改pid co的上下限
void PID_LimitConfig(pid_typedef *PID,float UpperLimit,float LowerLimit)
{
    PID->UpperLimit=UpperLimit;
	PID->LowerLimit=LowerLimit;
}

//单次修改用户设定值。 
void PID_ChangeSp(pid_typedef *PID,float Sp)
{
	PID->Sp = Sp;
}

//pid输出co
float PID_Compute(pid_typedef *PID,float FB)
{
	float err=PID->Sp - FB; //计算err
    uint64_t t_k=GetUs();
	float deltaT=(t_k-PID->t_k_1)*1.0e-6f;
	float err_dev=0.0f;
	float err_int=0.0f;
	//首次运行忽略微积分
	if(PID->t_k_1!=0)
	{
		err_dev=(err-PID->err_k_1)/deltaT;
	    err_int=PID->err_int_k_1+(err+PID->err_k_1)*deltaT*0.5; 
	}
	
	float oc1=PID->Kp * err;
	float oci=PID->Ki * err_int;
	float ocd=PID->Kd * err_dev;
	float oc=oc1+oci+ocd;
	//输出限幅
	if(oc>PID->UpperLimit) oc=PID->UpperLimit;
	if(oc<PID->LowerLimit) oc=PID->LowerLimit;
	
	PID->t_k_1=t_k;
	PID->err_k_1=err;
	PID->err_int_k_1=err_int;
	
	//积分限幅
	if(PID->err_int_k_1>PID->UpperLimit) PID->err_int_k_1=PID->UpperLimit;
	if(PID->err_int_k_1<PID->LowerLimit) PID->err_int_k_1=PID->LowerLimit;
	return oc;
}

//对pid进行复位
void PID_Reset(pid_typedef *PID)
{
	PID->t_k_1=0;
	PID->err_k_1=0.0f;
	PID->err_int_k_1=0.0f;
}
