#include "cpu.h"
#include "gpio.h"
#include "common/app_common.h"
#include "app_config.h"
#include "timer.h"
#include "os/os_api.h"
#include "app_action.h"
#include "asm/clock.h"
#include "ui/ui_api.h"
#include "audio_dec.h"
#include "btstack/avctp_user.h"
#include "app_task.h"


#include "byle_include.h"

#ifdef FAN_MOTOR

static u16  fan_idl_off_timer=0;
FAN_INFO  FanMotorContrl;
u8 fan_delay_save_cnt;
 #ifdef FAN_MOTOR_PORT
BL_TIMER_TypeDef * motor_pwm_chanel=FAN_MOTOR_PWM_TIMER;
#endif


#ifdef	ENABLE_FAN_GRADE6
#define MAX_SPEED_GRADE  6
#ifndef FAN_SPEED_GRADE1
#define  FAN_SPEED_GRADE1  80 
#define  FAN_SPEED_GRADE2  120
#define  FAN_SPEED_GRADE3   150
#define  FAN_SPEED_GRADE4    180
#define  FAN_SPEED_GRADE5    220
#define  FAN_SPEED_GRADE6   255
#endif
const u8  speed_table[MAX_SPEED_GRADE+1] =
{
      0,
	FAN_SPEED_GRADE1,
	FAN_SPEED_GRADE2,
	FAN_SPEED_GRADE3,
	FAN_SPEED_GRADE4,
	FAN_SPEED_GRADE5,
        FAN_SPEED_GRADE6,
};
#else


#ifndef FAN_SPEED_GRADE1
#define  FAN_SPEED_GRADE1  80 
#define  FAN_SPEED_GRADE2  180
#define  FAN_SPEED_GRADE3   255
#endif

#define MAX_SPEED_GRADE   3

const u8  speed_table[MAX_SPEED_GRADE+1] =
{
      0,
	FAN_SPEED_GRADE1,
	FAN_SPEED_GRADE2,
	FAN_SPEED_GRADE3,
};



#endif

u8 get_nearest_user_grade(u8 parameter)
{
	for(u8 i=0;i<=MAX_SPEED_GRADE;i++)
	{
		if(speed_table[i]>=parameter)
			{
				printf("-speed_table=%d \n",i);

		return i;
			}
	}
	return 0xff;
}

void fan_save_info(void)
{
	puts("fan_save_info\n");

	//printf("  gLedContrl.LED_bright4444444444444= %d\n",   gLedContrl.LED_bright);
	syscfg_write(VM_FAN_INFO, &FanMotorContrl,sizeof(FAN_INFO));
}

void fan_read_info(void)
{
    int ret = 0;
  ret=syscfg_read(VM_FAN_INFO, &FanMotorContrl,sizeof(FAN_INFO));
    if (ret !=sizeof(FAN_INFO))
    {
        puts("fan_read_info\n");
        memset(&FanMotorContrl,0x00,sizeof(FAN_INFO));
    }

	//puts("led_read_info\n");

}


#ifdef DC_BOOST_PWM_PORT


#define DC_BOOST_V1  50
#define DC_BOOST_V2  70
#define DC_BOOST_V3  90
#define DC_BOOST_MAX  180

static u32 boost_Voltage=0;
static u32 set_boost_Voltage=0;
static    u8           boost_pwm=0;
static u16  boost_loop_timer=0;
static u32 boost_Voltage_temp=0;
static	u16  ad_cnt=0;

void boost_ms_timer(void)
{
static	  u16 cnt=0;
       



 //++ad_cnt;

// if(ad_cnt==10)
 //	{
	// ad_cnt=0;
 // return;
 	//}

 // cnt++;
  
 // boost_Voltage=boost_Voltage_temp/10;
 // boost_Voltage_temp=0;
  
// if(cnt%100==0)
// {
// printf("boost_Voltage=%d \n", boost_Voltage);
 
 //
 //}

 if(set_boost_Voltage)
 	{
	 boost_Voltage= adc_get_value(DC_BOOST_AD_CHANNEL)*10/33;

	 if(boost_Voltage>DC_BOOST_MAX)
	 	{
	 	
		printf("ad_cnt=%d %d\n", ad_cnt,boost_Voltage);
	 	++ad_cnt;
		 if(ad_cnt>10)
		 	{
		ad_cnt=0;
		 user_set_pwm_duty(DC_BOOST_PWM_TIMER,0);
		 set_boost_Voltage=0;
		gpio_direction_output(FAN_ON_OFF_PORT,0);  
		 	}
	 	}
   
		else
		   ad_cnt=0;

 	}
}

void set_boost_speed(u8 speed)
{

	if(speed==0)
		{
		set_boost_Voltage= 0;
		boost_pwm=0;
		}
	  else	if(speed<=FAN_SPEED_GRADE1)
	  	{
			 set_boost_Voltage= DC_BOOST_V1;
			 boost_pwm=FAN_SPEED_GRADE1;
	  	}
	   else    if(speed<=FAN_SPEED_GRADE2)
	   	{
		   set_boost_Voltage= DC_BOOST_V2;
		   
		   boost_pwm=speed;
	   	}

	   else    if(speed<=FAN_SPEED_GRADE3)
	   	{
		   set_boost_Voltage= DC_BOOST_V2;
		   
		   boost_pwm=speed;
	   	}

	   
	   else 
	   	{
	           set_boost_Voltage= DC_BOOST_V3;
	         boost_pwm=FAN_SPEED_GRADE3;
	   	}
	





        

   if(speed)
   	{
   gpio_direction_output(FAN_ON_OFF_PORT,1);  
   if(boost_loop_timer==0)
   boost_loop_timer=sys_s_hi_timer_add(NULL,boost_ms_timer,2);
   	}
   else
   	{
       if(boost_loop_timer)
        {
        	sys_s_hi_timer_del(boost_loop_timer);
        
		boost_loop_timer=0;
        }
       gpio_direction_output(FAN_ON_OFF_PORT,0);  
   	}
   ad_cnt=0;

   user_set_pwm_duty(DC_BOOST_PWM_TIMER,boost_pwm);

   boost_Voltage_temp=0;
   printf("boost_speed=%d   boost_pwm=%d \n", speed,boost_pwm);

}

