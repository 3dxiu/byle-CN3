#include "includes.h"
#include "app_config.h"
#include "ui/ui_api.h"
#include "btstack/avctp_user.h"
#include "led_lyric.h"
#include "bt/bt_tws.h"
#include "byle_include.h"

#if (TCFG_APP_BT_EN)

#if (TCFG_UI_ENABLE && (CONFIG_UI_STYLE == STYLE_BL_LED_LYRICS))


struct lrc_show_bt_music bt_music_info = {0};
static u8 bt_music_state = 0;
static u8 lrc_show_bt_ignore = 0;
extern user_global_var_t gVar;

static void lrc_show_bt_wait(void)
{
    u8 buf[50] = {"蓝牙等待连接..."};
    lyrics_update_font(buf, strlen(buf), NULL);
}

static void lrc_show_bt_connect(void)
{
    u8 buf[50] = {"蓝牙已连接"};
    lyrics_update_font(buf, strlen(buf), NULL);
}

static void lrc_bt_connect_state(void)
{
   

    switch (bt_get_connect_state()) {
    case 0:
    case 1:
        lrc_show_bt_wait();
        break;

    case 2:
    case 3:
    case 4:
        lrc_show_bt_connect();
        break;

    default:
        break;
    }
}
static void lrc_show_bt(void)
{
if(gVar.ui_disp_hi)
 return ;	
#if BT_LED_LYRICS_ENABLE
    lrc_bt_connect_state();
#else
    u8 buf[50] = {"蓝牙模式"};

    lyrics_update_font(buf, strlen(buf), NULL);
#endif
}

static void lrc_show_call(void)
{
    u8 buf[50] = {"通话中..."};
    lyrics_update_font(buf, strlen(buf), NULL);
}



void lrc_bt_muisc_state_clr(void)
{
    lrc_show_bt_ignore = 0;
    bt_music_state = 0;
}


void bt_rx_acrvp_track_state(u8 state)
{
    switch (state) {
    case 0:
        bt_music_state = 1;   //音乐软件打开
        break;

    case 0xff:
        bt_music_state = 0;   //音乐软件关闭
        break;

    default:
        bt_music_state = 0;   //音乐软件未知状态
        break;
    }
}


static void lyric_ui_bt_open(void)
{
    os_mutex_create(&bt_music_info.mutex);
    os_mutex_create(&bt_music_info.tws_mutex);
    lyric_ui_set_auto_reflash(500);//设置主页500ms自动刷新
}

static void lyric_ui_close_bt(void)
{
    os_mutex_del(&bt_music_info.mutex, 0);
}

static void lyric_ui_bt_main(void) //主界面显示
{


        if (BT_STATUS_TAKEING_PHONE == get_bt_connect_status()) {
            lrc_show_call();
        } 

	else if(is_spectrum_display())
		{
		
		lyric_ui_set_auto_reflash(100);
          	dot_display_spectrum();
		}

	else if (((a2dp_get_status() == BT_MUSIC_STATUS_STARTING) || (bt_music_state  == 1))&&!is_app_disp_mode()) {
        if (lrc_show_bt_ignore) {

	  lyric_ui_set_auto_reflash(500);

            os_mutex_pend(&bt_music_info.mutex, 0);
            lyrics_update_font(bt_music_info.lyric_info, bt_music_info.lyric_len, NULL);
            os_mutex_post(&bt_music_info.mutex);
        }

        //丢掉第一包，过滤播放器没有播放，但是会发当前显示的歌词过来
        lrc_show_bt_ignore = 1;
    } else  if(!is_app_disp_mode())
 
	{
	
	lyric_ui_set_auto_reflash(500);
        lrc_show_bt();
    }
}

static int lyric_ui_bt_user(u8 menu, u32 arg)//子界面显示 //返回true不继续传递 ，返回false由common统一处理
{
    int ret = true;
    switch (menu) {
    case MENU_BT:
        if ((a2dp_get_status() == BT_MUSIC_STATUS_STARTING) || (bt_music_state == 1)) {
            return ret;
        }
        lrc_show_bt();
        break;

	case  MENU_SPECTUM:
	set_app_display_mode(DISP_SPECTUM_H);
        break;
    default:
        ret = false;
    }

    return ret;

}

const struct lyric_ui_dis lyric_bt_main = {
    .lyric_ui      = LED_LYRICS_BT_MENU_MAIN,
    .lyric_open    = lyric_ui_bt_open,
    .lyric_ui_main = lyric_ui_bt_main,
    .lyric_ui_user = lyric_ui_bt_user,
    .lyric_close   = lyric_ui_close_bt,
};

#endif
#else
void bt_rx_acrvp_track_state(u8 state)
{

}
#endif
