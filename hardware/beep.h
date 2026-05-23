#ifndef  __BEEP_H__ 
#define  __BEEP_H__ 
//控制BEEP的命令 
#define BEEP_ON  1
#define BEEP_OFF 0 
//函数的声明
void beep_init(void);
void beep_ctl(int on_off);
#endif 
