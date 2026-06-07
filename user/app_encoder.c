#include "app_encoder.h"
#include "delay.h"

static void Encoder_L_Init(void);
static void Encoder_R_Init(void);

static volatile int64_t encoder_l=0;
static volatile int64_t encoder_r=0;
static volatile int8_t direction_l=0;
static volatile int8_t direction_r=0;

static volatile uint64_t t0_L, t1_L=0;
static volatile uint64_t t0_R, t1_R=0;

void App_Encoder_Init(void)
{
	//左编码器初始化
	Encoder_L_Init();
	//右编码器初始化
	Encoder_R_Init();
	
}

//左轮胎转过的角度
float App_Encoder_GetPos_L(void)
{
	return encoder_l/22.0f/(30613.0f/1500.0f)*360.0f;
}
//左轮胎转的角速度
float App_Encoder_GetOmega_L(void)
{
	//处理突然降到零
	__disable_irq();   
    
    uint64_t t0 =t0_L;
	uint64_t t1 =t1_L;
    int8_t direction_cpy=direction_l;
    __enable_irq();
	if(direction_cpy==2 || direction_cpy==-2)
	{
		return 0.0f;
	}
	float T;
	uint64_t now = GetUs();
	if((now-t0)>(t0-t1))
	{
		T=(now-t0)*1.0e-6f;
	}
	else
	{
		T=(t0-t1)*1.0e-6f;
	}
    return direction_cpy/T/22.0f/(30613.0f/1500.0f)*6.283185f;
}

//右轮胎转过的角度
float App_Encoder_GetPos_R(void)
{
	return encoder_r/22.0f/(30613.0f/1500.0f)*360.0f;
}

//右轮胎转的角速度
float App_Encoder_GetOmega_R(void)
{
	//处理突然降到零
	__disable_irq();   
    
    uint64_t t0 =t0_R;
	uint64_t t1 =t1_R;
    int8_t direction_cpy=direction_r;
    __enable_irq();
	if(direction_cpy==2 || direction_cpy==-2)
	{
		return 0.0f;
	}
    float T;
	uint64_t now = GetUs();
	if((now-t0)>(t0-t1))
	{
		T=(now-t0)*1.0e-6f;
	}
	else
	{
		T=(t0-t1)*1.0e-6f;
	}
    return direction_cpy/T/22.0f/(30613.0f/1500.0f)*6.283185f;
}

static void Encoder_L_Init(void)
{
	//初始化gpio
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct={0};
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_14 |GPIO_Pin_15;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_2MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	//初始化exti,nvic,pb14
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinSource14);
	
	EXTI_InitTypeDef EXTI_InitStruct={0};
	EXTI_InitStruct.EXTI_Line=EXTI_Line14;
	EXTI_InitStruct.EXTI_LineCmd=ENABLE;
	EXTI_InitStruct.EXTI_Mode=EXTI_Mode_Interrupt;
	EXTI_InitStruct.EXTI_Trigger=EXTI_Trigger_Rising_Falling;
	EXTI_Init(&EXTI_InitStruct);
	
	NVIC_InitTypeDef NVIC_InitStruct={0};
	NVIC_InitStruct.NVIC_IRQChannel=EXTI15_10_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=0;
	NVIC_Init(&NVIC_InitStruct);
    
}

static void Encoder_R_Init(void)
{
	//重定义
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);
	//初始化gpio
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct={0};
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_4 |GPIO_Pin_3;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_2MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	//初始化EXTI,nvic
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinSource3);
	
	EXTI_InitTypeDef EXTI_InitStruct={0};
	EXTI_InitStruct.EXTI_Line=EXTI_Line3;
	EXTI_InitStruct.EXTI_LineCmd=ENABLE;
	EXTI_InitStruct.EXTI_Mode=EXTI_Mode_Interrupt;
	EXTI_InitStruct.EXTI_Trigger=EXTI_Trigger_Rising_Falling;
	EXTI_Init(&EXTI_InitStruct);
	
	NVIC_InitTypeDef NVIC_InitStruct={0};
	NVIC_InitStruct.NVIC_IRQChannel=EXTI3_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=0;
	NVIC_Init(&NVIC_InitStruct);
}

//中断响应函数
//右
void EXTI3_IRQHandler(void)
{
	EXTI_ClearFlag(EXTI_Line3);
	
	t1_R=t0_R;
	t0_R=GetUs();
	
	uint8_t a=GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_3);
	uint8_t b=GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_4);
	
	if((a==1 && b==0)||(a==0 && b==1))  //正转
	{
		encoder_r ++;
		if(direction_r==-1)
		{
			direction_r=2;
		}
		else{
		direction_r=1;
		}
	}
	else
	{
		encoder_r --;
		if(direction_r==1)
		{
			direction_r=-2;
		}
		else
		{
		direction_r=-1;
	    }
	}		
}

//左
void EXTI15_10_IRQHandler(void)
{
	if(EXTI_GetFlagStatus(EXTI_Line14))
	{
		EXTI_ClearFlag(EXTI_Line14);
		
		t1_L=t0_L;
	    t0_L=GetUs();
		
		uint8_t a=GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_14);
		uint8_t b=GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_15);

		if((a==1 && b==0)||(a==0 && b==1))  //反转
		{
			encoder_l --;
			if(direction_l==1)
			{
				direction_l=-2;
			}
			else
			{
			    direction_l=-1;
			}
		}
		else
		{
			encoder_l ++;
			if(direction_l==-1)
			{
				direction_l=2;
			}
			else
			{
			    direction_l=1;
			}
		}		
	}
}
