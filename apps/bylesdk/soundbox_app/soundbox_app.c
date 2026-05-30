#include "cpu.h"
#include "common/app_common.h"
#include "audio_config.h"
#include "ui/ui_api.h"
#include "app_action.h"
#include "btstack/avctp_user.h"
//#include "music/music_player_api.h"
#include "application/audio_eq.h"
#include "application/eq_config.h"
#include "browser.h"
#include "music/music_ui.h"
#include "timer.h"
#include "key_event_deal.h"
#include "linein/linein.h"
#include "app_msg.h"
#include "music/music_player.h"
#include "app_task.h"

#include "byle_include.h"

#if BYLE_APP_ENABLE&&TCFG_APP_BT_EN

typedef enum {
    REP_FCYCLE_ALL			= 1,
    REP_FCYCLE_ONE			= 2,
    REP_FCYCLE_FOLDER		= 3,
    REP_FCYCLE_RANDOM		= 4,
    REP_FCYCLE_MAX			= 5,

} repeat_mode_e;



 extern user_global_info_t MyContrl;

static u16 bass_trble_rsp_timer_id = 0;
void user_set_app_audio_volume(u8 volume_val);

/******************************************************************************/
/**
 *  \brief    同步所有EQ状态到APP
 *  \note
 *  \retval   none
 *
 *
 ******************************************************************************/
static void app_sync_soundbox_setting(void)
{
	u8 cmd_rsp_buffer[30];
#if TCFG_EQ_ENABLE

	cmd_rsp_buffer[0] = 0;
	cmd_rsp_buffer[1] = app_audio_get_volume(APP_AUDIO_CURRENT_STATE)*32/MAX_SYS_VOL;
	cmd_rsp_buffer[2] = MyContrl.eq_mode;
	cmd_rsp_buffer[3] = MyContrl.treble;
	cmd_rsp_buffer[4] = MyContrl.bass;
	cmd_rsp_buffer[5] = MyContrl.eq_point_gain[0]*100/POINT_MAX_GAIN;
	cmd_rsp_buffer[6] = MyContrl.eq_point_gain[1]*100/POINT_MAX_GAIN;
	cmd_rsp_buffer[7] = MyContrl.eq_point_gain[2]*100/POINT_MAX_GAIN;
	cmd_rsp_buffer[8] = MyContrl.eq_point_gain[3]*100/POINT_MAX_GAIN;
	cmd_rsp_buffer[9] = MyContrl.eq_point_gain[4]*100/POINT_MAX_GAIN;


	user_ble_send_packege(SLAVE_GET_SOUND_SETING, cmd_rsp_buffer, 10,SEND_NOW);
#endif

	bass_trble_rsp_timer_id = 0;
}

/******************************************************************************/
/**
 *  \brief    创建定时器同步EQ设置
 *  \note     有些状态不能立即同步需要创建定时器去同步
 *  \retval   none
 *
 *
 ******************************************************************************/
void user_sync_soundbox_setting(void)
{
	if (bass_trble_rsp_timer_id == 0){
		bass_trble_rsp_timer_id = sys_timeout_add(0, app_sync_soundbox_setting, 10);
	}
}


void user_enc_adj_bass(u8 bass )
{

	user_ble_set_bass(bass);
	user_sync_soundbox_setting();

#if TCFG_USER_TWS_ENABLE

#endif

}

void user_enc_adj_treble(u8 tre )
{

	user_ble_set_treble(tre);
	user_sync_soundbox_setting();

#if TCFG_USER_TWS_ENABLE


#endif
}




/******************************************************************************/
/**
 *  \brief    user_ble_soundbox_data_handle
 *  \note
 *  \retval   none
 *
 *
 ******************************************************************************/
