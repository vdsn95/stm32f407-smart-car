#include "bt.h"
#include "gec_uart.h"
#include "gec_int.h"
#include "motor.h"
#include "led.h"
#include "beep.h"
#include "track.h"
#include "avoid.h"
//从蓝牙收到的 “命令”
volatile unsigned char bt_cmd = 0x00;
int on_off = BEEP_OFF;

//蓝牙串口的中断函数
//每当MCU通过uart2收到蓝牙发送过来的数据时，
//就会调用这个中断函数
void bt_uart2_isr(void)
{
	if (USART_GetITStatus(USART2, USART_IT_RXNE) == SET)
	{
		bt_cmd = USART_ReceiveData(USART2);
		USART_ClearITPendingBit(USART2, USART_IT_RXNE);
		//bt_init: 蓝牙串口初始化
		//无参数、无返回值.
		//要在使用蓝牙之前调用一次。
	}
}
void bt_init(void)
{
    //初始化 UART2
    Gec_UART_Init(USART2, 9600, USART_Parity_No, 8, USART_StopBits_1);
    //注册串口2 中断函数
    Gec_Int_Register(BSP_INT_ID_USART2, bt_uart2_isr); 
    //使能串口2 中断
    Gec_Int_Enable(BSP_INT_ID_USART2);
}
/*
    bt_ctl:蓝牙控制函数
*/
void bt_ctl(void)
{
    //while(1)
    //{
        if (bt_cmd == '1')
        {
			// 前进
			move_front();
        }
        else if (bt_cmd == '2')
        {   
			// 逆时针
			move_ni();
        }
        else if (bt_cmd == '3')
        {
			// 顺时针
			move_shun();
        }
		else if (bt_cmd == '4')
        {
			// 后退
			move_back();
        }
		else if (bt_cmd == '5')
        {
			//鸣笛
			on_off = BEEP_ON;
			beep_ctl(on_off);
        }
		else if (bt_cmd == '6')
        {
			//停止鸣笛
			on_off = BEEP_OFF;
			beep_ctl(on_off);
        }
		else if (bt_cmd == '9')
        {
			//循迹
            track();
        }
		else if (bt_cmd == '0')
        {
            stop();
        }
    //}
}

