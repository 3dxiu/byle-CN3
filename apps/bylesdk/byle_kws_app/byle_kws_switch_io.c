#include "asm/includes.h"
#include "media/includes.h"
#include "system/includes.h"
#include "asm/audio_src.h"
#include "audio_enc.h"
#include "audio_dec.h"
#include "app_main.h"
#include "audio_config.h"
#include "byle_kws_tone_player.h"
#include "aec_user.h"
#include "app_config.h"
#include "system/includes.h"
#include "cpu.h"
#include "common/app_common.h"
#include "avctp_user.h"
#if  BYLE_KWS_SWITCH_EN
#include "byle_kws_app.h"
#include "byle_kws_switch_io.h"
#include "user_app.h"

static u16 user_io_setlight_timer=0;
static u16 user_io_sleep_timer=0;
static u8 back_LED_disp_mode=0;
static u16 user_io_set_timer_out_flag=SET_TIME_OUT;
static u8 power_on_set_timer_out_flag=SET_TIME_OUT;
 byle_switch_global_var_t  switch_global;
#ifndef SWITCH_CHANGE_COLOR_TIME 
#define SWITCH_CHANGE_COLOR_TIME 500
#endif
void user_gpio_name_time_out(void)
{
	user_io_set_timer_out_flag=0;
	user_io_setlight_timer=0;
	power_on_set_timer_out_flag=0;


printf("user_gpio_name_time_out=%d\n",user_io_set_timer_out_flag);

}


#ifdef BYLE_KWS_SWITCH_IO
#ifdef BYLE_KWS_SWITCH_IO1
#ifdef BYLE_KWS_SWITCH_IO2

#define BYLE_KWS_SWITCH_INT()  { gpio_set_die(BYLE_KWS_SWITCH_IO,0);  gpio_set_direction(BYLE_KWS_SWITCH_IO, 0);gpio_set_die(BYLE_KWS_SWITCH_IO1,0);  gpio_set_direction(BYLE_KWS_SWITCH_IO1, 0);gpio_set_die(BYLE_KWS_SWITCH_IO2,0);  gpio_set_direction(BYLE_KWS_SWITCH_IO2, 0);}
#define BYLE_KWS_SWITCH_ON()    {gpio_direction_output(BYLE_KWS_SWITCH_IO, 1);gpio_direction_output(BYLE_KWS_SWITCH_IO1, 1);gpio_direction_output(BYLE_KWS_SWITCH_IO2, 1);}
#define BYLE_KWS_SWITCH_OFF()  {gpio_direction_output(BYLE_KWS_SWITCH_IO, 0);gpio_direction_output(BYLE_KWS_SWITCH_IO1, 0);gpio_direction_output(BYLE_KWS_SWITCH_IO2, 0);}
#else
#define BYLE_KWS_SWITCH_INT()  { gpio_set_die(BYLE_KWS_SWITCH_IO,0);  gpio_set_direction(BYLE_KWS_SWITCH_IO, 0);gpio_set_die(BYLE_KWS_SWITCH_IO1,0);  gpio_set_direction(BYLE_KWS_SWITCH_IO1, 0);}
#define BYLE_KWS_SWITCH_ON()    {gpio_direction_output(BYLE_KWS_SWITCH_IO, 1);gpio_direction_output(BYLE_KWS_SWITCH_IO1, 1);}
#define BYLE_KWS_SWITCH_OFF()  {gpio_direction_output(BYLE_KWS_SWITCH_IO, 0);gpio_direction_output(BYLE_KWS_SWITCH_IO1, 0);}

#endif
#else
#define BYLE_KWS_SWITCH_INT()  { gpio_set_die(BYLE_KWS_SWITCH_IO,0);  gpio_set_direction(BYLE_KWS_SWITCH_IO, 0);}
#define BYLE_KWS_SWITCH_ON()    {gpio_direction_output(BYLE_KWS_SWITCH_IO, 1);}
#define BYLE_KWS_SWITCH_OFF()  {gpio_direction_output(BYLE_KWS_SWITCH_IO, 0);}

