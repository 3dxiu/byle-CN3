
#include "app_config.h"
#include "cpu.h"
#include "common/app_common.h"
#include "ble_app.h"
#include "btstack/avctp_user.h"
#include "le_common.h"
#include "music/music_ui.h"
#include "classic/tws_api.h"
#include "bt_tws.h"
#include "app_action.h"
#include "le_trans_data.h"
//#include "queue_app.h"
#include "audio_dec.h"
#include "bt_profile_cfg.h"
#include "byle_include.h"


#if BYLE_APP_ENABLE||defined(BYLE_LIB_CMD_UART_EN)


 void ble_rx_data_save(u8 *addr, u16 len)
 {
	u32 result = 0;


	   byle_cmd_rx_data(addr, len);


 }

 #if TCFG_USER_BT_CLASSIC_ENABLE
void rsp_bt_connet_status(void)
{
	uint8_t rsp_buf[10];
    //rsp_buf[0] = get_bt_connect_status() -BT_STATUS_INITING;
	if ((get_bt_connect_status()==BT_STATUS_PLAYING_MUSIC)&&(a2dp_get_status() == BT_MUSIC_STATUS_STARTING))
		rsp_buf[0] =BT_STATUS_PLAYING_MUSIC-BT_STATUS_INITING; //5 蓝牙音乐播放状态
	else
		rsp_buf[0] =0;
	//printf("###rsp_bt_music_play_status==%d,line=%d\n",a2dp_get_status(),__LINE__);
      	user_ble_send_packege(SLAVE_GET_BT_STATUS_CONNET, rsp_buf, 1,SEND_NOW);
}
#endif
  void app_sync_online_device_setting(void)
 {
	 u8   cmd_rsp_buffer[50];
	 cmd_rsp_buffer[0] =(ON_LINE_DECIVE&0xff00)>>8;
	 cmd_rsp_buffer[1] = (u8)(ON_LINE_DECIVE);

	 cmd_rsp_buffer[2] =(ON_LINE_DECIVE2&0xff00)>>8 ;

	 cmd_rsp_buffer[3] = (u8)(ON_LINE_DECIVE2);

	 printf(" SLAVE_SET_ONLINE_DECIVE =%x\n", cmd_rsp_buffer[0]);
	 user_ble_send_packege(SLAVE_GET_ONLINE_DECIVE, cmd_rsp_buffer, 4,SEND_NOW);


 }

 u16 user_ble_others_data_handle(u16 command, u8* data, u8 datalen)
 {
	 u16 ret = BLE_PARSE_SUCCESS;

	 u8   cmd_rsp_buffer[50];
	 u8 i,j;
	 u16 license_len;
	 memset(cmd_rsp_buffer,0,sizeof(cmd_rsp_buffer));
	 u8 len;
	 char	char_buffer[32];
	 switch(command)
	 {

		 case  SLAVE_GET_Software_Compiled_Time:

			 len=sizeof(__DATE__)+sizeof(__TIME__);
			 strcat(char_buffer,__DATE__);
			 strcat(char_buffer," ");
			 strcat(char_buffer,__TIME__);
			 memcpy(&cmd_rsp_buffer[0], &char_buffer[0], len+1);
			 printf("SLAVE_GET_Software_Compiled %s %s\n",__DATE__,__TIME__);//May	4 2018 14:24:23
			 user_ble_send_packege(SLAVE_GET_Software_Compiled_Time, cmd_rsp_buffer, len+1,SEND_NOW);
			 break;
		 case  SLAVE_GET_USER_ID:
		 len=strlen(BYLE_SDK_USE_ID);
		 memcpy(&cmd_rsp_buffer[0], &BYLE_SDK_USE_ID,len);
		 user_ble_send_packege(SLAVE_GET_USER_ID, cmd_rsp_buffer, len,SEND_NOW);
		 break;

		 case SLAVE_battery_value:
			 u8 vbat_percent = get_vbat_percent();
			 user_ble_send_packege(SLAVE_battery_value, &vbat_percent, 1,SEND_NOW);
		 break;

		 case  SLAVE_GET_ONLINE_DECIVE:
		 app_sync_online_device_setting();
			 break;

		 case SLAVE_GET_VERSION:

			 cmd_rsp_buffer[0] = (u8)(APP_CODE_VERSION>> 8);
			 cmd_rsp_buffer[1] = (u8)APP_CODE_VERSION;
				cmd_rsp_buffer[2] = (u8)(APP_CODE_NEW_VERSION>> 8);
			 cmd_rsp_buffer[3] = (u8)APP_CODE_NEW_VERSION;
			 printf("SLAVE_GET_VERSION =%x\n",cmd_rsp_buffer[1]);
			 user_ble_send_packege(SLAVE_GET_VERSION, cmd_rsp_buffer, 4,SEND_CALLBACK);
			 break;

           #if TCFG_USER_BT_CLASSIC_ENABLE
			case SLAVE_GET_BT_STATUS_CONNET:
				printf("###SLAVE_GET_BT_STATUS_CONNET,line=%d",__LINE__);
				rsp_bt_connet_status();
			break;
	      #endif		
           #if BYLE_APP_ENABLE&&TCFG_APP_MUSIC_EN&&TCFG_APP_BT_EN
			case	SLAVE_GET_MODE:
				rsp_mode();
				break;
			
			case SLAVE_SELECT_MODE:
			case SLAVE_SELECT_MODE_OK:
	           set_app_mode(data[0]);
			
				break;
				#endif
				default :
				  byle_new_cmd_handle(command,data,datalen);
				  break;

	 }
	 return ret;
 }



#endif




 /******************************************************************************/
 /**
  *  \brief   ble_app_rsp_package
  *  \param   send_type  SEND_NOW ????????	   SEND_CALLBACK ?????????
  *  \note	  ble??????????
  *
  ******************************************************************************/
 void user_ble_send_packege(u16 command, u8 *data, u16 len, send_type_e send_type)
 {

#if TCFG_USER_BLE_ENABLE&&BYLE_APP_ENABLE
if(bt_ble_is_connected())
    ResponseCommand(command,data,len);
#endif
 }



