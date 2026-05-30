#include "app_config.h"
#include "system/includes.h"
#include "media/includes.h"
#include "cpu.h"
#include "app_task.h"
#include "app_main.h"
#include "key_event_deal.h"
#include "btstack/avctp_user.h"
#include "common/app_common.h"
#include "classic/tws_api.h"
#include "ui/ui_common.h"
#include "media/includes.h"
#include <stdarg.h>
#include "ui/ui_style.h"
#include "asm/uart_dev.h"
#include "gpio.h"
#include "event.h"
#include "update.h"
#include "app_power_manage.h"
#include "audio_config.h"
#include "app_charge.h"
#include "bt_profile_cfg.h"
#include "bt_tws.h"
#include "key_driver.h"
#include "user_cfg.h"
#include "soundbox.h"
#include "dev_manager.h"
#include "btstack/avctp_user.h"
#include "app_task.h"
#include "application/audio_eq.h"
#include "media/file_decoder.h"
#include "audio_dec.h"
#include "byle_include.h"

static u8 msgdata[10];

void user_send_msg(int msg, uint8_t *data, uint8_t len)
{
    if (len){
		memcpy(msgdata,data,len);
	}
    struct sys_event e;
    e.type = SYS_USER_EVENT;
    e.u.msg.event = 0;
    e.u.msg.value = msg;
    sys_event_notify(&e);
}

u8 *get_user_msg_data(void)
{

      return msgdata;
}

 /**
  *  \brief   user_send_key_msg
  *  \note	  消息发??	各个任务里的按键消息处理
  *
  */
 void user_send_key_msg(u16 key_event)
 {
#ifdef byle_key_event_en
   struct sys_event e;
	 e.type = SYS_KEY_EVENT;
	 e.u.key.type = KEY_DRIVER_TYPE_USER;
	 e.u.key.event = key_event;
	 e.u.key.value = 0;
 kws_send_sys_event(&e);

#else
	 app_task_put_key_msg(key_event,0);
#endif
 }
  void user_send_key_vaule_msg(u16 key_event,int vaule)
  {
#ifdef byle_key_event_en
	struct sys_event e;
	  e.type = SYS_KEY_EVENT;
	  e.u.key.type = KEY_DRIVER_TYPE_USER;
	  e.u.key.event = key_event;
	  e.u.key.value = vaule;
  kws_send_sys_event(&e);

#else
	  app_task_put_key_msg(key_event,vaule);
#endif
  }


 /**
  *  \brief   user_volume_set
  *  \note	  设置音量接口
  *  \retval
  */
 void user_volume_set(bool flag)
 {



		 if (flag){
			 app_audio_volume_up(1);

		 }
		 else{
			 app_audio_volume_down(1);
		 }
#if TCFG_UI_ENABLE
	 UI_SHOW_MENU(MENU_MAIN_VOL, 2000, app_audio_get_volume(APP_AUDIO_CURRENT_STATE), NULL);
#endif

#if BYLE_APP_ENABLE
	 user_sync_soundbox_setting();
#endif
#if (defined(TCFG_DEC2TWS_ENABLE) && (TCFG_DEC2TWS_ENABLE))
	 printf("bt_tws_sync_volume f\n");
	 void bt_tws_sync_volume();
	 bt_tws_sync_volume(1);
#endif
 }

 const char *get_file_addr(const char *path)
 {
	 struct vfs_attr attr;
	 FILE *fp = NULL;
 
	 fp = fopen(path, "r"); 
	 
	 if (fp) {
		 printf("%s open succ",path);
	 } else {
		 printf("%s open fail!",path);
		  return 0;
	 }
	 //获取文件属性, fszie: 区域大小, sclust: 区域长度;
	 fget_attrs(fp, &attr); // malloc
	 fclose(fp);
	 return attr.sclust; // 空间起始地址
 }


#ifdef ADKEY_220K_DET

#ifndef ADKEY_220K_DET_VAULE
#define   ADKEY_220K_DET_VAULE  TCFG_ADKEY_VOLTAGE9
#endif
#if defined(ADKEY_MIC_DET_CHANNLE)
  bool MicDetonline = 0;
#endif
#if defined(ADKEY_LINEIN_DET_CHANNLE)
 bool LineDetonline = 0;
#endif

