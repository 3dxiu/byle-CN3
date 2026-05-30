#include "system/includes.h"
#include "system/event.h"
#include "app_config.h"
#include "system/includes.h"
#include "cpu.h"
#include "common/app_common.h"
#include "app_main.h"
#include "audio_config.h"
#include "avctp_user.h"
#include "tone_player.h"
#include "byle_include.h"

#if KWS_TONE_EN && defined(BYLE_KWS_ASR)

// #include "tone_resource.h"
extern int byle_kws_user_start(engine_kws_mode engine_mode);

#define LOG_TAG_CONST USER_PLAYER
#define LOG_TAG "[USER_PLAYER]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
/* #define LOG_DUMP_ENABLE */
#define LOG_CLI_ENABLE
#include "debug.h"
extern byle_kws_ctl gByle_kws_ctl;

#define MAX_TONE_LIST_NUM 5

typedef struct {
    u8 play_index;
    int state;
    u8 play_list_cnt;
    u16 play_list[MAX_TONE_LIST_NUM];
} BylePlayer;
static BylePlayer g_byle_player;

/*******************************************************************************
 * yk :
*******************************************************************************/
void kws_tone_end_callback(void *priv, int flag)
{
    u8 i;

	//--------------------------------------
	//yk：(每一段)播报完毕更新唤醒时间
	#if (KWS_CMD_MODE == ENGINE_KWS_MODE_WAKEUP)//只针对有唤醒词应用
	if(gByle_kws_ctl.kws_asr_time_out_cnt) {
		byle_kws_timer_out_set(BYLE_ASR_TIMEOUT);
	}
	#endif

	#ifdef BYLE_KWS_ASR
    kws_tone_end_check();
    kws_tone_end_ctrl();
	#endif

    g_byle_player.state = 0;
    gByle_kws_ctl.is_audio_on = 0;

	//--------------------------------------
	#if TCFG_APP_BT_EN && TCFG_USER_BT_CLASSIC_ENABLE
    if (app_get_curr_task() == APP_BT_TASK) {
        bt_drop_a2dp_frame_stop();
		if (a2dp_get_status() != BT_MUSIC_STATUS_STARTING) {
			#ifdef MUTE_PORT
			PA_MUTE();
			#endif
			#ifdef MUTE_PORT1
			PA_MUTE1();
			#endif
			gByle_kws_ctl.is_audio_on=0;
		}
    }
	#endif

	#if BYLE_UATR_ENABLE
	set_tone_play_state(0);
	#endif

    printf("TTS END stop=%d\n", gByle_kws_ctl.is_audio_on);
    //yk: 播报结束
	yk_play_end_callback();
}

int byle_tone_play_with_callback_by_index(u16 index,
                                          u8 preemption,
                                          void (*evt_handler)(void *priv, int flag),
                                          void *evt_priv)
{
    if (index >= BYLE_KWS_IDEX_TONE_NONE) {
        return -1;
    }
    //yk: 播报启动
	yk_play_start_callback();

    char *single_file[2] = {NULL};
    single_file[0] = (char *)Byle_kws_tone_index[index];
    single_file[1] = NULL;

    printf("play single_file name=%s", single_file[0]);
    g_byle_player.state = 1;

    int play_ok = tone_play_open_with_callback(single_file, 0, preemption, kws_tone_end_callback, evt_priv);
    if (play_ok == 0) {
		#if TCFG_APP_BT_EN && TCFG_USER_BT_CLASSIC_ENABLE
        if (app_get_curr_task() == APP_BT_TASK) {
            bt_drop_a2dp_frame_start();
        }
		#endif
    } else {
        g_byle_player.state = 0;
        //yk: 播报结束
		yk_play_end_callback();
        printf("user_play_filenum  %d error	", g_byle_player.play_index);
    }

    return play_ok;
}

