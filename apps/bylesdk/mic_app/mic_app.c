#include "app_config.h"
#include "cpu.h"
#include "gpio.h"
#include "common/app_common.h"
#include "ble_app.h"
#include "btstack/avctp_user.h"
#include "byle_msg.h"
#include "music/music_ui.h"
#include "tone_player.h"
#include "app_action.h"
#include "ui/ui_api.h"
#include "syscfg_id.h"
#include "app_task.h"
#include "bt/bt_tws.h"
#include "mic_effect.h"
#include "byle_include.h"


#if (TCFG_MIC_EFFECT_ENABLE)
mic_info MicContrl;

/*----------------------------------------------------------------------------*/
/**@brief  保存信息到fm_buf
   @param
   @return
   @note  void fm_save_info()
*/
/*----------------------------------------------------------------------------*/
void mic_save_info(void)
{
	puts("MIC_save_info\n");
	syscfg_write(VM_MIC_INFO, &MicContrl,sizeof(mic_info));
}

/*----------------------------------------------------------------------------*/
/**@brief  从vm读取信息
   @param
   @return
   @note  void fm_read_info()
*/
/*----------------------------------------------------------------------------*/
void mic_read_info(void)
{
    int ret = 0;
   ret=syscfg_read(VM_MIC_INFO, &MicContrl,sizeof(mic_info));
    if (ret !=sizeof(mic_info))
    {
        puts("mic_info is null\n");
        memset(&MicContrl,0x00,sizeof(mic_info));
    }
	puts("mic_read_info\n");

}


void   mic_det_port_in(void)
{
#ifdef TCFG_MIC_DET_PPORT
	gpio_direction_input(TCFG_MIC_DET_PPORT);
	gpio_set_pull_down(TCFG_MIC_DET_PPORT, 0);
	gpio_set_pull_up(TCFG_MIC_DET_PPORT, 1);
	gpio_set_die(TCFG_MIC_DET_PPORT, 1);
#endif
}

#if defined(ADKEY_MIC_DET_CHANNLE)
extern  bool MicDetonline ;
#endif
bool mic_is_in(void)
{
	u32 ret = 1;
	//printf("%d\n",ret);
#if TCFG_USER_TWS_ENABLE4
	if (gVar.tws_role == TWS_SLAVE)
	{
		return 0;
	}
#endif
#ifdef TCFG_MIC_DET_PPORT
    #ifdef TCFG_MIC_CHECK_PORT_REUSE
    mic_det_port_in();
	delay(5);
     #endif
    if(gpio_read(TCFG_MIC_DET_PPORT))
	ret = 0;
	else
	ret = 1;
      #ifdef POWER_ON_PORT_PORT_REUSE_MIC_DET
	#ifdef POWER_ON_PORT
	 POWER_ON();
      #endif
      #endif
#endif
 #if defined(ADKEY_MIC_DET_CHANNLE)
 ret= MicDetonline ;
 #endif
	return ret;
}



void mic_init(void)
{
    #ifndef TCFG_MIC_CHECK_PORT_REUSE
  mic_det_port_in();
 #endif
       mic_read_info();
	if(MicContrl.data_check!=0x55)
	{
		printf("----first MicContrl reset data \n");
		MicContrl.data_check=0x55;
	     MicContrl.Miconline = 0;
	     MicContrl.decayval =13;
	     MicContrl.delay = 12;
	     MicContrl.volume = 16;
	}
#ifdef MIC_POWER_ON_VOL
MicContrl.volume = MIC_POWER_ON_VOL;
#endif
#ifdef POWER_ON_ECHO_DEPTH_STEP
MicContrl.decayval =POWER_ON_ECHO_DEPTH_STEP;
#endif
#ifdef POWER_ON_ECHO_DELAY_STEP
MicContrl.delay=POWER_ON_ECHO_DELAY_STEP;
#endif


		printf(" MicContrl decayval =%d\n",MicContrl.decayval);
		printf(" MicContrl delay =%d\n",MicContrl.delay);
		printf(" MicContrl volume =%d\n",MicContrl.volume);

	MicContrl.Miconline = 0;

}

bool is_mic_online(void)
{
   return MicContrl.Miconline;
}

