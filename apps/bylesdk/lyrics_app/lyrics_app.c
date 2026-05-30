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
#include "uart_update.h"
#include "byle_include.h"



#if TCFG_LRC_LYRICS_ENABLE

DISPLAY_INFO  gdisContrl;
LED_PANEL_INFO  gled_panel_info;
APP_DISPLAY_INFO  gAppdisinfo;
#if LED_LYRICS_ENABLE
extern u8 *image_buf ; //整屏点阵缓存buffer
extern u8 *image_buf_out ;
extern struct lrc_show_status lrc_status ;
#endif
#define     VM_LYRICS_INFO  10

void lyrics_save_info(void)
{
	puts("lyrics_save_info\n");
	syscfg_write(VM_LYRICS_INFO, &gdisContrl,sizeof(DISPLAY_INFO));
}


void lyrics_read_info(void)
{
	puts("lyrics_read_info\n");
	syscfg_write(VM_LYRICS_INFO, &gdisContrl,sizeof(DISPLAY_INFO));
}

void lyrics_update_setting(DISPLAY_INFO gdisContrl)
{

       #if defined(BYLE_LIB_CMD_UART_EN)&&(UI_LED_LRC_DECODE_FONT == 0)
       uartResponseCommand(SLAVE_SET_LED_DISPLAY_SETING,&gdisContrl, sizeof(DISPLAY_INFO));
	   return ;
        #endif

       #ifdef LYRICS_TO_UART_ENABLE
        uart_display_seting(&gdisContrl,sizeof(DISPLAY_INFO));
       #endif
       #if LED_LYRICS_ENABLE
	   LRC_SHOW_INFO show_info;
	   

	   switch(gdisContrl.dir)
	   	{
                      case  UI_DIPS_MODE_0:	//水平显示
		    lrc_status.lrc_flip=0;
			lrc_status.lrc_rotate=LRC_FONT_ROTATE_0;
			 printf("flip %d\n",lrc_status.lrc_flip);
			 printf("rotate %d\n",lrc_status.lrc_rotate);
                      break;
		    case    UI_DIPS_MODE_1: //垂直显示
                      lrc_status.lrc_flip=0;
                      lrc_status.lrc_rotate=LRC_FONT_ROTATE_90;
                      break;   
		       case  UI_DIPS_MODE_2://水平反转显示
                     lrc_status.lrc_flip=0;
                     lrc_status.lrc_rotate=LRC_FONT_ROTATE_180;
                     break;	
			 case  UI_DIPS_MODE_3://垂直反转显示
                       lrc_status.lrc_flip=0;
			 lrc_status.lrc_rotate=LRC_FONT_ROTATE_270;
                       break;	

	   	}
	   printf("flip %d\n",lrc_status.lrc_flip);
	  printf("rotate %d\n",lrc_status.lrc_rotate);
	  
	  printf("gdisContrl.roll_speed %d\n",gdisContrl.roll_speed);
	  if(gdisContrl.roll_speed==0)
	  	 lrc_status.lrc_scroll_speed=0;
	  else
	      lrc_status.lrc_scroll_speed=120-gdisContrl.roll_speed*100/10;
	  
	   printf("scroll_speed %d\n",lrc_status.lrc_scroll_speed);
	   show_info.brightness=15-gdisContrl.bright*15/255;
	   printf("brightness %d\n",show_info.brightness);
        show_info.rotate=lrc_status.lrc_rotate;
        show_info.flip =lrc_status.lrc_flip;
        show_info.scroll_speed = lrc_status.lrc_scroll_speed/ 50;
	if(gdisContrl.dir<=UI_DIPS_MODE_3)	
		{
        #if (UI_LED_LRC_DECODE_FONT == 0)
	lrc_show_mode_push(&show_info);
	#else
        lyrics_show_status_set(lrc_status.lrc_scroll_speed, lrc_status.lrc_rotate, lrc_status.lrc_flip);
	#endif
		}
      #endif

}




 const u8 test_image[LED_DISPLAY_RAM_LEN]=
{
0x00,0xE0,0x7F,0xFE,0x07,0x60,0x00,0x06,0x60,0x00,0x86,0x63,0x7C,0xE0,0x0F,0xFE,
 0xC1,0x3F,0xF8,0xC7,0x3F,0xFE,0xE1,0x0F,0x7C,0x80,0x03,0x00,0xE0,0x0F,0xFE,0x01,
 0x30,0x00,0x06,0x60,0x00,0xE3,0x1F,0xFE,0x00,0x00,0xFE,0xE7,0x7F,0x66,0x66,0x66,
 0x66,0x66,0x66,0x66,0x06,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
 0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	/* 
	0xff,0xff,0xff,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
*/

};

