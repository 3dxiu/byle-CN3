#include "typedef.h"
#include "app_main.h"
#include "app_config.h"
#include "bt/vol_sync.h"
#include "tone_player.h"
#include "app_task.h"
#include "avctp_user.h"

#if TCFG_APP_BT_EN

u8 vol_sys_tab[17] =  {0, 1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 30};
const u8 vol_sync_tab[17] = {0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104, 112, 120, 127};

extern u8 get_max_sys_vol(void);
extern bool get_esco_busy_flag(void);
u8 is_phone_music_same_vol(u8 volume)
{
    u8 i = 0;
  for (i = 0; i < 17; i++)
  	{
        if(volume==vol_sys_tab[i])
           return i+1;
  	}
   return 0;

}
u8 get_phone_grade_vol(u8 volume)
{
    u8 i = 0;
  for (i = 0; i < 17; i++)
  	{
        if(volume==vol_sync_tab[i])
           return i;
  	}
   return 0;

}

void vol_sys_tab_init(void)
{
#if BT_SUPPORT_MUSIC_VOL_SYNC
#if 1
    u8 i = 0;
    u8 max_vol = get_max_sys_vol();
    for (i = 0; i < 17; i++) {
        vol_sys_tab[i] = i * max_vol / 16;
    }
#else
    u8 i = 0;
    u8 max_vol = get_max_sys_vol();
    vol_sys_tab[0] = 0;

    //最大音量<16，补最大值
    if (max_vol <= 16) {
        for (i = 1; i <= max_vol; i++) {
            vol_sys_tab[i] = i;
        }
        for (; i < 17; i++) {
            vol_sys_tab[i] = max_vol;
        }
    } else {
        u8 j = max_vol - 16;
        u8 k = 1;
        for (i = 1; i <= max_vol; i++) {
            /* g_printf("i=%d j=%d  k=%d",i,j,k); */
            if (i % 2) {
            } else {
                //忽略多余的级数
                if (j > 0) {
                    j--;
                    continue;
                }
            }

            if (k < 17) {
                vol_sys_tab[k] = i;
            }
            k++;
        }

        vol_sys_tab[16] = max_vol;
    }

#endif
#if 1
    for (i = 0; i < 17; i++) {
        g_printf("[%d]:%d ", i, vol_sys_tab[i]);
    }
#endif
#endif //BT_SUPPORT_MUSIC_VOL_SYNC
}

//注册给库的回调函数，用户手机设置设备音量

bool is_phone_set_vol=0;
void set_music_device_volume(int volume)
{
#if BT_SUPPORT_MUSIC_VOL_SYNC
    s16 music_volume;
#if (TCFG_DEC2TWS_ENABLE)
    extern u8 get_a2dp_start_flag();
    extern u8 is_tws_all_in_bt();
    if (!is_tws_all_in_bt() && !get_a2dp_start_flag()) { //get_a2dp_start_flag为了防止后台模式时手机播放音乐回到蓝牙模式后音量同步被过滤掉
        return;
    }
#endif

    //音量同步最大是127，请计数比例
    if (volume > 127) {
        /*log_info("vol %d invalid\n",  volume);*/
#if TCFG_VOL_RESET_WHEN_NO_SUPPORT_VOL_SYNC
        /*不支持音量同步的设备，默认设置到最大值，可以根据实际需要进行修改。
         注意如果不是最大值，设备又没有按键可以调音量到最大，则输出也就达不到最大*/
        music_volume = get_max_sys_vol();
        log_i("unsupport vol_sync,reset vol:%d\n", music_volume);
        app_audio_set_volume(APP_AUDIO_STATE_MUSIC, music_volume, 1);
#endif
        return;
    }
    if (tone_get_status() || get_esco_busy_flag()) {
        log_i("It's not smart to sync a2dp vol now\n");
        app_var.music_volume = vol_sys_tab[(volume + 1) / 8];
        return;
    }
    /* s16 music_volume = (volume * get_max_sys_vol() / 127); */

    music_volume = vol_sys_tab[(volume + 1) / 8];
    app_var.opid_play_vol_sync = vol_sync_tab[(volume + 1) / 8];
	printf("set_music_device_volume :%d\n",music_volume);
    app_audio_set_volume(APP_AUDIO_STATE_MUSIC, music_volume, 1);

#endif
}

