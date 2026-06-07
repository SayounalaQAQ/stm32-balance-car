#include "ENCODER_test.h"
#include "app_usart2.h"
#include "delay.h"
#include "app_encoder.h"

void encoder_Test(void)
{
	App_Encoder_Init();
	App_Usart2_Init();
    while(1)
    {
		float Pos_l=App_Encoder_GetPos_L();
		float Pos_r=App_Encoder_GetPos_R();
		My_USART_Printf(USART2,"%f,%f\n",Pos_l,Pos_r);
		Delay(50);
	}    
}



//M法测速测试
void encoder_M_Test(void)
{
	App_Encoder_Init();
	App_Usart2_Init();
	float last_pos_l=0.0;
    float last_pos_r=0.0;
	while(1)
	{
		Delay(1);
		float encoder_l=App_Encoder_GetPos_L();
		float encoder_r=App_Encoder_GetPos_R();

		float p_L =encoder_l-last_pos_l;
		float p_R =encoder_r-last_pos_r;
		
		float V_L =p_L/0.001;
		float V_R =p_R/0.001;

		My_USART_Printf(USART2,"%f,%f\n",V_L,V_R);

		last_pos_l=encoder_l;
		last_pos_r=encoder_r;
	}
}

//T法测速测试
void encoder_T_Test(void)
{
	App_Encoder_Init();
	App_Usart2_Init();
	while(1)
	{
		Delay(1);
		float omiga_L = App_Encoder_GetOmega_L();
		float omiga_R = App_Encoder_GetOmega_R();
		My_USART_Printf(USART2,"%f,%f\n",omiga_L,omiga_R);
	}
}