#endif
#else
#define BYLE_KWS_SWITCH_INT()
#define BYLE_KWS_SWITCH_ON()
#define BYLE_KWS_SWITCH_OFF()
#endif

#ifdef ASR_FLASH_LED
#define ASR_FLASH_LED_INT()  { gpio_set_die(ASR_FLASH_LED,0);  gpio_set_direction(ASR_FLASH_LED, 0);}
#define ASR_FLASH_LED_ON()    gpio_direction_output(ASR_FLASH_LED, 1)
#define ASR_FLASH_LED_OFF()  gpio_direction_output(ASR_FLASH_LED, 0)


static u16 asr_led_flash_timer=0;
static u16 asr_led_flash_cnt=0;


 void asr_led_flash_finish(void)
 {
	 printf("asr_led_flash_finish=%d\n",asr_led_flash_timer);

  if(asr_led_flash_timer)
 sys_hi_timer_del(asr_led_flash_timer);
 asr_led_flash_timer=0;
 ASR_FLASH_LED_ON();
 }

 void asr_led_flash_isr(void)
{
 static u8 led_flash=0;




 led_flash=~led_flash;
 if(led_flash)
 	{
 	ASR_FLASH_LED_ON();
 	}
else
	{
 	ASR_FLASH_LED_OFF();
 	}


    if(asr_led_flash_cnt)
       {
    		  if(--asr_led_flash_cnt==0)
    		   {
			asr_led_flash_finish();
    		   }

       }

}



void asr_led_flash(u8 flash_cnt, u32 timers)
{
	printf("asr_led_flash_start=%d\n",asr_led_flash_timer);
asr_led_flash_cnt=flash_cnt*2;
 if(asr_led_flash_timer)
sys_hi_timer_del(asr_led_flash_timer);
asr_led_flash_timer=sys_hi_timer_add(NULL, asr_led_flash_isr, timers);
}


void asr_led_flash_start(void)
{
	printf("asr_led_flash_start=%d\n",asr_led_flash_timer);

 if(asr_led_flash_timer)
sys_hi_timer_del(asr_led_flash_timer);
asr_led_flash_timer=sys_hi_timer_add(NULL, asr_led_flash_isr, 300);

}


#endif



int byle_switch_gpio_init(void)
{
#ifdef BYLE_KWS_SWITCH_IO

BYLE_KWS_SWITCH_INT();

#endif
#ifdef ASR_FLASH_LED
  ASR_FLASH_LED_INT() ;
  ASR_FLASH_LED_ON();
#endif



  printf( " %ssuccess", __func__);
  return 0;
}
int byle_switch_power_on(void)
{

#ifdef ASR_FLASH_LED
ASR_FLASH_LED_INT() ;
ASR_FLASH_LED_ON();

#endif

#ifdef BYLE_KWS_SWITCH

          #ifdef wczy001
          switch_global.on_off=0;
          wczy001_led_on_off();

          #else

           if(MyContrl.power_on_led==0x55)
           	{

          	BYLE_KWS_SWITCH_OFF();
          	switch_global.on_off=0;

           	}
           else
           	{
          	BYLE_KWS_SWITCH_ON();
          	 switch_global.on_off=1;
           	}
          #endif
#endif


 #ifdef KWS_CMD_MODE
#if(KWS_CMD_MODE==ENGINE_KWS_MODE_CMD)
 user_io_setlight_timer=sys_hi_timeout_add(NULL, user_gpio_name_time_out, 1000*SET_TIME_OUT);
#endif
#endif
switch_global.bright=255;


}

void byle_switch_sleep_time_out(void)
{
	switch_global.on_off=0;
	BYLE_KWS_SWITCH_OFF();
     #if  BYLE_APP_ENABLE
     	  rsp_byle_switch_status();
     #endif

}





