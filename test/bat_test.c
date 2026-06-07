#include "bat_test.h"
#include "app_usart2.h"
#include "app_bat.h"
#include "delay.h"

void bat_Test(void)
{
	App_Usart2_Init();
	APP_BAT_Init();
	
	while(1){
		
		float v=App_Bat_Get();
		My_USART_Printf(USART2,"%.3f\n",v);
		Delay(10);
	}
}
