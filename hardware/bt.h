#ifndef __BT_H__
#define __BT_H__
/*
bt_init: 蓝牙串口初始化
无参数、无返回值.
要在使用蓝牙之前调用一次。
*/

extern volatile unsigned char bt_cmd ;

void bt_init(void);
/*
bt_ctl:蓝牙控制函数
*/
void bt_ctl(void);


#endif 
