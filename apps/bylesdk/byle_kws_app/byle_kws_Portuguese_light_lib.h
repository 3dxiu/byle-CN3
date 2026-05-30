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
	         eCMD_wakeup_uni,//sofía//
                eCMD_default_open,//prende la luz  //开灯: open the light 
		eCMD_default_close,//apaga la luz	//关灯: close the light
		eCMD_changecolor,//cambia de color//变颜色: change the light
		eCMD_brightthelight,//más brillo//亮一点: brighten the light 
		eCMD_dimthelight,//menos brillo   //暗一点: dim the light 
		eCMD_red,//luz roja    // 红灯: red light
		eCMD_green,//luz verde	//	绿灯: green light
		eCMD_blue,//luz azul  //蓝灯: blue light
		eCMD_cyan,//  luz cian	//	青灯: cyan light
		eCMD_yellow,//luz amarilla //  黄灯: yellow light
		eCMD_purple,//luz morada//紫灯: purple light 
		eCMD_white,//luz blanca //白灯: white light 
		eCMD_pink,//luz rosa	 //粉 红灯: red light
		eCMD_purple1,//luz lila 	  //淡紫色 : red light
		eCMD_MaximumBright,//brillo máximo //调到最亮: maximum brightness
		eCMD_MinimumBrightn,//brillo mínimo //调到最亮: maximum brightness 
		eCMD_open1,//regres 	//我回来了: I’m back home
                 eCMD_close1,//me voy  //我出去了: I’m leaving


	  eCMD_musicmode,
	  eCMD_changemode,
	  eCMD_ColorfulMode,
	  eCMD_Breathingmode,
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

};


#define NLU_CONTENT_SIZE 7
#define NLU_CONTENT_MAP_SIZE 8

//extern const char* g_nlu_content_str[NLU_CONTENT_SIZE][2];
//extern const byle_nlu_content_mapping_t g_nlu_content_mapping[NLU_CONTENT_MAP_SIZE];




#define SET_TIME_OUT   15 //s
#define USER_open0  eCMD_open1


//#define  EN_SCORE_THRED_FOR_EVERY_CMD

static const float  g_nlu_score_thred[]= {
               	KWS_CMD_SCORE_THRED,//			   eCMD_default_open,
		KWS_CMD_SCORE_THRED,//			   eCMD_default_close,
		KWS_CMD_SCORE_THRED,//		            eCMD_dimthelight,
		KWS_CMD_SCORE_THRED,//			   eCMD_brightthelight,
		KWS_CMD_SCORE_THRED,//			   eCMD_MaximumBright,
		KWS_CMD_SCORE_THRED,//			   eCMD_MinimumBrightn,
	


};



static const char* g_nlu_content_str_byle[][2] = {
 [eCMD_default_open] = {"default_open", "[]"},
 [eCMD_default_close] = {"default_close", "[]"},
  [eCMD_brightthelight] = {"brightthelight", "[]"},
  [eCMD_dimthelight] = {"dimthelight", "[]"},
  [eCMD_MaximumBright] = {"MaximumBright", "[]"},
  [eCMD_MinimumBrightn] = {"MinimumBrightn", "[]"},

};



/*

luz cian  //  青灯: cyan light
brillo mínimo //调到最亮: maximum brightness 
me voy  //我出去了: I’m leaving
más brillo//亮一点: brighten the light 
sofa//
luz rosa     //粉 红灯: red light
luz lila       //淡紫色 : red light
luz azul  //蓝灯: blue light
luz roja    // 红灯: red light
luz verde  //  绿灯: green light
brillo máximo //调到最亮: maximum brightness
luz amarilla //  黄灯: yellow light
regres     //我回来了: I’m back home
menos brillo   //暗一点: dim the light 
apaga la luz   //关灯: close the light
prende la luz  //开灯: open the light 
cambia de color//变颜色: change the light
luz blanca //白灯: white light 
luz morada//紫灯: purple light 

RGB  夜灯:
sofa// 唤醒词

开灯: open the light                        acender a luz
关灯: close the light                        apagar a luz
变颜色: change the light              mudan?a de cor
亮一点: brighten the light             mais iluminada
暗一点: dim the light                     mais escura
红灯: red light                               luz vermelha
绿灯: green light                             luz verde
蓝灯: blue light                                luz azul
青灯: cyan light                               luz ciano
黄灯: yellow light                             luz amarela
紫灯: purple light                             luz morada
白灯: white light                             luz branca
粉 红灯: red light                          luz rosa
淡紫色 : red light                          luz lilás

调到最亮: maximum brightness   ilumina??o máxima
调到最暗: minimum brightness    ilumina??o mínima
我回来了: I’m back home       eu voltei
我出去了: I’m leaving            eu saí
我睡觉了: I’m going to sleep   vou dormir



圈灯WY :
sofa// 唤醒词

开灯: open the light                        prende la luz
关灯: close the light                        apaga la luz
变颜色: change the light              cambia de color
亮一点: brighten the light             más brillo
暗一点: dim the light                     menos brillo 
黄灯: yellow light                             luz amarilla
白灯: white light                               luz blanca
调到最亮: maximum brightness    brillo máximo
调到最暗: minimum brightness     brillo minimo
我回来了: I’m back home         regresé
我出去了: I’m leaving              me voy
我睡觉了: I’m going to sleep    Me voy a dormir // me voy a acostar

*/
	