void boost_int(void)
{
user_pwm_init(DC_BOOST_PWM_PORT,DC_BOOST_PWM_TIMER,DC_BOOST_PWM_OUTPUT_CHANNEL,DC_BOOST_PWM_FRE); 
boost_pwm=0;
set_boost_Voltage= 0;
user_set_pwm_duty(DC_BOOST_PWM_TIMER,boost_pwm);
adc_add_sample_ch(DC_BOOST_AD_CHANNEL);
gpio_set_die(DC_BOOST_AD_PORT, 0);
gpio_set_direction(DC_BOOST_AD_PORT, 1);
gpio_set_pull_down(DC_BOOST_AD_PORT, 0);
gpio_set_pull_up(DC_BOOST_AD_PORT, 0);
printf("boost_int 2222222222222222=%d \n", boost_pwm);


	gpio_set_die(FAN_ON_OFF_PORT, 0);
	gpio_set_direction(FAN_ON_OFF_PORT, 0);
	gpio_set_pull_down(FAN_ON_OFF_PORT, 0);
	gpio_set_pull_up(FAN_ON_OFF_PORT, 0);
	gpio_direction_output(FAN_ON_OFF_PORT,0);	



}
#endif

u16 fan_motor_off_timer_cnt=0;

 #ifdef FAN_SPEED_PORT1

 void set_io_speed( u8 speed)
 {
 u8 grade;
        if(speed==0)
  	grade=0;
       else   if(speed<=FAN_SPEED_GRADE1)
	grade=1;
        else	 if(speed<=FAN_SPEED_GRADE2)
        grade=2;
        else
	grade=3;
		
		 switch(grade)
			 {
			  case 0:
			  gpio_direction_output(FAN_SPEED_PORT1,0);   
			  gpio_direction_output(FAN_SPEED_PORT2,0);  
			  gpio_direction_output(FAN_SPEED_PORT3,0);   
			 break;  
 
		        case 1:
			  gpio_direction_output(FAN_SPEED_PORT1,1);   
			  gpio_direction_output(FAN_SPEED_PORT2,0);  
			  gpio_direction_output(FAN_SPEED_PORT3,0);   
			 break;  
			 case 2:
			  gpio_direction_output(FAN_SPEED_PORT1,0);   
			  gpio_direction_output(FAN_SPEED_PORT2,1);  
			  gpio_direction_output(FAN_SPEED_PORT3,0);   
			 break; 	 
			  case 3:
			  gpio_direction_output(FAN_SPEED_PORT1,0);   
			  gpio_direction_output(FAN_SPEED_PORT2,0);  
			  gpio_direction_output(FAN_SPEED_PORT3,1);   
			 break; 	 
 
			 
			 }
 
 }
#endif

#ifdef FAN_IDE_POWEROFF_TIME
u8 charge_in_flag=0;

 void fan_timer_off(void)
{
fan_idl_off_timer=0;

MyPowerOffHandle();
printf("boost_int fan_timer_off 3333333333333333333\n");

power_set_soft_poweroff();
}
#ifdef DC_IN_ASR_ON_PORT
void check_fan_ilde_sleep(void)
{
u8 static charge_in_cnt=0,charge_off_cnt=0;
    if(gpio_read(DC_IN_ASR_ON_PORT))
    	{
    	charge_off_cnt=0;
    	if(charge_in_cnt<5&&charge_in_flag==0)
    		{
			if(++charge_in_cnt==3)
				{
				
				printf("charge_in_flag 111111111111111111111\n");
				if(fan_idl_off_timer)
                            	sys_s_hi_timeout_del(fan_idl_off_timer);
                            	fan_idl_off_timer=0;
			       charge_in_flag=1;
				}
    		}
    	} 
	else
	{

	    	if(charge_off_cnt<5&&charge_in_flag)
    		{
			if(++charge_off_cnt==3)
				{
				
				printf("charge_in_flag off 2222222222222\n");
				if(FanMotorContrl.fan_motor_on_off==0&&fan_idl_off_timer==0)
					{
					
					printf("fan_timer_off start   \n");
					fan_idl_off_timer=sys_s_hi_timerout_add(NULL,fan_timer_off,1000*FAN_IDE_POWEROFF_TIME);
					}
				
			       charge_in_flag=0;
				}
    		}
		charge_in_cnt=0;

	}



}
#endif
#endif


 void fan_motor_speed(u8 speed)
 {




 
#ifdef DC_BOOST_PWM_PORT


	set_boost_speed(speed);
#endif
  #ifdef FAN_SPEED_PORT1
    set_io_speed(speed);
 #endif
 

#if defined(FAN_MOTOR_PORT)&&defined(FAN_MOTOR_PWM_OUTPUT_CHANNEL)
 user_set_pwm_duty(motor_pwm_chanel,speed);
#endif

#ifdef ACM6753
 ACM6753_speed(speed);
#endif
#ifdef FAN_IDE_POWEROFF_TIME
if(fan_idl_off_timer)
{
sys_s_hi_timeout_del(fan_idl_off_timer);
fan_idl_off_timer=0;
}
if(speed==0)
{
#ifdef DC_IN_ASR_ON_PORT
if(!gpio_read(DC_IN_ASR_ON_PORT))
#endif
{
  printf(" DC_IN_ASR_ON_PORT  charge in 3333333333333333333\n");
 fan_idl_off_timer=sys_s_hi_timerout_add(NULL,fan_timer_off,1000*FAN_IDE_POWEROFF_TIME);
}
}

#endif


 }

 void fan_motor_off(bool on)
 {
 FanMotorContrl.fan_motor_on_off=on;
     if(on)
     	{
	#ifdef  FAN_SWING_PORT
	if(FanMotorContrl.fan_swing_on_off)
          FAN_SWING_PORT_ON();
         #endif
	 if(FanMotorContrl.fan_motor_speed==0)
	 FanMotorContrl.fan_motor_speed=FAN_SPEED_GRADE1;

		 
      fan_motor_speed(FanMotorContrl.fan_motor_speed);
     	}
 else
       {
       	    #ifdef  FAN_SWING_PORT
          FAN_SWING_PORT_OFF();
         #endif
	 fan_motor_speed(0);
 	}

}
 void rsp_fan_status(void)
  {
#if TCFG_USER_BLE_ENABLE
	  u8   cmd_rsp_buffer[30];
		  u8 offset=0, i;
		 cmd_rsp_buffer[offset++] =FanMotorContrl.fan_motor_on_off;
		  cmd_rsp_buffer[offset++] =FanMotorContrl.fan_motor_speed*100/255;
		  cmd_rsp_buffer[offset++] =FanMotorContrl.fan_motor_mode;
		  cmd_rsp_buffer[offset++] =(fan_motor_off_timer_cnt&0xff00)>>8;
		  cmd_rsp_buffer[offset++] =(u8)fan_motor_off_timer_cnt;
   
		 cmd_rsp_buffer[offset++] =FanMotorContrl.fan_swing_on_off;
		   #ifdef	FAN_SWING_PORT
		cmd_rsp_buffer[offset++] =1;
		 #else
		  cmd_rsp_buffer[offset++] =0; 
		 #endif
		 
                #if defined(TUYA_WIFI)||defined(TUYA_BT)
                fan_data_update();
                #endif
			user_ble_send_packege(SLAVE_GET_FAN_MOTOR_STATUS, cmd_rsp_buffer, offset,SEND_NOW);
	#endif
  }
 


