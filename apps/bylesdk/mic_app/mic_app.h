
#ifndef MIC_APP_H
#define MIC_APP_H
#include "byle_cfg.h"
bool is_gita_online(void);
void gita_init(void);

#if TCFG_GITA_EFFECT_ENABLE
void user_gita_volume_set(u8 index, u8 vol);
#define GITA_MAX_VOLUME				16		
typedef struct _GITA_INFO_
{
  u8 gitaVolume;
  
  bool Miconline:1;
   u8  data_check;

} GITA_INFO;


extern GITA_INFO  gitContrl;

#endif

#ifndef FUNC_AP8224_EN

#if (TCFG_MIC_EFFECT_ENABLE)
#include "user_app.h"
typedef struct
{
	bool Miconline:1;
	bool Micfirst :1;
	bool vocal_cut_flag :1;
	u8 pitch_mode;
	u8 decayval;
	u8 delay;
	u8 volume;
	u8 treble;
	u8 bass;
	u8 eq_gain[5];
	u8 data_check;
} mic_info;

#define MIC_MAX_VOLUME   15

#define MIC_DEPTH_MAX_VOLUME   16
#define MIC_DELAY_MAX_VOLUME   16

#ifndef MIC_DEPTH_MAX_VAULE
#define MIC_DEPTH_MAX_VAULE  70
#endif 

#ifndef MIC_DELAY_MAX_VAULE
#define MIC_DELAY_MAX_VAULE   300
#endif 

#define MIC_DEPTH_STEP  (MIC_DEPTH_MAX_VAULE/MIC_DEPTH_MAX_VOLUME)
#define MIC_DELAY_SETP   (MIC_DELAY_MAX_VAULE/MIC_DELAY_MAX_VOLUME)

#define MIC_TREBLE_MAX_VOLUME   16
#define MIC_BASS_MAX_VOLUME   16


#define MIC_POINT_MAX_GAIN   24
#define MIC_MAX_TREB_VAL 			18
#define MIC_MAX_BASS_VAL 			18
#define MIC_DEFAULT_TREB_VAL		9
#define MIC_DEFAULT_BASS_VAL		9


extern mic_info  MicContrl;

void mic_init(void);
bool is_mic_online(void);
void mic_check_reset(void);

bool mic_is_in(void);
void user_mic_check_proc(void);
void mic_save_info(void);
void user_mic_volume_set(user_set_index_e index, u8 vol);
void user_mic_depth_set(user_set_index_e index, u8 vol);
void user_mic_dly_set(user_set_index_e index, u8 vol);
void user_mic_treble_set(user_set_index_e index, u8 vol);
void user_mic_bass_set(user_set_index_e index, u8 vol);
void user_ble_mic_data_handle(u16 command, u8* data);
#endif
#endif
#endif