void sleep_off_check(void)
{
	u8 cmd_rsp_buffer[50]={0};
	u8 offset=0, i;

 if(switch_global.sleep_cnt)
 	{
      switch_global.sleep_cnt--;
	  if(switch_global.sleep_cnt==0)
	  	{
	  byle_switch_sleep_time_out();
	  sys_hi_timer_del(user_io_sleep_timer);
	  	}

       // if(switch_global.sleep_cnt%2==0)
 	{
 		cmd_rsp_buffer[offset++] =(switch_global.sleep_cnt&0xff00)>>8;
		cmd_rsp_buffer[offset++] =(u8)switch_global.sleep_cnt;

		printf("switch_global.sleep_cnt=%d\n",switch_global.sleep_cnt);
		
#if  BYLE_APP_ENABLE
		  ResponseCommand(SLAVE_BYUNI_SWITCH_SLEEP_SET, cmd_rsp_buffer, offset);
              #endif
 	}
 }

}


void  byle_switch_sleep_off(u16 sleep_s)
{

if(user_io_sleep_timer)
sys_hi_timer_del(user_io_sleep_timer);
if(sleep_s)
{
 user_io_sleep_timer=sys_hi_timer_add(NULL, sleep_off_check, 1000);
}
 switch_global.sleep_cnt=sleep_s;

}


void is_byle_switch_onoff(void)
{

	 return switch_global.on_off;

}


void byle_switch_io_high(void)
{

	switch_global.on_off=1;
      #ifdef BYLE_KWS_SWITCH_IO
      BYLE_KWS_SWITCH_ON()  ;
      #endif
      #ifdef BEEP_IO
	deep_timer_start(1);
	 #endif

}

void byle_switch_io_low(void)
{
	switch_global.on_off=0;
      #ifdef BEEP_IO
      	deep_timer_start(1);
       #endif
       #ifdef BYLE_KWS_SWITCH_IO
       BYLE_KWS_SWITCH_OFF()  ;
       #endif
	   if(user_io_sleep_timer)
	   sys_hi_timer_del(user_io_sleep_timer);

}


void byle_switch_io_set(u8 onoff)
{
if(onoff)
	byle_switch_io_high();
else
	byle_switch_io_low();


}

u8 flash_cnt=0;
u16 cmd_flash_timer=0;

void cmd_ok_set_time_out(void)
{
if(switch_global.on_off)
{
BYLE_KWS_SWITCH_ON();
}
else

{
BYLE_KWS_SWITCH_OFF();
}


cmd_flash_timer=0;


}


void cmd_ok_set(void)
{
	if(cmd_flash_timer)
	sys_hi_timer_del(cmd_flash_timer);

cmd_flash_timer=sys_hi_timeout_add(NULL, cmd_ok_set_time_out, 500);
if(switch_global.on_off)
{
BYLE_KWS_SWITCH_OFF();
}
else
{
BYLE_KWS_SWITCH_ON();
}
#ifdef BEEP_IO
deep_timer_start(1);
 #endif


}





 void light_set_flash(u8 dir_on)
{

     if(switch_global.on_off)
     {
     if(dir_on)
              	{
              BYLE_KWS_SWITCH_OFF();
              	}
	 else
	 	{
		 BYLE_KWS_SWITCH_ON();
	 	}
     }
     else
     {

     if(dir_on)
     	{
              BYLE_KWS_SWITCH_ON();
     	}
    else
    	{
	BYLE_KWS_SWITCH_OFF();
    	}
     }
     #ifdef BEEP_IO
     deep_timer_start(1);
     #endif



}

void cmd_set_flash_time_out(void)
{




        if(flash_cnt>1)
        {
         light_set_flash((flash_cnt-1)%2);
        }
   else
	 {
	   if(cmd_flash_timer)
	  sys_hi_timer_del(cmd_flash_timer);
	   light_set_flash(0);
	   cmd_flash_timer=0;

        }
        if(flash_cnt)
        	{
        flash_cnt--;
        	}
		printf("flash_cnt2222222222222222=%d \n",flash_cnt);

}


