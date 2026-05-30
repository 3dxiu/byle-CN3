#ifndef SOUNDBOX_APP_H
#define SOUNDBOX_APP_H
#include "ble_app.h"
#include "music/music_ui.h"

#define BASS_MAX_VOL     19
#define TREBLE_MAX_VOL   19


#define POINT_MAX_GAIN    24

#define  MAX_SYS_VOL 30

typedef enum
{
    APP_ID_UNKNOWN     = 0,	// idle
     APP_ID_PLAYER_SD,		// player
     APP_ID_PLAYER_USB,		// player
     APP_ID_BLUETOOTH,		// module bt
     APP_ID_RECORDER,			// recorder
     APP_ID_RADIO,			// FM/AM radio
     APP_ID_LINEIN,			// line in
     APP_ID_OPT,			// opt
     APP_ID_COA,			//
     APP_ID_IDLE,			//
     APP_ID_RTC,
	APP_ID_AUX,
	APP_ID_HDMI,
    APP_ID_END,				// end of moduleID

} app_module_id_e;
bool is_usb_online(void);
void rsp_mode(void);
UI_DEVICE user_get_cur_dev(void);
void set_mode(void *priv);
void set_app_mode(u8 mode);

app_module_id_e user_get_cur_mode_id(void);
void user_rsp_play_status(void);
void user_ble_play_sd(void);
void user_ble_play_usb(void);
void set_task_switch( u8 data);
void user_mus_switch_ok(void);
bool get_task_switch(void);
void user_reflesh_play_state(void);
void user_play_file_by_sclust(int sclust);



void user_adc_level_adj_bass(u8 level);
void user_adc_level_adj_treble(u8 level);
void user_sync_soundbox_setting(void);
u16 user_ble_soundbox_data_handle(u16  command,u8* data,u8 datalen);
u16 user_ble_playctrl_data_handle(u16  command,u8* data,u8 datalen);
void user_enc_adj_bass(u8 bass );
void user_enc_adj_treble(u8 tre );
void user_sync_vol_to_app(void);

#endif