u16 user_ble_soundbox_data_handle(u16  command,u8* data,u8 datalen)
{

	u16 ret = BLE_PARSE_SUCCESS;
	u8 cmd_rsp_buffer[32];
	u16 Cmd = command;
	u8 temp;
	int db_data;
	u8 vol;
	u8 eq_mode = 0;
//	printf("\n[func]:%s,%x\n",__func__,command);
	memset(cmd_rsp_buffer,0,sizeof(cmd_rsp_buffer));
	switch(Cmd)
	{

	      case SLAVE_GET_DAC_ENERGY_VAULE:
		  ret |= BLE_PARSE_TWS_NO_SYNC;
          //  cmd_rsp_buffer[0]= my_dac_energy_value;
			   user_ble_send_packege(SLAVE_GET_DAC_ENERGY_VAULE, cmd_rsp_buffer, 1,SEND_CALLBACK);

			   break;


		case SLAVE_SET_VOL:
                  vol=data[0]*MAX_SYS_VOL/32;

		    printf("SLAVE_SET_VOL:%d\n",vol);
			if(app_get_curr_task() == APP_BT_TASK)  
				{
				temp=vol;
                   opid_play_vol_sync_fun(&temp, 1);
			
			  }
				user_set_app_audio_volume(vol);

			//vol = app_audio_get_volume(APP_AUDIO_CURRENT_STATE);
			cmd_rsp_buffer[0] = data[0];
			user_ble_send_packege(SLAVE_GET_VOL, cmd_rsp_buffer, 1,SEND_CALLBACK);
			break;

		case SLAVE_GET_VOL:
			printf("\n[func]:%s,SLAVE_GET_VOL %x\n",__func__,command);

			vol = app_audio_get_volume(APP_AUDIO_CURRENT_STATE)*32/MAX_SYS_VOL;

			cmd_rsp_buffer[0] = vol;
			user_ble_send_packege(SLAVE_GET_VOL, cmd_rsp_buffer, 1,SEND_CALLBACK);
			break;
#if TCFG_EQ_ENABLE

		case SLAVE_SET_BASS_GAIN:
			MyContrl.bass = data[0];
			printf("bass:%d\n",MyContrl.bass);
			user_ble_set_bass(MyContrl.bass);
			//cmd_rsp_buffer[0] = data[0];
			//user_ble_send_packege(SLAVE_GET_BASS_GAIN, cmd_rsp_buffer, 1);
		//	user_sync_soundbox_setting();


			break;

		case SLAVE_GET_BASS_GAIN:

			cmd_rsp_buffer[0] = MyContrl.bass;
			user_ble_send_packege(SLAVE_GET_BASS_GAIN, cmd_rsp_buffer, 1,SEND_CALLBACK);

			break;


		case SLAVE_SET_TREBLE_GAIN:
			MyContrl.treble = data[0];
			user_ble_set_treble(MyContrl.treble);

			//user_sync_soundbox_setting();
			break;

		case SLAVE_GET_TREBLE_GAIN:

			cmd_rsp_buffer[0] = MyContrl.treble;
			user_ble_send_packege(SLAVE_GET_TREBLE_GAIN, cmd_rsp_buffer, 1,SEND_CALLBACK);

			break;

		case SLAVE_GET_SOUND_SETING :
			printf("SLAVE_GET_SOUND_SETING==%d\r\n",data[0] );
			vol = app_var.music_volume*30/MAX_SYS_VOL;
			cmd_rsp_buffer[0] = TCFG_MIC_EFFECT_ENABLE;
			cmd_rsp_buffer[1] = vol;
			cmd_rsp_buffer[2] = MyContrl.eq_mode;
			cmd_rsp_buffer[3] = MyContrl.treble;
			cmd_rsp_buffer[4] = MyContrl.bass;
          		cmd_rsp_buffer[5] = MyContrl.eq_point_gain[0]*100/POINT_MAX_GAIN;
                 	cmd_rsp_buffer[6] = MyContrl.eq_point_gain[1]*100/POINT_MAX_GAIN;
                 	cmd_rsp_buffer[7] = MyContrl.eq_point_gain[2]*100/POINT_MAX_GAIN;
                 	cmd_rsp_buffer[8] = MyContrl.eq_point_gain[3]*100/POINT_MAX_GAIN;
                 	cmd_rsp_buffer[9] = MyContrl.eq_point_gain[4]*100/POINT_MAX_GAIN;

			for (u8 i=5;i < 10;i++){
				if (cmd_rsp_buffer[i] > 100)
					cmd_rsp_buffer[i] = 100;
			}

			user_ble_send_packege(SLAVE_GET_SOUND_SETING, cmd_rsp_buffer, 10,SEND_CALLBACK);
			break;

		case SLAVE_GET_EQ_POINT:
			printf("GET_EQ==%d\r\n",data[0] );
			cmd_rsp_buffer[0] = MyContrl.eq_point_gain[0]*100/POINT_MAX_GAIN;
			cmd_rsp_buffer[1] = MyContrl.eq_point_gain[1]*100/POINT_MAX_GAIN;
			cmd_rsp_buffer[2] = MyContrl.eq_point_gain[2]*100/POINT_MAX_GAIN;
			cmd_rsp_buffer[3] = MyContrl.eq_point_gain[3]*100/POINT_MAX_GAIN;
			cmd_rsp_buffer[4] = MyContrl.eq_point_gain[4]*100/POINT_MAX_GAIN;

			for (u8 i=0;i < 5;i++){
				if (cmd_rsp_buffer[i] > 100)
					cmd_rsp_buffer[i] = 100;
			}

			user_ble_send_packege(SLAVE_GET_EQ_POINT, cmd_rsp_buffer, 5,SEND_CALLBACK);
			break;


		case SLAVE_SET_EQ_80HZ:

			printf("SLAVE_SET_EQ_80HZ==%d\r\n",data[0]);
			temp= POINT_MAX_GAIN*data[0]/100;
			MyContrl.eq_point_gain[0] = temp;
			cmd_rsp_buffer[0] = data[0];
			user_ble_send_packege(SLAVE_SET_EQ_80HZ, cmd_rsp_buffer, 0,SEND_CALLBACK);
			user_ble_set_eq_hz(EQ_FREQ_80HZ,temp);
     		break;

		case SLAVE_SET_EQ_200HZ:

			temp= POINT_MAX_GAIN*data[0]/100;
			MyContrl.eq_point_gain[1] = temp;

			cmd_rsp_buffer[0] = data[0];
			user_ble_send_packege(SLAVE_SET_EQ_200HZ, cmd_rsp_buffer, 0,SEND_CALLBACK);

			user_ble_set_eq_hz(EQ_FREQ_200HZ,temp);

			break;

		case SLAVE_SET_EQ_500HZ:

			temp= POINT_MAX_GAIN*data[0]/100;

			MyContrl.eq_point_gain[2] = temp;

			cmd_rsp_buffer[0] = data[0];
			user_ble_send_packege(SLAVE_SET_EQ_500HZ, cmd_rsp_buffer, 0,SEND_CALLBACK);

			user_ble_set_eq_hz(EQ_FREQ_500HZ,temp);

			break;

		case SLAVE_SET_EQ_2KHZ:

			temp= POINT_MAX_GAIN*data[0]/100;
			MyContrl.eq_point_gain[3] = temp;
			cmd_rsp_buffer[0] = data[0];
			user_ble_send_packege(SLAVE_SET_EQ_2KHZ, cmd_rsp_buffer, 0,SEND_CALLBACK);

			user_ble_set_eq_hz(EQ_FREQ_2KHZ,temp);

			break;

		case SLAVE_SET_EQ_8KHZ:


		      temp= POINT_MAX_GAIN*data[0]/100;
			MyContrl.eq_point_gain[4] = temp;
			cmd_rsp_buffer[0] = data[0];
			user_ble_send_packege(SLAVE_SET_EQ_8KHZ, cmd_rsp_buffer, 0,SEND_CALLBACK);
			user_ble_set_eq_hz(EQ_FREQ_8KHZ,temp);

			break;

		case SLAVE_SET_EQ:
			printf("SET_EQ==%d\r\n",data[0]);
			MyContrl.eq_mode = data[0];
			user_ble_eq_mode_set(MyContrl.eq_mode);
			eq_mode = eq_mode_get_cur();
			cmd_rsp_buffer[0] = MyContrl.eq_point_gain[0]*100/POINT_MAX_GAIN;
			cmd_rsp_buffer[1] = MyContrl.eq_point_gain[1]*100/POINT_MAX_GAIN;
			cmd_rsp_buffer[2] = MyContrl.eq_point_gain[2]*100/POINT_MAX_GAIN;
			cmd_rsp_buffer[3] = MyContrl.eq_point_gain[3]*100/POINT_MAX_GAIN;
			cmd_rsp_buffer[4] = MyContrl.eq_point_gain[4]*100/POINT_MAX_GAIN;
			printf("\n%d,%d,%d,%d,%d\n",cmd_rsp_buffer[0],cmd_rsp_buffer[1],cmd_rsp_buffer[2],cmd_rsp_buffer[3]
				,cmd_rsp_buffer[4]);

			for (u8 i=0;i < 5;i++){
				if (cmd_rsp_buffer[i] > 100)
					cmd_rsp_buffer[i] = 100;
			}
			user_ble_send_packege(SLAVE_GET_EQ_POINT, cmd_rsp_buffer, 5,SEND_CALLBACK);


			break;

		case SLAVE_GET_EQ:

			cmd_rsp_buffer[0] = MyContrl.eq_mode;
			user_ble_send_packege(SLAVE_GET_EQ, cmd_rsp_buffer, 1,SEND_CALLBACK);
			break;
#endif
		case SLAVE_MUTE:
			user_mute(0xffff);
			user_ble_send_packege(SLAVE_MUTE, cmd_rsp_buffer, 0,SEND_CALLBACK);
			break;

		case SLAVE_UNMUTE:

			user_unmute(1);

			user_ble_send_packege(SLAVE_UNMUTE, cmd_rsp_buffer, 0,SEND_CALLBACK);
			break;
	}
	return ret;
}



