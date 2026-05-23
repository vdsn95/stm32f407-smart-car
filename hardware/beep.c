#include "beep.h"
#include "gec_gpio.h"
void beep_init(void)
{
//1.把PF8引脚配置成推挽输出模式 
//2.BEEP设置成默认状态  --> 不响
	
	Gec_GPIO_Init(GPIOF, GPIO_Pin_8, GPIO_MODE_OUT_PP);
	
	Gec_GPIO_Set_Value(GPIOF, GPIO_Pin_8, 0);
	
}

void beep_ctl(int on_off)
{
	if(on_off == BEEP_ON)
	{
		Gec_GPIO_Set_Value(GPIOF, GPIO_Pin_8, 1);
	}
	else
	{
		Gec_GPIO_Set_Value(GPIOF, GPIO_Pin_8, 0);
	}
	
}