int set_tone_play_state(u8 state)
{
    u8 cmd_data[2];

	#if BYLE_UATR_ENABLE
    cmd_data[0] = get_user_play_state();
    uart_send_cmd(KWS_SET_TONE_STATUS, cmd_data);
	#endif
    return 0;
}

int user_play_filenum(int play_num)
{
    g_byle_player.play_index = play_num;
    printf("user_play_filenum %d  ", play_num);

	#if BYLE_UATR_ENABLE
    set_tone_play_state(1);
	#endif

    return byle_tone_play_with_callback_by_index(play_num, 1, NULL, (void *)g_byle_player.play_index);
}

int get_user_play_state(void)
{
    return g_byle_player.state;
}

void delete_char(char *str)
{
	u16 i, j;
	for (i = 0, j = 0; str[i] != '\0'; i++) {
		if ((str[i] >= '0' && str[i] <= '9') || str[i] == ',') {
			if(i != j) {
				str[j] = str[i];
			}
			j++;
		}
	}
	str[j] = '\0';
}

int user_player_by_name(char *name)
{
    u16 i = 0;
    u16 tone_num = 1;
    char name_temp[5];
    char rename[strlen(name) + 1];

	#ifdef BYLE_KWS_ASR
    if (gByle_kws_ctl.vioce_off == 1) {
        return -1;
    }
	#endif

    if (strlen(name) < 3) {
		#if BYLE_UATR_ENABLE
		set_tone_play_state(0);
		#endif
        printf("name_len=%s  \n", name);
        return -1;
    }

    memset(rename, 0, strlen(name) + 1);
    memcpy(rename, name, strlen(name));
    delete_char(rename);//yk:

    //yk:"ddd,ddd,...,ddd"按"ddd,"形式每个播报占4字符。最后一个只有"ddd"，补充1个字符
    tone_num = (strlen(name) + 1) / 4;
    if (tone_num > 1) {//yk: 原来的方式为，多个播报，随机一个
        printf("tone_num=%d  \n", tone_num);
        i += rand32() % tone_num;
        memset(name_temp, 0, 5);
        memcpy(name_temp, rename + i * 4, 3);
        printf("name_temp=%s rename=%s \n", name_temp, rename);
        memset(rename, 0, strlen(name) + 1);
        memcpy(rename, name_temp, strlen(name_temp));
        printf("rename end=%s\n", rename);
    }

    for (i = 0; i < sizeof(Byle_kws_tone_index) / sizeof(Byle_kws_tone_index[0]); i++) {
        if (strstr(Byle_kws_tone_index[i], rename)) {
            printf("find  name=%s\n", rename);
            g_byle_player.play_list_cnt = 0;
            return user_play_filenum(i);
        }
    }
    printf("no  find  name=%s\n", rename);

	#if BYLE_UATR_ENABLE
	set_tone_play_state(1);
	#endif

    return 0;
}

/*******************************************************************************
 * yk : yk定义相关播报api
*******************************************************************************/
#if 1
int _tone_play_with_callback_by_list(u16 *list,
												u8 num,
                                          		u8 preemption,
                                          		void (*evt_handler)(void *priv, int flag),
                                         	 	void *evt_priv)
{
	int i;

	//yk: 播报启动
	yk_play_start_callback();

    char *file_list[MAX_TONE_LIST_NUM + 1] = {NULL};
    for(i=0; i<num; i++) {
		file_list[i] = (char *)Byle_kws_tone_index[list[i]];
    }
    file_list[i] = NULL;

    g_byle_player.state = 1;

    int play_ok = tone_play_open_with_callback(file_list, 0, preemption, kws_tone_end_callback, evt_priv);
    if (play_ok == 0) {
		#if TCFG_APP_BT_EN && TCFG_USER_BT_CLASSIC_ENABLE
        if (app_get_curr_task() == APP_BT_TASK) {
            bt_drop_a2dp_frame_start();
        }
		#endif
    } else {
        g_byle_player.state = 0;
		//yk: 播报结束
        yk_play_end_callback();
    }

    return play_ok;
}

