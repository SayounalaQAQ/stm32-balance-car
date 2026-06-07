#include "app_bat.h"
#include "delay.h"

static volatile float vbat=0.0f;

static uint32_t lasttime =0;
static uint8_t stage = 0;

static void TIM2_Init(void);
static void ADC1_Init(void);
static void LED_Init(void);
//
//@简介：对电池电压监测模块初始化
//
void APP_BAT_Init(void)
{
	TIM2_Init();
	ADC1_Init();
	LED_Init();
}

void App_Bat_Proc(void)
{
    if(vbat>7.9)//100
	{
		GPIO_WriteBit(GPIOA,GPIO_Pin_4,Bit_SET);
		GPIO_WriteBit(GPIOA,GPIO_Pin_5,Bit_SET);
		GPIO_WriteBit(GPIOA,GPIO_Pin_6,Bit_SET);
	}
	else if(vbat>7.4)//75
	{
		GPIO_WriteBit(GPIOA,GPIO_Pin_4,Bit_SET);
		GPIO_WriteBit(GPIOA,GPIO_Pin_5,Bit_SET);
		GPIO_WriteBit(GPIOA,GPIO_Pin_6,Bit_RESET);
	}
    else if(vbat>7.0)//50
	{
		GPIO_WriteBit(GPIOA,GPIO_Pin_4,Bit_SET);
		GPIO_WriteBit(GPIOA,GPIO_Pin_5,Bit_RESET);
		GPIO_WriteBit(GPIOA,GPIO_Pin_6,Bit_RESET);
	}
	else if(vbat>6.5)//25
	{
		GPIO_WriteBit(GPIOA,GPIO_Pin_4,Bit_RESET);
		GPIO_WriteBit(GPIOA,GPIO_Pin_5,Bit_RESET);
		GPIO_WriteBit(GPIOA,GPIO_Pin_6,Bit_RESET);
	}
	else 
	{
		uint16_t now=GetTick();
		if(now-lasttime>100)
		{
			switch(stage)
			{
				case 0:
				{
					GPIO_WriteBit(GPIOA,GPIO_Pin_4 |GPIO_Pin_5 |GPIO_Pin_6,Bit_SET);
					stage=1;
					break;
				}
				case 1:
				{
				    GPIO_WriteBit(GPIOA,GPIO_Pin_4 |GPIO_Pin_5 |GPIO_Pin_6,Bit_RESET);
					stage=0;
					break;
				}
			}
			lasttime=now;
		}	
	}		
}

static void LED_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct={0};
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_4 | GPIO_Pin_5 |GPIO_Pin_6 ;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_2MHz;
	GPIO_Init(GPIOA,&GPIO_InitStruct);
}

static void TIM2_Init(void)
{
	//1.初始化tim、trgo，10ms
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2 ,ENABLE);
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct={0};
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitStruct.TIM_Period=9999;
	TIM_TimeBaseInitStruct.TIM_Prescaler=71;
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);
	
	TIM_SelectOutputTrigger(TIM2,TIM_TRGOSource_Update);
	TIM_Cmd(TIM2,ENABLE);
}
static void ADC1_Init(void)
{
	//2.对ADC进行初始化
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);
	//将pb0设置为模拟输入 用于电压输入
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStruct={0};
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_0;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AIN;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	//
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1,ENABLE);
	
	//填写参数
	ADC_InitTypeDef ADC_InitStruct={0};
	ADC_InitStruct.ADC_ContinuousConvMode=DISABLE;
	ADC_InitStruct.ADC_DataAlign=ADC_DataAlign_Right;
	ADC_InitStruct.ADC_ExternalTrigConv=ADC_ExternalTrigConv_None;
	ADC_InitStruct.ADC_Mode=ADC_Mode_Independent;
	ADC_InitStruct.ADC_NbrOfChannel=1;
	ADC_InitStruct.ADC_ScanConvMode=DISABLE;
	ADC_Init(ADC1,&ADC_InitStruct);
	
	//注入序列
	ADC_ExternalTrigInjectedConvConfig(ADC1,ADC_ExternalTrigInjecConv_T2_TRGO);
	ADC_ExternalTrigInjectedConvCmd(ADC1,ENABLE);//存疑
	ADC_InjectedChannelConfig(ADC1,ADC_Channel_8,1,ADC_SampleTime_1Cycles5);
	
	//配置jeoc
	ADC_ITConfig(ADC1,ADC_IT_JEOC,ENABLE);
	
	NVIC_InitTypeDef NVIC_InitStruct={0};
	NVIC_InitStruct.NVIC_IRQChannel=ADC1_2_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=2;
	NVIC_Init(&NVIC_InitStruct);
	
	ADC_Cmd(ADC1,ENABLE);
}

float App_Bat_Get(void)
{
	return vbat;
}

//配置中断函数
void ADC1_2_IRQHandler(void)
{
	if(ADC_GetFlagStatus(ADC1,ADC_FLAG_JEOC)==SET)
	{
		ADC_ClearFlag(ADC1,ADC_FLAG_JEOC);
		uint16_t jdr1=ADC_GetInjectedConversionValue(ADC1,ADC_InjectedChannel_1);
		vbat = jdr1/4095.0f*8.4f;
	}
		
}