#if TCFG_APP_MUSIC_EN

void play_sclust(void);
void get_file_name(void);




u16 user_ble_playctrl_data_handle(u16  command,u8* data,u8 datalen)
{
	u16 ret = BLE_PARSE_SUCCESS;

#if TCFG_APP_MUSIC_EN
	u8 cmd_rsp_buffer[32];
	u16 Cmd = command;
	u8 temp;
	u32 temp_filenum;
    int param_cnt = 0;
    int param[3];
	u8 playmode = data[0];
	memset(cmd_rsp_buffer,0,sizeof(cmd_rsp_buffer));
	printf("play ctrl cmd:%x\n",command);
  	switch(Cmd)
    {
    	case SLAVE_PLAY:
		   ret |= BLE_PARSE_TWS_NO_SYNC;
		   if (app_get_curr_task() == APP_MUSIC_TASK)
		   {
		   		if (music_is_pause() == true)
				{
		   			user_send_key_msg(KEY_MUSIC_PP);
		   		}
		   }
		   else if (app_get_curr_task() == APP_BT_TASK)
		   {
			   app_task_put_key_msg(KEY_MUSIC_PP, 0);
			//  user_send_cmd_prepare(USER_CTRL_AVCTP_OPID_PLAY, 0, NULL);
		   }
		   else if (app_get_curr_task() == APP_LINEIN_TASK)
		   {
			   user_unmute(1);

		   }
           user_ble_send_packege(Cmd, NULL, 0,SEND_CALLBACK);
	       break;

    	case SLAVE_PAUSE:
			ret |= BLE_PARSE_TWS_NO_SYNC;
			if (app_get_curr_task() == APP_MUSIC_TASK)
			{
				if (music_is_play() == true)
				 {
		   			user_send_key_msg(KEY_MUSIC_PP);
				 }
			}
             else if (app_get_curr_task() == APP_BT_TASK)
		   {
			  user_send_cmd_prepare(USER_CTRL_AVCTP_OPID_PAUSE, 0, NULL);
		   }
		 else if (app_get_curr_task() == APP_LINEIN_TASK)
		 	{
			 user_mute(0xffff);

		 	}

        	user_ble_send_packege(Cmd, NULL, 0,SEND_CALLBACK);
        	break;
    	case SLAVE_STOP:

        	break;
    	case SLAVE_NEXT:
			ret |= BLE_PARSE_TWS_NO_SYNC;

				user_send_key_msg(KEY_MUSIC_NEXT);
				
	 		user_ble_send_packege(SLAVE_NEXT, NULL, 0,SEND_CALLBACK);
        	break;

	    case SLAVE_PRE:
			ret |= BLE_PARSE_TWS_NO_SYNC;
				user_send_key_msg(KEY_MUSIC_PREV);
				
	 		user_ble_send_packege(SLAVE_PRE, NULL, 0,SEND_CALLBACK);
	        break;

	    case SLAVE_FF:
			ret |= BLE_PARSE_TWS_NO_SYNC;
			if (app_get_curr_task() == APP_MUSIC_TASK){
				user_send_key_msg(KEY_MUSIC_FF);
			}
	 		user_ble_send_packege(SLAVE_FF, NULL, 0,SEND_CALLBACK);
	        break;

	    case SLAVE_FB:
			ret |= BLE_PARSE_TWS_NO_SYNC;
			if (app_get_curr_task() == APP_MUSIC_TASK){
				user_send_key_msg(KEY_MUSIC_FR);
			}
	 		user_ble_send_packege(SLAVE_FB, NULL, 0,SEND_CALLBACK);
	        break;

    	case SLAVE_PLAY_PAUSE:
			ret |= BLE_PARSE_TWS_NO_SYNC;
			if (app_get_curr_task() == APP_MUSIC_TASK){
				user_send_key_msg(KEY_MUSIC_PP);
			}
	 		user_ble_send_packege(SLAVE_PLAY_PAUSE, cmd_rsp_buffer, 1,SEND_CALLBACK);
        	break;





		case SLAVE_SET_REPEAT_MODE:
			ret |= BLE_PARSE_TWS_NO_SYNC;

			printf("SLAVE_SET_REPEAT_MODE:%d,%d\n",data[0],playmode);
			if (app_get_curr_task() == APP_MUSIC_TASK){


                          switch(data[0])
                            {
                          case 0:
		        	playmode = FCYCLE_ALL;
                              break;

                          case 1:
		        	playmode = FCYCLE_ONE;
                              break;

                          case 2:
		        	playmode = FCYCLE_RANDOM;
                              break;

                          case 3:
		        	playmode = FCYCLE_FOLDER;
                              break;

                          default:
                              break;
                          }

				music_player_set_repeat_mode(playmode);
			}


    		cmd_rsp_buffer[0] = playmode;

        	user_ble_send_packege(SLAVE_SET_REPEAT_MODE, cmd_rsp_buffer, 1,SEND_CALLBACK);


        	break;
    	case SLAVE_GET_REPEAT_MODE:
			ret |= BLE_PARSE_TWS_NO_SYNC;
			if (app_get_curr_task() == APP_MUSIC_TASK){

                    switch(music_player_get_repeat_mode())
                            {
                          case FCYCLE_ALL:
		        	cmd_rsp_buffer[0] = 0;
                              break;

                          case FCYCLE_ONE:
		        	cmd_rsp_buffer[0] = 1;
                              break;

                          case FCYCLE_RANDOM:
		        	cmd_rsp_buffer[0] = 2;
                              break;

                          case FCYCLE_FOLDER:
		        	cmd_rsp_buffer[0] = 3;
                              break;

                          default:
                              break;
                          }

			}


        	user_ble_send_packege(SLAVE_GET_REPEAT_MODE, cmd_rsp_buffer, 1,SEND_CALLBACK);
        	break;

	    case SLAVE_DIR_SELECT_SONG:
			 ret |= BLE_PARSE_TWS_NO_SYNC;

		     break;

	    case SLAVE_SELECT_SONG:
			ret |= BLE_PARSE_TWS_NO_SYNC;
			if (app_get_curr_task() == APP_MUSIC_TASK){
				u32 sclust;
				//user_mute(300);

				sclust = (data[3]<<24)+(data[2]<<16)+(data[1]<<8) + data[0];

				   app_task_put_key_msg(KEY_MUSIC_PLAYE_BY_DEV_SCLUST, sclust);

				printf("sclust SELECT SONG==%x\r\n",sclust);
			}
		  	break;

    	case SLAVE_GET_PLAY_STATUS:
			if (app_get_curr_task() == APP_MUSIC_TASK)
			{
				user_send_msg(MSG_RETURN_PLAY_STATUS, 0, 0);
			}
        	break;

   		case SLAVE_GET_INC_SONG_INFO:

			if (app_get_curr_task() == APP_MUSIC_TASK)
			{
					temp_filenum = (data[0]<<8) + data[1];
					printf("GET SONG==%d\r\n",temp_filenum);

					param[0] = data[1] + (data[0]<<8);

				    user_send_msg(MSG_RETURN_SONG_NAME, &param[0], 4);
			}
		    break;

    	case SLAVE_GET_FILE_SUM:
			ret |= BLE_PARSE_TWS_NO_SYNC;

			temp_filenum = music_player_get_file_total();
			printf("GET file_total==%d\r\n",temp_filenum);

			cmd_rsp_buffer[0] = BYTE1(temp_filenum);
			cmd_rsp_buffer[1] = BYTE0(temp_filenum);
        	user_ble_send_packege(SLAVE_GET_FILE_SUM, cmd_rsp_buffer, 2,SEND_CALLBACK);
            break;
   	}
#endif
	return ret;
}