void updata_display_ram(u16 addr,u8 *CmdData, u16 datalen)
{
u16 i,j,k;
u16 bytepos=0,bitpos;  
 #if LED_LYRICS_ENABLE
	if(gAppdisinfo.disp_mode!=DISP_LYRICS)
	  lyrics_scroll_timer_del();
 #endif

	gAppdisinfo.disp_mode=DISP_APP_RAM;
	#ifdef LYRICS_TO_UART_ENABLE
	if(datalen>(LED_DISPLAY_RAM_LEN-addr))
	   datalen=LED_DISPLAY_RAM_LEN-addr;
	u8 out_image[IMAGE_BUF_SIZE];
          if(datalen>(IMAGE_BUF_SIZE-addr))
          datalen=IMAGE_BUF_SIZE-addr;
        memset(out_image,0,IMAGE_BUF_SIZE);
        for ( i = 0; i < LED_WIDTH/2; i++)
            	{
         		   bitpos=7-((i%4)*2);
         		   bytepos=i/4;
                             for ( k = 0; k < 8; k++)
                             {
                             if(CmdData[3*i]&BIT(k))
                             out_image[LED_HEIGHT*k+bytepos]|=BIT(bitpos);	
                             }
         			 
                             for ( k = 0; k < 4; k++)
                             {
                             if(CmdData[3*i+1]&BIT(k))
                             out_image[LED_HEIGHT*(k+8)+bytepos]|=BIT(bitpos);	
                             }
         
         
                          for ( k = 0; k < 4; k++)
                             {
                             if(CmdData[3*i+1]&BIT(k+4))
                             out_image[LED_HEIGHT*k+bytepos]|=BIT(bitpos-1);	
                             }
         
         
         		     for ( k = 0; k < 8; k++)
                             {
                             if(CmdData[3*i+2]&BIT(k))
                             out_image[LED_HEIGHT*(k+4)+bytepos]|=BIT(bitpos-1);	
                             }
         			 
         
         		
         
            	}

	memcpy(gAppdisinfo.ram+addr,out_image,datalen);
        uart_display_ram(gAppdisinfo.ram,LED_DISPLAY_RAM_LEN); 
       #endif
	#if LED_LYRICS_ENABLE
	memcpy(gAppdisinfo.ram+addr,CmdData,datalen);
	lyrics_update_ram(gAppdisinfo.ram,IMAGE_BUF_SIZE);
       #endif

}
void clear_display_ram(void)
{
      memset(gAppdisinfo.ram,0,LED_DISPLAY_RAM_LEN);
	gAppdisinfo.disp_mode=DISP_APP_RAM;
	#ifdef LYRICS_TO_UART_ENABLE
        uart_display_ram(gAppdisinfo.ram,LED_DISPLAY_RAM_LEN); 
       #endif
	#if LED_LYRICS_ENABLE
	lyrics_update_ram(gAppdisinfo.ram,IMAGE_BUF_SIZE);	
       #endif

}

void app_display_font(u8 *str, u16 len)
{     
	 memcpy(gAppdisinfo.lyric_info, str, len);
         gAppdisinfo.lyric_len=len;	
	 set_app_display_mode(DISP_APP_TEXT);


}
#if(DOT_LED_TYPE==DOT_P08_LED)
	void dispaly_mode_push(u8 mode)
	{
		u8 buf[2];
          #ifdef BYLE_LIB_CMD_UART_EN
		  buf[0] = mode;
		  uartResponseCommand(SLAVE_SET_LED_DISPLAY_MODE,buf, 1);
            #elif MUTIL_CPU_UART_UPDATE_ENABLE
            buf[0] = CMD_UART_DISLAYMODE;
            buf[1] = mode;
            
            uart_update_tx_packet(0, buf, 0, sizeof(buf), 1);
            #endif
	}
#endif

