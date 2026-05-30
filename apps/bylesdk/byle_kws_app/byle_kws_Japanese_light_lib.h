#ifndef __LIBKWS_BYLE_H__
#define __LIBKWS_BYLE_H__

#define BYLE_ASR_TIMEOUT           15    //ASR timeout Xs

#define MIC_ARRY_TYPE_LINER   0
#define MIC_ARRY_TYPE_CIRCLE  1
#define ACOUSTIC_MODEL_FIELD_NEAR 0
#define ACOUSTIC_MODEL_FIELD_FAR  1
#ifndef KWS_WAKEUP_SCORE_THRED
#define KWS_WAKEUP_SCORE_THRED    (1.86)
#endif
#define KWS_SLEEP_SCORE_THRED    (-0.6)
#ifndef KWS_CMD_SCORE_THRED
#define KWS_CMD_SCORE_THRED       (4.75)
#endif
#define KWS_HASHTABLE_SIZE        (52)

/*---MIC config---*/
#define ACOUSTIC_MODEL_FIELD  ACOUSTIC_MODEL_FIELD_FAR
#define MIC_ARRY_NUM          1

#define LOCAL_TONE_MAX_VOLUME      "[101]"
#define LOCAL_TONE_MIN_VOLUME      "[102]"
#define DEFAULT_PCM_WAKEUP        "[103, 104, 105]"
#define DEFAULT_PCM_ASR_TIMEOUT   "[106]"
#define DEFAULT_PCM_SLEEP         "[106]"
#define DEFAULT_PCM_WELCOME       "[1]"


enum {
                eCMD_default_open,//prende la luz  //开灯: open the light 
		eCMD_default_close,//apaga la luz	//关灯: close the light
		eCMD_changecolor,//cambia de color//变颜色: change the light
		eCMD_brightthelight,//más brillo//亮一点: brighten the light 
		eCMD_dimthelight,//menos brillo   //暗一点: dim the light 
		eCMD_MaximumBright,//brillo máximo //调到最亮: maximum brightness
		eCMD_MinimumBrightn,//brillo mínimo //调到最亮: maximum brightness 
		//eCMD_open0,//regres 	//我回来了: I’m back home
                // eCMD_close0,//me voy  //我出去了: I’m leaving

	  eCMD_setlight,
	  eCMD_coolmode,
	  eCMD_warmmode,
	  eCMD_sunmode,
	  eCMD_nightlight,
	  eCMD_sleep30s,
	  eCMD_sleep10min,
	  eCMD_sleep30min,
	  eCMD_cancelsleepoff,
	eCMD_setcolor,
	 eCMD_yellow,
	 eCMD_white,//
	 eCMD_green,
	 eCMD_blue,
	 eCMD_red,
	 eCMD_purple,
	 eCMD_cyan,
		  eCMD_wakeup_uni,//sofía//

};

#define CMD_NO1 eCMD_MaximumBright
#define CMD_NO2 eCMD_MinimumBrightn

#define NLU_CONTENT_SIZE 7
#define NLU_CONTENT_MAP_SIZE 8





#define SET_TIME_OUT   15 //s
//#define USER_open0  eCMD_open0




static const char* g_nlu_content_str_byle[][2] = {
 [eCMD_default_open] = {"default_open", "[]"},
 [eCMD_default_close] = {"default_close", "[]"},
 [eCMD_changecolor] = {"changecolor", "[]"},
  [eCMD_brightthelight] = {"brightthelight", "[]"},
  [eCMD_dimthelight] = {"dimthelight", "[]"},
  [eCMD_MaximumBright] = {"MaximumBright", "[]"},
  [eCMD_MinimumBrightn] = {"MinimumBrightn", "[]"},

};



/*

电灯をつける
电灯を消す
色を変える
輝度を上げる
輝度を低くする
輝度を最大にする
輝度を最小にする



日语圈灯WY :

开灯: open the light                       电灯をつける
关灯: close the light                      电灯を消す
变颜色: change the light             色を変える
亮一点: brighten the light         輝度を上げる
暗一点: dim the light                  輝度を低くする
调到最亮: maximum brightness   輝度を最大にする
调到最暗: minimum brightness    輝度を最小にする


*/
	


static const u16 Byle_kws_msg_table[]=
	{


	// KEY_NULL,//	  eCMD_wakeup_uni,//sofa//
	 MSG_LED_USB_NIGHT_ON,//		 eCMD_default_open,//prende la luz	//开灯: open the light 
	MSG_LED_OFF,// eCMD_default_close,//apaga la luz	 //关灯: close the light
	MSG_LED_COLOR_DISP_MODE_SEL_NO_WY,// eCMD_changecolor,//cambia de color//变颜色: change the light
	  MSG_LED_VOICE_BRIGHT_UP,//  eCMD_brightthelight,//más brillo//亮一点: brighten the light 
	MSG_LED_VOICE_BRIGHT_DOWM  ,//  eCMD_dimthelight,//menos brillo   //暗一点: dim the light 
	KEY_NULL,//	 MSG_LED_MAX_BRIGHT,// eCMD_MaximumBright,//brillo máximo //调到最亮: maximum brightness
	KEY_NULL,//	 MSG_LED_MIN_BRIGHT,//  eCMD_MinimumBrightn,//brillo mínimo //调到最亮: maximum brightness 
	



	 
	};

static const u16 music_led_wy_msg_table[]=
	{

			 // KEY_NULL,//	   eCMD_wakeup_uni,//sofa//
			  MSG_LED_USB_NIGHT_ON,//		  eCMD_default_open,//prende la luz  //开灯: open the light 
			 MSG_LED_OFF,// eCMD_default_close,//apaga la luz	  //关灯: close the light			 
			 MSG_LED_VOICE_COLOR_TEMP,// eCMD_changecolor,//cambia de color//变颜色: change the light
			   MSG_LED_VOICE_BRIGHT_UP,//  eCMD_brightthelight,//más brillo//亮一点: brighten the light 
			 MSG_LED_VOICE_BRIGHT_DOWM	,//  eCMD_dimthelight,//menos brillo   //暗一点: dim the light 
			KEY_NULL,//	  MSG_LED_MAX_BRIGHT,// eCMD_MaximumBright,//brillo máximo //调到最亮: maximum brightness
			KEY_NULL,//	  MSG_LED_MIN_BRIGHT,//  eCMD_MinimumBrightn,//brillo mínimo //调到最亮: maximum brightness 
		
			 

	
	
			
	};



typedef struct tone_map_s {
	uint16_t idx;
	uint16_t name;
} tone_map_t;

enum {
   BYLE_KWS_IDEX_TONE_NUM_101,
  BYLE_KWS_IDEX_TONE_NUM_102,
   BYLE_KWS_IDEX_TONE_NUM_103,
   BYLE_KWS_IDEX_TONE_NUM_104,

	
   BYLE_KWS_IDEX_TONE_NONE ,
};



/*
101.pcm    已是最大音量
102.pcm    已是最小音量
103.pcm    我在
104.pcm    有需要再叫我
105.pcm    欢迎使用



*/
	static const u8 tone_cmd_table[]=
	{
	0x01,// 103: 主人，您好

	
	};

static const char *const Byle_kws_tone_index[] = {

    [UNISOUMD_IDEX_TONE_NUM_101] = SDFILE_RES_ROOT_PATH"tone/101.*",


	
};

static const tone_map_t tone_mapping[] = {
    {UNISOUMD_IDEX_TONE_NUM_103, 103},


};






#endif

