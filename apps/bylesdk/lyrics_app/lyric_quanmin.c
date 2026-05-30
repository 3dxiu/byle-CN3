
#include "app_config.h"
#include "system/includes.h"
#include "cpu.h"
#include "common/app_common.h"
#include "asm/uart_dev.h"
#include "gpio.h"
#include "event.h"
#include "ui/ui_api.h"
#include "led_lyric.h"
#include "lyrics_api.h"
#include "audio_spectrum.h"
#include "byle_include.h"


#if BYLE_APP_ENABLE&&BYLE_APP_TYPE==QUANMIN_APP

#include "lyric_quanmin.h"


draw_info leninfo;

int cfg_bxld_token_id = CFG_BXLD_TOKEN_STR;
int bxld_lic_page_offset = BLXD_LIC_PAGE_OFFSET;
#define LICENSE_DATA_STR   "12345678912345678912,12345678,APOYNUDJDZQDUVRB"

int device_info_read(u8 type, u8* buffer, u16 buffer_size){
    int len = 0;
    return len;
}
extern int rsv_auth_analysis(u8 *save_buf,u16 len);
/*
2. 根据text获取 点阵字节流
3. 把字节流左移 offset_x位
4. 把字节流 0至（mask_offset-1) 位反白
或者
3. 把字节流 0至（mask_offset-1+offext_x) 位反白
4. 把字节流左移 offset_x位
*/

void draw_out_text(u8* text, u16 text_len, int text_width, int x, int y, int mask_offset)
{
  if(text_len)
  	{

      
	  printf("text_width:%d, mask_offset %d    x=%d  y=%d\n", text_width,mask_offset,x,y);

	  
	  if(mask_offset<0)
	  	{
		  bt_lyrics_info_updata(text,text_len);
		  return ;
	  	}

           font_draw_mask_offset(0 ,0,mask_offset);
           if(mask_offset>0&&mask_offset<=LED_WIDTH)
        	   lyrics_mask_offset_upata(0-x);
        	else   
  	    lyrics_update_font(text,text_len,NULL);

	   lyrics_scroll_timer_del();
	//lyrics_scroll_control(bxld_title_need_scroll());
         printf("text:%d, %s \n",text_len,text);
  	}

}


void qianmin_on_ble_start(const char* devicename)
{
    bx_device_info info;
    int cfg_bxld_token=0;
  // u8 quanmin_lecense_data[50]={0};
   //rsv_auth_analysis(quanmin_lecense_data, strlen(LICENSE_DATA_STR));
    //printf("quanmin_lecense_data=%s\n",quanmin_lecense_data);
    memset(&info, 0, sizeof(info));
    info.protocol_version = EX_BLUETOOTH_MEDIA_PROTOCOL;
    info.hardware_soft_id = HARDWARE_SOFT_ID;
    info.hardware_soft_version = HARDWARE_SOFT_VERSION;
    info.exec_command = command_operate;
    info.read_info = device_info_read;
    strcpy(info.device_name, devicename);
    info.lyric_support_type = LYRIC_SUPPORT_TYPE;
    info.lyric_word_mode = LYRIC_WORD_MODE;
    quanmin_api_init(&info);
    


      leninfo.draw_width = LED_WIDTH; //屏幕宽度
      leninfo.font_width = LED_HEIGHT;  //字体宽度
      leninfo.line_height = LED_HEIGHT; //字体高度
      leninfo.scroll_offset = 0; //滚动起始偏移
     leninfo.draw_text = draw_out_text;
     draw_info_int(&leninfo);


	
}


/**
* 处理指令
*/
void command_operate(u8 cmd, u8* data, u16 data_len)
{
   printf("command_operate cmd=%02x, data_len=%d", cmd, data_len);
    if (cmd == COMMAND_SEND_INDICATION){
        printf("send indicator:seq=%02x, cmd=%02x, t=%02x, len=%d", data[0], data[1], data[2],data[4]);
        send_response_indicator(1, data, data_len);
    }else if (cmd == COMMAND_UPDATE_LYRIC){
      send_bt_event_update_lyric(0);
    }
}

extern void lyrics_scroll_control(u8 flag);

/***** 经典蓝牙相关处理 ****/
 u8 remote_name[16];
 u8 remote_name_len;
static int lyric_timer = 0;
static int count = 0;
void on_lyric_refresh(){
 if (bxld_title_need_scroll())
 	{
        send_bt_event_update_lyric(100);
//	lyrics_scroll_control(1);
    }
   else
   	{
	 //  lyrics_scroll_control(0);
   	}
    count+=100;
    /*
    if (count == 20000){
        printf("call switch source");
        //bxld_switch_play_source(1);
        //USER_CTRL_AVCTP_OPID_PAUSE
        user_send_cmd_prepare(USER_CTRL_AVCTP_OPID_PAUSE, 0, NULL);

    }

    if (count == 25000){
            printf("call switch source 2");
        //bxld_switch_play_source(2);
        user_send_cmd_prepare(USER_CTRL_AVCTP_OPID_PLAY, 0, NULL);
    }

    if (count == 30000){
            printf("call ai sing");
        bxld_switch_ai_sing(1, 60);
    }

    if (count == 35000){
            printf("call ai sing");
        bxld_switch_ai_sing(0, 0);
    }
    */

}

//后台定时器启动
void start_lyric_timer(){
    if (lyric_timer == 0){
        lyric_timer = sys_timer_add(NULL, on_lyric_refresh, 100); //制作100毫秒的时钟
    }
}

//后台定时器启动
void stop_lyric_timer(){
    if (lyric_timer != 0){
        sys_timer_del(lyric_timer); //制作100毫秒的时钟
        lyric_timer = 0;
    }
}


/*----------------------------------------------------------------------------*/
/**@brief    蓝牙获取在连接设备名字回调
   @param    status : 1：获取失败   0：获取成功
             addr   : 配对设备地址
             name   :配对设备名字
   @return
   @note     需要连接上设备后发起USER_CTRL_READ_REMOTE_NAME
             命令来
*/
/*----------------------------------------------------------------------------*/
void quanmin_read_remote_name(u8 status, u8 *addr, u8 *name)
{
    if (status) {
        printf("remote_name fail \n");
    } else {
        printf("remote_name : %s \n", name);
    }

    // log_debug_hexdump(addr, 6);
	printf("bxld_read_remote_name status=%d : %s \n",  status,name);

    if (status == 0){
        remote_name_len = strlen(name);
        if (remote_name_len > 16){
            remote_name_len = 16;
        }
        memcpy(remote_name, name, remote_name_len);
        bt_ble_adv_enable(0);
        bt_ble_adv_enable(1);
    }
}

void bxld_edr_status_connect(){
     start_lyric_timer();

    bt_ble_adv_enable(0);
    bt_ble_adv_enable(1);
}

void bxld_edr_status_disconnect(){
   stop_lyric_timer();

    bt_ble_adv_enable(0);
    //bt_ble_adv_enable(1);
}




/**
*  发送蓝牙歌词更新事件
*/
void send_bt_event_update_lyric(u8 time_interval)
{

	quanmin_on_draw_event(time_interval);

}


#endif