#ifndef AD_NOKEY
 #define AD_NOKEY    TCFG_ADKEY_VOLTAGE8
 #endif

 static u8 dev_online_cnt,dev_offline_cnt;

u16 check_adkey_detect(u16 ad_data)
{
     u16 ad_correction=ad_data;

			  if(ad_data>AD_NOKEY)
			  {

				 if(ad_data<ADKEY_220K_DET_VAULE)
				  {


				  if(dev_online_cnt<10)
				  	{
                				  if(++dev_online_cnt==10)
                					{

                                     #if defined(ADKEY_MIC_DET_CHANNLE)
                				if(MicDetonline==0)
                					{
                						  MicDetonline=1;
                						  printf("MicDetonline	in= %d \n", ad_data);
                					}
                			  #endif
                                                    #if defined(ADKEY_LINEIN_DET_CHANNLE)
                                                    
                                                    if(LineDetonline==0)
                                                    {
                                                    LineDetonline=1;
                                                    printf("LineDetonline  in= %d \n", ad_data); 
                                                    }
                                                    #endif
                					}
				  	}

				  dev_offline_cnt=0;
				  }
			  else
				{

				   if(dev_offline_cnt<10)
                  			{
                  				   if(++dev_offline_cnt==10)
                  					{
                  				 //   printf("ad_value222 = %d \n", ad_data);

                                      #if defined(ADKEY_MIC_DET_CHANNLE)
                  				if(MicDetonline)
                  					{
                  						  printf("MicDetonline out= %d \n", ad_data);
                  						  MicDetonline=0;
                  					}
                  			  #endif
					  #if defined(ADKEY_LINEIN_DET_CHANNLE)
                                           if(LineDetonline)
                                           {
                                           LineDetonline=0;
                                           printf("LineDetonline  out= %d \n", ad_data); 
                                           }
                  			  #endif

                  					}
				   	}
					dev_online_cnt=0;
				}

			  return 0x3ffL;
			  }
       if(dev_online_cnt)
	ad_correction=ad_data*(2200+R_UP)/2200;

	return ad_correction;
}

#endif


bool music_is_play(void)
 {
#if TCFG_APP_BT_EN&&TCFG_USER_BT_CLASSIC_ENABLE&&USER_SUPPORT_PROFILE_A2DP
  if (app_get_curr_task() == APP_BT_TASK&&(a2dp_get_status() != BT_MUSIC_STATUS_STARTING))
		  return false;
  else

              return true;
#endif


#if TCFG_APP_MUSIC_EN
      if(app_get_curr_task() == APP_MUSIC_TASK)
      	{
         	 if (file_dec_is_pause())
         	 {
         		 return false;
         	 }

			 return true;
      	}
#endif

 return false;

 }

 bool music_is_pause(void)
 {
#if TCFG_APP_MUSIC_EN

 if(app_get_curr_task() == APP_MUSIC_TASK)
      {
	 if (file_dec_is_pause())
	 {
		 return true;
	 }
   }
#endif

#if TCFG_APP_BT_EN
	  if (app_get_curr_task() == APP_BT_TASK&&BT_STATUS_PLAYING_MUSIC != get_bt_connect_status())
		  return true;
#endif

	 return true;
 }

 void user_exist_bt(void)
{
	gVar.bt_on_off=0;

#if TCFG_USER_BT_CLASSIC_ENABLE
    user_send_cmd_prepare(USER_CTRL_DISCONNECTION_HCI, 0, NULL);
    user_send_cmd_prepare(USER_CTRL_WRITE_SCAN_DISABLE, 0, NULL);
    user_send_cmd_prepare(USER_CTRL_WRITE_CONN_DISABLE, 0, NULL);
#endif

#if TCFG_USER_BLE_ENABLE
    bt_ble_exit();
#endif

}

