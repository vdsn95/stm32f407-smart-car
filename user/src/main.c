#include "beep.h"
#include "key.h"
#include "led.h"
#include "motor.h"
#include "track.h"
#include "avoid.h"
#include "bt.h"
#include "gec_time.h"
#include "gec_gpio.h"


int main()
{
    
    Gec_Lib_Init();
	
    //°´¼ü³õÊ¼»¯ 
    key_init();
    led_init();
    beep_init();
	motor_init();
	track_init();
	avoid_init();
	bt_init();
	
	int on_off = BEEP_OFF;
	int led_on_off = LED_OFF;
	
     while(1)
    {
        bt_ctl();
	}
}
