#include "led.h"
#include "gec_gpio.h"

/*
    led_init: 初始化四个LED灯的引脚
        把这四个引脚初始化(配置成 输出推挽模式)
    无参数、无返回值

*/
void led_init(void)
{

    //把 PF9 配置成 输出推挽的模式
    //LED D1 --- PF9
    //LED D2 --- PF10
    //LED D3 --- PE13
    //LED D4 --- PE14
    Gec_GPIO_Init(GPIOF, GPIO_Pin_9, GPIO_MODE_OUT_PP);
	Gec_GPIO_Init(GPIOF, GPIO_Pin_10, GPIO_MODE_OUT_PP);
	Gec_GPIO_Init(GPIOE, GPIO_Pin_13, GPIO_MODE_OUT_PP);
	Gec_GPIO_Init(GPIOE, GPIO_Pin_14, GPIO_MODE_OUT_PP);
    //...

    //默认让这四个引脚输出一个1(LED off)
    Gec_GPIO_Set_Value(GPIOF, GPIO_Pin_9, 1);
	Gec_GPIO_Set_Value(GPIOF, GPIO_Pin_10, 1);
	Gec_GPIO_Set_Value(GPIOE, GPIO_Pin_13, 1);
	Gec_GPIO_Set_Value(GPIOE, GPIO_Pin_14, 1);
    //...
}

/*
    led_ctl:灯控函数。控制某个灯的开或关
    @led_num: 灯的编号，表示您要控制哪个灯。
                LED_D1
                LED_D2
                LED_D3
                LED_D4
    @on_off: 灯的控制命令，表示您想要开灯还是关灯
                LED_ON  开灯
                LED_OFF 关灯


    */
void led_ctl(int led_num, int on_off)
{
    if (led_num == LED_D1)
    {
        if (on_off == LED_ON)
        {
            //这哥们想要开D1这个灯
            Gec_GPIO_Set_Value(GPIOF, GPIO_Pin_9, 0);
        }
        else 
        {
            //这哥们想要关D1这个灯
            Gec_GPIO_Set_Value(GPIOF, GPIO_Pin_9, 1);
        }
    }
		
		 if (led_num == LED_D2)
    {
        if (on_off == LED_ON)
        {
            //这哥们想要开D1这个灯
            Gec_GPIO_Set_Value(GPIOF, GPIO_Pin_10, 0);
        }
        else 
        {
            //这哥们想要关D1这个灯
            Gec_GPIO_Set_Value(GPIOF, GPIO_Pin_10, 1);
        }
    }
		
		 if (led_num == LED_D3)
    {
        if (on_off == LED_ON)
        {
            //这哥们想要开D1这个灯
            Gec_GPIO_Set_Value(GPIOE, GPIO_Pin_13, 0);
        }
        else 
        {
            //这哥们想要关D1这个灯
            Gec_GPIO_Set_Value(GPIOE, GPIO_Pin_13, 1);
        }
    }
		
		 if (led_num == LED_D4)
    {
        if (on_off == LED_ON)
        {
            //这哥们想要开D1这个灯
            Gec_GPIO_Set_Value(GPIOE, GPIO_Pin_14, 0);
        }
        else 
        {
            //这哥们想要关D1这个灯
            Gec_GPIO_Set_Value(GPIOE, GPIO_Pin_14, 1);
        }
    }
    //...

}