static const u16 Byle_kws_msg_table[]=
	{


	 KEY_NULL,//	  eCMD_wakeup_uni,//sofa//
	 MSG_LED_USB_NIGHT_ON,//		 eCMD_default_open,//prende la luz	//开灯: open the light 
	MSG_LED_OFF,// eCMD_default_close,//apaga la luz	 //关灯: close the light
	 MSG_LED_COLOR_DISP_MODE_SEL_NO_WY,// eCMD_changecolor,//cambia de color//变颜色: change the light
	  MSG_LED_VOICE_BRIGHT_UP,//  eCMD_brightthelight,//más brillo//亮一点: brighten the light 
	MSG_LED_VOICE_BRIGHT_DOWM  ,//  eCMD_dimthelight,//menos brillo   //暗一点: dim the light 
	MSG_LED_REG,// eCMD_red,//luz roja	// 红灯: red light
	  MSG_LED_GREEG,//  eCMD_green,//luz verde  //  绿灯: green light
	   MSG_LED_BLUE,// eCMD_blue,//luz azul  //蓝灯: blue light
	 MSG_LED_cyan,//  eCMD_cyan,//  luz cian  //  青灯: cyan light
		MSG_LED_YELLOW,//  eCMD_yellow,//luz amarilla //	黄灯: yellow light
	MSG_LED_PURPLE,//  eCMD_purple,//luz morada//紫灯: purple light 
		 MSG_LED_WHITE,//   eCMD_white,//luz blanca //白灯: white light 
	 MSG_LED_PINK,// eCMD_pink,//luz rosa	  //粉 红灯: red light
	MSG_LED_BLUE3,// eCMD_purple1,//luz lila	   //淡紫色 : red light
	 MSG_LED_MAX_BRIGHT,// eCMD_MaximumBright,//brillo máximo //调到最亮: maximum brightness
	 MSG_LED_MIN_BRIGHT,//  eCMD_MinimumBrightn,//brillo mínimo //调到最亮: maximum brightness 
	  MSG_LED_USB_NIGHT_ON,//eCMD_open1,//regres	 //我回来了: I’m back home
	MSG_LED_OFF,//	  eCMD_close1,//me voy	//我出去了: I’m leaving



	 
	};


static const u16 music_led_wy_msg_table[]=
	{

			  KEY_NULL,//	   eCMD_wakeup_uni,//sofa//
			  MSG_LED_USB_NIGHT_ON,//		  eCMD_default_open,//prende la luz  //开灯: open the light 
			 MSG_LED_OFF,// eCMD_default_close,//apaga la luz	  //关灯: close the light
			  MSG_LED_VOICE_COLOR_TEMP,// eCMD_changecolor,//cambia de color//变颜色: change the light
			   MSG_LED_VOICE_BRIGHT_UP,//  eCMD_brightthelight,//más brillo//亮一点: brighten the light 
			 MSG_LED_VOICE_BRIGHT_DOWM	,//  eCMD_dimthelight,//menos brillo   //暗一点: dim the light 
			 KEY_NULL,// eCMD_red,//luz roja  // 红灯: red light
			   KEY_NULL,//  eCMD_green,//luz verde  //  绿灯: green light
				KEY_NULL,// eCMD_blue,//luz azul  //蓝灯: blue light
			  KEY_NULL,//  eCMD_cyan,//  luz cian  //  青灯: cyan light
				 MSG_LED_VOICE_COLOR_TEMP_YELLOW,//	eCMD_yellow,//luz amarilla //	 黄灯: yellow light
			 KEY_NULL,//	eCMD_purple,//luz morada//紫灯: purple light 
				  MSG_LED_VOICE_COLOR_TEMP_WHITE,//	 eCMD_white,//luz blanca //白灯: white light 
			  KEY_NULL,// eCMD_pink,//luz rosa	   //粉 红灯: red light
			 KEY_NULL,// eCMD_purple1,//luz lila		//淡紫色 : red light
			  MSG_LED_MAX_BRIGHT,// eCMD_MaximumBright,//brillo máximo //调到最亮: maximum brightness
			  MSG_LED_MIN_BRIGHT,//  eCMD_MinimumBrightn,//brillo mínimo //调到最亮: maximum brightness 
			   MSG_LED_USB_NIGHT_ON,//eCMD_open1,//regres	  //我回来了: I’m back home
			 MSG_LED_OFF,//    eCMD_close1,//me voy  //我出去了: I’m leaving
			 

	
	
			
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

    [BYLE_KWS_IDEX_TONE_NUM_101] = SDFILE_RES_ROOT_PATH"tone/101.*",


	
};

static const tone_map_t tone_mapping[] = {
    {BYLE_KWS_IDEX_TONE_NUM_103, 103},


};






#endif


