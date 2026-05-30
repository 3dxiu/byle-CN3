#ifndef __LIBKWS_BYLE_H__
#define __LIBKWS_BYLE_H__

#ifndef BYLE_ASR_TIMEOUT
#define BYLE_ASR_TIMEOUT           10    //ASR timeout Xs
#endif
#define MIC_ARRY_TYPE_LINER   0
#define MIC_ARRY_TYPE_CIRCLE  1
#define ACOUSTIC_MODEL_FIELD_NEAR 0
#define ACOUSTIC_MODEL_FIELD_FAR  1

#ifndef KWS_WAKEUP_SCORE_THRED
#define KWS_WAKEUP_SCORE_THRED    (-4.16)
#endif
#define KWS_SLEEP_SCORE_THRED    (1.78)

#ifndef KWS_CMD_SCORE_THRED
#define KWS_CMD_SCORE_THRED       (-3.52)
#endif

#define KWS_HASHTABLE_SIZE        (24)

/*---MIC config---*/
#define ACOUSTIC_MODEL_FIELD  ACOUSTIC_MODEL_FIELD_FAR
#define MIC_ARRY_NUM          1

#define LOCAL_TONE_MAX_VOLUME      "101"
#define LOCAL_TONE_MIN_VOLUME      "102"
#define DEFAULT_PCM_WAKEUP        "103"
#define DEFAULT_PCM_ASR_TIMEOUT   "105"
#define DEFAULT_PCM_SLEEP         "106"
#define DEFAULT_PCM_WELCOME       "1"


enum {
  eCMD_wakeup_uni,
  eCMD_changecolor,
  eCMD_brightthelight,
  eCMD_dimthelight,
  eCMD_default_open,
  eCMD_default_close,
  eCMD_open0,
  eCMD_close0,
  eCMD_open1,
  eCMD_close1,
  eCMD_changecolor1,
  eCMD_changecolor2,
  eCMD_changecolor3,
  eCMD_sleep,
  eCMD_MaximumBright,
  eCMD_MinimumBright,
  eCMD_sunmode,
  eCMD_sleep10min,
  eCMD_sleep30min,
  eCMD_cancelsleepoff,
  eCMD_yellow,
  eCMD_white,
  eCMD_green,
  eCMD_blue,
  eCMD_red,
  eCMD_purple,
  eCMD_cyan,
  eCMD_changemode,
  eCMD_musicmode,
  eCMD_ColorfulMode,
  
  eCMD_cmd_no,
};

#define NLU_CONTENT_SIZE 31
#define NLU_CONTENT_MAP_SIZE 32

#define USER_CHANGE_COLOR2  eCMD_changecolor1
#define USER_CHANGE_COLOR3  eCMD_changecolor2
#define USER_CHANGE_COLOR4  eCMD_changecolor3

extern const char* g_nlu_content_str[NLU_CONTENT_SIZE][2];
extern const byle_nlu_content_mapping_t g_nlu_content_mapping[NLU_CONTENT_MAP_SIZE];



#define USER_open0  eCMD_open0

//#define USER_open2   eCMD_open1


