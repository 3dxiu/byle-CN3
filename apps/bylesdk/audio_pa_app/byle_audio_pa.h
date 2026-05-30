#ifndef _BYLE_AUDIO_PA__H
#define _BYLE_AUDIO_PA__H

#ifndef MUTE_TYPE
#define MUTE_TYPE  DISABLE_MUTE
#endif


#define TONE_STOP       0
#define TONE_START      1
#ifdef EN_PA_EN_PORT
#define PA_EN_ON()  { gpio_set_die(EN_PA_EN_PORT,0);gpio_set_direction(EN_PA_EN_PORT,0); gpio_write(EN_PA_EN_PORT,0);} 
#define PA_EN_OFF() { gpio_set_die(EN_PA_EN_PORT,0);gpio_set_direction(EN_PA_EN_PORT,0); gpio_write(EN_PA_EN_PORT,1);}
#endif

 
#if(MUTE_TYPE==AB_D_ONE_PIN_CTL)
 #define PA_MUTE() { gpio_set_die(MUTE_PORT,0);gpio_set_direction(MUTE_PORT,0); gpio_write(MUTE_PORT,0);} 
#define  PA_AB()   { gpio_set_direction(MUTE_PORT,1);gpio_set_pull_up(MUTE_PORT,1);gpio_set_pull_down(MUTE_PORT,1);}
 #define PA_D()   { gpio_set_die(MUTE_PORT,0);gpio_set_direction(MUTE_PORT,0); gpio_write(MUTE_PORT,1);}
#endif






#if(MUTE_TYPE==LTK53XX_CTL)
#define LTK5302_CTL_HIGH() { gpio_set_die(MUTE_PORT,0);gpio_set_direction(MUTE_PORT,0); gpio_write(MUTE_PORT,1);}
#define LTK5302_CTL_LOW()  { gpio_set_die(MUTE_PORT,0);gpio_set_direction(MUTE_PORT,0); gpio_write(MUTE_PORT,0);} 
#endif

#if PA_AD_D_PORT_EN
   #define PA_AB_ON()  { gpio_set_die(PA_ABD_PORT,0);gpio_set_direction(PA_ABD_PORT,0); gpio_write(PA_ABD_PORT,0);}
    #define PA_D_ON()  { gpio_set_die(PA_ABD_PORT,0);gpio_set_direction(PA_ABD_PORT,0); gpio_write(PA_ABD_PORT,1);}  

    #ifdef PA_ABD_PORT1
    
       #define PA_AB_ON1()  { gpio_set_die(PA_ABD_PORT1,0);gpio_set_direction(PA_ABD_PORT1,0); gpio_write(PA_ABD_PORT1,0);}   
        #define PA_D_ON1()   { gpio_set_die(PA_ABD_PORT1,0);gpio_set_direction(PA_ABD_PORT1,0); gpio_write(PA_ABD_PORT1,1);}
    #endif
#endif




#if(MUTE_TYPE==HIGH_MUTE)
     #ifdef MUTE_PORT1
     #define PA_UNMUTE1()   { gpio_set_die(MUTE_PORT1,0);gpio_set_direction(MUTE_PORT1,0); gpio_write(MUTE_PORT1,0);}
     #define PA_MUTE1()     { gpio_set_die(MUTE_PORT1,0);gpio_set_direction(MUTE_PORT1,0); gpio_write(MUTE_PORT1,1);}
     #endif

      #define PA_UNMUTE()   { gpio_set_die(MUTE_PORT,0);gpio_set_direction(MUTE_PORT,0); gpio_write(MUTE_PORT,0);}
      #define PA_MUTE()	    { gpio_set_die(MUTE_PORT,0);gpio_set_direction(MUTE_PORT,0); gpio_write(MUTE_PORT,1);}
#endif

#if(MUTE_TYPE==LOW_MUTE)

     #ifdef MUTE_PORT1
     #define PA_UNMUTE1()   { gpio_set_die(MUTE_PORT1,0);gpio_set_direction(MUTE_PORT1,0); gpio_write(MUTE_PORT1,1);}
     #define PA_MUTE1()     { gpio_set_die(MUTE_PORT1,0);gpio_set_direction(MUTE_PORT1,0); gpio_write(MUTE_PORT1,0);}
     #endif

      #define PA_UNMUTE()   { gpio_set_die(MUTE_PORT,0);gpio_set_direction(MUTE_PORT,0); gpio_write(MUTE_PORT,1);}
      #define PA_MUTE()	    { gpio_set_die(MUTE_PORT,0);gpio_set_direction(MUTE_PORT,0); gpio_write(MUTE_PORT,0);}
#endif

#if(MUTE_TYPE==DISABLE_MUTE)
      #define PA_UNMUTE()   
      #define PA_MUTE()	    
#endif



/*************HAA9802 interface************/
#define Class_off   0
#define ClassD_antibreak_sound_mode1   1
#define ClassD_antibreak_sound_mode2   2
#define ClassD_antibreak_sound_mode3   3
#define ClassD_antibreak_sound_mode4   4
#define ClassAB_antibreak_sound_mode   5

typedef enum
{
	AP_STATUS_IDLE,
	AP_STATUS_STEP1,
	AP_STATUS_STEP2,
	AP_STATUS_STEP3,
	AP_STATUS_STEP4,
	AP_STATUS_END,
} amplifier_status_e;

void user_unmute(bool automute);
void user_mute(u16 ms_2);
void switch_task_mute_set(u16 ms_2);
void user_set_no_audio_automute(void);
void audio_pa_io_init(void);
void user_disable_auto_mute(void);
void user_enable_auto_mute(void);
void user_auto_mute_enable(bool enable);
void auto_mute_check_set(u8 mute);
 void auto_mute_check(void);
 u32 get_mic_energy(void);
 int user_get_energy(void);
 u32 get_lib_mic_energy(void);
 int audio_dac_energy_get(void);
 bool get_dac_audio_on_off(void);

#endif
