#ifndef _USER_GPIO_H_
#define _USER_GPIO_H_

void shake_det_int(void);
int shake_msg(int msg,int value);
void sw_power_init(void);
void set_io_pull_down_input(u32 gpio);
void set_io_pull_up_input(u32 gpio);


#endif

