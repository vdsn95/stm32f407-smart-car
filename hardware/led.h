

#ifndef  __LED_H__
#define  __LED_H__


//定义灯的编号
#define LED_D1   1   //D1这个灯的编号
#define LED_D2   2
#define LED_D3   3
#define LED_D4   4


//定义控制灯的命令
#define LED_ON   1  //开灯
#define LED_OFF  0  //关灯

/*
    led_init: 初始化四个LED灯的引脚
        把这四个引脚初始化(配置成 输出推挽模式)
    无参数、无返回值      
        
*/
void led_init(void);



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
void led_ctl(int led_num, int on_off);
#endif 