#define DIASBLE_eCMD_setlight
#define  RE_DEFINE_MAPPING 3081464298U
#define  RE_DEFINE_MAPPING_index  eCMD_brightthelight
#if 0
 static const byle_nlu_content_mapping_t g_nlu_content_mapping_ok[] = {
  {1966348050U/*hey light*/, eCMD_wakeup_uni, NULL},
  {2874705540U/*change the color*/, eCMD_changecolor, NULL},
  {RE_DEFINE_MAPPING/*brighten  the light*/, eCMD_brightthelight, NULL},
  {3215576847U/*dim the light*/, eCMD_dimthelight, NULL},
  {3717175913U/*turn on the light*/, eCMD_default_open, NULL},
  {279435475U/*turn off the light*/, eCMD_default_close, NULL},
  {1393993297U/*open the light*/, eCMD_open0, NULL},
  {2927697023U/*close the light*/, eCMD_close0, NULL},
  {991899945U/*light on*/, eCMD_open1, NULL},
  {684127077U/*light off*/, eCMD_close1, NULL},
  {927977551/*change the colour*/, eCMD_changecolor1, NULL},
  {534625534/*change colour*/, eCMD_changecolor2, NULL},
  {1312396552U/*switch the color*/, eCMD_changecolor3, NULL},
  {109522647U/*sleep*/, eCMD_sleep, NULL},
  {285588049U/*maximum brightness*/, eCMD_MaximumBright, NULL},
  {3332505507U/*minimum brightness*/, eCMD_MinimumBright, NULL},
  {1954078303U/*natural light*/, eCMD_sunmode, NULL},
  {3092248363U/*ten minutes off*/, eCMD_sleep10min, NULL},
  {3547302745U/*half an hour off*/, eCMD_sleep30min, NULL},
  {1015481887U/*cancel timer*/, eCMD_cancelsleepoff, NULL},
  {3681715818U/*yellow light*/, eCMD_yellow, NULL},
  {1909625439U/*white light*/, eCMD_white, NULL},
  {591038905U/*green light*/, eCMD_green, NULL},
  {2792967632U/*blue light*/, eCMD_blue, NULL},
  {3908931783U/*red light*/, eCMD_red, NULL},
  {4285895602U/*purple light*/, eCMD_purple, NULL},
  {3770480089U/*cyan light*/, eCMD_cyan, NULL},
  {1062861410U/*change the mode*/, eCMD_changemode, NULL},
  {3456584382U/*music mode*/, eCMD_musicmode, NULL},
  {2695995081U/*colorful mode*/, eCMD_ColorfulMode, NULL},
};
 #endif
 static const char* g_nlu_content_str_byle[][2] = {
  [eCMD_wakeup_uni] = {"wakeup_uni", "103"},
  [eCMD_changecolor] = {"changecolor", "[]"},
  [eCMD_brightthelight] = {"brightthelight", "[]"},
  [eCMD_dimthelight] = {"dimthelight", "[]"},
  [eCMD_default_open] = {"default_open", "[]"},
  [eCMD_default_close] = {"default_close", "[]"},
  [eCMD_open0] = {"open0", "[]"},
  [eCMD_close0] = {"close0", "[]"},
  [eCMD_open1] = {"open1", "[]"},
  [eCMD_close1] = {"close1", "[]"},
  [eCMD_changecolor1] = {"changecolor1", "[]"},
  [eCMD_changecolor2] = {"changecolor2", "[]"},
  [eCMD_changecolor3] = {"changecolor3", "[]"},
  [eCMD_sleep] = {"sleep", "[]"},
  [eCMD_MaximumBright] = {"MaximumBright", "[]"},
  [eCMD_MinimumBright] = {"MinimumBright", "[]"},
  [eCMD_sunmode] = {"sunmode", "[]"},
  [eCMD_sleep10min] = {"sleep10min", "[]"},
  [eCMD_sleep30min] = {"sleep30min", "[]"},
  [eCMD_cancelsleepoff] = {"cancelsleepoff", "[]"},
  [eCMD_yellow] = {"yellow", "[]"},
  [eCMD_white] = {"white", "[]"},
  [eCMD_green] = {"green", "[]"},
  [eCMD_blue] = {"blue", "[]"},
  [eCMD_red] = {"red", "[]"},
  [eCMD_purple] = {"purple", "[]"},
  [eCMD_cyan] = {"cyan", "[]"},
  [eCMD_changemode] = {"changemode", "[]"},
  [eCMD_musicmode] = {"musicmode", "[]"},
  [eCMD_ColorfulMode] = {"ColorfulMode", "[]"},
  [eCMD_cmd_no] = {"cmd_no", "[]"},
};






#define SET_TIME_OUT   15 //s