void user_resume_bt(void)
{
#if TCFG_USER_BT_CLASSIC_ENABLE
   gVar.bt_on_off=1;
   user_send_cmd_prepare(USER_CTRL_WRITE_SCAN_ENABLE, 0, NULL);
  user_send_cmd_prepare(USER_CTRL_WRITE_CONN_ENABLE, 0, NULL);
  user_send_cmd_prepare(USER_CTRL_START_CONNEC_VIA_ADDR_MANUALLY, 0, NULL);
  #endif

#if TCFG_USER_BLE_ENABLE
	bt_ble_init();
#endif

}

  static void delete_char(char *str, char c)
  {
  u16 i, j;

  for(i = 0, j = 0; str[i] != '\0'; i++)
		   {

				 if(str[i] != c)

				 {
				 str[j] = str[i];

				 j++;

				 }

		   }
  str[j] = '\0';

  }

 #if (TCFG_RTC_ENABLE||SW_RTC_CLK_EN)
  void phone_set_time(char *data, u16 len)
	 {
   struct sys_time p;


   // char *data = "13/07/04,15:04:23";

   delete_char(data,' ');
   delete_char(data,',');
   delete_char(data,'/');
   delete_char(data,':');

   p.year=2000+(data[0]-'0')*10+(data[1]-'0');
   p.month=(data[2]-'0')*10+(data[3]-'0');
   p.day=(data[4]-'0')*10+(data[5]-'0');
   p.hour=(data[6]-'0')*10+(data[7]-'0');
   p.min=(data[8]-'0')*10+(data[9]-'0');
   p.sec=(data[10]-'0')*10+(data[11]-'0');


  //  sscanf(data , "%2d/%2d/%2d,%2d:%2d:%2d", &p.year, &p.month, &p.day,  &p.hour,  &p.min,  &p.sec);
   //  p.year+=2000;
	 byle_rtc_update_time(&p);

	 }

  void android_phone_set_time(char *data, u16 len)
	 {
   struct sys_time p;


   // map_get_time_data：20240118T195514+0800

   delete_char(data,' ');
   delete_char(data,'T');
   delete_char(data,'+');
 //   delete_char(data,':');

   p.year=2000+(data[2]-'0')*10+(data[3]-'0');
   p.month=(data[4]-'0')*10+(data[5]-'0');
   p.day=(data[6]-'0')*10+(data[7]-'0');
   p.hour=(data[8]-'0')*10+(data[9]-'0');
   p.min=(data[10]-'0')*10+(data[11]-'0');
   p.sec=(data[12]-'0')*10+(data[13]-'0');


  //  sscanf(data , "%2d/%2d/%2d,%2d:%2d:%2d", &p.year, &p.month, &p.day,  &p.hour,  &p.min,  &p.sec);
   //  p.year+=2000;
	 byle_rtc_update_time(&p);

	 }

#endif

  void phone_date_and_time_feedback(char *data, u16 len)
 // void __attribute__((weak)) phone_date_and_time_feedback(u8 *data, u16 len)
  {


  printf("phone_date_and_time??%s ",data);

 #if (TCFG_RTC_ENABLE||SW_RTC_CLK_EN)
  phone_set_time(data,len);
   #endif
  }


  void map_get_time_data(char *time,int status)
  {
   if(status == 0){
  printf("map_get_time_data：%s ",time);
  android_phone_set_time(time,0);
 }else {
 user_send_cmd_prepare(USER_CTRL_HFP_GET_PHONE_DATE_TIME,0,NULL);
 }
 }

 void bt_get_time_date(void *priv)
 {
#if USER_SUPPORT_PROFILE_MAP
  printf("bt_get_time_date ");
 // user_send_cmd_prepare(USER_CTRL_MAP_READ_TIME,0,NULL);
#endif


 }

 void bt_connet_delay_set(void *priv)
{

#ifdef HELLO_AH
 bt_connet_set_ah_to_ap_mode(0);
#endif
#ifdef BYLE_DEV_APP_EN
set_byle_dev_role(BYLE_ROLE_MASTER);
#endif
#if TCFG_APP_BT_EN&&(TCFG_RTC_ENABLE||SW_RTC_CLK_EN)
 bt_get_time_date(NULL);
#endif

}

void ble_connet_complete(void)
{

#if BYLE_APP_ENABLE
#if(TCFG_USER_BT_CLASSIC_ENABLE&&USER_SUPPORT_PROFILE_A2DP)
user_sync_soundbox_setting();
#endif
 sys_timeout_add(NULL, app_sync_online_device_setting, 200);
#endif

sys_hi_timeout_add(0, bt_connet_delay_set, 300);
}