void set_app_display_mode(u8 mode)
{     
        gAppdisinfo.disp_mode=mode;


        #if LED_LYRICS_ENABLE
       if(gAppdisinfo.disp_mode!=DISP_LYRICS||gAppdisinfo.disp_mode!=DISP_APP_TEXT)
         lyrics_scroll_timer_del();
        #endif



      switch(gAppdisinfo.disp_mode)
      	{

      	        case DISP_USER_UI:
		break;
      	        case DISP_SPECTUM_H :
		case DISP_SPECTUM_V :
		case DISP_SPECTUM_FH:
		case DISP_SPECTUM_FV:
		 set_display_spectrum(1);
                 bt_rx_acrvp_track_state(0);
		 break;
	    #if TCFG_APP_BT_EN
                 case DISP_LYRICS :
                 bt_rx_acrvp_track_state(1);
		 set_display_spectrum(0);
		 
		 if(bt_music_info.lyric_len)
               lyrics_update_font(bt_music_info.lyric_info, bt_music_info.lyric_len, NULL);
		 else
			 UI_SHOW_MENU(MENU_BT, 1000, 0, NULL);
		 
		 break;
		 #endif
		 case DISP_APP_TEXT :	
  	     #if TCFG_AUTO_SHUT_DOWN_TIME
  		 ble_auto_shut_down_enable(0);
  		#endif	
		bt_rx_acrvp_track_state(0);
		 lyrics_update_font(gAppdisinfo.lyric_info,gAppdisinfo.lyric_len,NULL);
		 break;
		 case DISP_APP_RAM :	
		 #if TCFG_AUTO_SHUT_DOWN_TIME
  		 ble_auto_shut_down_enable(0);
  		#endif	 	
		  bt_rx_acrvp_track_state(0);
		 updata_display_ram(0,gAppdisinfo.ram,LED_DISPLAY_RAM_LEN);
		 break;

		 

      	}
#if(DOT_LED_TYPE==DOT_P08_LED)
	  dispaly_mode_push(gAppdisinfo.disp_mode);
#endif

}

u8  get_app_display_mode(void)
{

      return gAppdisinfo.disp_mode ;
}

u8  is_spectrum_display(void)
{

 if(gVar.is_audio_on==0
      #ifdef ENABLE_GET_MIC_ENERGY
      && (!get_mic_onoff())
      #endif
 )
	 return 0;


      if(gAppdisinfo.disp_mode>=DISP_SPECTUM_H&&gAppdisinfo.disp_mode<=DISP_SPECTUM_FV)
	  	return 1;
      return 0;
}


u8  is_app_disp_mode(void)
{


      if(gAppdisinfo.disp_mode==DISP_APP_TEXT||gAppdisinfo.disp_mode==DISP_APP_RAM)
	  	return 1;
      return 0;
}


u8  is_spectrum_disp_mode(void)
{


      if(gAppdisinfo.disp_mode>=DISP_SPECTUM_H&&gAppdisinfo.disp_mode<=DISP_SPECTUM_FV)
	  	return 1;
      return 0;
}

u16   displayCmdProcess(u16  Cmd,u8* CmdData,u8 datalen)
	{

         #if TCFG_USER_TWS_ENABLE
         byle_cmd_tws_rx(Cmd,CmdData,datalen);
         #endif
	 switch(Cmd)
	 	{

	  case  SLAVE_SET_LED_DISPLAY_MODE:

		
		gAppdisinfo.disp_mode=CmdData[0];
		set_app_display_mode(gAppdisinfo.disp_mode);

		
		  break;

	  case SLAVE_SET_LED_SPECTRUM_DISPLAY:
		set_display_spectrum(CmdData[0]);
		break;
	    case  SLAVE_SET_LED_CLEAR_DISPLAY:
		clear_display_ram();
             break;

             case   SLAVE_SET_LED_DISPLAY_TEXT:
	       printf("app set display %s:\n",CmdData);
             app_display_font(CmdData,datalen);
             break;
             case  SLAVE_SET_LED_DISPLAY_RAM:
		updata_display_ram(CmdData[0],CmdData+1,datalen-1);
             break;
             case SLAVE_SET_LED_DISPLAY_SETING :

		memcpy(&gdisContrl,CmdData,datalen);
		lyrics_update_setting(gdisContrl);

		lyrics_save_info();
             break ;
            case SLAVE_GET_LED_DISPLAY_SETING :
	    user_ble_send_packege(SLAVE_GET_LED_DISPLAY_SETING, &gdisContrl, sizeof(gdisContrl),SEND_CALLBACK);
            break ;
             case SLAVE_GET_LED_PANEL_INFO :
             user_ble_send_packege(SLAVE_GET_LED_PANEL_INFO, &gled_panel_info, sizeof(gled_panel_info),SEND_CALLBACK);
             break ;
	   case  SLAVE_SET_LYRICS_MASK_OFFSET:
		u16 scroll_offset=CmdData[0]<<8|CmdData[1];
		lyrics_mask_offset_upata(scroll_offset);
             break ;
		 case  SLAVE_SET_LED_DISPLAY_SPECTRUM:
		  dot_show_spectrum(CmdData,datalen/2);
		break ;

	 	}
	  return 0;

 	}