void  fan_motor_off_timeout(void)
{
	fan_motor_off_timer_cnt=0;
	fan_motor_off(0);

	rsp_fan_status();
}
void  fan_motor_on_timeout(void)
{
	fan_motor_off_timer_cnt=0;
	fan_motor_off(1);
	rsp_fan_status();
}

void fan_motor_sleep_off(u16 sec)
{
	fan_motor_off_timer_cnt=sec;
	printf("-fan_motor_sleep_off sec=%d \n", sec);

}

 




 void  fan_motor_100ms_timer(void)
 	{
	static  u8 natural_wind_cnt=0,fan_speed=0;
	static  u8 cnt,on_off_cnt;
            cnt++;

              if(FanMotorContrl.fan_motor_on_off&&FanMotorContrl.fan_motor_mode==FAN_natural_wind)
              	{
                   ++natural_wind_cnt;

		  if(natural_wind_cnt<30)
		  	{
                             if(fan_speed<(FanMotorContrl.fan_motor_speed-5))
			   fan_speed+=5;
			else
				fan_speed=FanMotorContrl.fan_motor_speed;
		  	}

		else  if(natural_wind_cnt<50)
		  	{
                             if(fan_speed>5)
			   fan_speed-=5;
			    else
				fan_speed=0;	
		  	}
		else
			{
			natural_wind_cnt=0;
			}
		
		printf("cnt=%d fan_speed=%d\n", natural_wind_cnt,fan_speed);
                       fan_motor_speed(fan_speed); 
          
              	}
	
	if(cnt%10==0)
		{
		
                  if(fan_motor_off_timer_cnt)
                  	{
                  	
      				if(--fan_motor_off_timer_cnt==0)
      					{
                                                   fan_motor_off_timeout();
      					}
                                    rsp_fan_status();
                  	}

				  
                          if(fan_delay_save_cnt)
                          {
                          if(--fan_delay_save_cnt==0)
                          {
                          fan_save_info();
                          }
                          }
		}


    #ifdef FAN_IDE_POWEROFF_TIME
     #ifdef DC_IN_ASR_ON_PORT
		check_fan_ilde_sleep();
     #endif
    #endif


	
 	}

  void fan_motor_io_off(void)
  	{

           #ifdef DC_BOOST_PWM_PORT
           		set_boost_speed(0);
	    #ifdef  DC_BOOST_PWM_PORT
		pwm_io_close(DC_BOOST_PWM_PORT,0);
	    #endif
           #endif
             #ifdef FAN_SPEED_PORT1
           		set_io_speed(0);
            #endif
           #if defined(FAN_MOTOR_PORT)
           pwm_io_close(FAN_MOTOR_PORT,0);
           #endif

          #ifdef BEEP_IO
          gpio_set_die(BEEP_IO,0);
          gpio_set_direction(BEEP_IO, 0);
          gpio_set_pull_up(BEEP_IO, 0);
          gpio_set_pull_down(BEEP_IO, 1);
          gpio_direction_output(BEEP_IO, 0);
          #endif
		  
	#ifdef FAN_ON_OFF_PORT		
		  gpio_set_die(FAN_ON_OFF_PORT, 0);
		  gpio_set_direction(FAN_ON_OFF_PORT, 0);
		  gpio_set_pull_down(FAN_ON_OFF_PORT, 0);
		  gpio_set_pull_up(FAN_ON_OFF_PORT, 0);
		  gpio_direction_output(FAN_ON_OFF_PORT,0);   
	 #endif

  	}

  void fan_motor_int(void)
  {


	  fan_read_info();
	  
 #if defined(FAN_MOTOR_PORT)&&defined(FAN_MOTOR_PWM_OUTPUT_CHANNEL)
 
 motor_pwm_chanel=get_pwm_channle_from_io(FAN_MOTOR_PORT);
 if(motor_pwm_chanel!=NULL)
 	{
 	
	user_pwm_init(FAN_MOTOR_PORT,motor_pwm_chanel,0,FAN_MOTOR_PWM_FRE); 
 	}
 else
  user_pwm_init(FAN_MOTOR_PORT,motor_pwm_chanel,FAN_MOTOR_PWM_OUTPUT_CHANNEL,FAN_MOTOR_PWM_FRE); 
 #endif
#ifdef DC_BOOST_PWM_PORT
boost_int();
#endif
 #ifdef ACM6753
 ACM6753_init();
 #endif


 FanMotorContrl.fan_motor_on_off=1;

  #ifdef FAN_LIGHT_ADKEY_ENABLE
  FanMotorContrl.fan_motor_on_off=0;
#endif
#if TCFG_CHARGE_OFF_POWERON_NE==0&&TCFG_CHARGE_ENABLE
  if (get_charge_online_flag()) 
  	{
	  FanMotorContrl.fan_motor_on_off=0;
  	}
  printf("TCFG_CHARGE_OFF_POWERON_NE=%d\n",FanMotorContrl.fan_motor_on_off);
#endif	

  fan_motor_off(FanMotorContrl.fan_motor_on_off);
  sys_s_hi_timer_add(NULL,fan_motor_100ms_timer,100);
#ifdef	FAN_MOTOR_PN_ROTATION_PORT
  if(FanMotorContrl.fan_roration==1)
	  {
	   FAN_SWING_PORT_ON();
	  }
	 else
	  {
		 FAN_SWING_PORT_OFF();
	  }
#endif

#ifdef FAN_IDE_POWEROFF_TIME
fan_idl_off_timer=0;
#endif



  }