void cmd_light_set_flash(u8 cnt)
{



	flash_cnt=cnt;

	if(cmd_flash_timer)
	sys_hi_timer_del(cmd_flash_timer);
	cmd_flash_timer=sys_hi_timer_add(NULL, cmd_set_flash_time_out, 300);
	light_set_flash(1);
	printf("cmd_light_set_flash=%d \n",cmd_flash_timer);

}

#ifdef BYLE_KWS_SWITCH

#ifdef wczy001


void wczy001_led_on_off(void)
{
	if(switch_global.on_off)
		{
		byle_switch_io_low();
		switch_global.on_off=0;

		}
	else
		{
	         if(user_io_setlight_timer)
		sys_hi_timer_del(user_io_setlight_timer);
		  user_io_setlight_timer=sys_hi_timeout_add(NULL, byle_switch_io_low, 1000*60);
		byle_switch_io_high();
		printf("eCMD_default_open\n");
		}


}
int byle_switch_handle_action( uint8_t cmd_index)
	{
		printf("wczy001_handle_action=%d \n",cmd_index);

	switch(cmd_index)
		{
		    	      case  eCMD_wakeup_uni:
				cmd_ok_set();
                   		break;


				case	   eCMD_open0:
				case   eCMD_open1:

				        if(user_io_setlight_timer)
					sys_hi_timer_del(user_io_setlight_timer);
				          user_io_setlight_timer=sys_hi_timeout_add(NULL, byle_switch_io_low, 1000*60);
					byle_switch_io_high();
					printf("eCMD_default_open\n");
					break;
					case	  eCMD_close0:
					case	  eCMD_close1:
					printf("eCMD_default_close\n");
                                            byle_switch_io_low();
					break;

		}

}

#else
static u16 lamp_on_timer_out_id=0;
#define NAME_START_INDEX  eCMD_default_name

