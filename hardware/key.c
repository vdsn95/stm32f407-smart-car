#include "key.h"
#include "gec_gpio.h"

void key_init(void)
{
	/*
		初始化4个key端口为上拉输入(PA0,PE2,PE3 PE4)
	*/

	Gec_GPIO_Init(GPIOA, GPIO_Pin_0, GPIO_MODE_IN_PULLUP);
	Gec_GPIO_Init(GPIOE, GPIO_Pin_2, GPIO_MODE_IN_PULLUP);
	Gec_GPIO_Init(GPIOE, GPIO_Pin_3, GPIO_MODE_IN_PULLUP);
	Gec_GPIO_Init(GPIOE, GPIO_Pin_4, GPIO_MODE_IN_PULLUP);


}

