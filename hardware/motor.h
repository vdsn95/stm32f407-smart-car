#ifndef __MOTOR_H__
#define __MOTOR_H__

#define LA_PORT GPIOC
#define LA_PIN  GPIO_Pin_6   // camera8 → 左电机A
#define LB_PORT GPIOC
#define LB_PIN  GPIO_Pin_7  // camera9 → 左电机B
#define RA_PORT GPIOC
#define RA_PIN  GPIO_Pin_8  // camera10 → 右电机A
#define RB_PORT GPIOC
#define RB_PIN  GPIO_Pin_9  // camera11 → 右电机B


void motor_init(void);

void move_front(void);
void move_back(void);
void stop(void);

void move_left(void);		// 左拐（左轮停，右轮转）
void move_right(void);		// 右拐（右轮停，左轮转）
void move_shun(void);		// 顺时针转（左前，右后）
void move_ni(void);			// 逆时针（左后，右前）

#endif 