void user_mic_check_proc(void)
{
	static u8 mic_in = 40;
		static u8 mic_out = 0;

	//if (gVar.ui_disp_hi == 0)
	//	return;

    if (app_get_curr_task() == APP_IDLE_TASK
        #if (TCFG_LINEIN_MULTIPLEX_WITH_FM)//||TCFG_LINEIN_LR_CH==AUDIO_LIN_DACR_CH)
        ||app_get_curr_task() == APP_LINEIN_TASK
    #endif
	)
    	{
         	mic_in = 40;
		    return;
    	}

      if(mic_in>10)
      	{
         mic_in--;
	    return;
      	}
	if(mic_is_in())
	{
	//	printf("1");
		if(++mic_in > 10) //消抖处理
		{
			mic_in = 0;
			if(MicContrl.Miconline== 0)
			{
				MicContrl.Miconline= 1;
				printf("mic Plug in\n");
				user_send_msg(MSG_MIC_IN , 0,0);
				#if(TCFG_LINEIN_LR_CH==AUDIO_LIN_DACR_CH)
				if(app_get_curr_task() != APP_LINEIN_TASK)
					{
				audio_linein_via_dac_close(TCFG_LINEIN_LR_CH, 0);
				audio_dac_vol_mute_lock(0);
					}
				#endif


			}
		}
		mic_out=0;
	}
	else
	{
	//printf("2");
		mic_in = 0;
		if(++mic_out > 10) //消抖处理
			{
			mic_out=0;
               		if(MicContrl.Miconline)
               		{
               			MicContrl.Miconline = 0;
               			user_send_msg(MSG_MIC_OUT, 0,0);
               			printf("mic Plug Out\n");
               		}
			}
	}

}



void user_mic_volume_set(user_set_index_e index, u8 vol)
{
  u8 data[3];
	if (index == SET_UP)
	{
		if (MicContrl.volume < MIC_MAX_VOLUME)
		{
			MicContrl.volume ++;
		}
	}
	else if(index == SET_DOWN)
	{
		if (MicContrl.volume)
		{
			MicContrl.volume --;
		}
	}
	else if (vol <= MIC_MAX_VOLUME)
	{
		MicContrl.volume = vol;
	}
#if TCFG_MIC_EFFECT_ENABLE
        mic_effect_set_dvol(MicContrl.volume*30/MIC_MAX_VOLUME);
#endif
#if TCFG_UI_ENABLE
	ui_set_tmp_menu(MENU_SET_MIC_VOL, 2000, MicContrl.volume, NULL);
#endif
   #if TCFG_USER_TWS_ENABLE
                    data [0]=MicContrl.volume;
                      user_bt_tws_sync(SYNC_MIC_VOL,data, 1);
                 #endif

}

void user_mic_depth_set(user_set_index_e index, u8 vol)
{
  u8 data[3];

	if (index == SET_UP)
	{
		if (MicContrl.decayval < MIC_DEPTH_MAX_VOLUME)
		{
			MicContrl.decayval ++;
		}
	}
	else if(index == SET_DOWN)
	{
		if (MicContrl.decayval)
		{
			MicContrl.decayval--;
		}
	}
	else if (vol <= MIC_DEPTH_MAX_VOLUME)
	{
		MicContrl.decayval = vol;
	}
#if(TCFG_MIC_EFFECT_ENABLE)
     mic_effect_set_echo_decay(MicContrl.decayval * MIC_DEPTH_MAX_VAULE / MIC_DEPTH_MAX_VOLUME);
#endif

#if TCFG_UI_ENABLE
	ui_set_tmp_menu(MENU_SET_MIC_DEPTH, 2000, MicContrl.decayval, NULL);
#endif
      #if TCFG_USER_TWS_ENABLE
                    data [0]=MicContrl.decayval;
                      user_bt_tws_sync(SYNC_MIC_DEPTH,data, 1);
                 #endif

}

void user_mic_dly_set(user_set_index_e index, u8 vol)
{
  u8 data[3];

	if (index == SET_UP)
	{
		if (MicContrl.delay <MIC_DELAY_MAX_VOLUME)
		{
			MicContrl.delay ++;
		}
	}
	else if(index == SET_DOWN)
	{
		if (MicContrl.delay)
		{
			MicContrl.delay --;
		}
	}
	else if (vol <= MIC_DELAY_MAX_VOLUME)
	{
		MicContrl.delay = vol;
	}
#if(TCFG_MIC_EFFECT_ENABLE)
     mic_effect_set_echo_delay(MicContrl.delay*MIC_DELAY_MAX_VAULE/MIC_DELAY_MAX_VOLUME);
#endif
#if TCFG_UI_ENABLE
	ui_set_tmp_menu(MENU_SET_MIC_DLY, 2000, MicContrl.delay, NULL);
#endif
     #if TCFG_USER_TWS_ENABLE
                    data [0]=MicContrl.delay;
                      user_bt_tws_sync(SYNC_MIC_DELAY,data, 1);
   #endif

}


void user_mic_treble_set(user_set_index_e index, u8 vol)
{
  u8 data[3];

	if (index == SET_UP)
	{
		if (MicContrl.treble<MIC_TREBLE_MAX_VOLUME)
		{
			MicContrl.treble ++;
		}
	}
	else if(index == SET_DOWN)
	{
		if (MicContrl.treble)
		{
			MicContrl.treble --;
		}
	}
	else if (vol <= MIC_TREBLE_MAX_VOLUME)
	{
		MicContrl.treble = vol;
	}
#if(TCFG_MIC_EFFECT_ENABLE)
     mic_effect_cal_coef(MIC_EQ_MODE_HIGH_SOUND,MicContrl.treble*10/MIC_TREBLE_MAX_VOLUME);
#endif
#if TCFG_UI_ENABLE
	ui_set_tmp_menu(MENU_SET_MIC_TREBLE, 2000, MicContrl.treble, NULL);
#endif
     #if TCFG_USER_TWS_ENABLE4
                    data [0]=MicContrl.treble;
                      user_bt_tws_sync(SYNC_MIC_DELAY,data, 1);
   #endif

}


