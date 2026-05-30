#ifndef __LIBKWS_BYLE_H__
#define __LIBKWS_BYLE_H__

#define BYLE_ASR_TIMEOUT           15    //ASR timeout Xs

#define MIC_ARRY_TYPE_LINER   0
#define MIC_ARRY_TYPE_CIRCLE  1
#define ACOUSTIC_MODEL_FIELD_NEAR 0
#define ACOUSTIC_MODEL_FIELD_FAR  1
#ifndef KWS_WAKEUP_SCORE_THRED
#define KWS_WAKEUP_SCORE_THRED    (-2.86)
#endif
#define KWS_SLEEP_SCORE_THRED    (-0.6)
#ifndef KWS_CMD_SCORE_THRED
#define KWS_CMD_SCORE_THRED       (-3.75)
#endif
#define KWS_HASHTABLE_SIZE        (52)

/*---MIC config---*/
#define ACOUSTIC_MODEL_FIELD  ACOUSTIC_MODEL_FIELD_FAR
#define MIC_ARRY_NUM          1




enum {
  eCMD_wakeup_uni,
  eCMD_A1,
  eCMD_A2,
  eCMD_A3,
  eCMD_A4,
  eCMD_A5,
  eCMD_A6,
  eCMD_A7,
  eCMD_A8,
  eCMD_A9,
  eCMD_A10,
  eCMD_A11,
  eCMD_A12,
  eCMD_A13,
  eCMD_A14,
  eCMD_A15,
  eCMD_A16,
  eCMD_A17,
  eCMD_A18,
  eCMD_A19,
  eCMD_A20,
  eCMD_A21,
  eCMD_A22,
  eCMD_A23,
  eCMD_A24,
  eCMD_open,
  eCMD_close,
  eCMD_dimthelight,
  eCMD_brightthelight,
  eCMD_default_open,
  eCMD_default_close,
  eCMD_changecolor,
  eCMD_coolmode,
  eCMD_warmmode,
  eCMD_sunmode,
  eCMD_musicmode,
  eCMD_ColorfulMode,
  eCMD_Breathingmode,
  eCMD_changemode,
};

#define NLU_CONTENT_SIZE 39
#define NLU_CONTENT_MAP_SIZE 45

extern const char* g_nlu_content_str[NLU_CONTENT_SIZE][2];
extern const byle_nlu_content_mapping_t g_nlu_content_mapping[NLU_CONTENT_MAP_SIZE];


#define CMD_NO1 eCMD_A24



#define SET_TIME_OUT   15 //s




static const u16 Byle_kws_msg_table[]=
{
	
KEY_NULL,//eCMD_wakeup_uni
MSG_FAN_MOTOR_ON,//A1=打开风扇
MSG_FAN_MOTOR_OFF,//A2=关闭风扇
#ifdef	FAN_SWING_PORT
MSG_FanSwingOn,//A3=打开摇头
MSG_FanSwingOff,//A4=关闭摇头
#else
KEY_NULL,//A3=打开摇头
KEY_NULL,//A4=关闭摇头
#endif
MSG_Windspeed1,//A5=一档风
MSG_Windspeed2,//A6=二档风
MSG_Windspeed2,//A7=两档风
MSG_Windspeed3,//A8=三档风
#ifdef 	ENABLE_FAN_GRADE6

MSG_Windspeed4,//A9=四档风
MSG_Windspeed5,//A10=五档风
MSG_Windspeed6,//A11=六档风
#else
KEY_NULL,//A9=四档风
KEY_NULL,//A10=五档风
KEY_NULL,//A11=六档风
#endif
MSG_Wind_max,//A12=最大风
MSG_Wind_min,//A13=最小风
KEY_FAN_WIND_UP,//A14=调大风速
KEY_FAN_WIND_DOWM,//A15=调小风速
MSG_FanTurnOffTimer1,//A16=定时一小时
MSG_FanTurnOffTimer2,//A17=定时二小时
MSG_FanTurnOffTimer2,//A18=定时两小时
MSG_FanTurnOffTimer4,//A19=定时四小时
MSG_FanTurnOffTimer8,//A20=定时八小时
MSG_cansel_time,//A21=取消定时
KEY_FAN_natural_wind,//A22=自然风
KEY_FAN_natural_wind_sleep,//A23=睡眠风
KEY_NULL,//A24=定时|档风|打开|关闭
 MSG_LED_USB_NIGHT_ON,//	eCMD_open,
 MSG_LED_OFF,//	eCMD_close,
 MSG_LED_VOICE_BRIGHT_UP,// 	eCMD_dimthelight,
MSG_LED_VOICE_BRIGHT_DOWM  ,//	eCMD_brightthelight,
 MSG_LED_USB_NIGHT_ON,//	eCMD_default_open,
 MSG_LED_OFF,//	eCMD_default_close,
MSG_LED_VOICE_COLOR_TEMP,// 	eCMD_changecolor,
MSG_LED_VOICE_COLOR_TEMP_WHITE,//	eCMD_coolmode,
 MSG_LED_VOICE_COLOR_TEMP_YELLOW,//	eCMD_warmmode,
MSG_LED_VOICE_COLOR_TEMP_SUN,// sunmode,
MSG_SPILEDS_COLOR_RHYTHM,//eCMD_musicmode,
 MSG_SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE,// eCMD_ColorfulMode,
MSG_SPILEDS_RAINBALL_DOUBLE,// eCMD_Breathingmode,
MSG_SPILEDS_USERMODE_LOOP,//eCMD_changecolor3,

};

