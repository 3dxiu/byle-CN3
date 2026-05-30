
#ifndef _byle_cmd_kws_h_
#define _byle_cmd_kws_h_



typedef struct {
u8 user_play_tone_after_word_mode;
u8 is_audio_on;
bool a2dp_stop;
u8  vioce_off;
u16 kws_asr_time_out_cnt;
int kws_cmd_index;
u8 need_resume ;
u8 music_pp_flag;
kws_work_state			state;
engine_kws_mode			engine_mode;

} byle_cmd_kws_ctl;

extern byle_cmd_kws_ctl  gByle_cmd_kws_ctl;
void cancel_music_resume(void);
void restar_music_resume(void);
void  cmd_kws_timer_out_set(u8 timer_s);
void cmd_kws_tone_end_callback(void);
void cmd_kws_start_tone_callback(void);
int set_tone_play_state(u8 state );
u8 get_tone_play_state(void);

#endif
