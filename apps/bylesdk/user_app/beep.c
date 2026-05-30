#include "cpu.h"
#include "gpio.h"
#include "common/app_common.h"
#include "app_config.h"
#include "timer.h"

#include "byle_include.h"



#ifdef BEEP_IO
#include "beep.h"

static u16 deep_timer_hd = 0;
static int8_t deep_times = 0;
static uint8_t deep_flag = 0;
#ifndef BEEP_PWM
#define BEEP_PWM    1000
#endif
void deep_timer_stop()
{

    if (deep_timer_hd)
    {
        sys_s_hi_timer_del(deep_timer_hd);
        deep_timer_hd = 0;
        // printf("deep_timer  stop...!!");
    }
}

static void sw_pwm_timer_loop(void)
{
    static int deep_cnt = 0;
    static int times = 0;
    deep_cnt++;
    if (deep_flag)
    {

              if (deep_cnt % 2 == 1)
              {
                  gpio_write(BEEP_IO,1);
              }
              else
              {
                  gpio_write(BEEP_IO,0);
              }
    }

    if (deep_cnt > 100)
    {
        deep_cnt = 0;
	gpio_write(BEEP_IO,0);

        if (times++ % 2 == 0)
        {
            deep_flag = 0;
            deep_times--;

        }
        else
        {
            deep_flag = 1;
        }

        if (deep_times > 0)
        {
        }
        else
        {
            times = 0;
            deep_timer_stop();
        }
        printf("===>%d\t\n", deep_times);
    }
}

#if BEEP_IO_PWM_CHANNLE_EN

#ifndef BEEP_OUTPUT_CHANNEL
#define BEEP_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_0    
#endif
#ifndef BEEP_IO_USER_TIMER
#define BEEP_IO_USER_TIMER   BL_TIMER4    
#endif

u8 beep_output_chanel=BEEP_OUTPUT_CHANNEL;
BL_TIMER_TypeDef *beep_pwm_chanel=BEEP_IO_USER_TIMER;

void set_beep_pwm(u8 duty)
{
 if(beep_pwm_chanel!=NULL)
user_set_pwm_duty(beep_pwm_chanel,duty);
}

static void deep_timer_loop(void)
{
	
       if(deep_times==0)
       {
       sys_hi_timer_del(deep_timer_hd);
       deep_timer_hd=0;
       set_beep_pwm(0);
       printf(">deep!!!!!!!  end\r\n");
       }
       else  if(deep_flag==1)
       {
       deep_flag=0;
       set_beep_pwm(0);
       }
       else
       {
       
       deep_flag=1;
       set_beep_pwm(128);
       
       deep_times--;
       }
          
	  printf(">deep%d	\r\n",deep_times);
	  
}


void deep_timer_start(u8 cnt)
{
static u8 pwm_is_int=0;

if(pwm_is_int==0)
    {
    pwm_is_int=1;
    beep_pwm_chanel=get_pwm_channle_from_io(BEEP_IO);
      if(beep_pwm_chanel==NULL)
    	{
    	  beep_pwm_chanel=get_idle_timer(NULL,NULL);
    	}
       else
     	beep_output_chanel=0;
     
       if(beep_pwm_chanel!=NULL)
        user_pwm_init(BEEP_IO,beep_pwm_chanel,beep_output_chanel,BEEP_PWM);
        printf("is_pwm_int nul=%d \n",beep_pwm_chanel);
    
    }

    set_beep_pwm(128);
    printf("uni_user_io_pwm_set=%d \n",128);
    deep_times = cnt;
	if(deep_timer_hd)
     sys_s_hi_timer_del(deep_timer_hd);
	if(beep_pwm_chanel!=NULL)
    deep_timer_hd = sys_s_hi_timer_add(NULL, deep_timer_loop, 200);
	else
	deep_timer_hd = sys_s_hi_timer_add(NULL, sw_pwm_timer_loop, 1000/BEEP_PWM);
	deep_flag = 1;
	deep_times--;
       printf("================================>deep=%d\r\n",deep_times);

}

#else







void deep_timer_start(u8 cnt)
{
    deep_times = cnt;
    deep_flag = 1;
    deep_timer_stop();
	gpio_write(BEEP_IO,1);
    deep_timer_hd = sys_s_hi_timer_add(NULL, sw_pwm_timer_loop, 1000/BEEP_PWM);
    printf("================================>deep!!!!!!!\r\n");

}
#endif

#endif