/*
库：    US326_FAN_LIGHT_C1_LIB

唤醒词：
智能风扇
小爱小爱

A1=打开风扇
A2=关闭风扇
A3=打开摇头
A4=关闭摇头
A5=一档风
A6=二档风
A7=两档风
A8=三档风
A9=四档风
A10=五档风
A11=六档风
A12=最大风
A13=最小风
A14=调大风速
A15=调小风速
A16=定时一小时
A17=定时二小时
A18=定时两小时
A19=定时四小时
A20=定时八小时
A21=取消定时
A22=自然风
A23=睡眠风
A24=定时|档风|打开|关闭
open=开灯
close=关灯
dimthelight=亮一点
brightthelight=暗一点
default_open=打开灯光     
default_close=关闭灯光
changecolor=变颜色
coolmode=白色光
warmmode=黄色光
sunmode=中性光
musicmode=音悦律动|音悦模式|律动模式
ColorfulMode=七彩变色
Breathingmode=呼吸变色
changemode=切换模式




101.pcm    已是最大音量
102.pcm    已是最小音量
103.pcm    我在
104.pcm    有需要再叫我
105.pcm    欢迎使用智能风扇，可以使用小爱小爱唤醒我
106.pcm    好的
500.mp3	1档风

501.mp3	2档风

502.mp3	3档风

503.mp3	4档风

504.mp3	5档风

505.mp3	6档风

506.mp3	风扇已打开

507.mp3	风扇已关闭

508.mp3	已打开摇头

509.mp3	已关闭摇头

510.mp3	最大风

511.mp3	最小风

512.mp3	已定时一小时

513.mp3	已定时二小时

514.mp3	已定时四小时

515.mp3	已定时八小时

516.mp3	已取消定时

517.mp3	音量已增大

518.mp3	音量已减小

519.mp3	语音播报已开启

520.mp3	语音播报已关闭

*/
#define LOCAL_TONE_MAX_VOLUME      "101"
#define LOCAL_TONE_MIN_VOLUME      "102"
#define DEFAULT_PCM_WAKEUP        "103"
#define DEFAULT_PCM_ASR_TIMEOUT   "104"
#define DEFAULT_PCM_SLEEP         "106"
#define DEFAULT_PCM_WELCOME       "105"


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
    BYLE_KWS_IDEX_TONE_NUM_106,
      BYLE_KWS_IDEX_TONE_NUM_500,
    BYLE_KWS_IDEX_TONE_NUM_501,
    BYLE_KWS_IDEX_TONE_NUM_502,
    BYLE_KWS_IDEX_TONE_NUM_503,
    BYLE_KWS_IDEX_TONE_NUM_504,//10
    BYLE_KWS_IDEX_TONE_NUM_505,
    BYLE_KWS_IDEX_TONE_NUM_506,
    BYLE_KWS_IDEX_TONE_NUM_507,
    BYLE_KWS_IDEX_TONE_NUM_508,
    BYLE_KWS_IDEX_TONE_NUM_509,
    BYLE_KWS_IDEX_TONE_NUM_510,
    BYLE_KWS_IDEX_TONE_NUM_511,
    BYLE_KWS_IDEX_TONE_NUM_512,
    BYLE_KWS_IDEX_TONE_NUM_513,
    BYLE_KWS_IDEX_TONE_NUM_514,//20
    BYLE_KWS_IDEX_TONE_NUM_515,
    BYLE_KWS_IDEX_TONE_NUM_516,
    BYLE_KWS_IDEX_TONE_NUM_517,
    BYLE_KWS_IDEX_TONE_NUM_518,
    BYLE_KWS_IDEX_TONE_NUM_519,
    BYLE_KWS_IDEX_TONE_NUM_520,
    BYLE_KWS_IDEX_TONE_NUM_521,
    BYLE_KWS_IDEX_TONE_NUM_522,
	
    BYLE_KWS_IDEX_TONE_NONE ,
};
#define  KWSA_SDK_POWER_ON_TONE "105"