#define  EN_SCORE_THRED_FOR_EVERY_CMD
static const float  g_nlu_score_thred[]= {
	KWS_WAKEUP_SCORE_THRED,//eCMD_wakeup_uni,
	KWS_CMD_SCORE_THRED,// eCMD_changecolor,
	KWS_CMD_SCORE_THRED,// eCMD_brightthelight,
	 KWS_CMD_SCORE_THRED,//eCMD_dimthelight,
	KWS_CMD_SCORE_THRED-1.5,// eCMD_default_open,
	KWS_CMD_SCORE_THRED-1.5,// eCMD_default_close,
	KWS_CMD_SCORE_THRED,// eCMD_open0,
	 KWS_CMD_SCORE_THRED,//eCMD_close0,
	 KWS_CMD_SCORE_THRED,//eCMD_open1,
	 KWS_CMD_SCORE_THRED,//eCMD_close1,
	KWS_CMD_SCORE_THRED,// eCMD_changecolor1,
	KWS_CMD_SCORE_THRED,// eCMD_changecolor2,
	KWS_CMD_SCORE_THRED,// eCMD_changecolor3,
	KWS_CMD_SCORE_THRED+1,// eCMD_sleep,
	KWS_CMD_SCORE_THRED,// eCMD_MaximumBright,
	KWS_CMD_SCORE_THRED,// eCMD_MinimumBright,
	KWS_CMD_SCORE_THRED,// eCMD_sunmode,
	KWS_CMD_SCORE_THRED,// eCMD_sleep10min,
	KWS_CMD_SCORE_THRED,// eCMD_sleep30min,
	KWS_CMD_SCORE_THRED,// eCMD_cancelsleepoff,
	 KWS_CMD_SCORE_THRED,//eCMD_yellow,
	KWS_CMD_SCORE_THRED,// eCMD_white,
	KWS_CMD_SCORE_THRED,// eCMD_green,
	KWS_CMD_SCORE_THRED,// eCMD_blue,
	KWS_CMD_SCORE_THRED,// eCMD_red,
	KWS_CMD_SCORE_THRED,// eCMD_purple,
	 KWS_CMD_SCORE_THRED,//eCMD_cyan,
	KWS_CMD_SCORE_THRED,// eCMD_changemode,
	KWS_CMD_SCORE_THRED,// eCMD_musicmode,
	KWS_CMD_SCORE_THRED,// eCMD_ColorfulMode,
		KWS_CMD_SCORE_THRED,// eCMD_cmd_no,



};


/*
usb_灯精简版本B1：
唤醒词：Hey light
命令词：
changecolor=Change the color
brightthelight=brighten  the light
dimthelight=dim the light
default_open=Turn on the light
default_close=Turn off the light
open0=open the light
close0=close the light
open1=Light on
close1=Light off
changecolor1=Change the colour
changecolor2=Change colour
changecolor3=Switch the color
sleep=sleep

usb_all词条B2：
唤醒词：Hey light
命令词：
changecolor=Change the color
brightthelight=brighten  the light
dimthelight=dim the light
default_open=Turn on the light
default_close=Turn off the light
open0=open the light
close0=close the light
open1=Light on
close1=Light off
changecolor1=Change the colour
changecolor2=Change colour
changecolor3=Switch the color
MaximumBright=Maximum Brightness
MinimumBright=Minimum Brightness
sunmode=Natural Light
sleep10min=Ten minutes off
sleep30min=Half an hour off
cancelsleepoff=Cancel timer
yellow=yellow Light
white=white Light
green=green Light
blue=blue Light
red=red Light
purple=purple light
cyan=cyan light
changemode=change the mode
musicmode=music mode
ColorfulMode=colorful mode


*/




	/*
	RGB小夜灯 libB2：
	命令词：
	Change the color|Switch the color|Change color
	brighten  the light
	dim the light
	Turn on the light
	Turn off the light
	open the light
	close the light
	MaximumBright=Maximum Brightness
	MinimumBright=Minimum Brightness
	yellow=yellow Light
	white=white Light
	green=green Light
	blue=blue Light
	red=red Light
	musicmode,
	ColorfulMode,
        */


	static const u16 Byle_kws_msg_table[]=
		{

          MSG_WAKE_UP,// 	  eCMD_wakeup_uni,
          MSG_LED_COLOR_DISP_MODE_SEL_NO_WY,//	  eCMD_changecolor,
          MSG_LED_VOICE_BRIGHT_UP,//	  eCMD_brightthelight,
          MSG_LED_VOICE_BRIGHT_DOWM  ,//	  eCMD_dimthelight,
          MSG_LED_ON,//	  eCMD_default_open,
          MSG_LED_OFF,//	  eCMD_default_close,
          MSG_LED_ON,//	  eCMD_open0,
          MSG_LED_OFF,//	  eCMD_close0,
         KEY_NULL,//    eCMD_open1,
         KEY_NULL,//	   eCMD_close1,
          MSG_LED_COLOR_DISP_MODE_SEL_NO_WY,//	  eCMD_changecolor1,
          MSG_LED_COLOR_DISP_MODE_SEL_NO_WY,//	  eCMD_changecolor2,
          MSG_LED_COLOR_DISP_MODE_SEL_NO_WY,//	  eCMD_changecolor3,
          KEY_NULL,//	  eCMD_sleep,
          MSG_LED_MAX_BRIGHT,//	  eCMD_MaximumBright,
          MSG_LED_MIN_BRIGHT,//  eCMD_MinimumBright,
          KEY_NULL,//	  eCMD_sunmode,
         MSG_LED_SLEEP_10MIN_OFF,//    eCMD_sleep10min,
         MSG_LED_SLEEP_30MIN_OFF,//  eCMD_sleep30min,
         MSG_LED_SLEEP_CANSEL,// eCMD_cancelsleepoff,
          MSG_LED_YELLOW,//	  eCMD_yellow,
          MSG_LED_WHITE,//	  eCMD_white,
          MSG_LED_GREEG,//	  eCMD_green,
          MSG_LED_BLUE,//	  eCMD_blue,
          MSG_LED_REG,//	  eCMD_red,
          MSG_LED_PURPLE,//	  eCMD_purple,
          MSG_LED_cyan,//	  eCMD_cyan,
            MSG_LED_VOICE_DISP_MODE,//	  eCMD_changemode,
          MSG_LED_SENOR_MODE,//musicmode=Music mode
          MSG_LED_COLOR_FULL_CHANGE,//	  eCMD_ColorfulMode,
			  KEY_NULL,//	 eCMD_cmd_no,
		};