int byle_switch_handle_action( uint8_t cmd_index)
{
	printf("BYLE_BYLE_KWS_SWITCH_LIB=%d \n",cmd_index);
switch(cmd_index)
    {
    	case  eCMD_wakeup_uni:

			cmd_ok_set();
    		 break;



    		case   eCMD_sleep10s:
				if(switch_global.on_off&&user_io_set_timer_out_flag)
				{

		byle_switch_sleep_off(10);


    			 cmd_ok_set();
				}
    		break;
    		case   eCMD_sleep30s:

				if(switch_global.on_off&&user_io_set_timer_out_flag)
					{

			byle_switch_sleep_off(30);


    			 cmd_ok_set();
					}
    		break;
    		case   eCMD_sleep1min:

				if(switch_global.on_off&&user_io_set_timer_out_flag)
					{

                        byle_switch_sleep_off(60);


    			 cmd_ok_set();
					}
    		break;
    		case   eCMD_sleep5min:

				if(switch_global.on_off&&user_io_set_timer_out_flag)
					{

			byle_switch_sleep_off(60*5);


    			 cmd_ok_set();
					}
    		break;
    		case   eCMD_sleep10min:
				if(switch_global.on_off&&user_io_set_timer_out_flag)
					{



			byle_switch_sleep_off(60*10);


    			 cmd_ok_set();
					}
    		break;
    		case   eCMD_cancelsleep:
				if(switch_global.on_off&&user_io_set_timer_out_flag)
					{
    			if(user_io_sleep_timer)
    			sys_hi_timer_del(user_io_sleep_timer);

    			cmd_ok_set();
					}
    			printf("eCMD_cancelsleep  \n");
    		break;
    		case   eCMD_defaultulton:

				if(user_io_set_timer_out_flag)
					{
    			MyContrl.power_on_led=0;
    			my_user_save_info();
    			cmd_ok_set();
					}
    			printf("eCMD_defaultulton  \n");
    		break;

    		case   eCMD_defaultultoff:

				if(user_io_set_timer_out_flag)
					{
    			MyContrl.power_on_led=0x55;
    			my_user_save_info();
    			cmd_ok_set();
					}
    			printf("eCMD_defaultultoff  \n");
    		break;
				 case		   eCMD_setlight:

			user_io_set_timer_out_flag=30;
			cmd_ok_set();
			printf("eCMD_setlight	\n");

			if(user_io_setlight_timer)
				sys_hi_timer_del(user_io_setlight_timer);
			user_io_setlight_timer=sys_hi_timeout_add(NULL, user_gpio_name_time_out, 1000*SET_TIME_OUT);

			break;

    		case  eCMD_default_name:
		printf("eCMD_default_name \n");
               if(user_io_set_timer_out_flag)
               	{
               	MyContrl.power_on_led=0;
		MyContrl.user_name_index=0;
		my_user_save_info();
		cmd_ok_set();
               	}
		break;
	case  eCMD_default_open:
		if(MyContrl.user_name_index==0)
			{

			printf("eCMD_default_open \n");
			byle_switch_io_high();
			}
		break;
       case  eCMD_default_close:
		   if(MyContrl.user_name_index==0)
       		{

       		printf("eCMD_default_close \n");
       		byle_switch_io_low();
       		}
       	break;
     case   eCMD_defaultchangecolor:
	if(switch_global.on_off&&MyContrl.user_name_index==0)
	{
		 sys_hi_timeout_add(NULL, byle_switch_io_high, 300);
		byle_switch_io_low();
	}
		printf("eCMD_changecolor \n");
					break;


    }
 if(cmd_index>=eCMD_mode1_name&&cmd_index<=eCMD_max_cmd)
		 {
			u8 temp=(cmd_index-eCMD_mode1_name);
			u8 temp1;
			printf("temp%d,cmd_index%d	 user_name_inde=%d\n",temp,cmd_index,MyContrl.user_name_index);
			if(temp%SWITCH_GRID_NUM==0)
			 {
					if(user_io_set_timer_out_flag)
					 {

							   MyContrl.user_name_index=(cmd_index-eCMD_mode1_name)/SWITCH_GRID_NUM+1;

							   printf("name 222222222222222222user_name_index %d \n",MyContrl.user_name_index);
							   my_user_save_info();
							   cmd_ok_set();
							   user_io_set_timer_out_flag=0;
					 }
			 }
		 else	if(temp%SWITCH_GRID_NUM==1)
			 {

						   temp1=(cmd_index-eCMD_mode1_name-1)/SWITCH_GRID_NUM+1;
						 printf("(cmd_index-eCMD_mode1_name-1)/SWITCH_GRID_NUM+1=%d\n",temp1);
					 if( MyContrl.user_name_index==(cmd_index-eCMD_mode1_name-1)/SWITCH_GRID_NUM+1)
					 {

					 printf("open light 5555555555555555 \n");
				   byle_switch_io_high();
					 }
			 }

		 else	if(temp%SWITCH_GRID_NUM==2)
			 {

			 temp1=(cmd_index-eCMD_mode1_name-2)/SWITCH_GRID_NUM+1;
			  printf("(cmd_index-eCMD_mode1_name-2)/SWITCH_GRID_NUM+1=%d\n",temp1);

					 printf("(cmd_index-eCMD_mode1_name-1)/SWITCH_GRID_NUM+1%d\n",(cmd_index-eCMD_mode1_name-1)/SWITCH_GRID_NUM+1);

					 if( MyContrl.user_name_index==(cmd_index-eCMD_mode1_name-2)/SWITCH_GRID_NUM+1)
					 {

					 printf("close	light 777777777777777 \n");
				   byle_switch_io_low();
					 }
			 }

		 else	if(temp%SWITCH_GRID_NUM==3)
				 {

			 temp1=(cmd_index-eCMD_mode1_name-3)/SWITCH_GRID_NUM+1;
			  printf("(cmd_index-eCMD_mode1_name-3)/SWITCH_GRID_NUM+1=%d\n",temp1);

						 if( MyContrl.user_name_index==(cmd_index-eCMD_mode1_name-3)/SWITCH_GRID_NUM+1)
						 {

						 printf("changecolor 66666666666666666 \n");
						 if(switch_global.on_off)
							 {
									 sys_hi_timeout_add(NULL, byle_switch_io_high, 300);
									 byle_switch_io_low();
							 }
						 }
				 }


		 }





#if  BYLE_APP_ENABLE
   rsp_byle_switch_status();
#endif

}