void user_mic_bass_set(user_set_index_e index, u8 vol)
{
  u8 data[3];

	if (index == SET_UP)
	{
		if (MicContrl.bass<MIC_TREBLE_MAX_VOLUME)
		{
			MicContrl.bass ++;
		}
	}
	else if(index == SET_DOWN)
	{
		if (MicContrl.bass)
		{
			MicContrl.bass --;
		}
	}
	else if (vol <= MIC_TREBLE_MAX_VOLUME)
	{
		MicContrl.bass = vol;
	}
#if(TCFG_MIC_EFFECT_ENABLE)
     mic_effect_cal_coef(MIC_EQ_MODE_LOW_SOUND,MicContrl.bass*10/MIC_BASS_MAX_VOLUME);
#endif
#if TCFG_UI_ENABLE
	ui_set_tmp_menu(MENU_SET_MIC_BASS, 2000, MicContrl.bass, NULL);
#endif
     #if TCFG_USER_TWS_ENABLE4
                    data [0]=MicContrl.treble;
                      user_bt_tws_sync(SYNC_MIC_DELAY,data, 1);
   #endif

}
#endif

#if 0//TCFG_MIC_EFFECT_ENABLE
mic_info_t MicContrl;
encoder_set_type_e mic_encoder_type =  ENCODER_SET_MIC_INIT;
void user_mic_set(user_set_index_e index, u8 vol)
{
	if (mic_encoder_type == ENCODER_SET_MIC_INIT)
	{
		mic_encoder_type = ENCODER_SET_MIC_VOL;
	}

	switch (mic_encoder_type)
	{
		case ENCODER_SET_MIC_VOL:
			user_mic_volume_set(index,vol);
			break;
		/*case ENCODER_SET_MIC_BASS:
			user_mic_bass_set(index,vol);
			break;
		case ENCODER_SET_MIC_TREBLE:
			user_mic_treble_set(index,vol);
			break;
		*/
	}


}



extern void user_set_mic_gain(u8 gain);

void user_mic_volume_set(user_set_index_e index, u8 vol)
{
	if (index == SET_UP)
	{
		if (MicContrl.volume < MIC_MAX_VOLUME)
		{
			MicContrl.volume ++;
		}
	}
	else if(index == SET_DOWN)
	{
		if (MicContrl.volume)
		{
			MicContrl.volume --;
		}
	}
	else if (vol <= MIC_MAX_VOLUME)
	{
		MicContrl.volume = vol;
	}
	// TODO: set volume
#if TCFG_REVERB_ENABLE
	user_set_mic_gain(MicContrl.volume);
#endif
#if TCFG_UI_ENABLE
		ui_set_tmp_menu(MENU_SET_MIC_VOL, 2000, MicContrl.volume, NULL);
#endif
}

void user_mic_depth_set(user_set_index_e index, u8 vol)
{
	if (index == SET_UP)
	{
		if (MicContrl.echo.depth < MIC_DEPTH_MAX_VOLUME)
		{
			MicContrl.echo.depth ++;
		}
	}
	else if(index == SET_DOWN)
	{
		if (MicContrl.echo.depth)
		{
			MicContrl.echo.depth --;
		}
	}
	else if (vol <= MIC_DEPTH_MAX_VOLUME)
	{
		MicContrl.echo.depth = vol;
	}
#if TCFG_REVERB_ENABLE
	// TODO: set volume
	set_reverb_decayval(MicContrl.echo.depth * 70/16);//for reverb test
#endif // TCFG_REVERB_ENABLE

#if TCFG_UI_ENABLE
	ui_set_tmp_menu(MENU_SET_MIC_DEPTH, 1000, MicContrl.echo.depth, NULL);

#endif
}

void user_mic_dly_set(user_set_index_e index, u8 vol)
{
	if (index == SET_UP)
	{
		if (MicContrl.echo.delay < MIC_DELAY_MAX_VOLUME)
		{
			MicContrl.echo.delay ++;
		}
	}
	else if(index == SET_DOWN)
	{
		if (MicContrl.echo.delay)
		{
			MicContrl.echo.delay --;
		}
	}
	else if (vol <= MIC_DELAY_MAX_VOLUME)
	{
		MicContrl.echo.delay = vol;
	}
#if TCFG_REVERB_ENABLE
	// TODO: set volume
	set_reverb_decayval(MicContrl.echo.delay*3);
#endif // TCFG_REVERB_ENABLE
#if TCFG_UI_ENABLE
		ui_set_tmp_menu(MENU_SET_MIC_DLY, 1000, MicContrl.echo.delay, NULL);
#endif
}