void FanMotorMsgProccess(int Msg)
{
	u16 temp;


		if(Msg<MSG_FAN_START||Msg>MSG_FAN_END)
                 return;

        #ifdef BEEP_IO
         deep_timer_start(1);
        #endif
		fan_delay_save_cnt=3;

		
		printf("FanMotor==%d  %d\r\n",Msg,KEY_FAN_MOTOR_ON_OFF);
	switch(Msg)
	{
        case	MSG_Windspeed1:
        case	MSG_Windspeed2:
        case	MSG_Windspeed3:
          #if(MAX_SPEED_GRADE<=3)
          		 if(Msg==MSG_Windspeed1)
          		 	{
                                  #ifdef BEEP_IO
                                   deep_timer_start(1);
                                  #endif
          		 	}
          	        else if(Msg==MSG_Windspeed2)
          	        	{
                                #ifdef BEEP_IO
          			deep_timer_start(2);
          			 #endif
          	        	}
          		else  if(Msg==MSG_Windspeed3)
          			{
                           #ifdef BEEP_IO
                           	 deep_timer_start(3);
                           	 #endif
          			}
          #endif			
        case	MSG_Windspeed4:
        case	MSG_Windspeed5:
        case	MSG_Windspeed6:
		FanMotorContrl.fan_motor_grade=	Msg-MSG_Windspeed1+1;
                  #if defined(BEEP_IO)&&MAX_SPEED_GRADE<=3
		   deep_timer_start(FanMotorContrl.fan_motor_grade);
		  #endif
		FanMotorContrl.fan_motor_speed=speed_table[FanMotorContrl.fan_motor_grade];
		FanMotorContrl.fan_motor_mode=FAN_nor;
		printf("-fan_motor_speed =%d\n",FanMotorContrl.fan_motor_speed);
		fan_motor_off(1);
		rsp_fan_status();	
         #if (TCFG_UI_ENABLE)
         		UI_SHOW_MENU(MENU_MOTOR_GRADE, 5000,FanMotorContrl.fan_motor_grade,  NULL);
         #endif
	break;
	 case	MSG_FanSwingOn:
	 	
		printf("-MSG_FanSwingOn  fan_motor_on_off=%d\n",FanMotorContrl.fan_motor_on_off);
		if(FanMotorContrl.fan_motor_on_off)
			{
         #ifdef  FAN_SWING_PORT
          FAN_SWING_PORT_ON();
         #endif
	 FanMotorContrl.fan_swing_on_off=1;	
		 
			}
		
	 break;

          case     MSG_FanSwingOnOff:

                 if( FanMotorContrl.fan_swing_on_off)
                 	{
                        #ifdef  FAN_SWING_PORT
                        FAN_SWING_PORT_OFF() ;
                          #endif
        		 FanMotorContrl.fan_swing_on_off=0;

                 	}
                else
                   	{
   			FanMotorContrl.fan_swing_on_off=1;
   
   		     if(FanMotorContrl.fan_motor_on_off)
   			{
                    	#ifdef	FAN_SWING_PORT
                              FAN_SWING_PORT_ON();
                    	#endif
   		 
   			}
   		
   		}
		printf("-MSG_FanSwing =%d\n",FanMotorContrl.fan_swing_on_off);

	 break;
	 
	 case	MSG_FanSwingOff:
	 	
		printf("-MSG_FanSwingOff \n");
	    #ifdef  FAN_SWING_PORT
          FAN_SWING_PORT_OFF() ;
         #endif
		 FanMotorContrl.fan_swing_on_off=0;	
	 break;
        case		MSG_FanTurnOffTimer1:
        case		MSG_FanTurnOffTimer2:
        case		MSG_FanTurnOffTimer3:
        case		MSG_FanTurnOffTimer4:

	u16 	music_countdown=(Msg-MSG_Windspeed1)*60*60;
	  printf("music_countdown=%d\n",music_countdown);
	 fan_motor_sleep_off(music_countdown);

	break;
	    case		MSG_FanTurnOffTimer8:
	  printf("MSG_FanTurnOffTimer8\n");
	 fan_motor_sleep_off(8*60*60);

	break;
	

	case MSG_FAN_MOTOR_OFF:
                fan_motor_off(0);
          #if (TCFG_UI_ENABLE)
         UI_SHOW_MENU(MENU_MOTOR_OFF, 5000,FanMotorContrl.fan_motor_grade,  NULL);
           #endif
		break;

      case    KEY_FAN_MOTOR_TIMER:
            if(fan_motor_off_timer_cnt<60*60)
            	{
				fan_motor_off_timer_cnt=60*60;

                        #ifdef BEEP_IO
			   deep_timer_start(1);
		      #endif
            	}
	    else       if(fan_motor_off_timer_cnt<60*60*2)
	    	{
	    	         #ifdef BEEP_IO
			   deep_timer_start(2);
		      #endif
				fan_motor_off_timer_cnt=60*60*2;
	    	}
	  else	
	  	{
                #ifdef BEEP_IO
                deep_timer_start(3);
                 #endif

		fan_motor_off_timer_cnt=60*60*3;
	  	}
	  rsp_fan_status();

	  
	break;
       case    MSG_cansel_time:
      case    KEY_FAN_MOTOR_CANCEL_TIMER:
		  fan_motor_off_timer_cnt=0;
                    #ifdef BEEP_IO
		 deep_timer_start(4);
			#endif

	break;

	
	case MSG_FAN_MOTOR_ON:

		if(FanMotorContrl.fan_motor_speed==0)
			{
			FanMotorContrl.fan_motor_grade=MAX_SPEED_GRADE;
		FanMotorContrl.fan_motor_speed=speed_table[FanMotorContrl.fan_motor_grade];
			}
           #if (TCFG_UI_ENABLE)
           	  UI_SHOW_MENU(MENU_MOTOR_GRADE, 5000,FanMotorContrl.fan_motor_grade,  NULL);
           #endif
		fan_motor_off(1);
		break;
		case MSG_FAN_MOTOR_PN_RORATION:
		
			if(FanMotorContrl.fan_roration==0)
				{
			FanMotorContrl.fan_roration=1;
			   #ifdef  FAN_MOTOR_PN_ROTATION_PORT
                             FAN_SWING_PORT_ON();
                             #endif
				}
		       else
		       	{
		       	
				FanMotorContrl.fan_roration=0;
		       		   #ifdef  FAN_MOTOR_PN_ROTATION_PORT
                             FAN_SWING_PORT_OFF();
                             #endif

		       	}
			   	
			break;
	case KEY_FAN_MOTOR_ON_OFF:
		
		printf("fan_motor_on_off=%d\n",FanMotorContrl.fan_motor_on_off);
		if(FanMotorContrl.fan_motor_on_off)
			fan_motor_off(0);
		else
			{			
			if(FanMotorContrl.fan_motor_speed<FAN_SPEED_GRADE1)
				FanMotorContrl.fan_motor_speed=FAN_SPEED_GRADE1;
			fan_motor_off(1);
			}

		break;


		case MSG_Wind_min:
			FanMotorContrl.fan_motor_grade=1;
			FanMotorContrl.fan_motor_speed=speed_table[FanMotorContrl.fan_motor_grade];
			fan_motor_off(1);
			FanMotorContrl.fan_motor_mode=FAN_nor;
		break;
		case MSG_Wind_max:
			FanMotorContrl.fan_motor_grade=MAX_SPEED_GRADE;
			FanMotorContrl.fan_motor_speed=speed_table[FanMotorContrl.fan_motor_grade];
			fan_motor_off(1);
			FanMotorContrl.fan_motor_mode=FAN_nor;
		break;

		case	  KEY_FAN_WIND_UP:
			FanMotorContrl.fan_motor_on_off=1;
			FanMotorContrl.fan_motor_mode=FAN_nor;
			FanMotorContrl.fan_motor_grade=get_nearest_user_grade(FanMotorContrl.fan_motor_speed);
			 if(FanMotorContrl.fan_motor_grade<MAX_SPEED_GRADE)
				{
				 FanMotorContrl.fan_motor_grade++;
				}
			 FanMotorContrl.fan_motor_speed=speed_table[FanMotorContrl.fan_motor_grade];
		fan_motor_off(1);
		break;

		case	  KEY_FAN_WIND_DOWM:
			FanMotorContrl.fan_motor_on_off=1;
			FanMotorContrl.fan_motor_mode=FAN_nor;
			FanMotorContrl.fan_motor_grade=get_nearest_user_grade(FanMotorContrl.fan_motor_speed);
			 if(FanMotorContrl.fan_motor_grade>1)
				{
				 FanMotorContrl.fan_motor_grade--;
				}	
			 FanMotorContrl.fan_motor_speed=speed_table[FanMotorContrl.fan_motor_grade];
		fan_motor_off(1);
		break;


		
		case	  KEY_FAN_natural_wind:
			
		  if(FanMotorContrl.fan_motor_speed<FAN_SPEED_GRADE1)
			  FanMotorContrl.fan_motor_speed=FAN_SPEED_GRADE3;

               #ifdef DC_BOOST_PWM_PORT
			   FanMotorContrl.fan_motor_speed=FAN_SPEED_GRADE3;
                #endif
		  
			FanMotorContrl.fan_motor_mode=FAN_natural_wind;

		fan_motor_off(1);
		break;
		case	  KEY_FAN_natural_wind_sleep:
			  FanMotorContrl.fan_motor_speed=FAN_SPEED_GRADE1;

              #ifdef DC_BOOST_PWM_PORT
		FanMotorContrl.fan_motor_speed=FAN_SPEED_GRADE2;
		 #endif

			  
			FanMotorContrl.fan_motor_mode=FAN_natural_wind;
		fan_motor_off(1);
		break;

	case	  KEY_FAN_MOTOR_MODE:
		if(FanMotorContrl.fan_motor_mode==FAN_natural_wind)
			FanMotorContrl.fan_motor_mode=FAN_nor;
               else
               	{
               		if(FanMotorContrl.fan_motor_speed<FAN_SPEED_GRADE1)
			FanMotorContrl.fan_motor_speed=FAN_SPEED_GRADE1;
		  FanMotorContrl.fan_motor_mode=FAN_natural_wind;
               	}
			   printf("fan_motor_mode=%d\n",FanMotorContrl.fan_motor_mode);
		rsp_fan_status();
		break;
	case KEY_FAN_MOTOR_SPEED_OFF_MODE:
		FanMotorContrl.fan_motor_mode=FAN_nor;
		
                 if(FanMotorContrl.fan_motor_on_off)
		 FanMotorContrl.fan_motor_grade=get_nearest_user_grade(FanMotorContrl.fan_motor_speed);

		 printf("fan_motor_grade55=%d\n",FanMotorContrl.fan_motor_grade);
		 FanMotorContrl.fan_motor_on_off=1;
		
		 if(FanMotorContrl.fan_motor_grade<MAX_SPEED_GRADE)
		 	{
		 	
			 FanMotorContrl.fan_motor_grade++;
			 FanMotorContrl.fan_motor_speed=speed_table[FanMotorContrl.fan_motor_grade];
			 #if (TCFG_UI_ENABLE)
			   UI_SHOW_MENU(MENU_MOTOR_GRADE, 5000,FanMotorContrl.fan_motor_grade,  NULL);
                     #endif
		 	}
			 else
			 	{
			 	FanMotorContrl.fan_motor_grade=0;
				FanMotorContrl.fan_motor_on_off=0;

                                 #if (TCFG_UI_ENABLE)
				UI_SHOW_MENU(MENU_MOTOR_OFF, 5000,FanMotorContrl.fan_motor_grade,  NULL);
                                  #endif
			 	}
			 
				   
		fan_motor_off(FanMotorContrl.fan_motor_on_off);
		printf("fan_motor_speed=%d\n",FanMotorContrl.fan_motor_speed);

		printf("fan_motor_grade=%d\n",FanMotorContrl.fan_motor_grade);


	break;
		
	case	 KEY_FAN_MOTOR_SPEED_MODE:
		FanMotorContrl.fan_motor_on_off=1;
		FanMotorContrl.fan_motor_mode=FAN_nor;
		
		printf("fan_motor_speed=%d\n",FanMotorContrl.fan_motor_speed);
		FanMotorContrl.fan_motor_grade=get_nearest_user_grade(FanMotorContrl.fan_motor_speed);
		
		printf("fan_motor_grade=%d\n",FanMotorContrl.fan_motor_grade);
		 if(FanMotorContrl.fan_motor_grade<MAX_SPEED_GRADE)
			 FanMotorContrl.fan_motor_grade++;
			 else
			 	FanMotorContrl.fan_motor_grade=1;
			 
		FanMotorContrl.fan_motor_speed=speed_table[FanMotorContrl.fan_motor_grade];
				   
		fan_motor_off(FanMotorContrl.fan_motor_on_off);
		printf("fan_motor_speed22=%d\n",FanMotorContrl.fan_motor_speed);
#if (TCFG_UI_ENABLE)
			   UI_SHOW_MENU(MENU_MOTOR_GRADE, 2000,FanMotorContrl.fan_motor_grade,  NULL);
#endif

		break;


	}
	rsp_fan_status();

}
#if KWS_CMD_AUTO_MATCH_ACTION_EN
int kws_auto_match_fan_action(int index,unsigned int key_word_hash_code)
{
	switch(index)
     		{
     	  case   eCMD_wakeup_uni:
     			 #ifdef BEEP_IO
               deep_timer_start(1);
               #endif
     	  break;
           }


	switch(key_word_hash_code)
		{
      		  case 3534892713U: //打开风扇FAN_ON
      		  case 4102552889U: //开风扇FAN_ON
      		  user_send_key_msg(MSG_FAN_MOTOR_ON);
      		  break;
      		  case 2593819740U: //关闭风扇FAN_OFF
      		  case 755312451U: //关风扇FAN_OFF
              user_send_key_msg(MSG_FAN_MOTOR_OFF);
      		  break;
      		  case 3432173266U: //打开摇头SWING_ON
      		  user_send_key_msg(MSG_FanSwingOn);
      		  break;
      		  case 2491100293U: //关闭摇头SWING_OFF
             user_send_key_msg(MSG_FanSwingOff);
      		  break;
      		  case 3146628120U:/*一档风*/
      		  case 3410724597U: //打开一档Windspeed1
              user_send_key_msg(MSG_Windspeed1);
      		  break;
      		  case 102423778U:/*二档风*/
      		  case 737022268U: //两档风
      		  case 3412929131U: //打开二档Windspeed2
      		  case 3411797073U: //打开两档Windspeed2
      		  user_send_key_msg(MSG_Windspeed1);
      		   break;    
      		  case 2544226657U:/*三档风*/
      		  case 3410992716U: //打开三档Windspeed3
               user_send_key_msg(MSG_Windspeed1);
      		  break;		  
      		  case 3413375996U: //打开四档Windspeed4
      		 case 530077105U: //四档风Windspeed4
               user_send_key_msg(MSG_Windspeed1);
      		  break;		  
      		  case 3413167459U: //打开五档Windspeed5
      		  case 2907485930U: //五档风
                user_send_key_msg(MSG_Windspeed1);
      		  break;		  
      		  case 3393594772U: //打开六档Windspeed6
      		   case 3933119769U: //六档风
      		   user_send_key_msg(MSG_Windspeed1);
      		  break;
              case 2217774873U: //定时一小时Timer1Hour
              user_send_key_msg(MSG_FanTurnOffTimer1);
              break;
              case 3468537827U: //定时二小时Timer2Hour
              user_send_key_msg(MSG_FanTurnOffTimer2);
              break;
              case 4103136317U: //定时两小时TimerHour2
              user_send_key_msg(MSG_FanTurnOffTimer2);
              break;
              case 3896191154U: //定时四小时Timer4Hour
              user_send_key_msg(MSG_FanTurnOffTimer4);
              break;		  
		 default :
		 return index;
		}
return -1;
}
#endif