#endif

#endif
#if BYLE_APP_ENABLE&&TCFG_APP_MUSIC_EN//&&TCFG_APP_BT_EN

u8 selmode=0xff ;
static u8 mus_switch_id = 0;
static u8 mus_sta_id = 0;
static u16  set_mode_timer_id = 0;
app_module_id_e  CurModuleID = APP_ID_BLUETOOTH;
extern u16 linein_sel ;
static bool refresh_file_list = 0;
extern void ble_app_disconnect(void);
extern int key_event_remap(struct sys_event *e);
void client_clear_bonding_info(void);
void user_disconnect_clear_bond_info(void);
extern	 void ble_multi_client_disconnect(void);
extern char *music_player_get_dev_cur(void);

app_module_id_e user_get_cur_mode_id(void)
{
	app_module_id_e id = 0;
	if (app_get_curr_task() == APP_RTC_TASK){
		id = APP_ID_RTC;

#if TCFG_APP_MUSIC_EN
	}else if (app_get_curr_task() == APP_MUSIC_TASK){
		if(!strcmp(music_player_get_dev_cur(),"udisk0")){
			id = APP_ID_PLAYER_USB;
		}else{

			id = APP_ID_PLAYER_SD;
	        }
#endif
	}else if (app_get_curr_task() == APP_BT_TASK){
		id = APP_ID_BLUETOOTH;
	}else if (app_get_curr_task() == APP_FM_TASK){
		id = APP_ID_RADIO;
	}else if (app_get_curr_task() == APP_LINEIN_TASK){

		id = APP_ID_LINEIN;
	     #ifdef ENABLE_AUX_LR_CH
		 if(linein_sel==ENABLE_AUX_LR_CH)
		id = APP_ID_AUX;
	     #endif



	}else if (app_get_curr_task() == APP_RECORD_TASK){
		id = APP_ID_RECORDER;
	}
#if TCFG_APP_SPDIF_EN
	else if (app_get_curr_task() == APP_SPDIF_TASK){
		if(get_spidf_source()==SPDIF_OPT)
		id = APP_ID_OPT;
		if(get_spidf_source()==SPDIF_COA)
		id = APP_ID_COA;
		if(get_spidf_source()==SPDIF_HDMI)
		id = APP_ID_HDMI;
	}
	#endif
	return id;
}

