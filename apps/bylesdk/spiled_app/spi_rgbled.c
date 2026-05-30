#include "gpio.h"
#include "string.h"
#include "uart.h"
#include "asm/spi.h"
#include "ui/ui_api.h"

#include "timer.h"

#include "syscfg_id.h"
#include "user_cfg_id.h"
#include "btstack/avctp_user.h"
#include "app_task.h"
#include "ui/ui_common.h"
#include "ui/led7/led7_driver.h"

#include "byle_include.h"

#ifdef USE_SPI_DRIVE_RGBLED
#include "byle_include.h"


//SPI_HANDLE *spi_led_hdl;
RGBLED_HANDLE rgb_led;
PIXELLED_HANDLE spi_pixel;
u8  user_display_mode=13;
u8 user_display_sensitivity=SPI_FADEMODE_SPEED_DEFAULT;

RGBLED_HANDLE process_buf;
RGBLED_HANDLE cache_buf;
u8 spileds_onoff_map[RGBLED_LED_NUM]={0};

u8 spiled_powercnt=REMEMBER_MUSICLED_POWERON_STATUS_TIME;
u8       spionoffcnt=0;
u8       temp_bright=0;

u8 spiled_bright_fadeflag=0;

u8 spiled_wy_data[2]={0};

#if (LED_ONEWIRE_CHIP_TYPE==LEDS_CC16703)
	#define DATA_ONE_DUTY 3     //900ns
	#define DATA_ZERO_DUTY 1    //300 ns
	#define FREQUENCY_DIV_NU 9
#elif (LED_ONEWIRE_CHIP_TYPE==LEDS_WS2811)
	#define DATA_ONE_DUTY 5
	#define DATA_ZERO_DUTY 2
	#define FREQUENCY_DIV_NU 5	//200
	//#define FREQUENCY_DIV_NU 6  //240

#elif (LED_ONEWIRE_CHIP_TYPE==LEDS_SK6812)
	#define DATA_ONE_DUTY 1
	#define DATA_ZERO_DUTY 3
	#define FREQUENCY_DIV_NU 9	//200
	//#define FREQUENCY_DIV_NU 6  //240
#else
	#define DATA_ONE_DUTY 3
	#define DATA_ZERO_DUTY 1
	#define FREQUENCY_DIV_NU 8   //280-320 ns  // 280ns
//	#define FREQUENCY_DIV_NU 9	 //320-360 ns  // 320ns
//	#define FREQUENCY_DIV_NU 10	 //360-400 ns

#endif



RGBLED_CFG my_led  ={
    .io_pin =RGB_LED_PC5_CTRL,
    .high_duty= DATA_ONE_DUTY,
    .low_duty= DATA_ZERO_DUTY,
    .opposition = 0,
    .dma_en= 1,
    .frequency_div= FREQUENCY_DIV_NU,   //  fre = 32M/(n+1)
};

RGBLED_CFG *spi_led;

//SPECIFY_MODE_VAR  spispecify_table[SPECIFY_MODE_NUM]={0};
_SPI_LED_CONTROL_ spiLedControl;


#define MAX_BRIGHT        255
#define DEFAULT_SPEED	  40

#define MAX_SPEED		  105
#define RESETTIME         5


u8 get_whether_speedrhythm(void)
{
	u8 ret=0;

	if(spiLedControl.speed_rhythm_onoff)
		ret =1;

	return ret ;
}

void set_speed_rhythm_flag(u8 status)
{
	spiLedControl.speed_rhythm_onoff=status;
}
void clear_speed_rhythm_flag(void)
{
	spiLedControl.speed_rhythm_onoff=0;
}


static void pwmled_temp_view_loop();
static void pwmled_temp_mode_set(spiled_pwm_tempmode mode);
static void pwmled_coolwarm_set(u8 *data);
static void pwmled_coolwarm_bright_set(u8 *data);

#ifndef WY_BOTH_LIGHTNESS
#define  WY_BOTH_LIGHTNESS	   255
#endif
void sled_close(u32 user_hw_port)
{
	gpio_set_die(user_hw_port,0);
	gpio_set_direction(user_hw_port,0);

   if(user_hw_port==S_PWM_LED_W)
   	{
   	#if(S_PWM_W_HIGH_ON)
	gpio_write(user_hw_port,0);
	#else
	gpio_write(user_hw_port,1);
	#endif
   	}
   else
 	{
     #if(S_PWM_Y_HIGH_ON)
     gpio_write(user_hw_port,0);
     #else
     gpio_write(user_hw_port,1);
     #endif

 	}



}

#ifdef ENABLE_WY_PWM_WHEN_SPISYS
#ifdef	S_PWM_LED_W
u8 sled_w_output_chanel=SLEDW_PWM_OUTPUT_CHANNEL;
#ifdef SLEDW_PWM_TIMER
BL_TIMER_TypeDef *sled_w_pwm_chanel=SLEDW_PWM_TIMER;
#else
BL_TIMER_TypeDef *sled_w_pwm_chanel=NULL;
#endif
#endif
#ifdef	S_PWM_LED_Y
u8 sled_y_output_chanel=SLEDY_PWM_OUTPUT_CHANNEL;
#ifdef SLEDY_PWM_TIMER
BL_TIMER_TypeDef *sled_y_pwm_chanel=SLEDY_PWM_TIMER;
#else
BL_TIMER_TypeDef *sled_y_pwm_chanel=NULL;
#endif
#endif

void sled_pwm_chanle_auto_cfg(void)
{
#ifdef	S_PWM_LED_W
 if(sled_w_pwm_chanel==NULL)
	 	{
	     sled_w_pwm_chanel=get_pwm_channle_from_io(S_PWM_LED_W);
	    if(sled_w_pwm_chanel==NULL)
		 {
		   sled_w_pwm_chanel=get_idle_timer(NULL,NULL);
		 }
		else
		 sled_w_output_chanel=0;
	 	}
#endif
#ifdef	S_PWM_LED_Y
if(sled_y_pwm_chanel==NULL)
{
sled_y_pwm_chanel=get_pwm_channle_from_io(S_PWM_LED_Y);
  if(sled_y_pwm_chanel==NULL)
	{
	  sled_y_pwm_chanel=get_idle_timer(sled_w_pwm_chanel,NULL);
	}
   else
	sled_y_output_chanel=0;
}
#endif

}



void sled_w_init(void)
{

#ifdef	S_PWM_LED_W
	if(sled_w_pwm_chanel!=NULL)
    user_pwm_init(S_PWM_LED_W,sled_w_pwm_chanel,sled_w_output_chanel,SLED_W_PWM_FRE);
#endif

}

void sled_y_init(void)
{
#ifdef  S_PWM_LED_Y
 if(sled_y_pwm_chanel!=NULL)
    user_pwm_init(S_PWM_LED_Y,sled_y_pwm_chanel,sled_y_output_chanel,SLED_Y_PWM_FRE);
#endif
}


u8 Wpwm_need_init=0;

void sled_w_pwm(u8 duty)
{
u8 duty_temp=duty;
 #ifdef  W_PWM_LOW_ON
 duty_temp=255-duty;
 #endif


 #ifdef  S_PWM_LED_W


       #if defined(W_DISABLE_ADJ)

	   if(duty)
	   user_set_pwm_duty(sled_w_pwm_chanel,0);
          else
	  user_set_pwm_duty(sled_w_pwm_chanel,255);

 	#elif defined(DISABLE_CLOSE_GPIO_WHEN_PWM_0)
		user_set_pwm_duty(sled_w_pwm_chanel,duty_temp);
	#else
		if(duty)
		{
			if(Wpwm_need_init)
			{
				Wpwm_need_init=0;
				sled_w_init();
			}
			user_set_pwm_duty(sled_w_pwm_chanel,duty_temp);
		}
		else
		{
			sled_close(S_PWM_LED_W);
			Wpwm_need_init=1;
		}
	#endif
 #endif
}

u8 Ypwm_need_int=0;

void sled_y_pwm(u8 duty)
{
#ifdef  S_PWM_LED_Y
	#if defined(DISABLE_CLOSE_GPIO_WHEN_PWM_0)
		user_set_pwm_duty(sled_y_pwm_chanel,duty);
	#else
		if(duty)
		{
			if(Ypwm_need_int)
			{
				Ypwm_need_int=0;
				sled_y_init();
			}
			user_set_pwm_duty(sled_y_pwm_chanel,duty);
		}
	 	else
		{
			sled_close(S_PWM_LED_Y);
			Ypwm_need_int=1;
		}
	#endif
 #endif
}
void sLedPortInt(void)
{

#ifdef POWER_ON_DISABLE_CLEAR_SPILED
		gpio_set_die(IO_PORTC_03, 1);
		gpio_set_direction(IO_PORTC_03, 1);
		gpio_set_pull_down(IO_PORTC_03, 0);
		gpio_set_pull_up(IO_PORTC_03, 0);
#endif

  #ifdef  EN_DET_SPI_LED
  led_port_det_int();
	return;
  #endif

  sled_pwm_chanle_auto_cfg();

#ifdef S_PWM_LED_W
	sled_close(S_PWM_LED_W);
    PWMTimerPreInt(sled_w_pwm_chanel,SLED_W_PWM_FRE,S_PWM_W_HIGH_ON);
#endif

#ifdef S_PWM_LED_Y
	sled_close(S_PWM_LED_Y);
    PWMTimerPreInt(sled_y_pwm_chanel,SLED_Y_PWM_FRE,S_PWM_Y_HIGH_ON);
#endif




}

u8 wy_first_poweron =1;
u8		 spi_first_Wpwm_int=0;
u8		 spi_first_Ypwm_int=0;

void sled_pwm_open()
{
#if defined(DISABLE_CLOSE_GPIO_WHEN_PWM_0)

             if(spiLedControl.led_w_buf&&spi_first_Wpwm_int==0)
               	{
                    sled_w_init();
           	      spi_first_Wpwm_int=1;
               	}

 		    if(spiLedControl.led_y_buf&&spi_first_Ypwm_int==0)
               	{
                   sled_y_init();
                   spi_first_Ypwm_int=1;
           	    }


		//sled_w_init();
		//sled_y_init();
#else
	if(wy_first_poweron)
	{
		sled_w_init();
		sled_y_init();
		wy_first_poweron=0;
	}
#endif
#ifdef USER_LED_WY_PORT
WY_LED_ON();
#endif

	spiLedControl.wyled_fade.y=0;
	spiLedControl.wyled_fade.w=0;
	spiLedControl.wyled_fade.br=0;
#ifdef DISABLE_WY_SLOWLY_CHANGE
			power_on_dir_power();
#endif

	//spiLedControl.bright_fade=0;
}

void sled_pwm_close()
{
	sled_y_pwm(0);
	sled_w_pwm(0);
	spi_first_Ypwm_int=0;
       spi_first_Wpwm_int=0;
#ifdef S_PWM_LED_W
	sled_close(S_PWM_LED_W);
#endif

#ifdef S_PWM_LED_Y
	sled_close(S_PWM_LED_Y);
#endif
#ifdef USER_LED_WY_PORT
RGB_LED_ON();
#endif

}

#endif

void rgbled_5050_clear(void)
{
    u16 led_num = 0;
    //r_printf("\n");
    for(led_num = 0;led_num<RGBLED_LED_NUM;led_num++){
        rgb_led.led[led_num].r = 0;
        rgb_led.led[led_num].g = 0;
        rgb_led.led[led_num].b = 0;
    }
}

void rgbled_data_clear(void)
{
	 rgbled_5050_clear();
}


void SetPixelColor(s16 n, uint32_t c)
{
	u8 brightness=0;

    if(n<0){
        n = (n%RGBLED_LED_NUM)+RGBLED_LED_NUM;
    }else{
        n = n%RGBLED_LED_NUM;
    }

	brightness = spiLedControl.enable ? spiLedControl.led_bright: 0;

#if defined(RED_GREEN_BUFFER_SWITCH)
    rgb_led.led[n].g = ((uint8_t)(c >> 16))*brightness/MAX_BRIGHT;
    rgb_led.led[n].r = ((uint8_t)(c >> 8))*brightness/MAX_BRIGHT;
    rgb_led.led[n].b = ((uint8_t)c)*brightness/MAX_BRIGHT;
#elif defined(GREEN_BLUE_BUFFER_SWITCH)
    rgb_led.led[n].r = ((uint8_t)(c >> 16))*brightness/MAX_BRIGHT;
    rgb_led.led[n].b = ((uint8_t)(c >> 8))*brightness/MAX_BRIGHT;
    rgb_led.led[n].g = ((uint8_t)c)*brightness/MAX_BRIGHT;
#else
    rgb_led.led[n].r = ((uint8_t)(c >> 16))*brightness/MAX_BRIGHT;
    rgb_led.led[n].g = ((uint8_t)(c >> 8))*brightness/MAX_BRIGHT;
    rgb_led.led[n].b = ((uint8_t)c)*brightness/MAX_BRIGHT;
#endif
//	printf("n[%d].r_g_b =%d,%d,%d\n",n,rgb_led.led[n].r,rgb_led.led[n].g,rgb_led.led[n].b);

}


uint32_t Color(uint8_t r, uint8_t g, uint8_t b)
{
  return ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
}


//u8 spi_led_scan_buff[RGBLED_LED_NUM*3*8]__attribute__((aligned(4))); // 1:7  num*3(r,g,b)*7

#if defined(ONEBYTE_TOW_BIT)
static u8 spi_led_scan_buff[SPILED_TOTAL_NUM*3*4] __attribute__((aligned(4)));// AT(.tws_sbc_rx);
#else
static u8 spi_led_scan_buff[SPILED_TOTAL_NUM*3*8] __attribute__((aligned(4)));  //AT(.tws_sbc_rx);
#endif



volatile u8 spi_dma_is_ok = 1;

void reeldata_circle_shift(PIXELLED_HANDLE *buf,u16 shift_pos)   // not suitable for light band
{
	//u8 original_buffer[A_REEL_CHIPNUM]={0};
	RGBLED_PARA shift_buffer[A_REEL_CHIPNUM]={0};

	//shift lift pos_start
	for(u16 i=shift_pos;i<A_REEL_CHIPNUM;i++)
	{
		shift_buffer[i-shift_pos].r= buf->led[i].r;
		shift_buffer[i-shift_pos].g= buf->led[i].g;
		shift_buffer[i-shift_pos].b= buf->led[i].b;
	}

	//fill left
	for(u16 j=0;j<shift_pos;j++)
	{
		shift_buffer[(A_REEL_CHIPNUM-shift_pos)+j].r= buf->led[j].r;
		shift_buffer[(A_REEL_CHIPNUM-shift_pos)+j].g= buf->led[j].g;
		shift_buffer[(A_REEL_CHIPNUM-shift_pos)+j].b= buf->led[j].b;
	}

	for(u16 z=0;z<RGBLED_LED_NUM;z++)
	{
		buf->led[z].r=shift_buffer[z%A_REEL_CHIPNUM].r;
		buf->led[z].g=shift_buffer[z%A_REEL_CHIPNUM].g;
		buf->led[z].b=shift_buffer[z%A_REEL_CHIPNUM].b;
	}


}



void spiled_rgb_mix_wy(PIXELLED_HANDLE *send_buf,RGBLED_HANDLE *rgb_buf,u8 * wy_buf)
{
	for(u16 i=0;i<SPILED_TOTAL_NUM/2;i++)
	{
	// rgb_led
		send_buf->led[i*2].r	=rgb_buf->led[i].r;
		send_buf->led[i*2].g	=rgb_buf->led[i].g;
		send_buf->led[i*2].b	=rgb_buf->led[i].b;
	// wy_led
		send_buf->led[i*2+1].r	= wy_buf[0];
		send_buf->led[i*2+1].g	= wy_buf[1];
		send_buf->led[i*2+1].b	= 0;

		if(spiLedControl.cur_page!=PWMLED_TEMPERATURE_PAGE)
		{
			//wy set 0
			send_buf->led[i*2+1].r	= 0;
			send_buf->led[i*2+1].g	= 0;
			send_buf->led[i*2+1].b	= 0;
		}
		else
		{
			//rgb set 0
			send_buf->led[i*2].r	=0;
			send_buf->led[i*2].g	=0;
			send_buf->led[i*2].b	=0;
		}
	}
}

void spiled_sensor_offnum_process(RGBLED_HANDLE *rgb_buf,u8 *table)
{

		memset(&cache_buf, 0, sizeof(RGBLED_HANDLE));
		memcpy(&cache_buf,rgb_buf,sizeof(RGBLED_HANDLE));

		for(u16 i=0;i<RGBLED_LED_NUM;i++)
		{
			u8 bright_onoff= table[i];
			rgb_buf->led[i].r	=cache_buf.led[i].r*bright_onoff;
			rgb_buf->led[i].g	=cache_buf.led[i].g*bright_onoff;
			rgb_buf->led[i].b	=cache_buf.led[i].b*bright_onoff;
		}
}



#if 1

u8 get_is_oddnum(u16 value)
{
	u8 ret= value%2;

	return ret;
}

void spiled_rgb_flowway_process(RGBLED_HANDLE *rgb_buf,FLOW_DIRECTION flow_way)
{
//	RGBLED_HANDLE temp_buf;
	u16 oddnum_group_index;
	u16 evennum_group_index;
	u16 half_reel_num=HALF_REEL_CHIPNUM;
	u16 a_reel_num=A_REEL_CHIPNUM;


	//printf("spiled_rgb_flowway_process1 \n");
	memset(&cache_buf, 0, sizeof(RGBLED_HANDLE));

	memcpy(&cache_buf,rgb_buf,sizeof(RGBLED_HANDLE));

	//printf("spiled_rgb_flowway_process2 \n");


	if(flow_way==NORMAL_DIRECTION)
		return;
	else if(flow_way==REVERSE_DIRECTION)
	{
		for(u16 i=0;i<RGBLED_LED_NUM;i++)
		{
			rgb_buf->led[i].r	=cache_buf.led[(RGBLED_LED_NUM-1)-i].r;
			rgb_buf->led[i].g	=cache_buf.led[(RGBLED_LED_NUM-1)-i].g;
			rgb_buf->led[i].b	=cache_buf.led[(RGBLED_LED_NUM-1)-i].b;
		}
	}
	else
	{
		for(u16 i=0;i<(RGBLED_LED_NUM/2); i++) // half_num*2=totalnum
		{
			{
				u16 j =i%half_reel_num;
				u16 rell_n =(i/(half_reel_num)); //u16 rell_n =(i/(half_reel_num-1));
			//	u16 z =(i/HALF_REEL_CHIPNUM)%2;


				#if 1
				// copy first group

				if(flow_way==CENTER_CLOSE_DIRECTION)
				{
					oddnum_group_index =((half_reel_num-1)-j); //??
					evennum_group_index = j;	//??
				}
				else if(flow_way==CENTER_OPEN_DIRECTION)
				{
					oddnum_group_index =j; 						//0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19
					evennum_group_index = ((half_reel_num-1)-j);	//19 18 17 16 15 14 13 12 11 10 9 8 7 6 5 4 3 2 1 0
				}

				#else
				// copy different group

				if(flow_way==CENTER_CLOSE_DIRECTION)
				{
					oddnum_group_index =(rell_n*HALF_REEL_CHIPNUM+(HALF_REEL_CHIPNUM-j-1));
					evennum_group_index = rell_n*(HALF_REEL_CHIPNUM)+j;
				}
				else if(flow_way==CENTER_OPEN_DIRECTION)
				{
					oddnum_group_index = rell_n*(HALF_REEL_CHIPNUM)+j;
					evennum_group_index = (rell_n*HALF_REEL_CHIPNUM+(HALF_REEL_CHIPNUM-j-1));
				}
				#endif
				//printf("spiled_rgb_flowway_process3 \n");

				//half 0
				rgb_buf->led[rell_n*2*HALF_REEL_CHIPNUM+j].r = cache_buf.led[evennum_group_index].r;
				rgb_buf->led[rell_n*2*HALF_REEL_CHIPNUM+j].g = cache_buf.led[evennum_group_index].g;
				rgb_buf->led[rell_n*2*HALF_REEL_CHIPNUM+j].b = cache_buf.led[evennum_group_index].b;


				//half 1
		#if defined(MIDDLE_POINT_FILLWHITE)
				if(get_is_oddnum(a_reel_num))
				{
					// middle point
					rgb_buf->led[(rell_n*2+1)*HALF_REEL_CHIPNUM].r = 255;
					rgb_buf->led[(rell_n*2+1)*HALF_REEL_CHIPNUM].g = 255;
					rgb_buf->led[(rell_n*2+1)*HALF_REEL_CHIPNUM].b = 255;

					// middle point next
					rgb_buf->led[(rell_n*2+1)*HALF_REEL_CHIPNUM+j+1].r = cache_buf.led[oddnum_group_index].r;
					rgb_buf->led[(rell_n*2+1)*HALF_REEL_CHIPNUM+j+1].g = cache_buf.led[oddnum_group_index].g;
					rgb_buf->led[(rell_n*2+1)*HALF_REEL_CHIPNUM+j+1].b = cache_buf.led[oddnum_group_index].b;

				}
				else
		#endif
				{
					rgb_buf->led[(rell_n*2+1)*HALF_REEL_CHIPNUM+j].r = cache_buf.led[oddnum_group_index].r;
					rgb_buf->led[(rell_n*2+1)*HALF_REEL_CHIPNUM+j].g = cache_buf.led[oddnum_group_index].g;
					rgb_buf->led[(rell_n*2+1)*HALF_REEL_CHIPNUM+j].b = cache_buf.led[oddnum_group_index].b;
				}
				//printf("spiled_rgb_flowway_process4 \n");
			}
		}


	}
}
#else
void spiled_rgb_flowway_process(RGBLED_HANDLE *rgb_buf,FLOW_DIRECTION flow_way)
{
	RGBLED_HANDLE temp_buf;
	u16 oddnum_group_index;
	u16 evennum_group_index;
	u16 half_reel_num=HALF_REEL_CHIPNUM;
//	memcpy(&temp_buf,rgb_buf,sizeof(RGBLED_HANDLE));

	printf("spiled_rgb_flowway_process1 \n");

	for(u16 z=0; z<RGBLED_LED_NUM;z++)
	{
		temp_buf.led[z].r = rgb_buf->led[z].r;
		temp_buf.led[z].g = rgb_buf->led[z].g;
		temp_buf.led[z].b = rgb_buf->led[z].b;
	}

	printf("spiled_rgb_flowway_process2 \n");

	if(flow_way==REVERSE_DIRECTION)
	{
		for(u16 i=0;i<RGBLED_LED_NUM;i++)
		{
			rgb_buf->led[i].r	=temp_buf.led[(RGBLED_LED_NUM-1)-i].r;
			rgb_buf->led[i].g	=temp_buf.led[(RGBLED_LED_NUM-1)-i].g;
			rgb_buf->led[i].b	=temp_buf.led[(RGBLED_LED_NUM-1)-i].b;
		}
	}
	else
	{
		for(u16 i=0;i<(RGBLED_LED_NUM/2); i++)
		{
			{
				u16 j =i%half_reel_num;
				u16 rell_n =(i/(half_reel_num-1));
			//	u16 z =(i/HALF_REEL_CHIPNUM)%2;


				#if 1
				// copy one group

				if(flow_way==CENTER_CLOSE_DIRECTION)
				{
					oddnum_group_index =((half_reel_num-1)-j); //??
					evennum_group_index = j;	//??
				}
				else if(flow_way==CENTER_OPEN_DIRECTION)
				{
				#if 0
					{
						u16 bu=0;
						if(j>10)
							bu=10;

						oddnum_group_index =bu;
						evennum_group_index = ((half_reel_num-1)-bu);
					}

				#else
					oddnum_group_index =j;
					evennum_group_index = ((half_reel_num-1)-j);
				#endif
				}

				#else
				// copy different group

				if(flow_way==CENTER_CLOSE_DIRECTION)
				{
					oddnum_group_index =(rell_n*HALF_REEL_CHIPNUM+(HALF_REEL_CHIPNUM-j-1));
					evennum_group_index = rell_n*(HALF_REEL_CHIPNUM)+j;
				}
				else if(flow_way==CENTER_OPEN_DIRECTION)
				{
					oddnum_group_index = rell_n*(HALF_REEL_CHIPNUM)+j;
					evennum_group_index = (rell_n*HALF_REEL_CHIPNUM+(HALF_REEL_CHIPNUM-j-1));
				}
				#endif
				//printf("spiled_rgb_flowway_process3 \n");


				//half 0
				rgb_buf->led[rell_n*2*HALF_REEL_CHIPNUM+j].r = temp_buf.led[evennum_group_index].r;
				rgb_buf->led[rell_n*2*HALF_REEL_CHIPNUM+j].g = temp_buf.led[evennum_group_index].g;
				rgb_buf->led[rell_n*2*HALF_REEL_CHIPNUM+j].b = temp_buf.led[evennum_group_index].b;

				//half 1
				rgb_buf->led[(rell_n*2+1)*HALF_REEL_CHIPNUM+j].r = temp_buf.led[oddnum_group_index].r;
				rgb_buf->led[(rell_n*2+1)*HALF_REEL_CHIPNUM+j].g = temp_buf.led[oddnum_group_index].g;
				rgb_buf->led[(rell_n*2+1)*HALF_REEL_CHIPNUM+j].b = temp_buf.led[oddnum_group_index].b;

				//printf("spiled_rgb_flowway_process4 \n");
			}
		}
	}
}
#endif

//transform
extern void user_led_spi_send_rgbbuf_isr(u8 *rgb_buf, u16 rgb_buf_size);

void twobits_convert_onebyte_send(void)
{
	static u8 scan_cnt = 0;
	static u8 scan_cnt1 = 0;
	u16 led_num;
	RGBLED_PARA *led;
	s8 i = 0;
	s8 j =0;
	static u8 oddnum_temp=0;
	static u8 evennum_temp=0;

 	if(spi_dma_is_ok)
	{
        scan_cnt = 0;
        //memset(spi_led_scan_buff,0x0,sizeof(spi_led_scan_buff));

        for(led_num = 0;led_num<SPILED_TOTAL_NUM;led_num++)
		{
            led = &spi_pixel.led[led_num];
            for(i=3;i>=0;i--)
			{
				j=i*2;

                //R
                if(led->r&BIT(j+1))
				{
                   oddnum_temp = spi_led->high_data;//0xE0
                }else{
				   oddnum_temp = spi_led->low_data;//0x80
                }

				if(led->r&BIT(j))
				{
                   evennum_temp = spi_led->high_data;
                }else{
				   evennum_temp = spi_led->low_data;
                }
				spi_led_scan_buff[led_num*12+(3-i)+4]=oddnum_temp|(evennum_temp>>4);


                //G
				if(led->g&BIT(j+1))
				{
                   oddnum_temp = spi_led->high_data;
                }else{
				   oddnum_temp = spi_led->low_data;
                }

				if(led->g&BIT(j))
				{
                   evennum_temp = spi_led->high_data;
                }else{
				   evennum_temp = spi_led->low_data;
                }
				spi_led_scan_buff[led_num*12+(3-i)]= oddnum_temp|(evennum_temp>>4);


                //B
				if(led->b&BIT(j+1))
				{
				   oddnum_temp = spi_led->high_data;
				}else{
				   oddnum_temp = spi_led->low_data;
				}

				if(led->b&BIT(j))
				{
				   evennum_temp = spi_led->high_data;
				}else{
				   evennum_temp = spi_led->low_data;
				}
				spi_led_scan_buff[led_num*12+(3-i)+8]= oddnum_temp|(evennum_temp>>4);

            }

        }
		user_led_spi_send_rgbbuf_isr(spi_led_scan_buff,sizeof(spi_led_scan_buff));
//		user_led_spi_send_rgbbuf_isr(spi_led_scan_buff,SPILED_TOTAL_NUM);

    }

}

void onebit_transform_onebyte_send(void)
{
    static u8 scan_cnt = 0;
    static u8 scan_cnt1 = 0;
    u16 led_num;
    RGBLED_PARA *led;
    s8 i = 0;
	s8 j =0;

    if(spi_dma_is_ok)
	{
        scan_cnt = 0;
        //memset(spi_led_scan_buff,0x0,sizeof(spi_led_scan_buff));

        for(led_num = 0;led_num<SPILED_TOTAL_NUM;led_num++)
		{
            led = &spi_pixel.led[led_num];
            for(i=7;i>=0;i--){
                //R
                if(led->r&BIT(i)){
					spi_led_scan_buff[led_num*24+(7-i)+8]= spi_led->high_data;
                }else{
					spi_led_scan_buff[led_num*24+(7-i)+8]= spi_led->low_data;
                }
                //G
                if(led->g&BIT(i)){
					spi_led_scan_buff[led_num*24+(7-i)]= spi_led->high_data;
                }else{
					spi_led_scan_buff[led_num*24+(7-i)]= spi_led->low_data;

                }
                //B
                if(led->b&BIT(i)){
					spi_led_scan_buff[led_num*24+(7-i)+16]= spi_led->high_data;
                }else{
					spi_led_scan_buff[led_num*24+(7-i)+16]= spi_led->low_data;
                }

            }

        }

		user_led_spi_send_rgbbuf_isr(spi_led_scan_buff,sizeof(spi_led_scan_buff));
//		user_led_spi_send_rgbbuf_isr(spi_led_scan_buff,SPILED_TOTAL_NUM);


    }
}

void spileds_data_send(u8 wait)
{

//	memset(&process_buf, 0, sizeof(RGBLED_HANDLE));
//	memset(&spi_pixel, 0, sizeof(PIXELLED_HANDLE));
//	memcpy(&process_buf, &rgb_led, sizeof(RGBLED_HANDLE));

#if 1

#ifdef	RGB_SPI_FUNCTION_MUTEX
	{
		extern 	void led_pwm_wy_close(void);

		if(gVar.led_wy_pwm_is_close==0&&spiLedControl.enable==1)
		{
			led_pwm_wy_close();
		}
	}
#endif

	memcpy(&process_buf, &rgb_led, sizeof(RGBLED_HANDLE));

#if defined(NEW_FADEMODE_DRIVER_WAY)
	if(spiLedControl.cur_page==SPILED_FADEMODE_PAGE&&spiLedControl.user_rhythm_type>SPEED_RHYTHM)
	{
		spiled_rgb_flowway_process(&process_buf,spiLedControl.flowing_direction);
#ifdef SPI_CIRCLELIGHT_SHIFT_NUM
		reeldata_circle_shift(&process_buf,SPI_CIRCLELIGHT_SHIFT_NUM);
#endif
		spiled_sensor_offnum_process(&process_buf,spileds_onoff_map);
	}
#elif  defined(SPI_LED_ARRANGE_MODE)
if(spiLedControl.num_rhythm_onoff&&spiLedControl.cur_page==SPILED_FADEMODE_PAGE )
{
if(gVar.is_audio_on||get_mic_onoff())
spiled_sensor_offnum_process(&process_buf,spileds_onoff_map);
}
#endif

#if defined(EN_SPI_COLOR_AND_WHITE_ONE_BY_ONE)
	spiled_rgb_mix_wy(&spi_pixel,&process_buf,spiled_wy_data);
#else
	memcpy(&spi_pixel, &process_buf, sizeof(PIXELLED_HANDLE));
#endif

#if defined(ONEBYTE_TOW_BIT)
	twobits_convert_onebyte_send();
#else
	onebit_transform_onebyte_send();
#endif

#else

    static u8 scan_cnt = 0;
    static u8 scan_cnt1 = 0;
    u16 led_num;
    RGBLED_PARA *led;
    s8 i = 0;
	s8 j =0;
	static u8 oddnum_temp=0;
	static u8 evennum_temp=0;

#ifdef	RGB_SPI_FUNCTION_MUTEX
	{
		extern 	void led_pwm_wy_close(void);

		if(gVar.led_wy_pwm_is_close==0&&spiLedControl.enable==1)
		{
			led_pwm_wy_close();
		}
	}
#endif

#if defined(NEW_FADEMODE_DRIVER_WAY)
	if(spiLedControl.flowing_direction==REVERSE_DIRECTION)
	{
		for(u16 i=0;i<RGBLED_LED_NUM;i++)
		{
			process_buf.led[i].r	=rgb_led.led[RGBLED_LED_NUM-1-i].r;
			process_buf.led[i].g	=rgb_led.led[RGBLED_LED_NUM-1-i].g;
			process_buf.led[i].b	=rgb_led.led[RGBLED_LED_NUM-1-i].b;
		}
	}
	else
	{
		for(u16 i=0;i<RGBLED_LED_NUM/2; i++)
		{
			{
				u16 j =i%HALF_REEL_CHIPNUM;
				u16 rell_n =(i/HALF_REEL_CHIPNUM);
				u16 z =(i/HALF_REEL_CHIPNUM)%2;
				u16 oddnum_group_index;
				u16 evennum_group_index;

				#if 1
				// copy one group

				if(spiLedControl.flowing_direction==CENTER_CLOSE_DIRECTION)
				{
					oddnum_group_index =(HALF_REEL_CHIPNUM-j-1); //??
					evennum_group_index = j;	//??
				}
				else if(spiLedControl.flowing_direction==CENTER_OPEN_DIRECTION)
				{
					oddnum_group_index =j;
					evennum_group_index = (HALF_REEL_CHIPNUM-j-1);
				}

				#else
				// copy different group

				if(spiLedControl.flowing_direction==CENTER_CLOSE_DIRECTION)
				{

					oddnum_group_index =(rell_n*HALF_REEL_CHIPNUM+(HALF_REEL_CHIPNUM-j-1));
					evennum_gropu_index = rell_n*(HALF_REEL_CHIPNUM)+j;
				}
				else if(spiLedControl.flowing_direction==CENTER_OPEN_DIRECTION)
				{
					oddnum_group_index = rell_n*(HALF_REEL_CHIPNUM)+j;
					evennum_gropu_index = (rell_n*HALF_REEL_CHIPNUM+(HALF_REEL_CHIPNUM-j-1));
				}
				#endif
				process_buf.led[rell_n*2*HALF_REEL_CHIPNUM+j].r = rgb_led.led[evennum_group_index].r;
				process_buf.led[rell_n*2*HALF_REEL_CHIPNUM+j].g = rgb_led.led[evennum_group_index].g;
				process_buf.led[rell_n*2*HALF_REEL_CHIPNUM+j].b = rgb_led.led[evennum_group_index].b;

				process_buf.led[(rell_n*2+1)*HALF_REEL_CHIPNUM+j].r = rgb_led.led[oddnum_group_index].r;
				process_buf.led[(rell_n*2+1)*HALF_REEL_CHIPNUM+j].g = rgb_led.led[oddnum_group_index].g;
				process_buf.led[(rell_n*2+1)*HALF_REEL_CHIPNUM+j].b = rgb_led.led[oddnum_group_index].b;
			}
		}
	}

#else
	memcpy(&process_buf, &rgb_led, sizeof(RGBLED_HANDLE));
#endif


#if defined(EN_SPI_COLOR_AND_WHITE_ONE_BY_ONE)
	for(u16 i=0;i<SPILED_TOTAL_NUM/2;i++)
	{
	// rgb_led
		spi_pixel.led[i*2].r	=process_buf.led[i].r;
		spi_pixel.led[i*2].g	=process_buf.led[i].g;
		spi_pixel.led[i*2].b	=process_buf.led[i].b;
	// wy_led
		spi_pixel.led[i*2+1].r	= spiled_wy_data[0];
		spi_pixel.led[i*2+1].g	= spiled_wy_data[1];
		spi_pixel.led[i*2+1].b	= 0;

		if(spiLedControl.cur_page!=PWMLED_TEMPERATURE_PAGE)
		{
			//wy set 0
			spi_pixel.led[i*2+1].r	= 0;
			spi_pixel.led[i*2+1].g	= 0;
			spi_pixel.led[i*2+1].b	= 0;
		}
		else
		{
			//rgb set 0
			spi_pixel.led[i*2].r	=0;
			spi_pixel.led[i*2].g	=0;
			spi_pixel.led[i*2].b	=0;
		}
	}
#else
    memcpy(&spi_pixel, &process_buf, sizeof(PIXELLED_HANDLE));
#endif

#if defined(ONEBYTE_TOW_BIT)

    if(spi_dma_is_ok)
	{
        scan_cnt = 0;
        //memset(spi_led_scan_buff,0x0,sizeof(spi_led_scan_buff));

        for(led_num = 0;led_num<SPILED_TOTAL_NUM;led_num++)
		{
            led = &spi_pixel.led[led_num];
            for(i=3;i>=0;i--)
			{
				j=i*2;

                //R
                if(led->r&BIT(j+1))
				{
                   oddnum_temp = spi_led->high_data;//0xE0
                }else{
				   oddnum_temp = spi_led->low_data;//0x80
                }

				if(led->r&BIT(j))
				{
                   evennum_temp = spi_led->high_data;
                }else{
				   evennum_temp = spi_led->low_data;
                }
				spi_led_scan_buff[led_num*12+(3-i)+4]=oddnum_temp|(evennum_temp>>4);


                //G
				if(led->g&BIT(j+1))
				{
                   oddnum_temp = spi_led->high_data;
                }else{
				   oddnum_temp = spi_led->low_data;
                }

				if(led->g&BIT(j))
				{
                   evennum_temp = spi_led->high_data;
                }else{
				   evennum_temp = spi_led->low_data;
                }
				spi_led_scan_buff[led_num*12+(3-i)]= oddnum_temp|(evennum_temp>>4);


                //B
				if(led->b&BIT(j+1))
				{
				   oddnum_temp = spi_led->high_data;
				}else{
				   oddnum_temp = spi_led->low_data;
				}

				if(led->b&BIT(j))
				{
				   evennum_temp = spi_led->high_data;
				}else{
				   evennum_temp = spi_led->low_data;
				}
				spi_led_scan_buff[led_num*12+(3-i)+8]= oddnum_temp|(evennum_temp>>4);

            }

        }

		user_led_spi_send_rgbbuf_isr(spi_led_scan_buff,sizeof(spi_led_scan_buff));
		//user_led_spi_send_rgbbuf_isr(spi_led_scan_buff,SPILED_TOTAL_NUM);
    }
#else

    if(spi_dma_is_ok)
	{
        scan_cnt = 0;
        //memset(spi_led_scan_buff,0x0,sizeof(spi_led_scan_buff));

        for(led_num = 0;led_num<SPILED_TOTAL_NUM;led_num++)
		{
            led = &spi_pixel.led[led_num];
            for(i=7;i>=0;i--){
                //R
                if(led->r&BIT(i)){
					spi_led_scan_buff[led_num*24+(7-i)+8]= spi_led->high_data;
                }else{
					spi_led_scan_buff[led_num*24+(7-i)+8]= spi_led->low_data;
                }
                //G
                if(led->g&BIT(i)){
					spi_led_scan_buff[led_num*24+(7-i)]= spi_led->high_data;
                }else{
					spi_led_scan_buff[led_num*24+(7-i)]= spi_led->low_data;

                }
                //B
                if(led->b&BIT(i)){
					spi_led_scan_buff[led_num*24+(7-i)+16]= spi_led->high_data;
                }else{
					spi_led_scan_buff[led_num*24+(7-i)+16]= spi_led->low_data;
                }

            }

        }
		user_led_spi_send_rgbbuf_isr(spi_led_scan_buff,sizeof(spi_led_scan_buff));
		//user_led_spi_send_rgbbuf_isr(spi_led_scan_buff,SPILED_TOTAL_NUM);

    }
#endif

#endif

}


void rgbled_5050_cs(u8 cs)
{
    /* BL_PORTB->DIR &= ~BIT(2); */
    /* cs ? (BL_PORTB->OUT |= BIT(2)) : (BL_PORTB->OUT &= ~BIT(2)); */
}

void spi_driver_init(RGBLED_CFG *cfg)
{
  //  printf("rgbled_5050_init\n");

    spi_led = cfg;

#if 1
    //spi_led->high_data =0x7c ; //<<1 = 0xf8 5
    //spi_led->low_data = 0x60; //<< 1 =0xc0  2
//    spi_led->high_data =0x7e ; //<<1 = 0xfc 6
//    spi_led->low_data = 0x70; //<< 1 =0xc0  3
	 // spi_led->high_data =0x70 ; //<<1 = 0xe0 3
	 // spi_led->low_data = 0x40; //<< 1 =0x80  1
	//spi_led->high_data =0xe0 ; //<<1 = 0xe0 3
	//spi_led->low_data = 0x80 ; //<< 1 =0x80	1
	spi_led->high_data = 0x7f ^(0x7f>>spi_led->high_duty);
	spi_led->low_data = 0x7f ^(0x7f>>spi_led->low_duty);
#else
    spi_led->high_data = 0xff ^(0xff>>spi_led->high_duty);
    spi_led->low_data = 0xff ^(0xff>>spi_led->low_duty);
#endif
   // printf("spi_led->high_data;%x\n",spi_led->high_data);
  //  printf("spi_led->low_data;%x\n",spi_led->low_data);

  //  spi_led_hdl = spi_init(spi_led->io_pin,spi_led->frequency_div,spi_led->dma_en, 0, (void *)rgbled_5050_cs);
	//ASSERT(spi_led_hdl);
  	{
		extern void led_spi_init(void);
		led_spi_init();
	}
  //  printf("my led;%d\n",sizeof(my_led));
}

/*----------------------------------------------------------------------------*/
/**@brief  save info to vm
   @param
   @return
   @note  void spiled_save_info()
*/
/*----------------------------------------------------------------------------*/
void spiled_save_info(void)
{
	puts("spiled_save_info\n");
	 syscfg_write(VM_SPILED_INFO, &spiLedControl, sizeof(_SPI_LED_CONTROL_));
}

/*----------------------------------------------------------------------------*/
/**@brief  read info from vm
   @param
   @return
   @note  void spiled_read_info()
*/
/*----------------------------------------------------------------------------*/
void spiled_read_info(void)
{
    int ret = 0;
  ret=syscfg_read(VM_SPILED_INFO, &spiLedControl,sizeof(_SPI_LED_CONTROL_));
    if (ret !=sizeof(_SPI_LED_CONTROL_))
    {
        puts("spiled_info is null\n");
        memset(&spiLedControl,0x00,sizeof(_SPI_LED_CONTROL_));
    }
	puts("spiled_read_info\n");
}



void reset_delay(u16 dlyCnt)
{
	u16	dy=dlyCnt;
#if 0
	for (; dy>0; dy--) ;
#else
	// delay(dy);
#endif
}

void spileds_color_update(u8 r, u8 g, u8 b)
{
    s16 i;

	if(spiLedControl.init_flag)
	{

		for(i = 0;i<RGBLED_LED_NUM;i++)
		{
			SetPixelColor(i, Color(r,g,b));
		}

	   	spileds_data_send(0);
		reset_delay(RESETTIME);
	}
}


void spileds_clear(void)
{
//	spileds_color_update(0x00,0x00,0x00);
	for(u16 i = 0;i<RGBLED_LED_NUM;i++)
	{
		SetPixelColor(i, Color(0x00,0x00,0x00));
	}

	spileds_data_send(0);

}


u16	ms_scan_cnt;
u8  mainview_ms_scan_cnt;
u16 ms_smooth_cnt;

u8 reduce_step=1;

u16	rgbFlashTimer;
u8	rgbtime_cnt=0;

u8  rgbfadedir=0;

u8 	status_cnt=0;
u8  status_cnt1=0;

u8  status_branch_cnt=0;
u8  status_branch_cnt1=0;

u8  status_branch2_cnt=0;
u8  status_branch2_cnt1=0;

u8  fade_step=0;
u8  rgb_brightness=0;
s16 ledSpecificPosition=0;

u8 fantasy_fade_index =0;
u8 fantasy_fade_index_backup =0;

u8 r_backup;
u8 g_backup;
u8 b_backup;

u8 spiled_flash_cnt =0;
u8 spiled_savecnt =0;
u8 spiled_custominfo_savecnt =0;

#if 0
u32 randomNum1=0;
u32 randomNum2=0;
u32 randomNum3=0;
u8 random_cnt=0;

s16 meteors_head_position=0;
s16 meteors_next_position=0;
u16 meteors_num =0;


#define	METEROPIXEL_VISIBLE_NUM	(10)

#define	METEROPIXEL_INVISIBLE_NUM	(2*METEROPIXEL_VISIBLE_NUM)

#define METERO_PIXEL_NUM (3*METEROPIXEL_VISIBLE_NUM)

// RGB颗粒结构
typedef struct {
//	unsigned int	next_pixel;		// 下一颗粒的index
	unsigned char red;					// 红色??
	unsigned char green;				// 绿色??
	unsigned char blue;					// 蓝色??
	unsigned char brightness;		// 亮度??
} Pixel;


const Pixel meteors[METEROPIXEL_VISIBLE_NUM]  = {
{ 31, 255, 127, 255},
{ 31, 255, 127, 200},
{ 31, 255, 127, 170},
{ 31, 255, 127, 130},
{ 31, 255, 127, 100},
{ 31, 255, 127, 70},
{ 31, 255, 127, 30},
{ 31, 255, 127, 15},
{ 31, 255, 127, 7},
{ 31, 255, 127, 1},
};
#endif


#define   MAX_BREATHRGB_NUM    21  //
u8 breath_rgb_index=0;
//u8 breath_rgb_index2=0;

u8 spiled_singlecolor_index=0;

const u32 BREATH_RGB_TABLE[MAX_BREATHRGB_NUM+1]  =
{
	0Xff0000, //red
	0X00FF00, //green
	0X0000ff, //blue
	0X00FFFF, //cyan
	0XFF00FF, //purple
	0XFFFF00, //orange
	0XCFCFCF,//pink
	0XDF6BDF,
	0X6BDFDF,//coldlight
	0XDFDF6B,
	0X008BFF,//10
	0X8B00FF,
	0X00FF8B,
	0X8BFF00,
	0XFF008B,
	0XFF8B00,
	0X008B8B,
	0X8B008B,
	0X8B8B00,
	0X8B8BFF,
	0X8BFF8B,
	0XFF8B8B//20
};


u8 spiled_use_rgb_index=0;
#define MAX_USER_RGB_NUM 7
const u32 user_rgbcolor_table[MAX_USER_RGB_NUM+1] =
{
	0x000000,
	0XFF0000, //red
	0X00FF00, //green
	0X0000FF, //blue
	0XFFFF00, //orange
	0X00FFFF, //cyan
	0XFF00FF, //purple
	0XFFFFFF, //white
};


const u32 sixcolor_table[6]  =
{
	0XFF0000, //red
	0XFFFF00, //orange
	0X00FF00, //green
	0X00FFFF, //cyan
	0X0000FF, //blue
	0XFF00FF, //purple
};

const u32 yellowpurplecyan_table[3]  =
{
	0XFFFF00,
	0XFF00FF,
	0X00FFFF,
};

const u32 greenredblue_table[3]  =
{
	0X00FF00,
	0XFF0000,
	0X0000FF,
};

const u32 bluewhitepurple_table[3]  =
{
	0X0000FF,
	0XFFFFFF,
	0XFF00FF,
};

const u32 greenwhitered_table[3]  =
{
	0X00FF00,
	0XFFFFFF,
	0XFF0000
};

const u32 bluewhitered_table[3]  =
{
	0X0000FF,
	0XFFFFFF,
	0XFF0000
};

const u32 redpurple_table[2]  =
{
	0XFF0000,
	0XFF00FF
};

const u32 redwhite_table[2]  =
{
	0XFF0000,
	0XFFFFFF
};

const u32 redblue_table[2]  =
{
	0XFF0000,
	0X0000FF
};

#define MAX_SPILED_USERBRIGHT  16
#define MIN_SPILED_USERBRIGHT  5

const u8  spiled_userbright_table[MAX_SPILED_USERBRIGHT+1] =
{
	0,
	5,
	8,
	12,
	18,
	25,
	32,
	42,
	55,
	70,
	80,
	100,
	120,
	140,
	170,
	200,
	255,
};

u8 nearest_splled_userbright(u8 parameter)
{
	for(u8 i=0;i<=MAX_SPILED_USERBRIGHT;i++)
	{
		if(spiled_userbright_table[i]>=parameter)
		{
			return i;
		}
	}
	return 0xff;
}





#define VOICE_MAX_SPILED_USERBRIGHT  5
#define VOICE_MIN_SPILED_USERBRIGHT  1

const u8  voice_spiled_userbright_table[VOICE_MAX_SPILED_USERBRIGHT+1] =
{
	0,
	55,
	80,
	120,
	170,
	255,
};

u8 voice_nearest_splled_userbright(u8 parameter)
{
	for(u8 i=0;i<=VOICE_MAX_SPILED_USERBRIGHT;i++)
	{
		if(voice_spiled_userbright_table[i]>=parameter)
		{
			return i;
		}
	}
	return 0xff;
}



u8 spiled_usermode_index=0;


#if defined( SPI_LED_ARRANGE_MODE)
               #define MAX_USERMODE_NUM 12
               const u8 spiled_usermode_table[MAX_USERMODE_NUM+2]={
		SPILEDS_SENSOR_NUM,
               	SPILEDS_RAINBOW_FADE,
               	SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE,
               	SPILEDS_RAINBOW_DOUBLE_WAY_FADE,
               	SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR, // 漫红呼吸
               	SPILEDS_GREEN_SLOW_BREATH, //漫绿呼吸
               	SPILEDS_BLUE_SLOW_BREATH,//漫蓝呼吸
               	SPILEDS_SINGLELED_CYAN_FLOWING_NO_FADE, 			// 报警??
               	SPILEDS_R_B_MIXCOLOR_FLOWING_NO_FADE,	 // 闪烁
               	SPILEDS_SIXCOLOR_MIXCOLOR_SINGLE_FLOWING_NO_FADE,//SPILEDS_RAINBOW_SLOW_BREATH,// 漫彩呼吸
               	SPILEDS_Y_P_C_MIXCOLOR_SINGLE_FLOWING_NO_FADE,	//SPILEDS_GREEN_MOOD,	  // 绿色心情
               	SPILEDS_CYAN_BLANK_FLOWING_FADE,//	SPILEDS_SUNSET,// 夕阳美景
               	SPILEDS_RAINBOW_DOUBLE_WAY_FADE,
               	SPILEDS_NOR,
               };


#elif defined(BYLE_L6_SOUNDBOX)||defined (AT_306_RGB)

               #if(RGBLED_LED_NUM==1)
               #define MAX_USERMODE_NUM 11
               const u8 spiled_usermode_table[MAX_USERMODE_NUM+1]={
               	SPILEDS_RAINBOW_FADE,	  //  彩虹呼吸
               	SPILEDS_RAINBOW_SLOW_FADE,	//漫彩??
               	SPILEDS_HEARTBEAT, 		  //心跳
               	SPILEDS_RED_SLOW_BREATH, // 漫红呼吸
               	SPILEDS_GREEN_SLOW_BREATH, //漫绿呼吸
               	SPILEDS_BLUE_SLOW_BREATH,//漫蓝呼吸
               	SPILEDS_SOS_ALARM, 			// 报警??
               	SPILEDS_FLASH_STACK,	 // 闪烁
               	SPILEDS_RAINBOW_SLOW_BREATH,// 漫彩呼吸
               	SPILEDS_GREEN_MOOD,	  // 绿色心情
               	SPILEDS_SUNSET,// 夕阳美景
                  #ifdef MUSIC_LED_POWER_ON_MODE
			MUSIC_LED_POWER_ON_MODE,
			#else
               	SPILEDS_SENSOR_MODE,
               	#endif
               };
               #else
               #define MAX_USERMODE_NUM 12

               const u8 spiled_usermode_table[MAX_USERMODE_NUM+1]={
               	SPILEDS_RAINBOW_FADE,
               	SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE,
               	SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE,
               	SPILEDS_RAINBOW_DOUBLE_WAY_FADE,
               	SPILEDS_RED_SLOW_BREATH, // 漫红呼吸
               	SPILEDS_GREEN_SLOW_BREATH, //漫绿呼吸
               	SPILEDS_BLUE_SLOW_BREATH,//漫蓝呼吸
               	SPILEDS_RED_FLOWING_FADE, 			// 报警??
               	SPILEDS_R_B_MIXCOLOR_FLOWING_NO_FADE,	 // 闪烁
               	SPILEDS_SIXCOLOR_MIXCOLOR_SINGLE_FLOWING_NO_FADE,//SPILEDS_RAINBOW_SLOW_BREATH,// 漫彩呼吸
               	SPILEDS_Y_P_C_MIXCOLOR_SINGLE_FLOWING_NO_FADE,	//SPILEDS_GREEN_MOOD,	  // 绿色心情
               	SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE,//	SPILEDS_SUNSET,// 夕阳美景
               	SPILEDS_RAINBOW_DOUBLE_WAY_FADE,
               };

               #endif
#elif defined(WS_PWR01)
#define MAX_USERMODE_NUM 8

const u8 spiled_usermode_table[MAX_USERMODE_NUM+1]={
       SPILEDS_RAINBOW_DOUBLE_WAY_FADE,
	SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE_OPEN_SENSOR,
	SPILEDS_CYAN_FLOWING_FADE_CLOSE_SENSOR,
	SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,
	SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,
      SPILEDS_SENSOR_MODE2,
        SPILEDS_SINGLELED_MIXCOLOR_FLOWING_NO_FADE,
      SPILEDS_B_W_P_MIXCOLOR_FLOWING_NO_FADE,
      SPILEDS_SIXCOLOR_MIXCOLOR_SINGLE_FLOWING_NO_FADE,

	/*
	SPILEDS_RAINBOW_DOUBLE_WAY_FADE,
	//SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE,
	SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE,

	SPILEDS_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_SINGLELED_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_FRONT_BLUE_BACK_GREEN_FLOWING_FADE,
	SPILEDS_BLUE_BUILDING_BLOCKS,
	SPILEDS_PURPLE_BUILDING_BLOCKS_OPENWAY,
	SPILEDS_PURPLE_BUILDING_BLOCKS_CLOSEWAY,
	SPILEDS_B_W_P_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_FRONT_10B_BACK_1G_FLOWING_NOFADE,
	//SPILEDS_SENSOR_MODE1,
	//SPILEDS_SENSOR_MODE3,
	SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,
	SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,*/
};


#elif defined (CL_A6)
#define MAX_USERMODE_NUM 13

const u8 spiled_usermode_table[MAX_USERMODE_NUM+1]={
	SPILEDS_RAINBOW_FADE,
	SPILEDS_RAINBOW_FADE,
	SPILEDS_RAINBOW_SLOW_BREATH,
	SPILEDS_RAINBOW_DOUBLE_WAY_FADE,
	SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE,
	SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE,
	SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE,
	SPILEDS_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_SINGLELED_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_FRONT_RED_BACK_BLUE_FLOWING_FADE,
	SPILEDS_FRONT_BLUE_BACK_GREEN_FLOWING_FADE,
	SPILEDS_GREEN_BUILDING_BLOCKS,
	SPILEDS_B_W_P_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_FRONT_10P_BACK_1C_FLOWING_NOFADE,
};
#elif defined (BYLE_SPILED_AND_WY_6969D)
#define MAX_USERMODE_NUM 13

const u8 spiled_usermode_table[MAX_USERMODE_NUM+1]={
	SPILEDS_RAINBOW_FADE,
	SPILEDS_RAINBOW_FADE,
	SPILEDS_RAINBOW_SLOW_BREATH,
	SPILEDS_RAINBOW_DOUBLE_WAY_FADE,
	SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE,
	SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE,
	SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE,
	SPILEDS_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_SINGLELED_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_FRONT_RED_BACK_BLUE_FLOWING_FADE,
	SPILEDS_FRONT_BLUE_BACK_GREEN_FLOWING_FADE,
	SPILEDS_GREEN_BUILDING_BLOCKS,
	SPILEDS_B_W_P_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_FRONT_10P_BACK_1C_FLOWING_NOFADE,
};
#elif defined(SPILED_USERTABLE_BYLE_DEMO)
#define MAX_USERMODE_NUM 17
const u8 spiled_usermode_table[MAX_USERMODE_NUM+1]={
	SPILEDS_RAINBOW_SLOW_BREATH,
	SPILEDS_RAINBOW_DOUBLE_WAY_FADE,
	SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_B_W_P_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_G_W_R_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_B_W_R_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_R_P_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_R_W_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_R_B_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE,
	SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE,
	SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE,
	SPILEDS_FRONT_RED_BACK_BLUE_FLOWING_FADE,
	SPILEDS_FRONT_BLUE_BACK_GREEN_FLOWING_FADE,
	SPILEDS_SINGLELED_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_GREEN_BUILDING_BLOCKS,
	SPILEDS_FRONT_10P_BACK_1C_FLOWING_NOFADE,
};

#elif defined(BYLE_SPILED_AND_WY_69D_MBS_01)||defined(BYLE_SPILED_AND_WY_6969D_XIAO)
#define MAX_USERMODE_NUM 17

const u8 spiled_usermode_table[MAX_USERMODE_NUM+1]={
	SPILEDS_RAINBOW_SLOW_BREATH,
	SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_B_W_P_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_G_W_R_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_B_W_R_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_R_P_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_R_W_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_R_B_MIXCOLOR_FLOWING_NO_FADE,

	SPILEDS_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_RAINBOW_DOUBLE_WAY_FADE,
	SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE,
	SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE,
	SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE,
	SPILEDS_FRONT_RED_BACK_BLUE_FLOWING_FADE,
	SPILEDS_FRONT_BLUE_BACK_GREEN_FLOWING_FADE,
	SPILEDS_SINGLELED_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_GREEN_BUILDING_BLOCKS,
	SPILEDS_FRONT_10P_BACK_1C_FLOWING_NOFADE,
};
#elif defined(FR902_UART_spiled_usermode_table)


#define MAX_USERMODE_NUM 10//15//17				//改为18种模式

const u8 spiled_usermode_table[MAX_USERMODE_NUM+1]={
	SPILEDS_RAINBOW_DOUBLE_WAY_FADE,
	SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE,
	SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE,
	// SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,
	// SPILEDS_CYAN_FLOWING_FADE_CLOSE_SENSOR,
	SPILEDS_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_SINGLELED_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_FRONT_BLUE_BACK_GREEN_FLOWING_FADE,
	SPILEDS_BLUE_BUILDING_BLOCKS,
	SPILEDS_PURPLE_BUILDING_BLOCKS_OPENWAY,
	SPILEDS_PURPLE_BUILDING_BLOCKS_CLOSEWAY,
	SPILEDS_B_W_P_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_FRONT_10B_BACK_1G_FLOWING_NOFADE,
	// SPILEDS_SENSOR_MODE1,
	// SPILEDS_SENSOR_MODE2,
	// SPILEDS_SENSOR_MODE3,
	// SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,
	// SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,
};

#else

#define MAX_USERMODE_NUM 17

const u8 spiled_usermode_table[MAX_USERMODE_NUM+1]={
	SPILEDS_RAINBOW_DOUBLE_WAY_FADE,
	SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE,
	SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE,
	SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,
	SPILEDS_CYAN_FLOWING_FADE_CLOSE_SENSOR,
	SPILEDS_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_SINGLELED_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_FRONT_BLUE_BACK_GREEN_FLOWING_FADE,
	SPILEDS_BLUE_BUILDING_BLOCKS,
	SPILEDS_PURPLE_BUILDING_BLOCKS_OPENWAY,
	SPILEDS_PURPLE_BUILDING_BLOCKS_CLOSEWAY,
	SPILEDS_B_W_P_MIXCOLOR_FLOWING_NO_FADE,
	SPILEDS_FRONT_10B_BACK_1G_FLOWING_NOFADE,
	SPILEDS_SENSOR_MODE1,
	SPILEDS_SENSOR_MODE2,
	SPILEDS_SENSOR_MODE3,
	SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,
	SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,
};
#endif


u8 nearest_splled_usermode_table(u8 parameter)
{
	for(u8 i=0;i<=MAX_USERMODE_NUM;i++)
	{
		if(spiled_usermode_table[i]>=parameter)
		{
			return i;
		}
	}
	return 0xff;
}

#define MAX_USERSPEED_NUM 5
u8 spiled_userspeed_index=0;

const u8 spiled_userspeed_table[MAX_USERSPEED_NUM+1]={
	20,
	40,
	60,
	70,
	80,
	85,
};

static void spiled_bright_reset(u16 bright)
{
	spiLedControl.led_bright = bright;
	printf("---spiled_bright_reset=%d \n",spiLedControl.led_bright);
}

u8 speed_convert(u8 data)
{
	u8 speed=0;
	speed = 105-data;
	return speed;
}


static void spiled_reflash_speed_reset(u16 sp)
{
	spiLedControl.led_reflash_speed = speed_convert(sp);
	spiLedControl.immediately_reflash_flag=1;
}

void regbled_mode_display_int(void)
{
	rgbFlashTimer=0;
	rgbtime_cnt=0;

	rgbfadedir=0;

	status_cnt=0;
	status_cnt1=0;

	status_branch_cnt=0;
	status_branch_cnt1=0;


	fade_step=0;
	rgb_brightness=0;


	r_backup=0;
	g_backup=0;
	b_backup=0;
#if 0
	randomNum1=0;
	randomNum2=0;
	randomNum3=0;

	random_cnt=0;

	meteors_head_position=0;
	meteors_next_position=0;
	meteors_num =0;
#endif
}



static void leds_singlecolor_set(u8 r_duty,
							  u8 g_duty,
							  u8 b_duty)
{


	static u8 r,g,b,br;
	u8 different_value;
	//情景模式设置最大亮??其余根据bright设置
	static u8 fade_r_destiny,fade_g_destiny,fade_b_destiny;

	spiLedControl.led_bright = (spiLedControl.cur_page == SPILED_FADEMODE_PAGE)?MAX_BRIGHT:spiLedControl.led_bright;

	do
	{
#if 1
		{
		#if 1
			fade_r_destiny = spiLedControl.enable ? r_duty: 0;
			fade_g_destiny = spiLedControl.enable ? g_duty: 0;
			fade_b_destiny = spiLedControl.enable ? b_duty: 0;
		#else
			fade_r_destiny = spiLedControl.enable ? r_duty * spiLedControl.led_bright/MAX_BRIGHT : 0;
			fade_g_destiny = spiLedControl.enable ? g_duty * spiLedControl.led_bright/MAX_BRIGHT : 0;
			fade_b_destiny = spiLedControl.enable ? b_duty * spiLedControl.led_bright/MAX_BRIGHT : 0;
		#endif

			if (spiLedControl.scan_duty.r < fade_r_destiny)
			{
				different_value=fade_r_destiny-spiLedControl.scan_duty.r;

				if(spiLedControl.scan_duty.r<10)
					spiLedControl.scan_duty.r++;
				else if(spiLedControl.scan_duty.r<50&&different_value>4)
					spiLedControl.scan_duty.r+=4;
				else if(spiLedControl.scan_duty.r<250&&different_value>5)
					spiLedControl.scan_duty.r+=5;
				else
					spiLedControl.scan_duty.r++;
			}
			else if (spiLedControl.scan_duty.r > fade_r_destiny)
			{

				different_value=spiLedControl.scan_duty.r-fade_r_destiny;

				if(spiLedControl.scan_duty.r<10)
					spiLedControl.scan_duty.r--;
				else if(spiLedControl.scan_duty.r<50&&different_value>4)
					spiLedControl.scan_duty.r-=4;
				else if(different_value>5)
					spiLedControl.scan_duty.r-=5;
				else
					spiLedControl.scan_duty.r--;
			}

			if (spiLedControl.scan_duty.g < fade_g_destiny)
			{
				different_value=fade_g_destiny-spiLedControl.scan_duty.g;

				if(spiLedControl.scan_duty.g<10)
					spiLedControl.scan_duty.g++;
				else if(spiLedControl.scan_duty.g<50&&different_value>4)
					spiLedControl.scan_duty.g+=4;
				else if(spiLedControl.scan_duty.r<250&&different_value>5)
					spiLedControl.scan_duty.g+=5;
				else
					spiLedControl.scan_duty.g++;

			}
			else if (spiLedControl.scan_duty.g > fade_g_destiny)
			{

				different_value=spiLedControl.scan_duty.g-fade_g_destiny;

				if(spiLedControl.scan_duty.g<10)
					spiLedControl.scan_duty.g--;
				else if(spiLedControl.scan_duty.g<50&&different_value>4)
					spiLedControl.scan_duty.g-=4;
				else if(different_value>5)
					spiLedControl.scan_duty.g-=5;
				else
					spiLedControl.scan_duty.g--;
			}


			if (spiLedControl.scan_duty.b < fade_b_destiny)
			{
				different_value=fade_b_destiny-spiLedControl.scan_duty.b;

				if(spiLedControl.scan_duty.b<10)
					spiLedControl.scan_duty.b++;
				else if(spiLedControl.scan_duty.b<50&&different_value>4)
					spiLedControl.scan_duty.b+=4;
				else if(spiLedControl.scan_duty.b<250&&different_value>5)
					spiLedControl.scan_duty.b+=5;
				else
					spiLedControl.scan_duty.b++;

			}
			else if (spiLedControl.scan_duty.b > fade_b_destiny)
			{

				different_value=spiLedControl.scan_duty.b-fade_b_destiny;

				if(spiLedControl.scan_duty.b<10)
					spiLedControl.scan_duty.b--;
				else if(spiLedControl.scan_duty.b<50&&different_value>4)
					spiLedControl.scan_duty.b-=4;
				else if(different_value>5)
					spiLedControl.scan_duty.b-=5;
				else
					spiLedControl.scan_duty.b--;
			}



			if (!spiLedControl.enable)
			{
				memset(&spiLedControl.scan_duty, 0, sizeof(RGBLED_PARA));//关灯不需要渐??直接关闭
			}
			break;
		}
#else
		spiLedControl.scan_duty.r =spiLedControl.enable ? r_duty * spiLedControl.led_bright/MAX_BRIGHT : 0;
		spiLedControl.scan_duty.g = spiLedControl.enable ? g_duty * spiLedControl.led_bright/MAX_BRIGHT : 0;
		spiLedControl.scan_duty.b = spiLedControl.enable ? b_duty * spiLedControl.led_bright/MAX_BRIGHT : 0;
#endif


	}while(0);


	if((r != spiLedControl.scan_duty.r)||(g != spiLedControl.scan_duty.g)||(b != spiLedControl.scan_duty.b)||br !=spiLedControl.led_bright)
	{
		if (r != spiLedControl.scan_duty.r)
		{
		r = spiLedControl.scan_duty.r;
		}

		if (g != spiLedControl.scan_duty.g)
		{
		g = spiLedControl.scan_duty.g;
		}

		if (b != spiLedControl.scan_duty.b)
		{
		b = spiLedControl.scan_duty.b;
		}

		br =spiLedControl.led_bright;

		spileds_color_update(spiLedControl.scan_duty.r,spiLedControl.scan_duty.g,spiLedControl.scan_duty.b);
	}


}

int spiled_main_view_loop(void)
{
	int ret =0;

	if(mainview_ms_scan_cnt)
		mainview_ms_scan_cnt--;

	if(mainview_ms_scan_cnt==0)
	{
		mainview_ms_scan_cnt=5;//spiLedControl.led_reflash_speed;
		leds_singlecolor_set(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf);
	}

	return ret;
}

void spileds_rainbow_fade(char*color_name,u8 time)
{
	if (ms_scan_cnt==0)
	{
		ms_scan_cnt=time;
		if(status_cnt==1) // fade to  yellow
		{
			if(spiLedControl.led_g_buf<255)
			spiLedControl.led_g_buf++;
			else
			status_cnt=2;

			spiLedControl.led_b_buf=0;
			spiLedControl.led_r_buf=255;
		}
		else	if(status_cnt==2) //fade to  green
		{
			if(spiLedControl.led_r_buf)
			spiLedControl.led_r_buf--;
			else
			status_cnt=3;

			spiLedControl.led_b_buf=0;
			spiLedControl.led_g_buf=255;
		}
		else	if(status_cnt==3) //fade to  blue green
		{
			if(spiLedControl.led_b_buf<255)
			spiLedControl.led_b_buf++;
			else
			status_cnt=4;

			spiLedControl.led_r_buf=0;
			spiLedControl.led_g_buf=255;
		}
		else	if(status_cnt==4) //fade to  blue
		{
			if(spiLedControl.led_g_buf)
			spiLedControl.led_g_buf--;
			else
			status_cnt=5;

			spiLedControl.led_r_buf=0;
			spiLedControl.led_b_buf=255;
		}
		else	if(status_cnt==5)	//fade to  purple
		{
			if(spiLedControl.led_r_buf<255)
			spiLedControl.led_r_buf++;
			else
			status_cnt=6;

			spiLedControl.led_g_buf=0;
			spiLedControl.led_b_buf=255;
		}
		else	if(status_cnt==6)	//fade to  red
		{
			if(spiLedControl.led_b_buf)
			spiLedControl.led_b_buf--;
			else
			status_cnt=1;

			spiLedControl.led_r_buf=255;
			spiLedControl.led_g_buf=0;
		}
		else
		{
			if(strcmp(color_name, "red") == 0)
			{
				spiLedControl.led_r_buf=255;
				spiLedControl.led_g_buf=0;
				spiLedControl.led_b_buf=0;
				status_cnt=1;
			}
			else if(strcmp(color_name, "green") == 0)
			{
				spiLedControl.led_r_buf=0;
				spiLedControl.led_g_buf=255;
				spiLedControl.led_b_buf=0;
				status_cnt=3;
			}
			else if(strcmp(color_name, "blue") == 0)
			{
				spiLedControl.led_r_buf=0;
				spiLedControl.led_g_buf=0;
				spiLedControl.led_b_buf=255;
				status_cnt=5;
			}

		}

		for(u16 i = 0;i<RGBLED_LED_NUM;i++)
		{
			#if 1
				SetPixelColor(i, Color(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf));
			#else
				SetPixelColor(i, Color((spiLedControl.led_r_buf*spiLedControl.led_bright)/255,(spiLedControl.led_g_buf*spiLedControl.led_bright)/255,(spiLedControl.led_b_buf*spiLedControl.led_bright)/255));
			#endif
		}
#ifdef NEW_FADEMODE_DRIVER_WAY
		if(spiLedControl.user_rhythm_type>SPEED_RHYTHM)
			return;
#endif
		spileds_data_send(0);
		reset_delay(RESETTIME);
	}

}
void spileds_breath_set(u8 LEDR,u8 LEDG,u8 LEDB,u8 time)
{
	if (ms_scan_cnt==0)
	{
	if(time<3)
		time=3;
		ms_scan_cnt= time;

		if(status_cnt==1)
		{
			if(rgbfadedir>240)
			status_cnt=2;
	#if 1
			else if(rgbfadedir<10)
			rgbfadedir++;
			else if(rgbfadedir<100)
			rgbfadedir+=5;
			else if(rgbfadedir<240)
			rgbfadedir+=10;
			else
			rgbfadedir++;
	#else
			else if(rgbfadedir<10)
			rgbfadedir++;
			else	 if(rgbfadedir<50)
			rgbfadedir+=5;
			else	 if(rgbfadedir<150)
			rgbfadedir+=10;
			else	  if(rgbfadedir<240)
			rgbfadedir+=15;
			else
			rgbfadedir++;
	#endif
		}
		else if(status_cnt==2)
		{
			if(rgbfadedir==0)
			{
				status_cnt=1;
			}
		#if 1
			else if(rgbfadedir<10)
			rgbfadedir--;
			else	 if(rgbfadedir<100)
			rgbfadedir-=5;
			else
			rgbfadedir-=10;
		#else
			else if(rgbfadedir<10)
			rgbfadedir--;
			else	 if(rgbfadedir<50)
			rgbfadedir-=5;
			else	 if(rgbfadedir<150)
			rgbfadedir-=10;
			else
			rgbfadedir-=15;
		#endif
		}
		else
		{

			spiLedControl.led_r_buf=LEDR;
			spiLedControl.led_g_buf=LEDG;
			spiLedControl.led_b_buf=LEDB;

			status_cnt=2;
		}

		//printf("spiLedControl.led_r_g_b_buf=%d ,%d ,%d \n",spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf);

		//printf("rgbfadedir =%d \n",rgbfadedir);

		//spiLedControl.led_bright=rgbfadedir;

		for(u16 i =0;i<RGBLED_LED_NUM;i++)
		{
			#if 1
				SetPixelColor(i, Color(spiLedControl.led_r_buf*rgbfadedir/255,spiLedControl.led_g_buf*rgbfadedir/255,spiLedControl.led_b_buf*rgbfadedir/255));
			#else
				SetPixelColor(i, Color((spiLedControl.led_r_buf*spiLedControl.led_bright)/255,(spiLedControl.led_g_buf*spiLedControl.led_bright)/255,(spiLedControl.led_b_buf*spiLedControl.led_bright)/255));
			#endif
		}
	//	printf("------------------------RGBLED_NUM_DONGE----------------------------\n");
#ifdef NEW_FADEMODE_DRIVER_WAY
		if(spiLedControl.user_rhythm_type>SPEED_RHYTHM)
			return;
#endif
		spileds_data_send(0);
		reset_delay(RESETTIME);

	}

}

typedef struct
{
	u8 flashtime;
	u8 f_step;
	s8 empty_num; // 间隔数量
	u8 light_num;
	u8 flowdirection_reverse;

	char * flow_type;

	RGBLED_PARA frontColor;
	RGBLED_PARA backColor;

	const u32 *mixcolor_table;
	u8  mixcolor_num;
	SPIUPDATE_WAY disable_datasend;

} _FLOWING_PARAMETER_;

_FLOWING_PARAMETER_ flowing_para;

//void spileds_flowing_set2(RGBLED_PARA *f_color,RGBLED_PARA *b_color,u8 flashtime,u8 f_step,u8 emptynum,char * flow_type,u8 flowdirection_reverse)

#define POINTER_TO_TABLE

#if (RGBLED_LED_NUM==12)
//#define MW_BRIGHT_MAX_NUM 4//8
//const u8 meteor_wave_bright_table[MW_BRIGHT_MAX_NUM]={10,25,85,255};
#define MW_BRIGHT_MAX_NUM 6//8
const u8 meteor_wave_bright_table[MW_BRIGHT_MAX_NUM]={5,15,25,65,125,255};


#define FATASYCOLOR_FADE_NUM  18
//const u8 fantasycolor_fadetable[FATASYCOLOR_FADE_NUM]={0,5,8,10,15,20,25,60,90,120,150,180,200,210,230,240,250,255};
const u8 fantasycolor_fadetable[FATASYCOLOR_FADE_NUM]={0,10,20,30,40,60,80,100,120,140,160,180,200,210,230,240,250,255};
#elif (RGBLED_LED_NUM==18)
//#define MW_BRIGHT_MAX_NUM 4//8
//const u8 meteor_wave_bright_table[MW_BRIGHT_MAX_NUM]={10,25,85,255};
#define MW_BRIGHT_MAX_NUM 6//8
const u8 meteor_wave_bright_table[MW_BRIGHT_MAX_NUM]={5,15,25,65,125,255};


#define FATASYCOLOR_FADE_NUM  18
//const u8 fantasycolor_fadetable[FATASYCOLOR_FADE_NUM]={0,5,8,10,15,20,25,60,90,120,150,180,200,210,230,240,250,255};
const u8 fantasycolor_fadetable[FATASYCOLOR_FADE_NUM]={0,10,20,30,40,60,80,100,120,140,160,180,200,210,230,240,250,255};

#elif (RGBLED_LED_NUM==30)

#define MW_BRIGHT_MAX_NUM 7
const u8 meteor_wave_bright_table[MW_BRIGHT_MAX_NUM]={5,15,25,65,80,125,255};

#define FATASYCOLOR_FADE_NUM  18
//const u8 fantasycolor_fadetable[FATASYCOLOR_FADE_NUM]={0,5,8,10,15,20,25,60,90,120,150,180,200,210,230,240,250,255};
const u8 fantasycolor_fadetable[FATASYCOLOR_FADE_NUM]={0,10,20,30,40,60,80,100,120,140,160,180,200,210,230,240,250,255};

#elif (RGBLED_LED_NUM==36)

#define MW_BRIGHT_MAX_NUM 9
const u8 meteor_wave_bright_table[MW_BRIGHT_MAX_NUM]={5,10,15,25,65,80,125,185,255};

#define FATASYCOLOR_FADE_NUM  18
//const u8 fantasycolor_fadetable[FATASYCOLOR_FADE_NUM]={0,5,8,10,15,20,25,60,90,120,150,180,200,210,230,240,250,255};
const u8 fantasycolor_fadetable[FATASYCOLOR_FADE_NUM]={0,10,20,30,40,60,80,100,120,140,160,180,200,210,230,240,250,255};

#elif (RGBLED_LED_NUM==60)
#define MW_BRIGHT_MAX_NUM 18
const u8 meteor_wave_bright_table[MW_BRIGHT_MAX_NUM]={5,8,10,12,15,25,45,65,85,105,125,145,165,175,185,205,225,255};

#define FATASYCOLOR_FADE_NUM  54

const u8 fantasycolor_fadetable[FATASYCOLOR_FADE_NUM]={
0,4,6,8,10,12,14,16,18,20,24,28,32,36,40,42,46,50,
55,60,75,80,85,90,95,100,110,120,130,140,150,160,170,180,190,200,
205,209,213,215,219,223,227,231,235,237,239,241,243,245,247,249,251,255
};

#elif defined(ONE_CHIP_DRIVE_THREE_LEDS)
#define MW_BRIGHT_MAX_NUM 8//8
const u8 meteor_wave_bright_table[MW_BRIGHT_MAX_NUM]={5,10,15,25,65,125,185,255};

#define FATASYCOLOR_FADE_NUM  18
//const u8 fantasycolor_fadetable[FATASYCOLOR_FADE_NUM]={0,5,8,10,15,20,25,60,90,120,150,180,200,210,230,240,250,255};
const u8 fantasycolor_fadetable[FATASYCOLOR_FADE_NUM]={0,10,20,30,40,60,80,100,120,140,160,180,200,210,230,240,250,255};

#else
#define MW_BRIGHT_MAX_NUM 26
//u8 meteor_wave_bright_table[MW_BRIGHT_MAX_NUM]={5,15,25,35,45,55,65,75,85,95,105,115,125,135,145,165,185,205,225,255};
const u8 meteor_wave_bright_table[MW_BRIGHT_MAX_NUM]={5,5,8,8,10,10,12,12,15,25,45,65,85,95,105,115,125,135,145,155,165,175,185,205,225,255};

#define FATASYCOLOR_FADE_NUM  54

const u8 fantasycolor_fadetable[FATASYCOLOR_FADE_NUM]={
0,4,6,8,10,12,14,16,18,20,24,28,32,36,40,42,46,50,
55,60,75,80,85,90,95,100,110,120,130,140,150,160,170,180,190,200,
205,209,213,215,219,223,227,231,235,237,239,241,243,245,247,249,251,255
};
#endif

void spileds_flowing_set2(_FLOWING_PARAMETER_ *flowpara)
{
	static u8  rgbfadedir_backup=0;
	static u8  black_num_backup=0;
	static u8  black_num=0;
	static u8  calcuate_fadelight_num=0;
	static u8  calcuate_fadelight_num_backup=0;
	static u8  black_num2=0;
	static u8  black_num2_backup=0;

	static u8  lgt_num=0;
	static u8  lgt_num_backup=0;

	static u8  breath_rgb_index_backup=0;
	static u8  breath_rgb_index2_backup=0;

	u8 fillcolor_neednot_extend =0;


	if (ms_scan_cnt==0)
	{
		ms_scan_cnt= flowpara->flashtime;
		fade_step=flowpara->f_step;

		if(status_cnt==1)
		{
			if(rgbfadedir<(255-fade_step))
				rgbfadedir+=fade_step;
			else
				status_cnt=2;
		}
		else if(status_cnt==2) //wave fade
		{
 			if(rgbfadedir>fade_step)
				rgbfadedir-=fade_step;
			else
			{
				if(black_num++>=(flowpara->empty_num-1))
				{
					black_num=0;
					status_cnt=1;
				}
				else
					rgbfadedir=0;
			}
		}
		else if(status_cnt==3) //rain drop
		{

			if(rgbfadedir>fade_step)
				rgbfadedir-=fade_step;
			else
			{
				if(black_num++>=(flowpara->empty_num-1))
				{
					black_num=0;
					rgbfadedir=255;
				}
				else
					rgbfadedir=0;
			}
		}
		else if(status_cnt==4)
		{
			if(lgt_num<flowpara->light_num)
			{
				lgt_num++;
				rgbfadedir=255;
			}
			else
			{

				if(black_num++>=flowpara->empty_num)
				{
					black_num=0;
					rgbfadedir=255;
					lgt_num=1;

					if(breath_rgb_index++>=flowpara->mixcolor_num)
						breath_rgb_index=0;

					spiLedControl.led_r_buf=BYTE2(flowpara->mixcolor_table[breath_rgb_index]);
					spiLedControl.led_g_buf=BYTE1(flowpara->mixcolor_table[breath_rgb_index]);
					spiLedControl.led_b_buf=BYTE0(flowpara->mixcolor_table[breath_rgb_index]);
				}
				else
				{
					rgbfadedir=0;
				}
			}
		}
		else if(status_cnt==5)
		{
			if(lgt_num<flowpara->light_num)
			{
				if(lgt_num<(flowpara->light_num/4)||lgt_num>=(flowpara->light_num*3/4))
				{
					spiLedControl.led_r_buf=255;
					spiLedControl.led_g_buf=255;
					spiLedControl.led_b_buf=255;
				}
				else
				{
					spiLedControl.led_r_buf=flowpara->frontColor.r;
					spiLedControl.led_g_buf=flowpara->frontColor.g;
					spiLedControl.led_b_buf=flowpara->frontColor.b;
				}

				lgt_num++;
				rgbfadedir=255;
			}
			else
			{
				if(black_num++>=(flowpara->empty_num-1))
				{
					black_num=0;
					lgt_num=0;
					rgbfadedir=0;
				}
				else
				{
					rgbfadedir=0;
				}
			}
		}
		else if(status_cnt==6)
		{
			if(lgt_num<flowpara->light_num) //
			{
				lgt_num++;
				rgbfadedir=255;
			}
			else
			{
				if(black_num++>=(flowpara->empty_num-1))
				{
					black_num=0;
					lgt_num=0;
					rgbfadedir=0;
				}
				else
				{
					rgbfadedir=0;
				}
			}
		}
		else if(status_cnt==7)
		{
			if(lgt_num<flowpara->light_num) //
			{
				lgt_num++;
				rgbfadedir=255;

				spiLedControl.led_r_buf=flowpara->frontColor.r;
				spiLedControl.led_g_buf=flowpara->frontColor.g;
				spiLedControl.led_b_buf=flowpara->frontColor.b;
			}
			else
			{
				if(black_num++>=(flowpara->empty_num-1))
				{
					black_num=0;
					lgt_num=0;
					rgbfadedir=FRONTBACK_NOFADE_BACKCOLOR_BRIGHT;
				}
				else
				{
					rgbfadedir=FRONTBACK_NOFADE_BACKCOLOR_BRIGHT;
					spiLedControl.led_r_buf=flowpara->backColor.r;
					spiLedControl.led_g_buf=flowpara->backColor.g;
					spiLedControl.led_b_buf=flowpara->backColor.b;

				}
			}
		}
		else if(status_cnt==8)
		{

			if((spiLedControl.led_r_buf!=flowpara->backColor.r)||(spiLedControl.led_g_buf!=flowpara->backColor.g)||(spiLedControl.led_b_buf!=flowpara->backColor.b))
			{
			#ifdef DESTINY_BRANCHGROUP_NUM
				calcuate_fadelight_num++;
			#endif
				if(spiLedControl.led_r_buf> flowpara->backColor.r)
				{
					if((spiLedControl.led_r_buf-flowpara->backColor.r)>fade_step)
						spiLedControl.led_r_buf-=fade_step;
					else
						spiLedControl.led_r_buf=flowpara->backColor.r;
				}
				else if(spiLedControl.led_r_buf<flowpara->backColor.r)
				{
					if(spiLedControl.led_r_buf<(flowpara->backColor.r-fade_step))
						spiLedControl.led_r_buf+=fade_step;
					else
						spiLedControl.led_r_buf=flowpara->backColor.r;
				}

				if(spiLedControl.led_g_buf>flowpara->backColor.g)
				{
					if((spiLedControl.led_g_buf-flowpara->backColor.g)>fade_step)
						spiLedControl.led_g_buf-=fade_step;
					else
						spiLedControl.led_g_buf=flowpara->backColor.g;
				}
				else if(spiLedControl.led_g_buf<flowpara->backColor.g)
				{
					if(spiLedControl.led_g_buf<(flowpara->backColor.g-fade_step))
						spiLedControl.led_g_buf+=fade_step;
					else
						spiLedControl.led_g_buf=flowpara->backColor.g;
				}

				if(spiLedControl.led_b_buf>flowpara->backColor.b)
				{
					if((spiLedControl.led_b_buf-flowpara->backColor.b)>fade_step)
						spiLedControl.led_b_buf-=fade_step;
					else
						spiLedControl.led_b_buf=flowpara->backColor.b;
				}
				else if(spiLedControl.led_b_buf<flowpara->backColor.b)
				{
					if(spiLedControl.led_b_buf<(flowpara->backColor.b-fade_step))
						spiLedControl.led_b_buf+=fade_step;
					else
						spiLedControl.led_b_buf=flowpara->backColor.b;
				}

			}
			else
			{

		#ifdef DESTINY_BRANCHGROUP_NUM
				//if(calcuate_fadelight_num++>=DESTINY_BRANCHGROUP_NUM-1)
				if(++calcuate_fadelight_num>=DESTINY_BRANCHGROUP_NUM)
				{
					calcuate_fadelight_num=0;
					black_num=0;

					spiLedControl.led_r_buf=flowpara->frontColor.r;
					spiLedControl.led_g_buf=flowpara->frontColor.g;
					spiLedControl.led_b_buf=flowpara->frontColor.b;
				}

		#else
				if(black_num++>=flowpara->empty_num)
				{
					black_num=0;
					spiLedControl.led_r_buf=flowpara->frontColor.r;
					spiLedControl.led_g_buf=flowpara->frontColor.g;
					spiLedControl.led_b_buf=flowpara->frontColor.b;
				}
		#endif
			}
		}
		else if (status_cnt==9)
		{

			if(lgt_num<W_MIXCOLOR_RAINFALL_W_N)
			{
				lgt_num++;

				if(lgt_num==W_MIXCOLOR_RAINFALL_W_N)
				{
					status_branch_cnt=(MW_BRIGHT_MAX_NUM-1);
					rgbfadedir=meteor_wave_bright_table[status_branch_cnt];
					spiLedControl.led_r_buf=BYTE2(flowpara->mixcolor_table[breath_rgb_index]);
					spiLedControl.led_g_buf=BYTE1(flowpara->mixcolor_table[breath_rgb_index]);
					spiLedControl.led_b_buf=BYTE0(flowpara->mixcolor_table[breath_rgb_index]);
				}
				else
				{
					rgbfadedir=255;

					spiLedControl.led_r_buf=255;
					spiLedControl.led_g_buf=255;
					spiLedControl.led_b_buf=255;
				}

			}
			else if(status_branch_cnt>0)
			{
				status_branch_cnt--;

				rgbfadedir=meteor_wave_bright_table[status_branch_cnt];
				spiLedControl.led_r_buf=BYTE2(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(flowpara->mixcolor_table[breath_rgb_index]);
			}
			else
			{
				if(black_num++>=(flowpara->empty_num))
				{
					black_num=0;

					lgt_num=0;
					rgbfadedir=255;
					spiLedControl.led_r_buf=255;
					spiLedControl.led_g_buf=255;
					spiLedControl.led_b_buf=255;

					if(breath_rgb_index++>=flowpara->mixcolor_num)
						breath_rgb_index=0;
				}
				else
					rgbfadedir=0;
			}

#if 0
		#ifdef	ONE_CHIP_DRIVE_THREE_LEDS
			if(lgt_num<2)
			{
				lgt_num++;
				rgbfadedir=255;
				if(lgt_num==2)
				{
					spiLedControl.led_r_buf=BYTE2(flowpara->mixcolor_table[breath_rgb_index]);
					spiLedControl.led_g_buf=BYTE1(flowpara->mixcolor_table[breath_rgb_index]);
					spiLedControl.led_b_buf=BYTE0(flowpara->mixcolor_table[breath_rgb_index]);
				}
				else
				{
					spiLedControl.led_r_buf=255;
					spiLedControl.led_g_buf=255;
					spiLedControl.led_b_buf=255;
				}

			}
			else if(rgbfadedir>5)
			{
				if(rgbfadedir>150)
					rgbfadedir -=50; //2-3
				else if(rgbfadedir>30)
					rgbfadedir -=30; //3-4
				else if(rgbfadedir>10)
					rgbfadedir -=10;  //2
				else
					rgbfadedir -=5;

				//rgbfadedir -=30;

				spiLedControl.led_r_buf=BYTE2(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(flowpara->mixcolor_table[breath_rgb_index]);

			}
		#else
			if(lgt_num<2)
			{
				spiLedControl.led_r_buf=255;
				spiLedControl.led_g_buf=255;
				spiLedControl.led_b_buf=255;
				lgt_num++;
				rgbfadedir=255;

			}
			else if(rgbfadedir>2)
			{
				if(rgbfadedir>150)
					rgbfadedir -=20; //5
				else if(rgbfadedir>50)
					rgbfadedir -=10; //10
				else if(rgbfadedir>10)
					rgbfadedir -=5;  //10
				else
					rgbfadedir -=2;
				//rgbfadedir-=fade_step;

				spiLedControl.led_r_buf=BYTE2(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(flowpara->mixcolor_table[breath_rgb_index]);

			}
		#endif
			else
			{
				if(black_num++>=(flowpara->empty_num-1))
				{
					black_num=0;
					lgt_num=0;
					rgbfadedir=0;

				if(breath_rgb_index++>=flowpara->mixcolor_num)
					breath_rgb_index=0;

				}
				else
					rgbfadedir=0;
			}
#endif
		}
		else if (status_cnt==10)
		{

			 if(status_branch_cnt>0)
			{
				status_branch_cnt--;
				rgbfadedir=meteor_wave_bright_table[status_branch_cnt];

				spiLedControl.led_r_buf=BYTE2(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(flowpara->mixcolor_table[breath_rgb_index]);

			}
			else
			{
				if(black_num++>=(flowpara->empty_num))
				{
					black_num=0;
					rgbfadedir=255;
					status_branch_cnt=(MW_BRIGHT_MAX_NUM-1);

					if(breath_rgb_index++>=flowpara->mixcolor_num)
						breath_rgb_index=0;
					spiLedControl.led_r_buf=BYTE2(flowpara->mixcolor_table[breath_rgb_index]);
					spiLedControl.led_g_buf=BYTE1(flowpara->mixcolor_table[breath_rgb_index]);
					spiLedControl.led_b_buf=BYTE0(flowpara->mixcolor_table[breath_rgb_index]);

				}
				else
					rgbfadedir=0;
			}

		}
		else if(status_cnt==18)
		{
			if(status_branch_cnt>0)
			{
				status_branch_cnt--;
				rgbfadedir=meteor_wave_bright_table[status_branch_cnt];

				spiLedControl.led_r_buf=BYTE2(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(flowpara->mixcolor_table[breath_rgb_index]);

			}
			else
			{
				if(black_num++>=(flowpara->empty_num))
				{
					black_num=0;
					rgbfadedir=255;
					status_branch_cnt=(MW_BRIGHT_MAX_NUM-1);

					if(breath_rgb_index++>=flowpara->mixcolor_num)
					breath_rgb_index=0;

					spiLedControl.led_r_buf=BYTE2(flowpara->mixcolor_table[breath_rgb_index]);
					spiLedControl.led_g_buf=BYTE1(flowpara->mixcolor_table[breath_rgb_index]);
					spiLedControl.led_b_buf=BYTE0(flowpara->mixcolor_table[breath_rgb_index]);

				}
				else
					rgbfadedir=0;
			}
		}
		else if(status_cnt==11)
		{
			if(status_branch_cnt<(MW_BRIGHT_MAX_NUM-1))
			{
				status_branch_cnt++;
				rgbfadedir=meteor_wave_bright_table[status_branch_cnt];
				spiLedControl.led_r_buf=BYTE2(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(flowpara->mixcolor_table[breath_rgb_index]);
			}
			else
				status_cnt=12;

		}
		else if(status_cnt==12)
		{

			if(status_branch_cnt>0)
			{

				status_branch_cnt--;
				rgbfadedir=meteor_wave_bright_table[status_branch_cnt];

				spiLedControl.led_r_buf=BYTE2(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(flowpara->mixcolor_table[breath_rgb_index]);

			}
			else
			{
				if(black_num++>=(flowpara->empty_num))
				{
					black_num=0;
					status_cnt=11;

					if(breath_rgb_index++>=flowpara->mixcolor_num)
					breath_rgb_index=0;

					spiLedControl.led_r_buf=BYTE2(flowpara->mixcolor_table[breath_rgb_index]);
					spiLedControl.led_g_buf=BYTE1(flowpara->mixcolor_table[breath_rgb_index]);
					spiLedControl.led_b_buf=BYTE0(flowpara->mixcolor_table[breath_rgb_index]);

				}
				else
					rgbfadedir=0;
			}
		}
		else
		{
			spiLedControl.led_r_buf=flowpara->frontColor.r;
			spiLedControl.led_g_buf=flowpara->frontColor.g;
			spiLedControl.led_b_buf=flowpara->frontColor.b;

			rgbfadedir =255;

			if(strcmp(flowpara->flow_type, "wave") == 0)
				status_cnt=2;
			else if(strcmp(flowpara->flow_type, "rainfall") == 0)
				status_cnt=3;
			else if(strcmp(flowpara->flow_type, "frontbackfade") == 0)
				status_cnt=8;
			else if(strcmp(flowpara->flow_type, "w+color+w_nofade") == 0)
				status_cnt=5;
			else if(strcmp(flowpara->flow_type, "singleled_nofade") == 0)
				status_cnt=6;
			else if(strcmp(flowpara->flow_type, "frontback_nofade") == 0)
				status_cnt=7;
			else if(strcmp(flowpara->flow_type, "w+mixcolor_rainfall") == 0)
			{
				status_cnt=9;
				breath_rgb_index=0;
				status_branch_cnt=(MW_BRIGHT_MAX_NUM-1);

			}
			else if(strcmp(flowpara->flow_type, "mixcolor_rainfall") == 0)
			{
				status_cnt=10;
				breath_rgb_index=0;
				status_branch_cnt=(MW_BRIGHT_MAX_NUM-1);
			}
			else if(strcmp(flowpara->flow_type, "mixcolor_rainfall_openway") == 0)
			{
				status_cnt=18;
				breath_rgb_index=0;
				status_branch_cnt=(MW_BRIGHT_MAX_NUM-1);
			}
			else if(strcmp(flowpara->flow_type, "mixcolor_wave") == 0)
			{
				status_cnt=11;
				breath_rgb_index=0;
				status_branch_cnt=0;
			}
			else if(strcmp(flowpara->flow_type, "mixcolornofade") == 0)
			{
				status_cnt=4;
				breath_rgb_index=0;

				spiLedControl.led_r_buf=BYTE2(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(flowpara->mixcolor_table[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(flowpara->mixcolor_table[breath_rgb_index]);

			}

		}

		status_cnt1=status_cnt;
		rgbfadedir_backup=rgbfadedir;
		lgt_num_backup=lgt_num;

		status_branch_cnt1=status_branch_cnt;
		black_num_backup=black_num;
		breath_rgb_index_backup=breath_rgb_index;


		status_branch2_cnt1 = status_branch_cnt;
		black_num2_backup =black_num;
		breath_rgb_index2_backup=breath_rgb_index;

		r_backup=spiLedControl.led_r_buf;
		g_backup=spiLedControl.led_g_buf;
		b_backup=spiLedControl.led_b_buf;

		calcuate_fadelight_num_backup =calcuate_fadelight_num;


		for(u16 i = 0;i<RGBLED_LED_NUM;i++)
		{

			if(status_cnt1==1)
			{
				if(rgbfadedir_backup<(255-fade_step))
					rgbfadedir_backup+=fade_step;
				else
					status_cnt1=2;
			}
			else if(status_cnt1==2)
			{

				if(rgbfadedir_backup>fade_step)
					rgbfadedir_backup-=fade_step;
				else
				{
					//if(black_num_backup++>=flowpara->empty_num)
					if(black_num_backup++>=(flowpara->empty_num-1))
					{
						black_num_backup=0;
						status_cnt1=1;
					}
					else
						rgbfadedir_backup=0;
				}
			}
			else if(status_cnt1==3)
			{

				if(rgbfadedir_backup>fade_step)
					rgbfadedir_backup-=fade_step;
				else
				{
					//if(black_num_backup++>=flowpara->empty_num)
					if(black_num_backup++>=(flowpara->empty_num-1))
					{
						black_num_backup=0;

						rgbfadedir_backup=255;
					}
					else
						rgbfadedir_backup=0;
				}
			}
			else if(status_cnt1==4)
			{

				if(lgt_num_backup<flowpara->light_num)
				{
					lgt_num_backup++;
					rgbfadedir_backup=255;

				}
				else
				{
					//if(black_num_backup++>=(flowpara->empty_num-1))
					if(black_num_backup++>=(flowpara->empty_num))
					{
						black_num_backup=0;
						lgt_num_backup=1;
						rgbfadedir_backup=255;

						if(breath_rgb_index_backup++>=flowpara->mixcolor_num)
							breath_rgb_index_backup=0;

						r_backup=BYTE2(flowpara->mixcolor_table[breath_rgb_index_backup]);
						g_backup=BYTE1(flowpara->mixcolor_table[breath_rgb_index_backup]);
						b_backup=BYTE0(flowpara->mixcolor_table[breath_rgb_index_backup]);


					}
					else
					{
						rgbfadedir_backup=0;
					}
				}
			}

			else if(status_cnt1==5)
			{

					if(lgt_num_backup<flowpara->light_num)
					{

						if(lgt_num_backup<(flowpara->light_num/4)||lgt_num_backup>=(flowpara->light_num*3/4))
						{
							r_backup=255;
							g_backup=255;
							b_backup=255;
						}
						else
						{
							r_backup=flowpara->frontColor.r;
							g_backup=flowpara->frontColor.g;
							b_backup=flowpara->frontColor.b;
						}

						rgbfadedir_backup=255;

						lgt_num_backup++;

						//printf("-----------------lgt_num_backup=%d \n",lgt_num_backup);

					}
					else
					{
						if(black_num_backup++>=(flowpara->empty_num-1))
						{
							//printf("-----------------black_num_backup=%d \n",black_num_backup);
							black_num_backup=0;
							rgbfadedir_backup=0;
							lgt_num_backup=0;

						}
						else
						{
							rgbfadedir_backup=0;
						}
					}

			}
			else if(status_cnt1==6)
			{
				if(lgt_num_backup<flowpara->light_num)
				{
					rgbfadedir_backup=255;
					lgt_num_backup++;

				}
				else
				{
					if(black_num_backup++>=(flowpara->empty_num-1))
					{
						black_num_backup=0;
						rgbfadedir_backup=0;
						lgt_num_backup=0;
					}
					else
					{
						rgbfadedir_backup=0;
					}
				}

			}
			else if(status_cnt1==7)
			{
				if(lgt_num_backup<flowpara->light_num) //
				{
					lgt_num_backup++;
					rgbfadedir_backup=255;

					r_backup=flowpara->frontColor.r;
					g_backup=flowpara->frontColor.g;
					b_backup=flowpara->frontColor.b;
				}
				else
				{
					if(black_num_backup++>=(flowpara->empty_num-1))
					{
						black_num_backup=0;
						lgt_num_backup=0;
						rgbfadedir_backup=FRONTBACK_NOFADE_BACKCOLOR_BRIGHT;
					}
					else
					{
						rgbfadedir_backup=FRONTBACK_NOFADE_BACKCOLOR_BRIGHT;
						r_backup=flowpara->backColor.r;
						g_backup=flowpara->backColor.g;
						b_backup=flowpara->backColor.b;

					}
				}
			}
			else if(status_cnt1==8)
			{
				if((r_backup!=flowpara->backColor.r)||(g_backup!=flowpara->backColor.g)||(b_backup!=flowpara->backColor.b))
				{

				#ifdef DESTINY_BRANCHGROUP_NUM
					calcuate_fadelight_num_backup++;
				#endif

					if(r_backup> flowpara->backColor.r)
					{
						if((r_backup-flowpara->backColor.r)>fade_step)
							r_backup-=fade_step;
						else
							r_backup=flowpara->backColor.r;
					}
					else if(r_backup<flowpara->backColor.r)
					{
						if(r_backup<(flowpara->backColor.r-fade_step))
							r_backup+=fade_step;
						else
							r_backup=flowpara->backColor.r;
					}

					if(g_backup>flowpara->backColor.g)
					{
						if((g_backup-flowpara->backColor.g)>fade_step)
							g_backup-=fade_step;
						else
							g_backup=flowpara->backColor.g;
					}
					else if(g_backup<flowpara->backColor.g)
					{
						if(g_backup<(flowpara->backColor.g-fade_step))
							g_backup+=fade_step;
						else
							g_backup=flowpara->backColor.g;
					}

					if(b_backup>flowpara->backColor.b)
					{
						if((b_backup-flowpara->backColor.b)>fade_step)
							b_backup-=fade_step;
						else
							b_backup=flowpara->backColor.b;

					}
					else if(b_backup<flowpara->backColor.b)
					{
						if(b_backup<(flowpara->backColor.b-fade_step))
							b_backup+=fade_step;
						else
							b_backup=flowpara->backColor.b;
					}
				}
				else
				{


				#ifdef DESTINY_BRANCHGROUP_NUM
					//if(calcuate_fadelight_num_backup++>=DESTINY_BRANCHGROUP_NUM)
					if(++calcuate_fadelight_num_backup>=DESTINY_BRANCHGROUP_NUM)
					{
						calcuate_fadelight_num_backup=0;
						black_num_backup=0;

						r_backup=flowpara->frontColor.r;
						g_backup=flowpara->frontColor.g;
						b_backup=flowpara->frontColor.b;
					}
				#else
					if(black_num_backup++>=flowpara->empty_num)
					{
						black_num_backup=0;
						r_backup=flowpara->frontColor.r;
						g_backup=flowpara->frontColor.g;
						b_backup=flowpara->frontColor.b;
					}
				#endif
				}
			}
			else if(status_cnt1==9)
			{

		#if 1
				if(lgt_num_backup<W_MIXCOLOR_RAINFALL_W_N)
				{
					lgt_num_backup++;
					if(lgt_num_backup==W_MIXCOLOR_RAINFALL_W_N)
					{

						status_branch_cnt1=(MW_BRIGHT_MAX_NUM-1);
						rgbfadedir_backup=meteor_wave_bright_table[status_branch_cnt1];

						r_backup=BYTE2(flowpara->mixcolor_table[breath_rgb_index_backup]);
						g_backup=BYTE1(flowpara->mixcolor_table[breath_rgb_index_backup]);
						b_backup=BYTE0(flowpara->mixcolor_table[breath_rgb_index_backup]);

					}
					else
					{
						rgbfadedir_backup=255;
						r_backup=255;
						g_backup=255;
						b_backup=255;
					}

				}
				else if(status_branch_cnt1>0)
				{
					status_branch_cnt1--;
					rgbfadedir_backup=meteor_wave_bright_table[status_branch_cnt1];

					r_backup=BYTE2(flowpara->mixcolor_table[breath_rgb_index_backup]);
					g_backup=BYTE1(flowpara->mixcolor_table[breath_rgb_index_backup]);
					b_backup=BYTE0(flowpara->mixcolor_table[breath_rgb_index_backup]);
				}
				else
				{
					if(black_num_backup++>=(flowpara->empty_num))
					{
						black_num_backup=0;

						lgt_num_backup=0;
						rgbfadedir_backup=255;
						r_backup=255;
						g_backup=255;
						b_backup=255;

						if(breath_rgb_index_backup++>=flowpara->mixcolor_num)
							breath_rgb_index_backup=0;
					}
					else
						rgbfadedir_backup=0;
				}

		#else
	#ifdef	ONE_CHIP_DRIVE_THREE_LEDS
				if(lgt_num_backup<2)
				{
						lgt_num_backup++;
						rgbfadedir_backup=255;

						if(lgt_num_backup==2)
						{
							r_backup=BYTE2(flowpara->mixcolor_table[breath_rgb_index_backup]);
							g_backup=BYTE1(flowpara->mixcolor_table[breath_rgb_index_backup]);
							b_backup=BYTE0(flowpara->mixcolor_table[breath_rgb_index_backup]);
						}
						else
						{
							r_backup=255;
							g_backup=255;
							b_backup=255;
						}
				}
				else if(rgbfadedir_backup>5)
				{

				if(rgbfadedir_backup>150)
					rgbfadedir_backup -=50; //2-3
				else if(rgbfadedir_backup>30)
					rgbfadedir_backup -=30; //3-4
				else if(rgbfadedir_backup>10)
					rgbfadedir_backup -=10;  //2
				else
					rgbfadedir_backup -=5;

						//rgbfadedir_backup -=30;

					r_backup=BYTE2(flowpara->mixcolor_table[breath_rgb_index_backup]);
					g_backup=BYTE1(flowpara->mixcolor_table[breath_rgb_index_backup]);
					b_backup=BYTE0(flowpara->mixcolor_table[breath_rgb_index_backup]);

				}
	#else
				if(lgt_num_backup<2)
				{
						r_backup=255;
						g_backup=255;
						b_backup=255;

						lgt_num_backup++;
						rgbfadedir_backup=255;
				}
				else if(rgbfadedir_backup>2)
				{
					if(rgbfadedir_backup>150)
						rgbfadedir_backup -=20; //5
					else if(rgbfadedir_backup>50)
						rgbfadedir_backup -=10; //10
					else if(rgbfadedir_backup>10)
						rgbfadedir_backup -=5;  //10
					else
						rgbfadedir_backup -=2;

					//rgbfadedir_backup-=fade_step;
					r_backup=BYTE2(flowpara->mixcolor_table[breath_rgb_index_backup]);
					g_backup=BYTE1(flowpara->mixcolor_table[breath_rgb_index_backup]);
					b_backup=BYTE0(flowpara->mixcolor_table[breath_rgb_index_backup]);

				}
	#endif
				else
				{
					if(black_num_backup++>=(flowpara->empty_num-1))
					{
						lgt_num_backup=0;
						black_num_backup=0;
						rgbfadedir_backup=0;

						if(breath_rgb_index_backup++>=MAX_BREATHRGB_NUM)
						breath_rgb_index_backup=0;

					}
					else
						rgbfadedir_backup=0;
				}
	#endif
			}
			else if (status_cnt1==10)
			{
				 if(status_branch_cnt1>0)
				{
					status_branch_cnt1--;
					rgbfadedir_backup=meteor_wave_bright_table[status_branch_cnt1];

					r_backup=BYTE2(flowpara->mixcolor_table[breath_rgb_index_backup]);
					g_backup=BYTE1(flowpara->mixcolor_table[breath_rgb_index_backup]);
					b_backup=BYTE0(flowpara->mixcolor_table[breath_rgb_index_backup]);

				}
				else
				{
					if(black_num_backup++>=(flowpara->empty_num))
					{
						black_num_backup=0;
						rgbfadedir_backup=255;
						status_branch_cnt1=(MW_BRIGHT_MAX_NUM-1);

						if(breath_rgb_index_backup++>=flowpara->mixcolor_num)
							breath_rgb_index_backup=0;
						r_backup=BYTE2(flowpara->mixcolor_table[breath_rgb_index_backup]);
						g_backup=BYTE1(flowpara->mixcolor_table[breath_rgb_index_backup]);
						b_backup=BYTE0(flowpara->mixcolor_table[breath_rgb_index_backup]);
					}
					else
						rgbfadedir_backup=0;
				}

			}
			else if (status_cnt1==18)
			{
				u16 j =i%(A_REEL_CHIPNUM/2);
				u16 rell_n =(i/(A_REEL_CHIPNUM/2));
				u16 z =(i/(A_REEL_CHIPNUM/2))%2;

				if(z==0) // even num
				{
					// direction reverse

					 if(status_branch2_cnt1>0)
					{
						status_branch2_cnt1--;
						rgbfadedir_backup=meteor_wave_bright_table[status_branch2_cnt1];

						r_backup=BYTE2(flowpara->mixcolor_table[breath_rgb_index2_backup]);
						g_backup=BYTE1(flowpara->mixcolor_table[breath_rgb_index2_backup]);
						b_backup=BYTE0(flowpara->mixcolor_table[breath_rgb_index2_backup]);

					}
					else
					{
						if(black_num2_backup++>=(flowpara->empty_num))
						{
							black_num2_backup=0;
							rgbfadedir_backup=255;
							status_branch2_cnt1=(MW_BRIGHT_MAX_NUM-1);

							if(breath_rgb_index2_backup++>=flowpara->mixcolor_num)
								breath_rgb_index2_backup=0;
							r_backup=BYTE2(flowpara->mixcolor_table[breath_rgb_index2_backup]);
							g_backup=BYTE1(flowpara->mixcolor_table[breath_rgb_index2_backup]);
							b_backup=BYTE0(flowpara->mixcolor_table[breath_rgb_index2_backup]);
						}
						else
							rgbfadedir_backup=0;
					}

					SetPixelColor(rell_n*(A_REEL_CHIPNUM/2)+j, Color(r_backup*rgbfadedir_backup/255,g_backup*rgbfadedir_backup/255,b_backup*rgbfadedir_backup/255));
//					SetPixelColor(rell_n*(A_REEL_CHIPNUM/2)+((A_REEL_CHIPNUM/2)-j-1), Color(r_backup*rgbfadedir_backup/255,g_backup*rgbfadedir_backup/255,b_backup*rgbfadedir_backup/255));
				}
				else  // odd num
				{
					if(status_branch_cnt1>0)
					{
						status_branch_cnt1--;
						rgbfadedir_backup=meteor_wave_bright_table[status_branch_cnt1];

						r_backup=BYTE2(flowpara->mixcolor_table[breath_rgb_index_backup]);
						g_backup=BYTE1(flowpara->mixcolor_table[breath_rgb_index_backup]);
						b_backup=BYTE0(flowpara->mixcolor_table[breath_rgb_index_backup]);

					}
					else
					{
						if(black_num_backup++>=(flowpara->empty_num))
						{
							black_num_backup=0;
							rgbfadedir_backup=255;
							status_branch_cnt1=(MW_BRIGHT_MAX_NUM-1);

							if(breath_rgb_index_backup++>=flowpara->mixcolor_num)
								breath_rgb_index_backup=0;
							r_backup=BYTE2(flowpara->mixcolor_table[breath_rgb_index_backup]);
							g_backup=BYTE1(flowpara->mixcolor_table[breath_rgb_index_backup]);
							b_backup=BYTE0(flowpara->mixcolor_table[breath_rgb_index_backup]);
						}
						else
							rgbfadedir_backup=0;
					}
					SetPixelColor(rell_n*(A_REEL_CHIPNUM/2)+((A_REEL_CHIPNUM/2)-j-1), Color(r_backup*rgbfadedir_backup/255,g_backup*rgbfadedir_backup/255,b_backup*rgbfadedir_backup/255));
//					SetPixelColor(rell_n*(A_REEL_CHIPNUM/2)+j, Color(r_backup*rgbfadedir_backup/255,g_backup*rgbfadedir_backup/255,b_backup*rgbfadedir_backup/255));
				}
				fillcolor_neednot_extend =1;
			}
			else if(status_cnt1==11)
			{
				if(status_branch_cnt1<(MW_BRIGHT_MAX_NUM-1))
				{
					status_branch_cnt1++;
					rgbfadedir_backup=meteor_wave_bright_table[status_branch_cnt1];
					r_backup=BYTE2(flowpara->mixcolor_table[breath_rgb_index_backup]);
					g_backup=BYTE1(flowpara->mixcolor_table[breath_rgb_index_backup]);
					b_backup=BYTE0(flowpara->mixcolor_table[breath_rgb_index_backup]);
				}
				else
					status_cnt1=12;

			}
			else if(status_cnt1==12)
			{

				if(status_branch_cnt1>0)
				{

					status_branch_cnt1--;
					rgbfadedir_backup=meteor_wave_bright_table[status_branch_cnt1];

					r_backup=BYTE2(flowpara->mixcolor_table[breath_rgb_index_backup]);
					g_backup=BYTE1(flowpara->mixcolor_table[breath_rgb_index_backup]);
					b_backup=BYTE0(flowpara->mixcolor_table[breath_rgb_index_backup]);

				}
				else
				{
					if(black_num_backup++>=(flowpara->empty_num))
					{
						black_num_backup=0;
						status_cnt1=11;

						if(breath_rgb_index_backup++>=flowpara->mixcolor_num)
						breath_rgb_index_backup=0;

						r_backup=BYTE2(flowpara->mixcolor_table[breath_rgb_index_backup]);
						g_backup=BYTE1(flowpara->mixcolor_table[breath_rgb_index_backup]);
						b_backup=BYTE0(flowpara->mixcolor_table[breath_rgb_index_backup]);

					}
					else
						rgbfadedir_backup=0;
				}
			}

			if(fillcolor_neednot_extend==0)
			{
				if(flowpara->flowdirection_reverse)
					SetPixelColor(i, Color(r_backup*rgbfadedir_backup/255,g_backup*rgbfadedir_backup/255,b_backup*rgbfadedir_backup/255));
				else
					SetPixelColor(RGBLED_LED_NUM-1-i, Color(r_backup*rgbfadedir_backup/255,g_backup*rgbfadedir_backup/255,b_backup*rgbfadedir_backup/255));
			}
		}
/*
		for(u8 i_cnt=0;i_cnt<2;i_cnt++)
		{
			printf("rgb_led.led[%d].r=%d,g=%d,b=%d \n",i_cnt,rgb_led.led[i_cnt].r,rgb_led.led[i_cnt].r,rgb_led.led[i_cnt].r);
		}
*/
#ifdef NEW_FADEMODE_DRIVER_WAY
		if(spiLedControl.user_rhythm_type>SPEED_RHYTHM)
			return;
#endif
		if(flowpara->disable_datasend==0)
		{

			spileds_data_send(0);
			reset_delay(RESETTIME);
		}
	}

}



void spileds_flowing_set3(u8 LEDR,u8 LEDG,u8 LEDB,u8 flashtime,u16 t_num,u8 flowdirection_reverse,char*flowtype)
{
	static u8  rgbfadedir_backup=0;
	static u8 light_pos=0;
	static u8 flow_num=0;

	if(ms_scan_cnt==0)
	{
		ms_scan_cnt= flashtime;

	   if(status_cnt==2||status_cnt==3||status_cnt==4)
		{
			light_pos++;

			if(light_pos>=flow_num)
			{
				if(flow_num)
					flow_num--;
				else
					flow_num=t_num;

				light_pos=0;
			}
		}
		else
		{
			spiLedControl.led_r_buf=LEDR;
			spiLedControl.led_g_buf=LEDG;
			spiLedControl.led_b_buf=LEDB;

			if(strcmp(flowtype, "openflow") == 0)
				status_cnt=3;
			else if(strcmp(flowtype, "closeflow") == 0)
				status_cnt=4;
			else if(strcmp(flowtype, "singlewayflow") == 0)
				status_cnt=2;

			flow_num=t_num;
			light_pos=0;
		}

		for(u16 i = 0;i<RGBLED_LED_NUM;i++)
		{
			if(status_cnt==2)
			{
				if((i%t_num==light_pos)||(i%t_num>(flow_num-1)))
					rgbfadedir_backup=255;
				else
					rgbfadedir_backup=0;
			}
			else if(status_cnt==3)
			{

				u8 oddeven_num= (i/t_num)%2;
				u16 j= i%t_num;

				if(oddeven_num==0)
				{
					if (light_pos==(t_num-j)||((t_num-j)>(flow_num-1)))
						rgbfadedir_backup=255;
					else
						rgbfadedir_backup=0;
				}
				else
				{
					if((j==light_pos)||(j>(flow_num-1)))
						rgbfadedir_backup=255;
					else
						rgbfadedir_backup=0;
				}
			}
			else if(status_cnt==4)
			{

				u8 oddeven_num= (i/t_num)%2;
				u16 j= i%t_num;

				if(oddeven_num)
				{
					if(light_pos==(t_num-j)||((t_num-j)>(flow_num-1)))
						rgbfadedir_backup=255;
					else
						rgbfadedir_backup=0;
				}
				else
				{
					if((j==light_pos)||(j>(flow_num-1)))
						rgbfadedir_backup=255;
					else
						rgbfadedir_backup=0;
				}
			}


			if(flowdirection_reverse)
				SetPixelColor(RGBLED_LED_NUM-1-i, Color(spiLedControl.led_r_buf*rgbfadedir_backup/255,spiLedControl.led_g_buf*rgbfadedir_backup/255,spiLedControl.led_b_buf*rgbfadedir_backup/255));
			else
				SetPixelColor(i, Color(spiLedControl.led_r_buf*rgbfadedir_backup/255,spiLedControl.led_g_buf*rgbfadedir_backup/255,spiLedControl.led_b_buf*rgbfadedir_backup/255));
		}

#ifdef NEW_FADEMODE_DRIVER_WAY
		if(spiLedControl.user_rhythm_type>SPEED_RHYTHM)
			return;
#endif
		spileds_data_send(0);
		reset_delay(RESETTIME);

	}

}
#if 0
void spileds_flowing_set__(u8 LEDR,u8 LEDG,u8 LEDB,u8 flashtime,u16 t_num,u8 flowdirection_reverse,char*flowtype)
{
	static u8  rgbfadedir_backup=0;
	static u8 light_pos=0;
	static u8 flow_num=0;

	if(ms_scan_cnt==0)
	{
		ms_scan_cnt= flashtime;

	   if(status_cnt==2||status_cnt==3||status_cnt==4)
		{
			light_pos++;

			if(light_pos>=flow_num)
			{
				if(flow_num)
					flow_num--;
				else
					flow_num=t_num;

				light_pos=0;
			}
		}
		else
		{
			spiLedControl.led_r_buf=LEDR;
			spiLedControl.led_g_buf=LEDG;
			spiLedControl.led_b_buf=LEDB;

			if(strcmp(flowtype, "openflow") == 0)
				status_cnt=3;
			else if(strcmp(flowtype, "closeflow") == 0)
				status_cnt=4;
			else if(strcmp(flowtype, "singlewayflow") == 0)
				status_cnt=2;

			flow_num=t_num;
			light_pos=0;
		}

		for(u16 i = 0;i<RGBLED_LED_NUM;i++)
		{
			if(status_cnt==3)
			{

				u8 oddeven_num= (i/t_num)%2;
				u16 j= i%t_num;

				if(oddeven_num==0)
				{
					rgbfadedir_backup=meteor_wave_bright_table[status_branch_cnt];


				}
				else
				{
					if(j<position)
					{
						status_branch_cnt++
						rgbfadedir_backup =meteor_wave_bright_table[status_branch_cnt];
					}
				}
			}

			if(flowdirection_reverse)
				SetPixelColor(RGBLED_LED_NUM-1-i, Color(spiLedControl.led_r_buf*rgbfadedir_backup/255,spiLedControl.led_g_buf*rgbfadedir_backup/255,spiLedControl.led_b_buf*rgbfadedir_backup/255));
			else
				SetPixelColor(i, Color(spiLedControl.led_r_buf*rgbfadedir_backup/255,spiLedControl.led_g_buf*rgbfadedir_backup/255,spiLedControl.led_b_buf*rgbfadedir_backup/255));
		}

		spileds_data_send(0);
		reset_delay(RESETTIME);

	}

}
#endif


void spileds_flowing_set4(u8 LEDR,u8 LEDG,u8 LEDB,u8 flashtime,u8 f_step,u8 emptynum,char * flow_type,u8 flowdirection_reverse,SPIUPDATE_WAY immediately_send_flag)
{
	static u8  rgbfadedir_backup=0;
	static u8  black_num_backup=0;
	static u8  black_num=0;

	if (ms_scan_cnt==0)
	{
		ms_scan_cnt= flashtime;
		fade_step=f_step;

		if(status_cnt==1)
		{
			if(status_branch_cnt<(MW_BRIGHT_MAX_NUM-1))
			{
				status_branch_cnt++;
				rgbfadedir=meteor_wave_bright_table[status_branch_cnt];
			}
			else
				status_cnt=2;

		}
		else if(status_cnt==2)
		{

			if(status_branch_cnt>0)
			{

				status_branch_cnt--;
				rgbfadedir=meteor_wave_bright_table[status_branch_cnt];
			}
			else
			{
				if(black_num++>=(emptynum))
				{
					black_num=0;
					status_cnt=1;
					rgbfadedir=meteor_wave_bright_table[status_branch_cnt];
				}
				else
					rgbfadedir=0;
			}
		}
		else if(status_cnt==3)
		{
			if(status_branch_cnt>0)
			{

				status_branch_cnt--;
				rgbfadedir=meteor_wave_bright_table[status_branch_cnt];
			}
			else
			{
				if(black_num++>=(emptynum))
				{
					black_num=0;
					rgbfadedir=255;
					status_branch_cnt=(MW_BRIGHT_MAX_NUM-1);
				}
				else
					rgbfadedir=0;
			}

		}
		else
		{

			spiLedControl.led_r_buf=LEDR;
			spiLedControl.led_g_buf=LEDG;
			spiLedControl.led_b_buf=LEDB;
			if(strcmp(flow_type, "wave") == 0)
			{
				rgbfadedir =0;
				status_cnt=1;
				status_branch_cnt=0;
			}
			else
			{
				rgbfadedir =255;
				status_cnt=3;
				status_branch_cnt=(MW_BRIGHT_MAX_NUM-1);
			}
		}

		rgbfadedir_backup=rgbfadedir;
		black_num_backup=black_num;

		status_cnt1=status_cnt;
		status_branch_cnt1=status_branch_cnt;

		for(u16 i = 0;i<RGBLED_LED_NUM;i++)
		{
			if(status_cnt1==1)
			{
				if(status_branch_cnt1<(MW_BRIGHT_MAX_NUM-1))
				{
					status_branch_cnt1++;
					rgbfadedir_backup=meteor_wave_bright_table[status_branch_cnt1];
				}
				else
					status_cnt1=2;

			}
			else if(status_cnt1==2)
			{

				if(status_branch_cnt1>0)
				{
					status_branch_cnt1--;
					rgbfadedir_backup=meteor_wave_bright_table[status_branch_cnt1];
				}
				else
				{
					if(black_num_backup++>=(emptynum))
					{
						black_num_backup=0;
						status_cnt1=1;
					}
					else
						rgbfadedir_backup=0;
				}
			}
			else if(status_cnt1==3)
			{

				if(status_branch_cnt1>0)
				{

					status_branch_cnt1--;
					rgbfadedir_backup=meteor_wave_bright_table[status_branch_cnt1];
				}
				else
				{

					if(black_num_backup++>=(emptynum))
					{
						black_num_backup=0;
						rgbfadedir_backup=255;
						status_branch_cnt1=(MW_BRIGHT_MAX_NUM-1);
					}
					else
						rgbfadedir_backup=0;
				}
			}

			if(flowdirection_reverse)
				SetPixelColor(i, Color(spiLedControl.led_r_buf*rgbfadedir_backup/255,spiLedControl.led_g_buf*rgbfadedir_backup/255,spiLedControl.led_b_buf*rgbfadedir_backup/255));
			else
				SetPixelColor(RGBLED_LED_NUM-1-i, Color(spiLedControl.led_r_buf*rgbfadedir_backup/255,spiLedControl.led_g_buf*rgbfadedir_backup/255,spiLedControl.led_b_buf*rgbfadedir_backup/255));

		}

#ifdef NEW_FADEMODE_DRIVER_WAY
		if(spiLedControl.user_rhythm_type>SPEED_RHYTHM)
			return;
#endif

		if(immediately_send_flag)
		{
			spileds_data_send(0);
	//	reset_delay(RESETTIME);
		}

	}

}


void spileds_flowing_set1(u8 LEDR,u8 LEDG,u8 LEDB,u8 flashtime,u8 f_step,u8 emptynum,char * flow_type,u8 flowdirection_reverse)
{
	static u8  rgbfadedir_backup=0;
	static u8  black_num_backup=0;
	static u8  black_num=0;

	if (ms_scan_cnt==0)
	{
		ms_scan_cnt= flashtime;
		fade_step=f_step;

		if(status_cnt==1)
		{

			if(rgbfadedir<(255-fade_step))
				rgbfadedir+=fade_step;
			else
				status_cnt=2;
		}
		else if(status_cnt==2)
		{

			if((rgbfadedir>fade_step))//&&(rgbfadedir>30))
				rgbfadedir-=fade_step;
			else
			{

				//if(black_num++>=emptynum)
				if(black_num++>=(emptynum-1))
				{
					black_num=0;
					status_cnt=1;
				}
				else
					rgbfadedir=0;
			}
		}
		else if(status_cnt==3)
		{
		#if 0
			if((rgbfadedir>fade_step))
			{
				rgbfadedir-=fade_step;
			}
		#elif defined(ONE_CHIP_DRIVE_THREE_LEDS)
			if((rgbfadedir>5))
			{
				if(rgbfadedir>150)
					rgbfadedir -=50; //2-3
				else if(rgbfadedir>30)
					rgbfadedir -=30; //3-4
				else if(rgbfadedir>10)
					rgbfadedir -=10;  //2
				else
					rgbfadedir -=5;
			}
		#else
			if((rgbfadedir>2))
			{
				if(rgbfadedir>150)
					rgbfadedir -=20; //5
				else if(rgbfadedir>50)
					rgbfadedir -=10; //10
				else if(rgbfadedir>10)
					rgbfadedir -=5;  //10
				else
					rgbfadedir -=2;
			}
		#endif
			else
			{

				if(black_num++>=(emptynum))
				{
					black_num=0;
					rgbfadedir=255;
				}
				else
					rgbfadedir=0;
			}


		}
		else
		{


			spiLedControl.led_r_buf=LEDR;
			spiLedControl.led_g_buf=LEDG;
			spiLedControl.led_b_buf=LEDB;
			if(strcmp(flow_type, "wave") == 0)
			{
				rgbfadedir =0;
				status_cnt=1;

			}
			else
			{

				rgbfadedir =255;
				status_cnt=3;
			}
		}

		rgbfadedir_backup=rgbfadedir;
		black_num_backup=black_num;


		status_cnt1=status_cnt;


		for(u16 i = 0;i<RGBLED_LED_NUM;i++)
		{

			if(status_cnt1==1)
			{
				if(rgbfadedir_backup<(255-fade_step))
					rgbfadedir_backup+=fade_step;
				else
					status_cnt1=2;
			}
			else if(status_cnt1==2)
			{

				if(rgbfadedir_backup>fade_step)
					rgbfadedir_backup-=fade_step;
				else
				{
					//if(black_num_backup++>=emptynum)

					if(black_num_backup++>=(emptynum-1))
					{
						black_num_backup=0;
						status_cnt1=1;

					}
					else
						rgbfadedir_backup=0;
				}
			}
			else if(status_cnt1==3)
			{
			#if 0
				if(rgbfadedir_backup>fade_step)
				{
					rgbfadedir_backup-=fade_step;
				}
			#elif defined(ONE_CHIP_DRIVE_THREE_LEDS)
				if((rgbfadedir_backup>5))
				{
					if(rgbfadedir_backup>150)
						rgbfadedir_backup -=50; //2-3
					else if(rgbfadedir_backup>30)
						rgbfadedir_backup -=30; //3-4
					else if(rgbfadedir_backup>10)
						rgbfadedir_backup -=10;  //2
					else
						rgbfadedir_backup -=5;
				}
			#else
				if(rgbfadedir_backup>2)
				{
					if(rgbfadedir_backup>150)
						rgbfadedir_backup -=20; //5
					else if(rgbfadedir_backup>50)
						rgbfadedir_backup -=10; //10
					else if(rgbfadedir_backup>10)
						rgbfadedir_backup -=5;  //10
					else
						rgbfadedir_backup -=2;
				}
			#endif
				else
				{

					if(black_num_backup++>=(emptynum))
					{
						black_num_backup=0;
						rgbfadedir_backup=255;
					}
					else
						rgbfadedir_backup=0;
				}
			}

			if(flowdirection_reverse)
				SetPixelColor(i, Color(spiLedControl.led_r_buf*rgbfadedir_backup/255,spiLedControl.led_g_buf*rgbfadedir_backup/255,spiLedControl.led_b_buf*rgbfadedir_backup/255));
			else
				SetPixelColor(RGBLED_LED_NUM-1-i, Color(spiLedControl.led_r_buf*rgbfadedir_backup/255,spiLedControl.led_g_buf*rgbfadedir_backup/255,spiLedControl.led_b_buf*rgbfadedir_backup/255));

		}
#ifdef NEW_FADEMODE_DRIVER_WAY
			if(spiLedControl.user_rhythm_type>SPEED_RHYTHM)
			return;
#endif
		spileds_data_send(0);
		reset_delay(RESETTIME);
	}

}


void spileds_mixcolor_flowing_set(u8 time,u8 f_step,char * flow_type,u8 flowdirection_reverse)
{
	static u8  rgbfadedir_backup=0;
	static u8  breath_rgb_index_backup=0;

	if (ms_scan_cnt==0)
	{
		ms_scan_cnt= time;
		fade_step=f_step;
		if(status_cnt==1)
		{
			if(rgbfadedir<(255-fade_step))
				rgbfadedir+=fade_step;
			else
				status_cnt=2;
		}
		else if(status_cnt==2)
		{

			if(rgbfadedir>fade_step)
				rgbfadedir-=fade_step;
			else
			{

				if(strcmp(flow_type, "wave") == 0)
					status_cnt=1;
				else if(strcmp(flow_type, "rainfall") == 0)
					rgbfadedir=255;

				if(breath_rgb_index++>=MAX_BREATHRGB_NUM)
					breath_rgb_index=0;

				//printf("-------------breath_rgb_index=%d \n",breath_rgb_index);

			}
		}
		else
		{
			breath_rgb_index=0;
			rgbfadedir =255;
			status_cnt=2;

			//rgbfadedir =0;
			//status_cnt=1;
		}

		rgbfadedir_backup=rgbfadedir;

		breath_rgb_index_backup=breath_rgb_index;

		spiLedControl.led_r_buf=BYTE2(BREATH_RGB_TABLE[breath_rgb_index]);
		spiLedControl.led_g_buf=BYTE1(BREATH_RGB_TABLE[breath_rgb_index]);
		spiLedControl.led_b_buf=BYTE0(BREATH_RGB_TABLE[breath_rgb_index]);

		if(status_cnt==2)
			status_cnt1=2;
		else
			status_cnt1=1;


		for(u16 i = 0;i<RGBLED_LED_NUM;i++)
		{

			if(status_cnt1==1)
			{
				if(rgbfadedir_backup<(255-fade_step))
					rgbfadedir_backup+=fade_step;
				else
					status_cnt1=2;
			}
			else if(status_cnt1==2)
			{

				if(rgbfadedir_backup>fade_step)
					rgbfadedir_backup-=fade_step;
				else
				{
					if(strcmp(flow_type, "wave") == 0)
						status_cnt1=1;
					else if(strcmp(flow_type, "rainfall") == 0)
						rgbfadedir_backup=255;

					if(breath_rgb_index_backup++>=MAX_BREATHRGB_NUM)
					breath_rgb_index_backup=0;

					spiLedControl.led_r_buf=BYTE2(BREATH_RGB_TABLE[breath_rgb_index_backup]);
					spiLedControl.led_g_buf=BYTE1(BREATH_RGB_TABLE[breath_rgb_index_backup]);
					spiLedControl.led_b_buf=BYTE0(BREATH_RGB_TABLE[breath_rgb_index_backup]);

				}
			}


			if(flowdirection_reverse)
				SetPixelColor(i, Color(spiLedControl.led_r_buf*rgbfadedir_backup/255,spiLedControl.led_g_buf*rgbfadedir_backup/255,spiLedControl.led_b_buf*rgbfadedir_backup/255));
			else
				SetPixelColor(RGBLED_LED_NUM-1-i, Color(spiLedControl.led_r_buf*rgbfadedir_backup/255,spiLedControl.led_g_buf*rgbfadedir_backup/255,spiLedControl.led_b_buf*rgbfadedir_backup/255));

		}

#ifdef NEW_FADEMODE_DRIVER_WAY
		if(spiLedControl.user_rhythm_type>SPEED_RHYTHM)
			return;
#endif
		spileds_data_send(0);
		reset_delay(RESETTIME);
	}

}


void filter_speedrhythm_mode(spiled_fademode_e mode)
{
	if(mode<SPILEDS_RAINBOW_DOUBLE_WAY_FADE||mode>SPILEDS_METEOR_FLOWING)
	{
		if(get_whether_speedrhythm())
		{
			clear_speed_rhythm_flag();
		}


	}

	#if defined(WS_PWR01)
	else
		set_speed_rhythm_flag(1);
	#endif
}


u8 spispecifymode_table[3]={0};






void spileds_singlecolor_bright_set(u8 bright) //immediately
{
	spiLedControl.led_bright =bright;
	spileds_color_update(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf);

}

void spileds_color_change(void)
{
	spiLedControl.led_r_buf=BYTE2(BREATH_RGB_TABLE[breath_rgb_index]);
	spiLedControl.led_g_buf=BYTE1(BREATH_RGB_TABLE[breath_rgb_index]);
	spiLedControl.led_b_buf=BYTE0(BREATH_RGB_TABLE[breath_rgb_index]);


	if(++breath_rgb_index>=MAX_BREATHRGB_NUM)
	{
		breath_rgb_index=0;
	}

	//if(spiLedControl.led_sounds_sensitivity<10)
	//	spileds_singlecolor_bright_set(10);
//	else
		spileds_singlecolor_bright_set(spiled_userbright_table[spiLedControl.ledbrigt_userindex]);

}

void spileds_color_run(void)
{
	static u8	Colorfadedir=0;
	Colorfadedir++;
	if(Colorfadedir>MAX_BREATHRGB_NUM)
	Colorfadedir=0;
	spiLedControl.led_r_buf=BYTE2(BREATH_RGB_TABLE[Colorfadedir]);
	spiLedControl.led_g_buf=BYTE1(BREATH_RGB_TABLE[Colorfadedir]);
	spiLedControl.led_b_buf=BYTE0(BREATH_RGB_TABLE[Colorfadedir]);

	spileds_color_update(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf);
}

u32 menergy_cache=0;
u32 menergy_value=0;
//extern u32 get_mic_energy(void);
extern int byle_get_lib_mic_energy(void);
extern int audio_dac_energy_get(void);

u32 get_spirgb_energy(void)
	{
			u32 en_value=0;
			if(gVar.is_audio_on)
			{
				return audio_dac_energy_get();

			}
			else
				{

				en_value =byle_get_lib_mic_energy();

				}
			return en_value ;
	}

#ifndef OPEN_CLOSE_SENSOR_MLTIPLE
#define  OPEN_CLOSE_SENSOR_MLTIPLE 1
#endif


 extern spi_rgb_parameter  spiLedparameter;

void spiLedparameter_int(void)
{
	spiLedparameter.max_sample_value=30800;

	spiLedparameter.a_reel_chip_num=A_REEL_CHIPNUM;
	spiLedparameter.rgb_led_num=RGBLED_LED_NUM;
	spiLedparameter.top_seror_chip_num=TOP_SENOR_CHIPNUM;
	spiLedparameter.seror_chip_num=SENOR_CHIPNUM;
	spiLedparameter.bright_num_detect_speed=BRIGHTNUM_CHANGE_DETECT_SPEED;
	spiLedparameter.open_close_sensor_mltilpe=OPEN_CLOSE_SENSOR_MLTIPLE;


}


#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)



SPILEDS_SEQUENCE  customspileds_sequence;


u32 custom_color_table[MAX_CUSTOM_COLOR_NUM]={0};

CUSTOM_LEDMODE_INFO  custom_spiledmode_info;
//CUSTOM_LEDMODE_INFO  custom_spiledmode_table[MAX_CUSTOMMODE_NUM]={0};
CUSTOM_LEDMODE_INFO  default_spiledmode_table[MAX_DEFAULT_MODENUM]={0};


const u32 DEFAULT_LEDMODE_MIXRGB_TABLE[8]  =
{
	0Xff0000, //red
	0X00FF00, //green
	0X0000ff, //blue
	0X00FFFF, //cyan
	0XFF00FF, //purple
	0XFFFF00, //orange
	0XCFCFCF, //pink
	0XDF6BDF,
};


u8 check_id_exist_defaulttable(u8 mode_id)
{
	u8 position =0;

	for(u8 i=0; i<MAX_DEFAULT_MODENUM; i++)
	{
		if((default_spiledmode_table[i].index==mode_id)&&default_spiledmode_table[i].enable)
		{
			position= i+1;
			break;
		}
	}
	return position;
}


u8 search_list_emptyposition(void)
{
	u8 position =0;
	for(u8 i=0; i< MAX_CUSTOMMODE_NUM;i++)
	{
		if(0==customspileds_sequence.modes_table[i].enable) // if empty  save data
		{
			position = i+1;
			break;
		}
	}

	return position ;
}


u8 check_modeid_alreadyexist(u8 mode_id)
{
	u8 position =0;

	for(u8 i=0; i<customspileds_sequence.list_length; i++)
	{
		if((customspileds_sequence.modes_table[i].index==mode_id)&&customspileds_sequence.modes_table[i].enable)
		{
			position= i+1;
			break;
		}
	}

	return position;
}

u8 delete_list_item( u8 mode_id )
{
	u8 delete_postion=0;

	CUSTOM_LEDMODE_INFO cache_table[MAX_CUSTOMMODE_NUM]={0};

	delete_postion=check_modeid_alreadyexist(mode_id);

	if(delete_postion)
	{
		u8 index= delete_postion-1;

		if(index>0)
			memcpy(cache_table,customspileds_sequence.modes_table,index*sizeof(CUSTOM_LEDMODE_INFO));

		memcpy(&cache_table[index],&customspileds_sequence.modes_table[index+1],(customspileds_sequence.list_length-(index+1))*sizeof(CUSTOM_LEDMODE_INFO));

		memcpy(customspileds_sequence.modes_table,cache_table,sizeof(cache_table));

		customspileds_sequence.list_length--;

		printf("already delete position %d \n",delete_postion);

		for(u8 i=0;i<customspileds_sequence.list_length;i++)
		{
			printf("customspileds_sequence.modestable[%d]:enable=%d name=%s,modeid=%d \n",i,customspileds_sequence.modes_table[i].enable,customspileds_sequence.modes_table[i].modeName,customspileds_sequence.modes_table[i].index);
		}

	}
	else
	{
		printf("mode_id  isn't exist \n");

	}
	return delete_postion;
}

u8 insert_list_tail(CUSTOM_LEDMODE_INFO mode_info)
{
	u8 position_index =0;

	if(customspileds_sequence.list_length<MAX_CUSTOMMODE_NUM)
	{

		position_index=search_list_emptyposition();

		if(position_index)
		{
			memcpy(&customspileds_sequence.modes_table[position_index-1],&mode_info,sizeof(CUSTOM_LEDMODE_INFO));
			customspileds_sequence.list_length++;
		}
	}
	else
	{
		printf("custom_ledspi_list is full \n");
	}

	return position_index;

}

u8 save_modify_to_list(CUSTOM_LEDMODE_INFO mode_info)
{
	u8 location =0;

	location=check_modeid_alreadyexist(mode_info.index);

	if(location)
	{
		memcpy(&customspileds_sequence.modes_table[location-1],&mode_info,sizeof(CUSTOM_LEDMODE_INFO));
		printf("modify customspileds_sequence.table[%d] \n ",location-1);
	}
	else
	{
		location=insert_list_tail(mode_info);
		if(location)
		printf("insert_list customspileds_sequence.table[%d] \n ",location-1);
	}

	return location;
}


#define  DEFAULT_NAME "default%d"
//extern int snprintf(char *buf, unsigned long size, const char *fmt, ...);
void default_ledmode_init_process(void)
{
	u8 table_index=0;
	//char str[30]={0};


	//mixcolor_breath  //  "自动循环"
	default_spiledmode_table[table_index].index=table_index+4;  // start to 4
	default_spiledmode_table[table_index].enable=1;
	default_spiledmode_table[table_index].type=SPILEDS_USER_MODE_AUTO_SWITCH;
	default_spiledmode_table[table_index].flow_way=NORMAL_DIRECTION;
	default_spiledmode_table[table_index].bright=MAX_BRIGHT;
	default_spiledmode_table[table_index].speed=17;
	default_spiledmode_table[table_index].color_num=8;
	default_spiledmode_table[table_index].colornum_modify_allowable=0;
	//default_spiledmode_table[table_index].color_table=DEFAULT_LEDMODE_MIXRGB_TABLE;
	memcpy(default_spiledmode_table[table_index].color_table,DEFAULT_LEDMODE_MIXRGB_TABLE,default_spiledmode_table[table_index].color_num*4);

	strcpy(default_spiledmode_table[table_index].modeName,"自动循环");
	default_spiledmode_table[table_index].name_length = strlen("自动循环");


	table_index=table_index+1;
	//mixcolor_breath  //  混色呼吸
	default_spiledmode_table[table_index].index=table_index+4;  // start to 4
	default_spiledmode_table[table_index].enable=1;
	default_spiledmode_table[table_index].type=SPILEDS_USER_MIXCOLOR_SLOW_BREATH;
	default_spiledmode_table[table_index].flow_way=NORMAL_DIRECTION;
	default_spiledmode_table[table_index].bright=MAX_BRIGHT;
	default_spiledmode_table[table_index].speed=17;
	default_spiledmode_table[table_index].color_num=8;
	default_spiledmode_table[table_index].colornum_modify_allowable=1;
	//default_spiledmode_table[table_index].color_table=DEFAULT_LEDMODE_MIXRGB_TABLE;
	memcpy(default_spiledmode_table[table_index].color_table,DEFAULT_LEDMODE_MIXRGB_TABLE,default_spiledmode_table[table_index].color_num*4);

	strcpy(default_spiledmode_table[table_index].modeName,"多彩呼吸");
	default_spiledmode_table[table_index].name_length = strlen("多彩呼吸");

#if 1
	//fantasy_fade			// 幻彩渐变
	table_index=table_index+1;
	default_spiledmode_table[table_index].index=table_index+4;
	default_spiledmode_table[table_index].enable=1;
	default_spiledmode_table[table_index].type=SPILEDS_RAINBOW_DOUBLE_WAY_FADE;
	default_spiledmode_table[table_index].flow_way=NORMAL_DIRECTION;
	default_spiledmode_table[table_index].bright=MAX_BRIGHT;
	default_spiledmode_table[table_index].speed=SPI_FADEMODE_SPEED_DEFAULT;
	default_spiledmode_table[table_index].color_num=0;
	default_spiledmode_table[table_index].colornum_modify_allowable=0;
	//memcpy(default_spiledmode_table[table_index].color_table,DEFAULT_LEDMODE_MIXRGB_TABLE,default_spiledmode_table[table_index].color_num);

	//default_spiledmode_table[table_index].color_num=1;
	//default_spiledmode_table[table_index].color_table[0]=0X00FF00;  //green
#if 0
	snprintf(default_spiledmode_table[table_index].modeName, 24, DEFAULT_NAME, table_index);
	default_spiledmode_table[table_index].name_length=strlen(default_spiledmode_table[table_index].modeName);
	printf("default_spiledmode_table[%d]_length=%d_name=%s \n",table_index,default_spiledmode_table[table_index].name_length,default_spiledmode_table[table_index].modeName);
#else
	strcpy(default_spiledmode_table[table_index].modeName,"幻彩渐变");

	default_spiledmode_table[table_index].name_length = strlen("幻彩渐变");
#endif
#endif

	table_index=table_index+1;
	//w+mixcolor_rainflow  //  头白混色扫尾
	default_spiledmode_table[table_index].index=table_index+4;  // start to 4
	default_spiledmode_table[table_index].enable=1;
	default_spiledmode_table[table_index].type=SPILEDS_USER_W_MIXCOLOR_RAINFALL_FLOWING_FADE;
	default_spiledmode_table[table_index].flow_way=NORMAL_DIRECTION;
	default_spiledmode_table[table_index].bright=MAX_BRIGHT;
	default_spiledmode_table[table_index].speed=SPI_FADEMODE_SPEED_DEFAULT;
	default_spiledmode_table[table_index].color_num=8;
	default_spiledmode_table[table_index].colornum_modify_allowable=1;
	//default_spiledmode_table[table_index].color_table=DEFAULT_LEDMODE_MIXRGB_TABLE;

	memcpy(default_spiledmode_table[table_index].color_table,DEFAULT_LEDMODE_MIXRGB_TABLE,default_spiledmode_table[table_index].color_num*4);

	//sprintf(str, DEFAULT_NAME, table_index);

#if 0
	snprintf(default_spiledmode_table[table_index].modeName, 24, DEFAULT_NAME, table_index);
	default_spiledmode_table[table_index].name_length=strlen(default_spiledmode_table[table_index].modeName);
	printf("default_spiledmode_table[%d]_length=%d_name=%s \n",table_index,default_spiledmode_table[table_index].name_length,default_spiledmode_table[table_index].modeName);
#else
	strcpy(default_spiledmode_table[table_index].modeName,"头白混色扫尾");

	default_spiledmode_table[table_index].name_length = strlen("头白混色扫尾");
#endif
	//mixcolor_rainflow	//  混色流星扫尾
#if 0
	table_index=table_index+1;
	default_spiledmode_table[table_index].index=table_index;
	default_spiledmode_table[table_index].enable=1;
	default_spiledmode_table[table_index].type=SPILEDS_USER_W_MIXCOLOR_RAINFALL_FLOWING_FADE;
	default_spiledmode_table[table_index].flow_way=NORMAL_DIRECTION;
	default_spiledmode_table[table_index].bright=MAX_BRIGHT;
	default_spiledmode_table[table_index].speed=SPI_FADEMODE_SPEED_DEFAULT;
	default_spiledmode_table[table_index].color_num=8;
	default_spiledmode_table[table_index].color_table=DEFAULT_LEDMODE_MIXRGB_TABLE;
#endif

	//singlecolor_rainflow   //  单色流星扫尾
	table_index=table_index+1;
	default_spiledmode_table[table_index].index=table_index+4;
	default_spiledmode_table[table_index].enable=1;
	default_spiledmode_table[table_index].type=SPILEDS_USER_BLANK_FLOWING_FADE;
	default_spiledmode_table[table_index].flow_way=NORMAL_DIRECTION;
	default_spiledmode_table[table_index].bright=MAX_BRIGHT;
	default_spiledmode_table[table_index].speed=SPI_FADEMODE_SPEED_DEFAULT;
	default_spiledmode_table[table_index].color_num=1;
	default_spiledmode_table[table_index].colornum_modify_allowable=0;
	default_spiledmode_table[table_index].color_table[0]=0XFF00FF;  //purple

#if 0
	snprintf(char * buf, unsigned long size, const char * fmt,...)(default_spiledmode_table[table_index].modeName, 24, DEFAULT_NAME, table_index);
	default_spiledmode_table[table_index].name_length=strlen(default_spiledmode_table[table_index].modeName);
	printf("default_spiledmode_table[%d]_length=%d_name=%s \n",table_index,default_spiledmode_table[table_index].name_length,default_spiledmode_table[table_index].modeName);
#else
	strcpy(default_spiledmode_table[table_index].modeName,"单色流星扫尾");

	default_spiledmode_table[table_index].name_length = strlen("单色流星扫尾");

#endif

	//mixcolor_waveflow    // 混色追光
	table_index=table_index+1;
	default_spiledmode_table[table_index].index=table_index+4;
	default_spiledmode_table[table_index].enable=1;
	default_spiledmode_table[table_index].type=SPILEDS_USER_MIXCOLOR_WAVE_FLOWING_FADE;
	default_spiledmode_table[table_index].flow_way=NORMAL_DIRECTION;
	default_spiledmode_table[table_index].bright=MAX_BRIGHT;
	default_spiledmode_table[table_index].speed=SPI_FADEMODE_SPEED_DEFAULT;
	default_spiledmode_table[table_index].color_num=8;
	default_spiledmode_table[table_index].colornum_modify_allowable=1;
	memcpy(default_spiledmode_table[table_index].color_table,DEFAULT_LEDMODE_MIXRGB_TABLE,default_spiledmode_table[table_index].color_num*4);

#if 0
	snprintf(default_spiledmode_table[table_index].modeName, 24, DEFAULT_NAME, table_index);
	default_spiledmode_table[table_index].name_length=strlen(default_spiledmode_table[table_index].modeName);
	printf("default_spiledmode_table[%d]_length=%d_name=%s \n",table_index,default_spiledmode_table[table_index].name_length,default_spiledmode_table[table_index].modeName);
#else
	strcpy(default_spiledmode_table[table_index].modeName,"混色追光");

	default_spiledmode_table[table_index].name_length = strlen("混色追光");
#endif

	//singlecolor_waveflow // 单色追光
	table_index=table_index+1;
	default_spiledmode_table[table_index].index=table_index+4;
	default_spiledmode_table[table_index].enable=1;
	default_spiledmode_table[table_index].type=SPILEDS_USER_WAVE_FLOWING_FADE;
	default_spiledmode_table[table_index].flow_way=NORMAL_DIRECTION;
	default_spiledmode_table[table_index].bright=MAX_BRIGHT;
	default_spiledmode_table[table_index].speed=SPI_FADEMODE_SPEED_DEFAULT;
	default_spiledmode_table[table_index].color_num=1;
	default_spiledmode_table[table_index].colornum_modify_allowable=0;
	default_spiledmode_table[table_index].color_table[0]=0X00FFFF;   //cyan
	printf("default_spiledmode_table[table_index].color_table R=%d,G=%d,B=%d",BYTE2(default_spiledmode_table[table_index].color_table[0]),BYTE1(default_spiledmode_table[table_index].color_table[0]),BYTE0(default_spiledmode_table[table_index].color_table[0]));
#if 0
	snprintf(default_spiledmode_table[table_index].modeName, 24, DEFAULT_NAME, table_index);
	default_spiledmode_table[table_index].name_length=strlen(default_spiledmode_table[table_index].modeName);
	printf("default_spiledmode_table[%d]_length=%d_name=%s \n",table_index,default_spiledmode_table[table_index].name_length,default_spiledmode_table[table_index].modeName);
#else
	strcpy(default_spiledmode_table[table_index].modeName,"单色追光");

	default_spiledmode_table[table_index].name_length = strlen("单色追光");
#endif
	//mixcolor_running     // 混色跑马
	table_index=table_index+1;
	default_spiledmode_table[table_index].index=table_index+4;
	default_spiledmode_table[table_index].enable=1;
	default_spiledmode_table[table_index].type=SPILEDS_USER_MIXCOLOR_FLOWING_NO_FADE;
	default_spiledmode_table[table_index].flow_way=NORMAL_DIRECTION;
	default_spiledmode_table[table_index].bright=MAX_BRIGHT;
	default_spiledmode_table[table_index].speed=SPI_FADEMODE_SPEED_DEFAULT;
	default_spiledmode_table[table_index].color_num=8;
	default_spiledmode_table[table_index].colornum_modify_allowable=1;
	memcpy(default_spiledmode_table[table_index].color_table,DEFAULT_LEDMODE_MIXRGB_TABLE,default_spiledmode_table[table_index].color_num*4);
#if 0
	snprintf(default_spiledmode_table[table_index].modeName, 24, DEFAULT_NAME, table_index);
	default_spiledmode_table[table_index].name_length=strlen(default_spiledmode_table[table_index].modeName);
	printf("default_spiledmode_table[%d]_length=%d_name=%s \n",table_index,default_spiledmode_table[table_index].name_length,default_spiledmode_table[table_index].modeName);
#else
	strcpy(default_spiledmode_table[table_index].modeName,"混色跑马");

	default_spiledmode_table[table_index].name_length = strlen("混色跑马");
#endif

	//w+color+w_running    // 首尾白色中间单色跑马
	table_index=table_index+1;
	default_spiledmode_table[table_index].index=table_index+4;
	default_spiledmode_table[table_index].enable=1;
	default_spiledmode_table[table_index].type=SPILEDS_W_USER_W_FLOWING_NO_FADE;
	default_spiledmode_table[table_index].flow_way=NORMAL_DIRECTION;
	default_spiledmode_table[table_index].bright=MAX_BRIGHT;
	default_spiledmode_table[table_index].speed=SPI_FADEMODE_SPEED_DEFAULT;
	default_spiledmode_table[table_index].color_num=1;
	default_spiledmode_table[table_index].colornum_modify_allowable=0;
	default_spiledmode_table[table_index].color_table[0]=0XFF00FF;  //purple
#if 0
	snprintf(default_spiledmode_table[table_index].modeName, 24, DEFAULT_NAME, table_index);
	default_spiledmode_table[table_index].name_length=strlen(default_spiledmode_table[table_index].modeName);
	printf("default_spiledmode_table[%d]_length=%d_name=%s \n",table_index,default_spiledmode_table[table_index].name_length,default_spiledmode_table[table_index].modeName);
#else
	strcpy(default_spiledmode_table[table_index].modeName,"白夹彩单色跑");

	default_spiledmode_table[table_index].name_length = strlen("白夹彩单色跑");
#endif

	//singleled_mixcolor_run // 单点混色跑马
	table_index=table_index+1;

	default_spiledmode_table[table_index].index=table_index+4;
	default_spiledmode_table[table_index].enable=1;
	default_spiledmode_table[table_index].type=SPILEDS_USER_SINGLELED_MIXCOLOR_FLOWING_NO_FADE;
	default_spiledmode_table[table_index].flow_way=NORMAL_DIRECTION;
	default_spiledmode_table[table_index].bright=MAX_BRIGHT;
	default_spiledmode_table[table_index].speed=SPI_FADEMODE_SPEED_DEFAULT;
	default_spiledmode_table[table_index].color_num=8;
	default_spiledmode_table[table_index].colornum_modify_allowable=1;
	memcpy(default_spiledmode_table[table_index].color_table,DEFAULT_LEDMODE_MIXRGB_TABLE,default_spiledmode_table[table_index].color_num*4);
#if 0
	snprintf(default_spiledmode_table[table_index].modeName, 24, DEFAULT_NAME, table_index);
	default_spiledmode_table[table_index].name_length=strlen(default_spiledmode_table[table_index].modeName);
	printf("default_spiledmode_table[%d]_length=%d_name=%s \n",table_index,default_spiledmode_table[table_index].name_length,default_spiledmode_table[table_index].modeName);
#else
	strcpy(default_spiledmode_table[table_index].modeName,"单点混色跑马");

	default_spiledmode_table[table_index].name_length = strlen("单点混色跑马");
#endif
	//singleled_singlecolor_run // 单点单色跑马
	table_index=table_index+1;

	default_spiledmode_table[table_index].index=table_index+4;
	default_spiledmode_table[table_index].enable=1;
	default_spiledmode_table[table_index].type=SPILEDS_USER_SINGLELED_FLOWING_NO_FADE;
	default_spiledmode_table[table_index].flow_way=NORMAL_DIRECTION;
	default_spiledmode_table[table_index].bright=MAX_BRIGHT;
	default_spiledmode_table[table_index].speed=SPI_FADEMODE_SPEED_DEFAULT;
	default_spiledmode_table[table_index].color_num=1;
	default_spiledmode_table[table_index].colornum_modify_allowable=0;

	default_spiledmode_table[table_index].color_table[0]=0X00FF00;  //green

#if 0
	snprintf(default_spiledmode_table[table_index].modeName, 24, DEFAULT_NAME, table_index);
	default_spiledmode_table[table_index].name_length=strlen(default_spiledmode_table[table_index].modeName);
	printf("default_spiledmode_table[%d]_length=%d_name=%s \n",table_index,default_spiledmode_table[table_index].name_length,default_spiledmode_table[table_index].modeName);
#else
	strcpy(default_spiledmode_table[table_index].modeName,"单点单色跑马");

	default_spiledmode_table[table_index].name_length = strlen("单点单色跑马");
#endif


	//frontbackcolor_flowing    // 单色流星扫尾带背景色
	table_index=table_index+1;
	default_spiledmode_table[table_index].index=table_index+4;
	default_spiledmode_table[table_index].enable=1;
	default_spiledmode_table[table_index].type=SPILEDS_USER_FRONT_BACK_COLOR_FLOWING_FADE;
	default_spiledmode_table[table_index].flow_way=NORMAL_DIRECTION;
	default_spiledmode_table[table_index].bright=MAX_BRIGHT;
	default_spiledmode_table[table_index].speed=SPI_FADEMODE_SPEED_DEFAULT;
	default_spiledmode_table[table_index].color_num=2;
	default_spiledmode_table[table_index].colornum_modify_allowable=0;
	default_spiledmode_table[table_index].color_table[0]=0X0000FF;  //blue
	default_spiledmode_table[table_index].color_table[1]=0X00FF00;  //green
#if 0
	snprintf(default_spiledmode_table[table_index].modeName, 24, DEFAULT_NAME, table_index);
	default_spiledmode_table[table_index].name_length=strlen(default_spiledmode_table[table_index].modeName);
	printf("default_spiledmode_table[%d]_length=%d_name=%s \n",table_index,default_spiledmode_table[table_index].name_length,default_spiledmode_table[table_index].modeName);
#else
	strcpy(default_spiledmode_table[table_index].modeName,"单色流星带背");

	default_spiledmode_table[table_index].name_length = strlen("单色流星带背");
#endif

	//10%_backcolor_run		// 单点单色跑马带背景色
	table_index=table_index+1;
	default_spiledmode_table[table_index].index=table_index+4;
	default_spiledmode_table[table_index].enable=1;
	default_spiledmode_table[table_index].type=SPILEDS_USER_FRONT_BACK_COLOR_FLOWING_NOFADE;
	default_spiledmode_table[table_index].flow_way=NORMAL_DIRECTION;
	default_spiledmode_table[table_index].bright=MAX_BRIGHT;
	default_spiledmode_table[table_index].speed=SPI_FADEMODE_SPEED_DEFAULT;
	default_spiledmode_table[table_index].color_num=2;
	default_spiledmode_table[table_index].colornum_modify_allowable=0;
	default_spiledmode_table[table_index].color_table[0]=0X00FFFF;  //purple
	default_spiledmode_table[table_index].color_table[1]=0X00FF00;  //green

#if 0
	snprintf(default_spiledmode_table[table_index].modeName, 24, DEFAULT_NAME, table_index);
	default_spiledmode_table[table_index].name_length=strlen(default_spiledmode_table[table_index].modeName);
	printf("default_spiledmode_table[%d]_length=%d_name=%s \n",table_index,default_spiledmode_table[table_index].name_length,default_spiledmode_table[table_index].modeName);
#else
	strcpy(default_spiledmode_table[table_index].modeName,"单点跑马带背");

	default_spiledmode_table[table_index].name_length = strlen("单点跑马带背");
#endif

	//building_block			// 单点单色积木
	table_index=table_index+1;
	default_spiledmode_table[table_index].index=table_index+4;
	default_spiledmode_table[table_index].enable=1;
	default_spiledmode_table[table_index].type=SPILEDS_USER_BUILDING_BLOCKS;
	default_spiledmode_table[table_index].flow_way=NORMAL_DIRECTION;
	default_spiledmode_table[table_index].bright=MAX_BRIGHT;
	default_spiledmode_table[table_index].speed=SPI_FADEMODE_SPEED_DEFAULT;
	default_spiledmode_table[table_index].color_num=1;
	default_spiledmode_table[table_index].colornum_modify_allowable=0;
	default_spiledmode_table[table_index].color_table[0]=0X00FF00;  //green
#if 0
	snprintf(default_spiledmode_table[table_index].modeName, 24, DEFAULT_NAME, table_index);
	default_spiledmode_table[table_index].name_length=strlen(default_spiledmode_table[table_index].modeName);
	printf("default_spiledmode_table[%d]_length=%d_name=%s \n",table_index,default_spiledmode_table[table_index].name_length,default_spiledmode_table[table_index].modeName);
#else
	strcpy(default_spiledmode_table[table_index].modeName,"单点单色积木");

	default_spiledmode_table[table_index].name_length = strlen("单点单色积木");
#endif


}

//write_vm()
void save_spiled_custom_modeinfo(void)
{
	int ret =0;

    	ret=syscfg_write(VM_SPILED_CUSTOM_MODEINFO, &customspileds_sequence, sizeof(SPILEDS_SEQUENCE));
	printf("spiled_save_info  ret=%d \n",ret);


}

void clear_customspileds_sequence(void)
{
	memset(&customspileds_sequence,0x00,sizeof(customspileds_sequence));
}

//read_vm()
void read_spiled_custom_modeinfo(void)
{
	int ret = 0;

	ret=syscfg_read(VM_SPILED_CUSTOM_MODEINFO, &customspileds_sequence,sizeof(customspileds_sequence));
	printf("customspileds_sequence length=%d  list_length=%d \n",ret,customspileds_sequence.list_length);

	if (ret !=sizeof(customspileds_sequence))
	{
		//memset(&customspileds_sequence,0x00,sizeof(customspileds_sequence));
		clear_customspileds_sequence();
		puts("read_spiled_custom_modeinfo FAIL  clear  table\n");
	}
	else
	{
		for(u8 i=0;i<MAX_CUSTOMMODE_NUM; i++)
		{
			if(customspileds_sequence.modes_table[i].enable)
			{
				printf("customspileds_sequence.modes_table[%d].name=%s ,index=%d \n ",i,customspileds_sequence.modes_table[i].modeName,customspileds_sequence.modes_table[i].index);

			}
		}
	}

}


 void spiled_customer_fademode_set(void*a)
{
	CUSTOM_LEDMODE_INFO * c_mode_var=a;

	spiLedControl.enable = 1;
	spiLedControl.fade_pause_flag=0;

	if(spiLedControl.cur_page!=SPILED_FADEMODE_PAGE) // change speed when first time switch to fade mode
	{
	//	spiLedControl.led_reflash_speed=SPI_FADEMODE_SPEED_DEFAULT;
		spiLedControl.cur_page = SPILED_FADEMODE_PAGE;
	}

	status_cnt=0;
	ms_scan_cnt=0;
	spiLedControl.halfs_cnt=0;

	spiLedControl.fade_mode = c_mode_var->type;

	if(c_mode_var!=NULL)
	{
		spiLedControl.led_bright= c_mode_var->bright;

		spiLedControl.flowing_direction =c_mode_var->flow_way;
		spiLedControl.flowing_reverse_on = 0;
		if(get_whether_speedrhythm()==0)
			spiLedControl.led_reflash_speed= c_mode_var->speed;
		memset(spiLedControl.user_colors_table,0,sizeof(spiLedControl.user_colors_table));

		memcpy(spiLedControl.user_colors_table,c_mode_var->color_table,c_mode_var->color_num*4);
		spiLedControl.user_colors_num =c_mode_var->color_num;
	}

	filter_speedrhythm_mode(spiLedControl.fade_mode);

}

static void search_list_set_fade(u16 mode_id)
{
	u8 custom_position=0;
	u8 default_position =0;

	custom_position=check_modeid_alreadyexist(mode_id);

	if(custom_position)
	{
		memcpy(&custom_spiledmode_info,&customspileds_sequence.modes_table[custom_position-1],sizeof(CUSTOM_LEDMODE_INFO));
		printf("  ID exit customspileds_sequence.modes_table[%d] \n ",custom_position-1);
		spiled_customer_fademode_set(&custom_spiledmode_info);
	}
	else
	{
		default_position =check_id_exist_defaulttable(mode_id);
		if(default_position)
		{
			memcpy(&custom_spiledmode_info,&default_spiledmode_table[default_position-1],sizeof(CUSTOM_LEDMODE_INFO));
			printf("  ID exit default_spiledmode_table[%d] \n ",default_position-1);
			spiled_customer_fademode_set(&custom_spiledmode_info);
		}
		else
		{
			printf(" ID  isn't exist \n");
		}
	}
}

#endif


int spiled_fade_view_loop(void)
{
	int ret=0;
	u8 cur_speed=0;
	u8 cur_direction=0;
	static u8 filter_count=0;

	if(spiLedControl.immediately_reflash_flag)
	{
		ms_scan_cnt=0;
		ms_smooth_cnt=0;
		spiLedControl.immediately_reflash_flag=0;
	}


#ifdef SCAN_TIMEES_MULTIPLE
	cur_speed = spiLedControl.led_reflash_speed*SCAN_TIMEES_MULTIPLE;
#else
	cur_speed = spiLedControl.led_reflash_speed;
#endif
	cur_direction = spiLedControl.flowing_reverse_on;

#if 0
	if(ms_scan_cnt>=reduce_step)
		ms_scan_cnt-=reduce_step;
	else
	{
		ms_scan_cnt=0;
	}
#else
	if(ms_scan_cnt)
		ms_scan_cnt--;
#endif
	if(ms_smooth_cnt)
		ms_smooth_cnt--;


	spiLedControl.tm_2ms_cnt++;

	if (spiLedControl.tm_2ms_cnt % 250 == 0)
	{
		if(spiLedControl.enable)
			usermode_switch_halfs_process();
	}

#if defined(NEW_FADEMODE_DRIVER_WAY)
    if(spiLedControl.user_rhythm_type>SPEED_RHYTHM)
    	{

         	 if(spiLedControl.tm_2ms_cnt%BRIGHTNUM_CHANGE_DETECT_SPEED==0)
         	{

                   	    if(spiLedControl.user_rhythm_type==NUMBER_RHYTHM_UP||spiLedControl.user_rhythm_type==NUMBER_RHYTHM_DOWM)
                                    {

                            	   brightnum_off_byenergy(spiLedControl.user_rhythm_type-NUMBER_RHYTHM_UP);
                                     }
         		          else
         			   num_rhythm_byenergy(spiLedControl.user_rhythm_type);
         	}
    	}
/*	if(spiLedControl.user_rhythm_type==SPEED_RHYTHM)  // for translate  to  speed_rhythm_onoff
	{
		set_speed_rhythm_flag(1);
	}
	else
	{
		clear_speed_rhythm_flag();
	}*/
#elif  defined(SPI_LED_ARRANGE_MODE)
		  if(spiLedControl.num_rhythm_onoff)
					{

					 if(gVar.is_audio_on||get_mic_onoff())
						{
           					if(spiLedControl.tm_2ms_cnt%BRIGHTNUM_CHANGE_DETECT_SPEED==0)
           						{

                                                             #if (SPI_LED_ARRANGE_MODE==SPI_LED_LINE_CENTRE)
								num_rhythm_byenergy(NUMBER_RHYTHM_CLOSEWAY);
                                                              #elif (SPI_LED_ARRANGE_MODE==SPI_LED_LINE_DOWM)
								  brightnum_off_byenergy(1);
							     #else
           							 brightnum_off_byenergy(0);
							     #endif
           						}
						}
					}


#endif

	if(get_whether_speedrhythm()
#if defined (SUPPORT_CUSTOMER_CONFIG_LEDMODE)
||spiLedControl.user_rhythm_type==SPEED_RHYTHM
#endif
	)
	{
		if(filter_count++>2)
		{
			spiLeds_spec_change_speed(get_spirgb_energy());
			filter_count=0;
		}
	}

	switch((spiLedControl.fade_mode))
	{
#if 1
// this  block is  rgb three_color_rhythm

		case SPILEDS_SENSOR_MODE1:
			spiMicAudio_spec_display(0);
			break;

		case SPILEDS_SENSOR_MODE2:
			if(gVar.is_audio_on||get_mic_onoff())
			{
				spiMicAudio_spec_display(1);
				break;
			}

			if((ms_scan_cnt==0)&&(status_cnt==2)&&(rgbfadedir==0))
			{
				if(breath_rgb_index++>=MAX_BREATHRGB_NUM)
					breath_rgb_index=0;

				spiLedControl.led_r_buf=BYTE2(BREATH_RGB_TABLE[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(BREATH_RGB_TABLE[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(BREATH_RGB_TABLE[breath_rgb_index]);
			}
			spileds_breath_set(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf,15);
			//spileds_breath_set(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf,cur_speed);
			break;

		case SPILEDS_SENSOR_MODE3:
			if(gVar.is_audio_on||get_mic_onoff())
			{
				spiMicAudio_spec_display(2);
				break;
			}

			if (ms_smooth_cnt==0)
			{
				ms_smooth_cnt=1500;
				spileds_color_run();
			}
			break;


		case SPILEDS_SENSOR_COLOR_MODE:
			if(gVar.is_audio_on||get_mic_onoff())  // detect enegry change color
			{
				spiLeds_spec_change_color();
				break;
			}

			if((ms_scan_cnt==0)&&(status_cnt==2)&&(rgbfadedir==0)) // no enegry color breath
			{
				if(breath_rgb_index++>=MAX_BREATHRGB_NUM)
					breath_rgb_index=0;

				spiLedControl.led_r_buf=BYTE2(BREATH_RGB_TABLE[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(BREATH_RGB_TABLE[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(BREATH_RGB_TABLE[breath_rgb_index]);
			}
			spileds_breath_set(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf,17);
			break;
#endif

#if 1
/*
//  this function  take it out alone
		case SPILEDS_SENSOR_SPEED:
			spiLeds_spec_display(user_get_energy());
			break;
*/

//  old app rhythm_num  and  rhythm_bright  ,function  almost abandon

		case SPILEDS_SENSOR_NUM:
		case SPILEDS_SENSOR_MODE:
	#if(RGBLED_LED_NUM==1)
                 if(gVar.is_audio_on||get_mic_onoff())  // detect enegry change color
			{
				if(ms_scan_cnt==0)
          			{
          				ms_scan_cnt=3;
          				spiLeds_spec_display(get_spirgb_energy());
          			}
                     	if (ms_smooth_cnt==0)
                     			{
                     				ms_smooth_cnt=1000;
                     				if(breath_rgb_index++>=MAX_BREATHRGB_NUM)
                     				breath_rgb_index=0;

                     				spiLedControl.led_r_buf=BYTE2(BREATH_RGB_TABLE[breath_rgb_index]);
                     				spiLedControl.led_g_buf=BYTE1(BREATH_RGB_TABLE[breath_rgb_index]);
                     				spiLedControl.led_b_buf=BYTE0(BREATH_RGB_TABLE[breath_rgb_index]);
                     			}

				break;
			}
             	if((ms_scan_cnt==0)&&(status_cnt==2)&&(rgbfadedir==0)) // no enegry color breath
			{
				if(breath_rgb_index++>=MAX_BREATHRGB_NUM)
					breath_rgb_index=0;

				spiLedControl.led_r_buf=BYTE2(BREATH_RGB_TABLE[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(BREATH_RGB_TABLE[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(BREATH_RGB_TABLE[breath_rgb_index]);
			}
			spileds_breath_set(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf,15);
			break;
	#else

			if(ms_scan_cnt==0)
			{
				ms_scan_cnt=3;
				spiLeds_spec_display(get_spirgb_energy());
			}

			if (ms_smooth_cnt==0)
			{
				ms_smooth_cnt=1000;
				if(breath_rgb_index++>=MAX_BREATHRGB_NUM)
				breath_rgb_index=0;

				spiLedControl.led_r_buf=BYTE2(BREATH_RGB_TABLE[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(BREATH_RGB_TABLE[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(BREATH_RGB_TABLE[breath_rgb_index]);
			}
			#endif
			break;
#endif

		case SPILEDS_RAINBOW_SLOW_BREATH:
			if((ms_scan_cnt==0)&&(status_cnt==2)&&(rgbfadedir==0))
			{
				if(breath_rgb_index++>=MAX_BREATHRGB_NUM)
					breath_rgb_index=0;

				spiLedControl.led_r_buf=BYTE2(BREATH_RGB_TABLE[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(BREATH_RGB_TABLE[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(BREATH_RGB_TABLE[breath_rgb_index]);
			}
			spileds_breath_set(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf,cur_speed);
			break;


		case SPILEDS_GREEN_MOOD:
			if (ms_scan_cnt==0)
			{
				ms_scan_cnt=cur_speed;

				if(status_cnt==1)
				{
					if(spiLedControl.led_r_buf<200)
					spiLedControl.led_r_buf++;
					else
					status_cnt=2;
				}
				else if(status_cnt==2)
				{
					if(spiLedControl.led_r_buf)
					spiLedControl.led_r_buf--;
					else
					status_cnt=3;
				}
				else if(status_cnt==3)
				{
					if(spiLedControl.led_r_buf)
					spiLedControl.led_r_buf--;
					else
					status_cnt=4;
				}
				else if(status_cnt==4)
				{
					if(spiLedControl.led_r_buf<145)
					spiLedControl.led_r_buf++;
				}
				else
				{
					spiLedControl.led_r_buf=145;
					spiLedControl.led_g_buf=255;
					spiLedControl.led_b_buf=21;
					status_cnt=1;
				}
				spileds_color_update(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf);
			}
			break;

		case SPILEDS_SUNSET:
		if (ms_scan_cnt==0)
		{
			ms_scan_cnt=cur_speed;
			if(status_cnt==1)
			{
				if(spiLedControl.led_g_buf<200)
				spiLedControl.led_g_buf++;
				else
				status_cnt=2;
			}
			else if(status_cnt==2)
			{
				if(spiLedControl.led_g_buf>50)
				spiLedControl.led_g_buf--;
				else
				status_cnt=3;
			}
			else if(status_cnt==3)
			{
				if(spiLedControl.led_g_buf<115)
				spiLedControl.led_g_buf++;
				else
				status_cnt=4;
			}
			else
			{
				spiLedControl.led_r_buf=255;
				spiLedControl.led_g_buf=115;
				spiLedControl.led_b_buf=28;
				status_cnt=1;
			}
			spileds_color_update(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf);
		}
		break;

		case SPILEDS_FLASH_STACK:
		if (ms_scan_cnt==0)
		{
			if(rgbfadedir==0)
			{
				rgbfadedir=255;
				ms_scan_cnt=cur_speed*2+10;
			}
			else
			{
				ms_scan_cnt= cur_speed*5+50;
				{
					static u8	Colorfadedir=1;

					Colorfadedir++;
					if(Colorfadedir>7)
					Colorfadedir=1;

					switch(Colorfadedir)
					{
						case 1 :
						spiLedControl.led_r_buf=255;
						spiLedControl.led_g_buf=0;
						spiLedControl.led_b_buf=0;
						break;

						case 2 :
						spiLedControl.led_r_buf=255;
						spiLedControl.led_g_buf=255;
						spiLedControl.led_b_buf=0;
						break;

						case 3 :
						spiLedControl.led_r_buf=0;
						spiLedControl.led_g_buf=255;
						spiLedControl.led_b_buf=0;
						break;

						case 4 :
						spiLedControl.led_r_buf=0;
						spiLedControl.led_g_buf=255;
						spiLedControl.led_b_buf=255;
						break;

						case 5 :
						spiLedControl.led_r_buf=0;
						spiLedControl.led_g_buf=0;
						spiLedControl.led_b_buf=255;
						break;

						case 6 :
						spiLedControl.led_r_buf=255;
						spiLedControl.led_g_buf=0;
						spiLedControl.led_b_buf=255;
						break;

						case 7 :
						spiLedControl.led_r_buf=255;
						spiLedControl.led_g_buf=255;
						spiLedControl.led_b_buf=255;
						break;
					}

				}
				rgbfadedir=0;
			}
			spileds_color_update(spiLedControl.led_r_buf*rgbfadedir/255,spiLedControl.led_g_buf*rgbfadedir/255,spiLedControl.led_b_buf*rgbfadedir/255);
		}
		break;

		case SPILEDS_SOS_ALARM:
		if (ms_scan_cnt==0)
		{
			ms_scan_cnt= cur_speed*7+35;
			spiLedControl.led_g_buf=0;

			if(spiLedControl.led_r_buf==255)
			{
				spiLedControl.led_r_buf=0;
				spiLedControl.led_b_buf=255;
			}
			else
			{
				spiLedControl.led_r_buf=255;
				spiLedControl.led_b_buf=0;
			}
			spileds_color_update(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf);
		}
		break;

		case SPILEDS_HEARTBEAT:
			spileds_breath_set(255,0,0,cur_speed/3);
			break;

		case SPILEDS_RED_SLOW_BREATH:
			spileds_breath_set(255,0,0,cur_speed);
			break;

		case SPILEDS_GREEN_SLOW_BREATH:
			spileds_breath_set(0,255,0,cur_speed);
			break;

		case SPILEDS_BLUE_SLOW_BREATH:
			spileds_breath_set(0,0,255,cur_speed);
			break;

		case SPILEDS_RAINBOW_SLOW_FADE:
			spileds_rainbow_fade("green",cur_speed);
			break;

		case SPILEDS_RAINBOW_FADE:
			spileds_rainbow_fade("red",cur_speed/2);
			break;


#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
//  this block function support custom spiled mode

//mixcolor_breath
		case SPILEDS_USER_MIXCOLOR_SLOW_BREATH:
			if((ms_scan_cnt==0)&&(status_cnt==2)&&(rgbfadedir==0))
			{
				breath_rgb_index++;
				if(breath_rgb_index>=spiLedControl.user_colors_num)
				breath_rgb_index=0;

				spiLedControl.led_r_buf=BYTE2(spiLedControl.user_colors_table[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(spiLedControl.user_colors_table[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(spiLedControl.user_colors_table[breath_rgb_index]);
			}
			spileds_breath_set(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf,cur_speed);
			break;

//singlecolor_breath
		case SPILEDS_USER_COLOR_SLOW_BREATH:
			spiLedControl.led_r_buf=BYTE2(spiLedControl.user_colors_table[0]);
			spiLedControl.led_g_buf=BYTE1(spiLedControl.user_colors_table[0]);
			spiLedControl.led_b_buf=BYTE0(spiLedControl.user_colors_table[0]);
			spileds_breath_set(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf,cur_speed);
			break;

//w+mixcolor_rainflow
		case SPILEDS_USER_W_MIXCOLOR_RAINFALL_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=10;
			flowing_para.empty_num=W_MIXCOLOR_RAINFALL;
			flowing_para.light_num=0;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="w+mixcolor_rainfall";

			flowing_para.mixcolor_table =spiLedControl.user_colors_table;
			flowing_para.mixcolor_num = spiLedControl.user_colors_num-1;

			spileds_flowing_set2(&flowing_para);
			break;

//mixcolor_rainflow

//-------------------------------singlecolor_rainflow -----------------------------------//
		case SPILEDS_USER_BLANK_FLOWING_FADE:
			spiLedControl.led_r_buf=BYTE2(spiLedControl.user_colors_table[0]);
			spiLedControl.led_g_buf=BYTE1(spiLedControl.user_colors_table[0]);
			spiLedControl.led_b_buf=BYTE0(spiLedControl.user_colors_table[0]);

			spileds_flowing_set4(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf,cur_speed/2,10,RAINFALL_BLANK_NUM,"rainfall",cur_direction,IMMEDIATE_SEND_DATA);
			break;


//mixcolor_waveflow

		case SPILEDS_USER_MIXCOLOR_WAVE_FLOWING_FADE:
			//spileds_mixcolor_flowing_set(cur_speed/2,10,"wave",cur_direction);
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=10;
			flowing_para.empty_num=MIXCOLOR_WAVE_EMPTY_NUM;
			flowing_para.light_num=0;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolor_wave";

			flowing_para.mixcolor_table =spiLedControl.user_colors_table;
			flowing_para.mixcolor_num = spiLedControl.user_colors_num-1;
			spileds_flowing_set2(&flowing_para);
			break;

//-------------------------------singlecolor_waveflow -----------------------------------//
		case SPILEDS_USER_WAVE_FLOWING_FADE:
			spiLedControl.led_r_buf=BYTE2(spiLedControl.user_colors_table[0]);
			spiLedControl.led_g_buf=BYTE1(spiLedControl.user_colors_table[0]);
			spiLedControl.led_b_buf=BYTE0(spiLedControl.user_colors_table[0]);

			spileds_flowing_set4(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf,cur_speed/2,10,WAVE_EMPTY_NUM,"wave",cur_direction,IMMEDIATE_SEND_DATA);
			break;

//mixcolor_running
		case SPILEDS_USER_MIXCOLOR_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=10;
			flowing_para.empty_num=0;
			flowing_para.light_num=MIXCOLOR_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolornofade";

			flowing_para.mixcolor_table	=spiLedControl.user_colors_table;
			flowing_para.mixcolor_num = spiLedControl.user_colors_num-1;
			spileds_flowing_set2(&flowing_para);
			break;

//-------------------------------w+color+w_running -----------------------------------//
		case SPILEDS_W_USER_W_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));

			flowing_para.frontColor.r=BYTE2(spiLedControl.user_colors_table[0]);
			flowing_para.frontColor.g=BYTE1(spiLedControl.user_colors_table[0]);
			flowing_para.frontColor.b=BYTE0(spiLedControl.user_colors_table[0]);
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;

			flowing_para.empty_num=W_COLOR_W_EMPTY_NUM;
			flowing_para.light_num=W_COLOR_W_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="w+color+w_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

//singleled_mixcolor_run
		case SPILEDS_USER_SINGLELED_MIXCOLOR_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));


			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=SINGLLED_NOFADE_EMPTY_NUM;
			flowing_para.light_num=SINGLLED_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolornofade";
			flowing_para.mixcolor_table	=spiLedControl.user_colors_table;
			flowing_para.mixcolor_num = spiLedControl.user_colors_num-1;
			spileds_flowing_set2(&flowing_para);
			break;

//-------------------------------singleled_singlecolor_run -----------------------------------//
		case SPILEDS_USER_SINGLELED_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
	      		flowing_para.frontColor.r=BYTE2(spiLedControl.user_colors_table[0]);
			flowing_para.frontColor.g=BYTE1(spiLedControl.user_colors_table[0]);
			flowing_para.frontColor.b=BYTE0(spiLedControl.user_colors_table[0]);
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=SINGLLED_NOFADE_EMPTY_NUM;
			flowing_para.light_num=SINGLLED_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="singleled_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

//-------------------------------frontbackcolor_flowing -----------------------------------//
		case SPILEDS_USER_FRONT_BACK_COLOR_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=BYTE2(spiLedControl.user_colors_table[0]);
			flowing_para.frontColor.g=BYTE1(spiLedControl.user_colors_table[0]);
			flowing_para.frontColor.b=BYTE0(spiLedControl.user_colors_table[0]);

			flowing_para.backColor.r=BYTE2(spiLedControl.user_colors_table[1]);
			flowing_para.backColor.g=BYTE1(spiLedControl.user_colors_table[1]);
			flowing_para.backColor.b=BYTE0(spiLedControl.user_colors_table[1]);

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;
			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

//-------------------------------user 10%_backcolor_run -----------------------------------//
		case SPILEDS_USER_FRONT_BACK_COLOR_FLOWING_NOFADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=BYTE2(spiLedControl.user_colors_table[0]);
			flowing_para.frontColor.g=BYTE1(spiLedControl.user_colors_table[0]);
			flowing_para.frontColor.b=BYTE0(spiLedControl.user_colors_table[0]);

			flowing_para.backColor.r=BYTE2(spiLedControl.user_colors_table[1]);
			flowing_para.backColor.g=BYTE1(spiLedControl.user_colors_table[1]);
			flowing_para.backColor.b=BYTE0(spiLedControl.user_colors_table[1]);

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=FRONTBACK_NOFADE_EMPTY_NUM;
			flowing_para.light_num=FRONTBACK_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontback_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

//-------------------------------user building_block --------------------------------------//
		case SPILEDS_USER_BUILDING_BLOCKS:
			spiLedControl.led_r_buf=BYTE2(spiLedControl.user_colors_table[0]);
			spiLedControl.led_g_buf=BYTE1(spiLedControl.user_colors_table[0]);
			spiLedControl.led_b_buf=BYTE0(spiLedControl.user_colors_table[0]);
			spileds_flowing_set3(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf,cur_speed,LED_BUILDING_NUM,cur_direction,"singlewayflow");
			break;
#endif


		#if 0
		// 从无到有 开始的 扫尾 算法,跟其他模式相容困??

		case SPILEDS_METEOR_FLOWING:

			if (ms_scan_cnt==0)
			{
				ms_scan_cnt=cur_speed;

				fade_step=5;

				if(spiLedControl.led_r_buf>fade_step&&spiLedControl.led_g_buf<(255-fade_step)&&spiLedControl.led_b_buf<(1+fade_step))// R fade to G
				{
					spiLedControl.led_r_buf -=fade_step;
					spiLedControl.led_g_buf +=fade_step;
				}
				else if(spiLedControl.led_g_buf>fade_step&&spiLedControl.led_b_buf<(255-fade_step)&&spiLedControl.led_r_buf<(1+fade_step))// G fade to B
				{
					spiLedControl.led_g_buf -=fade_step;
					spiLedControl.led_b_buf +=fade_step;

				}
				else if(spiLedControl.led_b_buf>fade_step&&spiLedControl.led_r_buf<(255-fade_step)&&spiLedControl.led_g_buf<(1+fade_step)) // B fade to R
				{
					spiLedControl.led_b_buf -=fade_step;
					spiLedControl.led_r_buf +=fade_step;
				}
				else
				{
					spiLedControl.led_r_buf=0;
					spiLedControl.led_g_buf=130;
					spiLedControl.led_b_buf=125;
				}

				rgbled_data_clear();
				for(u16 i = 0;i<meteors_num;i++)
				{
					u16 j=i%METERO_PIXEL_NUM;

					if((meteors_head_position-i)>=0)
						meteors_next_position=meteors_head_position-i;
					else
						meteors_next_position=RGBLED_LED_NUM+meteors_head_position-i;

					if(j<METEROPIXEL_VISIBLE_NUM)
						SetPixelColor(meteors_next_position, Color(spiLedControl.led_r_buf*meteors[j].brightness/255,spiLedControl.led_g_buf*meteors[j].brightness/255,spiLedControl.led_b_buf*meteors[j].brightness/255));
					else
						SetPixelColor(meteors_next_position, Color(0,0,0));
				}

				if(meteors_head_position<(RGBLED_LED_NUM-1))
				{
					meteors_head_position++;

					if(meteors_num<RGBLED_LED_NUM)
						meteors_num++;
				}
				else
				{
					meteors_head_position=0;
				}

				spileds_data_send(0);
				reset_delay(RESETTIME);
			}
			break;
		#endif

//------------------------------------------------------------------//
		case SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=10;
			flowing_para.empty_num=W_MIXCOLOR_RAINFALL;
			flowing_para.light_num=0;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="w+mixcolor_rainfall";

			flowing_para.mixcolor_table =BREATH_RGB_TABLE;
			flowing_para.mixcolor_num = MAX_BREATHRGB_NUM;

			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE_OPEN_SENSOR:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=10;
			flowing_para.empty_num=W_MIXCOLOR_RAINFALL;
			flowing_para.light_num=0;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="w+mixcolor_rainfall";

			flowing_para.mixcolor_table =BREATH_RGB_TABLE;
			flowing_para.mixcolor_num = MAX_BREATHRGB_NUM;
			flowing_para.disable_datasend =1 ;

			spileds_flowing_set2(&flowing_para);

			if(spiLedControl.tm_2ms_cnt%BRIGHTNUM_CHANGE_DETECT_SPEED==0)
			{
				brightnum_change_byenergy(1);
			}

			break;


//-------------------------------------------------------------------------//
		case SPILEDS_METEOR_FLOWING:
			//spileds_mixcolor_flowing_set(cur_speed/2,5,"rainfall",cur_direction);

			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=10;
			flowing_para.empty_num=1;
			flowing_para.light_num=0;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolor_rainfall";

			flowing_para.mixcolor_table =BREATH_RGB_TABLE;
			flowing_para.mixcolor_num = MAX_BREATHRGB_NUM;

			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE:
			//spileds_mixcolor_flowing_set(cur_speed/2,5,"rainfall",cur_direction);

			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=10;
			flowing_para.empty_num=RAINFALL_BLANK_NUM;
			flowing_para.light_num=0;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolor_rainfall";

			flowing_para.mixcolor_table =BREATH_RGB_TABLE;
			flowing_para.mixcolor_num = MAX_BREATHRGB_NUM;

			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE_OPEN_SENSOR:
			//spileds_mixcolor_flowing_set(cur_speed/2,5,"rainfall",cur_direction);

			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=10;
			flowing_para.empty_num=W_MIXCOLOR_RAINFALL;
			flowing_para.light_num=0;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolor_rainfall_openway";

			flowing_para.mixcolor_table =BREATH_RGB_TABLE;
			flowing_para.mixcolor_num = MAX_BREATHRGB_NUM;

			spileds_flowing_set2(&flowing_para);
			break;


		case SPILEDS_RED_BLANK_FLOWING_FADE:
			//spileds_flowing_set1(255,0,0,cur_speed/2,10,RAINFALL_BLANK_NUM,"rainfall",cur_direction);
			spileds_flowing_set4(255,0,0,cur_speed/2,10,RAINFALL_BLANK_NUM,"rainfall",cur_direction,IMMEDIATE_SEND_DATA);
			break;

		case SPILEDS_GREEN_BLANK_FLOWING_FADE:
			//spileds_flowing_set1(0,255,0,cur_speed/2,10,RAINFALL_BLANK_NUM,"rainfall",cur_direction);
			spileds_flowing_set4(0,255,0,cur_speed/2,10,RAINFALL_BLANK_NUM,"rainfall",cur_direction,IMMEDIATE_SEND_DATA);
			break;

		case SPILEDS_BLUE_BLANK_FLOWING_FADE:
			//spileds_flowing_set1(0,0,255,cur_speed/2,10,RAINFALL_BLANK_NUM,"rainfall",cur_direction);
			spileds_flowing_set4(0,0,255,cur_speed/2,10,RAINFALL_BLANK_NUM,"rainfall",cur_direction,IMMEDIATE_SEND_DATA);
			break;

		case SPILEDS_PURPLE_BLANK_FLOWING_FADE:
			//spileds_flowing_set1(255,0,255,cur_speed/2,10,RAINFALL_BLANK_NUM,"rainfall",cur_direction);
			spileds_flowing_set4(255,0,255,cur_speed/2,10,RAINFALL_BLANK_NUM,"rainfall",cur_direction,IMMEDIATE_SEND_DATA);
			break;

		case SPILEDS_CYAN_BLANK_FLOWING_FADE:
			//spileds_flowing_set1(0,255,255,cur_speed/2,10,RAINFALL_BLANK_NUM,"rainfall",cur_direction);
			spileds_flowing_set4(0,255,255,cur_speed/2,10,RAINFALL_BLANK_NUM,"rainfall",cur_direction,IMMEDIATE_SEND_DATA);
			break;

		case SPILEDS_YELLOW_BLANK_FLOWING_FADE:
			//spileds_flowing_set1(255,255,0,cur_speed/2,10,RAINFALL_BLANK_NUM,"rainfall",cur_direction);
			spileds_flowing_set4(255,255,0,cur_speed/2,10,RAINFALL_BLANK_NUM,"rainfall",cur_direction,IMMEDIATE_SEND_DATA);
			break;

		case SPILEDS_WHITE_BLANK_FLOWING_FADE:
			//spileds_flowing_set1(255,255,255,cur_speed/2,10,RAINFALL_BLANK_NUM,"rainfall",cur_direction);
			spileds_flowing_set4(255,255,255,cur_speed/2,10,RAINFALL_BLANK_NUM,"rainfall",cur_direction,IMMEDIATE_SEND_DATA);
			break;



		case SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE:
			//spileds_mixcolor_flowing_set(cur_speed/2,10,"wave",cur_direction);
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=10;
			flowing_para.empty_num=MIXCOLOR_WAVE_EMPTY_NUM;
			flowing_para.light_num=0;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolor_wave";

			flowing_para.mixcolor_table =BREATH_RGB_TABLE;
			flowing_para.mixcolor_num = MAX_BREATHRGB_NUM;

			spileds_flowing_set2(&flowing_para);
			break;


		case SPILEDS_RED_FLOWING_FADE:
			//spileds_flowing_set1(255,0,0,cur_speed/2,10,0,"wave",cur_direction);
			spileds_flowing_set4(255,0,0,cur_speed/2,10,WAVE_EMPTY_NUM,"wave",cur_direction,IMMEDIATE_SEND_DATA);
			break;

		case SPILEDS_GREEN_FLOWING_FADE:
			//spileds_flowing_set1(0,255,0,cur_speed/2,10,0,"wave",cur_direction);
			spileds_flowing_set4(0,255,0,cur_speed/2,10,WAVE_EMPTY_NUM,"wave",cur_direction,IMMEDIATE_SEND_DATA);
			break;

		case SPILEDS_BLUE_FLOWING_FADE:
			//spileds_flowing_set1(0,0,255,cur_speed/2,10,0,"wave",cur_direction);
			spileds_flowing_set4(0,0,255,cur_speed/2,10,WAVE_EMPTY_NUM,"wave",cur_direction,IMMEDIATE_SEND_DATA);
			break;

		case SPILEDS_PURPLE_FLOWING_FADE:
			//spileds_flowing_set1(255,0,255,cur_speed/2,10,0,"wave",cur_direction);
			spileds_flowing_set4(255,0,255,cur_speed/2,10,WAVE_EMPTY_NUM,"wave",cur_direction,IMMEDIATE_SEND_DATA);
			break;

		case SPILEDS_CYAN_FLOWING_FADE:
			//spileds_flowing_set1(0,255,255,cur_speed/2,10,0,"wave",cur_direction);
			spileds_flowing_set4(0,255,255,cur_speed/2,10,WAVE_EMPTY_NUM,"wave",cur_direction,IMMEDIATE_SEND_DATA);
			break;

		case SPILEDS_YELLOW_FLOWING_FADE:
			//spileds_flowing_set1(255,255,0,cur_speed/2,10,0,"wave",cur_direction);
			spileds_flowing_set4(255,255,0,cur_speed/2,10,WAVE_EMPTY_NUM,"wave",cur_direction,IMMEDIATE_SEND_DATA);
			break;

		case SPILEDS_WHITE_FLOWING_FADE:
			//spileds_flowing_set1(255,255,255,cur_speed/2,10,0,"wave",cur_direction);
			spileds_flowing_set4(255,255,255,cur_speed/2,10,WAVE_EMPTY_NUM,"wave",cur_direction,IMMEDIATE_SEND_DATA);
			break;

		case SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR:
			spileds_flowing_set4(0,255,255,cur_speed/2,10,0,"wave",cur_direction,OUTSIDE_SEND_DATA);

			if(spiLedControl.tm_2ms_cnt%BRIGHTNUM_CHANGE_DETECT_SPEED==0)
			{
				brightnum_change_byenergy(1);
			}
			break;

		case SPILEDS_CYAN_FLOWING_FADE_CLOSE_SENSOR:
			spileds_flowing_set4(0,255,0,cur_speed/2,10,0,"wave",cur_direction,OUTSIDE_SEND_DATA);

			if(spiLedControl.tm_2ms_cnt%BRIGHTNUM_CHANGE_DETECT_SPEED==0)
			{
				brightnum_change_byenergy(0);
			}
			break;

//------------------------------------------------------------------//

		case SPILEDS_MIXCOLOR_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=10;
			flowing_para.empty_num=0;
			flowing_para.light_num=MIXCOLOR_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolornofade";

#if 0//def BYLE_SPILED_AND_WY_6969D_YUREN
			flowing_para.mixcolor_table	=MIX_NOFADE_RGB_TABLE;
			flowing_para.mixcolor_num = MAX_MIX_NOFADE_COLOR_NUM;
#else
			flowing_para.mixcolor_table	=BREATH_RGB_TABLE;
			flowing_para.mixcolor_num = MAX_BREATHRGB_NUM;
#endif
			spileds_flowing_set2(&flowing_para);
			break;

//------------------------------------------------------------------//


		case SPILEDS_W_RED_W_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=0;

			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;

			flowing_para.empty_num=W_COLOR_W_EMPTY_NUM;
			flowing_para.light_num=W_COLOR_W_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="w+color+w_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_W_BLUE_W_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=255;

			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;

			flowing_para.empty_num=W_COLOR_W_EMPTY_NUM;
			flowing_para.light_num=W_COLOR_W_LIGHT_NUM;


			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="w+color+w_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_W_GREEN_W_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=0;

			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=W_COLOR_W_EMPTY_NUM;
			flowing_para.light_num=W_COLOR_W_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="w+color+w_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_W_PURPLE_W_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=255;

			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;

			flowing_para.empty_num=W_COLOR_W_EMPTY_NUM;
			flowing_para.light_num=W_COLOR_W_LIGHT_NUM;


			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="w+color+w_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_W_CYAN_W_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=255;

			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;

			flowing_para.empty_num=W_COLOR_W_EMPTY_NUM;
			flowing_para.light_num=W_COLOR_W_LIGHT_NUM;


			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="w+color+w_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_W_YELLOW_W_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=0;

			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;

			flowing_para.empty_num=W_COLOR_W_EMPTY_NUM;
			flowing_para.light_num=W_COLOR_W_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="w+color+w_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

//-------------------------------------------------------//
		case SPILEDS_SINGLELED_MIXCOLOR_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=SINGLLED_NOFADE_EMPTY_NUM;
			flowing_para.light_num=SINGLLED_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolornofade";
			flowing_para.mixcolor_table	=BREATH_RGB_TABLE;
			flowing_para.mixcolor_num = MAX_BREATHRGB_NUM;

			spileds_flowing_set2(&flowing_para);
			break;


		case SPILEDS_SINGLELED_RED_FLOWING_NO_FADE:
            flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=SINGLLED_NOFADE_EMPTY_NUM;
			flowing_para.light_num=SINGLLED_NOFADE_LIGHT_NUM;


			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="singleled_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_SINGLELED_BLUE_FLOWING_NO_FADE:
					flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=255;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=SINGLLED_NOFADE_EMPTY_NUM;
			flowing_para.light_num=SINGLLED_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="singleled_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_SINGLELED_GREEN_FLOWING_NO_FADE:
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=SINGLLED_NOFADE_EMPTY_NUM;
			flowing_para.light_num=SINGLLED_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="singleled_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_SINGLELED_PURPLE_FLOWING_NO_FADE:
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=255;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=SINGLLED_NOFADE_EMPTY_NUM;
			flowing_para.light_num=SINGLLED_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="singleled_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_SINGLELED_CYAN_FLOWING_NO_FADE:
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=255;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=SINGLLED_NOFADE_EMPTY_NUM;
			flowing_para.light_num=SINGLLED_NOFADE_LIGHT_NUM;


			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="singleled_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_SINGLELED_YELLOW_FLOWING_NO_FADE:
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=SINGLLED_NOFADE_EMPTY_NUM;
			flowing_para.light_num=SINGLLED_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="singleled_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_SINGLELED_WHITE_FLOWING_NO_FADE:
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=255;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=SINGLLED_NOFADE_EMPTY_NUM;
			flowing_para.light_num=SINGLLED_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="singleled_nofade";
			spileds_flowing_set2(&flowing_para);
			break;
//-------------------------------------------------------------------------------------//

		case SPILEDS_FRONT_RED_BACK_BLUE_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=0;

			flowing_para.backColor.r=0;
			flowing_para.backColor.g=0;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;
			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_RED_BACK_GREEN_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=0;

			flowing_para.backColor.r=0;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=0;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_RED_BACK_PURPLE_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=0;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=0;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_RED_BACK_CYAN_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=0;

			flowing_para.backColor.r=0;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;


		case SPILEDS_FRONT_RED_BACK_YELLOW_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=0;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=0;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_RED_BACK_WHITE_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=0;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

//		case SPILEDS_SENSOR_SPEED:
		case SPILEDS_FRONT_BLUE_BACK_GREEN_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=255;

			flowing_para.backColor.r=0;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=0;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_BLUE_BACK_PURPLE_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=255;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=0;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_BLUE_BACK_CYAN_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=255;

			flowing_para.backColor.r=0;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_BLUE_BACK_YELLOW_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=255;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=0;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_BLUE_BACK_WHITE_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=255;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;



		case SPILEDS_FRONT_GREEN_BACK_PURPLE_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=0;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=0;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_GREEN_BACK_CYAN_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=0;

			flowing_para.backColor.r=0;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_GREEN_BACK_YELLOW_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=0;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=0;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_GREEN_BACK_WHITE_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=0;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_PURPLE_BACK_CYAN_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=255;

			flowing_para.backColor.r=0;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_PURPLE_BACK_YELLOW_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=255;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=0;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_PURPLE_BACK_WHITE_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=255;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_CYAN_BACK_YELLOW_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=255;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=0;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_CYAN_BACK_WHITE_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=255;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_YELLOW_BACK_WHITE_FLOWING_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=0;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed/2;
			flowing_para.f_step=FRONTBACK_FADE_STEP;
			flowing_para.empty_num=FRONTBACK_FADE_EMPTY_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontbackfade";
			spileds_flowing_set2(&flowing_para);
			break;



//----------------------------------------------------//
		case SPILEDS_USER_BUILDING_BLOCKS_OPEN:
			spileds_flowing_set3(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf,cur_speed,LED_BUILDING_NUM_OPENFLOW,cur_direction,"openflow");
			break;

		case SPILEDS_USER_BUILDING_BLOCKS_CLOSE:
			spileds_flowing_set3(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf,cur_speed,LED_BUILDING_NUM_OPENFLOW,cur_direction,"closeflow");
			break;

		case SPILEDS_RED_BUILDING_BLOCKS:
			spileds_flowing_set3(255,0,0,cur_speed,LED_BUILDING_NUM,cur_direction,"singlewayflow");
			break;

		case SPILEDS_BLUE_BUILDING_BLOCKS:
			spileds_flowing_set3(0,0,255,cur_speed,LED_BUILDING_NUM,cur_direction,"singlewayflow");
			break;

		case SPILEDS_GREEN_BUILDING_BLOCKS:
			spileds_flowing_set3(0,255,0,cur_speed,LED_BUILDING_NUM,cur_direction,"singlewayflow");
			break;

		case SPILEDS_PURPLE_BUILDING_BLOCKS:
			spileds_flowing_set3(255,0,255,cur_speed,LED_BUILDING_NUM,cur_direction,"singlewayflow");
			break;

		case SPILEDS_CYAN_BUILDING_BLOCKS:
			spileds_flowing_set3(0,255,255,cur_speed,LED_BUILDING_NUM,cur_direction,"singlewayflow");
			break;

		case SPILEDS_YELLOW_BUILDING_BLOCKS:
			spileds_flowing_set3(255,255,0,cur_speed,LED_BUILDING_NUM,cur_direction,"singlewayflow");
			break;

		case SPILEDS_WHITE_BUILDING_BLOCKS:
			spileds_flowing_set3(255,255,255,cur_speed,LED_BUILDING_NUM,cur_direction,"singlewayflow");
			break;


		case SPILEDS_PURPLE_BUILDING_BLOCKS_OPENWAY:
			if (ms_smooth_cnt==0)
			{
				ms_smooth_cnt=1000;
				if(breath_rgb_index++>=MAX_BREATHRGB_NUM)
				breath_rgb_index=0;

				spiLedControl.led_r_buf=BYTE2(BREATH_RGB_TABLE[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(BREATH_RGB_TABLE[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(BREATH_RGB_TABLE[breath_rgb_index]);
			}

			spileds_flowing_set3(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf,cur_speed,LED_BUILDING_NUM_OPENFLOW,cur_direction,"openflow");
			break;

		case SPILEDS_PURPLE_BUILDING_BLOCKS_CLOSEWAY:
			if (ms_smooth_cnt==0)
			{
				ms_smooth_cnt=1000;
				if(breath_rgb_index++>=MAX_BREATHRGB_NUM)
				breath_rgb_index=0;

				spiLedControl.led_r_buf=BYTE2(BREATH_RGB_TABLE[breath_rgb_index]);
				spiLedControl.led_g_buf=BYTE1(BREATH_RGB_TABLE[breath_rgb_index]);
				spiLedControl.led_b_buf=BYTE0(BREATH_RGB_TABLE[breath_rgb_index]);
			}
			spileds_flowing_set3(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf,cur_speed,LED_BUILDING_NUM_CLOSEFLOW,cur_direction,"closeflow");
			break;


//--------------------------------------------------//

		case SPILEDS_Y_P_C_MIXCOLOR_SINGLE_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=0;
			flowing_para.light_num=1;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolornofade";

			flowing_para.mixcolor_table = yellowpurplecyan_table;
			flowing_para.mixcolor_num = 3-1;
			spileds_flowing_set2(&flowing_para);
			break;


		case SPILEDS_SIXCOLOR_MIXCOLOR_SINGLE_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=0;
			flowing_para.light_num=MIXCOLOR_SINGLE_FLOWING_NO_FADE_LIGHT_NUM;


			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolornofade";

			flowing_para.mixcolor_table	=sixcolor_table;
			flowing_para.mixcolor_num = 6-1;
			spileds_flowing_set2(&flowing_para);
			break;
//--------------------------------------------------//
		case SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=0;
			flowing_para.light_num=MIXCOLOR_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolornofade";

			flowing_para.mixcolor_table	=greenredblue_table;
			flowing_para.mixcolor_num = 3-1;
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_B_W_P_MIXCOLOR_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=0;
			flowing_para.light_num=MIXCOLOR_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolornofade";

			flowing_para.mixcolor_table	=bluewhitepurple_table;
			flowing_para.mixcolor_num = 3-1;
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_G_W_R_MIXCOLOR_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=0;
			flowing_para.light_num=MIXCOLOR_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolornofade";

			flowing_para.mixcolor_table	=greenwhitered_table;
			flowing_para.mixcolor_num = 3-1;
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_B_W_R_MIXCOLOR_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=0;
			flowing_para.light_num=MIXCOLOR_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolornofade";

			flowing_para.mixcolor_table	=bluewhitered_table;
			flowing_para.mixcolor_num = 3-1;
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_R_P_MIXCOLOR_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=0;
			flowing_para.light_num=MIXCOLOR_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolornofade";

			flowing_para.mixcolor_table	=redpurple_table;
			flowing_para.mixcolor_num = 2-1;
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_R_W_MIXCOLOR_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=0;
			flowing_para.light_num=MIXCOLOR_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolornofade";

			flowing_para.mixcolor_table	=redwhite_table;
			flowing_para.mixcolor_num = 2-1;
			spileds_flowing_set2(&flowing_para);

			break;

		case SPILEDS_R_B_MIXCOLOR_FLOWING_NO_FADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			//flowing_para.frontColor.r=0;
			//flowing_para.frontColor.g=0;
			//flowing_para.frontColor.b=0;
			//flowing_para.backColor.r=255;
			//flowing_para.backColor.g=255;
			//flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=0;
			flowing_para.light_num=MIXCOLOR_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="mixcolornofade";

			flowing_para.mixcolor_table	=redblue_table;
			flowing_para.mixcolor_num = 2-1;
			spileds_flowing_set2(&flowing_para);

			break;

		case SPILEDS_FRONT_10R_BACK_1B_FLOWING_NOFADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=0;

			flowing_para.backColor.r=0;
			flowing_para.backColor.g=0;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=FRONTBACK_NOFADE_EMPTY_NUM;
			flowing_para.light_num=FRONTBACK_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontback_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_10B_BACK_1G_FLOWING_NOFADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=255;

			flowing_para.backColor.r=0;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=0;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=FRONTBACK_NOFADE_EMPTY_NUM;
			flowing_para.light_num=FRONTBACK_NOFADE_LIGHT_NUM;


			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontback_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_10G_BACK_1P_FLOWING_NOFADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=0;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=0;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=FRONTBACK_NOFADE_EMPTY_NUM;
			flowing_para.light_num=FRONTBACK_NOFADE_LIGHT_NUM;


			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontback_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_10P_BACK_1C_FLOWING_NOFADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=0;
			flowing_para.frontColor.b=255;

			flowing_para.backColor.r=0;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=255;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=FRONTBACK_NOFADE_EMPTY_NUM;
			flowing_para.light_num=FRONTBACK_NOFADE_LIGHT_NUM;


			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontback_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_10C_BACK_1Y_FLOWING_NOFADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=0;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=255;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=255;
			flowing_para.backColor.b=0;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=FRONTBACK_NOFADE_EMPTY_NUM;
			flowing_para.light_num=FRONTBACK_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontback_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_FRONT_10W_BACK_1R_FLOWING_NOFADE:
			memset(&flowing_para,0x00,sizeof(_FLOWING_PARAMETER_));
			flowing_para.frontColor.r=255;
			flowing_para.frontColor.g=255;
			flowing_para.frontColor.b=255;

			flowing_para.backColor.r=255;
			flowing_para.backColor.g=0;
			flowing_para.backColor.b=0;

			flowing_para.flashtime=cur_speed;
			flowing_para.f_step=10;
			flowing_para.empty_num=FRONTBACK_NOFADE_EMPTY_NUM;
			flowing_para.light_num=FRONTBACK_NOFADE_LIGHT_NUM;

			flowing_para.flowdirection_reverse=cur_direction;
			flowing_para.flow_type="frontback_nofade";
			spileds_flowing_set2(&flowing_para);
			break;

		case SPILEDS_RAINBOW_DOUBLE_WAY_FADE:  // R->G->B
			if (ms_scan_cnt==0)
			{
				ms_scan_cnt=cur_speed-2;

				//ms_scan_cnt=5;
				//fade_step=16;

				if(RGBLED_LED_NUM<150)
					fade_step=10;//(255*3/RGBLED_LED_NUM);
				else
					fade_step=5;

				fade_step=RAINBOW_FADE_STEP;

				if(spiLedControl.led_r_buf>fade_step&&spiLedControl.led_g_buf<(255-fade_step)&&spiLedControl.led_b_buf<(1+fade_step))// R fade to G
				{
					spiLedControl.led_r_buf -=fade_step;
					spiLedControl.led_g_buf +=fade_step;
				}
				else if(spiLedControl.led_g_buf>fade_step&&spiLedControl.led_b_buf<(255-fade_step)&&spiLedControl.led_r_buf<(1+fade_step))// G fade to B
				{
					spiLedControl.led_g_buf -=fade_step;
					spiLedControl.led_b_buf +=fade_step;
				}
				else if(spiLedControl.led_b_buf>fade_step&&spiLedControl.led_r_buf<(255-fade_step)&&spiLedControl.led_g_buf<(1+fade_step)) // B fade to R
				{
					spiLedControl.led_b_buf -=fade_step;
					spiLedControl.led_r_buf +=fade_step;
				}
				else
				{
					spiLedControl.led_r_buf =0;
					spiLedControl.led_g_buf =255;
					spiLedControl.led_b_buf =0;
				}

				r_backup=spiLedControl.led_r_buf;
				g_backup=spiLedControl.led_g_buf;
				b_backup=spiLedControl.led_b_buf;

				for(u16 i = 0;i<RGBLED_LED_NUM;i++)
				{
					if(r_backup>fade_step&&g_backup<(255-fade_step)&&b_backup<(1+fade_step))// R fade to G
					{
						r_backup -=fade_step;
						g_backup +=fade_step;
					}
					else if(g_backup>fade_step&&b_backup<(255-fade_step)&&r_backup<(1+fade_step)) // G fade to B
					{
						g_backup -=fade_step;
						b_backup +=fade_step;
					}
					else if(b_backup>fade_step&&r_backup<(255-fade_step)&&g_backup<(1+fade_step)) // B fade to R
					{
						b_backup -=fade_step;
						r_backup +=fade_step;
					}

					if(cur_direction)
						SetPixelColor(i, Color(r_backup,g_backup,b_backup));
					else
						SetPixelColor(RGBLED_LED_NUM-1-i, Color(r_backup,g_backup,b_backup));

				}
		#ifdef NEW_FADEMODE_DRIVER_WAY
			if(spiLedControl.user_rhythm_type>SPEED_RHYTHM)
				break;
		#endif
				spileds_data_send(0);
				reset_delay(RESETTIME);

			}
			break;

#if 1
		case SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR:  // G->R->B

			if (ms_scan_cnt==0)
			{
				ms_scan_cnt=cur_speed-2;
				//ms_scan_cnt=25;

				#if 0
				if(RGBLED_LED_NUM<150)
					fade_step=10;//(255*3/RGBLED_LED_NUM);
				else
					fade_step=5;
				#endif

				fade_step=10;
#if 1

	#if 0
		// use fade table
				if(status_cnt==1)
				{
				 	 spiLedControl.led_g_buf=255-fantasycolor_fadetable[fantasy_fade_index];
					 spiLedControl.led_r_buf=fantasycolor_fadetable[fantasy_fade_index];

					 fantasy_fade_index++;
					 if(fantasy_fade_index>=FATASYCOLOR_FADE_NUM)
					 {
						status_cnt=2;
						 fantasy_fade_index=0;
					 }
				}
				else if(status_cnt ==2)
				{
					spiLedControl.led_r_buf =255-fantasycolor_fadetable[fantasy_fade_index];
					spiLedControl.led_b_buf =fantasycolor_fadetable[fantasy_fade_index];

					fantasy_fade_index++;
					if(fantasy_fade_index>=FATASYCOLOR_FADE_NUM)
					{
					   status_cnt=3;
						fantasy_fade_index=0;
					}
				}
				else if(status_cnt ==3)
				{
					spiLedControl.led_b_buf =255-fantasycolor_fadetable[fantasy_fade_index];
					spiLedControl.led_g_buf=fantasycolor_fadetable[fantasy_fade_index];

					fantasy_fade_index++;
					if(fantasy_fade_index>=FATASYCOLOR_FADE_NUM)
					{
					   status_cnt=1;
						fantasy_fade_index=0;
					}
				}
				else
				{
					spiLedControl.led_r_buf =0;
					spiLedControl.led_g_buf =255;
					spiLedControl.led_b_buf =0;
					status_cnt = 1;
					fantasy_fade_index=0;
				}

	#else
			// use calculate
				if(spiLedControl.led_g_buf&&spiLedControl.led_b_buf==0)
				{
					if(spiLedControl.led_g_buf>200)
						spiLedControl.led_g_buf -=5;
					else if(spiLedControl.led_g_buf>50)
						spiLedControl.led_g_buf -=20;
					else if(spiLedControl.led_g_buf>=5)
						spiLedControl.led_g_buf -=5;

					//spiLedControl.led_g_buf -=fade_step;
					spiLedControl.led_r_buf =255-spiLedControl.led_g_buf;
				}
				else if(spiLedControl.led_r_buf&&spiLedControl.led_g_buf==0)
				{
					if(spiLedControl.led_r_buf>200)
						spiLedControl.led_r_buf -=5;
					else if(spiLedControl.led_r_buf>50)
						spiLedControl.led_r_buf -=20;
					else if(spiLedControl.led_r_buf>=5)
						spiLedControl.led_r_buf -=5;

					//spiLedControl.led_r_buf -=fade_step;;
					spiLedControl.led_b_buf =255-spiLedControl.led_r_buf;
				}
				else if(spiLedControl.led_b_buf&&spiLedControl.led_r_buf==0)
				{

					if(spiLedControl.led_b_buf>200)
						spiLedControl.led_b_buf -=5;
					else if(spiLedControl.led_b_buf>50)
						spiLedControl.led_b_buf -=20;
					else if(spiLedControl.led_b_buf>=5)
						spiLedControl.led_b_buf -=5;

					//spiLedControl.led_b_buf -=fade_step;

					spiLedControl.led_g_buf =255-spiLedControl.led_b_buf;
				}
				else
				{
					spiLedControl.led_r_buf =0;
					spiLedControl.led_g_buf =255;
					spiLedControl.led_b_buf =0;
				}
	#endif

#else
				// 均匀 變化

				if(spiLedControl.led_g_buf>fade_step&&spiLedControl.led_r_buf<(255-fade_step)&&spiLedControl.led_b_buf<(1+fade_step))// G fade to B
				{
					spiLedControl.led_g_buf -=fade_step;
					spiLedControl.led_r_buf +=fade_step;
				}
				else if(spiLedControl.led_r_buf>fade_step&&spiLedControl.led_b_buf<(255-fade_step)&&spiLedControl.led_g_buf<(1+fade_step))// R fade to G
				{
					spiLedControl.led_r_buf -=fade_step;
					spiLedControl.led_b_buf +=fade_step;
				}
				else if(spiLedControl.led_b_buf>fade_step&&spiLedControl.led_g_buf<(255-fade_step)&&spiLedControl.led_r_buf<(1+fade_step)) // B fade to R
				{
					spiLedControl.led_b_buf -=fade_step;
					spiLedControl.led_g_buf +=fade_step;
				}
				else
				{
					spiLedControl.led_r_buf =0;
					spiLedControl.led_g_buf =255;
					spiLedControl.led_b_buf =0;
				}

#endif
				r_backup=spiLedControl.led_r_buf;
				g_backup=spiLedControl.led_g_buf;
				b_backup=spiLedControl.led_b_buf;
				status_cnt1 = status_cnt;
				fantasy_fade_index_backup=fantasy_fade_index;

				for(u16 i = 0;i<RGBLED_LED_NUM;i++)
				{
#if 1
	#if 0
					if(status_cnt1==1)
					{
						 g_backup =255-fantasycolor_fadetable[fantasy_fade_index_backup];
						 r_backup =fantasycolor_fadetable[fantasy_fade_index_backup];

						 fantasy_fade_index_backup++;
						 if(fantasy_fade_index_backup>=FATASYCOLOR_FADE_NUM)
						 {
							status_cnt1=2;
							 fantasy_fade_index_backup=0;
						 }
					}
					else if(status_cnt1 ==2)
					{
						r_backup =255-fantasycolor_fadetable[fantasy_fade_index_backup];
						b_backup =fantasycolor_fadetable[fantasy_fade_index_backup];

						fantasy_fade_index_backup++;
						if(fantasy_fade_index_backup>=FATASYCOLOR_FADE_NUM)
						{
						   status_cnt1=3;
							fantasy_fade_index_backup=0;
						}

					}
					else if(status_cnt1 ==3)
					{
						b_backup =255-fantasycolor_fadetable[fantasy_fade_index_backup];
						g_backup =fantasycolor_fadetable[fantasy_fade_index_backup];

						fantasy_fade_index_backup++;
						if(fantasy_fade_index_backup>=FATASYCOLOR_FADE_NUM)
						{
						   status_cnt1=1;
							fantasy_fade_index_backup=0;
						}
					}
	#else
					if(g_backup&&b_backup==0) // G fade to B
					{
						if(g_backup>200)
							g_backup -=10;
						else if(g_backup>50)
							g_backup -=20;
						else if(g_backup>=5)
							g_backup -=5;

						r_backup =255-g_backup;
					}
					else if(r_backup&&g_backup==0)// R fade to G
					{
						if(r_backup>200)
							r_backup -=5;
						else if(r_backup>50)
							r_backup -=20;
						else if(r_backup>=5)
							r_backup -=5;

						//r_backup -=fade_step;
						b_backup =255-r_backup;
					}
					else if(b_backup&&r_backup==0) // B fade to R
					{
						if(b_backup>200)
							b_backup -=5;
						else if(b_backup>50)
							b_backup -=20;
						else if(b_backup>=5)
							b_backup -=5;

						//b_backup -=fade_step;
						g_backup =255-b_backup;
					}
	#endif
#else
					if(g_backup>fade_step&&r_backup<(255-fade_step)&&b_backup<(1+fade_step)) // G fade to B
					{
						g_backup -=fade_step;
						r_backup +=fade_step;
					}
					else if(r_backup>fade_step&&b_backup<(255-fade_step)&&g_backup<(1+fade_step))// R fade to G
					{
						r_backup -=fade_step;
						b_backup +=fade_step;
					}
					else if(b_backup>fade_step&&g_backup<(255-fade_step)&&r_backup<(1+fade_step)) // B fade to R
					{
						b_backup -=fade_step;
						g_backup +=fade_step;
					}
#endif

					if(cur_direction)
						SetPixelColor(i, Color(r_backup,g_backup,b_backup));
					else
						SetPixelColor(RGBLED_LED_NUM-1-i, Color(r_backup,g_backup,b_backup));

				}
			}

			if(spiLedControl.tm_2ms_cnt%BRIGHTNUM_CHANGE_DETECT_SPEED==0)
			{
				brightnum_change_byenergy(1);
			}
			break;
#endif

			case SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR:  // G->R->B

				if (ms_scan_cnt==0)
				{
					ms_scan_cnt=cur_speed-2;
					//ms_scan_cnt=25;

					fade_step=10;

					if(status_cnt==1)
					{
						 spiLedControl.led_g_buf=255-fantasycolor_fadetable[fantasy_fade_index];
						 spiLedControl.led_r_buf=fantasycolor_fadetable[fantasy_fade_index];

						 fantasy_fade_index++;
						 if(fantasy_fade_index>=FATASYCOLOR_FADE_NUM)
						 {
							status_cnt=2;
							 fantasy_fade_index=0;
						 }
					}
					else if(status_cnt ==2)
					{
						spiLedControl.led_r_buf =255-fantasycolor_fadetable[fantasy_fade_index];
						spiLedControl.led_b_buf =fantasycolor_fadetable[fantasy_fade_index];

						fantasy_fade_index++;
						if(fantasy_fade_index>=FATASYCOLOR_FADE_NUM)
						{
						   status_cnt=3;
							fantasy_fade_index=0;
						}
					}
					else if(status_cnt ==3)
					{
						spiLedControl.led_b_buf =255-fantasycolor_fadetable[fantasy_fade_index];
						spiLedControl.led_g_buf=fantasycolor_fadetable[fantasy_fade_index];

						fantasy_fade_index++;
						if(fantasy_fade_index>=FATASYCOLOR_FADE_NUM)
						{
						   status_cnt=1;
							fantasy_fade_index=0;
						}
					}
					else
					{
						spiLedControl.led_r_buf =0;
						spiLedControl.led_g_buf =255;
						spiLedControl.led_b_buf =0;
						status_cnt = 1;
						fantasy_fade_index=0;
					}

					r_backup=spiLedControl.led_r_buf;
					g_backup=spiLedControl.led_g_buf;
					b_backup=spiLedControl.led_b_buf;
					status_cnt1 = status_cnt;
					fantasy_fade_index_backup=fantasy_fade_index;

					for(u16 i = 0;i<RGBLED_LED_NUM;i++)
					{
						if(status_cnt1==1)
						{
							 g_backup =255-fantasycolor_fadetable[fantasy_fade_index_backup];
							 r_backup =fantasycolor_fadetable[fantasy_fade_index_backup];

							 fantasy_fade_index_backup++;
							 if(fantasy_fade_index_backup>=FATASYCOLOR_FADE_NUM)
							 {
								status_cnt1=2;
								 fantasy_fade_index_backup=0;
							 }
						}
						else if(status_cnt1 ==2)
						{
							r_backup =255-fantasycolor_fadetable[fantasy_fade_index_backup];
							b_backup =fantasycolor_fadetable[fantasy_fade_index_backup];

							fantasy_fade_index_backup++;
							if(fantasy_fade_index_backup>=FATASYCOLOR_FADE_NUM)
							{
							   status_cnt1=3;
								fantasy_fade_index_backup=0;
							}

						}
						else if(status_cnt1 ==3)
						{
							b_backup =255-fantasycolor_fadetable[fantasy_fade_index_backup];
							g_backup =fantasycolor_fadetable[fantasy_fade_index_backup];

							fantasy_fade_index_backup++;
							if(fantasy_fade_index_backup>=FATASYCOLOR_FADE_NUM)
							{
							   status_cnt1=1;
								fantasy_fade_index_backup=0;
							}
						}



						if(cur_direction)
							SetPixelColor(i, Color(r_backup,g_backup,b_backup));
						else
							SetPixelColor(RGBLED_LED_NUM-1-i, Color(r_backup,g_backup,b_backup));

					}
				}
				if(spiLedControl.tm_2ms_cnt%BRIGHTNUM_CHANGE_DETECT_SPEED==0)
				{
					brightnum_change_byenergy(0);
				}
				break;
#if 0
		case SPILEDS_COLOR_CHASING:
			if (ms_scan_cnt==0)
			{
				ms_scan_cnt=cur_speed/2;

				if(status_cnt==1)
				{

					if(ledSpecificPosition)
						ledSpecificPosition--;
					else
						status_cnt=2;

					rgbled_data_clear();
					SetPixelColor(ledSpecificPosition, Color(0xff,0x00,0x00));
				}
				else if(status_cnt==2)
				{

					if(status_cnt1<4)
					{

						rgbled_data_clear();

						ms_scan_cnt=cur_speed*2;
						if((status_cnt1%2)==0)
						{

							ms_scan_cnt=cur_speed*4;
							for(u16 i = 0;i<RGBLED_LED_NUM;i++)
							{
								SetPixelColor(i, Color(0xff,0x00,0x00));
							}
						}

						status_cnt1++;
					}
					else if(status_cnt1<8)
					{
						ms_scan_cnt=cur_speed*2;
						rgbled_data_clear();
						if((status_cnt1%2)==0)
						{
							ms_scan_cnt=cur_speed*4;
							for(u16 i = 0;i<RGBLED_LED_NUM;i++)
							{
								SetPixelColor(i, Color(0xff,0xff,0xff));
							}
						}

						status_cnt1++;
						if(status_cnt1>=8)
						{
							status_cnt1=0;
							status_cnt=0;
						}
					}

				}
				else
				{
					rgbled_data_clear();
					SetPixelColor(ledSpecificPosition, Color(0xff,0x00,0x00));
					if(ledSpecificPosition<(RGBLED_LED_NUM-1))
						ledSpecificPosition++;
					else
						status_cnt=1;
				}
				spileds_data_send(0);
				reset_delay(RESETTIME);
			}

			break;
#endif
	}

	return ret;
}


 void spiLeds_spec_change_color(void)
{
	u32  temp;
	u32 enrgy_temp;
	static u8 level = 0;
	static u8 last_level = 0;
	static u8 energy_ts = 50;
	static  u8 music_energy_ts = 0;
    u32 max_sample_value=30800;

	enrgy_temp =get_spirgb_energy();

	//temp= enrgy_temp*255/(max_sample_value- spiLedControl.led_sounds_sensitivity*10)*2;
	temp=(enrgy_temp*spiLedControl.led_sounds_sensitivity)/max_sample_value;

	if(temp > 255)
		temp = 255;

	music_energy_ts++;   // scan time ++

	if(music_energy_ts == energy_ts)  // 100ms  once
	{
		music_energy_ts = 0;
		if(energy_ts != 1)
		{
			level = temp/8;

			if(level > 8)
			level %= 8;    // 8??余数

			//if((level == 1 || level ==2) &&( true == app_cur_task_check(APP_NAME_MUSIC)))
				//level = 0;
		}

		energy_ts = 30;

		if(last_level != level)
		{
			spileds_color_update(0,0,0);
			last_level = level;
			energy_ts = 1;
			return;
		}
		if(temp<3)
		{
			last_level = 0;
			spileds_color_update(0,0,0);
			return;
		}

		last_level = level;

		switch(level)
		{
			case 0:
			spileds_color_update(0,0,0x80);
			break;

			case 1:
			spileds_color_update(0,0x80,0);
			break;

			case 2:
			spileds_color_update(0x80,0x80,0);
			break;

			case 3:
			spileds_color_update(0,0xFF,0x80);
			break;

			case 4:
			spileds_color_update(0xFF,0,0x80);
			break;

			case 5:
			spileds_color_update(0,0xFF,0xFF);
			break;

			case 6:
			spileds_color_update(0xFF,0,0xFF);
			break;

			case 7:

			spileds_color_update(0xFF,0xFF,0);
			break;

			case 8:

			spileds_color_update(0xFF,0,0);
			break;

			default:
			spileds_color_update(0xFF,0,0);
			break;
		}
	}
}

void spiLeds_spec_change_bright(u32 spec_cur)
{
	u8  temp;
    u32 max_sample_value=30800;
	static u32 spec_bright=0;
	static u8	specdelayTmr=0;


	if(spiLedControl.fade_mode!=SPILEDS_SENSOR_MODE||spiLedControl.cur_page!=SPILED_FADEMODE_PAGE||spiLedControl.enable==0||spiLedControl.fade_pause_flag==1)
		return;


#if 0
	temp= spec_cur*255/max_sample_value*2;
#else
	temp= spec_cur*255/(max_sample_value- spiLedControl.led_sounds_sensitivity*10)*2;
#endif

	if(temp > 255)
	temp = 255;

	{
		static u8 cnt =0;
		cnt ++;
		if(cnt>100)
		{
			cnt =0;
			//printf("mic_V=%d\n",  temp);
		}
	}

	if(spec_bright>temp)
	{
		//specdelayTmr--;
		if(spec_bright>200)
		spec_bright-=20;
		else if(spec_bright>100)
		spec_bright-=10;
		else if(spec_bright>50)
		spec_bright-=5;
		else if(spec_bright>20)
		spec_bright-=1;
		else
		spec_bright=0;
	}
	else
		spec_bright=temp;

	if(spec_bright<15)
		rgbfadedir=1;
	else
		rgbfadedir=spec_bright;

	//printf("mic_V=%d\n",  rgbfadedir);

	//spiled_bright_reset(spec_bright);

	spileds_color_update(spiLedControl.led_r_buf*rgbfadedir/255,spiLedControl.led_g_buf*rgbfadedir/255,spiLedControl.led_b_buf*rgbfadedir/255);
}

//#define _USE_AVERAGE_
void spiLeds_spec_change_speed2(u32 spec_cur)
{
	static u32 spec_bright=0;
	static u32 spec_speed=0;
	static u8  specdelayTmr=0;
	static u8  speed_n,speed_backup;
	static u8  off_count;

	static u16 totalEnergyValue=0;
	static u8  averageEnergyValue,calculate_cnt;

	u32  temp;
    u32 max_sample_value=30800;


	if(spiLedControl.cur_page!=SPILED_FADEMODE_PAGE||spiLedControl.enable==0||spiLedControl.fade_pause_flag==1)
		return;

	//if(get_whether_speedrhythm()==0)
	//{
		//if(spiLedControl.fade_mode!=SPILEDS_SENSOR_SPEED)
		//	return;
	//}

	temp = spec_cur;

	if(spec_speed>temp)
	{

		if(specdelayTmr==0)
		{
			specdelayTmr=20;
		}
		else
		{
			specdelayTmr--;

			if(spec_speed>(10000*30))
				spec_speed -=(10000*10);
			else if(spec_speed>(5000*30))
				spec_speed -=(5000*10);
			else if(spec_speed>(2000*30))
				spec_speed -=(2000*10);
			else if(spec_speed>(1000*10))
				spec_speed -=(2000*10);

			return;
		}

	}
	else
		spec_speed=temp;

	if(spec_speed<(2000*30))
		speed_n=80;
	else if(spec_speed<5000*30)
		speed_n=20;
	else if(spec_speed<10000*30)
		speed_n=16;
	else if(spec_speed<30000*30)
		speed_n=12;
	else if(spec_speed<60000*30)
		speed_n=8;
	else if(spec_speed<(100000*30))
		speed_n=4;
	else
		speed_n=4;


#if 0
	{
		static u8 cnt =0;
		cnt ++;
		if(cnt>50)
		{
			cnt =0;
			printf("mic_V=%d spec_speed=%d speedn=%d \n",  temp,spec_speed,speed_n);
		}
	}
#endif
	if( speed_backup !=speed_n)
	{
		speed_backup=speed_n;
//		spiled_reflash_speed_reset(speed_backup);
		spiLedControl.led_reflash_speed =speed_backup; //55-speed_backup;
		if(ms_scan_cnt>2)
		ms_scan_cnt=2;
	}


}

#ifndef  MAX_MIC_SAMPLE_VAULE
#define  MAX_MIC_SAMPLE_VAULE  10000
#endif

void spiLeds_spec_change_speed(u32 spec_cur)
{
	static u32 spec_bright=0;
	static u32 spec_speed=0;
	static u8  specdelayTmr=0;
	static u8  speed_n,speed_backup;
	static u8  off_count;

	static u16 totalEnergyValue=0;
	static u8  averageEnergyValue,calculate_cnt;

	u32  temp;
    u32 max_sample_value=30800;


	if(spiLedControl.cur_page!=SPILED_FADEMODE_PAGE||spiLedControl.enable==0||spiLedControl.fade_pause_flag==1)
		return;

//	if(get_whether_speedrhythm()==0)
	//{
		//if(spiLedControl.fade_mode!=SPILEDS_SENSOR_SPEED)
		//	return;
	//}

#if 0//defined(_USE_AVERAGE_)
	temp= spec_cur*100/max_sample_value;

	if(temp > 100)
		temp = 100;

    calculate_cnt++;

	totalEnergyValue+=temp;

	if (calculate_cnt >= 10)
	{
		averageEnergyValue=(totalEnergyValue/10);
		totalEnergyValue=0;
		calculate_cnt=0;

		if(averageEnergyValue<10)
			reduce_step=1;
		else if(averageEnergyValue<20)
			reduce_step =2;
		else if(averageEnergyValue<50)
			reduce_step =4;
		else if(averageEnergyValue<80)
			reduce_step =5;
		else if(averageEnergyValue<=100)
			reduce_step =8;

		printf("AverageEnergyValue:%d \n",averageEnergyValue);
	}
#else
#ifdef NEW_SAMPLE_VAULE_MODE

//temp=(spec_cur*50/MAX_MIC_SAMPLE_VAULE);

temp=spec_cur-spec_cur*spiLedControl.led_sounds_sensitivity/(255*2);

temp=(temp*50/MAX_MIC_SAMPLE_VAULE);

//temp=5000-spiLedControl.led_sounds_sensitivity*5000/(255*2);
//if(spec_cur>temp)

//temp = 50;
//else
//	temp = 0;
//printf("l=%d  s=%d\n",temp,spec_cur);

#else
temp= spec_cur*50/(max_sample_value- spiLedControl.led_sounds_sensitivity*10)*2; // amp 2//3
#endif

	if(temp > 50)
		temp = 50;
	// for bright
#if 0
		if(temp<5)
		{
			off_count++;
			if(off_count>100)
			{
				spec_bright=0;
				spiled_bright_reset(spec_bright);
			}
			else if(off_count>50)
			{
				spec_bright=50;
				spiled_bright_reset(spec_bright);
			}
		}
		else
		{
			off_count=0;
			spec_bright=255;
			spiled_bright_reset(spec_bright);
		}

#endif

	if(spec_speed>temp)
	{
		if(specdelayTmr==0)
		{
			specdelayTmr=20;
		}
		else
		{
			specdelayTmr--;
		#if 1
			if(spec_speed>=2)
			spec_speed -=2;
		#else
			if(spec_speed>80)
				spec_speed-=5;
			else if(spec_speed>50)
				spec_speed-=10;
			else if(spec_speed>20)
				spec_speed-=1;
			else
				spec_speed=0;
		#endif
			return;
		}
	}
	else
		spec_speed=temp;


#if defined(ONE_CHIP_DRIVE_THREE_LEDS)||(RGBLED_LED_NUM<=80)
	if(spec_speed<5)
		speed_n=100;
	else if(spec_speed<10)
		speed_n=60;
	else if(spec_speed<15)
		speed_n=48;
	else if(spec_speed<20)
		speed_n=36;
	else if(spec_speed<25)
		speed_n=28;
	else if(spec_speed<30)
		speed_n=24;
	else if(spec_speed<35)
		speed_n=20;
	else if(spec_speed<40)
		speed_n=16;
	else if(spec_speed<45)
		speed_n=12;
	else
		speed_n=12;

#else

	if(spec_speed<5)
		speed_n=80;
	else if(spec_speed<10)
		speed_n=20;
	else if(spec_speed<15)
		speed_n=16;
	else if(spec_speed<20)
		speed_n=12;
	else if(spec_speed<25)
		speed_n=10;
	else if(spec_speed<30)
		speed_n=8;
	else if(spec_speed<35)
		speed_n=6;
	else if(spec_speed<40)
		speed_n=6;
	else if(spec_speed<45)
		speed_n=4;
	else
		speed_n=4;
#endif


	//speed_n=rgbfadedir*100/255;
#if 0
	{
		static u8 cnt =0;
		cnt ++;
		if(cnt>50)
		{
			cnt =0;
			printf("mic_V=%d spec_speed=%d speedn=%d \n",  temp,spec_speed,speed_n);
		}
	}
#endif
	if( speed_backup !=speed_n)
	{
		speed_backup=speed_n;
//		spiled_reflash_speed_reset(speed_backup);
		spiLedControl.led_reflash_speed =speed_backup; //55-speed_backup;
		if(ms_scan_cnt>2)
		ms_scan_cnt=2;
	}

#endif

}

void spiLeds_spec_change_num(u32 spec_cur)
{

//    u32 max_sample_value=5500000;
//    u32 max_sample_value=4000000;
    u32 max_sample_value=30800;
	u16 light_num, temp;

	static u32 spec_num=0;
	static u8	specdelayTmr=0;


	if(spiLedControl.fade_mode!=SPILEDS_SENSOR_NUM||spiLedControl.cur_page!=SPILED_FADEMODE_PAGE||spiLedControl.enable==0||spiLedControl.fade_pause_flag==1)
		return;


#if 0
	temp= spec_cur*RGBLED_LED_NUM/max_sample_value;
#else
	temp= spec_cur*RGBLED_LED_NUM/(max_sample_value- spiLedControl.led_sounds_sensitivity*50);
#endif
	if(temp > RGBLED_LED_NUM)
	temp = RGBLED_LED_NUM;

	if(spec_num>temp)
	{
		if(specdelayTmr==0)
		{
			specdelayTmr=4;
		}
		else
		{
			if(spec_num>200)
			spec_num-=10;
			else if(spec_num>100)
			spec_num-=5;
			else if(spec_num>50)
			spec_num-=2;
			else if(spec_num>1)
			spec_num-=1;
			else
			spec_num=0;

			return;
		}
	}
	else
		spec_num=temp;

	if(spec_num==0)
		light_num=1;
	else
		light_num=spec_num;

	//printf("mic_V=%d\n",  rgbfadedir);

	for(u16 i =0;i<RGBLED_LED_NUM;i++)
	{
	#if defined(SPI_LED_ARRANGE_MODE)&&(SPI_LED_ARRANGE_MODE==SPI_LED_LINE_DOWM)
	if(i<light_num)
			SetPixelColor(RGBLED_LED_NUM-1-i, Color(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf));
		else
			SetPixelColor(RGBLED_LED_NUM-1-i, Color(0,0,0));
	#else
	if(i<light_num)
				SetPixelColor(i, Color(spiLedControl.led_r_buf,spiLedControl.led_g_buf,spiLedControl.led_b_buf));
			else
				SetPixelColor(i, Color(0,0,0));

	#endif
	}

	spileds_data_send(0);
//	reset_delay(RESETTIME);


}




void spiLeds_spec_display(u32 spec_cur)
{
//	spiLeds_spec_change_speed(spec_cur);
	spiLeds_spec_change_bright(spec_cur);
	spiLeds_spec_change_num(spec_cur);
}
 bool  is_spi_led_on_off(void)
 {
	 return spiLedControl.enable;
 }

 bool  is_spi_led_music_mode(void)
 {
  if(spiLedControl.fade_mode>=SPILEDS_SENSOR_NUM&&spiLedControl.fade_mode<=SPILEDS_SENSOR_MODE3&&spiLedControl.cur_page==SPILED_FADEMODE_PAGE)
	 return 1;

  return 0;
 }




 void spiled_onoff_set(bool onoff)
{

	if (spiLedControl.init_flag == 0)
	{
		return;
	}

	spiLedControl.enable = onoff;
     if(spiLedControl.enable)
          {
                   #ifdef DISABLE_WY_SLOWLY_CHANGE
          		 power_on_dir_power();
                 #endif
                   #if defined(XIE_LIGHT)
                    if(spiLedControl.led_bright<=LITTLE_LIGHT_BRIGHT||(spiLedControl.led_w_buf<=LITTLE_LIGHT_BRIGHT&&spiLedControl.led_y_buf<=LITTLE_LIGHT_BRIGHT))
                    {
                		power_on_dir_power();

                    }
                #endif

          }

	if(onoff ==0)
	{
	#ifdef USER_LED_WY_PORT
       WY_LED_OFF();
       #endif
		if(spiLedControl.off_timer)
		{
			sys_timeout_del(spiLedControl.off_timer);
			spiLedControl.off_timer=0;
		}

	}
}

// main page
  void user_spiled_color_set(u8 r,u8 g, u8 b)
 {

	 spiLedControl.cur_page = SPILED_MAIN_PAGE;
	 spiLedControl.enable = 1;
	 spiLedControl.fade_pause_flag=0;

	 //spiLedControl.led_reflash_speed=10;	//8 COLOR  FADE TIME

	 spiLedControl.led_r_buf = r;
	 spiLedControl.led_g_buf = g;
	 spiLedControl.led_b_buf = b;

 }
  void user_spiled_post_color_set(uint32_t  colors, u8 start_post,u8 number,u8 updata)
 {
	  u16  total=0,i,j;
	  spiLedControl.cur_page = SPILED_NOR_ON_PAGE;
	  spiLedControl.enable = 1;
	  spiLedControl.fade_pause_flag=0;
	  spiLedControl.led_bright=255;
	for( i =0;i<number;i++)
				  {
				  SetPixelColor(start_post+i, colors);

				  }
             if(updata)
		  spileds_data_send(0);

 }

 void user_spiled_segment_color_set(uint32_t  *colors, u8 *ervery_segment_numer,u8 segment)
{
     u16  total=0,i,j;
	 spiLedControl.cur_page = SPILED_NOR_ON_PAGE;
	 spiLedControl.enable = 1;
	 spiLedControl.fade_pause_flag=0;
	 spiLedControl.led_bright=255;
	 for( j=0;j<segment;j++)
	 	{

                       for( i =0;i<ervery_segment_numer[j];i++)
         		 {
         		 SetPixelColor(total+i, colors[j]);

         		 }
			   total+=ervery_segment_numer[j];


	 	}

		 spileds_data_send(0);

}


 void spiled_color_set(u8 *data)
{
	if (data == NULL)
	{
		return;
	}

	spiLedControl.cur_page = SPILED_MAIN_PAGE;
	spiLedControl.enable = 1;
	spiLedControl.fade_pause_flag=0;

	spiLedControl.led_bright = MAX_BRIGHT;
	//spiLedControl.led_reflash_speed=10;  //8 COLOR  FADE TIME

	spiLedControl.led_r_buf = data[0];
	spiLedControl.led_g_buf = data[1];
	spiLedControl.led_b_buf = data[2];

}

#if 0
static void led_flash_init(void)
{
	mus_led->u.led_flash.count = 0;
	mus_led->u.led_flash.index = LED_INDEX_R;
	mus_led->u.led_flash.enable = 0;
}

static void rgb_breathe_init(void)
{
	//P_FUNC;
	mus_led->u.rgb_breathe.dir = 1;
	mus_led->u.rgb_breathe.index = LED_INDEX_R;
	mus_led->u.rgb_breathe.duty = 0;
}
#endif

//fade mode page

u8 get_whether_is_codemode_autoswitch(void)
{
	if(spiLedControl.fademode_auto_switch==11)
		return 1;
	else
		return 0;
}

u8 get_whether_is_usermodeswitch(void)
{
	if(spiLedControl.fademode_auto_switch==3)
		return 1;
	else
		return 0;
}

u8 get_whether_is_specifswitchmode(void)
{
	if(spiLedControl.fademode_auto_switch==2)
		return 1;
	else
		return 0;
}


u8 get_whether_is_autoswitchmode(void)
{
	if(spiLedControl.fademode_auto_switch==1)
		return 1;
	else
		return 0;
}


void clear_fademode_autoswitch(void)
{
	if(spiLedControl.fademode_auto_switch)
		spiLedControl.fademode_auto_switch=0;

	spiLedControl.halfs_cnt=0;
}

void spispecifytable_reverse_set(u8 reverse_flag,u8 current_tableindex)
{
	#if defined (SUPPORT_CUSTOMER_CONFIG_LEDMODE)
		if(reverse_flag)
			spiLedControl.spispecify_table[current_tableindex].reverse_flag  =  1;
		else
			spiLedControl.spispecify_table[current_tableindex].reverse_flag  =  0;
	#else

		if(reverse_flag)
			spiLedControl.spispecify_table[current_tableindex].reverse_and_speedrhythm_flag |= BIT(1);
		else
			spiLedControl.spispecify_table[current_tableindex].reverse_and_speedrhythm_flag &= ~BIT(1);

	#endif
}



 void spiled_fademode_set(spiled_fademode_e  mode)
{
	spiLedControl.enable = 1;
	spiLedControl.fade_pause_flag=0;
	if(spiLedControl.cur_page!=SPILED_FADEMODE_PAGE) // change speed when first time switch to fade mode
	{
	//	spiLedControl.led_reflash_speed=SPI_FADEMODE_SPEED_DEFAULT;
		spiLedControl.cur_page = SPILED_FADEMODE_PAGE;
	}

	spiLedControl.fade_mode =mode;

	//spiLedControl.led_bright=MAX_BRIGHT;
	//spiLedControl.led_reflash_speed=40;
	status_cnt=0;
	ms_scan_cnt=0;
	if(spiLedControl.fade_mode==SPILEDS_RED_SLOW_BREATH)
	rgbfadedir =255;

	//spiLedControl.fademode_auto_switch=0;
	spiLedControl.halfs_cnt=0;

	filter_speedrhythm_mode(spiLedControl.fade_mode);

}

/*

struct
{
	color
}mode_type


usermode_info defualt_table[30]={}  //vm


typedef sturct _USER_MODE_INFO_
{
	mode_type;
	mode_bright;
	mode_speed;
	mode_way;
	mode_melody;
	color_table[];
	sensitive;
}usermode_info

*/

static void spiled_fademode_set3(spiled_fademode_e mode,u8 bright ,u8 speed)
{
	spiLedControl.enable = 1;
	spiLedControl.fade_pause_flag=0;

	spiLedControl.cur_page = SPILED_FADEMODE_PAGE;
	spiLedControl.fade_mode =mode;
	status_cnt=0;
	ms_scan_cnt=0;

	spiLedControl.fademode_auto_switch=0;
	spiLedControl.halfs_cnt=0;

	spiLedControl.led_bright=bright;
	//spiLedControl.led_reflash_speed=40;
	spiLedControl.led_reflash_speed = speed;
//	spiLedControl.immediately_reflash_flag=1;
	filter_speedrhythm_mode(spiLedControl.fade_mode);

}

#ifdef SPECIFY_MODE_HAVE_OWN_STATUS

static void spiled_fademode_set2(spiled_fademode_e  mode,void* a)
{
	SPECIFY_MODE_VAR * s_mode_var=a;

	spiLedControl.enable = 1;
	spiLedControl.fade_pause_flag=0;

	if(spiLedControl.cur_page!=SPILED_FADEMODE_PAGE) // change speed when first time switch to fade mode
	{
		//spiLedControl.led_reflash_speed=SPI_FADEMODE_SPEED_DEFAULT;
		spiLedControl.cur_page = SPILED_FADEMODE_PAGE;
	}

	status_cnt=0;
	ms_scan_cnt=0;
	//spiLedControl.fademode_auto_switch=0;
	spiLedControl.halfs_cnt=0;
	ms_smooth_cnt=0;
	spiLedControl.immediately_reflash_flag=1;
       if(spiLedControl.led_r_buf==0&&spiLedControl.led_g_buf==0&&spiLedControl.led_b_buf==0)
       	{
         spiLedControl.led_g_buf=255;
       	}
     if(spiLedControl.led_bright==0)
   	spiLedControl.led_bright=255;

#if defined (SUPPORT_CUSTOMER_CONFIG_LEDMODE)
	search_list_set_fade(mode);
#else
	spiLedControl.fade_mode = mode;
#endif

	if(s_mode_var!=NULL)
	{
		spiLedControl.led_bright= s_mode_var->specify_brightness;
        		if(get_whether_speedrhythm()==0)
        			spiLedControl.led_reflash_speed= s_mode_var->specify_speed;
#if defined (SUPPORT_CUSTOMER_CONFIG_LEDMODE)
		spiLedControl.flowing_reverse_on = s_mode_var->reverse_flag;
		spiLedControl.user_rhythm_type = s_mode_var->rhythm_type;
#else
		spiLedControl.flowing_reverse_on = (s_mode_var->reverse_and_speedrhythm_flag&BIT(1));
		if(s_mode_var->reverse_and_speedrhythm_flag&BIT(0))
			set_speed_rhythm_flag(1);
		printf("set2 spi led_bright=%x,led_speed=%x,led_reverse=%x,led_rhythm=%x ",spiLedControl.led_bright,spiLedControl.led_reflash_speed,spiLedControl.flowing_reverse_on,spiLedControl.speed_rhythm_onoff);
#endif




	}

	filter_speedrhythm_mode(spiLedControl.fade_mode);

}

#endif


#ifdef  LED_DIR_UP
#define MAX_SENSORMODE_NUM  7

SPECIFY_MODE_VAR sensormode_config_table[MAX_SENSORMODE_NUM+1]={
	{255,40,SPILEDS_SENSOR_NUM,0},
	{255,40,SPILEDS_SENSOR_NUM,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},
	{255,40,SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_SENSOR_NUM,0},
	{255,40,SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_CYAN_FLOWING_FADE_CLOSE_SENSOR,0},

};

#elif defined(SPI_LED_ARRANGE_MODE)
#define MAX_SENSORMODE_NUM  10

SPECIFY_MODE_VAR sensormode_config_table[MAX_SENSORMODE_NUM+1]={
	{255,40,SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE,0},


	{255,40,SPILEDS_MIXCOLOR_FLOWING_NO_FADE,0},
	{255,40,SPILEDS_RED_BLANK_FLOWING_FADE,0},

	{255,40,SPILEDS_BLUE_BLANK_FLOWING_FADE,0},
	{255,40,SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE,0},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,120,SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE,0},  //rgb 1
	{255,40,SPILEDS_RAINBOW_FADE,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},
	{255,40,SPILEDS_RAINBOW_SLOW_FADE,0},


};


#elif defined(TX_BOX_LED)
#define MAX_SENSORMODE_NUM  49

SPECIFY_MODE_VAR sensormode_config_table[MAX_SENSORMODE_NUM+1]={
	{255,40,SPILEDS_SENSOR_NUM,0},


	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},
	{255,40,SPILEDS_SENSOR_NUM,0},
	{255,40,SPILEDS_SENSOR_NUM,0},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,120,SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE,0},  //rgb 1
	{255,40,SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},



	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},
		{255,40,SPILEDS_SENSOR_NUM,0},
	{255,40,SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE,3},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,90,SPILEDS_Y_P_C_MIXCOLOR_SINGLE_FLOWING_NO_FADE,0}, //ypc1
	{255,40,SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},


	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},
		{255,40,SPILEDS_SENSOR_NUM,0},
	{255,40,SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE,3},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,30,SPILEDS_SIXCOLOR_MIXCOLOR_SINGLE_FLOWING_NO_FADE,0},// six1
	{255,40,SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},


	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},
		{255,40,SPILEDS_SENSOR_NUM,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,120,SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE,0},  //rgb2
	{255,40,SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_SENSOR_NUM,0},


	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},
	{255,20,SPILEDS_FRONT_10P_BACK_1C_FLOWING_NOFADE,1},
	{255,20,SPILEDS_FRONT_10P_BACK_1C_FLOWING_NOFADE,3},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,90,SPILEDS_Y_P_C_MIXCOLOR_SINGLE_FLOWING_NO_FADE,0}, //ypc2
	{255,40,SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},



	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},
	{255,40,SPILEDS_MIXCOLOR_FLOWING_NO_FADE,1},
	{255,40,SPILEDS_MIXCOLOR_FLOWING_NO_FADE,3},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,30,SPILEDS_SIXCOLOR_MIXCOLOR_SINGLE_FLOWING_NO_FADE,0},//six2
	{255,40,SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},


	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},
	{255,40,SPILEDS_SENSOR_NUM,0},
	{255,40,SPILEDS_SENSOR_NUM,0},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,120,SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE,0},  //rgb3
	{255,40,SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},


};


#elif defined(LAST_USERMODE_ENABLE_AUTOSWITCH)



#if 1
#define MAX_SENSORMODE_NUM  49

SPECIFY_MODE_VAR sensormode_config_table[MAX_SENSORMODE_NUM+1]={
	{255,40,SPILEDS_FRONT_RED_BACK_BLUE_FLOWING_FADE,1},


	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},
	{255,40,SPILEDS_FRONT_RED_BACK_BLUE_FLOWING_FADE,1},
	{255,40,SPILEDS_FRONT_RED_BACK_BLUE_FLOWING_FADE,3},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,120,SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE,0},  //rgb 1
	{255,40,SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},



	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},
	{255,40,SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE,1},
	{255,40,SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE,3},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,90,SPILEDS_Y_P_C_MIXCOLOR_SINGLE_FLOWING_NO_FADE,0}, //ypc1
	{255,40,SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},


	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},
	{255,40,SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE,1},
	{255,40,SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE,3},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,30,SPILEDS_SIXCOLOR_MIXCOLOR_SINGLE_FLOWING_NO_FADE,0},// six1
	{255,40,SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},


	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,1},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,120,SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE,0},  //rgb2
	{255,40,SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},


	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},
	{255,20,SPILEDS_FRONT_10P_BACK_1C_FLOWING_NOFADE,1},
	{255,20,SPILEDS_FRONT_10P_BACK_1C_FLOWING_NOFADE,3},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,90,SPILEDS_Y_P_C_MIXCOLOR_SINGLE_FLOWING_NO_FADE,0}, //ypc2
	{255,40,SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},



	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},
	{255,40,SPILEDS_MIXCOLOR_FLOWING_NO_FADE,1},
	{255,40,SPILEDS_MIXCOLOR_FLOWING_NO_FADE,3},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,30,SPILEDS_SIXCOLOR_MIXCOLOR_SINGLE_FLOWING_NO_FADE,0},//six2
	{255,40,SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},


	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},
	{255,40,SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE,1},
	{255,40,SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE,3},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,120,SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE,0},  //rgb3
	{255,40,SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,0},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,3},


};

/*
#else
#define MAX_SENSORMODE_NUM  28

SPECIFY_MODE_VAR sensormode_config_table[MAX_SENSORMODE_NUM+1]={
	{255,40,SPILEDS_FRONT_RED_BACK_BLUE_FLOWING_FADE,1},

 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},

	{255,40,SPILEDS_FRONT_RED_BACK_BLUE_FLOWING_FADE,1},

 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},

	{255,120,SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE,0},
	//{255,40,SPILEDS_FRONT_RED_BACK_BLUE_FLOWING_FADE,3},

	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,40,SPILEDS_MIXCOLOR_FLOWING_NO_FADE,1},

	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,90,SPILEDS_Y_P_C_MIXCOLOR_SINGLE_FLOWING_NO_FADE,0},
	//{255,40,SPILEDS_MIXCOLOR_FLOWING_NO_FADE,3},

 	{255,40,SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE_OPEN_SENSOR,0},

	{255,40,SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE,1},

 	{255,40,SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE_OPEN_SENSOR,0},

	{255,30,SPILEDS_SIXCOLOR_MIXCOLOR_SINGLE_FLOWING_NO_FADE,0},
	//{255,40,SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE,3},

	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},

	{255,40,SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE,1},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},

	{255,120,SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE,0},
	//{255,40,SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE,3},

	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,1},
 	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_FADE,1},

	{255,90,SPILEDS_Y_P_C_MIXCOLOR_SINGLE_FLOWING_NO_FADE,0},
 	//{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,0},

	{255,40,SPILEDS_G_W_R_MIXCOLOR_FLOWING_NO_FADE,1},
	{255,40,SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE_OPEN_SENSOR,0},

	{255,30,SPILEDS_SIXCOLOR_MIXCOLOR_SINGLE_FLOWING_NO_FADE,0},
//	{255,40,SPILEDS_B_W_R_MIXCOLOR_FLOWING_NO_FADE,3},
	{255,40,SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE_OPEN_SENSOR,0},

	{255,40,SPILEDS_FRONT_10P_BACK_1C_FLOWING_NOFADE,1},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},

	{255,40,SPILEDS_FRONT_10P_BACK_1C_FLOWING_NOFADE,3},
	{255,40,SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,0},

};*/
#endif

#endif

void usermode_switch_halfs_process(void)
{

		if(get_whether_is_autoswitchmode())
		{
			if(spiLedControl.halfs_cnt++>=20)
			{
				spiLedControl.halfs_cnt=0;

				if(++spiLedControl.fade_mode>SPILEDS_METEOR_FLOWING)
					spiLedControl.fade_mode=SPILEDS_RAINBOW_FADE;

				if(spiLedControl.fade_mode==SPILEDS_SENSOR_MODE)
					spiLedControl.fade_mode++;

				printf("------------spiLedControl.fade_mode=%d\n",spiLedControl.fade_mode);

				spiled_fademode_set(spiLedControl.fade_mode);
			}
		}
		else if(get_whether_is_specifswitchmode())
		{
			if(spiLedControl.halfs_cnt++>20)
			{
				spiLedControl.halfs_cnt=0;

				if(++spiLedControl.autoswitch_num>=SPECIFY_MODE_NUM)
					spiLedControl.autoswitch_num=0;

				printf("------------autoswitch_num=%d,halfs_cnt=%d \n",spiLedControl.autoswitch_num,spiLedControl.halfs_cnt );

				{
					u16 cache_mode=0;

				#if defined (SUPPORT_CUSTOMER_CONFIG_LEDMODE)
					cache_mode= spiLedControl.spispecify_table[spiLedControl.autoswitch_num].specify_fademode;
				#else
				       cache_mode= spiLedControl.spispecify_table[spiLedControl.autoswitch_num].specify_fademode+1;
				#endif
					spiled_fademode_set2(cache_mode,&(spiLedControl.spispecify_table[spiLedControl.autoswitch_num]));
				}
			}
		}


#ifdef LAST_USERMODE_AUTOSWITCH_ONLY_USER_TABLE
		else if(get_whether_is_usermodeswitch())
		{
			if(spiLedControl.halfs_cnt++>20)
			{
				spiLedControl.halfs_cnt=0;

				if(++spiLedControl.autoswitch_num>MAX_USERMODE_NUM)
					spiLedControl.autoswitch_num=1;

		               spiLedControl.fade_mode=spiled_usermode_table[spiLedControl.autoswitch_num];
		              spiled_fademode_set(spiLedControl.fade_mode);

					if(spiLedControl.autoswitch_num>5)
                                          spiLedControl.halfs_cnt=15;
				printf("-----------LAST-autoswitch_num=%d,halfs_cnt=%d \n",spiLedControl.autoswitch_num,spiLedControl.halfs_cnt );

			  //  spiled_fademode_set2(sensormode_config_table[spiLedControl.autoswitch_num].specify_fademode,&(sensormode_config_table[spiLedControl.autoswitch_num]));

			}
		}

#elif defined(LAST_USERMODE_ENABLE_AUTOSWITCH)
		else if(get_whether_is_usermodeswitch())
		{
			if(spiLedControl.halfs_cnt++>10)
			{
				spiLedControl.halfs_cnt=0;

				printf("-----------LAST-autoswitch_num=%d,halfs_cnt=%d \n",spiLedControl.autoswitch_num,spiLedControl.halfs_cnt );
				if(++spiLedControl.autoswitch_num>MAX_SENSORMODE_NUM)
					spiLedControl.autoswitch_num=1;

			    spiled_fademode_set2(sensormode_config_table[spiLedControl.autoswitch_num].specify_fademode,&(sensormode_config_table[spiLedControl.autoswitch_num]));

			}
		}
#endif
#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
		else if(get_whether_is_codemode_autoswitch())
		{
			if(spiLedControl.halfs_cnt++>10)
			{
				spiLedControl.halfs_cnt=0;


				if(++spiLedControl.autoswitch_num>(MAX_DEFAULT_MODENUM+customspileds_sequence.list_length-1))
					spiLedControl.autoswitch_num=1;

				printf("------------codemode_autoswitch_num=%d,halfs_cnt=%d \n",spiLedControl.autoswitch_num,spiLedControl.halfs_cnt );

 				if(spiLedControl.autoswitch_num<MAX_DEFAULT_MODENUM)
				{
					memcpy(&custom_spiledmode_info,&default_spiledmode_table[spiLedControl.autoswitch_num],sizeof(CUSTOM_LEDMODE_INFO));
				}
				else
				 {
				 	 {
					 	u8 custom_position =spiLedControl.autoswitch_num-MAX_DEFAULT_MODENUM;
						memcpy(&custom_spiledmode_info,&customspileds_sequence.modes_table[custom_position],sizeof(CUSTOM_LEDMODE_INFO));
					}
				 }

				 spiled_customer_fademode_set(&custom_spiledmode_info);

			}
		}
#endif

}


void fademode_speed_filter(void)
{
	//spiLedControl.fade_mode =mode;
#if( BYLE_APP_TYPE== SPEAKER_APP||BYLE_APP_TYPE== BTLINK_APP)||defined(WS_PWR01)
	if(spiLedControl.cur_page==SPILED_FADEMODE_PAGE)
	{
		if(spiLedControl.fade_mode ==SPILEDS_SIXCOLOR_MIXCOLOR_SINGLE_FLOWING_NO_FADE)
			spiLedControl.led_reflash_speed=30;
		else if(spiLedControl.fade_mode ==SPILEDS_Y_P_C_MIXCOLOR_SINGLE_FLOWING_NO_FADE)
			spiLedControl.led_reflash_speed=90;
		else if(spiLedControl.fade_mode==SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE)
			spiLedControl.led_reflash_speed=120;
		else if(spiLedControl.fade_mode>=SPILEDS_RAINBOW_FADE&&spiLedControl.fade_mode<=SPILEDS_SUNSET)
			spiLedControl.led_reflash_speed=SPI_FADEMODE_SPEED_DEFAULT;
		else
			spiLedControl.led_reflash_speed=SPI_FADEMODE_SPEED_DEFAULT;
	}
#endif

}

#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
static s8 spiled_getmode_timeid = -1;
u8 spiled_slave_sendtimes =0;



static void  get_default_modeinfo(void )
{
	u8 cmd_rsp_buffer[80];
	u8 list_index =0;

	if (spiled_slave_sendtimes > 0)
	{
		u8 list_index =MAX_CODE_LIST_NUM -spiled_slave_sendtimes;

		printf("list_index =%d \n",list_index);

		memset(cmd_rsp_buffer,0,sizeof(cmd_rsp_buffer));

		if(list_index<MAX_DEFAULT_MODENUM)
		{
			u8 i= list_index%MAX_DEFAULT_MODENUM;

			if(default_spiledmode_table[i].enable)
			{
				cmd_rsp_buffer[0] = default_spiledmode_table[i].index;
				cmd_rsp_buffer[1] = default_spiledmode_table[i].enable;
				cmd_rsp_buffer[2] = default_spiledmode_table[i].type;
				cmd_rsp_buffer[3] = default_spiledmode_table[i].flow_way;
				cmd_rsp_buffer[4] = default_spiledmode_table[i].bright;
				cmd_rsp_buffer[5] = speed_convert(default_spiledmode_table[i].speed);
				cmd_rsp_buffer[6] = default_spiledmode_table[i].color_num*4;
				cmd_rsp_buffer[7] = default_spiledmode_table[i].colornum_modify_allowable;

				if(default_spiledmode_table[i].color_num)
				memcpy(&cmd_rsp_buffer[8],&default_spiledmode_table[i].color_table, default_spiledmode_table[i].color_num*4);

				u8 name_length_index=default_spiledmode_table[i].color_num*4+8;
				cmd_rsp_buffer[name_length_index] =default_spiledmode_table[i].name_length;

				printf("defaultname[%d]=%s\n",i,default_spiledmode_table[i].modeName);

				if(default_spiledmode_table[i].name_length)
				memcpy(&cmd_rsp_buffer[name_length_index+1], &default_spiledmode_table[i].modeName,default_spiledmode_table[i].name_length );

				u8 total_length =name_length_index+default_spiledmode_table[i].name_length+1;
				user_ble_send_packege(SLAVE_GET_DEFAULT_LED_INFO, cmd_rsp_buffer, total_length,SEND_NOW);
			}
		}
		else
		{
			u8 j=list_index-MAX_DEFAULT_MODENUM;


			//sequenceInfo.list_length
			if(j<customspileds_sequence.list_length)
			{
				//u8 mode_id=sequenceInfo.custom_mode_ids[i];
				//for(u8 j=0; j<MAX_CUSTOMMODE_NUM; j++)
				{
						if(customspileds_sequence.modes_table[j].enable)
						{
							cmd_rsp_buffer[0] = customspileds_sequence.modes_table[j].index;
							cmd_rsp_buffer[1] = customspileds_sequence.modes_table[j].enable;
							cmd_rsp_buffer[2] = customspileds_sequence.modes_table[j].type;
							cmd_rsp_buffer[3] = customspileds_sequence.modes_table[j].flow_way;
							cmd_rsp_buffer[4] = customspileds_sequence.modes_table[j].bright;
							cmd_rsp_buffer[5] = speed_convert(customspileds_sequence.modes_table[j].speed);
							cmd_rsp_buffer[6] = customspileds_sequence.modes_table[j].color_num*4;
							cmd_rsp_buffer[7] = customspileds_sequence.modes_table[j].colornum_modify_allowable;

							if(customspileds_sequence.modes_table[j].color_num)
							memcpy(&cmd_rsp_buffer[8],&customspileds_sequence.modes_table[j].color_table, customspileds_sequence.modes_table[j].color_num*4);

							u8 name_length_index=customspileds_sequence.modes_table[j].color_num*4+8;
							cmd_rsp_buffer[name_length_index] =customspileds_sequence.modes_table[j].name_length;
							printf("customname[%d]=%s modeid=%d \n",j,customspileds_sequence.modes_table[j].modeName,customspileds_sequence.modes_table[j].index);

							if(customspileds_sequence.modes_table[j].name_length)
							memcpy(&cmd_rsp_buffer[name_length_index+1], &customspileds_sequence.modes_table[j].modeName,customspileds_sequence.modes_table[j].name_length );
							u8 total_length =name_length_index+customspileds_sequence.modes_table[j].name_length+1;

							//ResponseCommand(SLAVE_GET_CUSTOM_LED_INFO, cmd_rsp_buffer,name_length_index+17);
							user_ble_send_packege(SLAVE_GET_DEFAULT_LED_INFO, cmd_rsp_buffer, total_length,SEND_NOW);
							//break;
						}
				}
			}

		}

		spiled_slave_sendtimes--;
		spiled_getmode_timeid = sys_timeout_add(NULL, get_default_modeinfo, 15);
	}
	else
	{
		//
	}
}

static void spiled_slave_modeinfo_send_start()
{
    if (spiled_slave_sendtimes == 0) {
        spiled_slave_sendtimes =MAX_CODE_LIST_NUM;
        spiled_getmode_timeid=sys_timeout_add(NULL, get_default_modeinfo, 15);
    }
}
#endif

#if BYLE_APP_ENABLE

void app_sync_led_status_setting(void)
{
	u8 cmd_rsp_buffer[15];
	cmd_rsp_buffer[0] = spiLedControl.led_r_buf;
	cmd_rsp_buffer[1] = spiLedControl.led_g_buf;
	cmd_rsp_buffer[2] = spiLedControl.led_b_buf;
	cmd_rsp_buffer[3] = spiLedControl.led_w_buf;
	cmd_rsp_buffer[4] = spiLedControl.led_y_buf;
	cmd_rsp_buffer[5] =spiLedControl.led_bright;
	cmd_rsp_buffer[6] = spiLedControl.enable;
	cmd_rsp_buffer[7] =user_display_mode;//gLedContrl.LED_disp_mode;
	cmd_rsp_buffer[8] = SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE_OPEN_SENSOR - SPILEDS_RAINBOW_FADE + 1;		//BTlight_APP显示的情景模式总数	//SPILEDS_MAX-1;
	cmd_rsp_buffer[9] = user_display_sensitivity;	//speed_convert(spiLedControl.led_reflash_speed); 	//APP显示的韵律度
	cmd_rsp_buffer[10] = spiLedControl.fademode_auto_switch;		//自动切换情景模式(1-2-3)三种??为非自动切换模式
	cmd_rsp_buffer[11] = spiLedControl.fade_mode;					//非自动切换模式时的某一情景模式
	ResponseCommand(SLAVE_GET_LED_STATUS, cmd_rsp_buffer,12);

}


u16  spiLedCmdProcess(u16  Cmd,u8* CmdData,u8 datalen)
{
	u8  cmd_rsp_buffer[80];
	// u16  Cmd = (CmdData[0]<<8)+CmdData[1];
	 // u8 datalen=CmdData[0];
	u16 ret = BLE_PARSE_SUCCESS;
	u8 dat_startpos =0; //2

	{
		spiled_savecnt=5;
	}

    switch (Cmd)
    {
	   case  SLAVE_MULIT_LED_STATUS:
			printf("SLAVE_MULIT_LED_STATUS\r\n");
	        ResponseCommand(SLAVE_MULIT_LED_STATUS, cmd_rsp_buffer,0);
	        break;

		case SLAVE_GET_LED_STATUS:
			app_sync_led_status_setting();

			break;

		case SLAVE_WY_LED_STATUS:
	#ifdef S_PWM_LED_Y
			cmd_rsp_buffer[0] = 0x55;
	#endif
			ResponseCommand(SLAVE_WY_LED_STATUS, cmd_rsp_buffer,1);
			break;

#if defined(ENABLE_WY_PWM_WHEN_SPISYS)||defined(EN_SPI_COLOR_AND_WHITE_ONE_BY_ONE)
		case SLAVE_LED_COOL_WARM_TEMPERATURE:
			pwmled_coolwarm_set(&CmdData[dat_startpos]);
			break;

		case SLAVE_LED_COLOR_TEMPERATURE:
			pwmled_coolwarm_bright_set(&CmdData[dat_startpos]);
			break;

		case SLAVE_LED_COLOR_TEMPERATURE_MODE:
			printf("YW_MODE==%d!\r\n",	CmdData[dat_startpos]);
			pwmled_temp_mode_set(CmdData[dat_startpos]);
			break;

		case SLAVE_LED_NUNBER_SET:
			printf("SLAVE_LED_NUNBER_SET\n");
			break;
#endif
               case SLAVE_SPI_LEDS_SYNC:

               	   spi_led_rx_sync_info(CmdData);
               		break;

#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
		case SLAVE_SPI_LEDS_RHYTHM_SET:
			spiLedControl.user_rhythm_type=CmdData[dat_startpos];


			user_ble_send_packege(SLAVE_MODIFY_RGB_LED_INFO, cmd_rsp_buffer, 0,SEND_NOW);
			if(get_whether_is_specifswitchmode())
			{
				spiLedControl.spispecify_table[spiLedControl.autoswitch_num].rhythm_type  =  spiLedControl.user_rhythm_type;
			}
			break;

		case SLAVE_MODIFY_RGB_LED_INFO:
			//if(custom_spiledmode_info.color_num)
			{
				custom_spiledmode_info.color_num=CmdData[dat_startpos]/4;
				memcpy(custom_spiledmode_info.color_table,&CmdData[dat_startpos+1],custom_spiledmode_info.color_num*4);

				memset(spiLedControl.user_colors_table,0,sizeof(spiLedControl.user_colors_table));

				memcpy(spiLedControl.user_colors_table,custom_spiledmode_info.color_table,custom_spiledmode_info.color_num*4);

				spiLedControl.user_colors_num=custom_spiledmode_info.color_num;
				for(u8 i=0;i<custom_spiledmode_info.color_num;i++)
				       printf("user_colors_table[]=%d ,%d,%d \n",BYTE2(spiLedControl.user_colors_table[i]),BYTE1(spiLedControl.user_colors_table[i]),BYTE0(spiLedControl.user_colors_table[i]));
				user_ble_send_packege(SLAVE_MODIFY_RGB_LED_INFO, cmd_rsp_buffer, 0,SEND_NOW);

			}
			break;


		case SLAVE_MODIFY_BRIGHT_LED_INFO:
			spiled_bright_reset(CmdData[dat_startpos]);
			custom_spiledmode_info.bright = spiLedControl.led_bright;
		#if 0
			custom_spiledmode_info.bright=CmdData[dat_startpos];
			if(custom_spiledmode_info.bright != spiLedControl.led_bright)
				spiLedControl.led_bright =custom_spiledmode_info.bright ;
		#endif
			user_ble_send_packege(SLAVE_MODIFY_BRIGHT_LED_INFO, cmd_rsp_buffer, 0,SEND_NOW);
			break;



		case SLAVE_MODIFY_SPEED_LED_INFO:
			spiled_reflash_speed_reset(CmdData[dat_startpos]);
			custom_spiledmode_info.speed =spiLedControl.led_reflash_speed ;
		#if 0
			custom_spiledmode_info.speed=speed_convert(CmdData[dat_startpos]);
			if(custom_spiledmode_info.speed != spiLedControl.led_reflash_speed)
				spiLedControl.led_reflash_speed =custom_spiledmode_info.speed ;
		#endif
			user_ble_send_packege(SLAVE_MODIFY_BRIGHT_LED_INFO, cmd_rsp_buffer, 0,SEND_NOW);
			break;


		case SLAVE_MODIFY_FLOW_WAY_LED_INFO:
			custom_spiledmode_info.flow_way=CmdData[dat_startpos];
			if(custom_spiledmode_info.flow_way !=spiLedControl.flowing_direction)
				spiLedControl.flowing_direction = custom_spiledmode_info.flow_way ;

			user_ble_send_packege(SLAVE_MODIFY_FLOW_WAY_LED_INFO, cmd_rsp_buffer, 0,SEND_NOW);
			break;

		case SLAVE_DELETE_INDEX_LED_INFO:
			u8 index=CmdData[dat_startpos];
			if(delete_list_item(index))
			{
				cmd_rsp_buffer[0]=1;
				//save_spiled_custom_modeinfo();
				spiled_custominfo_savecnt=5;
			}
			else
			{
				cmd_rsp_buffer[0]=0;
			}
			user_ble_send_packege(SLAVE_DELETE_INDEX_LED_INFO, cmd_rsp_buffer, 1,SEND_NOW);
			break;

		case SLAVE_SPI_LEDS_CUSTOM_ID_FADE:
			{
				u8 custom_position=0;
				u8 default_position =0;
				u8 mode_id =CmdData[dat_startpos];

				custom_position=check_modeid_alreadyexist(mode_id);

				if(custom_position)
				{
					memcpy(&custom_spiledmode_info,&customspileds_sequence.modes_table[custom_position-1],sizeof(CUSTOM_LEDMODE_INFO));
					printf("  ID exit customspileds_sequence.modes_table[%d] \n ",custom_position-1);
					spiled_customer_fademode_set(&custom_spiledmode_info);
				}
				else
				{
					default_position =check_id_exist_defaulttable(mode_id);
					if(default_position)
					{
						if(default_position==1)
						{
							spiLedControl.fademode_auto_switch=11;
							spiLedControl.autoswitch_num=0;
							spiLedControl.halfs_cnt=0;
							default_position=default_position+1; // start auto  from next mode
						}
						else
						{
							clear_fademode_autoswitch();
						}

						memcpy(&custom_spiledmode_info,&default_spiledmode_table[default_position-1],sizeof(CUSTOM_LEDMODE_INFO));
						printf("  ID exit default_spiledmode_table[%d] \n ",default_position-1);

						spiled_customer_fademode_set(&custom_spiledmode_info);
					}
					else
					{
						printf(" ID  isn't exist \n");
					}
				}
				user_ble_send_packege(SLAVE_SPI_LEDS_CUSTOM_ID_FADE, cmd_rsp_buffer, 0,SEND_NOW);
			}
			break;



		case SLAVE_SET_CUSTOM_LED_INFO:
			//u8 index=CmdData[dat_startpos];
          		memset(&custom_spiledmode_info, 0, sizeof(custom_spiledmode_info));

			custom_spiledmode_info.index=CmdData[dat_startpos];
			custom_spiledmode_info.enable	=CmdData[dat_startpos+1];
			custom_spiledmode_info.type	=CmdData[dat_startpos+2];
			custom_spiledmode_info.flow_way=CmdData[dat_startpos+3];
			custom_spiledmode_info.bright=CmdData[dat_startpos+4];
			custom_spiledmode_info.speed=CmdData[dat_startpos+5];
			custom_spiledmode_info.color_num=CmdData[dat_startpos+6]/4;
			custom_spiledmode_info.colornum_modify_allowable =CmdData[dat_startpos+7];
			memcpy(custom_spiledmode_info.color_table,&CmdData[dat_startpos+8],custom_spiledmode_info.color_num*4);

			u8 name_length_index =dat_startpos+8+custom_spiledmode_info.color_num*4;
			custom_spiledmode_info.name_length=CmdData[name_length_index];

			memcpy(custom_spiledmode_info.modeName,&CmdData[name_length_index+1],custom_spiledmode_info.name_length);

			// ledmode_set()
			clear_fademode_autoswitch();
			spiled_customer_fademode_set(&custom_spiledmode_info);
			printf("customer_design enable=%d ,index =%d,type=%d ,flow_way=%d, bright=%d ,speed=%d ,colornum=%d , namelen=%d",custom_spiledmode_info.enable,custom_spiledmode_info.index,custom_spiledmode_info.type,custom_spiledmode_info.flow_way\
			,custom_spiledmode_info.bright,custom_spiledmode_info.speed,custom_spiledmode_info.color_num\
			,custom_spiledmode_info.name_length);

			for(u8 i =0 ;i<custom_spiledmode_info.color_num;i++)
			{
				printf("custom_spiledmode_info.color_table[%d]=%06x \n",i ,custom_spiledmode_info.color_table[i]);
			}

			printf("customer_designmode name:%s",custom_spiledmode_info.modeName);

			cmd_rsp_buffer[0]=1;
			// save_vm
			if(custom_spiledmode_info.enable)
			{
				if(save_modify_to_list(custom_spiledmode_info))
					spiled_custominfo_savecnt=5;
				else
					cmd_rsp_buffer[0]=0;
			}
			user_ble_send_packege(SLAVE_SET_CUSTOM_LED_INFO, cmd_rsp_buffer, 1,SEND_NOW);
			break;


		case SLAVE_GET_CUSTOMLIST_MAX_NUM:
			cmd_rsp_buffer[0]=MAX_DEFAULT_MODENUM;
			cmd_rsp_buffer[1]=MAX_CUSTOMMODE_NUM;
			user_ble_send_packege(SLAVE_GET_CUSTOMLIST_MAX_NUM, cmd_rsp_buffer, 2,SEND_NOW);
			break;

		case SLAVE_GET_DEFAULT_LED_INFO:
			printf("--SLAVE_GET_DEFAULT_LED_INFO\n");
			spiled_slave_modeinfo_send_start();
			break;

#endif

		case SLAVE_GET_SPI_LEDS_STATUS:
			cmd_rsp_buffer[0] =spiLedControl.fade_mode;
			cmd_rsp_buffer[1] =spiLedControl.led_bright;
			cmd_rsp_buffer[2] =spiLedControl.led_reflash_speed;
			cmd_rsp_buffer[3] =get_whether_speedrhythm();
			cmd_rsp_buffer[4] =spiLedControl.flowing_reverse_on;
			cmd_rsp_buffer[5] =SPILEDS_RAINBOW_FADE;
			cmd_rsp_buffer[6] =SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE_OPEN_SENSOR;

			ResponseCommand(SLAVE_GET_SPI_LEDS_STATUS, cmd_rsp_buffer,6);
			printf("GET_SPI_LED_STATUS\r\n");
			break;

		case SLAVE_SPI_LEDS_REVERSE_ONOFF:
			spiLedControl.flowing_reverse_on =CmdData[dat_startpos];
			if(get_whether_is_specifswitchmode())
			{
				spispecifytable_reverse_set(spiLedControl.flowing_reverse_on,spiLedControl.autoswitch_num);
			}
			printf("spiLedControl.flowing_reverse_on=%d \n",spiLedControl.flowing_reverse_on);
			break;

		case SLAVE_LED_ON_OFF:
			printf("SLAVE_LED_ON_OFF\n");
		    	spiled_onoff_set(CmdData[dat_startpos]);
			break;

		case SLAVE_LED_COLOR:
			printf("spi fade r:%d,fade g:%d,fade b:%d\n",CmdData[dat_startpos],CmdData[dat_startpos+1],CmdData[dat_startpos+2]);
			if (spiLedControl.enable ==0) {	//灭灯模式下点击灯光秀模式，灯会点亮，此时需要刷新APP界面将亮灯icon点亮
				printf("spiLedControl.enable ==0,set 1,line=%d",__LINE__);
				spiLedControl.enable =1;
				app_sync_led_status_setting();
				//sys_timeout_add(0,app_sync_led_status_setting,500);
			}
			spiled_color_set(&CmdData[dat_startpos]);
			break;

//		case SLAVE_SPI_LEDS_SPECIFY_MODE_SELECTED_1:
//		case SLAVE_SPI_LEDS_SPECIFY_MODE_SELECTED_2:
//		case SLAVE_SPI_LEDS_SPECIFY_MODE_SELECTED_3:
//		break;

		case SLAVE_SPI_LEDS_SPECIFY_MODE_AUTOSWITCH_OFF:
			spiLedControl.autoswitch_num=0;
			clear_fademode_autoswitch();
			break;

		case SLAVE_SPI_LEDS_SPECIFY_MODE_AUTOSWITCH:
			printf("SLAVE_SPI_LEDS_SPECIFY_MODE_AUTOSWITCH \n");
			{
				u8 byte_num =0;
				#if defined (SUPPORT_CUSTOMER_CONFIG_LEDMODE)
					byte_num=6;
				#else
					byte_num=3;
				#endif

				printf("datalen =%d, byte_num =%d\n",datalen,byte_num);
				for(u8 i=0; i<byte_num; i++)
				{
					spiLedControl.spispecify_table[i].specify_brightness = CmdData[dat_startpos+i*(datalen/byte_num)];
					spiLedControl.spispecify_table[i].specify_speed = speed_convert(CmdData[dat_startpos+i*(datalen/byte_num)+1]); // 105-CmdData[dat_startpos+(i*4)+1]);
					spiLedControl.spispecify_table[i].specify_fademode = CmdData[dat_startpos+i*(datalen/byte_num)+2];
					spiLedControl.spispecify_table[i].reverse_and_speedrhythm_flag = CmdData[dat_startpos+i*(datalen/byte_num)+3];
				#if defined (SUPPORT_CUSTOMER_CONFIG_LEDMODE)
					spiLedControl.spispecify_table[i].reverse_flag  =  CmdData[dat_startpos+(i*byte_num)+4];
					spiLedControl.spispecify_table[i].rhythm_type  =  CmdData[dat_startpos+(i*byte_num)+5];
					printf("spispecif_table[%d] reverse_flag=%d ,rhythm_type=%d ",i ,spiLedControl.spispecify_table[i].reverse_flag,spiLedControl.spispecify_table[i].rhythm_type);
				#endif
					printf("spispecif_table [%d] bright=%x,speed=%x, mode=%x,flag=%x \n",i,spiLedControl.spispecify_table[i].specify_brightness,spiLedControl.spispecify_table[i].specify_speed,spiLedControl.spispecify_table[i].specify_fademode,spiLedControl.spispecify_table[i].reverse_and_speedrhythm_flag);
				}
			}

			spiLedControl.fademode_auto_switch=2;
			spiLedControl.autoswitch_num=0;
			spiLedControl.halfs_cnt=0;
			//spiled_fademode_set(spiLedControl.spispecify_table[spiLedControl.autoswitch_num].specify_fademode+1);
			{
				u16 cache_mode=0;
		#if defined (SUPPORT_CUSTOMER_CONFIG_LEDMODE)
				cache_mode= spiLedControl.spispecify_table[spiLedControl.autoswitch_num].specify_fademode;
		#else
				cache_mode= spiLedControl.spispecify_table[spiLedControl.autoswitch_num].specify_fademode;	//不需??1;
		#endif
				spiled_fademode_set2(cache_mode,&(spiLedControl.spispecify_table[spiLedControl.autoswitch_num]));
			}
			break;


		case SLAVE_SPI_LEDS_USER_MODE_AUTOSWITCH:
			printf("SLAVE_SPI_LEDS_USER_MODE_AUTOSWITCH \n");
			spiLedControl.fademode_auto_switch=3;
			spiLedControl.autoswitch_num=0;
			spiLedControl.halfs_cnt=0;
			spiled_fademode_set(spiled_usermode_table[spiLedControl.autoswitch_num]+1);
			break;

		case SLAVE_SPI_LEDS_MODE_AUTOSWITCH:
			spiLedControl.fademode_auto_switch=1;
			spiLedControl.halfs_cnt=0;
			spiLedControl.fade_mode =SPILEDS_RAINBOW_FADE;
			spiled_fademode_set(SPILEDS_RAINBOW_FADE);
			break;

#ifndef SUPPORT_CUSTOMER_CONFIG_LEDMODE
		case SLAVE_SPI_LEDS_RHYTHM_SET:
						   spiLedControl.num_rhythm_onoff=0;
							   spiLedControl.speed_rhythm_onoff=0;
							   spiLedControl.freq_rhythm_onoff=0;
						printf("------------SLAVE_SPI_LEDS_SPEED_RHYTHM=%d--------\n",CmdData[dat_startpos]);
						switch(CmdData[dat_startpos])
							{

							   case 1:
								   set_speed_rhythm_flag(1);

									   if(get_whether_speedrhythm())
									   {
										   if((spiLedControl.fade_mode<SPILEDS_RAINBOW_DOUBLE_WAY_FADE)||(spiLedControl.fade_mode>SPILEDS_METEOR_FLOWING))
											   spiled_fademode_set(SPILEDS_RAINBOW_DOUBLE_WAY_FADE);
									   }
									   if(get_whether_is_specifswitchmode())
									   {
										   if(get_whether_speedrhythm())
											   spiLedControl.spispecify_table[spiLedControl.autoswitch_num].reverse_and_speedrhythm_flag |= BIT(0);
										   else
											   spiLedControl.spispecify_table[spiLedControl.autoswitch_num].reverse_and_speedrhythm_flag &= ~BIT(0);
									   }

							   break;
							   case 2:
							   clear_fademode_autoswitch();
							   spiLedControl.num_rhythm_onoff=1;
							  if((spiLedControl.fade_mode>=SPILEDS_RAINBOW_FADE)&&(spiLedControl.fade_mode!=SPILEDS_SENSOR_NUM)&&(spiLedControl.fade_mode!=SPILEDS_SENSOR_MODE))
								  spiLedControl.fademode_backup=spiLedControl.fade_mode;

							//   spiLedControl.fade_mode=SPILEDS_SENSOR_NUM;
							//   spiled_fademode_set(spiLedControl.fade_mode);

			                                    printf(" spiLedControl.fade_mode=%d\n",   spiLedControl.fade_mode);
							   break;
							   case 3:
							spiLedControl.freq_rhythm_onoff=1;
							 clear_fademode_autoswitch();
							 spiled_fademode_set(SPILEDS_SENSOR_MODE);

							   break;
							}
							app_sync_led_status_setting();  //刷新APP界面图示

#endif
		break;

		case SLAVE_SPI_LEDS_SPEED_RHYTHM:
			printf("------------SLAVE_SPI_LEDS_SPEED_RHYTHM=%d--------\n",CmdData[dat_startpos]);
			set_speed_rhythm_flag(CmdData[dat_startpos]);

			if(get_whether_speedrhythm())
			{
				if((spiLedControl.fade_mode<SPILEDS_RAINBOW_DOUBLE_WAY_FADE)||(spiLedControl.fade_mode>SPILEDS_METEOR_FLOWING))
					spiled_fademode_set(SPILEDS_RAINBOW_DOUBLE_WAY_FADE);
			}
			if(get_whether_is_specifswitchmode())
			{
				if(get_whether_speedrhythm())
					spiLedControl.spispecify_table[spiLedControl.autoswitch_num].reverse_and_speedrhythm_flag |= BIT(0);
				else
					spiLedControl.spispecify_table[spiLedControl.autoswitch_num].reverse_and_speedrhythm_flag &= ~BIT(0);
			}
			break;

#ifdef USE_FOR_CIRCLE_LIGHT
		case SLAVE_SPI_LEDS_NUMBERS_RHYTHM:
			clear_fademode_autoswitch();
			spiLedControl.num_rhythm_onoff=CmdData[dat_startpos];

			{
				if((spiLedControl.fade_mode>=SPILEDS_RAINBOW_FADE)&&(spiLedControl.fade_mode!=SPILEDS_SENSOR_COLOR_MODE)&&(spiLedControl.fade_mode!=SPILEDS_SENSOR_MODE))
					spiLedControl.fademode_backup=spiLedControl.fade_mode;

				spiLedControl.fade_mode=SPILEDS_SENSOR_COLOR_MODE;
			}
			spiled_fademode_set(spiLedControl.fade_mode);
			break;

#else

		case SLAVE_SPI_LEDS_NUMBERS_RHYTHM:
			clear_fademode_autoswitch();
			spiLedControl.num_rhythm_onoff=CmdData[dat_startpos];

		//	if(spiLedControl.num_rhythm_onoff)
			{
				if((spiLedControl.fade_mode>=SPILEDS_RAINBOW_FADE)&&(spiLedControl.fade_mode!=SPILEDS_SENSOR_NUM)&&(spiLedControl.fade_mode!=SPILEDS_SENSOR_MODE))
					spiLedControl.fademode_backup=spiLedControl.fade_mode;

				spiLedControl.fade_mode=SPILEDS_SENSOR_NUM;
			}
		/*	else
			{
				spiLedControl.fade_mode=spiLedControl.fademode_backup;
			}
		*/
			spiled_fademode_set(spiLedControl.fade_mode);
			break;
#endif

		case SLAVE_SPI_LEDS_FREQUENCY_RHYTHM:
			spiLedControl.freq_rhythm_onoff=CmdData[dat_startpos];
			clear_fademode_autoswitch();
			spiled_fademode_set(SPILEDS_SENSOR_MODE);
			break;

		case SLAVE_LED_BRIGHT:
#if defined(SPILED_WY_LIGHT_TOGETHER)
			break;
#endif
		case SLAVE_SET_SPI_LEDS_BRIGHTNESS:
			printf("SLAVE_SPILED_BRIGHT:%d\n",CmdData[dat_startpos]);
			{
				u8 b_temp=0;
#if 0//ndef LITTLE_NIGHT_USE_BRIGHT
				if(spiLedControl.led_w_buf<=LITTLE_LIGHT_BRIGHT&&spiLedControl.led_y_buf<=LITTLE_LIGHT_BRIGHT&&spiLedControl.fade_mode==SPILEDS_SENSOR_SPEED)
				{
					 if(spiLedControl.led_bright*LITTLE_LIGHT_BRIGHT<spiled_userbright_table[MIN_SPILED_USERBRIGHT]*255)
					 break;
				}
#endif
				b_temp=CmdData[dat_startpos];

			#ifdef APP_MIN_BRIGHT
				if(b_temp<APP_MIN_BRIGHT)
					b_temp=APP_MIN_BRIGHT;
			#endif

				spiled_bright_reset(b_temp);

				if(get_whether_is_specifswitchmode())
				{
					spiLedControl.spispecify_table[spiLedControl.autoswitch_num].specify_brightness=b_temp;
				}
	    		}
			break;

		case SLAVE_SET_SPI_LEDS_REFLASHSPEED:

			 //this condition almost can't hanppen,please abandon
			if((spiLedControl.cur_page == SPILED_FADEMODE_PAGE)&&(spiLedControl.fade_mode==SPILEDS_SENSOR_SPEED))
			{
				break;
			}

			printf("SLAVE_SPILED_SPEED:%d\n",CmdData[dat_startpos]);
			user_display_sensitivity =CmdData[dat_startpos];
			spiled_reflash_speed_reset(CmdData[dat_startpos]);
			if(get_whether_is_specifswitchmode())
			{
				spiLedControl.spispecify_table[spiLedControl.autoswitch_num].specify_speed=CmdData[dat_startpos];
			}
			break;



		case SLAVE_LED_FADE:
			printf("SLAVE_SPILED_MODE:%d\n",CmdData[dat_startpos]);
			{
				u8 mode=0,sp=0,br;


                  #if( BYLE_APP_TYPE== SPEAKER_APP||BYLE_APP_TYPE==POLYVOX_APP)
				mode =2+CmdData[dat_startpos]-1 ;
                    #if defined(LAST_USERMODE_ENABLE_AUTOSWITCH)
				if(mode==SPILEDS_RAINBOW_DOUBLE_WAY_FADE)
				{
					{
						spiLedControl.fademode_auto_switch=3;
						spiLedControl.autoswitch_num=1;
						spiLedControl.halfs_cnt=0;
					    	spiled_fademode_set2(sensormode_config_table[spiLedControl.autoswitch_num].specify_fademode,&(sensormode_config_table[spiLedControl.autoswitch_num]));
						spi_led_set_flash(6);
					}
				}
				else
				#endif
				{


					if(get_whether_speedrhythm())
					{
						clear_speed_rhythm_flag();
					}
					spiLedControl.num_rhythm_onoff=0;

					mode=CmdData[dat_startpos];
					spiled_fademode_set(spiled_usermode_table[mode]);
					clear_fademode_autoswitch();
					fademode_speed_filter();
				}
			#else
				mode =2+CmdData[dat_startpos]-1 ;
                          #if( RGBLED_LED_NUM== 1)
        				if(mode==SPILEDS_RAINBOW_DOUBLE_WAY_FADE)
        					{
                           	mode=SPILEDS_SENSOR_MODE;
                           	spiLedControl.fademode_auto_switch=0;
        					}
                            #endif

				spiled_fademode_set(mode);
				clear_fademode_autoswitch();
			#endif


			}
                 	#if TCFG_UI_ENABLE
                 	UI_SHOW_MENU(MENU_LED_MODE, 2000, CmdData[dat_startpos]+1, NULL);
                 	#endif //TCFG_UI_ENABLE
			break;


		case SLAVE_SET_SPI_LEDS_MODE:
			printf("SLAVE_SPILED_MODE:%d\n",CmdData[dat_startpos]);
			{
				u8 mode=0,sp=0,br;
				mode =CmdData[dat_startpos];	//APP更改，不??1;
				//spiled_fademode_set(mode);
				if(CmdData[dat_startpos+1]==0)
				br=255;
				else
				br= CmdData[dat_startpos+1];

				sp= 105-CmdData[dat_startpos+2];

				printf("------br=%d,sp=%d \n",br,sp);

				spiled_fademode_set3(mode,br,sp);

				clear_fademode_autoswitch();
			}
			break;




	}
	return ret ;
}

#endif
u8 spiled_use_wytemp_index=0;

#define  MAX_ADJ_TEMP_INDEX 14
const u8 wytemptabl[MAX_ADJ_TEMP_INDEX+2][2]=
{
 {0, 255 },
 {20,235},
 {40,215},
 {60,195},
 {80,175},
 {100,155},
 {120,135},
 {WY_BOTH_LIGHTNESS,WY_BOTH_LIGHTNESS},
 {135,120},
 {155,100},
 {175,80},
 {195,60},
 {215,40},
 {235,20},
 {255,0},
 {255,0},
};

u8 nearest_splled_led_wy(u8 w ,u8 y)
{
	for(u8 i=0;i<=MAX_ADJ_TEMP_INDEX+1;i++)
	{
		if(wytemptabl[i][0]>=w&&y>=wytemptabl[i][1])
		{
			return i;
		}
	}

	return 0xff;
}

static void spiled_off_timeout(void)
{
	spiLedControl.off_timer=0;
	spiLedControl.enable = 0;
	printf("---------------------spiled_off_timeout function excute \n");
#if TCFG_APP_BT_EN

	if(APP_BT_TASK==app_get_curr_task())
	{
		if(BT_STATUS_PLAYING_MUSIC == get_bt_connect_status())
		{
		printf("--send bt pp-- \n");
		user_send_cmd_prepare(USER_CTRL_AVCTP_OPID_STOP, 0, NULL);
		}
	}
#endif
}


void spi_led_pwm_on_off(u8  onoff_flag)
{

}


void spi_led_set_flash(u8 cnt)
{
	temp_bright=spiLedControl.led_bright;

	spiled_flash_cnt =cnt;

	if(spiled_flash_cnt<=2&&spiLedControl.enable==0)
		spiled_flash_cnt=3;

}

void spi_led_set_fade(u8 cnt,u8 bright)
{
	temp_bright=spiLedControl.led_bright;

	spiled_flash_cnt =cnt;

	if(spiled_flash_cnt<=2&&spiLedControl.enable==0)
		spiled_flash_cnt=3;
}

void spiLedMsgProccess(int Msg)
{
u8 temp=0;
static u8 pairing_hold_key_cnt=0;
	if(Msg>MSG_LED_MIN&&Msg<MSG_SPILEDS_STROBE)
	{
		spiled_savecnt=5;
	}


	switch(Msg)
	{
#if 0
		case MSG_HALF_SECOND:
		//	printf(" MSG_HALF_SECOND \n");
		if(spiLedControl.enable==0)
			break;
		if(spiLedControl.cur_page==SPILED_FADEMODE_PAGE)
		{
			usermode_switch_halfs_process();
		}
		break;
#endif
                    case KEY_WIFI_PAIINEG_HOLD :
                    			{
                    	printf("pairing_hold_key_cnt=%d %d\n",pairing_hold_key_cnt);
                    		if(pairing_hold_key_cnt<=10)
                    			{
                    					  if(++pairing_hold_key_cnt>10)
                    							  {
                    							  // pairing_hold_key_cnt=0;
                    							  spionoffcnt=40;
                    							//	gLedContrl.LED_on_off=1;
                    							  #ifdef TUYA_WIFI
                    							  mcu_reset_wifi();
                    							  #endif
                    							  #ifdef  TUYA_BT
                    							  extern void tuya_ble_device_unbond(void);
                    							  tuya_ble_device_unbond();
                    							  #endif


                    							  }
                    			}
                    	}
                    break;

                    case  KEY_WIFI_PAIINEG_HOLD_UP:
                    	pairing_hold_key_cnt=0;
                     break;

		case MSG_LED_MIC_SENSITIVITY:
		if(spiLedControl.led_sounds_sensitivity<0)
		spiLedControl.led_sounds_sensitivity=70;
		else  if(spiLedControl.led_sounds_sensitivity<150)
		spiLedControl.led_sounds_sensitivity=150;
		else  if(spiLedControl.led_sounds_sensitivity<255)
		spiLedControl.led_sounds_sensitivity=255;
		else
		spiLedControl.led_sounds_sensitivity=70;

		printf("spiLedControl.led_sounds_sensitivity==%d!\r\n",spiLedControl.led_sounds_sensitivity);
		break  ;


		case MSG_LED_SENSITIVITY_UP:
		if(spiLedControl.led_sounds_sensitivity<235)
			spiLedControl.led_sounds_sensitivity+=20;
		else
			spiLedControl.led_sounds_sensitivity=255;
		//spionoffcnt=6;
		printf("-spiLedControl.led_sounds_sensitivity=%d \n",spiLedControl.led_sounds_sensitivity);
		break;

		case MSG_LED_SENSITIVITY_DOWM:
		if(spiLedControl.led_sounds_sensitivity>20)
			spiLedControl.led_sounds_sensitivity-=20;
		else
			spiLedControl.led_sounds_sensitivity=0;
		//spionoffcnt=6;
		printf("-spiLedControl.led_sounds_sensitivity=%d \n",spiLedControl.led_sounds_sensitivity);
		break;

	#if 0
		case MSG_LED_SLEEP_1HOUR_OFF:
		led_sleep_off(60*60);
		spionoffcnt=4;
		printf("MSG_LED_SLEEP_1HOUR_OFF\n");
		break;

		case MSG_LED_SLEEP_2HOUR_OFF:
		led_sleep_off(60*2*60);
		spionoffcnt=6;
		printf("MSG_LED_SLEEP_2HOUR_OFF\n");
		break;
	#endif
	     case   MSG_LED_SLEEP_30S_OFF :
		if(spiLedControl.off_timer)
		{
			sys_timeout_del(spiLedControl.off_timer);
			spiLedControl.off_timer=0;
		}
		spiLedControl.off_timer  = sys_timeout_add(NULL,spiled_off_timeout, 30*1000);
		spi_led_set_flash(2);
		break;
	     case   MSG_LED_SLEEP_10MIN_OFF :
		if(spiLedControl.off_timer)
		{
			sys_timeout_del(spiLedControl.off_timer);
			spiLedControl.off_timer=0;
		}
		spiLedControl.off_timer  = sys_timeout_add(NULL,spiled_off_timeout, 60*10*1000);
		spi_led_set_flash(4);
		break;


		case	MSG_LED_SLEEP_CANSEL :
			if(spiLedControl.off_timer)
			{
				sys_timeout_del(spiLedControl.off_timer);
				spiLedControl.off_timer=0;
			}
	    spi_led_set_flash(6);
		break;

		case MSG_HALFHOUR_LATER_LED_OFF:

		if(spiLedControl.off_timer)
		{
			sys_timeout_del(spiLedControl.off_timer);
			spiLedControl.off_timer=0;
		}
		spiLedControl.off_timer  = sys_timeout_add(NULL,spiled_off_timeout, 1800*1000);
		spi_led_set_flash(6);
		break;

		case MSG_ONEHOUR_LATER_LED_OFF:
		if(spiLedControl.off_timer)
		{
			sys_timeout_del(spiLedControl.off_timer);
			spiLedControl.off_timer=0;
		}
		spiLedControl.off_timer  = sys_timeout_add(NULL,spiled_off_timeout, 360*1000);
	#if 1
	spi_led_set_flash(6);
	#else
		spiLedControl.enable = 0;
		os_time_dly(10);
		spiLedControl.enable = 1;
		os_time_dly(10);
		spiLedControl.enable = 0;
		os_time_dly(10);
		spiLedControl.enable = 1;
	#endif
		break;

		case MSG_TWOHOUR_LATER_LED_OFF:
		if(spiLedControl.off_timer)
		{
			sys_timeout_del(spiLedControl.off_timer);
			spiLedControl.off_timer=0;
		}
		spiLedControl.off_timer  = sys_timeout_add(NULL,spiled_off_timeout, 720*1000);

		spi_led_set_flash(6);
		break;

		case MSG_SPILED_FADEMODE_AUTO_SWITCH :
		spiLedControl.fademode_auto_switch=1;
		spiLedControl.halfs_cnt=0;
		spiled_fademode_set(SPILEDS_RAINBOW_FADE);
		break;

#if defined(ENABLE_WY_PWM_WHEN_SPISYS) ||defined(EN_SPI_COLOR_AND_WHITE_ONE_BY_ONE)
		case MSG_LED_COLOR_TEMP_WHITE:
		pwmled_temp_mode_set(TEMP_COLDWHITE);
		break;
		case MSG_LED_COLOR_TEMP_YELLOW:
		pwmled_temp_mode_set(TEMP_CANDLELIGHT);
		break;
		case MSG_LED_COLOR_TEMP_SUN:
			pwmled_temp_mode_set(TEMP_SUNSHINE);
		break;
		case MSG_LED_MAX_LIGHT:
			spiLedControl.led_bright=255;
			pwmled_temp_mode_set(TEMP_SUNSHINE);

			break;

		/*
		case MSG_SPILED_CHOICEMODE_AUTO_SWITCH:
		spiLedControl.fademode_auto_switch=1;
		spiLedControl.halfs_cnt=0;
		spiLedControl.fade_mode=SPILEDS_RAINBOW_FADE;
		spiled_fademode_set(spiLedControl.fade_mode);
		break;
		*/
#endif

		case	MSG_LED_USB_NIGHT_ON:
                        if(spiLedControl.enable)
                             break;

		 if(spiLedControl.led_bright<LITTLE_LIGHT_BRIGHT)
		  spiLedControl.led_bright=MAX_BRIGHT;



	  #if defined(	S_PWM_LED_W)
	        spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
		  spiLedControl.pwm_temp_mode = TEMP_USER;

		  #ifdef	  S_PWM_LED_Y
			if(spiLedControl.led_w_buf==0&&spiLedControl.led_y_buf==0)
							 {
							  spiLedControl.led_w_buf=255;
			                            spiLedControl.led_y_buf=255;
							 }
                 #else

		 spiLedControl.led_w_buf=255;

	      #endif


              #endif
			  spiled_onoff_set(1);


		break;

		case MSG_LED_BELT_ON :
		case MSG_LED_ON:

			printf("MSG_LED_BELT_ON=%d \n",spiLedControl.enable);
		spiled_onoff_set(1);
		break;
		case MSG_LED_BELT_OFF:
		case MSG_LED_OFF:

			printf("MSG_LED_ON_OFF=%d \n",spiLedControl.enable);
		spiled_onoff_set(0);
		break;


#if defined(SPILED_WY_LIGHT_TOGETHER)
		case MSG_LED_ON_OFF:
		if(gLedContrl.LED_on_off==0)
		{
			spiled_onoff_set(0);
			break;
		}
		case MSG_SPILED_ONOFF:
		if(spiLedControl.enable)
		{
			spiled_onoff_set(0);
		}
		else
		{
			spiled_onoff_set(1);
		}
		break;
#else
		case MSG_LED_ON_OFF:

		if(spiLedControl.enable)
		{
			spiled_onoff_set(0);
		}
		else
		{
			spiled_onoff_set(1);
		}
		break;
#endif
		//case MSG_LED_BRIGHT_UP:
		//case MSG_LED_DISP_MODE_UP:
		case MSG_LED_BELT_DISP_MODE:
		case MSG_SPILED_MODE_UP:
#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
		{
			//spiled_usermode_index++;

			if(++spiled_usermode_index>(MAX_DEFAULT_MODENUM+customspileds_sequence.list_length-1))
				spiled_usermode_index=(MAX_DEFAULT_MODENUM+customspileds_sequence.list_length-1);

			if(spiLedControl.autoswitch_num<MAX_DEFAULT_MODENUM)
			{
				memcpy(&custom_spiledmode_info,&default_spiledmode_table[spiled_usermode_index],sizeof(CUSTOM_LEDMODE_INFO));
			}
			else
			 {
			 	 {
				 	u8 custom_position =spiled_usermode_index-MAX_DEFAULT_MODENUM;
					memcpy(&custom_spiledmode_info,&customspileds_sequence.modes_table[custom_position],sizeof(CUSTOM_LEDMODE_INFO));
				}
			 }

			 spiled_customer_fademode_set(&custom_spiledmode_info);

			clear_fademode_autoswitch();
		}

#else
		if(spiLedControl.fademode_auto_switch)
		{
			spiLedControl.fademode_auto_switch=0;
			spiLedControl.fade_mode=SPILEDS_RAINBOW_FADE;
		}
		else if(++spiLedControl.fade_mode>SPILEDS_FRONT_10W_BACK_1R_FLOWING_NOFADE)
		spiLedControl.fade_mode=SPILEDS_RAINBOW_FADE;

		printf("----------spiLedControl.fade_mode=%d \n",spiLedControl.fade_mode);
		spiled_fademode_set(spiLedControl.fade_mode);
		clear_fademode_autoswitch();
#endif
		break;

		//case MSG_LED_BRIGHT_DOWM:
		//case MSG_LED_DISP_MODE_DOWM:
		case MSG_SPILED_MODE_DOWN:
#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
		{
			if(--spiled_usermode_index<1)
				spiled_usermode_index=1;

			if(spiLedControl.autoswitch_num<MAX_DEFAULT_MODENUM)
			{
				memcpy(&custom_spiledmode_info,&default_spiledmode_table[spiled_usermode_index],sizeof(CUSTOM_LEDMODE_INFO));
			}
			else
			 {
			 	 {
				 	u8 custom_position =spiled_usermode_index-MAX_DEFAULT_MODENUM;
					memcpy(&custom_spiledmode_info,&customspileds_sequence.modes_table[custom_position],sizeof(CUSTOM_LEDMODE_INFO));
				}
			 }

			 spiled_customer_fademode_set(&custom_spiledmode_info);

			clear_fademode_autoswitch();
		}

#else
		if(spiLedControl.fademode_auto_switch)
		{
			spiLedControl.fademode_auto_switch=0;
			spiLedControl.fade_mode=SPILEDS_RAINBOW_FADE;
		}
		else if(--spiLedControl.fade_mode<SPILEDS_RAINBOW_FADE)
			spiLedControl.fade_mode=SPILEDS_FRONT_10W_BACK_1R_FLOWING_NOFADE;

		printf("----------spiLedControl.fade_mode=%d \n",spiLedControl.fade_mode);
		spiled_fademode_set(spiLedControl.fade_mode);
		clear_fademode_autoswitch();
#endif
		break;

		case MSG_SPILED_FADEMODE_PP:
		if(spiLedControl.cur_page==SPILED_FADEMODE_PAGE)
			spiLedControl.fade_pause_flag ^=1;
		printf("MSG_SPILED_FADEMODE_PP =%d \n",spiLedControl.fade_pause_flag);
		break;

		case MSG_SPILED_SENSOR_MODE_SWITCH:

             #if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)

                                  if(++spiLedControl.user_rhythm_type>NUMBER_RHYTHM_CLOSEWAY)
             					spiLedControl.user_rhythm_type =0;
             			if(get_whether_is_specifswitchmode())
             			{
             				spiLedControl.spispecify_table[spiLedControl.autoswitch_num].rhythm_type  =  spiLedControl.user_rhythm_type;
             			}

             #endif
				 spi_led_set_flash(3);
		    printf("user_rhythm_type =%d \n",spiLedControl.user_rhythm_type);
			break;





		case MSG_SPILEDS_SPEED_RHYTHM1:


			if(get_whether_speedrhythm())
				clear_speed_rhythm_flag();
			else
				set_speed_rhythm_flag(1);

			if(get_whether_speedrhythm())
			{
				if(spiLedControl.cur_page!=PWMLED_TEMPERATURE_PAGE)
					spi_led_set_flash(6);

				if(spiLedControl.cur_page!=SPILED_FADEMODE_PAGE||(spiLedControl.fade_mode<SPILEDS_RAINBOW_DOUBLE_WAY_FADE)||(spiLedControl.fade_mode>SPILEDS_METEOR_FLOWING))
					spiled_fademode_set(SPILEDS_RAINBOW_DOUBLE_WAY_FADE);
			}
			else
			{
				if(spiLedControl.cur_page!=PWMLED_TEMPERATURE_PAGE)
				{
					spi_led_set_flash(4);
					spiled_reflash_speed_reset(65);
				}
			}

			printf("--get_whether_speedrhythm1=%d \n",get_whether_speedrhythm());

			break;

		case MSG_SPILEDS_SPEED_RHYTHM:
					printf("--get_whether_speedrhythm=%d \n",get_whether_speedrhythm());

			if(get_whether_speedrhythm())
				clear_speed_rhythm_flag();
			else
				set_speed_rhythm_flag(1);

			if(get_whether_speedrhythm())
			{
				if((spiLedControl.fade_mode<SPILEDS_RAINBOW_DOUBLE_WAY_FADE)||(spiLedControl.fade_mode>SPILEDS_METEOR_FLOWING))
					spiled_fademode_set(SPILEDS_RAINBOW_DOUBLE_WAY_FADE);
			}
			if(get_whether_is_specifswitchmode())
			{
				if(get_whether_speedrhythm())
					spiLedControl.spispecify_table[spiLedControl.autoswitch_num].reverse_and_speedrhythm_flag |= BIT(0);
				else
					spiLedControl.spispecify_table[spiLedControl.autoswitch_num].reverse_and_speedrhythm_flag &= ~BIT(0);
			}
			break;

		case MSG_SPILEDS_NUMBERS_RHYTHM:
			clear_fademode_autoswitch();

			{
				if((spiLedControl.fade_mode>=SPILEDS_RAINBOW_FADE)&&(spiLedControl.fade_mode!=SPILEDS_SENSOR_NUM)&&(spiLedControl.fade_mode!=SPILEDS_SENSOR_MODE))
					spiLedControl.fademode_backup=spiLedControl.fade_mode;

				spiLedControl.fade_mode=SPILEDS_SENSOR_NUM;
			}
			spiled_fademode_set(spiLedControl.fade_mode);
			break;

		case MSG_SPILEDS_FREQUENCY_RHYTHM:
			clear_speed_rhythm_flag();
			clear_fademode_autoswitch();
			spiled_fademode_set(SPILEDS_SENSOR_MODE);
			break;
		case 	MSG_LED_SENOR_MODE:

		case MSG_SPILEDS_COLOR_RHYTHM:
			clear_speed_rhythm_flag();
			clear_fademode_autoswitch();
			spiled_fademode_set(SPILEDS_SENSOR_COLOR_MODE);
			break;

		case USER_MSG_SPILEDS_COLOR_RHYTHM:
			{
				u8 mode=0,sp=0,br;
				mode =2+88-1 ;//mode =2+CmdData[dat_startpos]-1 ;
				//spiled_fademode_set(mode);
				// if(CmdData[dat_startpos+1]==0)
				br=255;
				// else
				// br= CmdData[dat_startpos+1];

				sp= 55;//				sp= 105-CmdData[dat_startpos+2];

				printf("------br=%d,sp=%d \n",br,sp);

				spiled_fademode_set3(mode,br,sp);

				clear_fademode_autoswitch();
			}
			break;
		#if 0
		// 单一律动模式

		case MSG_SPLEDS_MIC_SENSOR_MODE1:
		spiLedControl.fade_mode=SPILEDS_SENSOR_MODE1;
		spiled_fademode_set(spiLedControl.fade_mode);
		clear_fademode_autoswitch();
		break;

		case MSG_SPLEDS_MIC_SENSOR_MODE2:
		spiLedControl.fade_mode=SPILEDS_SENSOR_MODE2;
		spiled_fademode_set(spiLedControl.fade_mode);
		clear_fademode_autoswitch();
		break;

		case MSG_SPLEDS_MIC_SENSOR_MODE3:
		spiLedControl.fade_mode=SPILEDS_SENSOR_MODE3;
		spiled_fademode_set(spiLedControl.fade_mode);
		clear_fademode_autoswitch();
		break;
		#else

		case MSG_SPLEDS_MIC_SENSOR_MODE1:
			if(get_whether_speedrhythm())
				clear_speed_rhythm_flag();
			else
				set_speed_rhythm_flag(1);

			if(get_whether_speedrhythm())
			{
				if((spiLedControl.cur_page!=SPILED_FADEMODE_PAGE)||(spiLedControl.fade_mode<SPILEDS_RAINBOW_DOUBLE_WAY_FADE)||(spiLedControl.fade_mode>SPILEDS_METEOR_FLOWING))
					spiled_fademode_set(SPILEDS_RAINBOW_DOUBLE_WAY_FADE);
			}
			if(get_whether_is_specifswitchmode())
			{
				if(get_whether_speedrhythm())
					spiLedControl.spispecify_table[spiLedControl.autoswitch_num].reverse_and_speedrhythm_flag |= BIT(0);
				else
					spiLedControl.spispecify_table[spiLedControl.autoswitch_num].reverse_and_speedrhythm_flag &= ~BIT(0);
			}
			break;

		case MSG_SPLEDS_MIC_SENSOR_MODE2:
			spiLedControl.num_rhythm_onoff=1;
			clear_fademode_autoswitch();
			{
				if((spiLedControl.fade_mode>=SPILEDS_RAINBOW_FADE)&&(spiLedControl.fade_mode!=SPILEDS_SENSOR_NUM)&&(spiLedControl.fade_mode!=SPILEDS_SENSOR_MODE))
					spiLedControl.fademode_backup=spiLedControl.fade_mode;

				spiLedControl.fade_mode=SPILEDS_SENSOR_NUM;
			}

			spiled_fademode_set(spiLedControl.fade_mode);
			break;

		case MSG_SPLEDS_MIC_SENSOR_MODE3:
			spiLedControl.freq_rhythm_onoff=1;
			clear_fademode_autoswitch();
			spiled_fademode_set(SPILEDS_SENSOR_MODE);
			break;

		#endif


		case MSG_SPILEDS_SPEED_UP:
		 //this condition almost can't hanppen,please abandon
		if((spiLedControl.cur_page == SPILED_FADEMODE_PAGE)&&(spiLedControl.fade_mode==SPILEDS_SENSOR_SPEED))
		{
			break;
		}

		if(spiled_userspeed_index<MAX_USERSPEED_NUM)
			 spiled_userspeed_index++;

//		printf("MSG_SPILED_SPEED:%d\n",spiled_userspeed_table[spiled_userspeed_index]);
		spiled_reflash_speed_reset(spiled_userspeed_table[spiled_userspeed_index]);
		printf("spiLedControl.led_reflash_speed=%d\n",spiLedControl.led_reflash_speed);
		break;

		case MSG_SPILEDS_SPEED_DOWN:
		 //this condition almost can't hanppen,please abandon
		if((spiLedControl.cur_page == SPILED_FADEMODE_PAGE)&&(spiLedControl.fade_mode==SPILEDS_SENSOR_SPEED))
		{
			break;
		}

		if(spiled_userspeed_index>0)
			 spiled_userspeed_index--;

//		printf("MSG_SPILED_SPEED:%d\n",spiled_userspeed_table[spiled_userspeed_index]);
		spiled_reflash_speed_reset(spiled_userspeed_table[spiled_userspeed_index]);
		printf("spiLedControl.led_reflash_speed=%d\n",spiLedControl.led_reflash_speed);
		break;


		case	 MSG_LED_MID_BRIGHT:
				//spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT/2;

				spiLedControl.led_bright=255/2;
				//spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
				if(get_whether_is_specifswitchmode())
				{
					spiLedControl.spispecify_table[spiLedControl.autoswitch_num].specify_brightness=spiLedControl.led_bright;
				}

				if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE)
					{
					spiled_bright_fadeflag=1;
					if(spiLedControl.led_w_buf)
              				spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;

              				if(spiLedControl.led_y_buf)
              				spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
					}
			break;
			case MSG_LED_BRIGHT_SET_50PERCENT:
				spiLedControl.led_bright=128;

			spiLedControl.pwm_temp_mode = TEMP_USER;
					spiLedControl.cur_page=PWMLED_TEMPERATURE_PAGE;

						spiled_bright_fadeflag=1;
						spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;

						spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;

			printf("MSG_LED_BRIGHT_SET_50PERCENT=%d\n",spiLedControl.led_reflash_speed);
				break;
				case MSG_LED_BRIGHT_SET_100PERCENT:
					spiLedControl.led_bright=255;
						spiLedControl.cur_page=PWMLED_TEMPERATURE_PAGE;

				    spiLedControl.pwm_temp_mode = TEMP_USER;
						spiled_bright_fadeflag=1;
						spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;

						spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
						printf("MSG_LED_BRIGHT_SET_100PERCENT=%d\n",spiLedControl.led_reflash_speed);

					break;


		case MSG_LED_BRIGHT_SET_20PERCENT:
			spiLedControl.led_bright=30;
				spiLedControl.cur_page=PWMLED_TEMPERATURE_PAGE;

				spiLedControl.pwm_temp_mode = TEMP_USER;
				spiled_bright_fadeflag=1;
				spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;

				spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;


			printf("MSG_LED_BRIGHT_SET_20PERCENT=%d\n",spiLedControl.led_reflash_speed);
			break;
		case MSG_LED_MAX_BRIGHT:
			spiLedControl.led_bright=255;
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			if(get_whether_is_specifswitchmode())
			{
				spiLedControl.spispecify_table[spiLedControl.autoswitch_num].specify_brightness=spiLedControl.led_bright;
			}

			if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE)
				{
				spiled_bright_fadeflag=1;
				if(spiLedControl.led_w_buf)
				spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;

				if(spiLedControl.led_y_buf)
				spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
				}
		break;

			case MSG_LED_MIN_BRIGHT:
				spiLedControl.ledbrigt_userindex=MIN_SPILED_USERBRIGHT;
				spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
				if(get_whether_is_specifswitchmode())
				{
					spiLedControl.spispecify_table[spiLedControl.autoswitch_num].specify_brightness=spiLedControl.led_bright;
				}

				if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE)
					{
					spiled_bright_fadeflag=1;
					if(spiLedControl.led_w_buf)
								spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;

								if(spiLedControl.led_y_buf)
								spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;

					}
			break;
			case MSG_LED_VOICE_BRIGHT_UP:
				spiLedControl.ledbrigt_userindex=voice_nearest_splled_userbright(spiLedControl.led_bright);
				if(spiLedControl.ledbrigt_userindex<VOICE_MAX_SPILED_USERBRIGHT)
					spiLedControl.ledbrigt_userindex++;

				else
				{
					spiLedControl.ledbrigt_userindex=VOICE_MAX_SPILED_USERBRIGHT;

					spi_led_set_flash(2);
				}
				if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE&&spiLedControl.led_bright==255)
				{


					if(spiLedControl.led_y_buf>spiLedControl.led_w_buf&&spiLedControl.led_y_buf<WY_BOTH_LIGHTNESS)
											{
											spiLedControl.led_bright=spiLedControl.led_y_buf*255/WY_BOTH_LIGHTNESS;
											spiLedControl.led_w_buf=spiLedControl.led_w_buf*WY_BOTH_LIGHTNESS/spiLedControl.led_bright;
											spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
											}
							else if(spiLedControl.led_w_buf&&spiLedControl.led_w_buf<WY_BOTH_LIGHTNESS)
								{
										spiLedControl.led_bright=spiLedControl.led_w_buf*255/WY_BOTH_LIGHTNESS;
										spiLedControl.led_y_buf=spiLedControl.led_y_buf*WY_BOTH_LIGHTNESS/spiLedControl.led_bright;
										spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;
								}

						printf("4 LED_W_buf=%d	LED_Y_buf=%d	 LED_bright=%d	\n",spiLedControl.led_w_buf,spiLedControl.led_y_buf,spiLedControl.led_bright);



				}

				spiLedControl.led_bright=voice_spiled_userbright_table[spiLedControl.ledbrigt_userindex];


				if(get_whether_is_specifswitchmode())
				{
					spiLedControl.spispecify_table[spiLedControl.autoswitch_num].specify_brightness=spiLedControl.led_bright;
				}

				if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE)
					spiled_bright_fadeflag=1;


				 break;


                 case        MSG_LED_BRIGHT_LOOP:
		case MSG_LED_BRIGHT_UP:
		spiLedControl.ledbrigt_userindex=nearest_splled_userbright(spiLedControl.led_bright);
		if(spiLedControl.ledbrigt_userindex<MAX_SPILED_USERBRIGHT)
			spiLedControl.ledbrigt_userindex++;
		else if(Msg==MSG_LED_BRIGHT_LOOP)
			{
			  spiLedControl.ledbrigt_userindex=MIN_SPILED_USERBRIGHT;

			}
		else
		{
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
		}
		if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE&&spiLedControl.led_bright==255)
		{

                    #ifdef BRIGHT_UP_TO_MAX_POWER1

                    #else
			if(spiLedControl.led_y_buf>spiLedControl.led_w_buf&&spiLedControl.led_y_buf<WY_BOTH_LIGHTNESS)
									{
									spiLedControl.led_bright=spiLedControl.led_y_buf*255/WY_BOTH_LIGHTNESS;
									spiLedControl.led_w_buf=spiLedControl.led_w_buf*WY_BOTH_LIGHTNESS/spiLedControl.led_bright;
									spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
									}
					else if(spiLedControl.led_w_buf&&spiLedControl.led_w_buf<WY_BOTH_LIGHTNESS)
						{
								spiLedControl.led_bright=spiLedControl.led_w_buf*255/WY_BOTH_LIGHTNESS;
								spiLedControl.led_y_buf=spiLedControl.led_y_buf*WY_BOTH_LIGHTNESS/spiLedControl.led_bright;
								spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;
						}

				printf("4 LED_W_buf=%d	LED_Y_buf=%d	 LED_bright=%d	\n",spiLedControl.led_w_buf,spiLedControl.led_y_buf,spiLedControl.led_bright);

                        #endif


		}

		spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];




		#if 0
		if(spiLedControl.led_bright<MAX_BRIGHT)
			spiLedControl.led_bright+=10;
		else
			spiLedControl.led_bright=MAX_BRIGHT;
		//printf("----------------------MSG_LED_BRIGHT_UP1111 spiLedControl.led_bright=%d \n",spiLedControl.led_bright);
		#endif

		if(get_whether_is_specifswitchmode())
		{
			spiLedControl.spispecify_table[spiLedControl.autoswitch_num].specify_brightness=spiLedControl.led_bright;
		}

		if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE)
			spiled_bright_fadeflag=1;
		break;

		case MSG_LED_VOICE_BRIGHT_DOWM:

          	       if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE)
					{

                                                          #ifdef APP_MIN_BRIGHT
									 if(spiLedControl.led_y_buf==LITTLE_LIGHT_BRIGHT&&spiLedControl.led_w_buf==LITTLE_LIGHT_BRIGHT&& spiLedControl.led_bright==MAX_BRIGHT)
																 break;
															else
		                                                 #endif
									 if(spiLedControl.led_y_buf<WY_BOTH_LIGHTNESS&&spiLedControl.led_w_buf<WY_BOTH_LIGHTNESS&& spiLedControl.led_bright==MAX_BRIGHT)
															{


												if(spiLedControl.led_y_buf>spiLedControl.led_w_buf)
												{
												spiLedControl.led_bright=spiLedControl.led_y_buf*255/WY_BOTH_LIGHTNESS;
												spiLedControl.led_w_buf=spiLedControl.led_w_buf*WY_BOTH_LIGHTNESS/spiLedControl.led_bright;
												spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
												}
								else if(spiLedControl.led_w_buf)
									{
													spiLedControl.led_bright=spiLedControl.led_w_buf*255/WY_BOTH_LIGHTNESS;
												spiLedControl.led_y_buf=spiLedControl.led_y_buf*WY_BOTH_LIGHTNESS/spiLedControl.led_bright;
												spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;
									}

							printf("4 LED_W_buf=%d	LED_Y_buf=%d	 LED_bright=%d	\n",spiLedControl.led_w_buf,spiLedControl.led_y_buf,spiLedControl.led_bright);

															}
					}




					spiLedControl.ledbrigt_userindex=voice_nearest_splled_userbright(spiLedControl.led_bright);

					if(spiLedControl.ledbrigt_userindex>VOICE_MAX_SPILED_USERBRIGHT)
						spiLedControl.ledbrigt_userindex=VOICE_MAX_SPILED_USERBRIGHT;

					if(spiLedControl.ledbrigt_userindex>VOICE_MIN_SPILED_USERBRIGHT)
						spiLedControl.ledbrigt_userindex--;
					else
					spi_led_set_flash(2);

					spiLedControl.led_bright=voice_spiled_userbright_table[spiLedControl.ledbrigt_userindex];


					if(get_whether_is_specifswitchmode())
					{
						spiLedControl.spispecify_table[spiLedControl.autoswitch_num].specify_brightness=spiLedControl.led_bright;
					}

					if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE)
						spiled_bright_fadeflag=1;
					break;


		case MSG_LED_BRIGHT_DOWM:

#ifdef SPILED_WY_LIGHT_TOGETHER
			break;
#endif
#if 0//ndef LITTLE_NIGHT_USE_BRIGHT
		if(spiLedControl.led_w_buf<=LITTLE_LIGHT_BRIGHT&&spiLedControl.led_y_buf<=LITTLE_LIGHT_BRIGHT&&spiLedControl.fade_mode==SPILEDS_SENSOR_SPEED)
		{
			 if(spiLedControl.led_bright*LITTLE_LIGHT_BRIGHT<spiled_userbright_table[MIN_SPILED_USERBRIGHT]*255)
			 break;
		}
#endif
		if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE)
		{

                  #ifdef APP_MIN_BRIGHT
						 if(spiLedControl.led_y_buf==LITTLE_LIGHT_BRIGHT&&spiLedControl.led_w_buf==LITTLE_LIGHT_BRIGHT&& spiLedControl.led_bright==MAX_BRIGHT)
													 break;
												else
		     #endif
						 if(spiLedControl.led_y_buf<WY_BOTH_LIGHTNESS&&spiLedControl.led_w_buf<WY_BOTH_LIGHTNESS&& spiLedControl.led_bright==MAX_BRIGHT)
												{


									if(spiLedControl.led_y_buf>spiLedControl.led_w_buf)
									{
									spiLedControl.led_bright=spiLedControl.led_y_buf*255/WY_BOTH_LIGHTNESS;
									spiLedControl.led_w_buf=spiLedControl.led_w_buf*WY_BOTH_LIGHTNESS/spiLedControl.led_bright;
									spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
									}
					else if(spiLedControl.led_w_buf)
						{
										spiLedControl.led_bright=spiLedControl.led_w_buf*255/WY_BOTH_LIGHTNESS;
									spiLedControl.led_y_buf=spiLedControl.led_y_buf*WY_BOTH_LIGHTNESS/spiLedControl.led_bright;
									spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;
						}

				printf("4 LED_W_buf=%d	LED_Y_buf=%d	 LED_bright=%d	\n",spiLedControl.led_w_buf,spiLedControl.led_y_buf,spiLedControl.led_bright);

												}
		}




		spiLedControl.ledbrigt_userindex=nearest_splled_userbright(spiLedControl.led_bright);

		if(spiLedControl.ledbrigt_userindex>MAX_SPILED_USERBRIGHT)
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;

		if(spiLedControl.ledbrigt_userindex>MIN_SPILED_USERBRIGHT)
			spiLedControl.ledbrigt_userindex--;

		spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
#if 0
		if(spiLedControl.led_bright>10)
		spiLedControl.led_bright -=10;
#endif

		if(get_whether_is_specifswitchmode())
		{
			spiLedControl.spispecify_table[spiLedControl.autoswitch_num].specify_brightness=spiLedControl.led_bright;
		}

		if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE)
			spiled_bright_fadeflag=1;

		break;



		case MSG_SPILEDS_RAINBALL_DOUBLE:

			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];

		spiLedControl.fade_mode=SPILEDS_RAINBOW_DOUBLE_WAY_FADE;
		printf("----------spiLedControl.fade_mode=%d \n",spiLedControl.fade_mode);
		spiled_fademode_set(spiLedControl.fade_mode);
		spiLedControl.led_reflash_speed=30;

		clear_fademode_autoswitch();
		break;
		case MSG_SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE:
		spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
		spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];

		spiLedControl.fade_mode=SPILEDS_MIXCOLOR_FLOWING_NO_FADE;
		printf("----------spiLedControl.fade_mode444444444=%d \n",spiLedControl.fade_mode);
		spiled_fademode_set(spiLedControl.fade_mode);
		spiLedControl.led_reflash_speed=50;

		clear_fademode_autoswitch();
		break;


		case MSG_SPILEDS_USERMODE_LOOP:
#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
		{
			spiLedControl.halfs_cnt=0;

			if(++spiLedControl.autoswitch_num>(MAX_DEFAULT_MODENUM+customspileds_sequence.list_length-1))
				spiLedControl.autoswitch_num=1;

			printf("------------codemode_autoswitch_num=%d,halfs_cnt=%d \n",spiLedControl.autoswitch_num,spiLedControl.halfs_cnt );

			if(spiLedControl.autoswitch_num<MAX_DEFAULT_MODENUM)
			{
				memcpy(&custom_spiledmode_info,&default_spiledmode_table[spiLedControl.autoswitch_num],sizeof(CUSTOM_LEDMODE_INFO));
			}
			else
			 {
			 	 {
				 	u8 custom_position =spiLedControl.autoswitch_num-MAX_DEFAULT_MODENUM;

					memcpy(&custom_spiledmode_info,&customspileds_sequence.modes_table[custom_position],sizeof(CUSTOM_LEDMODE_INFO));
				}
			 }

			 spiled_customer_fademode_set(&custom_spiledmode_info);

			clear_fademode_autoswitch();
		}
#else
		spiled_usermode_index++;
    #if( BYLE_APP_TYPE== SPEAKER_APP||BYLE_APP_TYPE== BTLINK_APP)//||defined(WS_PWR01)
		if(get_whether_speedrhythm())
		{
			clear_speed_rhythm_flag();
		}
	#endif
      #if defined(LAST_USERMODE_AUTOSWITCH_ONLY_USER_TABLE)
   		if(spiled_usermode_index ==MAX_USERMODE_NUM)
   			{
	               spiLedControl.fademode_auto_switch=3;
			spiLedControl.autoswitch_num=1;
			spiLedControl.halfs_cnt=0;
			spi_led_set_flash(6);
			break;
   			}

	#elif defined(LAST_USERMODE_ENABLE_AUTOSWITCH)
		if(spiled_usermode_index ==MAX_USERMODE_NUM)
		{
			spiLedControl.fademode_auto_switch=3;
			spiLedControl.autoswitch_num=1;
			spiLedControl.halfs_cnt=0;

		       spiled_fademode_set2(sensormode_config_table[spiLedControl.autoswitch_num].specify_fademode,&(sensormode_config_table[spiLedControl.autoswitch_num]));
			   spi_led_set_flash(6);
			break;
		}
	#endif
	      #ifdef SPILEDS_USERMODE_LOOP_WITH_NIGHT_LIGHT
			if(spiled_usermode_index>MAX_USERMODE_NUM+1)
				spiled_usermode_index=1;
			if(spiled_usermode_index==1)
				{
				app_task_put_key_msg(MSG_SPILEDS_TEMP_NIGHT,0);
				break;

				}
               #else
	    	if(spiled_usermode_index>MAX_USERMODE_NUM)
				spiled_usermode_index=1;
		#endif

		if(spiLedControl.cur_page!=SPILED_FADEMODE_PAGE)
			spiled_usermode_index=1;
		printf("-----spiled_usermode_index444455555555555=%d \n",spiled_usermode_index);

		spiLedControl.fade_mode=spiled_usermode_table[spiled_usermode_index];
		printf("----------spiLedControl.fade_mode=%d \n",spiLedControl.fade_mode);


		if(spiLedControl.cur_page!=SPILED_FADEMODE_PAGE) // change speed when first time switch to fade mode
		{
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
		}

		spiled_fademode_set(spiLedControl.fade_mode);
		clear_fademode_autoswitch();
		fademode_speed_filter();
#endif
	#if TCFG_UI_ENABLE
//	ui_set_tmp_menu(MENU_LED_MODE, 2000, spiled_usermode_index, NULL);
	#endif //TCFG_UI_ENABLE
		printf("spiled_userspeed_index5555555555555=%d \n",spiled_usermode_index);
		break;


		case  MSG_SPILEDS_USERMODE_LOOP_WITH_RGB:
#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
					{
						spiLedControl.halfs_cnt=0;

						if(++spiLedControl.autoswitch_num>(MAX_DEFAULT_MODENUM+customspileds_sequence.list_length-1))
							spiLedControl.autoswitch_num=1;

						printf("------------codemode_autoswitch_num=%d,halfs_cnt=%d \n",spiLedControl.autoswitch_num,spiLedControl.halfs_cnt );

						if(spiLedControl.autoswitch_num<MAX_DEFAULT_MODENUM)
						{
							memcpy(&custom_spiledmode_info,&default_spiledmode_table[spiLedControl.autoswitch_num],sizeof(CUSTOM_LEDMODE_INFO));
						}
						else
						 {
							 {
								u8 custom_position =spiLedControl.autoswitch_num-MAX_DEFAULT_MODENUM;

								memcpy(&custom_spiledmode_info,&customspileds_sequence.modes_table[custom_position],sizeof(CUSTOM_LEDMODE_INFO));
							}
						 }

						 spiled_customer_fademode_set(&custom_spiledmode_info);

						clear_fademode_autoswitch();
					}
#else
					spiled_usermode_index++;

			if(spiled_usermode_index>(MAX_USERMODE_NUM+MAX_USER_RGB_NUM))
				{
			    spiled_usermode_index=1;
				}

			if(spiled_usermode_index>MAX_USERMODE_NUM)
				{

				printf("-----spiled_usermode_index444455555555555=%d \n",spiled_usermode_index);
						u8 color_data4[3]={0};//r,g,b
						color_data4[0]=BYTE2(user_rgbcolor_table[spiled_usermode_index-MAX_USERMODE_NUM]);
						color_data4[1]=BYTE1(user_rgbcolor_table[spiled_usermode_index-MAX_USERMODE_NUM]);
						color_data4[2]=BYTE0(user_rgbcolor_table[spiled_usermode_index-MAX_USERMODE_NUM]);
							spiled_color_set(color_data4);

				}
				else
				{

                             #if( BYLE_APP_TYPE== SPEAKER_APP||BYLE_APP_TYPE== BTLINK_APP)//||defined(WS_PWR01)
                             										if(get_whether_speedrhythm())
                             										{
                             											clear_speed_rhythm_flag();
                             										}
                             	#endif
                                   #if defined(LAST_USERMODE_AUTOSWITCH_ONLY_USER_TABLE)
                             										if(spiled_usermode_index ==MAX_USERMODE_NUM)
                             											{
                             												   spiLedControl.fademode_auto_switch=3;
                             											spiLedControl.autoswitch_num=1;
                             											spiLedControl.halfs_cnt=0;
																		spi_led_set_flash(6);
                             											break;
                             											}

                             	#elif defined(LAST_USERMODE_ENABLE_AUTOSWITCH)
                             										if(spiled_usermode_index ==MAX_USERMODE_NUM)
                             										{
                             											spiLedControl.fademode_auto_switch=3;
                             											spiLedControl.autoswitch_num=1;
                             											spiLedControl.halfs_cnt=0;

                             											   spiled_fademode_set2(sensormode_config_table[spiLedControl.autoswitch_num].specify_fademode,&(sensormode_config_table[spiLedControl.autoswitch_num]));
																		   spi_led_set_flash(6);
                             											break;
                             										}
                             	#endif





					printf("-----spiled_usermode_index444455555555555=%d \n",spiled_usermode_index);

					spiLedControl.fade_mode=spiled_usermode_table[spiled_usermode_index];
					printf("----------spiLedControl.fade_mode=%d \n",spiLedControl.fade_mode);


					if(spiLedControl.cur_page!=SPILED_FADEMODE_PAGE) // change speed when first time switch to fade mode
					{
						spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
						spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
					}

					spiled_fademode_set(spiLedControl.fade_mode);
					clear_fademode_autoswitch();
					fademode_speed_filter();
				}
#endif


		break;


		case MSG_SPILEDS_SPEED_LOOP:
		 //this condition almost can't hanppen,please abandon
		if((spiLedControl.cur_page == SPILED_FADEMODE_PAGE)&&(spiLedControl.fade_mode==SPILEDS_SENSOR_SPEED))
		{
			break;
		}

		if(spiled_userspeed_index++>=MAX_USERSPEED_NUM)
			 spiled_userspeed_index =0;

		printf("MSG_SPILED_SPEED:%d\n",spiled_userspeed_table[spiled_userspeed_index]);
		spiled_reflash_speed_reset(spiled_userspeed_table[spiled_userspeed_index]);

		if(get_whether_is_specifswitchmode())
		{
			spiLedControl.spispecify_table[spiLedControl.autoswitch_num].specify_speed=spiled_userspeed_table[spiled_userspeed_index];
		}
		break;


         case  MSG_SPILED_COLOR_SWITCH_WY:
			  spiled_use_rgb_index++;
			  if(spiled_use_rgb_index>(MAX_USER_RGB_NUM+3))
			  spiled_use_rgb_index=1;
			  if(spiled_use_rgb_index<=MAX_USER_RGB_NUM)
			  {
				  u8 color_data[3]={0};//r,g,b

				  color_data[0]=BYTE2(user_rgbcolor_table[spiled_use_rgb_index]);
				  color_data[1]=BYTE1(user_rgbcolor_table[spiled_use_rgb_index]);
				  color_data[2]=BYTE0(user_rgbcolor_table[spiled_use_rgb_index]);
				  spiled_color_set(color_data);
			  }
                          else
 				  {
 				    if(spiled_use_rgb_index==MAX_USER_RGB_NUM+1)
 				    	{
				   spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
				   spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;
 				    	}
				 else      if(spiled_use_rgb_index==MAX_USER_RGB_NUM+2)
 				    	{
				   spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
				   spiLedControl.led_w_buf=0;
 				    	}
				 else
				     	{
				   spiLedControl.led_y_buf=0;
				   spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;
 				    	}
				   spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
				    spiLedControl.pwm_temp_mode = TEMP_USER;
				}




			  break;


		case   MSG_LED_TUTA_COLOR_SEL_MODE:
		case MSG_SPILED_COLOR_SWITCH:
		spiled_use_rgb_index++;
		if(spiled_use_rgb_index>MAX_USER_RGB_NUM)
		spiled_use_rgb_index=1;

		{
			u8 color_data[3]={0};//r,g,b

			color_data[0]=BYTE2(user_rgbcolor_table[spiled_use_rgb_index]);
			color_data[1]=BYTE1(user_rgbcolor_table[spiled_use_rgb_index]);
			color_data[2]=BYTE0(user_rgbcolor_table[spiled_use_rgb_index]);
			spiled_color_set(color_data);
		}

		break;


#if defined(ENABLE_WY_PWM_WHEN_SPISYS)||defined(EN_SPI_COLOR_AND_WHITE_ONE_BY_ONE)
		case MSG_SPILEDS_TEMP_DOWN:

		if(spiLedControl.init_flag==0)
			break;
		if(spiLedControl.led_bright<=LITTLE_LIGHT_BRIGHT)
		 break;
               #if(WY_BOTH_LIGHTNESS<255)

               	 spiled_use_wytemp_index=nearest_splled_led_wy(spiLedControl.led_w_buf,spiLedControl.led_y_buf);
               	  if(spiled_use_wytemp_index<MAX_ADJ_TEMP_INDEX)
               				 {
               				spiled_use_wytemp_index++;
               				 spiLedControl.led_y_buf=wytemptabl[spiled_use_wytemp_index][1];
               				spiLedControl.led_w_buf=wytemptabl[spiled_use_wytemp_index][0];
               				 }
                  #else


					if(spiLedControl.led_w_buf<255)
				  {
				  if(spiLedControl.led_w_buf<235)
				   spiLedControl.led_w_buf+=20;
					else
				   spiLedControl.led_w_buf=255;
				  }
				  else
				  {
					 if(spiLedControl.led_y_buf>20)
					 spiLedControl.led_y_buf-=20;
					 else
				   spiLedControl.led_y_buf=0;
				  }
               	/*	if(spiLedControl.led_w_buf<235)
               			spiLedControl.led_w_buf+=20;
               		else
               			spiLedControl.led_w_buf=255;
               		spiLedControl.led_y_buf=255-spiLedControl.led_w_buf;*/

               #endif
		spiLedControl.enable = 1;
		spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
		spiLedControl.pwm_temp_mode = TEMP_USER;
		break;
               case         MSG_TEMP_LOOP:
		case MSG_SPILEDS_TEMP_UP:
	//	pwmled_coolwarm_set();
		if(spiLedControl.init_flag==0)
			break;
		 if(spiLedControl.led_bright<=LITTLE_LIGHT_BRIGHT)
				  break;

#if(WY_BOTH_LIGHTNESS<255)
		spiled_use_wytemp_index=nearest_splled_led_wy(spiLedControl.led_w_buf,spiLedControl.led_y_buf);
		 	         if(spiled_use_wytemp_index)
				{
			       spiled_use_wytemp_index--;
                                 spiLedControl.led_y_buf=wytemptabl[spiled_use_wytemp_index][1];
                                 spiLedControl.led_w_buf=wytemptabl[spiled_use_wytemp_index][0];

				}
          #else



                          if(spiLedControl.led_y_buf<255)
                          {
                          if(spiLedControl.led_y_buf<235)
                          spiLedControl.led_y_buf+=20;
                          else
                          spiLedControl.led_y_buf=255;
                          }
                          else
                          {
                          if(spiLedControl.led_w_buf>20)
                          spiLedControl.led_w_buf-=20;
                          else
                          	{
               			  if(Msg==MSG_TEMP_LOOP&& spiLedControl.led_w_buf==0)
               			  	{
                                              spiLedControl.led_w_buf=255;
					     spiLedControl.led_y_buf=0;
               			  	}
				      else
					  spiLedControl.led_w_buf=0;
                          	}
                          }

		/*
		  if(spiLedControl.led_y_buf<235)
			  spiLedControl.led_y_buf+=20;
		  else
			  spiLedControl.led_y_buf=255;
		  spiLedControl.led_w_buf=255-spiLedControl.led_y_buf;*/
         #endif



		spiLedControl.enable = 1;
		spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
		spiLedControl.pwm_temp_mode = TEMP_USER;
		break;
		case MSG_LED_VOICE_COLOR_TEMP_WHITE:

			case MSG_SPILEDS_TEMP_WHITE:
			if(spiLedControl.init_flag==0)
				return;

			spiLedControl.enable = 1;
			spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
			spiLedControl.pwm_temp_mode = TEMP_USER;

			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;

			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];

                      	spiLedControl.led_y_buf=0;
                      	spiLedControl.led_w_buf=255;
			break;
			case MSG_LED_VOICE_COLOR_TEMP_YELLOW:

			case MSG_SPILEDS_TEMP_YELLOW:
			if(spiLedControl.init_flag==0)
				return;

			spiLedControl.enable = 1;
			spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
			spiLedControl.pwm_temp_mode = TEMP_USER;

			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;

			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];

                      	spiLedControl.led_y_buf=255;
                      	spiLedControl.led_w_buf=0;
			break;
			case MSG_LED_VOICE_COLOR_TEMP_SUN:

		case MSG_SPILEDS_TEMP_NATURAL:
		if(spiLedControl.init_flag==0)
			return;

		spiLedControl.enable = 1;
		spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
		spiLedControl.pwm_temp_mode = TEMP_USER;

		spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;

		spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];

	#if defined(HALF_POWER_WY)
		spiLedControl.led_y_buf=125;
		spiLedControl.led_w_buf=125;
	#else
		spiLedControl.led_y_buf=255;
		spiLedControl.led_w_buf=255;
	#endif
		break;
	       case MSG_LED_NIGHT:

		case MSG_SPILEDS_TEMP_NIGHT:
		if(spiLedControl.init_flag==0)
			return;

		spiLedControl.enable = 1;
		spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
		spiLedControl.pwm_temp_mode = TEMP_USER;
	#ifdef LITTLE_NIGHT_USE_BRIGHT
		spiLedControl.led_y_buf=250;
		spiLedControl.led_w_buf=250;

		spiLedControl.ledbrigt_userindex=MIN_SPILED_USERBRIGHT;
		spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
	#else
		spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
		spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];

		spiLedControl.led_y_buf=LITTLE_LIGHT_BRIGHT;
		spiLedControl.led_w_buf=LITTLE_LIGHT_BRIGHT;
	#endif
		break;

		case MSG_SPILEDS_TEMP3_SWITCH:
              if(spiLedControl.init_flag==0)
              			return;

		spiLedControl.enable = 1;
		spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
		spiLedControl.pwm_temp_mode = TEMP_USER;

		if((spiLedControl.led_w_buf==0)&&(spiLedControl.led_y_buf==255))
		{
			spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
			spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;


			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
	           #ifdef MAX_LED_POWER
			spiLedControl.led_bright=MAX_LED_POWER;
			 #else
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
			 #endif

		}
		else if((spiLedControl.led_w_buf==WY_BOTH_LIGHTNESS)&&(spiLedControl.led_y_buf==WY_BOTH_LIGHTNESS))
		{
			spiLedControl.led_y_buf=0;
			spiLedControl.led_w_buf=255;
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];

		}
		else
		{
			spiLedControl.led_y_buf=255;
			spiLedControl.led_w_buf=0;
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
		}

		//if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE)
		//spiled_bright_fadeflag=1;
		break;

		break;
		case MSG_LED_VOICE_COLOR_TEMP:
               if(spiLedControl.enable==0)
				   break;
		case MSG_LED_COLOR_TEMP:

		case MSG_SPILEDS_TEMP_SWITCH:
		if(spiLedControl.init_flag==0)
			return;

		spiLedControl.enable = 1;
		spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
		spiLedControl.pwm_temp_mode = TEMP_USER;

	#if (IR_TYPE==IR_SPIRGB_WY_YR)
		if((spiLedControl.led_w_buf==0)&&(spiLedControl.led_y_buf==255))
		{
			spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
			spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;

	             #ifdef MAX_LED_POWER
			spiLedControl.led_bright=MAX_LED_POWER;
			 #else
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
			 #endif

		}
		else if((spiLedControl.led_w_buf==WY_BOTH_LIGHTNESS)&&(spiLedControl.led_y_buf==WY_BOTH_LIGHTNESS))
		{
			spiLedControl.led_y_buf=0;
			spiLedControl.led_w_buf=255;
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];

		}

                 #ifndef DISABLE_LITTLE_LIGHT
		else if((spiLedControl.led_w_buf==255)&&(spiLedControl.led_y_buf==0))
		{



		#ifdef LITTLE_NIGHT_USE_BRIGHT
			spiLedControl.led_y_buf=250;
			spiLedControl.led_w_buf=250;
			spiLedControl.led_bright=LITTLE_LIGHT_BRIGHT;
		#else
			spiLedControl.led_y_buf=LITTLE_LIGHT_BRIGHT;
			spiLedControl.led_w_buf=LITTLE_LIGHT_BRIGHT;
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
		#endif

		}
		#endif
		else
		{
			spiLedControl.led_y_buf=255;
			spiLedControl.led_w_buf=0;
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
		}
	#else

		if((spiLedControl.led_w_buf==255)&&(spiLedControl.led_y_buf==0))
		{
			spiLedControl.led_y_buf=255;
			spiLedControl.led_w_buf=0;
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
		}
		else if((spiLedControl.led_w_buf==0)&&(spiLedControl.led_y_buf==255))
		{
			spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
			spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
               #ifdef MAX_LED_POWER
			spiLedControl.led_bright=MAX_LED_POWER;
			 #else
			 spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
                #endif
		}
#ifndef COLOR_TEMP_KEY_DISABLE_NIGHT_LIGHT
#ifndef DISABLE_LITTLE_LIGHT
		else if((spiLedControl.led_w_buf==WY_BOTH_LIGHTNESS)&&(spiLedControl.led_y_buf==WY_BOTH_LIGHTNESS))
		{

	#ifdef LITTLE_NIGHT_USE_BRIGHT
			spiLedControl.led_y_buf=250;
			spiLedControl.led_w_buf=250;
	             spiLedControl.led_bright=LITTLE_LIGHT_BRIGHT;

	#else
			spiLedControl.led_y_buf=LITTLE_LIGHT_BRIGHT;
			spiLedControl.led_w_buf=LITTLE_LIGHT_BRIGHT;
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
	#endif
		}
#endif
#endif

		else
		{
			spiLedControl.led_y_buf=0;
			spiLedControl.led_w_buf=255;
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];

		}
	#endif
		//if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE)
		//spiled_bright_fadeflag=1;
		break;

#endif
		case MSG_SPILEDS_USER_STROBE:
            spiLedControl.fade_mode=SPILEDS_FLASH_STACK;
		printf("----------spiLedControl.fade_mode=%d \n",spiLedControl.fade_mode);
		spiled_fademode_set3(spiLedControl.fade_mode,255,10);
		clear_fademode_autoswitch();
		break;

		case MSG_SPILEDS_USER_FLASH:
            spiLedControl.fade_mode=SPILEDS_SOS_ALARM;
		printf("----------spiLedControl.fade_mode=%d \n",spiLedControl.fade_mode);
		spiled_fademode_set3(spiLedControl.fade_mode,255,20);
		clear_fademode_autoswitch();
		break;


	           case MSG_SPILEDS_OPEN_WAY:
		spiLedControl.fade_mode=SPILEDS_PURPLE_BUILDING_BLOCKS_OPENWAY;
		printf("----------spiLedControl.fade_mode=%d \n",spiLedControl.fade_mode);
		spiled_fademode_set(spiLedControl.fade_mode);
		clear_fademode_autoswitch();
		break;

	           case MSG_SPILEDS_CLOSE_WAY:
		spiLedControl.fade_mode=SPILEDS_PURPLE_BUILDING_BLOCKS_CLOSEWAY;
		printf("----------spiLedControl.fade_mode=%d \n",spiLedControl.fade_mode);
		spiled_fademode_set(spiLedControl.fade_mode);
		clear_fademode_autoswitch();
		break;
           case MSG_SPILEDS_FLOW1_WAY:
		spiLedControl.user_rhythm_type =0;
	      spiLedControl.flowing_reverse_on =1;
		if(get_whether_is_specifswitchmode())
		{
				spispecifytable_reverse_set(spiLedControl.flowing_reverse_on,spiLedControl.autoswitch_num);
		}

#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
			spiLedControl.halfs_cnt=0;
                if(spiLedControl.autoswitch_num!=5)
                	{
                	spiLedControl.autoswitch_num=5;
                         memcpy(&custom_spiledmode_info,&default_spiledmode_table[spiLedControl.autoswitch_num],sizeof(CUSTOM_LEDMODE_INFO));
					 spiled_customer_fademode_set(&custom_spiledmode_info);

			clear_fademode_autoswitch();
                	}


#endif


		printf("spiLedControl.flowing_reverse_on=%d \n",spiLedControl.flowing_reverse_on);

		break;
           case MSG_SPILEDS_FLOW2_WAY:
					spiLedControl.user_rhythm_type =0;
	      spiLedControl.flowing_reverse_on =0;
		if(get_whether_is_specifswitchmode())
		{
				spispecifytable_reverse_set(spiLedControl.flowing_reverse_on,spiLedControl.autoswitch_num);
		}

#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
			spiLedControl.halfs_cnt=0;
                if(spiLedControl.autoswitch_num!=5)
                	{
                	spiLedControl.autoswitch_num=5;
                         memcpy(&custom_spiledmode_info,&default_spiledmode_table[spiLedControl.autoswitch_num],sizeof(CUSTOM_LEDMODE_INFO));
					 spiled_customer_fademode_set(&custom_spiledmode_info);

			clear_fademode_autoswitch();
                	}
#endif


		printf("spiLedControl.flowing_reverse_on=%d \n",spiLedControl.flowing_reverse_on);

		break;

         case MSG_SPILEDS_FLOW3_WAY:
		spiLedControl.user_rhythm_type =0;
	      spiLedControl.flowing_reverse_on =1;
		if(get_whether_is_specifswitchmode())
		{
				spispecifytable_reverse_set(spiLedControl.flowing_reverse_on,spiLedControl.autoswitch_num);
		}

#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
			spiLedControl.halfs_cnt=0;
                if(spiLedControl.autoswitch_num!=7)
                	{
                	spiLedControl.autoswitch_num=7;
                         memcpy(&custom_spiledmode_info,&default_spiledmode_table[spiLedControl.autoswitch_num],sizeof(CUSTOM_LEDMODE_INFO));
					 spiled_customer_fademode_set(&custom_spiledmode_info);

			clear_fademode_autoswitch();
                	}
#endif


		printf("spiLedControl.flowing_reverse_on=%d \n",spiLedControl.flowing_reverse_on);

		break;
           case MSG_SPILEDS_FLOW4_WAY:
					spiLedControl.user_rhythm_type =0;
	      spiLedControl.flowing_reverse_on =0;
		if(get_whether_is_specifswitchmode())
		{
				spispecifytable_reverse_set(spiLedControl.flowing_reverse_on,spiLedControl.autoswitch_num);
		}

#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
			spiLedControl.halfs_cnt=0;
                if(spiLedControl.autoswitch_num!=7)
                	{
                	spiLedControl.autoswitch_num=7;
                         memcpy(&custom_spiledmode_info,&default_spiledmode_table[spiLedControl.autoswitch_num],sizeof(CUSTOM_LEDMODE_INFO));
					 spiled_customer_fademode_set(&custom_spiledmode_info);

			clear_fademode_autoswitch();
                	}
#endif


		printf("spiLedControl.flowing_reverse_on=%d \n",spiLedControl.flowing_reverse_on);

		break;

           case MSG_SPILEDS_FLOW5_WAY:
					spiLedControl.user_rhythm_type =0;
	      spiLedControl.flowing_reverse_on =1;
		if(get_whether_is_specifswitchmode())
		{
				spispecifytable_reverse_set(spiLedControl.flowing_reverse_on,spiLedControl.autoswitch_num);
		}

#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
			spiLedControl.halfs_cnt=0;
                if(spiLedControl.autoswitch_num!=12)
                	{
                	spiLedControl.autoswitch_num=12;
                         memcpy(&custom_spiledmode_info,&default_spiledmode_table[spiLedControl.autoswitch_num],sizeof(CUSTOM_LEDMODE_INFO));
					 spiled_customer_fademode_set(&custom_spiledmode_info);

			clear_fademode_autoswitch();
                	}
#endif


		printf("spiLedControl.flowing_reverse_on=%d \n",spiLedControl.flowing_reverse_on);

		break;
           case MSG_SPILEDS_FLOW6_WAY:
					spiLedControl.user_rhythm_type =0;
	      spiLedControl.flowing_reverse_on =0;
		if(get_whether_is_specifswitchmode())
		{
				spispecifytable_reverse_set(spiLedControl.flowing_reverse_on,spiLedControl.autoswitch_num);
		}

#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
			spiLedControl.halfs_cnt=0;
                if(spiLedControl.autoswitch_num!=12)
                	{
                	spiLedControl.autoswitch_num=12;
                         memcpy(&custom_spiledmode_info,&default_spiledmode_table[spiLedControl.autoswitch_num],sizeof(CUSTOM_LEDMODE_INFO));
					 spiled_customer_fademode_set(&custom_spiledmode_info);

			clear_fademode_autoswitch();
                	}
#endif


		printf("spiLedControl.flowing_reverse_on=%d \n",spiLedControl.flowing_reverse_on);

		break;

		      case MSG_SPILEDS_FLOW7_WAY:
					spiLedControl.user_rhythm_type =0;
	      spiLedControl.flowing_reverse_on =1;
		if(get_whether_is_specifswitchmode())
		{
				spispecifytable_reverse_set(spiLedControl.flowing_reverse_on,spiLedControl.autoswitch_num);
		}

#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
			spiLedControl.halfs_cnt=0;
                if(spiLedControl.autoswitch_num!=3)
                	{
                	spiLedControl.autoswitch_num=3;
                         memcpy(&custom_spiledmode_info,&default_spiledmode_table[spiLedControl.autoswitch_num],sizeof(CUSTOM_LEDMODE_INFO));
					 spiled_customer_fademode_set(&custom_spiledmode_info);

			clear_fademode_autoswitch();
                	}
#endif


		printf("spiLedControl.flowing_reverse_on=%d \n",spiLedControl.flowing_reverse_on);

		break;
           case MSG_SPILEDS_FLOW8_WAY:
					spiLedControl.user_rhythm_type =0;
	      spiLedControl.flowing_reverse_on =0;
		if(get_whether_is_specifswitchmode())
		{
				spispecifytable_reverse_set(spiLedControl.flowing_reverse_on,spiLedControl.autoswitch_num);
		}

#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
			spiLedControl.halfs_cnt=0;
                if(spiLedControl.autoswitch_num!=3)
                	{
                	spiLedControl.autoswitch_num=3;
                         memcpy(&custom_spiledmode_info,&default_spiledmode_table[spiLedControl.autoswitch_num],sizeof(CUSTOM_LEDMODE_INFO));
					 spiled_customer_fademode_set(&custom_spiledmode_info);

			clear_fademode_autoswitch();
                	}
#endif


		printf("spiLedControl.flowing_reverse_on=%d \n",spiLedControl.flowing_reverse_on);

		break;


           case MSG_SPILEDS_FLOW9_WAY:
					spiLedControl.user_rhythm_type =0;
	      spiLedControl.flowing_reverse_on =0;
		if(get_whether_is_specifswitchmode())
		{
				spispecifytable_reverse_set(spiLedControl.flowing_reverse_on,spiLedControl.autoswitch_num);
		}

#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
			spiLedControl.halfs_cnt=0;
                if(spiLedControl.autoswitch_num!=9)
                	{
                	spiLedControl.autoswitch_num=9;
                         memcpy(&custom_spiledmode_info,&default_spiledmode_table[spiLedControl.autoswitch_num],sizeof(CUSTOM_LEDMODE_INFO));
					 spiled_customer_fademode_set(&custom_spiledmode_info);

			clear_fademode_autoswitch();
                	}
#endif


		printf("spiLedControl.flowing_reverse_on=%d \n",spiLedControl.flowing_reverse_on);

		break;


		case MSG_SPILEDS_STROBE:
		spiLedControl.fade_mode=SPILEDS_FLASH_STACK;
		printf("----------spiLedControl.fade_mode=%d \n",spiLedControl.fade_mode);
		spiled_fademode_set(spiLedControl.fade_mode);
		clear_fademode_autoswitch();
		break;


		case MSG_SPILEDS_RGB_TEMP:
                    	if(spiLedControl.led_r_buf==255&&spiLedControl.led_g_buf==255&&spiLedControl.led_b_buf==255)
                    		{
			        u8 color_data[3]={255,128,255};//r,g,b
			        spiled_color_set(color_data);
                    		}
			else
				{
			        u8 color_data1[3]={255,255,255};//r,g,b
			        spiled_color_set(color_data1);
				}

		break;
		case MSG_LED_WHITE:
		case MSG_SPILED_MIX_WHITE:
	      #if defined(ENABLE_WY_PWM_WHEN_SPISYS)||defined(EN_SPI_COLOR_AND_WHITE_ONE_BY_ONE)

	                 	{

			   pwmled_temp_mode_set(TEMP_COLDWHITE);
			   break;
	                 	}
               #endif
		{
			u8 color_data[3]={255,255,255};//r,g,b
			spiled_color_set(color_data);
		}
		break;
	       case MSG_LED_crimson:
			{   u8 color_data[3]={220,20,60};//r,g,b
			   spiled_color_set(color_data);
	        	}
			   break;
		case  MSG_LED_salmon:
                      {   u8 color_data[3]={200,180,0};//r,g,b
			   spiled_color_set(color_data);
			}
			break;

		case MSG_LED_REG:
		{
			u8 color_data[3]={255,0,0};//r,g,b
			spiled_color_set(color_data);
		}
		break;


		case MSG_LED_GREEG:
		{
			u8 color_data[3]={0,255,0};//r,g,b
			spiled_color_set(color_data);
		}
		break;

		case MSG_LED_BLUE:
		{
			u8 color_data[3]={0,0,255};//r,g,b
			spiled_color_set(color_data);
		}
		break;

		case MSG_SPILED_RED:
		{
			u8 color_data[3]={255,0,0};//r,g,b
			spiled_color_set(color_data);
		}
		break;

		// 橙红
		case MSG_SPILED_ORANGE_RED:
		{
			u8 color_data[3]={255,20,0};//r,g,b
			spiled_color_set(color_data);
		}
		break;


		// 深橙
		case MSG_SPILED_DARK_ORANGE:
		{
			u8 color_data[3]={255,70,0};//r,g,b
			spiled_color_set(color_data);
		}
		break;


		case MSG_SPILED_ORANGE:
		{
			u8 color_data[3]={255,120,0};//r,g,b
			spiled_color_set(color_data);
		}
		break;
		case MSG_LED_gold:
		case MSG_SPILED_GOLD:
		{
			u8 color_data[3]={255,165,0};//r,g,b
			spiled_color_set(color_data);
		}
		break;


		case MSG_SPILED_YELLOW:
		{
			u8 color_data[3]={255,255,0};//r,g,b
			spiled_color_set(color_data);
		}
		break;

		case MSG_SPILED_GREEN:
		{
			u8 color_data[3]={0,255,0};//r,g,b

			spiled_color_set(color_data);
		}
		break;

		// 淡绿??
		case MSG_SPILED_LIGHT_GREEN:
		{
			u8 color_data[3]={148,233,144};//r,g,b

			spiled_color_set(color_data);
		}
		break;

		//青色
		case MSG_SPILED_CYAN:
		{
			u8 color_data[3]={0,255,255};//r,g,b

			spiled_color_set(color_data);
		}
		break;

		//深青??
		case MSG_SPILED_DARK_CYAN:
		{
			u8 color_data[3]={0,100,100};//r,g,b

			spiled_color_set(color_data);
		}
		break;

		//水鸭??
		case MSG_SPILED_TEAL:
		{
			u8 color_data[3]={0,70,70};//r,g,b

			spiled_color_set(color_data);
		}
		break;

		case MSG_SPILED_BLUE:
		{
			u8 color_data[3]={0,0,255};//r,g,b

			spiled_color_set(color_data);
		}
		break;

		// 道奇??
		case MSG_SPILED_DODER_BLUE:
		{
			u8 color_data[3]={30,144,255};//r,g,b

			spiled_color_set(color_data);
		}
		break;

		case MSG_SPILED_MEDIUM_PURPLE:
		{
			u8 color_data[3]={147,112,219};//r,g,b
			spiled_color_set(color_data);
		}
		break;


		case MSG_SPILED_PURPLE:
		{
			u8 color_data[3]={128,0,128};//r,g,b
			spiled_color_set(color_data);
		}
		break;

		//紫红
		case MSG_SPILED_PURPLE_RED:
		{
			u8 color_data[3]={255,0,255};//r,g,b

			spiled_color_set(color_data);
		}

		break;

		case MSG_SPILED_DODER_BLUE1:
		{
			u8 color_data[3]={100,112,150};//r,g,b
			spiled_color_set(color_data);
		}
		break;


		case MSG_SPILED_PURPLE1:
		{
			u8 color_data[3]={80,0,80};//r,g,b
			spiled_color_set(color_data);
		}
		break;

		//紫红
		case MSG_SPILED_MEDIUM_PURPLE1:
		{
			u8 color_data[3]={128,0,255};//r,g,b

			spiled_color_set(color_data);
		}

		break;


	}
}

u8 spiflashTimer=80;

void spiled_2ms_handle(void )
{
	static u32 tm_2ms=0;
	static u8 save_cnt=0;

	tm_2ms ++;


	if(spiled_powercnt)
	{
		if(tm_2ms%500==0)
		{
			if(--spiled_powercnt==0)
			{
				spiLedControl.poweronmode_switchflag=0;
				printf("\n 10S spiled_save_info = %d\n",   spiled_powercnt);
				spiled_save_info();
			}
		}
	}
	else if(spiled_savecnt)
	{
		if(tm_2ms%250==0)
		{
			if(--spiled_savecnt==0)
			{
				spiled_save_info();
			}
		}
	}

#ifdef SUPPORT_CUSTOMER_CONFIG_LEDMODE
	if(tm_2ms%250==0)
	{
		if(spiled_custominfo_savecnt)
		{
			if(--spiled_custominfo_savecnt==0)
			{
				save_spiled_custom_modeinfo();
			}
		}
	}
#endif



}


void dir_set_led_on_off( u8 on_off)
{

     if(on_off)
     	{
		// spi_pixel.led[RGBLED_LED_NUM].g =80;
		// spi_pixel.led[RGBLED_LED_NUM].r = 80;
		// spi_pixel.led[RGBLED_LED_NUM].b =80;
       #ifdef	ENABLE_WY_PWM_WHEN_SPISYS
		if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE)
			{

			if(on_off)
				{
			sled_y_pwm(50);
		        sled_w_pwm(50);
				}
			}
		else
	#endif
			{
	               memset(&spi_pixel, 0x50, sizeof(spi_pixel));
		      #if defined(ONEBYTE_TOW_BIT)
                       twobits_convert_onebyte_send();
                       #else
                       onebit_transform_onebyte_send();
                       #endif
			}

     	}
     else
          {
              #ifdef	 ENABLE_WY_PWM_WHEN_SPISYS
          		if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE)
			{
			sled_y_pwm(0);
		        sled_w_pwm(0);
			}
		else
			#endif
			{

		         memset(&spi_pixel, 0x00, sizeof(spi_pixel));
                       #if defined(ONEBYTE_TOW_BIT)
                       twobits_convert_onebyte_send();
                       #else
                       onebit_transform_onebyte_send();
                       #endif
			}
          }

}


u8 filter_wy_times=0;
u8 spiled_clear_times=0;

void spiLedLoop(void)
{
	static u8 backup_page=0;  //当前界面
	static u8 spi_2ms_count=0;
#ifdef  CAR_LED
       if(is_car_busy())
		return;
#endif

	if(spiLedControl.init_flag==0)
	{
		return;
	}
#if 1
		if(spiled_flash_cnt)
		{
			if(spiflashTimer)
				spiflashTimer--;

			if(spiflashTimer==0)
			{
				spiled_flash_cnt--;
							 if(spiled_flash_cnt==0)
								{

					                       //    spiLedControl.led_bright=temp_bright;
                                                         #ifdef	   ENABLE_WY_PWM_WHEN_SPISYS
								  if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE)
								  	{
									  sled_w_pwm(spiLedControl.wyled_fade.w*spiLedControl.wyled_fade.br/255);
									  sled_y_pwm(spiLedControl.wyled_fade.y*spiLedControl.wyled_fade.br/255);

								  	}
								  else
							 #endif
								  	{
							                  spileds_data_send(0);
								  	}
								}
				else if(spiled_flash_cnt%2 ==0)
				{
					//spileds_singlecolor_bright_set(spiled_userbright_table[spiLedControl.ledbrigt_userindex]);
					dir_set_led_on_off(1);
					//spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
				}
				else
				{
					//spileds_singlecolor_bright_set(0);

					dir_set_led_on_off(0);
					//spiLedControl.led_bright=0;
				}

				spiflashTimer =120;
			}
			return ;
		}
#endif

	spiled_2ms_handle();

	// 2ms detect
	if(spiLedControl.cur_page!= backup_page)
	{
		if(spiLedControl.cur_page==PWMLED_TEMPERATURE_PAGE)
		{
#if defined(ENABLE_WY_PWM_WHEN_SPISYS)

			spileds_clear();
			printf("----spiled_clear_times_start\n");
	#if defined(MULTI_TIMES_CLEAR_SPILED)
		      filter_wy_times=10;
			spiled_clear_times=3;
	#else

		#if defined(DISABLE_CLOSE_GPIO_WHEN_PWM_0)
			sled_pwm_open();
		#endif

	#endif


#endif
			memset(&spiLedControl.wyled_fade, 0, sizeof(WYLED_PARA));
		}
		else
		{
#ifdef FR017
		   sled_y_pwm(LITTLE_LIGHT_BRIGHT);
	          sled_w_pwm(LITTLE_LIGHT_BRIGHT);
#elif defined(ENABLE_WY_PWM_WHEN_SPISYS)
			sled_pwm_close();
#endif
			if(spiLedControl.cur_page==SPILED_MAIN_PAGE)
			{
				memset(&spiLedControl.scan_duty, 0, sizeof(RGBLED_PARA));
			}
		}

		backup_page = spiLedControl.cur_page;
	}



	switch (spiLedControl.cur_page)
	{


	        case   SPILED_NOR_ON_PAGE:

			break;
		case SPILED_MAIN_PAGE:
			spiled_main_view_loop();
			break;

		case SPILED_FADEMODE_PAGE:
			if((spiLedControl.fade_pause_flag==1)&&(spiLedControl.enable==1))
				break;

			spiled_fade_view_loop();
			break;


#if 0//defined(EN_SPI_COLOR_AND_WHITE_ONE_BY_ONE)
		case SPILED_TEMPERATURE_PAGE:
			spiled_temp_view_loop();
			break;
#endif



#if defined(ENABLE_WY_PWM_WHEN_SPISYS)||defined(EN_SPI_COLOR_AND_WHITE_ONE_BY_ONE)
						case	 SPILED_INIT_PAGE:

								sled_pwm_open();
						sled_w_pwm(spiLedControl.led_w_buf*spiLedControl.led_bright/255);
							sled_y_pwm(spiLedControl.led_y_buf*spiLedControl.led_bright/255);
						backup_page = spiLedControl.cur_page=PWMLED_TEMPERATURE_PAGE;
						spiLedControl.wyled_fade.y=spiLedControl.led_y_buf;
						spiLedControl.wyled_fade.w=spiLedControl.led_w_buf;
						spiLedControl.wyled_fade.br=spiLedControl.led_bright;
						spiled_bright_fadeflag=0;

						break;



		case PWMLED_TEMPERATURE_PAGE:
#if defined(MULTI_TIMES_CLEAR_SPILED)
			if(filter_wy_times)
			{
				filter_wy_times--;
				break;
			}

			if(spiled_clear_times)
			{
				spi_2ms_count++;
				if(spi_2ms_count>15)
				{
					spi_2ms_count=0;
					printf("----spiled_clear_times=%d \n",spiled_clear_times);
					spiled_clear_times--;
					spileds_clear();
			#if defined(DISABLE_CLOSE_GPIO_WHEN_PWM_0)
					sled_pwm_open();
			#endif
				}
			}

#endif
			pwmled_temp_view_loop();
			break;
#endif

		default:
			break;
	}

}


#ifndef  WY_FADETIME_CNT
#if defined(ENABLE_WY_PWM_WHEN_SPISYS)
#define  WY_FADETIME_CNT 3;
#else
#define  WY_FADETIME_CNT 10
#endif
#endif
u8 pwm_fadetime_interval=WY_FADETIME_CNT;

static void pwmled_temp_set()
{
	static u8 w,y,br;
	static u8 fade_y_destiny,fade_w_destiny,fade_bright_destiny;
	u8 different_value;

	//情景模式设置最大亮??其余根据bright设置
	//spiLedControl.led_bright = (spiLedControl.cur_page != PWMLED_TEMPERATURE_PAGE)?MAX_BRIGHT:spiLedControl.led_bright;
	fade_bright_destiny = spiLedControl.led_bright;

	fade_y_destiny=(spiLedControl.enable)?spiLedControl.led_y_buf:0;
	fade_w_destiny=(spiLedControl.enable)?spiLedControl.led_w_buf:0;
#if defined(DISABLE_CLOSE_GPIO_WHEN_PWM_0)

         if(spiLedControl.led_w_buf&&spi_first_Wpwm_int==0)
               	{
                    sled_w_init();
           	      spi_first_Wpwm_int=1;
               	}

 		    if(spiLedControl.led_y_buf&&spi_first_Ypwm_int==0)
               	{
                   sled_y_init();
                   spi_first_Ypwm_int=1;
           	    }

#endif
	pwm_fadetime_interval =WY_FADETIME_CNT;

	do
	{
		if (spiLedControl.wyled_fade.y < fade_y_destiny)
		{
			different_value=fade_y_destiny-spiLedControl.wyled_fade.y;
#if defined(FADE_WY_USER_CHANGE_SPEED)
			if(different_value<15)
				pwm_fadetime_interval=4;
			else if(different_value<128)
				pwm_fadetime_interval=2;
			else
				pwm_fadetime_interval=1;

			spiLedControl.wyled_fade.y++;
			#if(TCFG_CLOCK_SYS_SRC==SYS_CLOCK_INPUT_PLL_RCL)
		        if(spiLedControl.wyled_fade.y < fade_y_destiny)
			spiLedControl.wyled_fade.y++;
			#endif
#else
			if(spiLedControl.wyled_fade.y<10)
				spiLedControl.wyled_fade.y++;
			else if(spiLedControl.wyled_fade.y<50&&different_value>4)
				spiLedControl.wyled_fade.y+=4;
			else if(spiLedControl.wyled_fade.y<250&&different_value>5)
				spiLedControl.wyled_fade.y+=5;
			else
				spiLedControl.wyled_fade.y++;
#endif
		}
		else if (spiLedControl.wyled_fade.y > fade_y_destiny)
		{

			different_value=spiLedControl.wyled_fade.y-fade_y_destiny;
#if defined(FADE_WY_USER_CHANGE_SPEED)
			if(different_value<15)
				pwm_fadetime_interval=4;
			else if(different_value<128)
				pwm_fadetime_interval=2;
			else
				pwm_fadetime_interval=1;

			spiLedControl.wyled_fade.y--;
                      #if(TCFG_CLOCK_SYS_SRC==SYS_CLOCK_INPUT_PLL_RCL)
			  if (spiLedControl.wyled_fade.y > fade_y_destiny)
				  spiLedControl.wyled_fade.y--;
		          #endif


#else
			if(spiLedControl.wyled_fade.y<10)
				spiLedControl.wyled_fade.y--;
			else if(spiLedControl.wyled_fade.y<50&&different_value>4)
				spiLedControl.wyled_fade.y-=4;
			else if(different_value>5)
				spiLedControl.wyled_fade.y-=5;
			else
				spiLedControl.wyled_fade.y--;
#endif

		}

		if (spiLedControl.wyled_fade.w < fade_w_destiny)
		{
			different_value=fade_w_destiny-spiLedControl.wyled_fade.w;

#if defined(FADE_WY_USER_CHANGE_SPEED)
			if(different_value<15)
				pwm_fadetime_interval=4;
			else if(different_value<128)
				pwm_fadetime_interval=2;
			else
				pwm_fadetime_interval=1;

			spiLedControl.wyled_fade.w++;
				#if(TCFG_CLOCK_SYS_SRC==SYS_CLOCK_INPUT_PLL_RCL)
		        if(spiLedControl.wyled_fade.w < fade_w_destiny)
			spiLedControl.wyled_fade.w++;
			#endif
#else
			if(spiLedControl.wyled_fade.w<10)
				spiLedControl.wyled_fade.w++;
			else if(spiLedControl.wyled_fade.w<50&&different_value>4)
				spiLedControl.wyled_fade.w+=4;
			else if(spiLedControl.wyled_fade.w<250&&different_value>5)
				spiLedControl.wyled_fade.w+=5;
			else
				spiLedControl.wyled_fade.w++;
#endif

		}
		else if (spiLedControl.wyled_fade.w > fade_w_destiny)
		{

			different_value=spiLedControl.wyled_fade.w-fade_w_destiny;

#if defined(FADE_WY_USER_CHANGE_SPEED)
			if(different_value<15)
				pwm_fadetime_interval=4;
			else if(different_value<128)
				pwm_fadetime_interval=2;
			else
				pwm_fadetime_interval=1;
			spiLedControl.wyled_fade.w--;
                         #if(TCFG_CLOCK_SYS_SRC==SYS_CLOCK_INPUT_PLL_RCL)
			if (spiLedControl.wyled_fade.w > fade_w_destiny)
						spiLedControl.wyled_fade.w--;
			#endif



#else
			if(spiLedControl.wyled_fade.w<10)
				spiLedControl.wyled_fade.w--;
			else if(spiLedControl.wyled_fade.w<50&&different_value>4)
				spiLedControl.wyled_fade.w-=4;
			else if(different_value>5)
				spiLedControl.wyled_fade.w-=5;
			else
				spiLedControl.wyled_fade.w--;
#endif
		}


#if defined(EN_SPI_COLOR_AND_WHITE_ONE_BY_ONE)
		if (spiLedControl.wyled_fade.br !=fade_bright_destiny)
		 spiLedControl.wyled_fade.br=fade_bright_destiny;
#else

	#if defined(BRIGHTNESS_FADE_MORE_SMOOTH)
		if(spiled_bright_fadeflag)
		{
			if(spiLedControl.wyled_fade.br<fade_bright_destiny)
			{
				spiLedControl.wyled_fade.br++;
			}
			else if(spiLedControl.wyled_fade.br>fade_bright_destiny)
				spiLedControl.wyled_fade.br--;

			if(spiLedControl.wyled_fade.br==fade_bright_destiny)
				spiled_bright_fadeflag=0;
		}
		else
		//{
		//	spiLedControl.wyled_fade.br =fade_bright_destiny;
		//}
	#endif
	#if 1
		{
				//			spiLedControl.wyled_fade.br =fade_bright_destiny;
			if (spiLedControl.wyled_fade.br < fade_bright_destiny)
			{
				different_value=fade_bright_destiny-spiLedControl.wyled_fade.br;

				if(spiLedControl.wyled_fade.br<10)
					spiLedControl.wyled_fade.br++;
				else if(spiLedControl.wyled_fade.br<50&&different_value>4)
					spiLedControl.wyled_fade.br+=4;
				else if(spiLedControl.wyled_fade.br<250&&different_value>5)
					spiLedControl.wyled_fade.br+=5;
				else
					spiLedControl.wyled_fade.br++;
			}
			else if (spiLedControl.wyled_fade.br> fade_bright_destiny)
			{

				different_value=spiLedControl.wyled_fade.br-fade_bright_destiny;

				if(spiLedControl.wyled_fade.br<10)
					spiLedControl.wyled_fade.br--;
				else if(spiLedControl.wyled_fade.br<50&&different_value>4)
					spiLedControl.wyled_fade.br-=4;
				else if(different_value>5)
					spiLedControl.wyled_fade.br-=5;
				else
					spiLedControl.wyled_fade.br--;
			}
		}
	#endif
#endif

		if (!spiLedControl.enable)
		{
			memset(&spiLedControl.wyled_fade, 0, sizeof(WYLED_PARA));
		}
		break;

	}while(0);


	//if((w != spiLedControl.wyled_fade.w)||( y!= spiLedControl.wyled_fade.y)||br !=fade_bright_destiny)
	if((w != spiLedControl.wyled_fade.w)||( y!= spiLedControl.wyled_fade.y)||br !=spiLedControl.wyled_fade.br)
	{
		if (w != spiLedControl.wyled_fade.w)
		{
			w = spiLedControl.wyled_fade.w;
		}

		if (y != spiLedControl.wyled_fade.y)
		{
			y = spiLedControl.wyled_fade.y;
		}

		if (br != spiLedControl.wyled_fade.br)
		{
			br = spiLedControl.wyled_fade.br;
		}

#if defined(ENABLE_WY_PWM_WHEN_SPISYS)
	#if 0
		{
			u8 tw=spiLedControl.wyled_fade.w*spiLedControl.wyled_fade.br/255;
			u8 ty=spiLedControl.wyled_fade.y*spiLedControl.wyled_fade.br/255;

			printf("tw=%d,ty=%d,br=%d,w=%d,y=%d\n",tw,ty,spiLedControl.wyled_fade.br,spiLedControl.wyled_fade.w,spiLedControl.wyled_fade.y);
		}
	#endif
		sled_w_pwm(spiLedControl.wyled_fade.w*spiLedControl.wyled_fade.br/255);
		sled_y_pwm(spiLedControl.wyled_fade.y*spiLedControl.wyled_fade.br/255);

#elif defined(EN_SPI_COLOR_AND_WHITE_ONE_BY_ONE)
		//if (br != fade_bright_destiny)
		//{
		//	br = fade_bright_destiny;
		//}
		spiled_wy_data[0]=(spiLedControl.wyled_fade.w*br/255);
		spiled_wy_data[1]=(spiLedControl.wyled_fade.y*br/255);
		spileds_data_send(0);
#endif
	}


}
void power_on_dir_power()
{
  spiLedControl.wyled_fade.br=spiLedControl.led_bright;
spiLedControl.wyled_fade.w=spiLedControl.led_w_buf;
spiLedControl.wyled_fade.y=spiLedControl.led_y_buf;
			//	sled_w_pwm(spiLedControl.wyled_fade.w*spiLedControl.wyled_fade.br/255);
				//sled_y_pwm(spiLedControl.wyled_fade.y*spiLedControl.wyled_fade.br/255);

}

static void pwmled_temp_view_loop()
{
	static u8 tm_2ms_count=0;

	if(spi_dma_is_ok==0)
		return;

	if(tm_2ms_count<pwm_fadetime_interval)
	{
		tm_2ms_count++;
		return;
	}
	else
	{
		tm_2ms_count=0;
	}


	switch(spiLedControl.pwm_temp_mode)
	{
		case TEMP_COLDWHITE:
			spiLedControl.led_y_buf=0;
			spiLedControl.led_w_buf=255;
			break;

		case TEMP_NATURALLIGHT:
			spiLedControl.led_y_buf=100;
			spiLedControl.led_w_buf=180;
			break;

		case TEMP_SUNSHINE:
			spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
			spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;
			break;

		case TEMP_SUNSET:
			spiLedControl.led_y_buf=200;
			spiLedControl.led_w_buf=75;
			break;

		case TEMP_CANDLELIGHT:
			spiLedControl.led_y_buf=255;
			spiLedControl.led_w_buf=0;
			break;

		case TEMP_USER:
			break;
	}


	pwmled_temp_set();
}

static void pwmled_temp_mode_set(spiled_pwm_tempmode mode)
{
	if(spiLedControl.init_flag==0)
		return;

	spiLedControl.enable = 1;
	spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
	spiLedControl.pwm_temp_mode = mode;
}
static void pwmled_coolwarm_set(u8 *data)
{
u16 w,y,temp;
	if(spiLedControl.init_flag==0)
		return;

	spiLedControl.enable = 1;
	spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
	spiLedControl.pwm_temp_mode = TEMP_USER;

	spiLedControl.led_y_buf = data[0];
	spiLedControl.led_w_buf = 255-data[0];
#ifdef BRIGHT_UP_TO_MAX_POWER

	   y= data[0]*(WY_BOTH_LIGHTNESS*2)/255;
	   w = WY_BOTH_LIGHTNESS*2-y;
	   if((w+y)>(WY_BOTH_LIGHTNESS*2))
	   	{
                   if(w>255)
                   	{
                   	 y=y-y*(w-255)/w;
                   	  w=255;
                   	}
		else     if(y>255)
			 {
			      w=w-w*(y-255)/y;
			     y=255;
			 }

	   	}
	   spiLedControl.led_y_buf =y;
	   spiLedControl.led_w_buf =w;
#endif
}
static void pwmled_coolwarm_bright_set(u8 *data)
{
	if(spiLedControl.init_flag==0)
		return;

	spiLedControl.enable = 1;
	spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
	spiLedControl.pwm_temp_mode = TEMP_USER;

	if(spiLedControl.led_w_buf==0&&spiLedControl.led_y_buf==0)
	{
		spiLedControl.led_w_buf=128;
		spiLedControl.led_y_buf=128;
	}
    if(spiLedControl.led_bright==0)
	{
	  spiLedControl.led_bright=255;
	  spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
	}
#ifdef APP_MIN_BRIGHT
	if(data[0]<APP_MIN_BRIGHT)
		spiLedControl.led_bright=APP_MIN_BRIGHT;
	else
#endif
		spiLedControl.led_bright=data[0];
}



void spiled_poweron_switch_color(void)
{
	printf("poweronmode_switchflag=%d \n",spiLedControl.poweronmode_switchflag);



	if(spiLedControl.poweronmode_switchflag)//  led_power_flag 不為0
	{


		if((spiLedControl.cur_page == PWMLED_TEMPERATURE_PAGE)&&(spiLedControl.led_w_buf==255)&&(spiLedControl.led_y_buf==0))
		{
			spiLedControl.led_y_buf=255;
			spiLedControl.led_w_buf=0;

			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];

		}
		else if((spiLedControl.cur_page == PWMLED_TEMPERATURE_PAGE)&&(spiLedControl.led_w_buf==0)&&(spiLedControl.led_y_buf==255))
		{

			spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
			spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.cur_page =PWMLED_TEMPERATURE_PAGE;
			 #ifdef MAX_LED_POWER
			spiLedControl.led_bright=MAX_LED_POWER;
			 #else
			spiLedControl.led_bright=255;
			 #endif

		}
		else if((spiLedControl.cur_page == PWMLED_TEMPERATURE_PAGE)&&(spiLedControl.led_w_buf==WY_BOTH_LIGHTNESS)&&(spiLedControl.led_y_buf==WY_BOTH_LIGHTNESS)&&spiLedControl.ledbrigt_userindex==MAX_SPILED_USERBRIGHT)
		{
	#ifdef DISABLE_LITTLE_LIGHT
	                spiLedControl.cur_page =SPILED_FADEMODE_PAGE;
			spiLedControl.fade_mode =SPILEDS_RAINBOW_FADE ;
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];

	#else
			spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
			spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;

			spiLedControl.led_bright=LITTLE_LIGHT_BRIGHT;

	              spiLedControl.cur_page =PWMLED_TEMPERATURE_PAGE;
	              spiLedControl.ledbrigt_userindex=MIN_SPILED_USERBRIGHT;

	#endif

		}

#if defined(BYLE_SPILED_AND_WY_69D_MBS_01)
	else if((spiLedControl.cur_page == PWMLED_TEMPERATURE_PAGE)&&(spiLedControl.led_w_buf==WY_BOTH_LIGHTNESS&&spiLedControl.led_y_buf==WY_BOTH_LIGHTNESS&&spiLedControl.ledbrigt_userindex==MIN_SPILED_USERBRIGHT))
		{
			spiLedControl.cur_page =SPILED_FADEMODE_PAGE;
			spiLedControl.fade_mode =SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE ;
			spiled_usermode_index=nearest_splled_usermode_table(spiLedControl.fade_mode);

			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
		}
#else

		else if((spiLedControl.cur_page == PWMLED_TEMPERATURE_PAGE)&&(spiLedControl.led_w_buf==WY_BOTH_LIGHTNESS&&spiLedControl.led_y_buf==WY_BOTH_LIGHTNESS&&spiLedControl.ledbrigt_userindex==MIN_SPILED_USERBRIGHT))

		{
			spiLedControl.cur_page =SPILED_FADEMODE_PAGE;
			spiLedControl.fade_mode =SPILEDS_RAINBOW_FADE ;

			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
		}
		else if((spiLedControl.cur_page == SPILED_FADEMODE_PAGE)&&(spiLedControl.fade_mode==SPILEDS_RAINBOW_FADE))
		{
			spiLedControl.cur_page =SPILED_FADEMODE_PAGE;
			spiLedControl.fade_mode =SPILEDS_RAINBOW_DOUBLE_WAY_FADE;

			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
		}
#endif
		else
		{
			spiLedControl.led_y_buf=0;
			spiLedControl.led_w_buf=255;
			spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
			spiLedControl.pwm_temp_mode= TEMP_USER;

			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
		}

	}
	else
	{

        #ifdef DISABLE_SAVE_RGB_COLOR
		if(spiLedControl.led_g_buf||spiLedControl.led_b_buf||spiLedControl.led_r_buf)
			{
		   spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
			spiLedControl.pwm_temp_mode= TEMP_USER;

                   #ifdef POWER_ON_RGB_TO_W
        		spiLedControl.led_w_buf=255;
        		spiLedControl.led_y_buf=0;
			#else
        		spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;
        		spiLedControl.led_y_buf=WY_BOTH_LIGHTNESS;
			#endif
                    spiLedControl.led_g_buf=0;
           		spiLedControl.led_b_buf=0;
           		spiLedControl.led_r_buf=0;
			 #ifdef MAX_LED_POWER
			spiLedControl.led_bright=MAX_LED_POWER;
			 #else
			 spiLedControl.led_bright=MAX_BRIGHT;
			 #endif
			spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
			}
              #if ENABLE_YELLOW==0
              if(spiLedControl.led_w_buf==0)
        		spiLedControl.led_w_buf=WY_BOTH_LIGHTNESS;
		#endif

	     #endif




		spiLedControl.poweronmode_switchflag=1;
	}


	if(spiLedControl.cur_page!=SPILED_FADEMODE_PAGE)
	{
		clear_speed_rhythm_flag();
		spiLedControl.num_rhythm_onoff=0;
		spiLedControl.freq_rhythm_onoff=0;
	}

	spiled_powercnt=REMEMBER_MUSICLED_POWERON_STATUS_TIME;
}



void spiled_early_init_clear(void)
{
	 u8 spi_led_scan_buff1[1*3*8];

	gpio_set_die(IO_PORTC_03, 1);
	gpio_set_direction(IO_PORTC_03, 1);
	gpio_set_pull_down(IO_PORTC_03, 0);
	gpio_set_pull_up(IO_PORTC_03, 0);

   	 spi_driver_init(&my_led);
	memset(spi_led_scan_buff1,0x0,sizeof(spi_led_scan_buff1));

	user_led_spi_send_rgbbuf_isr(spi_led_scan_buff1,sizeof(spi_led_scan_buff1));
	//spileds_clear();
}
//#define  BYLE_TEST_ON


void spileds_init(void)
{
    s16 i;

 #ifdef  EN_DET_SPI_LED
  auto_check_WYRGBIO();
 #endif

	spi_driver_init(&my_led);
	spiled_read_info(); // read vm
	os_time_dly(10);
	spileds_clear();
	os_time_dly(10);
       spiLedparameter_int();

#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
	read_spiled_custom_modeinfo();
	default_ledmode_init_process();
#endif
	printf("spiLedControl.data_check33333333333333=%x \n",spiLedControl.data_check);

	if(spiLedControl.data_check!=0x55)
	{
		spiLedControl.led_sounds_sensitivity=255;
		spiLedControl.fade_pause_flag=0;
		spiLedControl.led_bright = MAX_BRIGHT;
		spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;

		spiLedControl.led_reflash_speed = SPI_FADEMODE_SPEED_DEFAULT;//20;

#if defined(ENABLE_WY_PWM_WHEN_SPISYS)||defined(EN_SPI_COLOR_AND_WHITE_ONE_BY_ONE)
		spiLedControl.cur_page = PWMLED_TEMPERATURE_PAGE;
		spiLedControl.pwm_temp_mode= TEMP_COLDWHITE;
		spiLedControl.led_w_buf=255;
		spiLedControl.led_bright = MAX_BRIGHT;
		spiLedControl.poweronmode_switchflag=0;
#else
		spiLedControl.cur_page = SPILED_FADEMODE_PAGE;
		spiLedControl.fademode_auto_switch=1;
		spiLedControl.fade_mode=SPILEDS_RAINBOW_FADE;
#endif
         //   spiLedControl.led_number=LED_NUMBER2_SEL;


#ifdef BYLE_TEST_ON
		printf("BYLE_TEST_ON5555555555555555555555555 \n");
		return ;
#endif

#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)
		spiLedControl.fademode_auto_switch=11;
		spiLedControl.autoswitch_num=0;
		spiLedControl.user_rhythm_type =0;
	        memcpy(&custom_spiledmode_info,&default_spiledmode_table[1],sizeof(CUSTOM_LEDMODE_INFO));
		spiled_customer_fademode_set(&custom_spiledmode_info);
		printf("first poweron clear and reset info \n");

		clear_customspileds_sequence();
		save_spiled_custom_modeinfo();
#endif
#if  defined(SPI_LED_ARRANGE_MODE)&&(SPI_LED_ARRANGE_MODE==SPI_LED_LINE_UP||SPI_LED_ARRANGE_MODE==SPI_LED_LINE_DOWM)
		spiLedControl.speed_rhythm_onoff=0;
		spiLedControl.num_rhythm_onoff=1;
		spiLedControl.freq_rhythm_onoff=0;
		spiLedControl.autoswitch_num=2;
		spiLedControl.cur_page = SPILED_FADEMODE_PAGE;
		spiLedControl.fademode_auto_switch=3;
		spiLedControl.fade_mode=SPILEDS_RAINBOW_DOUBLE_WAY_FADE;

#endif
		spiLedControl.data_check=0x55;

		spiled_save_info();

	}


	spiLedControl.init_flag=1;
	spiLedControl.tm_2ms_cnt=0;
	spiLedControl.halfs_cnt=0;

	if(spiLedControl.led_bright==0)
	{
		spiLedControl.led_bright = MAX_BRIGHT;
		spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
	}


#if defined(RGB_SPI_FUNCTION_MUTEX)
	spiLedControl.enable = 0;
#else
	spiLedControl.enable = 1;

	#if defined(ENABLE_WY_PWM_WHEN_SPISYS)
	spiled_poweron_switch_color();
	#endif


#endif




#ifdef USER_SOUNDS_SENSITIVITY
spiLedControl.led_sounds_sensitivity=USER_SOUNDS_SENSITIVITY;
#endif
#ifndef ENABLE_WY_PWM_WHEN_SPISYS

#if defined(TEST_SPILED_SPECIFY_MODE)
	spiLedControl.cur_page = SPILED_FADEMODE_PAGE;
	spiLedControl.fademode_auto_switch=0;
	spiLedControl.fade_mode=SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE_OPEN_SENSOR;
	spiLedControl.led_reflash_speed = 80;//20;
#elif defined(MUSIC_LED_POWER_ON_MODE)
	spiLedControl.cur_page = SPILED_FADEMODE_PAGE;
	spiLedControl.fade_mode=MUSIC_LED_POWER_ON_MODE;
	spiLedControl.fademode_auto_switch=0;
	spiLedControl.led_reflash_speed = 80;//20;
#elif defined(LAST_USERMODE_AUTOSWITCH_ONLY_USER_TABLE)
	spiled_usermode_index = MAX_USERMODE_NUM;
	spiLedControl.fademode_auto_switch=3;
	spiLedControl.autoswitch_num=1;
	spiLedControl.halfs_cnt=0;
        spiLedControl.fade_mode=spiled_usermode_table[spiLedControl.autoswitch_num];
	  spiled_fademode_set(spiLedControl.fade_mode);

#elif defined(DEFUALT_TX_SENSOR_AFTER_POWERON)||defined(LAST_USERMODE_ENABLE_AUTOSWITCH)
	spiled_usermode_index = MAX_USERMODE_NUM;
	spiLedControl.fademode_auto_switch=3;
	spiLedControl.autoswitch_num=1;
	spiLedControl.halfs_cnt=0;
	spiled_fademode_set2(sensormode_config_table[spiLedControl.autoswitch_num].specify_fademode,&(sensormode_config_table[spiLedControl.autoswitch_num]));

#elif defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)

/*	spiLedControl.fademode_auto_switch=0;
	spiLedControl.autoswitch_num=0;
	spiLedControl.halfs_cnt=0;
 	spiLedControl.user_rhythm_type =3;
        memcpy(&custom_spiledmode_info,&default_spiledmode_table[1],sizeof(CUSTOM_LEDMODE_INFO));
	spiled_customer_fademode_set(&custom_spiledmode_info);
*/
spiled_fademode_set(SPILEDS_RAINBOW_DOUBLE_WAY_FADE);
spiLedControl.user_rhythm_type=NUMBER_RHYTHM_UP;
spiLedControl.fademode_auto_switch=0;

#endif
#endif

#ifdef  DISABLE_SENOR_MODE
spiLedControl.speed_rhythm_onoff=0;
spiLedControl.num_rhythm_onoff=0;
spiLedControl.freq_rhythm_onoff=0;

#endif

	//spiLedControl.flowing_direction=CENTER_OPEN_DIRECTION;//NORMAL_DIRECTION; //CENTER_OPEN_DIRECTION;//CENTER_CLOSE_DIRECTION;

	spiled_save_info();
if(spiLedControl.cur_page == PWMLED_TEMPERATURE_PAGE)
{
	 if(spiLedControl.led_bright<=LITTLE_LIGHT_BRIGHT||(spiLedControl.led_w_buf<=LITTLE_LIGHT_BRIGHT&&spiLedControl.led_y_buf<=LITTLE_LIGHT_BRIGHT))
	 {
	spiLedControl.pwm_temp_mode= TEMP_USER;
	 spiLedControl.cur_page =SPILED_INIT_PAGE;
	 spiLedControl.fademode_auto_switch=0;

	 }
 }
printf("tw=%d,ty=%d,br=%d,fadw=%d,y=%d\n",spiLedControl.led_y_buf,spiLedControl.led_w_buf,spiLedControl.wyled_fade.br,spiLedControl.wyled_fade.w,spiLedControl.wyled_fade.y);



    	sys_hi_timer_add(NULL, spiLedLoop, 1); // 2   ms
    //sys_timer_add(NULL, spiLedLoop, 1); // 2   ms

	printf("spiLedControl.led_reflash_speed=%d\n",spiLedControl.led_reflash_speed);
	printf("spiLedControl.cur_page=%d\n",spiLedControl.cur_page);
	printf("spiLedControl.fade_mode=%d\n",spiLedControl.fade_mode);
	//printf("spiLedControl.temp_mode=%d\n",spiLedControl.temp_mode);
	printf("spiLedControl.led_bright=%d\n",spiLedControl.led_bright);
	printf("spiLedControl.pwm_temp_mode=%d\n",spiLedControl.pwm_temp_mode);

}

#if 0

LOOP_DETECT_REGISTER(SpiLed_Loop) = {
    .time = 1,
    .fun  = spiLedLoop,
};
#endif

u8 get_spi_user_display_mode(void)
{

if(user_display_mode>=(MAX_USERMODE_NUM+2))
	return 13 ;
	return user_display_mode ;

}


u8 get_spi_musicled_fade_mode(void)
{
    if(user_display_mode>0&&user_display_mode<=(MAX_USERMODE_NUM+2))
	return user_display_mode-1 ;
	return user_display_mode ;

}
void user_spi_mus_led_mode_set(u8 index, u8 mode)
{
  u8 data[3];


	if (index == SET_UP)
	{
		user_display_mode ++;
		if (user_display_mode>(MAX_USERMODE_NUM+1))
		{
			user_display_mode = 0;
		}
         	printf("user_display_mode++%d\n",user_display_mode);


	}
	else if (index == SET_DOWN)
    	{
		if(user_display_mode>0)
			user_display_mode --;
		else
               user_display_mode=MAX_USERMODE_NUM+1;
		printf("user_display_mode---%d\n",user_display_mode);
	}
	else
	{
		user_display_mode = mode;
	}



          if(user_display_mode==0)
          	{
                spiled_onoff_set(0);

          	}
       else
          	{

				  spiLedControl.enable=1;

                  #ifdef LAST_USERMODE_ENABLE_AUTOSWITCH
                   if(user_display_mode ==MAX_USERMODE_NUM+1)
                  	 {
                  	 spiLedControl.fademode_auto_switch=3;
                  	 spiLedControl.autoswitch_num=1;
                  	 spiLedControl.halfs_cnt=0;
			 spiLedControl.num_rhythm_onoff=1;
                  	spiled_fademode_set2(sensormode_config_table[spiLedControl.autoswitch_num].specify_fademode,&(sensormode_config_table[spiLedControl.autoswitch_num]));
					spi_led_set_flash(6);
                  }
		else
                  #endif
                  	{

                	  if(get_whether_speedrhythm())
                		  {
                		  clear_speed_rhythm_flag();
                		 }
                	         spiLedControl.fade_mode=spiled_usermode_table[user_display_mode];

                		 if(spiLedControl.cur_page!=SPILED_FADEMODE_PAGE) // change speed when first time switch to fade mode
                		 {
                			 spiLedControl.ledbrigt_userindex=MAX_SPILED_USERBRIGHT;
                			 spiLedControl.led_bright=spiled_userbright_table[spiLedControl.ledbrigt_userindex];
                		 }

						 spiLedControl.num_rhythm_onoff=0;
                		 spiled_fademode_set(spiLedControl.fade_mode);
                		 clear_fademode_autoswitch();
                		 fademode_speed_filter();
                  	}

	        printf("user set-fade_mode=%d \n",user_display_mode,spiLedControl.fade_mode);


	  }
                       	#if TCFG_UI_ENABLE
//                              	ui_set_tmp_menu(MENU_LED_MODE, 2000, user_display_mode, NULL);
                              	#endif //TCFG_UI_ENABLE




}
 void spi_led_sync_color(u8 *data)
{
      spiLedControl.led_r_buf= data[0];
	 spiLedControl.led_g_buf= data[1];
	 spiLedControl.led_b_buf= data[2];
}

 void spi_led_rx_sync_info(u8 *data)
{
  u8 len=0;

   spiLedControl.led_r_buf= data[len++];
   spiLedControl.led_g_buf=data[len++];
   spiLedControl.led_b_buf= data[len++] ;
   spiLedControl.led_w_buf=data[len++];
   spiLedControl.led_y_buf= data[len++] ;
   spiLedControl.led_bright=data[len++] ;
  spiLedControl.fade_mode=data[len++] ;
  spiLedControl.cur_page= data[len++] ;
  spiLedControl.user_rhythm_type= data[len++] ;
  spiLedControl.speed_rhythm_onoff=data[len++] ;
   spiLedControl.num_rhythm_onoff= data[len++] ;
   spiLedControl.freq_rhythm_onoff= data[len++] ;
  spiLedControl.flowing_reverse_on= data[len++] ;
  spiLedControl.led_reflash_speed=   data[len++] ;
  spiLedControl.fademode_auto_switch= data[len++] ;
  spiLedControl.enable=data[len++] ;
  spiLedControl.fade_pause_flag=data[len++] ;
  user_display_sensitivity =data[len++];
 // printf("rxfade_mode= %d\n",spiLedControl.fade_mode);

 // log_info_hexdump(data, len);
}
 void spi_led_tx_sync_info(void)
{
  u8 data[25];
  static u8 last_data[25];
  u8 len=0;
   data[len++] = spiLedControl.led_r_buf;
   data[len++]= spiLedControl.led_g_buf;
   data[len++] = spiLedControl.led_b_buf;
   data[len++] = spiLedControl.led_w_buf;
   data[len++] = spiLedControl.led_y_buf;
  data[len++] = spiLedControl.led_bright;
  data[len++] = spiLedControl.fade_mode;
   data[len++] = spiLedControl.cur_page;
  data[len++] = spiLedControl.user_rhythm_type;
  data[len++] = spiLedControl.speed_rhythm_onoff;
  data[len++] = spiLedControl.num_rhythm_onoff;
  data[len++] = spiLedControl.freq_rhythm_onoff;
  data[len++] = spiLedControl.flowing_reverse_on;
  data[len++] =spiLedControl.led_reflash_speed;
  data[len++] =spiLedControl.fademode_auto_switch;
  data[len++] =spiLedControl.enable;
  data[len++] =spiLedControl.fade_pause_flag;
  data[len++] =user_display_sensitivity;
              if (memcmp(data, last_data, len) != 0)
 	      {
 	      	//printf("led_tx_sync_info= %d\n",len);

		//	printf("tx fade_mode= %d\n",spiLedControl.fade_mode);

			//log_info_hexdump(data, len);
	         memcpy(last_data, data, len);
               #if TCFG_USER_TWS_ENABLE
              if(get_bt_tws_connect_status()&&gVar.tws_role == TWS_MASTER)
                user_bt_tws_sync(SYNC_LED_INFO,data, len);
               #endif

          	}


}


u8  get_spi_musicled_bright(void)
{
	return spiLedControl.ledbrigt_userindex ;
}

void user_spi_mus_led_bright_set(u8 index, u8 bright)
{
  u8 data[3];

	if (index == SET_UP)
	{

		    app_task_put_key_msg(MSG_LED_BRIGHT_UP, 0);

	}
	else if (index == SET_DOWN)
    {

		    app_task_put_key_msg(MSG_LED_BRIGHT_DOWM, 0);


	}
	else
	{
		spiLedControl.ledbrigt_userindex= bright;
	if(spiLedControl.ledbrigt_userindex>MIN_SPILED_USERBRIGHT)
             	spiLedControl.ledbrigt_userindex--;
		else
			spiLedControl.ledbrigt_userindex = MAX_SPILED_USERBRIGHT;
			    app_task_put_key_msg(MSG_LED_BRIGHT_UP, 0);

	}


	spiLedControl.enable=1;

         #if TCFG_USER_TWS_ENABLE
       data[0] = spiLedControl.ledbrigt_userindex;
         data[1] = 1; // display
        user_bt_tws_sync(SYNC_LED_BRIGHT,data, 2);
      #endif
	  		spiLedControl.cur_page = SPILED_MAIN_PAGE;
 	      	printf("user_display_mode1111111111= %d  %d\n",user_display_mode,spiled_usermode_index);
	#if TCFG_UI_ENABLE
//             ui_set_tmp_menu(MENU_LED_BRIGHT, 2000, get_spi_musicled_bright(), NULL);
         #endif

}

#ifdef BYLE_kws_music_led
#define USER_IO_ACTION
#ifndef SET_TIME_OUT
#define SET_TIME_OUT 15
#endif

static u16 light_timer=0;
u8 wakup_flag=0;
static u8 last_cmd=0;
static u16 user_io_setlight_timer=0;
static u16 user_io_sleep_timer=0;
static u8 back_LED_disp_mode=0;
static u16 user_io_set_timer_out_flag=SET_TIME_OUT;
static u8 power_on_set_timer_out_flag=SET_TIME_OUT;


static u16 repeat_cmd_timer=0;


void user_gpio_set_time_out(void)
{
	user_io_set_timer_out_flag=0;
	user_io_setlight_timer=0;
	power_on_set_timer_out_flag=0;
	  if(light_timer)
	 sys_hi_timer_del(light_timer);
	light_timer=0;
	if(repeat_cmd_timer)
	   sys_hi_timer_del(repeat_cmd_timer);
	repeat_cmd_timer=0;
	last_cmd=0;
         #ifdef ASR_FLASH_LED
           asr_led_flash_finish();
         #endif

printf("user_gpio_set_time_out=%d\n",user_io_set_timer_out_flag);

}
void light_timer_time_out(void)
{
	light_timer=0;
printf("light_timer_time_out=%d\n",light_timer);

}

void timer_reset(u8 sec)
{
 user_io_set_timer_out_flag=sec;
 if(user_io_setlight_timer)
sys_hi_timer_del(user_io_setlight_timer);
 if(sec)
 	{

user_io_setlight_timer=sys_hi_timeout_add(NULL, user_gpio_set_time_out, 1000*sec);
 	}
printf("timer_reset=%d\n",user_io_set_timer_out_flag);

}

void spiLed_send_key_msg(uint8_t cmd_index)
{


                 if(spi_rgb_msg_table[cmd_index]!=KEY_NULL)
                 {

				 app_task_put_key_msg(spi_rgb_msg_table[cmd_index],0);
			//	 spiLedMsgProccess(spi_rgb_msg_table[cmd_index]);
                 timer_reset(BYLE_ASR_TIMEOUT);
                 }

}




int spi_led_handle_action( uint8_t cmd_index)
	{

	u16 msg=KEY_NULL;
	static u8 last_color=0;
	u8 timer_reset_en=0;
		printf("lite_music_led=%d \n",cmd_index);

#if(KWS_CMD_MODE==ENGINE_KWS_MODE_CMD)

#ifdef MUSIC_MODE_NEED_REPEAT_CMD
	if(is_music_mode()&&user_io_set_timer_out_flag==0&&light_timer==0)
	{

		 if(repeat_cmd_timer)
		 	{

			user_io_set_timer_out_flag=1;
		       sys_hi_timer_del(repeat_cmd_timer);
		 	}
		repeat_cmd_timer=sys_hi_timeout_add(NULL, user_gpio_set_time_out, 1000*3);
		printf("last_cmd=%d cmd_index=%d \n",last_cmd,cmd_index);

		if(last_cmd!=cmd_index)
			{

			last_cmd=cmd_index;
			 return KEY_NULL ;
			}
	}
#endif
#endif


	switch(cmd_index)
		{
		       case   eCMD_wakeup_uni:

                            #if(KWS_CMD_MODE==ENGINE_KWS_MODE_WAKEUP)


				 if(is_spi_led_on_off())
							{
				     #ifdef ASR_FLASH_LED
				    asr_led_flash_start();
				        #endif

                                   #ifdef WAKE_UP_LED_FLASH
				  spi_led_set_flash(2);
				 #else
				      spi_led_set_fade(2,50);//	 led_set_flash(2);
                                #endif
						  if(light_timer)
							  sys_hi_timer_del(light_timer);
						  light_timer=0;
						  wakup_flag=1;
						//  light_timer=sys_hi_timeout_add(NULL, light_timer_time_out, 1000*5);
							}
				 else
				 	{
                               #ifdef ASR_FLASH_LED
				asr_led_flash_start();
				#endif

                                #ifdef WAKE_UP_LED_FLASH
				spi_led_set_flash(3);
				#else
				spi_led_set_fade(2,30);//led_set_flash(3);
				#endif
				 timer_reset(BYLE_ASR_TIMEOUT);
				 	}
                               #ifdef BEEP_IO
					deep_timer_start(1);
				#endif

                              #endif


				 break;
                            #ifdef USER_open0
				case  USER_open0:
			    #endif
                               #ifdef USER_open2
                               case  USER_open2:
                               #endif
                               #ifdef USER_open3
                               case  USER_open3:
                               #endif
                               #ifdef USER_open4
                               case  USER_open4:
                               #endif

                               #ifdef USER_open5
                               case  USER_open5:
                               #endif


				 case	eCMD_default_open:
						printf("open light	\n");
			     if(is_spi_led_on_off()==0&&light_timer==0)
				 {
					 printf("eCMD_default_open \n");


                                 spiLed_send_key_msg(cmd_index);
				   }

				  break;
       #if(KWS_CMD_MODE==ENGINE_KWS_MODE_CMD)
                #ifndef  DIASBLE_eCMD_setlight
				  case eCMD_sleep30s:
				  case eCMD_sleep10min:
				  case  eCMD_sleep30min:
				  case eCMD_cancelsleepoff:
					  printf("eCMD_TIMER =%d   is_spi_led_on_off()%d\n",light_timer,is_spi_led_on_off());
				  if((light_timer||wakup_flag)&&is_spi_led_on_off())
					 {

					spiLed_send_key_msg(cmd_index);
					timer_reset(0);
					 if(light_timer)
					  sys_hi_timer_del(light_timer);
					 light_timer=0;
					       #ifdef BEEP_IO
					deep_timer_start(1);
						#endif
						wakup_flag=0;
					 }

				   break;
				 #ifdef USER_SET_LIGHT1
				    case  USER_SET_LIGHT1:
				  #endif
				   case  eCMD_setlight:
					   printf("eCMD_setlight   \n");
				 if(is_spi_led_on_off())
				 	{

				 spi_led_set_flash(2);
				  if(light_timer)
					  sys_hi_timer_del(light_timer);
				  light_timer=sys_hi_timeout_add(NULL, user_gpio_set_time_out, 5000);
				         #ifdef BEEP_IO
					deep_timer_start(1);
						#endif
				  printf("eCMD_setlight2=%d\n",light_timer);
				 	}

				  break;
				 #endif

                        #ifdef eCMD_setcolor
                          case        eCMD_setcolor:
				  printf("eCMD_setcolor   \n");
               			 if(is_spi_led_on_off())
               			{
				 spi_led_set_flash(2);
				timer_reset(BYLE_ASR_TIMEOUT);
               			}
				break;
                          #endif



                              #ifdef ADJ_BRIGHT_REPEAT_CMD
                              #ifdef USER_BRIGHT_UP1
                              case 	USER_BRIGHT_UP1:
                              #endif
                              #ifdef USER_BRIGHT_DOWM1
                              case 	USER_BRIGHT_DOWM1:
                              #endif
                              case	   eCMD_brightthelight:
                              case	   eCMD_dimthelight:
                              #endif

                              #ifdef CHANGE_COLOR_REPEAT_CMD
                              case eCMD_changecolor:
                              #ifdef USER_CHANGE_COLOR2
                              case USER_CHANGE_COLOR2:
                              #endif

                              #ifdef USER_CHANGE_COLOR3
                              case USER_CHANGE_COLOR3:
                              #endif
                              #ifdef USER_CHANGE_COLOR4
                              case USER_CHANGE_COLOR4:
                              #endif
                              #endif

                               if(user_io_set_timer_out_flag&&is_spi_led_on_off()&&light_timer==0)
                               {
                               printf("eCMD_setcolor %d  \n",cmd_index);
                               spiLed_send_key_msg(cmd_index);

                               }

                               else
                               {

                               timer_reset(3);

                               }

                               break;


				case   eCMD_yellow:
				case	  eCMD_white:
				#ifdef USER_WY_COLOR_REPEAT
				case	  eCMD_coolmode:
				case	  eCMD_warmmode:
				case	  eCMD_sunmode:
				#ifdef USER_SUNMODE1
				case	  USER_SUNMODE1:
                                #endif
                               #endif

                                  #if (defined(DISABLE_RGB_LED)&&defined(LED_Y_PORT))
						{
						     if(user_io_set_timer_out_flag&&is_spi_led_on_off()&&light_timer==0)
							{

							printf("eCMD_setcolor22 %d  \n",cmd_index);
							spiLed_send_key_msg(cmd_index);

							}
							 else
							{

							printf("timer_reset 33%d  \n",cmd_index);
							 timer_reset(3);

						        }
						break;
						}

                                   #endif

				case   eCMD_green:
                                case   eCMD_blue:
				 case   eCMD_red:
				case   eCMD_purple:
				case    eCMD_cyan:
			                  if(user_io_set_timer_out_flag&&is_spi_led_on_off()&&light_timer==0)
						{
						  printf("eCMD_setcolor %d	\n",cmd_index);
						 spiLed_send_key_msg(cmd_index);

						}

					else
						{

            					#ifndef DISABLE_RGB_LED
            					  timer_reset(3);
                                                     #endif

						}

						 break;
				#endif
				default:
					#ifdef MAX_LED_CMD_INDEX
				if(cmd_index>MAX_LED_CMD_INDEX)
					break;
				#endif
			    if(is_spi_led_on_off()&&light_timer==0)
              			{
					printf("eCMD_led5555 %d \n",cmd_index);
                                spiLed_send_key_msg(cmd_index);

              			}
			  break;


		}
	return KEY_NULL ;

}
#endif

#if KWS_CMD_AUTO_MATCH_ACTION_EN
int kws_auto_match_spi_led_action(int index,unsigned int key_word_hash_code)
{
	switch(index)
     		{
     	case   eCMD_wakeup_uni:

                #if(KWS_CMD_MODE==ENGINE_KWS_MODE_WAKEUP)
                	 if(is_spi_led_on_off())
                				 {
                		 #ifdef ASR_FLASH_LED
                			 asr_led_flash_start();
                		 #endif
                		#ifdef WAKE_UP_LED_FLASH
                			spi_led_set_flash(2);
                		#else
                			spi_led_set_fade(2,50);
                		#endif
                         }
                	  else
                		 {
                  #ifdef ASR_FLASH_LED
                	 asr_led_flash_start();
                 #endif

                 #ifdef WAKE_UP_LED_FLASH
                	 spi_led_set_flash(3);
                 #else
                	spi_led_set_fade(2,30);
                 #endif
                		 }
                   #ifdef BEEP_IO
                		 deep_timer_start(1);
                 #endif

                 #endif
     	  break;
     }


	switch(key_word_hash_code)
		{

		  case 3196940412U: //打开灯
		  case 2438769644U: //开灯
		  case 3447216717U: //打开灯光
		  case 3464944198U://打开电灯
		  case 3188949546U://回来了
		  user_send_key_msg(MSG_LED_ON);
		  break;
		  case 745154473U: //关闭灯
		  case 2506143744U: //关闭灯光
		  case 2389495330U: //关灯
		  case 2523871225U://关闭电灯
		  case 1492864401U://睡觉了
		  case 1730953942U://出去了
		  user_send_key_msg(MSG_LED_OFF);
		  break;
		  case 2810246524U:// 变颜色
		  case 778411985U: //改变颜色
		  case 349759545U://改颜色
		  user_send_key_msg(MSG_LED_COLOR_DISP_MODE_SEL_NO_WY);
		  break;
		  case 2397924347U: //变光changemode
		  case 691240471U: //改变灯光changemode1
		   user_send_key_msg(MSG_LED_VOICE_COLOR_TEMP);
		  break;
		  case 3149927727U: //音乐律动
		  case 3158896343U: //音乐模式
		  user_send_key_msg(MSG_LED_SENOR_MODE);
		  break;

		  case 2552483103U: ///*黄色
		  user_send_key_msg(MSG_LED_YELLOW);
		  break;
		  case 2496982470U: ///*绿色
		  user_send_key_msg(MSG_LED_GREEG);
		  break;
		  case 2487657887U: ///*蓝色
		  user_send_key_msg(MSG_LED_BLUE);
		  break;
		  case 2495195010U: ///*红色
		  user_send_key_msg(MSG_LED_REG);
		  break;
		  case 2489922003U: ///*紫色
		  user_send_key_msg(MSG_LED_PURPLE);
		  break;
		  case 2525194547U: ///*青色
		    user_send_key_msg(MSG_LED_cyan);
		  break;
		  case 2465523174U: ///*白色
		   user_send_key_msg(MSG_LED_WHITE);
		  break;
		  case 367697463U: //三十秒后关灯
		   user_send_key_msg(MSG_LED_SLEEP_30S_OFF);
		  break;
		  case 3237664537U: //十分钟后关灯
		   user_send_key_msg(MSG_LED_SLEEP_10MIN_OFF);
		  break;
		  case 2243289742U: //三十分钟后关灯
		   user_send_key_msg(MSG_LED_SLEEP_30MIN_OFF);
		  break;
		  case 3946143584U: //取消定时
		   user_send_key_msg(MSG_LED_WHITE);
		  break;

		  case 2165372067U: //白色光
		  case 3469798295U: //打开白光coolmode2
		  case 2465520126U: //白光coolmode
		  user_send_key_msg(MSG_LED_VOICE_COLOR_TEMP_WHITE);
		  break;
		  case 2923337418U: //黄色光
		  case 2552480055U: //黄光warmmode
		  case 3556758224U: //打开黄光warmmode2
		  user_send_key_msg(MSG_LED_VOICE_COLOR_TEMP_YELLOW);
		  break;
		  case 104258997U: //中性光sunmode1
		  case 3631241595U: //自然光
		  user_send_key_msg(MSG_LED_VOICE_COLOR_TEMP_SUN);
		  break;
		  case 175714954U: //亮一点brightthelight
		  case 1648810031U: //调亮一点
		  user_send_key_msg(MSG_LED_VOICE_BRIGHT_UP);
		  break;
		  case 1982669269U: //暗一点dimthelight
		  case 3455764346U: //调暗一点
		  user_send_key_msg(MSG_LED_VOICE_BRIGHT_DOWM);
		  break;

		  case 150556503U: //最大亮度
		  user_send_key_msg(MSG_LED_VOICE_MAX_BRIGHT);
		  break;
		  case 4059159475U: //最小亮度
		  user_send_key_msg(MSG_LED_VOICE_MIN_BRIGHT);
		  break;
		  case 3489330275U: //中等亮度
		  user_send_key_msg(MSG_LED_VOICE_MID_BRIGHT);
		  break;


		  case 4274869873U: //夜灯模式
		  case 683176124U: //小夜灯nightlight
	      user_send_key_msg(MSG_LED_USB_NIGHT_ON);
		  break;
		 default :
		 return index;
		}
	return -1;

}
#endif

#endif