int lyrics_msg(int msg,int value)
{
	static u8 ran_index=0;

	switch(msg)
	{
	case MSG_SPECTUM_DISPLAY:
		if(!is_spectrum_disp_mode())
            {
	   set_app_display_mode(DISP_SPECTUM_H);
            }
	   else
		{
		set_app_display_mode(DISP_LYRICS);
		}
	break ;

       case MSG_LYRICS_DISPLAY:
	   if(++gdisContrl.dir>=UI_DIPS_MAX_MODE)
	   	 gdisContrl.dir=0;

	   printf("gAppdisinfo.dir=%d\n",gdisContrl.dir);

	   if(gdisContrl.dir>=UI_DIPS_MODE_4)
			 {
		          set_app_display_mode(DISP_SPECTUM_H+gdisContrl.dir-UI_DIPS_MODE_4);
		          #if TCFG_AUTO_SHUT_DOWN_TIME
			 ble_auto_shut_down_enable(0);
			#endif
		       }

		   else
		   	{
                         if(is_spectrum_disp_mode())
                         {
                         set_app_display_mode(DISP_LYRICS);
                         #if TCFG_AUTO_SHUT_DOWN_TIME
                          ble_auto_shut_down_enable(1);
                         #endif
                         }
						 
			lyrics_update_setting(gdisContrl);
			printf("gdisContrl.dir=%d\n",gdisContrl.dir);
		   
		   	}

		   
		   lyrics_save_info();
        break ;
	}
	return msg;
}


void dot_show_spectrum(s16 *db_data ,u16 db_num)
{

     #if(DOT_LED_TYPE==DOT_P08_LED)
     spectrum_push(db_data,db_num);
     #else
	  int ret =0;
	  u8 ram_table[LED_WIDTH*2+3];
     if (is_spectrum_disp_mode()) 
	 	{
         dot_spectrum_parm  dot_led_parm;                 
         dot_led_parm.led_height=LED_HEIGHT;
         dot_led_parm.led_width=LED_WIDTH;
         dot_led_parm.dot_led_type=DOT_LED_TYPE;
         dot_led_parm.disp_mode=gAppdisinfo.disp_mode-DISP_SPECTUM_H;
         dot_led_parm.max_db_data=24;
         for(u8 i=0;i<6;i++)
         {
         if(i>=db_num)
         break;
         db_data[i]=db_data[i]*2/3;
         }
         memset(ram_table,0,LED_DISPLAY_RAM_LEN);
         lib_dot_display_spectrum(&dot_led_parm,db_data,db_num,ram_table);
         lyrics_scroll_timer_del();
         
         #if(DOT_LED_TYPE==DOT_60821_UART_LED)
         displayCmdframe(RAM_CMD,ram_table,LED_WIDTH*2);
         #endif
         
         #if(DOT_LED_TYPE==DOT_AC101C0_LED||DOT_LED_TYPE==DOT_AC101C8_LED||DOT_LED_TYPE==DOT_P08_LED)
         lyrics_update_ram(ram_table,IMAGE_BUF_SIZE);
         #endif

				 
 	    }
     #endif

		
 }




#if AUDIO_SPECTRUM_CONFIG

extern spectrum_fft_hdl *spec_hdl;

void dot_display_spectrum(void )
{
	u8 ram_table[LED_WIDTH*2+3];
    if (spec_hdl&&is_spectrum_display()) {
        u8 db_num = audio_spectrum_fft_get_num(spec_hdl);//获取频谱个数
        short *db_data = audio_spectrum_fft_get_val(spec_hdl);//获取存储频谱值得地址
      //  float *centerfreq = audio_spectrum_get_centerfreq(spec_hdl);
        if (!db_data) {
            return;
        }
            dot_show_spectrum(db_data,db_num);

	
    }
}

#endif 



void set_display_spectrum(u8 on)
{
static u16 spectrum_timer=0;

	   printf("disp_mode=%d\n",on);
#if AUDIO_SPECTRUM_CONFIG
       if(on&&spectrum_timer==0)
       {
	spectrum_switch_demo(1);
	//if(spectrum_timer==0)
   //      spectrum_timer= sys_hi_timer_add(spec_hdl, spectrum_get, 100);//频谱值获取测试 */
          printf("set_display_spectrum=%d\n",on);
       }
   else if(on==0&&spectrum_timer)
   	{
	spectrum_switch_demo(0);
	// if(spectrum_timer)
	// sys_hi_timer_del(spectrum_timer);
	// spectrum_timer=0;
	 
	 printf("set_display_spectrum=%d\n",on);
   	}
   #endif
	   
}