int _play_id_list(u8 *list, u8 num)
{
	#ifdef BYLE_UATR_ENABLE
    set_tone_play_state(1);
	#endif

    return _tone_play_with_callback_by_list(list, num, 1, NULL, (void *)num);
}
#endif

int user_play_direct(int playType, char *name)
{
	u16 i = 0,j = 0;
	u16 tone_num = 1;
	char name_temp[5];
	char rename[strlen(name) + 1];

	#ifdef BYLE_KWS_ASR
    if (gByle_kws_ctl.vioce_off == 1) {
        return -1;
    }
	#endif

	if(strlen(name)<3) {
		printf("name_len=%s\n",name);
		return -1;
	}
	memset(rename, 0, strlen(name) + 1);
	memcpy(rename, name, strlen(name));
	delete_char(rename);

	//yk:每个播报3个数字,多个播报逗号隔开,形如“ddd,”，最后一个播报差一个逗号
	tone_num = (strlen(rename) + 1) / 4;
	printf("tone_num = %d, rename = %s", tone_num, rename);
	g_byle_player.play_list_cnt = 0;

	//------------------随机播报------------------------------------------------
	if(playType==YK_PLAY_RANDOM) {
		i = rand32() % tone_num;
		memset(name_temp, 0, 5);
		memcpy(name_temp, rename + i*4, 3);
		for (j = 0; j < sizeof(Byle_kws_tone_index) / sizeof(Byle_kws_tone_index[0]); j++) {
			if (strstr(Byle_kws_tone_index[j], name_temp)) {
				g_byle_player.play_list[g_byle_player.play_list_cnt++] = j;
				break;
			}
		}

	//------------------组合播报------------------------------------------------
	} else if (playType==YK_PLAY_ORDER) {
		for(i=0; i<tone_num; i++) {
			if(g_byle_player.play_list_cnt >= MAX_TONE_LIST_NUM) {
				break;
			}
			memset(name_temp, 0, 5);
			memcpy(name_temp, rename + i*4, 3);
			for (j = 0; j < sizeof(Byle_kws_tone_index) / sizeof(Byle_kws_tone_index[0]); j++) {
				if (strstr(Byle_kws_tone_index[j], name_temp)) {
					g_byle_player.play_list[g_byle_player.play_list_cnt++] = j;
					break;
				}
			}
		}

	//------------------无效播报------------------------------------------------
	} else {
		return -1;
	}

	if(g_byle_player.play_list_cnt > 0) {
		_play_id_list(g_byle_player.play_list, g_byle_player.play_list_cnt);
		return 0;
	} else {
		return -1;
	}
}

//------------------------------------------------------------------------------
int user_play_file(u8 playType, char *fileName)
{
	if(strlen(fileName)>=3) {//有效音频名三位数字
		g_byle_player.play_list_cnt = 0;
		tone_play_stop();

		#if (KWS_CMD_MODE == ENGINE_KWS_MODE_WAKEUP)
	    if (gByle_kws_ctl.kws_asr_time_out_cnt) {
	        byle_kws_timer_out_set(BYLE_ASR_TIMEOUT);
	    }
	    gByle_kws_ctl.user_play_tone_after_word_mode = gByle_kws_ctl.state;
		#endif
		os_taskq_post_event("byle_tone", 3, KEY_YK_PLAY_EVENT, playType, fileName);
	}

	return 0;
}

int user_play_id(u16 fileId)
{
	if(fileId < BYLE_KWS_IDEX_TONE_NONE) {
		g_byle_player.play_list_cnt = 0;
		tone_play_stop();
		kws_play_tone(fileId);
	}

	return 0;
}

/*******************************************************************************
 * yk :
 ******************************************************************************/
extern void user_set_app_audio_volume(u8 volume_val);
static void _save_volume(void)
{
	s8 cur_vol = app_audio_get_volume(app_audio_get_state());
	syscfg_write(VM_YK_VOL_INFO, &cur_vol, sizeof(cur_vol));//yk：保存音量
}