#if defined(LED_W_PORT)||defined(LED_Y_PORT)



static const u16 music_led_wy_msg_table[]=
	{

          MSG_WAKE_UP,// 	  eCMD_wakeup_uni,
          MSG_LED_VOICE_COLOR_TEMP,//	  eCMD_changecolor,
          MSG_LED_VOICE_BRIGHT_UP,//	  eCMD_brightthelight,
          MSG_LED_VOICE_BRIGHT_DOWM  ,//	  eCMD_dimthelight,
          MSG_LED_ON,//	  eCMD_default_open,
          MSG_LED_OFF,//	  eCMD_default_close,
          MSG_LED_ON,//	  eCMD_open0,
          MSG_LED_OFF,//	  eCMD_close0,
         MSG_LED_ON,//    eCMD_open1,
         MSG_LED_OFF,//	   eCMD_close1,
          MSG_LED_VOICE_COLOR_TEMP,//	  eCMD_changecolor1,
          MSG_LED_VOICE_COLOR_TEMP,//	  eCMD_changecolor2,
          MSG_LED_VOICE_COLOR_TEMP,//	  eCMD_changecolor3,
          KEY_NULL,//	  eCMD_sleep,
          MSG_LED_MAX_BRIGHT,//	  eCMD_MaximumBright,
          MSG_LED_MIN_BRIGHT,//  eCMD_MinimumBright,
          KEY_NULL,//	  eCMD_sunmode,
         MSG_LED_SLEEP_10MIN_OFF,//    eCMD_sleep10min,
         MSG_LED_SLEEP_30MIN_OFF,//  eCMD_sleep30min,
         MSG_LED_SLEEP_CANSEL,// eCMD_cancelsleepoff,
          MSG_LED_VOICE_COLOR_TEMP_YELLOW,//	  eCMD_yellow,
          MSG_LED_VOICE_COLOR_TEMP_WHITE,//	  eCMD_white,
          KEY_NULL,//	  eCMD_green,
          KEY_NULL,//	  eCMD_blue,
          KEY_NULL,//	  eCMD_red,
          KEY_NULL,//	  eCMD_purple,
          KEY_NULL,//	  eCMD_cyan,
            KEY_NULL,//	  eCMD_changemode,
          KEY_NULL,//musicmode=Music mode
          KEY_NULL,//	  eCMD_ColorfulMode,
			  KEY_NULL,//	 eCMD_cmd_no,
		};


