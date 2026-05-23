#ifndef __KEY_H__
#define __KEY_H__
//按键的编号 
enum KEY_NUM
{
S1,//0
S2,//1
S3,//2
S4//3
};
//按键的状态 
#define DOWN 0
#define UP 1
//每一种按键的读取 
#define S1_STATUS Gec_GPIO_Get_Value(GPIOA,GPIO_Pin_0)
#define S2_STATUS Gec_GPIO_Get_Value(GPIOE,GPIO_Pin_2)
#define S3_STATUS Gec_GPIO_Get_Value(GPIOE,GPIO_Pin_3)
#define S4_STATUS Gec_GPIO_Get_Value(GPIOE,GPIO_Pin_4)

void key_init(void);

#endif 
