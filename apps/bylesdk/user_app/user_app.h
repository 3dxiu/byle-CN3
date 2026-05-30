#ifndef USER_APP_H
#define USER_APP_H

#define BASS_MAX_VOL     19
#define TREBLE_MAX_VOL   19
typedef struct
	  {
		u32 max_sample_value;
		u16 mic_off_sample_value;
				u8	LED_Music_sensitivity;
	} led_rgb_parameter;

typedef struct
      {
                 u16 rgb_led_num;//RGBLED_LED_NUM;
		u32 max_sample_value;
		u8 a_reel_chip_num;
		u8 top_seror_chip_num;
		u8 seror_chip_num;//TOP_SENOR_CHIPNUM;
		u8 bright_num_detect_speed;//BRIGHTNUM_CHANGE_DETECT_SPEED
		u8 open_close_sensor_mltilpe;//OPEN_CLOSE_SENSOR_MLTIPLE
	} spi_rgb_parameter;

typedef struct
{
  bool play_mus_tone 		:1;
  bool line_online 			:1;
  bool ir_poweroff 			:1;
   bool ir_fake_shutdown: 1;
  bool ui_disp_hi			:1;
  bool powewr_key_flag      :1;
  bool key_hold_flag		:1;
  bool poweron_flag			:1;
  bool h_vol				:1;
  bool go_to_poweroff		:1;
  u64 sys_time_2ms;
  bool bt_on_off			:1;
  bool poweron_play_arc		:1;
  bool hdmi_plug_in			:1;
  bool ingore_tone			:1;
  bool ir_powerkey			:1;
  bool mute					:1;
  bool reverb_off			:1;
  bool auto_mute			:1;
  bool auto_mute_tmp		:1;
  bool key_mute				:1;

  bool mic_mute				:1;
  bool mode_led_on_off		:1;
  u8 mute_sta;
  u8 version_cnt;
  bool enter_bt_flag		:1;
  u8 tws_master_tx;
  u8 vol_sync_tmr_id;
  u8  power_on_task;
  u8 cur_menu;
  u32 sclust;
  u16 mus_num;
  bool music_is_play		:1;
  bool   is_audio_on:1       ;
  bool   is_mic_on:1;
 bool   Micfirst :1;
  u8 led_wy_pwm_is_close;
  u8  my_ble_id;
   bool   user_power_off;
   u8   charge_discharge_wakeup;

  u32 energy;
  bool is_fm_mode           :1;
  bool slave_music_flag;

  bool donotdisplay;
} user_global_var_t;
extern user_global_var_t gVar;
extern spi_rgb_parameter  spiLedparameter;
typedef enum
{
	NO_DEV,
	USB_DEV,
	SD0_DEV,
	SD1_DEV,
} play_dev;
/*************HAA9802 interface************/
#define Class_off   0
#define ClassD_antibreak_sound_mode1   1
#define ClassD_antibreak_sound_mode2   2
#define ClassD_antibreak_sound_mode3   3
#define ClassD_antibreak_sound_mode4   4
#define ClassAB_antibreak_sound_mode   5

typedef struct
{
  u8 eq_mode;
  u8 treble;
  u8 bass;
 u8  tone_on_off;
  u8 eq_point_gain[5];
 u8 eq_status;
 u8  vioce_off;
 u8  shake_en;
  #ifdef BYLE_KWS_SWITCH
 u8  user_name_index;
 u8  power_on_led;
 #endif
 #if TCFG_APP_MUSIC_EN
  u8 last_music_dev;
 #endif
  u8 data_check;

} user_global_info_t;
 extern user_global_info_t MyContrl;

#define P_FUNC  do{printf("\n[FUNC]:%s\n",__func__);}while(0)

#define P_PATH  do{printf("\n[FUNC]:%s,%s\n",__FILE__,__func__);}while(0)
void uer_dev_int_after_mode_int(void);
bool get_auto_mute(void);
void  user_power_on_init(void);
void user_io_init(void);
void user_io_uninit(void);
bool music_is_play(void);
bool music_is_pause(void);
int  MyUserMsgProccess(int Msg,int value);
void user_disable_auto_mute(void);
void user_enable_auto_mute(void);
void user_auto_mute_enable(bool enable);
void auto_mute_check_set(u8 mute);
void user_mute(u16 ms_2);
void user_unmute(bool automute);

/*******************************************************************************
 * yk:
 ******************************************************************************/
void yk_io_init(void);
void yk_io_deinit(void);
void yk_power_on_init(void);
/*******************************************************************************
 *
 ******************************************************************************/
#endif
