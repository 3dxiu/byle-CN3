#include "app_config.h"
#include "cpu.h"
#include "common/app_common.h"
#include "usb/host/usb_host.h"
#include "timer.h"
#include "app_action.h"
#include "btstack/avctp_user.h"
#include "tone_player.h"
#include "key_event_deal.h"
#include "app_task.h"
#include "byle_msg.h"

#include "byle_include.h"



#if  SW_RTC_CLK_EN
type_alarm_ctl alarm_ctl;
 type_t_time t_time;
 u8   save_alarm_ctl_cnt=0;
bool   rtc_alarm_flag=0;
#define ALARM_RING_MAX 50
volatile u16 sw_alarm_ring_cnt = 0;

 const u8 day_per_month[12] = {
    31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31
};
extern int bt_tone_play_index(u8 index, u8 preemption, void *priv);


void alarm_write_info(void)
{
	puts("alarm save_info\n");
	syscfg_write(VM_SW_RTC_TRIM, &alarm_ctl,sizeof(type_alarm_ctl));



	
}

void alarm_read_info(void)
{
    int ret = 0;
   ret=syscfg_read(VM_SW_RTC_TRIM, &alarm_ctl,sizeof(type_alarm_ctl));
    if (ret !=sizeof(type_alarm_ctl))
    {
        puts("alarm_ctl is null\n");
        memset(&alarm_ctl,0x00,sizeof(type_alarm_ctl));
	
    }
else
        {
        	     for(u8 i= 0;i<ALARM_NUM;i++){
        	
        			printf("alarm%d on:%d  -----wday:%x  hour:%d  min:%d\n",i,alarm_ctl.alarm[i].aswitch,alarm_ctl.alarm[i].wday, alarm_ctl.alarm[i].hour, alarm_ctl.alarm[i].min);
             	}
        }

}
void init_rtc_time(void)
{
  memset(&t_time, 0, sizeof(t_time));
  t_time.year = 20;
  t_time.month = 11;
  t_time.day = 1;
  t_time.hour = 8;
  t_time.minute = 59;
  t_time.second = 40;
  t_time.wday = BIT(0);
  t_time.timer_sync_flag=0;
  alarm_read_info();


sys_hi_timer_add(NULL, alarm_time_check, 1000);
}
//-------------------------------------------------------


void update_rtc_time(u8 *buf)
{
    memset(&t_time, 0, sizeof(t_time));
    t_time.year = buf[0];
    t_time.month = buf[1];
    t_time.day = buf[2];
    t_time.hour = buf[3];
    t_time.minute = buf[4];
    t_time.wday = buf[5];

    t_time.second = buf[6];

   // printf("<(%d,%d,%d,%d)>\n",t_time.second,t_time.minute,t_time.hour,t_time.day);
}
//-------------------------------------------------------
//???????????
u8 get_month_day(void)
{
    u8 ajust = 0;
    if (t_time.month == 2 && t_time.year % 4 == 0) {
        ajust = 1;
    }
    return (day_per_month[t_time.month-1] + ajust);
}

void MusicAlarmOnRetCurrentStatus(void)
{

  u8 BLE_data[2];
	BLE_data[0] = alarm_ctl.alarm[5].hour;
	BLE_data[1] = alarm_ctl.alarm[5].min;
	
#if BYLE_APP_ENABLE
	user_ble_send_packege(SLAVE_RETURN_MUSIC_ALARM_ON, BLE_data, 2,0);
#endif
}
void MusicAlarmOffRetCurrentStatus(void)
{
  u8  BLE_data[2];
	BLE_data[0] = alarm_ctl.alarm[6].hour;
	BLE_data[1] = alarm_ctl.alarm[6].min;
	
#if BYLE_APP_ENABLE
	user_ble_send_packege(SLAVE_RETURN_MUSIC_ALARM_OFF, BLE_data, 2,0);
#endif
}
//-------------------------------------------------------



void sw_alarm_ring_cnt_clear(void)
{
    sw_alarm_ring_cnt = 0;
}

bool CanselAlarm(void)
{
if(sw_alarm_ring_cnt)
{
    printf("ALARM_STOP !!!\n");
    sw_alarm_ring_cnt_clear();
	if (tone_get_status())
 tone_play_stop();//	tone_play_stop_by_path(tone_table[IDEX_TONE_RING]);
	return 1;
}
	return 0;

}

bool CanselAllTimer(void)
{
bool set=0;
	for(u8 i=0;i<3;i++)
	{
             if(alarm_ctl.alarm[i].aswitch)
			 set=1;
		alarm_ctl.alarm[i].aswitch=0;
	}
		return set;

}

static void  sw_alarm_ring_play(void *p)
{
    struct application *cur;
    if (sw_alarm_ring_cnt > 0) {
      /*  u8 app = app_get_curr_task();
        if (app != APP_RTC_TASK) {
            alarm_stop();
            return;
        }*/

        if (!tone_get_status()) {
                  printf("__alarm_ring_play-- \n");
		     //   tone_play_with_callback_by_name(tone_table[IDEX_TONE_RING], 1, NULL, NULL);
             // tone_play(TONE_SIN_NORMAL, 1);
         tone_play_by_path(tone_table[IDEX_TONE_RING], 1);
            sw_alarm_ring_cnt--;
            sys_timeout_add(NULL, sw_alarm_ring_play, 500);
        } else {
            sys_timeout_add(NULL, sw_alarm_ring_play, 500);
        }
    }
}