static const char* g_nlu_content_str_byle[][2] = {
  [eCMD_wakeup_uni] = {"wakeup_uni", "103"},
  [eCMD_A1] = {"A1", "506"},
  [eCMD_A2] = {"A2", "507"},
#ifdef	FAN_SWING_PORT
  [eCMD_A3] = {"A3", "508"},
    [eCMD_A4] = {"A4", "509"},
  #else
    [eCMD_A3] = {"cmd_no", " "},
  [eCMD_A4] = {"cmd_no", " "},
  #endif
  [eCMD_A5] = {"A5", "500"},
  [eCMD_A6] = {"A6", "501"},
  [eCMD_A7] = {"A7", "501"},
  [eCMD_A8] = {"A8", "502"},
  
#ifdef 	ENABLE_FAN_GRADE6
  [eCMD_A9] = {"A9", "503"},
  [eCMD_A10] = {"A10", "504"},
  [eCMD_A11] = {"A11", "505"},
  #else
  [eCMD_A9] = {"cmd_no", " "},
  [eCMD_A10] = {"cmd_no", " "},
  [eCMD_A11] = {"cmd_no", " "},
 #endif
  [eCMD_A12] = {"A12", "510"},
  [eCMD_A13] = {"A13", "511"},
  [eCMD_A14] = {"A14", "106"},
  [eCMD_A15] = {"A15", "106"},
  [eCMD_A16] = {"A16", "512"},
  [eCMD_A17] = {"A17", "513"},
  [eCMD_A18] = {"A18", "513"},
   [eCMD_A19] = {"A19", "514"},
  [eCMD_A20] = {"A20", "515"},
  [eCMD_A21] = {"A21", "516"},
  [eCMD_A22] = {"A22", "521"},
  [eCMD_A23] = {"A23", "522"},
  [eCMD_A24] = {"cmd_no", "106"},
  [eCMD_dimthelight] = {"cmd_no", "106"},
  [eCMD_brightthelight] = {"cmd_no", "106"},
  [eCMD_default_open] = {"cmd_no", "106"},
  [eCMD_default_close] = {"cmd_no", "106"},
  [eCMD_changecolor] = {"cmd_no", "106"},
  [eCMD_coolmode] = {"cmd_no", "106"},
  [eCMD_warmmode] = {"cmd_no", "106"},
  [eCMD_sunmode] = {"cmd_no", "106"},
  [eCMD_musicmode] = {"cmd_no", "106"},
  [eCMD_ColorfulMode] = {"cmd_no", "106"},
  [eCMD_Breathingmode] = {"cmd_no", "106"},
  [eCMD_changemode] = {"cmd_no", "106"},

};