#if TCFG_LRC_LYRICS_ENABLE
u16 get_bt_music_info_timer=0;
void get_bt_music_info(void *priv)
{
    printf("\n getmusic info\n");
    user_send_cmd_prepare(USER_CTRL_AVCTP_OPID_GET_MUSIC_INFO, 0, NULL);
	
}
#endif

 u8 is_bt_connet(void)
{
 if (get_bt_connect_status()>=BT_STATUS_CONNECTING) 
 	{
	return 1;
       } 

   
   return 0;
}

void a2dp_connet_complete(void)
{
#if  ADV_BLE_KEY_ENABLE
         set_ble_key_filter_time(7,5);//  set_ble_key_filter_time(1,1);    //BZ长按调音量一下子最大或最小
#endif
#if TCFG_LRC_LYRICS_ENABLE
if(get_bt_music_info_timer==0)
 get_bt_music_info_timer=sys_hi_timer_add(0, get_bt_music_info, 2000);
#endif
 sys_timeout_add(0, bt_connet_delay_set, 1000);
 #if BYLE_APP_ENABLE&&(BYLE_APP_TYPE==QUANMIN_APP)
 bxld_edr_status_connect();
 #endif

}

void  ble_dis_connet(void)
{


}

void  a2dp_dis_connet(void)
{
#if TCFG_LRC_LYRICS_ENABLE
	if(get_bt_music_info_timer==0)
	 sys_hi_timer_del(get_bt_music_info_timer);
#endif

#if ADV_BLE_KEY_ENABLE
	 set_ble_key_filter_time(15,10);
#endif
#if BYLE_APP_ENABLE&&(BYLE_APP_TYPE==QUANMIN_APP)
 bxld_edr_status_disconnect();
 #endif
}

#if TCFG_USER_TWS_ENABLE
#define TWS_FUNC_ID_BLE_SYNC        TWS_FUNC_ID('B', 'L', 'E', 'S')
static	u8 sync_data[255+6];

static void bt_tws_ble_sync(void *_data, u16 len, bool rx)
{

	memcpy(sync_data,_data,len);
      if (rx) {
           byle_cmd_rx_data(sync_data, len);
       }

}


REGISTER_TWS_FUNC_STUB(ble_sync_stub) = {
    .func_id = TWS_FUNC_ID_BLE_SYNC,
    .func    = bt_tws_ble_sync,
};

void ble_tws_sync_data(u8 *data, u16 len)
{
    memcpy(sync_data,data,len);
    tws_api_send_data_to_sibling(sync_data, len, TWS_FUNC_ID_BLE_SYNC);
}

#endif


// u32 __attribute__((weak))  sys_cfg_read_otp(u32 id, u8 *buf, u16 len)
//{
 //     return 0;//syscfg_read_otp( id, buf, len);

//}
void led_pwm_on_off(u8 onoff_flag)
{
#if   MUSIC_LED
	music_led_pwm_on_off(onoff_flag);
#endif
#if   WY_LED
wy_led_pwm_on_off(onoff_flag);
#endif
#if  BYLE_COLORFUL_RGB_LED_EN

spi_led_pwm_on_off(onoff_flag);

#endif

}
void led_set_flash(u8 cnt)
{
#if   MUSIC_LED
 music_led_set_flash(cnt);
#endif
#if  BYLE_COLORFUL_RGB_LED_EN
spi_led_set_flash(cnt);
#endif
#if   WY_LED
wy_led_set_flash(cnt);
#endif

}
void led_set_fade(u8 cnt,u8 bright)
{
#if   MUSIC_LED
music_led_set_fade(cnt,bright);
#endif
#if  BYLE_COLORFUL_RGB_LED_EN
spi_led_set_fade(cnt,bright);
#endif
#if   WY_LED
wy_led_set_fade(cnt,bright);
#endif

}
bool  is_led_on_off(void)
{
u8 on=0;
#if   MUSIC_LED
  on+=is_music_led_on_off();
#endif
#if  BYLE_COLORFUL_RGB_LED_EN
  on+= is_spi_led_on_off();
#endif
#if   WY_LED
	on+= is_wy_led_on_off();
#endif

  return on;
}
void  led_on_off(u8 flag)
{
#if   MUSIC_LED
 led_on_off(flag);
#endif
#if  BYLE_COLORFUL_RGB_LED_EN
spiled_onoff_set(flag);
#endif
#if   WY_LED
wy_led_on_off(flag);
#endif

}