void rsp_mode(void)
{
	uint8_t rsp_buf[10];
  	rsp_buf[0] = user_get_cur_mode_id();
	rsp_buf[1] = get_bt_connect_status() -BT_STATUS_INITING;


      	printf("rsp_mode!:%d\n",rsp_buf[0]);
      	user_ble_send_packege(SLAVE_GET_MODE, rsp_buf, 2,SEND_NOW);
}

void set_app_mode(u8 mode)
{
	selmode = mode;
		 printf("SLAVE_SELECT_MODE_OK==%d	set_mode_timer_id =%d\r\n",selmode,set_mode_timer_id);
		if (set_mode_timer_id == 0){
			set_mode_timer_id =sys_timeout_add(NULL,set_mode,400);// set_app_timer(TIMER_TYPE_SINGLE_SHOT, 400 , set_mode);
		//	 app_mode_sel(selmode);//, selmodedata);
		  // selmode=0XFF;
		}
		else
			{
			   sys_timer_re_run(set_mode_timer_id);// restart_app_timer(set_mode_timer_id);
			  set_mode_timer_id =sys_timeout_add(NULL,set_mode,400);
			}
	

}




#if TCFG_APP_MUSIC_EN
UI_DEVICE user_get_cur_dev(void)
{
	UI_DEVICE dev = 0;

	if(!strcmp(music_player_get_dev_cur(),"udisk0")){
		dev = USB_DEVICE;
	}else if(!strcmp(music_player_get_dev_cur(),"sd1")){
		dev = SD1_DEVICE;
	}else if(!strcmp(music_player_get_dev_cur(),"sd0")){
		dev = SD0_DEVICE;
	}

	return dev;
}