#if TCFG_USER_BLE_ENABLE&&BYLE_APP_ENABLE

u16  user_fan_motor_data_handle(u16 command, u8 *CmdData,u8 len)
{	// u8 segdata[30] ;
	u8 offset=0, i;
	 u8   cmd_rsp_buffer[30];
	u8 ret = BLE_PARSE_SUCCESS;
	 switch(command)
	 {

		case SLAVE_FAN_MOTOR_ON_OFF:
			if(CmdData[0] == 0) {
				//开关关
			
				fan_motor_off(0);
			}else {
				//开关开
			
				fan_motor_off(1);
			}
			printf("motor_on_off=%d\n",CmdData[0]);
             #ifdef BEEP_IO
             	 deep_timer_start(1);
             #endif
	
		break;
		
		case SLAVE_FAN_MOTOR_SPEED:
			printf("fan_speed=%d\n",CmdData[0]);
			FanMotorContrl.fan_motor_speed=CmdData[0]*255/100;
			fan_motor_speed(FanMotorContrl.fan_motor_speed);
			FanMotorContrl.fan_motor_on_off=1;
                  #ifdef BEEP_IO
                  		 deep_timer_start(1);
                  #endif
		break;
		
		case SLAVE_FAN_MOTOR_MODE:
			printf("fan_mode=%d\n",CmdData[0]);
		    FanMotorContrl.fan_motor_mode=CmdData[0];
		   if(FanMotorContrl.fan_motor_mode==FAN_strong_wind)
		   	{
		   	FanMotorContrl.fan_motor_speed=255;
			   fan_motor_speed(FanMotorContrl.fan_motor_speed);
		   	}
		else   if(FanMotorContrl.fan_motor_mode==FAN_breeze)
				{
				FanMotorContrl.fan_motor_speed=FAN_SPEED_GRADE1;
				   fan_motor_speed(FanMotorContrl.fan_motor_speed);
				}

		   
		  else   if(FanMotorContrl.fan_motor_mode==FAN_natural_wind)
			{
			if(FanMotorContrl.fan_motor_speed<FAN_SPEED_GRADE1)
			FanMotorContrl.fan_motor_speed=FAN_SPEED_GRADE1;
			}

		   
		   else  
				{
				FanMotorContrl.fan_motor_speed=80;
				   fan_motor_speed(FanMotorContrl.fan_motor_speed);
				}
		   FanMotorContrl.fan_motor_on_off=1;
	          #ifdef BEEP_IO
			  deep_timer_start(1);
			#endif	   

		rsp_fan_status();

		   
		break;
		case SLAVE_FAN_MOTOR_COUNTDOWN:
		 u16 	 music_countdown=(CmdData[0]<<8) + CmdData[1];
		   printf("music_countdown=%d\n",music_countdown);
		   fan_motor_sleep_off(music_countdown);
	          #ifdef BEEP_IO
			  deep_timer_start(1);
			#endif	   
		   
		   rsp_fan_status();
		break;
              case    SLAVE_FAN_FanSwing_on_off:

		FanMotorContrl.fan_swing_on_off=CmdData[0];	 
					  
              #ifdef  FAN_SWING_PORT
		  if(FanMotorContrl.fan_swing_on_off&&FanMotorContrl.fan_motor_on_off)
                      {FAN_SWING_PORT_ON();}
		  else
		  	{
		  FAN_SWING_PORT_OFF() ;
		  	}
              #endif
                   #ifdef BEEP_IO
			  deep_timer_start(1);
                    #endif
					rsp_fan_status();	

		   break;

	       case   SLAVE_GET_FAN_MOTOR_STATUS:

			cmd_rsp_buffer[offset++] =FanMotorContrl.fan_motor_on_off;
			cmd_rsp_buffer[offset++] =FanMotorContrl.fan_motor_speed*100/255;
			cmd_rsp_buffer[offset++] =FanMotorContrl.fan_motor_mode;
			cmd_rsp_buffer[offset++] =(fan_motor_off_timer_cnt&0xff00)>>8;
			cmd_rsp_buffer[offset++] =(u8)fan_motor_off_timer_cnt;
			cmd_rsp_buffer[offset++] =FanMotorContrl.fan_swing_on_off;

                       #ifdef	FAN_SWING_PORT
			cmd_rsp_buffer[offset++] =1;
                       #else
			  cmd_rsp_buffer[offset++] =0;
			#endif
			ResponseCommand(SLAVE_GET_FAN_MOTOR_STATUS, cmd_rsp_buffer,offset);
			break;

	 	}

}
#endif