void sw_alarm_ring_start()
{
    if (sw_alarm_ring_cnt == 0) {
        sw_alarm_ring_cnt = ALARM_RING_MAX;
                     				printf("alarm_ring_start-- \n");
                                          #if TCFG_USER_BT_CLASSIC_ENABLE
                                        if(BT_STATUS_PLAYING_MUSIC == get_bt_connect_status())
                     			{
                     				printf("--send bt pp-- \n");
		                            user_send_cmd_prepare(USER_CTRL_AVCTP_OPID_PAUSE, 0, NULL);
                     			}
					#endif
                                     sys_timeout_add(NULL, sw_alarm_ring_play, 500);
    }
}

static void  tone_play_end_callback(void *priv, int flag)
{
    int index = (int)priv;



    switch (index) {
    case IDEX_TONE_RING:

                  printf("__alarm_ring_play--end \n");
		
        break;
    }
}
//void playtone(void)
//{
       // tone_play_with_callback_by_name(tone_table[IDEX_TONE_RING], 1, NULL, NULL);

//}
void updata_to_app(void)
{
#if BYLE_APP_ENABLE
	 u8 cmd_rsp_buffer[64];

   /*   cmd_rsp_buffer[0] = alarm_ctl.alarm[3].aswitch;
	cmd_rsp_buffer[1] = alarm_ctl.alarm[3].hour;
	cmd_rsp_buffer[2] = alarm_ctl.alarm[3].min;
	cmd_rsp_buffer[3] = alarm_ctl.alarm[4].hour;
	cmd_rsp_buffer[4] = alarm_ctl.alarm[4].min;
	cmd_rsp_buffer[5] = alarm_ctl.alarm[3].wday;
	cmd_rsp_buffer[6] = alarm_ctl.alarm[4].wday;
	cmd_rsp_buffer[7] = alarm_ctl.alarm[4].aswitch;
     user_ble_send_packege(SLAVE_GET_LED_TIME, cmd_rsp_buffer, 8 ,1);*/

	memcpy(cmd_rsp_buffer,&alarm_ctl,sizeof(alarm_ctl));
	user_ble_send_packege(SLAVE_GET_ALL_SET_TIME, cmd_rsp_buffer, sizeof(alarm_ctl) ,0);
	#endif
}
void alarm_time_check(void *priv)
{
  u8 month_day;
  t_time.second++;
  if(t_time.second>59){
    t_time.minute ++;
    t_time.second =0;
  }
  if(save_alarm_ctl_cnt)
  	{
         if(--save_alarm_ctl_cnt==0)
         	{
                   alarm_write_info();
         	}
  	}
  if(t_time.minute>59){
    t_time.minute=0;
    t_time.hour++;
   #ifdef TUYA_WIFI
   mcu_get_system_time();
     #endif
  }
  if(t_time.hour>23){
    t_time.hour=0;
    t_time.day++;
      t_time.wday <<=1;
    if(t_time.wday ==BIT(7))
       t_time.wday=1;

  }
   month_day =get_month_day();
   if(t_time.day > month_day){
      t_time.day = 1;
      t_time.month++;
   }
  if(t_time.month>12){
    t_time.month = 1;
    t_time.year++;
  }
  if(t_time.year > 99) {
     t_time.year=0;
  }
//printf("(%d,%d,%d,%d,%d,%d)\n",t_time.second,t_time.minute,t_time.hour,t_time.day,t_time.month,t_time.wday);
//  if(t_time.minute>0||(t_time.second==5&&t_time.minute==0))
  	//{
    //  if (tone_get_status() == 0)
	  	//{
               //   printf("__alarm_ring_play-- \n");
			///	 sys_timeout_add( 0, playtone,500);

			//  sw_alarm_ring_start();
			//	  if(APP_RTC_TASK!=app_get_curr_task())
	         //  app_task_switch_to(APP_RTC_TASK);
		    //   tone_play_with_callback_by_name(TONE_SIN_NORMAL, 1, tone_play_end_callback, (void *)IDEX_TONE_RING);

		//   tone_play(TONE_SIN_NORMAL, 1);
              //tone_play_by_path(tone_table[IDEX_TONE_POWER_ON], 1);

       	//}
  	//}
if(led_off_timer_cnt)
	   led_off_timer_cnt--;
if(t_time.second >1||t_time.timer_sync_flag==0)
	return;





  for(u8 i=0;i<3;i++)
  {
    if(alarm_ctl.alarm[i].aswitch)
	{
        if(((t_time.wday & alarm_ctl.alarm[i].wday)==t_time.wday)|| (alarm_ctl.alarm[i].wday ==0))
		{ //0:?????
            if((alarm_ctl.alarm[i].hour== t_time.hour)&& (alarm_ctl.alarm[i].min== t_time.minute)&& (t_time.second < 2))
			{
			if(alarm_ctl.alarm[i].wday==0)
					{
					alarm_ctl.alarm[i].aswitch=0;	
					updata_to_app();
					}
		         sw_alarm_ring_start();
              	return;
            }
           if((alarm_ctl.alarm[i].hour== t_time.hour)&& (alarm_ctl.alarm[i].min+1== t_time.minute)&& (t_time.second < 2))
           	{
			sw_alarm_ring_cnt_clear();
		//	CanselAlarm();
           	}
        }

    }

  }
  for(u8 i=3;i<ALARM_NUM;i++)
  	{
    if(alarm_ctl.alarm[i].aswitch){
        if(((t_time.wday & alarm_ctl.alarm[i].wday)==t_time.wday)|| (alarm_ctl.alarm[i].wday ==0)){ //0:?????
            if((alarm_ctl.alarm[i].hour== t_time.hour)&& (alarm_ctl.alarm[i].min== t_time.minute)&& (t_time.second ==0))
				{
					if(alarm_ctl.alarm[i].wday==0)
						{
			            alarm_ctl.alarm[i].aswitch=0;	
						updata_to_app();
						}

					if(i==3)
					{
                          
			        led_on_off(1);

					}
					else if(i==4)
					{
					
					led_on_off(0);
									 
					}
					else if(i==5)
					{
                                      #if TCFG_USER_BT_CLASSIC_ENABLE

					   if(APP_BT_TASK==app_get_curr_task())
					 	{
           		                         if(BT_STATUS_PLAYING_MUSIC != get_bt_connect_status())
                                			{
           		                           user_send_cmd_prepare(USER_CTRL_AVCTP_OPID_PLAY, 0, NULL);
                                			}
					 	}
					   #endif
                                        MusicAlarmOnRetCurrentStatus();
                                        printf("music on :%d\n",i);
					     return;
					}
				else if(i==6)
					{
			
					if(gVar.is_audio_on)
						{
						app_task_put_key_msg(KEY_MUSIC_PP,0);
						}
	 	                   MusicAlarmOffRetCurrentStatus();
                                 printf("music off :%d\n",i);
					}
			#if defined(FAN_MOTOR)||defined(FAN_APP_UART_CMD_EN)
			else if(i==7)
					{
		
		                         fan_motor_off_timeout();
                                         printf("fan_motor_off_timeout off :%d\n",i);
					}
			else if(i==8)
							{
				
							 fan_motor_on_timeout();
							 printf("fan_motor_on_timeout  :%d\n",i);
							}

			
                        #endif
#if  BYLE_IR_EMITTER_ENABLE
			else if(i==9)
					{
		
		                         ac_off_timeout();
                                         printf("ac_off_timeout off :%d\n",i);
					}
			else if(i==10)
							{
				
							 ac_on_timeout();
							 printf("ac_on_timeout  :%d\n",i);
							}

			
                        #endif	
                             alarm_ctl.cur=i;



                           }
                        }

               }
  	}


}
//-------------------------------------------------------
void update_alarm_time(u8 *buf)
{
  alarm_ctl.use= buf[0];
  if(alarm_ctl.use >ALARM_NUM)
    alarm_ctl.use = ALARM_NUM;

  alarm_ctl.alarm[buf[0]-1].aswitch=  buf[1];
//  alarm_ctl.alarm[buf[0]-1].poweron= buf[2];
  alarm_ctl.alarm[buf[0]-1].hour =   buf[3];
  alarm_ctl.alarm[buf[0]-1].min =    buf[4];
  alarm_ctl.alarm[buf[0]-1].wday =   buf[5];
  //printf("(%d,%d,%d,%d,%d)\n",alarm_ctl.use,alarm_ctl.alarm[buf[0]-1].min,alarm_ctl.alarm[buf[0]-1].hour,alarm_ctl.alarm[buf[0]-1].aswitch,alarm_ctl.alarm[buf[0]-1].wday);
}