void user_rsp_play_status(void)
{
#if TCFG_APP_MUSIC_EN

	u8	 cmd_rsp_buffer[20];

	 u8 play_mode;
	 u16 cur_flie_num = music_player_get_file_cur();
	 u16 total = music_player_get_file_total();
	 u16 total_time = music_player_get_dec_total_time();
	 u16 cur_time = music_player_get_dec_cur_time();
	 u8 play_sta =0;
	 u32 sclust = music_player_get_file_sclust();
	 printf("ret sclust2 :%d",sclust);
	 if (file_dec_is_play()){
		play_sta = 0;
	 }else if (file_dec_is_pause()){
		play_sta = (1<<1);
	 }
	 cmd_rsp_buffer[0] = user_get_cur_dev();
	 cmd_rsp_buffer[1] = play_sta;

	 cmd_rsp_buffer[2] = 0;
	 cmd_rsp_buffer[3] = (cur_flie_num>>8)&0xff;
	 cmd_rsp_buffer[4] = cur_flie_num&0xff;
	 cmd_rsp_buffer[5] = (total>>8)&0xff;
	 cmd_rsp_buffer[6] = total&0xff;
	 cmd_rsp_buffer[7] = (total_time>>8)&0xff;
	 cmd_rsp_buffer[8] = (total_time)&0xff;
	 cmd_rsp_buffer[9] = (cur_time>>8)&0xff;
	 cmd_rsp_buffer[10] = (cur_time&0xff);
	 cmd_rsp_buffer[11] = BYTE0(sclust);
	 cmd_rsp_buffer[12] = BYTE1(sclust);
	 cmd_rsp_buffer[13] = BYTE2(sclust);
	 cmd_rsp_buffer[14] = BYTE3(sclust);
     user_ble_send_packege(SLAVE_GET_PLAY_STATUS, cmd_rsp_buffer, 15,SEND_CALLBACK);
#endif
}




static void mus_file_list_refresh(void *priv)
{
	P_FUNC;
	user_send_msg(MSG_MUS_FILE_LIST_REFLESH, 0,0);
	mus_switch_id =0;

}
static void mus_status_reflesh(void *priv)
{
	P_FUNC;
	mus_sta_id = 0;
	user_send_msg(MSG_RETURN_PLAY_STATUS, 0,0);
}


/**
 *  \brief    user_reflesh_play_state
 *  \note     进入mp3模式后再刷新列表 用在需要切换设备场合
 *  \retval
 *
 */
void user_reflesh_play_state(void)
{

	if (mus_sta_id == 0){
		mus_sta_id = sys_timeout_add( 0, mus_status_reflesh,100 );
	}


	if (refresh_file_list)
	{
		refresh_file_list = 0;
		if (mus_switch_id == 0){
			mus_switch_id = sys_timeout_add( 0,  mus_file_list_refresh, 200 );
		}
	}

}
/**
 *  \brief    reflesh_file_list_delay
 *  \note     进入mp3模式后再刷新列表 用在需要切换设备场合
 *  \retval
 *
 */
static void reflesh_file_list_delay(void)
{
	refresh_file_list = TRUE;
}


/**
 *  \brief    reflesh_file_list_direct
 *  \note     直接刷新当前显示列表 用在无需切换设备场合
 *  \retval
 *
 */
static void reflesh_file_list_direct(void)
{
	if (mus_switch_id == 0){
		mus_switch_id = sys_timeout_add( 0,  mus_file_list_refresh, 10 );
	}
}
/**
 *  \brief    user_play_file_by_sclust
 *  \note     sclust 文件簇播放
 *  \retval
 *
 */
 extern int music_player_play_by_sclust(char *logo, u32 sclust);

void user_play_file_by_sclust(int sclust)
{
	if(app_get_curr_task() == APP_MUSIC_TASK){

		if(!strcmp(music_player_get_dev_cur(),"sd0"))
		{
			music_player_play_by_sclust("sd0",sclust); //music_play_msg_post(3, MPLY_MSG_FILE_BY_DEV_SCLUST, (int)"sd0", sclust);

		}
		else if(!strcmp(music_player_get_dev_cur(),"sd1"))
		{
		music_player_play_by_sclust("sd1",sclust);//	music_play_msg_post(3, MPLY_MSG_FILE_BY_DEV_SCLUST, (int)"sd1", sclust);

		}
		else if(!strcmp(music_player_get_dev_cur(),"udisk0"))
		{
			printf("ret sclust :%d",sclust);
		music_player_play_by_sclust("udisk0",sclust);//	music_play_msg_post(3, MPLY_MSG_FILE_BY_DEV_SCLUST, (int)"udisk", sclust);

		}
	}

}

static u8 task_switch_flag = 0;
void set_task_switch( u8 data)
{
	task_switch_flag = data;
}
bool get_task_switch(void)
{
	return task_switch_flag;
}
void user_ble_play_sd(void)
{


}
void user_ble_play_usb(void)
{



}
void user_mus_switch_ok(void)
{
	uint8_t rsp_buf[10];
      if(get_task_switch())
      {
      	set_task_switch(0);
  	rsp_buf[0] = user_get_cur_mode_id();
  	rsp_buf[1] = user_get_cur_dev();
      	printf("get file info!:%d,%d\n",rsp_buf[0],rsp_buf[1]);
      	user_ble_send_packege(SLAVE_MUSIC_PLAY_COMPLAETE, rsp_buf, 2,SEND_NOW);
      }
}




#endif

bool is_usb_online(void)
{
  if (dev_manager_online_check_by_logo("udisk0", 0))
  	 return 1;
  else
  	 return 0;
}

bool is_sd_online(void)
{
  if (dev_manager_online_check_by_logo("sd1", 0)||dev_manager_online_check_by_logo("sd0", 0))
  	 return 1;
  else
  	 return 0;
}



