#include "track.h"
#include "gec_gpio.h"
#include "motor.h"
#include "gec_time.h"
#include "bt.h"
#include "led.h"

// ====================== 纯mdelay调速参数 ======================
// 电机【通电转】的时间（单位ms）→ 越小越慢
#define FAST_RUN_DELAY  45
#define SLOW_RUN_DELAY  20
// 电机【断电停】的时间（单位ms）→ 越大越慢
#define FAST_STOP_DELAY 55
#define SLOW_STOP_DELAY 80
// 左电机【断电停】的时间（单位ms）→ 越大越慢
#define STOP_DELAY_LEFT 5
// ==========================================================================

// 新增：转弯专用参数（只控制左转/右转速度）
#define TURN_RUN_DELAY  45   // 转弯通电时间（越大越快）
#define TURN_STOP_DELAY 10   // 转弯断电时间（越小越快）
// ==========================================================================

// 初始化循迹传感器引脚
void track_init(void)
{
	Gec_GPIO_Init(GPIOB, GPIO_Pin_6,  GPIO_MODE_IN_FLOATING); // 左 L
	Gec_GPIO_Init(GPIOE, GPIO_Pin_5,  GPIO_MODE_IN_FLOATING); // 右 R
	Gec_GPIO_Init(GPIOB, GPIO_Pin_9,  GPIO_MODE_IN_FLOATING); // 中 C
}

// 自动循迹
void track(void)
{
	unsigned char LEFT_IR, RIGHT_IR, MIDDLE_IR;
	unsigned char OUTflag = 1;
	
	while (1)
	{
	// ===================== 蓝牙退出循迹 =====================
		if(bt_cmd == '0')
		{
			stop();          // 立即停车
			bt_cmd = 0x00;   // 清空指令
			led_ctl(LED_D1, LED_OFF);
			led_ctl(LED_D2, LED_OFF);
			led_ctl(LED_D3, LED_OFF);
			led_ctl(LED_D4, LED_OFF);
			break;           // 退出循迹循环，回到蓝牙控制
		}
		
		led_ctl(LED_D1, LED_ON);
	    led_ctl(LED_D2, LED_ON);
		led_ctl(LED_D3, LED_ON);
		led_ctl(LED_D4, LED_ON);
		
		// 读取三路传感器状态
		LEFT_IR = Gec_GPIO_Get_Value(GPIOB, GPIO_Pin_6);
		RIGHT_IR = Gec_GPIO_Get_Value(GPIOE, GPIO_Pin_5);
		MIDDLE_IR = Gec_GPIO_Get_Value(GPIOB, GPIO_Pin_9);
		
        // 左右均未压线
        if (LEFT_IR == WHITE && RIGHT_IR == WHITE)
        {
            if (MIDDLE_IR == BLACK)
            {
                OUTflag = 1;
                move_front();
				mdelay(FAST_RUN_DELAY);  // 转一会
				stop();
				mdelay(FAST_STOP_DELAY); // 停一会
            }
            if (MIDDLE_IR == WHITE)
            {
                OUTflag = 0;
                move_front();
				mdelay(SLOW_RUN_DELAY);  // 转一会
				
				//set_LA(0);
				//mdelay(STOP_DELAY_LEFT);
				
				stop();
				mdelay(SLOW_STOP_DELAY); // 停一会
            }
        }
        // 左探头压线
        else if (LEFT_IR == BLACK && RIGHT_IR == WHITE)
        {
            while (OUTflag == 0)
            {
                move_ni();
				//mdelay(TURN_RUN_DELAY);
                stop();
				mdelay(TURN_STOP_DELAY);
                if (MIDDLE_IR == BLACK)
                {
                    OUTflag = 1;
                    break;
                }
            }
            if (OUTflag == 1)
            {
                move_ni();
				mdelay(TURN_RUN_DELAY);
                stop();
				mdelay(TURN_STOP_DELAY);
            }
        }
        // 右探头压线
        else if (LEFT_IR == WHITE && RIGHT_IR == BLACK)
        {
            while (OUTflag == 0)
            {
                move_shun();
			    //mdelay(TURN_RUN_DELAY);
                stop();
				mdelay(TURN_STOP_DELAY);
                if (MIDDLE_IR == BLACK)
                {
                    OUTflag = 1;
                    break;
                }
            }
            if (OUTflag == 1)
            {
                move_shun();
				mdelay(TURN_RUN_DELAY);
                stop();
				mdelay(TURN_STOP_DELAY);
            }
        }
        // 左右都压线，停止
        else if (LEFT_IR == BLACK && RIGHT_IR == BLACK)
        {
            stop();
        }
	}
}