//-------------------------------------------------------
void delet_alarm(u8 *buf){
    memset((u8*)&alarm_ctl.alarm[buf[0]-1],0,sizeof(alarm_ctl.alarm[buf[0]-1]));
     alarm_ctl.alarm[buf[0]-1].wday = 0x80;
    if(alarm_ctl.use >1){
      for(u8 i=0;i<alarm_ctl.use;i++){
          if(buf[0] <alarm_ctl.use-i){
             memcpy((u8*)&alarm_ctl.alarm[buf[0]-1+i],(u8*)&alarm_ctl.alarm[buf[0]+i],sizeof(alarm_ctl.alarm[buf[0]+i]));
          }
      }
      memset((u8*)&alarm_ctl.alarm[alarm_ctl.use-1],0,sizeof(alarm_ctl.alarm[alarm_ctl.use-1]));
      alarm_ctl.alarm[alarm_ctl.use-1].wday = 0x80;
    }
    if(alarm_ctl.use)
      alarm_ctl.use--;
}
//-------------------------------------------------------
void notify_alarm_time(void){

    u8 buf[7];
    u8 alarm_no_use=0;

    for(u8 i=0;i<ALARM_NUM;i++){
        if(alarm_ctl.alarm[i].hour==0 && alarm_ctl.alarm[i].min==0
           && alarm_ctl.alarm[i].wday==0x80 && alarm_ctl.alarm[i].aswitch==0){
           alarm_no_use |= BIT(i);
        }
    }
    for(u8 i=0;i <ALARM_NUM;i++){
        if(!(alarm_no_use & BIT(i))){
              buf[0]=0x01;
              buf[1]=i+1;
              buf[2]= alarm_ctl.alarm[i].aswitch;
              buf[4]= alarm_ctl.alarm[i].hour;
              buf[5]=alarm_ctl.alarm[i].min;
              buf[6]=alarm_ctl.alarm[i].wday;
          //     ble_spp_tx_app(buf,sizeof(buf),INDEX_ALARM);

        }
    }

}