static u16 app_mode_sel(u8 mode)// u8* data)
{
	u16 result = BLE_PARSE_SUCCESS;
	result |= BLE_PARSE_SWITCH_MODE;
	u8 cmd_rsp_buffer[30];
	switch (mode)
	{
		case APP_ID_RTC:
			if (app_get_curr_task() != APP_RTC_TASK){
				app_task_switch_to(APP_RTC_TASK);
			}
			cmd_rsp_buffer[0] = mode;
			user_ble_send_packege(SLAVE_SELECT_MODE, cmd_rsp_buffer, 1,SEND_CALLBACK);
			break;
#if TCFG_APP_MUSIC_EN
		case  APP_ID_PLAYER_SD:
			if (get_task_switch())
			{
				break;
			}
			if (app_get_curr_task() != APP_MUSIC_TASK){

				if(dev_manager_check_by_logo("sd1")||dev_manager_check_by_logo("sd0"))
				{
				app_task_switch_to(APP_MUSIC_TASK);//	app_task_switch(APP_NAME_MUSIC, ACTION_APP_MAIN, "sd1");
					//reflesh_file_list_delay();
					set_task_switch(1);
					cmd_rsp_buffer[0] = 0X55;
					user_ble_send_packege(SLAVE_SELECT_MODE, cmd_rsp_buffer, 1 , SEND_NOW);

					if(dev_manager_check_by_logo("sd1")&&MyContrl.last_music_dev!=SD1_DEV)
						music_start_play_by_dev(SD1_DEV);
					else  if(dev_manager_check_by_logo("sd0")&&MyContrl.last_music_dev!=SD0_DEV)
						music_start_play_by_dev(SD0_DEV);
					break;
				}else{
					result |= BLE_PARSE_ERROR;
					rsp_mode();	//APP点亮的SD图标切换回蓝牙图标
				}

			}
			else
			{
					if(!strcmp(music_player_get_dev_cur(),"udisk0"))
					{
						if(dev_manager_check_by_logo("sd1")||dev_manager_check_by_logo("sd0"))
							{
							//reflesh_file_list_delay();
				                      app_task_put_key_msg(KEY_MUSIC_CHANGE_DEV, 0);
							//music_play_msg_post(1, MPLY_MSG_CHG_DEV);
							set_task_switch(1);
							printf("#A\n");

						    }
						else {
							printf("SD not existed, USB cannot switch to SD###########,line=%d\n",__LINE__);
							rsp_mode();
						}
					}else{
						//if(dev_manager_check_by_logo("sd1")||dev_manager_check_by_logo("sd0")){
							reflesh_file_list_direct();
							set_task_switch(1);
							printf("#b\n");
						//}else{
						//	result |= BLE_PARSE_ERROR;
						//	printf("***rsp_mode,line=%d\n",__LINE__);
						//rsp_mode();
						//	printf("#C\n");
						//}
					}

			}
			break;

		case  APP_ID_PLAYER_USB:
			if (get_task_switch())
			{
				break;
			}
				printf("set_mode usb==%d\r\n",app_get_curr_task());

			if (app_get_curr_task() != APP_MUSIC_TASK){
                              						printf("#E\n");

				if(is_usb_online())
				{
											printf("#F\n");

					app_task_switch_to(APP_MUSIC_TASK);//, ACTION_APP_MAIN, "udisk");
				//	reflesh_file_list_delay();
					cmd_rsp_buffer[0] = 0X55;
					set_task_switch(1);
					user_ble_send_packege(SLAVE_SELECT_MODE, cmd_rsp_buffer, 1,SEND_NOW);

					if(dev_manager_check_by_logo("udisk0")&&MyContrl.last_music_dev!=USB_DEV)
						music_start_play_by_dev(USB_DEV);
					break;
				}else{
					result |= BLE_PARSE_ERROR;
					rsp_mode();	//APP点亮的USB图标切换回蓝牙图标
				}

			}
			else
			{
				if(strcmp(music_player_get_dev_cur(),"udisk0"))
					{
						printf("#E\n");
				         if(is_usb_online())
							{
				                      app_task_put_key_msg(KEY_MUSIC_CHANGE_DEV, 0);
							//reflesh_file_list_delay();
							set_task_switch(1);
							printf("#F\n");
						}
					else {
						result |= BLE_PARSE_ERROR;
						printf("USB not existed, SD cannot switch to USB###########,line=%d\n",__LINE__);
    					rsp_mode();	//APP点亮的USB图标切换回SD卡图标
					}
					}else{
			              //        if(is_usb_online())
							//{
							reflesh_file_list_direct();
							set_task_switch(1);
							printf("#G\n");
						//}else{
						//	printf("#H\n");
						//printf("***rsp_mode,line=%d\n",__LINE__);
    					//rsp_mode();	//APP点亮的USB图标切换回SD卡图标
						//	result |= BLE_PARSE_ERROR;
						//}
					}

			}


			break;
#endif
		case  APP_ID_BLUETOOTH:
			if (app_get_curr_task() != APP_BT_TASK){
				app_task_switch_to(APP_BT_TASK);
			}
			cmd_rsp_buffer[0] = mode;
			user_ble_send_packege(SLAVE_SELECT_MODE, cmd_rsp_buffer, 1,SEND_CALLBACK);

			break;
#if TCFG_APP_FM_EN

		case  APP_ID_RADIO:
			if (app_get_curr_task() == APP_FM_TASK){
				printf("set rsp time out\n");
				sys_timeout_add(NULL, user_fm_rsp_status, 400);
				sys_timeout_add(NULL, user_fm_rsp_status, 1000);
				//sys_timeout_add(NULL, user_fm_rsp_status, 2000);

				break;

			}
			app_task_switch_to(APP_FM_TASK);
			cmd_rsp_buffer[0] = mode;
			user_ble_send_packege(SLAVE_SELECT_MODE, cmd_rsp_buffer, 1,SEND_CALLBACK);
			break;
#endif

#if TCFG_APP_LINEIN_EN

		case  APP_ID_LINEIN:
                  #ifdef ENABLE_AUX_LR_CH

		      if(linein_sel==ENABLE_AUX_LR_CH&&(app_get_curr_task() == APP_LINEIN_TASK))
		      	{
		      		  linein_sel=TCFG_LINEIN_LR_CH;
			app_task_put_key_msg(KEY_LINE_SET_SOURCE, 0);
			  //  extern  void switch_line_input(u8 channl);
                    //    switch_line_input(TCFG_LINEIN_LR_CH);

		      	} else
                   #endif

			if (linein_is_online()&&(app_get_curr_task() != APP_LINEIN_TASK))
			{
				app_task_switch_to(APP_LINEIN_TASK);
			}
			   linein_sel=TCFG_LINEIN_LR_CH;

			cmd_rsp_buffer[0] = mode;
			user_ble_send_packege(SLAVE_SELECT_MODE, cmd_rsp_buffer, 1,SEND_CALLBACK);
			break;
#endif

     #ifdef ENABLE_AUX_LR_CH

		case  APP_ID_AUX:

		      if(linein_sel==TCFG_LINEIN_LR_CH&&(app_get_curr_task() == APP_LINEIN_TASK))
		      	{

			  linein_sel=ENABLE_AUX_LR_CH;
			app_task_put_key_msg(KEY_LINE_SET_SOURCE, 0);
			    //extern  void switch_line_input(u8 channl);
                      //  switch_line_input(ENABLE_AUX_LR_CH);

		      	} else
		      		{
			      linein_sel=ENABLE_AUX_LR_CH;
			      app_task_switch_to(APP_LINEIN_TASK);
		      		}
			cmd_rsp_buffer[0] = mode;
			user_ble_send_packege(SLAVE_SELECT_MODE, cmd_rsp_buffer, 1,SEND_CALLBACK);
			break;
#endif



#if TCFG_APP_SPDIF_EN

		case APP_ID_COA :
                      if (app_get_curr_task() != APP_SPDIF_TASK)
       			{
       			set_spidf_source(SPDIF_COA);
       			app_task_switch_to(APP_SPDIF_TASK);
       			}
       		      else if(get_spidf_source()!=SPDIF_COA)
       		      	{
			  set_spidf_source(SPDIF_COA);
			app_task_put_key_msg(KEY_SPDIF_SET_SOURCE, 0);


       			//switch_spdif_input_port(SPDIF_COA);
       		      	}

			cmd_rsp_buffer[0] = mode;
			user_ble_send_packege(SLAVE_SELECT_MODE, cmd_rsp_buffer, 1,SEND_CALLBACK);
			break;

		case  APP_ID_OPT:
                      if (app_get_curr_task() != APP_SPDIF_TASK)
       			{
       			set_spidf_source(SPDIF_OPT);
       			app_task_switch_to(APP_SPDIF_TASK);
       			}
       		      else if(get_spidf_source()!=SPDIF_OPT)
       		      	{

			set_spidf_source(SPDIF_OPT);
			  app_task_put_key_msg(KEY_SPDIF_SET_SOURCE, 0);
       			//switch_spdif_input_port(SPDIF_OPT);
       		      	}
			cmd_rsp_buffer[0] = mode;
			user_ble_send_packege(SLAVE_SELECT_MODE, cmd_rsp_buffer, 1,SEND_CALLBACK);
			break;
		case  APP_ID_HDMI:
                      if (app_get_curr_task() != APP_SPDIF_TASK)
       			{
       			set_spidf_source(SPDIF_HDMI);
       			app_task_switch_to(APP_SPDIF_TASK);
       			}
       		      else if(get_spidf_source()!=SPDIF_HDMI)
       		      	{
			  set_spidf_source(SPDIF_HDMI);
			app_task_put_key_msg(KEY_SPDIF_SET_SOURCE, 0);


       			//switch_spdif_input_port(SPDIF_HDMI);
       		      	}
			cmd_rsp_buffer[0] = mode;
			user_ble_send_packege(SLAVE_SELECT_MODE, cmd_rsp_buffer, 1,SEND_CALLBACK);
			break;
#endif
		case  APP_ID_IDLE:
			//app_task_switch(APP_NAME_IDLE, ACTION_APP_MAIN, NULL);
			app_task_switch_to(APP_IDLE_TASK);

			cmd_rsp_buffer[0] = mode;
			user_ble_send_packege(SLAVE_SELECT_MODE, cmd_rsp_buffer, 1,SEND_CALLBACK);
			break;
	}


	return result;
}

void set_mode(void *priv)
{
	set_mode_timer_id = 0;

	printf("set_mode999999999999999==%d\r\n",selmode);
	if(selmode!=0xff)
	app_mode_sel(selmode);//, selmodedata);

}

#endif