#endif








void byle_switch_MsgProccess(int Msg)
{


	switch(Msg)
	{


	
	 case  MSG_LED_ON_OFF:
         case MSG_SWITCH_ON_OFF:


                    #ifdef wczy001
                    				
                    extern void wczy001_led_on_off(void);
                    wczy001_led_on_off();
					break;
                    #endif

			
			if(switch_global.on_off==0)
			{
    			byle_switch_io_high();

    			printf("eCMD_TurnOn \n");
			}
			else
			{
    			byle_switch_io_low();

    			printf("eCMD_TurnOff \n");

			}
			break;
	    case MSG_SWITCH_ON:
	       byle_switch_io_high();
	   break;
	    case MSG_SWITCH_OFF:
	       byle_switch_io_low();
	   break;

	   case MSG_SWITCH_CHANGE_COLOR:
	   		if(switch_global.on_off)
			{
    			 sys_hi_timeout_add(NULL, byle_switch_io_high, SWITCH_CHANGE_COLOR_TIME);
			 printf("eCMD_TurnOff \n");
    			byle_switch_io_low();
			}
	break;

       }

}






#if BYLE_APP_ENABLE&&#defined(byle_KwsA_switch_S1_lib_H)


void rsp_byle_switch_status(void)
{
	u8	 cmd_rsp_buffer[128];
		u8 offset=0, i;
		 cmd_rsp_buffer[offset++] =switch_global.on_off;
		cmd_rsp_buffer[offset++] =(switch_global.sleep_cnt&0xff00)>>8;
		cmd_rsp_buffer[offset++] =(u8)switch_global.sleep_cnt;
		if(MyContrl.power_on_led==0x55)
		cmd_rsp_buffer[offset++] =0;
		else
		cmd_rsp_buffer[offset++] =1;
		cmd_rsp_buffer[offset++] =MyContrl.user_name_index;
		cmd_rsp_buffer[offset++] =DEFAULT_CMD_NUM;
		cmd_rsp_buffer[offset++] =SWITCH_NUM;

		cmd_rsp_buffer[offset++]=strlen(disaply_swich_name[MyContrl.user_name_index*SWITCH_GRID_NUM]);
		 memcpy(cmd_rsp_buffer+offset, disaply_swich_name[MyContrl.user_name_index*SWITCH_GRID_NUM], strlen(disaply_swich_name[MyContrl.user_name_index*SWITCH_GRID_NUM]));
		 printf("switch_name=%s\n",cmd_rsp_buffer+offset);
		 offset+=strlen(disaply_swich_name[MyContrl.user_name_index*SWITCH_GRID_NUM]);

		user_ble_send_packege(SLAVE_GET_BYUNI_SWITCH_STATUS, cmd_rsp_buffer, offset,SEND_NOW);
}

void rsp_switch_name(u8 idex)
{
	u8	 cmd_rsp_buffer[128];
//	SWITCH_NAME_INFO switch;

		u8 offset=0, i;
		if(idex<SWITCH_NUM)
			{

			cmd_rsp_buffer[offset++]=strlen(set_swich_name[idex*SWITCH_GRID_NUM]);
		       memcpy(cmd_rsp_buffer+offset, set_swich_name[idex*SWITCH_GRID_NUM], strlen(set_swich_name[idex*SWITCH_GRID_NUM]));
		      printf("switch_name=%s\n",cmd_rsp_buffer+offset);
                       offset+=strlen(set_swich_name[idex*SWITCH_GRID_NUM]);
			}
	user_ble_send_packege(SLAVE_GET_BYUNI_SWITCH_NAME_LIST, cmd_rsp_buffer, offset,SEND_NOW);
}

