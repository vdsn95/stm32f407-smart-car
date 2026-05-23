#ifndef  __TRACK_H__
#define  __TRACK_H__
//定义“黑色胶带、白色地面”的输出状态值
#define BLACK   1
#define WHITE   0
/*
track_init: 初始化循迹的几个引脚。
引脚要配置成 “输入模式(输入悬空)”
无参数、无返回值。
这个函数，需要在提前其他的 循迹功能的函数 之前，调用一次。
*/
void track_init(void);
/*
track: 自动循迹的函数。
无参数、无返回值
*/
void track(void);
#endif 