void user_mic_treble_set(user_set_index_e index, u8 vol)
{
	if (index == SET_UP)
	{
		if (MicContrl.dsp.treble < MIC_TREBLE_MAX_VOLUME)
		{
			MicContrl.dsp.treble ++;
		}
	}
	else if(index == SET_DOWN)
	{
		if (MicContrl.dsp.treble)
		{
			MicContrl.dsp.treble --;
		}
	}
	else if (vol <= MIC_TREBLE_MAX_VOLUME)
	{
		MicContrl.dsp.treble = vol;
	}
	// TODO: set volume

#if TCFG_UI_ENABLE
		ui_set_tmp_menu(MENU_SET_MIC_TREBLE, 1000, MicContrl.dsp.treble, NULL);
#endif
}




void user_mic_bass_set(user_set_index_e index, u8 vol)
{
	if (index == SET_UP)
	{
		if (MicContrl.dsp.bass < MIC_BASS_MAX_VOLUME)
		{
			MicContrl.dsp.bass ++;
		}
	}
	else if(index == SET_DOWN)
	{
		if (MicContrl.dsp.bass)
		{
			MicContrl.dsp.bass --;
		}
	}
	else if (vol <= MIC_BASS_MAX_VOLUME)
	{
		MicContrl.dsp.bass = vol;
	}
	// TODO: set volume

#if TCFG_UI_ENABLE
		ui_set_tmp_menu(MENU_SET_MIC_BASS, 1000, MicContrl.dsp.bass, NULL);
#endif
}



static void app_get_mic_setting(void)
{
	u8 cmd_rsp_buffer[35];

	cmd_rsp_buffer[0] = MicContrl.volume;
	cmd_rsp_buffer[1] = MicContrl.dsp.mode;
	cmd_rsp_buffer[2] = MicContrl.echo.depth;
	cmd_rsp_buffer[3] = MicContrl.echo.delay;
	cmd_rsp_buffer[6] = MicContrl.dsp.eq_gain[0];
	cmd_rsp_buffer[7] = MicContrl.dsp.eq_gain[1];
	cmd_rsp_buffer[8] =	MicContrl.dsp.eq_gain[2];
	cmd_rsp_buffer[9] = MicContrl.dsp.eq_gain[3];
	cmd_rsp_buffer[10] = MicContrl.dsp.eq_gain[4];
	cmd_rsp_buffer[11] = MicContrl.first;
	cmd_rsp_buffer[12] = MicContrl.echo.enable;
	cmd_rsp_buffer[13] = MicContrl.howling.enable;
	cmd_rsp_buffer[14] = MicContrl.reverb.enable;
	cmd_rsp_buffer[15] = MicContrl.voice_changer.enable;
	cmd_rsp_buffer[16] = MicContrl.PitchShiftOnoff;
	cmd_rsp_buffer[17] = MicContrl.echo.effect_vol;
	cmd_rsp_buffer[18] = MicContrl.pass_volume;
	cmd_rsp_buffer[19] = MicContrl.echo.cutoff_freq;
	cmd_rsp_buffer[20] = MicContrl.echo.direct_sound;
	cmd_rsp_buffer[21] = MicContrl.reverb.dry;
	cmd_rsp_buffer[22] = MicContrl.reverb.wet;
	cmd_rsp_buffer[23] = MicContrl.reverb.width;
	cmd_rsp_buffer[24] = MicContrl.reverb.roomsize;
	cmd_rsp_buffer[25] = MicContrl.reverb.damping;
	cmd_rsp_buffer[26] = MicContrl.voice_changer.pitch_ratio;
	cmd_rsp_buffer[27] = MicContrl.voice_changer.formant_ratio;
	cmd_rsp_buffer[28] = MicContrl.PitchShiftSemitone;
	cmd_rsp_buffer[29] = MicContrl.FreqShiftInHz;
	cmd_rsp_buffer[30] = MicContrl.howling.mode;
	cmd_rsp_buffer[31] = MicContrl.enable;
	cmd_rsp_buffer[32] = MicContrl.effect_enable;

	user_ble_send_packege(SLAVE_GET_MIC_SETING, cmd_rsp_buffer, 33,SEND_CALLBACK);

}



static void vocal_cut_set(bool enable)
{
	printf("[func]:%s\n",__func__);
#ifdef	FUNC_AP8024_EN
		AP8024_VocalCut(VocalCutFlag);
#endif

#ifdef  FUNC_AP8224_EN
		AP8224_VocalCut(VocalCutFlag);
#endif
}

