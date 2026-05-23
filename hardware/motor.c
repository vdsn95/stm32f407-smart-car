#include "motor.h"
#include "gec_gpio.h"
#include "gec_time.h"

// 配置成 输出推挽，默认都输出0
void motor_init(void)
{
    Gec_GPIO_Init(LA_PORT, LA_PIN, GPIO_MODE_OUT_PP);
    Gec_GPIO_Init(LB_PORT, LB_PIN, GPIO_MODE_OUT_PP);
    Gec_GPIO_Init(RA_PORT, RA_PIN, GPIO_MODE_OUT_PP);
    Gec_GPIO_Init(RB_PORT, RB_PIN, GPIO_MODE_OUT_PP);

    Gec_GPIO_Set_Value(LA_PORT, LA_PIN, 0);
    Gec_GPIO_Set_Value(LB_PORT, LB_PIN, 0);
    Gec_GPIO_Set_Value(RA_PORT, RA_PIN, 0);
    Gec_GPIO_Set_Value(RB_PORT, RB_PIN, 0);
}

//左正
void set_LB(int value)
{
    Gec_GPIO_Set_Value(LB_PORT, LB_PIN, value);
}
//左反
void set_LA(int value)
{
    Gec_GPIO_Set_Value(LA_PORT, LA_PIN, value);
}
//右正
void set_RB(int value)
{
    Gec_GPIO_Set_Value(RB_PORT, RB_PIN, value);
}
//右反
void set_RA(int value)
{
    Gec_GPIO_Set_Value(RA_PORT, RA_PIN, value);
}

// 停止
void stop(void)
{
    set_LA(0); set_LB(0);
    set_RA(0); set_RB(0);
}

// 前进
void move_front(void)
{
        set_LA(1); set_LB(0);
        set_RA(1); set_RB(0);
}

// 后退
void move_back(void)
{
        set_LA(0); set_LB(1);
        set_RA(0); set_RB(1);
}

// 左转
void move_left(void)
{
        set_LA(0); set_LB(0);
        set_RA(1); set_RB(0);
}

// 右转
void move_right(void)
{
        set_LA(1); set_LB(0);
        set_RA(0); set_RB(0);
}

// 顺时针
void move_shun(void)
{
        set_LA(1); set_LB(0);
        set_RA(0); set_RB(1);
}

// 逆时针
void move_ni(void)
{
        set_LA(0); set_LB(1);
        set_RA(1); set_RB(0);
}