void lyrisc_power_on(void *priv)
{
	//updata_display_ram(0,test_image,LED_DISPLAY_RAM_LEN); 	
//set_app_display_mode(DISP_SPECTUM);
	if(is_spectrum_disp_mode())
		{
	      set_app_display_mode(gAppdisinfo.disp_mode);
               #if TCFG_AUTO_SHUT_DOWN_TIME
             	 ble_auto_shut_down_enable(0);
             #endif
		}

}

u8  bt_lyrics_info_updata(u8 *info, u16 len)
{
#if LED_LYRICS_ENABLE||defined(LYRICS_TO_UART_ENABLE)
        #if TCFG_USER_TWS_ENABLE
			if (tws_get_connect_state()) {
				if (tws_get_connect_state() == 2) {
					bt_tws_api_push_cmd(SYNC_CMD_BT_LED_LYRIC_SYNC, 200);
				}
	
				os_mutex_pend(&bt_music_info.tws_mutex, 0);
				bt_music_info.tws_lyric_len = (len < 150) ? len : 150;
				memcpy(bt_music_info.tws_lyric_info, info, bt_music_info.tws_lyric_len);
				os_mutex_post(&bt_music_info.tws_mutex);
			} else 
        #endif
		{
				lyrics_bt_muisc_info_set(info, len);
			}
	 
#endif
	return 0;

}





u8  bt_lyrics_check(u8 type, u32 time, u8 *info, u16 len)
{
static  u8 change_info[3][30];
//profile define type: 1-title 2-artist name 3-album names 4-track number 5-total number of tracks 6-genre	7-playing time
//JL define 0x10-total time , 0x11 current play position



#if BYLE_APP_ENABLE&&(BYLE_APP_TYPE==QUANMIN_APP)
if(quanmin_get_bt_music_info( type, time, info, len))
{
return 1;
}
#endif		  


if(type>=1&&type<4)
     {
     if(memcmp(&change_info[type-1][0],info,30)==0)
     	return 0;
        memcpy(&change_info[type-1][0],info,30);
	bt_lyrics_info_updata(info,len);

      }

return 0;

}

void lyrics_app_init(void)
{
//	os_sem_create(&wifi_tx_sem, 0);
	  int ret = 0;

	ret=syscfg_read(VM_LYRICS_INFO, &gdisContrl,sizeof(DISPLAY_INFO));
	if (ret !=sizeof(DISPLAY_INFO))
	{
	
	     puts("DISPLAY_INFO is null\n");
		gdisContrl.num=8;
		  gdisContrl.dir=0;
		  gdisContrl.roll_speed=5;
		  gdisContrl.bright=255;

	}
	 printf("lyrics_app_init\n");
	 
	 if(gdisContrl.dir>=UI_DIPS_MODE_4)
	 	gAppdisinfo.disp_mode=DISP_SPECTUM_H+gdisContrl.dir-UI_DIPS_MODE_4;
	 else
	 	gAppdisinfo.disp_mode=DISP_LYRICS;
	 printf("gdisContrl.dir=%d\n",gdisContrl.dir);
	
     gled_panel_info.pixel_width=LED_WIDTH;
     gled_panel_info.pixel_height=LED_HEIGHT;
     gled_panel_info.font_width=12;
     gled_panel_info.font_height=12;
     gled_panel_info.text_width=8;				//文本宽度
     gled_panel_info.text_height=1;			//文本高度

#if LED_LYRICS_ENABLE
	 
 if (!lyrics_font_init("mnt/sdfile/res/font.bin")) {
	 printf("font file open faild\n");
 }
	 
#if MUTIL_CPU_UART_UPDATE_ENABLE
		 uart_update_init_uart_type();
#endif
#if (AD10X_WITHOUT_FLASH && LED_LYRICS_SH50_CHECK_ONLINE)
		 lrc_check_online_timer_init();
#endif
#endif
     #ifdef LYRICS_TO_UART_ENABLE
     lyrics_uart_init();
     #endif

	 lyrics_update_setting(gdisContrl);
  // uart_display_text("百里科技",13);
// u8 buf[50] = {"蓝牙等待连接"};
// lyrics_update_font(buf, strlen(buf), NULL);

sys_hi_timeout_add(NULL, lyrisc_power_on, 3000);

}

#endif

