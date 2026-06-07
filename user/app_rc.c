#include "app_rc.h"
#include <string.h>
#include <stdio.h>
#include "app_control.h"

#define BUFFER_MAX  64

static char intbuffer[BUFFER_MAX]={0};
static char transbuffer[BUFFER_MAX]={0};
static char procbuffer[BUFFER_MAX]={0};
static uint8_t ReceiveFlag=0;
static uint32_t intbuffercursor=0;

//初始化遥控器部分
void App_RC_Init(void)
{
	//1.初始化gpio pb10 tx pb11 rx
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	GPIO_InitTypeDef GPIO_InitStruct={0};
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_10;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_2MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_InitStruct.GPIO_Pin=GPIO_Pin_11;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_2MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	//2.初始化usart3
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);
	USART_InitTypeDef USART_InitStruct={0};
	USART_InitStruct.USART_BaudRate=9600;
	USART_InitStruct.USART_HardwareFlowControl=USART_HardwareFlowControl_None;
	USART_InitStruct.USART_Mode=USART_Mode_Rx | USART_Mode_Tx;
	USART_InitStruct.USART_Parity=USART_Parity_No;
	USART_InitStruct.USART_StopBits=USART_StopBits_1;
	USART_InitStruct.USART_WordLength=USART_WordLength_8b;
	USART_Init(USART3,&USART_InitStruct);
	//3.开启nvic
	USART_ITConfig(USART3,USART_IT_RXNE,ENABLE);
	NVIC_InitTypeDef NVIC_InitStruct={0};
	NVIC_InitStruct.NVIC_IRQChannel=USART3_IRQn;
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=0;
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=0;
	NVIC_Init(&NVIC_InitStruct);
	
	USART_Cmd(USART3,ENABLE);
}

//遥控器进程函数
void App_RC_Proc(void)
{
	if(ReceiveFlag)
	{
		strcpy(procbuffer,transbuffer);
		ReceiveFlag=0;
		//解析发送的数组
		if(strncasecmp(procbuffer,"move ",5)==0)
		{
			int turnspeed,runspeed;
			if(sscanf(procbuffer,"move %d %d",&turnspeed,&runspeed)==2)
			{
				App_Control_SetRunSpeed(-runspeed*0.01f*0.5f);
				App_Control_SetTurnSpeed(-turnspeed*0.01f*15.0f);
			}
		}
		else
		{
			App_Control_SetRunSpeed(0.0f);
			App_Control_SetTurnSpeed(0.0f);
		}
	}

}

//usart3中断函数
void USART3_IRQHandler(void)
{
	if(USART_GetFlagStatus(USART3,USART_FLAG_RXNE)==SET)
	{
		USART_ClearFlag(USART3,USART_FLAG_RXNE);
		uint8_t data=USART_ReceiveData(USART3);
		if(data!='\n')
		{
		    intbuffer[intbuffercursor++]=data;
		}
		else
		{
			intbuffer[intbuffercursor]='\0';
			ReceiveFlag=1;
			intbuffercursor=0;
			strcpy(transbuffer,intbuffer);
		}
	}
	
}