u16 user_ble_clock_data_handle(u16        Cmd ,u8* CmdData, u8 datalen)
{
	u16 ret = BLE_PARSE_SUCCESS;

    u8   cmd_rsp_buffer[128];
	printf("timer BLE CMD==%x\r\n",Cmd);
       if(Cmd>=SLAVE_SET_ALARM_TIME&&Cmd<=SLAVE_DISABLE_FAN_OFF_TIME)
	save_alarm_ctl_cnt=2;
    switch(Cmd)
    {
		case SLAVE_GET_ALL_SET_TIME:

			memcpy(cmd_rsp_buffer,&alarm_ctl,sizeof(alarm_ctl));
			user_ble_send_packege(SLAVE_GET_ALL_SET_TIME, cmd_rsp_buffer, sizeof(alarm_ctl) ,0);

		break;
    		case SLAVE_SET_ALL_SET_TIME:

			memcpy(&alarm_ctl,CmdData,datalen);
			ResponseCommand(SLAVE_SET_TIME, cmd_rsp_buffer, 0);

		break;

		case SLAVE_SET_TIME:
		printf("SLAVE_SET_TIME =  H%d: M%d: S%d\r\n",CmdData[0] ,CmdData[1],CmdData[2]);
		t_time.hour=CmdData[0] ;
		t_time.minute=CmdData[1] ;
		if(datalen>=3)
		t_time.second=CmdData[2] ;

		if(datalen>3)
		{
		t_time.year=(CmdData[3]<<8)+CmdData[4];
		t_time.month=CmdData[5];
		t_time.day=CmdData[6];
		t_time.wday=BIT(CmdData[7]);
		printf("(SLAVE_GET_TIME:%d,%d,%d,%d,%d,%d,%d)\n",t_time.year,t_time.month,t_time.day,t_time.wday,t_time.hour,t_time.minute,t_time.second);
		}
		t_time.timer_sync_flag=1;

		ResponseCommand(SLAVE_SET_TIME, cmd_rsp_buffer, 0);
		//  CanselAlarm();
		break;


 case SLAVE_GET_TIME:

	cmd_rsp_buffer[0] = t_time.hour;
	cmd_rsp_buffer[1] = t_time.minute;
	cmd_rsp_buffer[2] = t_time.second;

	cmd_rsp_buffer[3] = HIBYTE(t_time.year);
	cmd_rsp_buffer[4] = LOBYTE(t_time.year);;
	cmd_rsp_buffer[5] =t_time.month;
	cmd_rsp_buffer[6] = t_time.day;
	cmd_rsp_buffer[7] = t_time.wday;



/*
    t_time.year=(CmdData[2]<<8)+CmdData[3];
      t_time.month=CmdData[4];
     t_time.day=CmdData[5];
     t_time.hour=CmdData[6] ;
     t_time.minute=CmdData[7] ;
     t_time.second=CmdData[8] ;*/
	//	printf("SLAVE_GET_TIME =  H%d: M%d: S%d\r\n", t_time.year, t_time.month , t_time.Date,t_time.hour, t_time.minute, t_time.second);
   printf("(SLAVE_GET_TIME:%d,%d,%d,%d,%d,%d)\n",t_time.second,t_time.minute,t_time.hour,t_time.day,t_time.month,t_time.wday);

    //
    ResponseCommand(SLAVE_GET_TIME, cmd_rsp_buffer, 8);
     //  CanselAlarm();
        break;

 case SLAVE_ENABLE_ALARM:
		printf("SLAVE_ENABLE_ALARM\r\n");
    alarm_ctl.alarm[0].aswitch=1;


        ResponseCommand(SLAVE_ENABLE_ALARM, cmd_rsp_buffer, 0);
      CanselAlarm();
        break;

 case SLAVE_GET_ALARM_TIME:
			printf("SLAVE_GET_ALARM_TIME\r\n");

	cmd_rsp_buffer[0] = alarm_ctl.alarm[0].wday;
	cmd_rsp_buffer[1] = 20;
	cmd_rsp_buffer[2] =t_time.year;
	cmd_rsp_buffer[3] = t_time.month;
	cmd_rsp_buffer[4] = t_time.day;
	cmd_rsp_buffer[5] = t_time.wday;
	cmd_rsp_buffer[6] = alarm_ctl.alarm[0].hour;
	cmd_rsp_buffer[7] = alarm_ctl.alarm[0].min;
	cmd_rsp_buffer[8] = 0;
	cmd_rsp_buffer[9] = alarm_ctl.alarm[0].aswitch;
          ResponseCommand(SLAVE_GET_ALARM_TIME, cmd_rsp_buffer, 10);
        break;




 case SLAVE_DISABLE_ALARM:
		printf("SLAVE_DISABLE_ALARM\r\n");
    alarm_ctl.alarm[0].aswitch=0;

        ResponseCommand(SLAVE_DISABLE_ALARM, cmd_rsp_buffer, 0);
       CanselAlarm();

        break;


 case SLAVE_SET_ALARM_TIME:
	printf("SLAVE_SET_ALARM_TIME=%d:%d\r\n",CmdData[0] ,CmdData[1]);
    alarm_ctl.alarm[0].hour=CmdData[0] ;
    alarm_ctl.alarm[0].min=CmdData[1] ;
	if(datalen>=2)
	  alarm_ctl.alarm[0].wday=CmdData[2] ;
	else
		alarm_ctl.alarm[0].wday=0x7f;

		alarm_ctl.alarm[0].aswitch=1;

        ResponseCommand(SLAVE_SET_ALARM_TIME, cmd_rsp_buffer, 0);


        break;

 case SLAVE_GET_ALARM2_TIME:

		//	printf("SLAVE_GET_ALARM2_TIME\r\n");
	cmd_rsp_buffer[0] = alarm_ctl.alarm[1].wday;
	cmd_rsp_buffer[1] = 20;
	cmd_rsp_buffer[2] =t_time.year;
	cmd_rsp_buffer[3] = t_time.month;
	cmd_rsp_buffer[4] = t_time.day;
	cmd_rsp_buffer[5] = t_time.wday;
	cmd_rsp_buffer[6] = alarm_ctl.alarm[1].hour;
	cmd_rsp_buffer[7] = alarm_ctl.alarm[1].min;
	cmd_rsp_buffer[8] = 0;
	cmd_rsp_buffer[9] = alarm_ctl.alarm[1].aswitch;
          ResponseCommand(SLAVE_GET_ALARM2_TIME, cmd_rsp_buffer, 10);
        break;



 case SLAVE_ENABLE_ALARM2:
	//	printf("SLAVE_ENABLE_ALARM2\r\n");
   alarm_ctl.alarm[1].aswitch=1;

        ResponseCommand(SLAVE_ENABLE_ALARM2, cmd_rsp_buffer, 0);


        break;

 case SLAVE_DISABLE_ALARM2:
      CanselAlarm();
	//	printf("SLAVE_DISABLE_ALARM2\r\n");
   alarm_ctl.alarm[1].aswitch=0;

        ResponseCommand(SLAVE_DISABLE_ALARM2, cmd_rsp_buffer, 0);


        break;


 case SLAVE_SET_ALARM2_TIME:
	printf("SLAVE_SET_ALARM_TIME2=%d:%d\r\n",CmdData[0] ,CmdData[1]);
   alarm_ctl.alarm[1].hour=CmdData[0] ;
    alarm_ctl.alarm[1].min=CmdData[1] ;
		alarm_ctl.alarm[1].aswitch=1;
     if(datalen>=2)
       alarm_ctl.alarm[1].wday=CmdData[2] ;
 else
	 alarm_ctl.alarm[1].wday=0x7f;

        ResponseCommand(SLAVE_SET_ALARM2_TIME, cmd_rsp_buffer, 0);

        break;
case SLAVE_ENABLE_ALARM3:
		//printf("SLAVE_ENABLE_ALARM3\r\n");
   alarm_ctl.alarm[2].aswitch=1;

        ResponseCommand(SLAVE_ENABLE_ALARM3, cmd_rsp_buffer, 0);


        break;

 case SLAVE_DISABLE_ALARM3:
      CanselAlarm();
	//printf("SLAVE_DISABLE_ALARM3\r\n");
   alarm_ctl.alarm[2].aswitch=0;

        ResponseCommand(SLAVE_DISABLE_ALARM3, cmd_rsp_buffer, 0);


        break;


 case SLAVE_SET_ALARM3_TIME:
		printf("SLAVE_SET_ALARM_TIME3=%d:%d\r\n",CmdData[0] ,CmdData[1]);
   alarm_ctl.alarm[2].hour=CmdData[0] ;
    alarm_ctl.alarm[2].min=CmdData[1] ;
		alarm_ctl.alarm[2].aswitch=1;
		if(datalen>=2)
		  alarm_ctl.alarm[2].wday=CmdData[2] ;
                else
		alarm_ctl.alarm[2].wday=0x7f;
				
        ResponseCommand(SLAVE_SET_ALARM3_TIME, cmd_rsp_buffer, 0);


        break;

 case SLAVE_GET_ALARM3_TIME:
	//	printf("SLAVE_GET_ALARM3_TIME\r\n");

	cmd_rsp_buffer[0] = alarm_ctl.alarm[2].wday;
	cmd_rsp_buffer[1] = 20;
	cmd_rsp_buffer[2] =t_time.year;
	cmd_rsp_buffer[3] = t_time.month;
	cmd_rsp_buffer[4] = t_time.day;
	cmd_rsp_buffer[5] = t_time.wday;
	cmd_rsp_buffer[6] = alarm_ctl.alarm[2].hour;
	cmd_rsp_buffer[7] = alarm_ctl.alarm[2].min;
	cmd_rsp_buffer[8] = 0;
	cmd_rsp_buffer[9] = alarm_ctl.alarm[2].aswitch;
       ResponseCommand(SLAVE_GET_ALARM3_TIME, cmd_rsp_buffer, 10);

        break;


 case SLAVE_ENABLE_MUISIC_ON_TIME:
printf("SLAVE_ENABLE_MUISIC_TIME\r\n");
 alarm_ctl.alarm[5].aswitch=1;
#if(BYLE_APP_TYPE==ILINK_APP)
 alarm_ctl.alarm[6].aswitch=1;
#endif
        ResponseCommand(SLAVE_ENABLE_MUISIC_ON_TIME, cmd_rsp_buffer, 0);


        break;

 case SLAVE_DISABLE_MUISIC_ON_TIME:
		printf("SLAVE_DISABLE_MUISIC_TIME\r\n");
 alarm_ctl.alarm[5].aswitch=0;
#if(BYLE_APP_TYPE==ILINK_APP)
 alarm_ctl.alarm[6].aswitch=0;
#endif
        ResponseCommand(SLAVE_DISABLE_MUISIC_ON_TIME, cmd_rsp_buffer, 0);


        break;

  case SLAVE_ENABLE_MUISIC_OFF_TIME:
printf("SLAVE_ENABLE_MUISIC_TIME\r\n");
  alarm_ctl.alarm[6].aswitch=1;

		 ResponseCommand(SLAVE_ENABLE_MUISIC_OFF_TIME, cmd_rsp_buffer, 0);
 
 
		 break;
 
  case SLAVE_DISABLE_MUISIC_OFF_TIME:
		printf("SLAVE_DISABLE_MUISIC_TIME\r\n");
  alarm_ctl.alarm[6].aswitch=0;

		 ResponseCommand(SLAVE_DISABLE_MUISIC_OFF_TIME, cmd_rsp_buffer, 0);
 
 
		 break;




 case  SLAVE_GET_MUISIC_TIME:
		printf("SLAVE_GET_MUISIC_TIME\r\n");



      cmd_rsp_buffer[0] = alarm_ctl.alarm[5].aswitch;
	cmd_rsp_buffer[1] = alarm_ctl.alarm[5].hour;
	cmd_rsp_buffer[2] = alarm_ctl.alarm[5].min;
	cmd_rsp_buffer[3] = alarm_ctl.alarm[6].hour;
	cmd_rsp_buffer[4] = alarm_ctl.alarm[6].min;
	cmd_rsp_buffer[5] = alarm_ctl.alarm[5].wday;
	cmd_rsp_buffer[6] = alarm_ctl.alarm[6].wday;
	cmd_rsp_buffer[7] = alarm_ctl.alarm[6].aswitch;

        ResponseCommand(SLAVE_GET_MUISIC_TIME, cmd_rsp_buffer,8);

        break;


 case SLAVE_SET_MUISIC_ON_TIME:
		printf("SLAVE_SET_MUISIC_ON_TIME=%d:%d\r\n",CmdData[0] ,CmdData[1]);
            alarm_ctl.alarm[5].hour=CmdData[0] ;
           alarm_ctl.alarm[5].min=CmdData[1] ;
		if(datalen>=2)
		  alarm_ctl.alarm[5].wday=CmdData[2] ;
		else
			alarm_ctl.alarm[5].wday=0x7f;


        ResponseCommand(SLAVE_SET_MUISIC_ON_TIME, cmd_rsp_buffer, 0);


        break;

 case SLAVE_SET_MUISIC_OFF_TIME:
	printf("SLAVE_SET_MUISIC_ON_TIME=%d:%d\r\n",CmdData[0] ,CmdData[1]);
alarm_ctl.alarm[6].hour=CmdData[0] ;
alarm_ctl.alarm[6].min=CmdData[1] ;

		if(datalen>=2)
		  alarm_ctl.alarm[6].wday=CmdData[2] ;
		else
			alarm_ctl.alarm[6].wday=0x7f;

        ResponseCommand(SLAVE_SET_MUISIC_OFF_TIME, cmd_rsp_buffer, 0);


        break;


 case  SLAVE_GET_LED_TIME:

	//printf("SLAVE_GET_LED_TIME=%d\r\n",alarm_ctl.alarm[3].aswitch);

      cmd_rsp_buffer[0] = alarm_ctl.alarm[3].aswitch;
	cmd_rsp_buffer[1] = alarm_ctl.alarm[3].hour;
	cmd_rsp_buffer[2] = alarm_ctl.alarm[3].min;
	cmd_rsp_buffer[3] = alarm_ctl.alarm[4].hour;
	cmd_rsp_buffer[4] = alarm_ctl.alarm[4].min;
	cmd_rsp_buffer[5] = alarm_ctl.alarm[3].wday;
	cmd_rsp_buffer[6] = alarm_ctl.alarm[4].wday;
	cmd_rsp_buffer[7] = alarm_ctl.alarm[4].aswitch;

        ResponseCommand(SLAVE_GET_LED_TIME, cmd_rsp_buffer,8);

        break;

case SLAVE_ENABLE_LED_ON_TIME:
	//	printf("SLAVE_ENABLE_LED_TIMER\r\n");

       alarm_ctl.alarm[3].aswitch= 1;
	#if(BYLE_APP_TYPE==ILINK_APP||BYLE_APP_TYPE==BTLINK_APP)
       alarm_ctl.alarm[4].aswitch= 1;
       #endif

        ResponseCommand(SLAVE_ENABLE_LED_ON_TIME, cmd_rsp_buffer, 0);
	   
#ifdef BYUNIS_SWITCH
	   cmd_ok_set();
#endif

        break;

 case SLAVE_DISABLE_LED_ON_TIME:
	//	printf("SLAVE_DISABLE_LED_TIMER\r\n");
       alarm_ctl.alarm[3].aswitch= 0;
#if(BYLE_APP_TYPE==ILINK_APP||BYLE_APP_TYPE==BTLINK_APP)
       alarm_ctl.alarm[4].aswitch= 0;
#endif

        ResponseCommand(SLAVE_DISABLE_LED_ON_TIME, cmd_rsp_buffer, 0);

#ifdef BYUNIS_SWITCH
	   cmd_ok_set();
#endif

        break;

		
case SLAVE_ENABLE_LED_OFF_TIME:
			//	printf("SLAVE_ENABLE_LED_TIMER\r\n");
	 alarm_ctl.alarm[4].aswitch= 1;
	        ResponseCommand(SLAVE_ENABLE_LED_OFF_TIME, cmd_rsp_buffer, 0);
	#ifdef BYUNIS_SWITCH
	   cmd_ok_set();
            #endif
		break;
		
 case SLAVE_DISABLE_LED_OFF_TIME:
			//	printf("SLAVE_DISABLE_LED_TIMER\r\n");
	 alarm_ctl.alarm[4].aswitch= 0;
	ResponseCommand(SLAVE_DISABLE_LED_OFF_TIME, cmd_rsp_buffer, 0);
	#ifdef BYUNIS_SWITCH
	   cmd_ok_set();
#endif	
	break;


 case SLAVE_SET_LED_ON_TIME:
	//	printf("SLAVE_SET_LED_ON_TIME=%d:%d\r\n",CmdData[2] ,CmdData[3]);
      alarm_ctl.alarm[3].hour=CmdData[0] ;
     alarm_ctl.alarm[3].min=CmdData[1] ;
     if(datalen>=2)
       alarm_ctl.alarm[3].wday=CmdData[2] ;
	 else
		 alarm_ctl.alarm[3].wday=0x7f;

        ResponseCommand(SLAVE_SET_LED_ON_TIME, cmd_rsp_buffer, 0);
#ifdef BYUNIS_SWITCH
			   cmd_ok_set();
#endif


        break;

 case SLAVE_SET_LED_OFF_TIME:
		//printf("SLAVE_SET_LED_OFF_TIME=%d:%d\r\n",CmdData[2] ,CmdData[3]);
      alarm_ctl.alarm[4].hour=CmdData[0] ;
     alarm_ctl.alarm[4].min=CmdData[1] ;
     if(datalen>=2)
       alarm_ctl.alarm[4].wday=CmdData[2] ;
	 else
		 alarm_ctl.alarm[4].wday=0x7f;


        ResponseCommand(SLAVE_SET_LED_OFF_TIME, cmd_rsp_buffer, 0);
#ifdef BYUNIS_SWITCH
	   cmd_ok_set();
#endif


        break;

#if defined(FAN_MOTOR)||defined(FAN_APP_UART_CMD_EN)
case SLAVE_ENABLE_FAN_OFF_TIME:
	printf("SLAVE_ENABLE_FAN_OFF_TIME\r\n");
       alarm_ctl.alarm[7].aswitch= 1;
        ResponseCommand(SLAVE_SET_FAN_ON_TIME, cmd_rsp_buffer, 0);
        break;

 case SLAVE_DISABLE_FAN_OFF_TIME:
	  printf("SLAVE_DISABLE_FAN_OFF_TIME\r\n");
		alarm_ctl.alarm[7].aswitch= 0;
		 ResponseCommand(SLAVE_DISABLE_FAN_OFF_TIME, cmd_rsp_buffer, 0);
		 break;


 case SLAVE_ENABLE_FAN_ON_TIME:
	printf("SLAVE_ENABLE_FAN_ON_TIME\r\n");
       alarm_ctl.alarm[8].aswitch= 1;
        ResponseCommand(SLAVE_ENABLE_FAN_ON_TIME, cmd_rsp_buffer, 0);


        break;
case SLAVE_DISABLE_FAN_ON_TIME:
		 printf("SLAVE_DISABLE_FAN_ON_TIME\r\n");
	  alarm_ctl.alarm[8].aswitch= 0;
	  ResponseCommand(SLAVE_DISABLE_FAN_ON_TIME, cmd_rsp_buffer, 0);
	  break;


 case SLAVE_SET_FAN_ON_TIME:
		printf("SLAVE_SET_FAN_ON_TIME=%d:%d\r\n",CmdData[0] ,CmdData[1]);
      alarm_ctl.alarm[8].hour=CmdData[0] ;
     alarm_ctl.alarm[8].min=CmdData[1] ;
     if(datalen>=2)
       alarm_ctl.alarm[8].wday=CmdData[2] ;
	 else
		 alarm_ctl.alarm[8].wday=0x7f;


        ResponseCommand(SLAVE_SET_FAN_ON_TIME, cmd_rsp_buffer, 0);


        break;

 case SLAVE_SET_FAN_OFF_TIME:
	printf("SLAVE_SET_FAN_OFF_TIME=%d:%d\r\n",CmdData[0] ,CmdData[1]);
      alarm_ctl.alarm[7].hour=CmdData[0] ;
     alarm_ctl.alarm[7].min=CmdData[1] ;
     if(datalen>=2)
       alarm_ctl.alarm[7].wday=CmdData[2] ;
   else
	alarm_ctl.alarm[7].wday=0x7f;

        ResponseCommand(SLAVE_SET_FAN_OFF_TIME, cmd_rsp_buffer, 0);


        break;
case  SLAVE_GET_FAN_TIME:
		
		printf("SLAVE_GET_FAN_TIME=%d\r\n",alarm_ctl.alarm[7].aswitch);
		
		  cmd_rsp_buffer[0] = alarm_ctl.alarm[7].aswitch;
		   cmd_rsp_buffer[1] = alarm_ctl.alarm[7].hour;
		   cmd_rsp_buffer[2] = alarm_ctl.alarm[7].min;
		   cmd_rsp_buffer[3] = alarm_ctl.alarm[7].wday;
		   cmd_rsp_buffer[6] = alarm_ctl.alarm[8].aswitch;
		   cmd_rsp_buffer[4] = alarm_ctl.alarm[8].hour;
		   cmd_rsp_buffer[5] = alarm_ctl.alarm[8].min;
		   cmd_rsp_buffer[7] = alarm_ctl.alarm[8].wday;

		   
			   ResponseCommand(SLAVE_GET_FAN_TIME, cmd_rsp_buffer,8);
		
			   break;

#endif

#if  BYLE_IR_EMITTER_ENABLE
		case SLAVE_ENABLE_AC_OFF_TIME:
			printf("SLAVE_ENABLE_FAN_OFF_TIME\r\n");
			   alarm_ctl.alarm[9].aswitch= 1;
				ResponseCommand(SLAVE_SET_AC_ON_TIME, cmd_rsp_buffer, 0);
				break;
		
		 case SLAVE_DISABLE_AC_OFF_TIME:
			  printf("SLAVE_DISABLE_FAN_OFF_TIME\r\n");
				alarm_ctl.alarm[9].aswitch= 0;
				 ResponseCommand(SLAVE_DISABLE_AC_OFF_TIME, cmd_rsp_buffer, 0);
				 break;
		
		
		 case SLAVE_ENABLE_AC_ON_TIME:
			printf("SLAVE_ENABLE_FAN_ON_TIME\r\n");
			   alarm_ctl.alarm[10].aswitch= 1;
				ResponseCommand(SLAVE_ENABLE_AC_ON_TIME, cmd_rsp_buffer, 0);
		
		
				break;
		case SLAVE_DISABLE_AC_ON_TIME:
				 printf("SLAVE_DISABLE_FAN_ON_TIME\r\n");
			  alarm_ctl.alarm[10].aswitch= 0;
			  ResponseCommand(SLAVE_DISABLE_AC_ON_TIME, cmd_rsp_buffer, 0);
			  break;
		
		
		 case SLAVE_SET_AC_ON_TIME:
				printf("SLAVE_SET_FAN_ON_TIME=%d:%d\r\n",CmdData[0] ,CmdData[1]);
			  alarm_ctl.alarm[10].hour=CmdData[0] ;
			 alarm_ctl.alarm[10].min=CmdData[1] ;
			 if(datalen>=2)
			   alarm_ctl.alarm[10].wday=CmdData[2] ;
			 else
				 alarm_ctl.alarm[10].wday=0x7f;
		
		
				ResponseCommand(SLAVE_SET_AC_ON_TIME, cmd_rsp_buffer, 0);
		
		
				break;
		
		 case SLAVE_SET_AC_OFF_TIME:
			printf("SLAVE_SET_FAN_OFF_TIME=%d:%d\r\n",CmdData[0] ,CmdData[1]);
			  alarm_ctl.alarm[9].hour=CmdData[0] ;
			 alarm_ctl.alarm[9].min=CmdData[1] ;
			 if(datalen>=2)
			   alarm_ctl.alarm[9].wday=CmdData[2] ;
		   else
			alarm_ctl.alarm[9].wday=0x7f;
		
				ResponseCommand(SLAVE_SET_AC_OFF_TIME, cmd_rsp_buffer, 0);
		
		
				break;
		case  SLAVE_GET_AC_TIME:
				
				printf("SLAVE_GET_FAN_TIME=%d\r\n",alarm_ctl.alarm[9].aswitch);
				
				  cmd_rsp_buffer[0] = alarm_ctl.alarm[9].aswitch;
				   cmd_rsp_buffer[1] = alarm_ctl.alarm[9].hour;
				   cmd_rsp_buffer[2] = alarm_ctl.alarm[9].min;
				   cmd_rsp_buffer[3] = alarm_ctl.alarm[9].wday;
				   cmd_rsp_buffer[6] = alarm_ctl.alarm[10].aswitch;
				   cmd_rsp_buffer[4] = alarm_ctl.alarm[10].hour;
				   cmd_rsp_buffer[5] = alarm_ctl.alarm[10].min;
				   cmd_rsp_buffer[7] = alarm_ctl.alarm[10].wday;
		
				   
					   ResponseCommand(SLAVE_GET_AC_TIME, cmd_rsp_buffer,8);
				
					   break;
		
#endif
    	}
	return ret;

}


#endif

