#include "app_pwm.h"

static void STBY_Pin_Init(void);
static void Motor_L_Init(void);
static void Motor_R_Init(void);


//初始化pwm，用于电机调速
void App_Pwm_Init(void)
{
    STBY_Pin_Init();
	Motor_L_Init();
	Motor_R_Init();
}

//初始化STBY引脚
void STBY_Pin_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStruct={0};
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_1;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_2MHz;
	
	GPIO_Init(GPIOA,&GPIO_InitStruct);
}

//控制tb6612进入休眠或运行
void App_Pwm_Cmd(uint8_t on)
{
	if(on==1)
	{
		GPIO_WriteBit(GPIOA,GPIO_Pin_1,Bit_SET);
	}
	else
	{
		GPIO_WriteBit(GPIOA,GPIO_Pin_1,Bit_RESET);
	}
}

#include "math.h"

//用于调节占空比和转向
//Duty  -100.0 ~ +100.0
void App_Pwm_Set_L(float Duty)
{
	float sign; //符号，代表正负
	if(Duty<=0) sign=-1;
	else sign=1;
	//控制转向
	if(sign>0)
	{
		GPIO_WriteBit(GPIOA,GPIO_Pin_9,Bit_RESET);
		GPIO_WriteBit(GPIOA,GPIO_Pin_10,Bit_SET);
	}
	else
	{
		GPIO_WriteBit(GPIOA,GPIO_Pin_9,Bit_SET);
		GPIO_WriteBit(GPIOA,GPIO_Pin_10,Bit_RESET);
	}
	Duty=fabsf(Duty);
	
	//控制转速，即crr
	uint16_t crr=Duty/100.0f*999;
	TIM_SetCompare1(TIM1,crr);
}
void App_Pwm_Set_R(float Duty)
{
	float sign; //符号，代表正负
	if(Duty<=0) sign=-1;
	else sign=1;
	//控制转向
	if(sign<0)
	{
		GPIO_WriteBit(GPIOB,GPIO_Pin_5,Bit_RESET);
		GPIO_WriteBit(GPIOB,GPIO_Pin_7,Bit_SET);
	}
	else
	{
		GPIO_WriteBit(GPIOB,GPIO_Pin_5,Bit_SET);
		GPIO_WriteBit(GPIOB,GPIO_Pin_7,Bit_RESET);
	}
	Duty=fabsf(Duty);
	
	//控制转速，即crr
	uint16_t crr=Duty/100.0f*999;
	TIM_SetCompare1(TIM4,crr);
}

void Motor_L_Init(void)
{
	//pa9 pa10
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct={0};
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_9 | GPIO_Pin_10;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_2MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	//pa8
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_8;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_2MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	//初始化TIM
	//时基单元初始化
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct={0};
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitStruct.TIM_Period=999;
	TIM_TimeBaseInitStruct.TIM_Prescaler=0;
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM1,&TIM_TimeBaseInitStruct);
	
	//配置oc1
	TIM_OCInitTypeDef TIM_OCInitStruct={0};
	TIM_OCInitStruct.TIM_OCMode=TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_OCPolarity=TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState=TIM_OutputState_Enable;
	TIM_OCInitStruct.TIM_Pulse=0;
	TIM_OC1Init(TIM1,&TIM_OCInitStruct);
	
	TIM_CtrlPWMOutputs(TIM1,ENABLE);
	//开启总开关
	TIM_Cmd(TIM1,ENABLE);
}

void Motor_R_Init(void)
{
	//pa5 pa7
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct={0};
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_7 | GPIO_Pin_5;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_2MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	//pa6
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_6;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_2MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	//初始化TIM
	//时基单元初始化
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct={0};
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitStruct.TIM_Period=999;
	TIM_TimeBaseInitStruct.TIM_Prescaler=0;
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM4,&TIM_TimeBaseInitStruct);
	
	//配置oc1
	TIM_OCInitTypeDef TIM_OCInitStruct={0};
	TIM_OCInitStruct.TIM_OCMode=TIM_OCMode_PWM1;
	TIM_OCInitStruct.TIM_OCPolarity=TIM_OCPolarity_High;
	TIM_OCInitStruct.TIM_OutputState=TIM_OutputState_Enable;
	TIM_OCInitStruct.TIM_Pulse=0;
	TIM_OC1Init(TIM4,&TIM_OCInitStruct);
	
//	TIM_CtrlPWMOutputs(TIM4,ENABLE);
	//开启总开关
	TIM_Cmd(TIM4,ENABLE);
}
	