static const u16 music_led_w_msg_table[]=
	{

          MSG_WAKE_UP,// 	  eCMD_wakeup_uni,
          KEY_NULL,//	  eCMD_changecolor,
          MSG_LED_VOICE_BRIGHT_UP,//	  eCMD_brightthelight,
          MSG_LED_VOICE_BRIGHT_DOWM  ,//	  eCMD_dimthelight,
          MSG_LED_ON,//	  eCMD_default_open,
          MSG_LED_OFF,//	  eCMD_default_close,
          MSG_LED_ON,//	  eCMD_open0,
          MSG_LED_OFF,//	  eCMD_close0,
         MSG_LED_ON,//    eCMD_open1,
         MSG_LED_OFF,//	   eCMD_close1,
          KEY_NULL,//	  eCMD_changecolor1,
          KEY_NULL,//	  eCMD_changecolor2,
          KEY_NULL,//	  eCMD_changecolor3,
          KEY_NULL,//	  eCMD_sleep,
          MSG_LED_MAX_BRIGHT,//	  eCMD_MaximumBright,
          MSG_LED_MIN_BRIGHT,//  eCMD_MinimumBright,
          KEY_NULL,//	  eCMD_sunmode,
         MSG_LED_SLEEP_10MIN_OFF,//    eCMD_sleep10min,
         MSG_LED_SLEEP_30MIN_OFF,//  eCMD_sleep30min,
         MSG_LED_SLEEP_CANSEL,// eCMD_cancelsleepoff,
          KEY_NULL,//	  eCMD_yellow,
          KEY_NULL,//	  eCMD_white,
          KEY_NULL,//	  eCMD_green,
          KEY_NULL,//	  eCMD_blue,
          KEY_NULL,//	  eCMD_red,
          KEY_NULL,//	  eCMD_purple,
          KEY_NULL,//	  eCMD_cyan,
            KEY_NULL,//	  eCMD_changemode,
          KEY_NULL,//musicmode=Music mode
          KEY_NULL,//	  eCMD_ColorfulMode,
			  KEY_NULL,//	 eCMD_cmd_no,

		};
static const u16 music_led_wyrgb_msg_table[]=
	{

          MSG_WAKE_UP,// 	  eCMD_wakeup_uni,
          MSG_LED_COLOR_SEL_WITH_WY,//	  eCMD_changecolor,
          MSG_LED_VOICE_BRIGHT_UP,//	  eCMD_brightthelight,
          MSG_LED_VOICE_BRIGHT_DOWM  ,//	  eCMD_dimthelight,
          MSG_LED_ON,//	  eCMD_default_open,
          MSG_LED_OFF,//	  eCMD_default_close,
          MSG_LED_ON,//	  eCMD_open0,
          MSG_LED_OFF,//	  eCMD_close0,
         MSG_LED_ON,//    eCMD_open1,
         MSG_LED_OFF,//	   eCMD_close1,
          MSG_LED_COLOR_SEL_WITH_WY,//	  eCMD_changecolor1,
          MSG_LED_COLOR_SEL_WITH_WY,//	  eCMD_changecolor2,
          MSG_LED_COLOR_SEL_WITH_WY,//	  eCMD_changecolor3,
          KEY_NULL,//	  eCMD_sleep,
          MSG_LED_MAX_BRIGHT,//	  eCMD_MaximumBright,
          MSG_LED_MIN_BRIGHT,//  eCMD_MinimumBright,
          KEY_NULL,//	  eCMD_sunmode,
         MSG_LED_SLEEP_10MIN_OFF,//    eCMD_sleep10min,
         MSG_LED_SLEEP_30MIN_OFF,//  eCMD_sleep30min,
         MSG_LED_SLEEP_CANSEL,// eCMD_cancelsleepoff,
          MSG_LED_YELLOW,//	  eCMD_yellow,
          MSG_LED_WHITE,//	  eCMD_white,
          MSG_LED_GREEG,//	  eCMD_green,
          MSG_LED_BLUE,//	  eCMD_blue,
          MSG_LED_REG,//	  eCMD_red,
          MSG_LED_PURPLE,//	  eCMD_purple,
          MSG_LED_cyan,//	  eCMD_cyan,
            MSG_LED_VOICE_DISP_MODE,//	  eCMD_changemode,
          MSG_LED_SENOR_MODE,//musicmode=Music mode
          MSG_LED_COLOR_FULL_CHANGE,//	  eCMD_ColorfulMode,
			  KEY_NULL,//	 eCMD_cmd_no,

		};

