#include "pwm_test.h"
#include "app_pwm.h"
#include "delay.h"

void Pwm_Test(void)
{
	App_Pwm_Init();
	App_Pwm_Cmd(1);
	App_Pwm_Set_L(30);
	App_Pwm_Set_R(30);
	Delay(2000);
	
	App_Pwm_Set_L(60);
	App_Pwm_Set_R(60);
	Delay(2000);
	
	App_Pwm_Set_L(90);
	App_Pwm_Set_R(90);
	Delay(2000);

	App_Pwm_Cmd(0);
    while(1){}
		
}