//注册给库的回调函数，用于手机获取当前设备音量
int phone_get_device_vol(void)
{
    //音量同步最大是127，请计数比例
#if 0
    return (app_var.sys_vol_l * get_max_sys_vol() / 127) ;
#else
    return app_var.opid_play_vol_sync;
#endif
}

static u16 vol_sync_id_timer_id = 0;
static u8 last_music_volume=0;

void vol_sync_time(void)
{
	u8 phone_grade_vol_sync=0;
	u8 music_grade_vol_sync=0;

	phone_grade_vol_sync=get_phone_grade_vol(app_var.opid_play_vol_sync);
	music_grade_vol_sync=last_music_volume*17/get_max_sys_vol();
	vol_sync_id_timer_id=0;

	if(music_grade_vol_sync<phone_grade_vol_sync)	
	{
			if(phone_grade_vol_sync)
			{
			phone_grade_vol_sync--;
			user_send_cmd_prepare(USER_CTRL_CMD_SYNC_VOL_DEC, 0, NULL);
			app_var.opid_play_vol_sync = vol_sync_tab[phone_grade_vol_sync];
		vol_sync_id_timer_id=sys_timeout_add(NULL, vol_sync_time, 100);
		}
		printf("VOL_DEC :%d  %d  %d %d\n",music_grade_vol_sync,phone_grade_vol_sync,app_var.opid_play_vol_sync,app_var.music_volume);
	
	}
	else  if(music_grade_vol_sync>phone_grade_vol_sync) 
	{
		   if(phone_grade_vol_sync<17)
			{
			phone_grade_vol_sync++;
		app_var.opid_play_vol_sync = vol_sync_tab[phone_grade_vol_sync];
		  user_send_cmd_prepare(USER_CTRL_CMD_SYNC_VOL_INC, 0, NULL);
		   vol_sync_id_timer_id=sys_timeout_add(NULL, vol_sync_time, 100);
		 }
		   
		   printf("VOL_inc :%d	%d\n  %d %d",music_grade_vol_sync,phone_grade_vol_sync,app_var.opid_play_vol_sync,app_var.music_volume);
	
	}
	
          if(music_grade_vol_sync==phone_grade_vol_sync)	
          {
          printf("vol_sync_phone end	:%d  %d  %d %d\n",music_grade_vol_sync,phone_grade_vol_sync,app_var.opid_play_vol_sync,app_var.music_volume);
          if(vol_sync_id_timer_id)
          sys_timeout_del(vol_sync_id_timer_id);
          }


}


void vol_sync_phone(u8 music_volume)
{
if(app_get_curr_task() == APP_BT_TASK)
{
 last_music_volume=music_volume;
vol_sync_time();
printf("vol_sync_phone :%d %d \n",app_var.opid_play_vol_sync,music_volume);

}

}
void opid_play_vol_sync_fun(u8 *vol, u8 mode)
{
#if BT_SUPPORT_MUSIC_VOL_SYNC

    u8 i = 0;
    vol_sys_tab[16] =  get_max_sys_vol();

    if (*vol == 0) {
        if (mode) {
            *vol = vol_sys_tab[1];
            app_var.opid_play_vol_sync = vol_sync_tab[1];
        } else {
            *vol = vol_sys_tab[0];
            app_var.opid_play_vol_sync = vol_sync_tab[0];
        }
    } else if (*vol >= get_max_sys_vol()) {
        if (mode) {
            *vol = vol_sys_tab[16];
            app_var.opid_play_vol_sync = vol_sync_tab[16];
        } else {
            *vol = vol_sys_tab[15];
            app_var.opid_play_vol_sync = vol_sync_tab[15];
        }
    } else {
        for (i = 0; i < sizeof(vol_sys_tab); i++) {
            if (*vol == vol_sys_tab[i]) {
                if (mode) {
                    app_var.opid_play_vol_sync = vol_sync_tab[i + 1];
                    *vol = vol_sys_tab[i + 1];
                } else {
                    app_var.opid_play_vol_sync = vol_sync_tab[i - 1];
                    *vol = vol_sys_tab[i - 1];
                }
                break;
            } else if (*vol < vol_sys_tab[i]) {
                if (mode) {
                    *vol = vol_sys_tab[i + 1];
                    app_var.opid_play_vol_sync = vol_sync_tab[i];
                } else {
                    *vol = vol_sys_tab[i - 1];
                    app_var.opid_play_vol_sync = vol_sync_tab[i - 1];
                }
                break;
            }
        }
    }
#endif
}

#endif
