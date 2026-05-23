#include "avoid.h"
#include "gec_gpio.h"
#include "motor.h"
#include "gec_time.h"

// ===================== 红外避障传感器电平 =====================
#define BLACK   1   // 无障碍物 = 高电平
#define WHITE   0   // 检测到障碍物 = 低电平
// ============================================================================

// ====================== 调速参数 =====================
#define RUN_DELAY        45     // 直行通电时间
#define STOP_DELAY       55     // 停止时间
#define STOP_DELAY_LEFT  1      // 保留参数
#define TURN_RUN_DELAY   500     // 转弯通电时间
#define TURN_STOP_DELAY  10     // 转弯断电时间
// ============================================================================

unsigned char LEFT_IR, RIGHT_IR, MIDDLE_IR;

int avoid_running = 0;

// 传感器初始化
void avoid_init(void)
{
	Gec_GPIO_Init(GPIOB, GPIO_Pin_6,  GPIO_MODE_IN_FLOATING); // 左避障传感器
	Gec_GPIO_Init(GPIOE, GPIO_Pin_5,  GPIO_MODE_IN_FLOATING); // 右避障传感器
	Gec_GPIO_Init(GPIOB, GPIO_Pin_9,  GPIO_MODE_IN_FLOATING); // 中避障传感器
}

void avoid(void)
{
		if(avoid_running) return;
		// 读取三路避障传感器
		LEFT_IR   = Gec_GPIO_Get_Value(GPIOB, GPIO_Pin_6);
		RIGHT_IR  = Gec_GPIO_Get_Value(GPIOE, GPIO_Pin_5);
		MIDDLE_IR = Gec_GPIO_Get_Value(GPIOB, GPIO_Pin_9);
	
		if(LEFT_IR == WHITE && RIGHT_IR == WHITE)
		{
			avoid_running = 1;
			stop();
			mdelay(500);
			move_back();
			mdelay(500);
			stop();
			mdelay(500);
			move_shun();
			mdelay(TURN_RUN_DELAY);
			avoid_running = 0;
		}
		else if(LEFT_IR == WHITE)
		{
			avoid_running = 1;
			stop();
			mdelay(500);
			move_back();
			mdelay(500);
			stop();
			mdelay(500);
			move_shun();
			mdelay(TURN_RUN_DELAY);
			avoid_running = 0;
		}
		else if(RIGHT_IR == WHITE)
		{
			avoid_running = 1;
			stop();
			mdelay(500);
			move_back();
			mdelay(500);
			stop();
			mdelay(500);
			move_ni();
			mdelay(TURN_RUN_DELAY);
			avoid_running = 0;
		}
		else  // 无任何障碍→ 直行
		{
			move_front();

		}
}