int user_player_set_volume(u8 volume)//yk：
{
	int max_vol = get_max_sys_vol();
	user_set_app_audio_volume(volume>max_vol?max_vol:volume);
	_save_volume();
	return 0;
}

int user_player_set_volume_min(void)
{
#if BT_SUPPORT_MUSIC_VOL_SYNC && TCFG_APP_BT_EN
	if(app_get_curr_task() == APP_BT_TASK) {
		app_var.music_volume = USER_MIN_VOL;
		vol_sync_phone(USER_MIN_VOL);
	}
	//else
#endif

    user_set_app_audio_volume(USER_MIN_VOL);
	_save_volume();
    return 0;
}

int user_player_set_volume_max(void)
{
#if BT_SUPPORT_MUSIC_VOL_SYNC && TCFG_APP_BT_EN
	if(app_get_curr_task() == APP_BT_TASK) {
		app_var.music_volume = app_audio_get_max_volume();
		vol_sync_phone(app_var.music_volume);
	}
	//  else
#endif

    s8 max_vol = get_max_sys_vol();
	if (USER_MAX_VOL < max_vol) {
		max_vol = USER_MAX_VOL;
	}
	user_set_app_audio_volume(max_vol);
	_save_volume();
    return 0;
}

int user_player_set_volume_mid(void)
{
#if BT_SUPPORT_MUSIC_VOL_SYNC && TCFG_APP_BT_EN
	if(app_get_curr_task() == APP_BT_TASK) {
		app_var.music_volume = USER_MID_VOL;
		vol_sync_phone(USER_MID_VOL);
	}
	//	else
#endif

    user_set_app_audio_volume(USER_MID_VOL);
	_save_volume();
    return 0;
}

int user_player_set_volume_up(void)
{
#if BT_SUPPORT_MUSIC_VOL_SYNC && TCFG_APP_BT_EN
	if(app_get_curr_task() == APP_BT_TASK) {
		volume_up();
		volume_up();
		return 0;
	}
	else
#endif
	{
		int ret = 0;
	    s8 max_vol = get_max_sys_vol();
		if (USER_MAX_VOL < max_vol) {
			max_vol = USER_MAX_VOL;
		}
		s8 cur_vol = app_audio_get_volume(app_audio_get_state());
		if (cur_vol >= max_vol) {
			user_set_app_audio_volume(max_vol);
			ret = 2;
		} else {
			app_audio_volume_up(USER_STEP_VOL);
			ret = 0;
		}
	    _save_volume();
		return ret;
	}
}

int user_player_set_volume_down(void)
{
    int ret = 0;
	s8 cur_vol = app_audio_get_volume(app_audio_get_state());
	if (cur_vol <= USER_MIN_VOL) {
		user_set_app_audio_volume(USER_MIN_VOL);
		ret  = 1;
	} else {
		#if BT_SUPPORT_MUSIC_VOL_SYNC && TCFG_APP_BT_EN
	    if(app_get_curr_task() == APP_BT_TASK) {
		    volume_down();
		    volume_down();
	    }
		else
		#endif
		{
			app_audio_volume_down(USER_STEP_VOL);
			ret = 0;
		}
	}
	_save_volume();
	return ret;
}
/*******************************************************************************
 * yk :
*******************************************************************************/
#else

int user_play_direct(int playType, char *name)
{
	//
}

int user_play_file(u8 playType, char *fileName)
{
	//
}

int user_play_id(u16 fileId)
{
	//
}

//------------------------------------------------------------------------------
int user_player_set_volume(u8 volume)
{
	//
}

int user_player_set_volume_min(void)
{
	//
}

int user_player_set_volume_max(void)
{
	//
}

int user_player_set_volume_mid(void)
{
	//
}

int user_player_set_volume_up(void)
{
	//
}

int user_player_set_volume_down(void)
{
	//
}

#endif //KWS_TONE_EN && defined(BYLE_KWS_ASR)