void dsp_mode_set(u8 mode)
{

	switch(mode)
	{
		case MIC_DSP_FOREST:
			MicContrl.echo.enable = DEFAULT_ECHO_ON_OFF;
			MicContrl.echo.depth = DEFAULT_ECHO_DEPTH_STEP;
			MicContrl.echo.delay=DEFAULT_ECHO_DELAY_STEP;
			MicContrl.echo.cutoff_freq=CFG_ECHO_CUTOFF_FREQ/100;
			MicContrl.echo.direct_sound=CFG_ECHO_DIRECT_SND_EN;
			MicContrl.echo.effect_vol=CFG_MIX_EFFECT_VOLUME;
			MicContrl.pass_volume =CFG_MIX_BYPASS_VOLUME;
			MicContrl.SamplingRate=DEFAULT_SAMPLE_RATE;
			MicContrl.reverb.enable=DEFAULT_REVERB_ON_OFF;
			MicContrl.reverb.dry=CFG_REVERB_DRY_SCALE;
			MicContrl.reverb.wet=CFG_REVERB_WET_SCALE;
			MicContrl.reverb.width=CFG_REVERB_WIDTH_SCALE;
			MicContrl.reverb.roomsize=CFG_REVERB_ROOM_SIZE;
			MicContrl.reverb.damping=CFG_REVERB_DAMPING;
			MicContrl.howling.enable=DEFAULT_FREQ_SHIFT_ON_OFF;
			MicContrl.FreqShiftInHz=CFG_FREQ_SHIFT_HZ;
			MicContrl.howling.mode=CFG_HOWLING_MODE;
			MicContrl.PitchShiftOnoff=DEFAULT_PITCH_SHIFTER_ON_OFF;
			MicContrl.PitchShiftSemitone=CFG_PITCH_SHIFTER_SEMITONE_STEP;
			MicContrl.voice_changer.enable=DEFAULT_VOICE_CHANGER_ON_OFF;
			MicContrl.voice_changer.pitch_ratio     = CFG_VOICE_CHANGER_PITCH_RATIO/2;
			MicContrl.voice_changer.formant_ratio   = CFG_VOICE_CHANGER_FORMANT_RATIO/2;
			MicContrl.dsp.treble=MIC_DEFAULT_TREB_VAL;
			MicContrl.dsp.bass=MIC_DEFAULT_BASS_VAL;
			MicContrl.dsp.eq_gain[0]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[1]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[2]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[3]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[4]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.mode=MIC_DSP_FOREST;
		    MicContrl.enable = 1;
		    MicContrl.effect_enable =1;
			break;

		case MIC_DSP_CAVE:
			MicContrl.echo.enable=DEFAULT_ECHO_ON_OFF;
			MicContrl.echo.depth=8;
			MicContrl.echo.delay=6;
			MicContrl.echo.cutoff_freq=CFG_ECHO_CUTOFF_FREQ/100;
			MicContrl.echo.direct_sound=CFG_ECHO_DIRECT_SND_EN;
			MicContrl.echo.effect_vol=223;
			MicContrl.pass_volume=239;
			MicContrl.SamplingRate=DEFAULT_SAMPLE_RATE;
			MicContrl.reverb.enable=1;
			MicContrl.reverb.dry=78;
			MicContrl.reverb.wet=100;
			MicContrl.reverb.width=55;
			MicContrl.reverb.roomsize=46;
			MicContrl.reverb.damping=52;
			MicContrl.howling.enable=DEFAULT_FREQ_SHIFT_ON_OFF;
			MicContrl.FreqShiftInHz=CFG_FREQ_SHIFT_HZ;
			MicContrl.howling.mode=CFG_HOWLING_MODE;
			MicContrl.PitchShiftOnoff=DEFAULT_PITCH_SHIFTER_ON_OFF;
			MicContrl.PitchShiftSemitone=CFG_PITCH_SHIFTER_SEMITONE_STEP;
			MicContrl.voice_changer.enable=DEFAULT_VOICE_CHANGER_ON_OFF;
			MicContrl.voice_changer.pitch_ratio     = CFG_VOICE_CHANGER_PITCH_RATIO/2;
			MicContrl.voice_changer.formant_ratio   = CFG_VOICE_CHANGER_FORMANT_RATIO/2;
		 	MicContrl.dsp.treble=MIC_DEFAULT_TREB_VAL;
			MicContrl.dsp.bass=MIC_DEFAULT_BASS_VAL;
			MicContrl.dsp.eq_gain[0]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[1]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[2]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[3]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[4]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.mode =MIC_DSP_CAVE;
		    MicContrl.enable =1;
		    MicContrl.effect_enable =1;
			break;

		case MIC_DSP_HALL:
			MicContrl.echo.enable=DEFAULT_ECHO_ON_OFF;
			MicContrl.echo.depth=8;
			MicContrl.echo.delay=8;
			MicContrl.echo.cutoff_freq=CFG_ECHO_CUTOFF_FREQ/100;
			MicContrl.echo.direct_sound=CFG_ECHO_DIRECT_SND_EN;
			MicContrl.echo.effect_vol=239;
			MicContrl.pass_volume=223;
			MicContrl.SamplingRate=DEFAULT_SAMPLE_RATE;
			MicContrl.reverb.enable=1;
			MicContrl.reverb.dry=93;
			MicContrl.reverb.wet=100;
			MicContrl.reverb.width=32;
			MicContrl.reverb.roomsize=28;
			MicContrl.reverb.damping=85;
			MicContrl.howling.enable=DEFAULT_FREQ_SHIFT_ON_OFF;
			MicContrl.FreqShiftInHz=CFG_FREQ_SHIFT_HZ;
			MicContrl.howling.mode=CFG_HOWLING_MODE;
			MicContrl.PitchShiftOnoff=DEFAULT_PITCH_SHIFTER_ON_OFF;
			MicContrl.PitchShiftSemitone=CFG_PITCH_SHIFTER_SEMITONE_STEP;
			MicContrl.voice_changer.enable=DEFAULT_VOICE_CHANGER_ON_OFF;
			MicContrl.voice_changer.pitch_ratio     = CFG_VOICE_CHANGER_PITCH_RATIO/2;
			MicContrl.voice_changer.formant_ratio   = CFG_VOICE_CHANGER_FORMANT_RATIO/2;
		   	MicContrl.dsp.treble=MIC_DEFAULT_TREB_VAL;
			MicContrl.dsp.bass=MIC_DEFAULT_BASS_VAL;
			MicContrl.dsp.eq_gain[0]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[1]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[2]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[3]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[4]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.mode=MIC_DSP_HALL;
		    MicContrl.enable =1;
		     MicContrl.effect_enable =1;
			break;

		case MIC_DSP_CONCERT:
			MicContrl.echo.enable=DEFAULT_ECHO_ON_OFF;
			MicContrl.echo.depth=8;
			MicContrl.echo.delay=2;
			MicContrl.echo.cutoff_freq=CFG_ECHO_CUTOFF_FREQ/100;
			MicContrl.echo.direct_sound=CFG_ECHO_DIRECT_SND_EN;
			MicContrl.echo.effect_vol=225;
			MicContrl.pass_volume=228;
			MicContrl.SamplingRate=DEFAULT_SAMPLE_RATE;
			MicContrl.reverb.enable=1;
			MicContrl.reverb.dry=62;
			MicContrl.reverb.wet=100;
			MicContrl.reverb.width=83;
			MicContrl.reverb.roomsize=55;
			MicContrl.reverb.damping=62;
			MicContrl.howling.enable=DEFAULT_FREQ_SHIFT_ON_OFF;
			MicContrl.FreqShiftInHz=CFG_FREQ_SHIFT_HZ;
			MicContrl.howling.mode=CFG_HOWLING_MODE;
			MicContrl.PitchShiftOnoff=DEFAULT_PITCH_SHIFTER_ON_OFF;
			MicContrl.PitchShiftSemitone=CFG_PITCH_SHIFTER_SEMITONE_STEP;
			MicContrl.voice_changer.enable=DEFAULT_VOICE_CHANGER_ON_OFF;
			MicContrl.voice_changer.pitch_ratio     = CFG_VOICE_CHANGER_PITCH_RATIO/2;
			MicContrl.voice_changer.formant_ratio   = CFG_VOICE_CHANGER_FORMANT_RATIO/2;
			     MicContrl.dsp.treble=MIC_DEFAULT_TREB_VAL;
			MicContrl.dsp.bass=MIC_DEFAULT_BASS_VAL;
			MicContrl.dsp.eq_gain[0]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[1]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[2]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[3]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[4]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.mode=MIC_DSP_CONCERT;
		    MicContrl.enable =1;
		     MicContrl.effect_enable =1;
			break;

		case MIC_DSP_STADIUM:
			MicContrl.echo.enable=DEFAULT_ECHO_ON_OFF;
			MicContrl.echo.depth=8;
			MicContrl.echo.delay=15;
			MicContrl.echo.cutoff_freq=CFG_ECHO_CUTOFF_FREQ/100;
			MicContrl.echo.direct_sound=CFG_ECHO_DIRECT_SND_EN;
			MicContrl.echo.effect_vol=230;
			MicContrl.pass_volume=226;
			MicContrl.SamplingRate=DEFAULT_SAMPLE_RATE;
			MicContrl.reverb.enable=1;
			MicContrl.reverb.dry=43;
			MicContrl.reverb.wet=100;
			MicContrl.reverb.width=99;
			MicContrl.reverb.roomsize=85;
			MicContrl.reverb.damping=44;
			MicContrl.howling.enable=DEFAULT_FREQ_SHIFT_ON_OFF;
			MicContrl.FreqShiftInHz=CFG_FREQ_SHIFT_HZ;
			MicContrl.howling.mode=CFG_HOWLING_MODE;
			MicContrl.PitchShiftOnoff=DEFAULT_PITCH_SHIFTER_ON_OFF;
			MicContrl.PitchShiftSemitone=CFG_PITCH_SHIFTER_SEMITONE_STEP;
			MicContrl.voice_changer.enable=DEFAULT_VOICE_CHANGER_ON_OFF;
			MicContrl.voice_changer.pitch_ratio     = CFG_VOICE_CHANGER_PITCH_RATIO/2;
			MicContrl.voice_changer.formant_ratio   = CFG_VOICE_CHANGER_FORMANT_RATIO/2;
		   	MicContrl.dsp.treble=MIC_DEFAULT_TREB_VAL;
			MicContrl.dsp.bass=MIC_DEFAULT_BASS_VAL;
			MicContrl.dsp.eq_gain[0]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[1]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[2]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[3]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.eq_gain[4]=MIC_POINT_MAX_GAIN/2;
			MicContrl.dsp.mode=MIC_DSP_STADIUM;
		    MicContrl.enable =1;
		    MicContrl.effect_enable =1;
			break;

		case MIC_DSP_CUSTOM:
		break;
	}



}