void rsp_default_name(void)
{
	u8	 cmd_rsp_buffer[512];
	u16 offset=0, i,send_len,strlentemp=0,next_list=0;

	cmd_rsp_buffer[offset++]=strlen(wakeup_cmd_name[0]);
	  memcpy(cmd_rsp_buffer+offset, wakeup_cmd_name[0], strlen(wakeup_cmd_name[0]));
	  printf("wakeup_cmd_name=%s \n",wakeup_cmd_name[0]);
	  offset+=strlen(wakeup_cmd_name[0]);


	for(i=0;i<SWITCH_GRID_NUM-1;i++)
		{
	cmd_rsp_buffer[offset++]=strlen(disaply_swich_name[MyContrl.user_name_index*SWITCH_GRID_NUM+1+i]);


	 memcpy(cmd_rsp_buffer+offset, disaply_swich_name[MyContrl.user_name_index*SWITCH_GRID_NUM+1+i], strlen(disaply_swich_name[MyContrl.user_name_index*SWITCH_GRID_NUM+1+i]));
	 offset+=strlen(disaply_swich_name[MyContrl.user_name_index*SWITCH_GRID_NUM+1+i]);
	 printf("swich_name%s \n",disaply_swich_name[MyContrl.user_name_index*SWITCH_GRID_NUM+1+i]);
		}



	for(i=0;i<DEFAULT_CMD_NUM;i++)
		{

                  strlentemp=strlen(default_cmd_name[i]);


		if(offset+strlentemp>=255)
			{
			next_list=1;
			 user_ble_send_packege(SLAVE_GET_BYUNI_SWITCH_DEFAULT_CMD_NAME_LIST, cmd_rsp_buffer, offset,SEND_NOW);

			 printf("strlentemp >255=%d\n",offset);
	                 offset=0;

			}


		    cmd_rsp_buffer[offset++]=strlen(default_cmd_name[i]);
	           memcpy(cmd_rsp_buffer+offset, default_cmd_name[i], strlen(default_cmd_name[i]));
		    printf("str%d=%s \n",i,default_cmd_name[i]);
	           offset+=strlen(default_cmd_name[i]);

		}

	printf("offset=%d,next_list=%d\n",offset,next_list);
	if(next_list==0)
	user_ble_send_packege(SLAVE_GET_BYUNI_SWITCH_DEFAULT_CMD_NAME_LIST, cmd_rsp_buffer, offset,SEND_NOW);
          else
	     user_ble_send_packege(SLAVE_GET_BYUNI_SWITCH_DEFAULT_CMD_NAME_NEXT_LIST, cmd_rsp_buffer, offset,SEND_NOW);



}