#elif defined(FAN_APP_UART_CMD_EN)
 FAN_INFO  FanMotorContrl;
 u16 fan_motor_off_timer_cnt=0;
 u16 fan_motor_off_timer=0;





 static void fan_uart_cmd(u8 command, u8 CmdData)
 {
   unsigned char  app_fan_cmd_table[FRAME_DATA_LEN]={FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,FAN_APP_UART_CMD,0x00,0x00,0x00,0x00,FRAME_END};
   u8 i;
   app_fan_cmd_table[DATA1_OFSET]=LOBYTE(command);
   app_fan_cmd_table[DATA2_OFSET]=CmdData; 
   for ( i = 0; i < CHECK_SUM_OFSET; i++) 
 {	   
   app_fan_cmd_table[CHECK_SUM_OFSET]+=app_fan_cmd_table[i];
   app_fan_cmd_table[CHECK_SUM_OFSET+1]^= app_fan_cmd_table[i];   
 }
   
  byle_uart_tx(app_fan_cmd_table,BYLE_UART_SEND_USER_CMD_TABLE);
  printf_buf(app_fan_cmd_table,BYLE_UART_SEND_USER_CMD_TABLE);
 
 }




 void rsp_fan_status(void)
   {
	   u8	cmd_rsp_buffer[30];
		   u8 offset=0, i;
		  cmd_rsp_buffer[offset++] =FanMotorContrl.fan_motor_on_off;
		   cmd_rsp_buffer[offset++] =FanMotorContrl.fan_motor_speed*100/255;
		   cmd_rsp_buffer[offset++] =FanMotorContrl.fan_motor_mode;
		   cmd_rsp_buffer[offset++] =(fan_motor_off_timer_cnt&0xff00)>>8;
		   cmd_rsp_buffer[offset++] =(u8)fan_motor_off_timer_cnt;
		  cmd_rsp_buffer[offset++] =FanMotorContrl.fan_swing_on_off;
		 cmd_rsp_buffer[offset++] =1; //app 遥控使用 0是关闭显示

	 user_ble_send_packege(SLAVE_GET_FAN_MOTOR_STATUS, cmd_rsp_buffer, offset,SEND_NOW);
   }
   void  fan_motor_off_timeout(void)
 {
	 fan_motor_off_timer_cnt=0;
	 FanMotorContrl.fan_motor_on_off=0;
	 fan_uart_cmd(SLAVE_FAN_MOTOR_ON_OFF,FanMotorContrl.fan_motor_on_off);
	 rsp_fan_status();
         if(fan_motor_off_timer)
	 sys_s_hi_timer_del(fan_motor_off_timer);
		 fan_motor_off_timer=0;
 }
 void  fan_motor_on_timeout(void)
 {
	 fan_motor_off_timer_cnt=0;
	 FanMotorContrl.fan_motor_on_off=1;
	 
	 fan_uart_cmd(SLAVE_FAN_MOTOR_ON_OFF,FanMotorContrl.fan_motor_on_off);

	 rsp_fan_status();
         if(fan_motor_off_timer)
	 sys_s_hi_timer_del(fan_motor_off_timer);
		 fan_motor_off_timer=0;
 }


 void  fan_motor_1ms_timer(void)
 	{
               if(fan_motor_off_timer_cnt)
               {
               
                   if(--fan_motor_off_timer_cnt==0)
                   {
                   fan_motor_off_timeout();
                   }
                  rsp_fan_status();
               }


 }
 
 void fan_motor_sleep_off(u16 sec)
 {
	 fan_motor_off_timer_cnt=sec;
	 printf("-fan_motor_sleep_off sec=%d \n", sec);
	 
	 fan_uart_cmd(SLAVE_FAN_MOTOR_COUNTDOWN,fan_motor_off_timer_cnt/60);
	 
	 rsp_fan_status();
	 if(fan_motor_off_timer==0)
	 fan_motor_off_timer=sys_s_hi_timer_add(NULL,fan_motor_1ms_timer,1000);

 }
 
  u16  user_fan_motor_uart_handle(u8 command, u8 *CmdData,u8 len)
   {
	u16 app_cmd=0x2000+command;
	
	switch(app_cmd)
	   {
		  case SLAVE_FAN_MOTOR_ON_OFF:
			  FanMotorContrl.fan_motor_on_off=CmdData[0] ;
		 break;
		  
		  case SLAVE_FAN_MOTOR_SPEED:
			  printf("fan_speed=%d\n",CmdData[0]);
			  FanMotorContrl.fan_motor_speed=CmdData[0];
		  break;
		  
		  case SLAVE_FAN_MOTOR_MODE:
			  printf("fan_mode=%d\n",CmdData[0]);
			  FanMotorContrl.fan_motor_mode=CmdData[0];
		  break;
		  case SLAVE_FAN_MOTOR_COUNTDOWN:
			fan_motor_off_timer_cnt=CmdData[0]*60;
			 printf("music_countdown=%d\n",fan_motor_off_timer_cnt);
		  break;
		case	SLAVE_FAN_FanSwing_on_off:
			FanMotorContrl.fan_swing_on_off=CmdData[0];    
			printf("fan_swing_on_off=%d\n",FanMotorContrl.fan_swing_on_off);	
		 break;
 
		  }
   
  
           rsp_fan_status();
	return 0;
   }






 u16  user_fan_motor_data_handle(u16 command, u8 *CmdData,u8 len)
 {
	 u8 ret = BLE_PARSE_SUCCESS;
  switch(command)
	 {

		case SLAVE_FAN_MOTOR_ON_OFF:
			
			FanMotorContrl.fan_motor_on_off=CmdData[0] ;
			printf("fan_motor_on_off=%d\n",FanMotorContrl.fan_motor_on_off);
		
		       fan_uart_cmd(SLAVE_FAN_MOTOR_ON_OFF,FanMotorContrl.fan_motor_on_off);
		
		break;
		
		case SLAVE_FAN_MOTOR_SPEED:
			printf("fan_speed=%d\n",CmdData[0]);
			FanMotorContrl.fan_motor_speed=CmdData[0]*255/100;
			fan_uart_cmd(SLAVE_FAN_MOTOR_SPEED,FanMotorContrl.fan_motor_speed);
			
		break;
		
		case SLAVE_FAN_MOTOR_MODE:
			printf("fan_mode=%d\n",CmdData[0]);
		    FanMotorContrl.fan_motor_mode=CmdData[0];
		
		fan_uart_cmd(SLAVE_FAN_MOTOR_MODE,FanMotorContrl.fan_motor_mode);
		

		break;
		case SLAVE_FAN_MOTOR_COUNTDOWN:
		  fan_motor_off_timer_cnt=(CmdData[0]<<8) + CmdData[1];
		  //fan_uart_cmd(SLAVE_FAN_MOTOR_COUNTDOWN,fan_motor_off_timer_cnt/60); //BZ FR902_UART_69D			
		  fan_motor_sleep_off(fan_motor_off_timer_cnt);

		   printf("music_countdown=%d\n",fan_motor_off_timer_cnt);
		break;
              case    SLAVE_FAN_FanSwing_on_off:
		  FanMotorContrl.fan_swing_on_off=CmdData[0];	 
		  
		  printf("fan_swing_on_off=%d\n",FanMotorContrl.fan_swing_on_off);
	          fan_uart_cmd(SLAVE_FAN_FanSwing_on_off,FanMotorContrl.fan_swing_on_off);
	

		   break;

	       case   SLAVE_GET_FAN_MOTOR_STATUS:
		        rsp_fan_status();
			break;

	 	}
 

  return BLE_PARSE_SUCCESS;
 }

 



#endif