void user_ble_mic_data_handle(u16 command, u8* data)
{

	u8   cmd_rsp_buffer[30];
	switch (command)
	{

		case  SLAVE_GET_MIC_ONLINE:

			cmd_rsp_buffer[0] = TCFG_MIC_EN;
			user_ble_send_packege(SLAVE_GET_MIC_ONLINE, cmd_rsp_buffer, 1, SEND_CALLBACK);
			break;

		case SLAVE_GET_MIC_SETING:
			app_get_mic_setting();
			break;

		case SLAVE_SET_MUSIC_VOCAL_CUT :
			MicContrl.vocal_cut_flag = data[0];
		 	vocal_cut_set(MicContrl.vocal_cut_flag);
#if TCFG_UI_ENABLE
			ui_set_tmp_menu(MENU_SET_MIC_VOCAL_CUT, 1000, MicContrl.vocal_cut_flag, NULL);
#endif

			break;

		case SLAVE_SET_MIC_FIRST_SETING:
			printf("MicFirstFlag==%d\r\n",data[0] );
			MicContrl.first= data[0];
#if TCFG_UI_ENABLE
			ui_set_tmp_menu(MENU_SET_MIC_FIRST, 1000, MicContrl.first, NULL);
#endif
		break;

		case SLAVE_SET_MIC_VOL:

			printf("SLAVE_SET_MIC_VOL==%d\r\n",data[0]);
			MicContrl.volume = data[0];
		    user_mic_volume_set(SET_DIRECT , MicContrl.volume);

			break;


		case SLAVE_GET_MIC_VOL:
			printf("SLAVE_GET_MIC_VOL\r\n");

			cmd_rsp_buffer[0] = MicContrl.volume;
			user_ble_send_packege(SLAVE_GET_MIC_VOL, cmd_rsp_buffer, 1, SEND_CALLBACK);
			break;



		case SLAVE_ECHO_SWITCH:
			printf("SLAVE_ECHO_SWITCH\r\n");
			MicContrl.echo.enable = data[0];
			break;

		case SLAVE_ECHODIRCT_SOUND_VALUE:
			printf("SLAVE_ECHODIRCT_SOUND_VALUE\r\n");
			MicContrl.echo.direct_sound = data[0];

			break;

		case SLAVE_ECHO_CUTOFF_FREQ_VALUE:
			printf("SLAVE_ECHO_CUTOFF_FREQ_VALUE\r\n");
			MicContrl.echo.cutoff_freq = data[0];
			break;

		case SLAVE_SET_MIC_ECHO_DEPTH:
		case SLAVE_ECHO_ATTENUATION_VALUE:
			printf("SLAVE_SET_MIC_ECHO_DEPTH==%d\r\n",data[0] );
			MicContrl.echo.depth = data[0];
			MicContrl.echo.enable = 1;
			MicContrl.voice_changer.enable = 0;
			MicContrl.PitchShiftOnoff = 0;
#if TCFG_UI_ENABLE
			ui_set_tmp_menu(MENU_SET_MIC_DEPTH, 1000, MicContrl.echo.depth, NULL);
#endif

			break;
		case SLAVE_GET_MIC_ECHO_DEPTH:
			printf("SLAVE_GET_MIC_ECHO_DEPTH==\r\n");

			cmd_rsp_buffer[0] = MicContrl.echo.depth;
			user_ble_send_packege(SLAVE_GET_MIC_ECHO_DEPTH, cmd_rsp_buffer, 1,SEND_CALLBACK);
			break;

		case SLAVE_SET_MIC_ECHO_DELAY:
		case  SLAVE_ECHO_DELAY_VALUE:
			printf("SLAVE_SET_MIC_ECHO_DEPTH==%d\r\n",data[0] );
			MicContrl.echo.delay = data[0];
			MicContrl.echo.enable = 1;
			MicContrl.voice_changer.enable = 0;
			MicContrl.PitchShiftOnoff = 0;
#if TCFG_UI_ENABLE
			ui_set_tmp_menu(MENU_SET_MIC_DLY, 1000, MicContrl.echo.delay, NULL);
#endif

			break;

		case SLAVE_GET_MIC_ECHO_DELAY:
			printf("SLAVE_GET_MIC_ECHO_DEPTH==\r\n");

			cmd_rsp_buffer[0] = MicContrl.echo.delay;
			user_ble_send_packege(SLAVE_GET_MIC_ECHO_DELAY, cmd_rsp_buffer, 1,SEND_CALLBACK);
			break;


		case SLAVE_SET_MIC_EQ_80HZ:
			MicContrl.dsp.eq_gain[0]= data[0];
			printf("SLAVE_SET_MIC_EQ_80HZ==%d\r\n",data[0]);

			break;

		case SLAVE_SET_MIC_EQ_200HZ:
			MicContrl.dsp.eq_gain[1]= data[0];

			printf("SLAVE_SET_MIC_EQ_200HZ==%d\r\n",data[0]);

			break;


		case SLAVE_SET_MIC_EQ_500HZ:
			MicContrl.dsp.eq_gain[2]= data[0];

			printf("SLAVE_SET_MIC_EQ_500HZ==%d\r\n",data[0]);
			break;

		case SLAVE_SET_MIC_EQ_2KHZ:
			MicContrl.dsp.eq_gain[3]= data[0];
			printf("SLAVE_SET_MIC_EQ_2KHZ==%d\r\n",data[0] );

			break;

		case SLAVE_SET_MIC_EQ_8KHZ:
			MicContrl.dsp.eq_gain[4]= data[0];
			printf("SLAVE_SET_MIC_EQ_8KHZ==%d\r\n",data[0] );

			break;


		case SLAVE_SET_MIC_BASS_GAIN:
			MicContrl.dsp.bass =  data[0];
			printf("MicContrl.BassVal==%d\r\n",MicContrl.dsp.bass);

			break;

		case SLAVE_SET_MIC_TREBLE_GAIN:
			MicContrl.dsp.treble =  data[0];
			printf("SLAVE_SET_MIC_TREBLE_GAIN==%d\r\n",MicContrl.dsp.treble);

			break;

		case SLAVE_SET_MIC_DSP_MODE:
			printf("SLAVE_SET_MIC_DSP_MODE==%d\r\n",data[0]);
			MicContrl.dsp.mode = data[0];
			dsp_mode_set(data[0]);
			break;
		case SLAVE_GET_MIC_DSP_MODE:

			cmd_rsp_buffer[0] = MicContrl.dsp.mode;
			user_ble_send_packege(SLAVE_GET_MIC_DSP_MODE, cmd_rsp_buffer, 1,SEND_CALLBACK);
			break;

		case SLAVE_GET_MIC_EQ_POINT:

			cmd_rsp_buffer[0] = MicContrl.dsp.eq_gain[0]*100/MIC_POINT_MAX_GAIN;
			cmd_rsp_buffer[1] = MicContrl.dsp.eq_gain[1]*100/MIC_POINT_MAX_GAIN;
			cmd_rsp_buffer[2] = MicContrl.dsp.eq_gain[2]*100/MIC_POINT_MAX_GAIN;
			cmd_rsp_buffer[3] = MicContrl.dsp.eq_gain[3]*100/MIC_POINT_MAX_GAIN;
			cmd_rsp_buffer[4] = MicContrl.dsp.eq_gain[4]*100/MIC_POINT_MAX_GAIN;
			user_ble_send_packege(SLAVE_GET_MIC_EQ_POINT, cmd_rsp_buffer, 5,SEND_CALLBACK);
			break;

		case SLAVE_REVERB_SWITCH:
			printf("SLAVE_REVERB_SWITCH==%d\r\n",data[0] );
			MicContrl.reverb.enable = data[0];
			break;

		case SLAVE_REVERB_ROOMSIZE_VALUE:
			printf("SLAVE_REVERB_ROOMSIZE_VALUE==%d\r\n",data[0] );
			MicContrl.reverb.roomsize = data[0];
			break;

		case SLAVE_REVERB_WIDTH_VALUE:
			printf("SLAVE_REVERB_WIDTH_VALUE==%d\r\n",data[0] );
			MicContrl.reverb.width = data[0];
			break;
		case SLAVE_REVERB_DRY_WET_VALUE:
			printf("SLAVE_REVERB_WET_VALUE==%d\r\n",data[0] );
			if(data[0]>200)
				data[0] =200;
			MicContrl.reverb.wet = data[0];
			MicContrl.reverb.dry = 200-data[0];
			MicContrl.reverb.enable = 1;
			MicContrl.voice_changer.enable = 0;
			MicContrl.PitchShiftOnoff = 0;
			break;

		case SLAVE_MIC_EFFECT_SWITCH:
			printf("SLAVE_MIC_EFFECT_SWITCH==%d\r\n",data[0] );
			MicContrl.effect_enable = data[0] ;

			break;
	}
}

#endif