u16 byle_switch_data_handle(u16 command, u8 *data, u16 datalen)
{
	u16 ret = BLE_PARSE_SUCCESS;
	u8 cmd_rsp_buffer[50]={0};
	u8 len=0;
	printf("byle_switch command=%d\n",command);


	switch (command)
	{

               case  SLAVE_BYUNI_SWITCH_CHANGE_COLOR:
			if(switch_global.on_off)
			{
    			 sys_hi_timeout_add(NULL, byle_switch_io_high, 500);
    			byle_switch_io_low();
			}
    			printf("eCMD_changecolor \n");
	               break;
		case SLAVE_BYUNI_SWITCH_ONOFF_SET:

			printf("SLAVE_BYUNI_SWITCH_ONOFF_SET=%d\n",data[0]);
			byle_switch_io_set(data[0]);
			ResponseCommand(SLAVE_BYUNI_SWITCH_ONOFF_SET, data,1);
		break;

	      case SLAVE_GET_BYUNI_SWITCH_STATUS:
		  	rsp_byle_switch_status();
		break;
		case SLAVE_BYUNI_SWITCH_SLEEP_SET:
	                u16 	 sleep_countdown=(data[0]<<8) + data[1];
		   printf("music_countdown=%d\n",sleep_countdown);
		  byle_switch_sleep_off(sleep_countdown);
		  cmd_ok_set();
		  ResponseCommand(SLAVE_BYUNI_SWITCH_SLEEP_SET, data,2);

		  break;
               case SLAVE_BYUNI_SWITCH_NAME_SET:

		printf("SLAVE_BYUNI_SWITCH_NAME_SET=%d\n",data[0]);
                    MyContrl.user_name_index=data[0];


		my_user_save_info();
		cmd_ok_set();
		rsp_byle_switch_status();
		break;
               case    SLAVE_BYUNI_SWITCH_POWER_ON_OFF_SET:

				printf("SLAVE_BYUNI_SWITCH_POWER_ON_OFF_SET=%d\n",data[0]);
		if(data[0]==0)
	        MyContrl.power_on_led=0x55;
		else
	        MyContrl.power_on_led=0;
		my_user_save_info();
		cmd_ok_set();

		ResponseCommand(SLAVE_BYUNI_SWITCH_POWER_ON_OFF_SET, data,1);
	      break;


	      case SLAVE_GET_BYUNI_SWITCH_NAME_LIST:
			  printf("SLAVE_GET_BYUNI_SWITCH_NAME_LIST=%d\n",data[0]);
		  	rsp_switch_name(data[0]);
		break;

              case     SLAVE_GET_BYUNI_SWITCH_DEFAULT_CMD_NAME_LIST:
		  printf("SLAVE_GET_BYUNI_SWITCH_DEFAULT_CMD_NAME_LIST\n");
			   rsp_default_name();
		break;
		}

            return ret;
}
#endif



#endif
#if KWS_CMD_AUTO_MATCH_ACTION_EN
int kws_auto_match_switch_action(int index,unsigned int key_word_hash_code)
{
	switch(index)
     		{
     	case   eCMD_wakeup_uni:
     			
                #if(KWS_CMD_MODE==ENGINE_KWS_MODE_WAKEUP)
				  #ifdef ASR_FLASH_LED
                	 asr_led_flash_start();
                  #endif
                   #ifdef BEEP_IO
                	 deep_timer_start(1);
				   #else
		            cmd_ok_set();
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
		  user_send_key_msg(MSG_SWITCH_ON);
		  break;	
		  case 745154473U: //关闭灯
		  case 2506143744U: //关闭灯光
		  case 2389495330U: //关灯
		  case 2523871225U://关闭电灯
		  case 1492864401U://睡觉了
		  case 1730953942U://出去了		  
		  user_send_key_msg(MSG_SWITCH_OFF);
		  break;	
		  case 2810246524U:// 变颜色
		  case 778411985U: //改变颜色
		  case 349759545U://改颜色
		  case 2397924347U: //变光changemode
		  case 691240471U: //改变灯光changemode1
		   user_send_key_msg(MSG_SWITCH_CHANGE_COLOR);
		  break;

		  case 367697463U: //三十秒后关灯
		   byle_switch_sleep_off(30);
		  cmd_ok_set();
		  break;
		  case 3237664537U: //十分钟后关灯
		   byle_switch_sleep_off(10*60);
			  cmd_ok_set();
		  break;
		  case 2243289742U: //三十分钟后关灯
		   byle_switch_sleep_off(30*60);
			 cmd_ok_set();
		  break;
		  case 3946143584U: //取消定时
		   byle_switch_sleep_off(0);
			cmd_ok_set();
		  break;
		  default :
		 return index;
  
		}
	return -1;

}
#endif

#endif