static const char *const Byle_kws_tone_index[] = {
    [BYLE_KWS_IDEX_TONE_NUM_101] = SDFILE_RES_ROOT_PATH"tone/101.*",
    [BYLE_KWS_IDEX_TONE_NUM_102] = SDFILE_RES_ROOT_PATH"tone/102.*",
    [BYLE_KWS_IDEX_TONE_NUM_103] = SDFILE_RES_ROOT_PATH"tone/103.*",
    [BYLE_KWS_IDEX_TONE_NUM_104] = SDFILE_RES_ROOT_PATH"tone/104.*",
    [BYLE_KWS_IDEX_TONE_NUM_105] = SDFILE_RES_ROOT_PATH"tone/105.*",
    [BYLE_KWS_IDEX_TONE_NUM_106] = SDFILE_RES_ROOT_PATH"tone/106.*",
		[BYLE_KWS_IDEX_TONE_NUM_500] = SDFILE_RES_ROOT_PATH"tone/500.*",
		[BYLE_KWS_IDEX_TONE_NUM_501] = SDFILE_RES_ROOT_PATH"tone/501.*",
		[BYLE_KWS_IDEX_TONE_NUM_502] = SDFILE_RES_ROOT_PATH"tone/502.*",
		[BYLE_KWS_IDEX_TONE_NUM_503] = SDFILE_RES_ROOT_PATH"tone/503.*",
		[BYLE_KWS_IDEX_TONE_NUM_504] = SDFILE_RES_ROOT_PATH"tone/504.*",//10
		[BYLE_KWS_IDEX_TONE_NUM_505] = SDFILE_RES_ROOT_PATH"tone/505.*",
		[BYLE_KWS_IDEX_TONE_NUM_506] = SDFILE_RES_ROOT_PATH"tone/506.*",
		[BYLE_KWS_IDEX_TONE_NUM_507] = SDFILE_RES_ROOT_PATH"tone/507.*",
		[BYLE_KWS_IDEX_TONE_NUM_508] = SDFILE_RES_ROOT_PATH"tone/508.*",
		[BYLE_KWS_IDEX_TONE_NUM_509] = SDFILE_RES_ROOT_PATH"tone/509.*",
		[BYLE_KWS_IDEX_TONE_NUM_510] = SDFILE_RES_ROOT_PATH"tone/510.*",
		[BYLE_KWS_IDEX_TONE_NUM_511] = SDFILE_RES_ROOT_PATH"tone/511.*",
		[BYLE_KWS_IDEX_TONE_NUM_512] = SDFILE_RES_ROOT_PATH"tone/512.*",
		[BYLE_KWS_IDEX_TONE_NUM_513] = SDFILE_RES_ROOT_PATH"tone/513.*",//20
		[BYLE_KWS_IDEX_TONE_NUM_514] = SDFILE_RES_ROOT_PATH"tone/514.*",
		[BYLE_KWS_IDEX_TONE_NUM_515] = SDFILE_RES_ROOT_PATH"tone/515.*",
		[BYLE_KWS_IDEX_TONE_NUM_516] = SDFILE_RES_ROOT_PATH"tone/516.*",
		[BYLE_KWS_IDEX_TONE_NUM_517] = SDFILE_RES_ROOT_PATH"tone/517.*",
		[BYLE_KWS_IDEX_TONE_NUM_518] = SDFILE_RES_ROOT_PATH"tone/518.*",
		[BYLE_KWS_IDEX_TONE_NUM_519] = SDFILE_RES_ROOT_PATH"tone/519.*",
		[BYLE_KWS_IDEX_TONE_NUM_520] = SDFILE_RES_ROOT_PATH"tone/520.*",
		[BYLE_KWS_IDEX_TONE_NUM_521] = SDFILE_RES_ROOT_PATH"tone/521.*",
		[BYLE_KWS_IDEX_TONE_NUM_522] = SDFILE_RES_ROOT_PATH"tone/522.*",

    
};

static const tone_map_t tone_mapping[] = {
    {BYLE_KWS_IDEX_TONE_NUM_101, 101},
    {BYLE_KWS_IDEX_TONE_NUM_102, 102},
    {BYLE_KWS_IDEX_TONE_NUM_103, 103},
     {BYLE_KWS_IDEX_TONE_NUM_104, 104},
    {BYLE_KWS_IDEX_TONE_NUM_105, 105},
    {BYLE_KWS_IDEX_TONE_NUM_106, 106},
    {BYLE_KWS_IDEX_TONE_NUM_500, 500},
     {BYLE_KWS_IDEX_TONE_NUM_501, 501},
     {BYLE_KWS_IDEX_TONE_NUM_502, 502},
     {BYLE_KWS_IDEX_TONE_NUM_503, 503},
     {BYLE_KWS_IDEX_TONE_NUM_504, 504},
     {BYLE_KWS_IDEX_TONE_NUM_505, 505},
     {BYLE_KWS_IDEX_TONE_NUM_506, 506},
     {BYLE_KWS_IDEX_TONE_NUM_507, 507},
     {BYLE_KWS_IDEX_TONE_NUM_508, 508},
     {BYLE_KWS_IDEX_TONE_NUM_509, 509},
    {BYLE_KWS_IDEX_TONE_NUM_510, 510},
    {BYLE_KWS_IDEX_TONE_NUM_511, 511},
    {BYLE_KWS_IDEX_TONE_NUM_512, 512},
    {BYLE_KWS_IDEX_TONE_NUM_513, 513},
    {BYLE_KWS_IDEX_TONE_NUM_514, 514},
    {BYLE_KWS_IDEX_TONE_NUM_515, 515},
    {BYLE_KWS_IDEX_TONE_NUM_516, 516},
    {BYLE_KWS_IDEX_TONE_NUM_517, 517},
    {BYLE_KWS_IDEX_TONE_NUM_518, 518},
    {BYLE_KWS_IDEX_TONE_NUM_519, 519},
    {BYLE_KWS_IDEX_TONE_NUM_520, 520},
    {BYLE_KWS_IDEX_TONE_NUM_521, 521},
    {BYLE_KWS_IDEX_TONE_NUM_522, 522},

};


static const u8 tone_cmd_table[]=
{
    BYLE_KWS_IDEX_TONE_NUM_101,
   BYLE_KWS_IDEX_TONE_NUM_102,
    BYLE_KWS_IDEX_TONE_NUM_103,
     BYLE_KWS_IDEX_TONE_NUM_104,
    BYLE_KWS_IDEX_TONE_NUM_105,
    BYLE_KWS_IDEX_TONE_NUM_106,


};
#endif