static const u16 music_led_wrgb_msg_table[]=
	{

          MSG_WAKE_UP,// 	  eCMD_wakeup_uni,
          MSG_LED_COLOR_SEL_WITH_W,//	  eCMD_changecolor,
          MSG_LED_VOICE_BRIGHT_UP,//	  eCMD_brightthelight,
          MSG_LED_VOICE_BRIGHT_DOWM  ,//	  eCMD_dimthelight,
          MSG_LED_ON,//	  eCMD_default_open,
          MSG_LED_OFF,//	  eCMD_default_close,
          MSG_LED_ON,//	  eCMD_open0,
          MSG_LED_OFF,//	  eCMD_close0,
         MSG_LED_ON,//    eCMD_open1,
         MSG_LED_OFF,//	   eCMD_close1,
          MSG_LED_COLOR_SEL_WITH_W,//	  eCMD_changecolor1,
          MSG_LED_COLOR_SEL_WITH_W,//	  eCMD_changecolor2,
          MSG_LED_COLOR_SEL_WITH_W,//	  eCMD_changecolor3,
          KEY_NULL,//	  eCMD_sleep,
          MSG_LED_MAX_BRIGHT,//	  eCMD_MaximumBright,
          MSG_LED_MIN_BRIGHT,//  eCMD_MinimumBright,
          KEY_NULL,//	  eCMD_sunmode,
         MSG_LED_SLEEP_10MIN_OFF,//    eCMD_sleep10min,
         MSG_LED_SLEEP_30MIN_OFF,//  eCMD_sleep30min,
         MSG_LED_SLEEP_CANSEL,// eCMD_cancelsleepoff,
          MSG_LED_YELLOW,//	  eCMD_yellow,
          MSG_LED_WHITE,//	  eCMD_white,
          MSG_LED_GREEG,//	  eCMD_green,
          MSG_LED_BLUE,//	  eCMD_blue,
          MSG_LED_REG,//	  eCMD_red,
          MSG_LED_PURPLE,//	  eCMD_purple,
          MSG_LED_cyan,//	  eCMD_cyan,
            MSG_LED_VOICE_DISP_MODE,//	  eCMD_changemode,
          MSG_LED_SENOR_MODE,//musicmode=Music mode
          MSG_LED_COLOR_FULL_CHANGE,//	  eCMD_ColorfulMode,

		  KEY_NULL,//	 eCMD_cmd_no,
		};

#endif


typedef struct tone_map_s {
	uint16_t idx;
	uint16_t name;
} tone_map_t;

enum {
    BYLE_KWS_IDEX_TONE_NUM_101,
    BYLE_KWS_IDEX_TONE_NUM_102,
    BYLE_KWS_IDEX_TONE_NUM_103,
    BYLE_KWS_IDEX_TONE_NUM_104,
    BYLE_KWS_IDEX_TONE_NUM_105,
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
	0xf1,// 104: 谢谢使用

	
	};

static const char *const Byle_kws_tone_index[] = {

    [BYLE_KWS_IDEX_TONE_NUM_101] = SDFILE_RES_ROOT_PATH"tone/101.*",
     [BYLE_KWS_IDEX_TONE_NUM_102] = SDFILE_RES_ROOT_PATH"tone/102.*",
     [BYLE_KWS_IDEX_TONE_NUM_103] = SDFILE_RES_ROOT_PATH"tone/103.*",
     [BYLE_KWS_IDEX_TONE_NUM_104] = SDFILE_RES_ROOT_PATH"tone/104.*",
     [BYLE_KWS_IDEX_TONE_NUM_105] = SDFILE_RES_ROOT_PATH"tone/105.*",


	
};

static const tone_map_t tone_mapping[] = {
    {BYLE_KWS_IDEX_TONE_NUM_101, 101},
    {BYLE_KWS_IDEX_TONE_NUM_102, 102},
    {BYLE_KWS_IDEX_TONE_NUM_103, 103},
    {BYLE_KWS_IDEX_TONE_NUM_104, 104},
    {BYLE_KWS_IDEX_TONE_NUM_105, 105},
};






#endif
