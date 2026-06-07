#include "app_button.h"
#include "button.h"
#include "app_pwm.h"
#include "app_motor.h"
#include "app_control.h"

static Button_TypeDef USER_KEY;
static void OnUserKey_Clicked(uint8_t clicks);

void App_Button_Init(void)
{
	Button_InitTypeDef Button_InitStruct;
	Button_InitStruct.GPIOx=GPIOA;
	Button_InitStruct.GPIO_Pin=GPIO_Pin_11;
	
	My_Button_Init(&USER_KEY,&Button_InitStruct);
	My_Button_SetClickCb(&USER_KEY,OnUserKey_Clicked);
}

void App_Button_Proc(void)
{
	My_Button_Proc(&USER_KEY);
}

static uint8_t Pwm_On=0;  //保存电机状态

//回调函数
static void OnUserKey_Clicked(uint8_t clicks)
{
	if(clicks==1)
	{
		App_Control_Reset();
		if(Pwm_On==0)
		{
			Pwm_On=1;
		}
		else
		{
			Pwm_On=0;
		}
		App_Motor_Cmd(Pwm_On);
	}
}
