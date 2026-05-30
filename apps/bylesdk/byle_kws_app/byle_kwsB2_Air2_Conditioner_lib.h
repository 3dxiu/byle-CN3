#ifndef __LIBKWS_UTILS_H__
#define __LIBKWS_UTILS_H__

#define BYLE_ASR_TIMEOUT           15    //ASR timeout Xs

#define UNI_MIC_ARRY_TYPE_LINER   0
#define UNI_MIC_ARRY_TYPE_CIRCLE  1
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
#define UNI_MIC_ARRY_NUM          1

#define LOCAL_TONE_MAX_VOLUME      "[101]"
#define LOCAL_TONE_MIN_VOLUME      "[102]"
#define DEFAULT_PCM_WAKEUP        "[103, 504, 106]"
#define DEFAULT_PCM_ASR_TIMEOUT   " "//"[106]"
#define DEFAULT_PCM_SLEEP         "[106]"
#define DEFAULT_PCM_WELCOME       "105"
#define  KWSA_SDK_POWER_ON_TONE  DEFAULT_PCM_WELCOME 



enum {
	
  eCMD_wakeup_uni,
  eCMD_wakeup_uni1,
  eCMD_default_open,
  eCMD_default_close,
  eCMD_brightthelight,
  eCMD_dimthelight,
  eCMD_changecolor,
  eCMD_musicmode,
  eCMD_ColorfulMode,
  eCMD_BRAND_DEFAULT,
  eCMD_ACTION_CLOSE,
  eCMD_ACTION_OPEN,
  eCMD_MODE_AUTO,
  eCMD_MODE_COOL,
  eCMD_MODE_CHUSHI,
  eCMD_MODE_TONGF,
  eCMD_MODE_HOT,
  eCMD_ACTION_TEMP_16,
  eCMD_ACTION_TEMP_17,
  eCMD_ACTION_TEMP_18,
  eCMD_ACTION_TEMP_19,
  eCMD_ACTION_TEMP_20,
  eCMD_ACTION_TEMP_21,
  eCMD_ACTION_TEMP_22,
  eCMD_ACTION_TEMP_23,
  eCMD_ACTION_TEMP_24,
  eCMD_ACTION_TEMP_25,
  eCMD_ACTION_TEMP_26,
  eCMD_ACTION_TEMP_27,
  eCMD_ACTION_TEMP_28,
  eCMD_ACTION_TEMP_29,
  eCMD_ACTION_TEMP_30,
  eCMD_WIND_AUTO,
  eCMD_WIND_MIN,
  eCMD_WIND_MAX,
  eCMD_WIND_UD_AUTO,
  eCMD_WIND_UD_STOP,
  eCMD_WIND_LR_AUTO,
  eCMD_WIND_LR_STOP,
  eCMD_TIME_1H,
  eCMD_TIME_2H,
  eCMD_TIME_4H,
  eCMD_TIME_8H,
  eCMD_TIME_CANCEL,
  eCMD_BRAND_MATCH,
  eCMD_BRAND_MATCH_ST,
  eCMD_BRAND_SET,
  eCMD_BRAND_AUX,
  eCMD_BRAND_ZHIGAO,
  eCMD_BRAND_SONGXIA,
  eCMD_BRAND_GREE,
  eCMD_BRAND_HAIXIN,
  eCMD_BRAND_HAIER,
  eCMD_BRAND_KELON,
  eCMD_BRAND_MIDEA,
  eCMD_BRAND_CHANGHONG,
  eCMD_BRAND_RILI,
  eCMD_BRAND_DAJIN,
  eCMD_BRAND_XIAOMI,
  eCMD_BRAND_SANSUNG,
  eCMD_BRAND_XTE,
  eCMD_BRAND_KANGJIA,
  eCMD_BRAND_YUETU,
  eCMD_BRAND_GELANSHI,
  eCMD_BRAND_YANGZI,
  eCMD_BRAND_CHUANGWEI,
  eCMD_BRAND_DONGZHI,
  eCMD_BRAND_SANYANG,
  eCMD_BRAND_YINGHUA,
  eCMD_BRAND_XINKE,
  eCMD_BRAND_FEILIPU,
  eCMD_BRAND_LG,
  eCMD_BRAND_LG1	 ,//75
  eCMD_BRAND_TCL,
  eCMD_BRAND_TCL1,//	77
  eCMD_BRAND_TCL2,//	78
  eCMD_BRAND_TCL3,//	 79
  eCMD_BRAND_TCL4,//80
  eCMD_SET_FAN_PAIR,
  eCMD_FAN_OPEN,
  eCMD_FAN_CLOSE,
  eCMD_FAN_SWING,
  eCMD_FAN_SPEED,
  eCMD_FAN_SPEED_UP,
  eCMD_FAN_SPEED_DM,
  eCMD_FAN_SPEED_MODE,
  eCMD_FAN_TIMER,

  
eCMD_WIND_MID,
 eCMD_WIND_JZ,
eCMD_BRAND_SEARCH,//	 37   搜索空调
eCMD_BRAND_SEARCH_STOP,//    38 停止搜索
eCMD_WIND_UDLR_AUTO,
 eCMD_WIND_UDLR_STOP,
  eCMD_BRAND_HUALING,
  eCMD_BRAND_SANLINGDIANJI,
  eCMD_BRAND_SANLING,
  //eCMD_BRAND_YANGZI,
   eCMD_BRAND_YORK,
    eCMD_BRAND_CHANGLING,
    eCMD_BRAND_LESHENG,
  //  eCMD_BRAND_YUETU,
    eCMD_BRAND_NEITIAN,
    eCMD_BRAND_MAIKEWEIER,
    eCMD_BRAND_HUABAO,

eCMD_setlight,
eCMD_sleep30s,
eCMD_sleep10min,
eCMD_sleep30min,
eCMD_cancelsleepoff,
eCMD_setcolor,
eCMD_yellow,
eCMD_white,
eCMD_green,
eCMD_blue,
eCMD_red,
eCMD_purple,
eCMD_cyan,

};


#define NLU_CONTENT_SIZE eCMD_FAN_TIMER+1
#define NLU_CONTENT_MAP_SIZE NLU_CONTENT_SIZE

#define MAX_LED_CMD_INDEX  eCMD_ColorfulMode

#define  user_wakeup_uni1  eCMD_wakeup_uni1


#define wakeUp_cmd 2
#ifdef wakeUp_cmd
static const u8 wakeUp_cmd_table[wakeUp_cmd]=
{
	eCMD_wakeup_uni,
	eCMD_wakeup_uni1,

};
#endif

/*
开机播报：主人你好，我是你的智能语音助手，请用小虹小虹或小爱小爱唤醒我吧！
唤醒词：小虹小虹/小爱小爱@主人我在

default_open=开灯@好的
default_close=关灯@好的
brightthelight=亮一点@好的
dimthelight=暗一点@好的
changecolor=变颜色@好的
musicmode=音乐模式@好的
ColorfulMode=七彩模式@好的
BRAND_DEFAULT=恢复出厂设置@已恢复出厂设置
ACTION_CLOSE=关闭空调@空调已关闭
ACTION_OPEN=打开空调@空调已打开
MODE_AUTO=自动模式@自动模式
MODE_COOL=制冷模式@制冷模式
MODE_CHUSHI=除湿模式@除湿模式
MODE_TONGF=送风模式@送风模式
MODE_HOT=制热模式@制热模式
ACTION_TEMP_16=十六度@十六度
ACTION_TEMP_17=十七度@十七度
ACTION_TEMP_18=十八度@十八度
ACTION_TEMP_19=十九度@十九度
ACTION_TEMP_20=二十度@二十度
ACTION_TEMP_21=二十一度@二十一度
ACTION_TEMP_22=二十二度@二十二度
ACTION_TEMP_23=二十三度@二十三度
ACTION_TEMP_24=二十四度@二十四度
ACTION_TEMP_25=二十五度@二十五度
ACTION_TEMP_26=二十六度@二十六度
ACTION_TEMP_27=二十七度@二十七度
ACTION_TEMP_28=二十八度@二十八度
ACTION_TEMP_29=二十九度@二十九度
ACTION_TEMP_30=三十度@三十度
WIND_AUTO=自动风速@自动风速
WIND_MIN=最小风速@最小风速
WIND_MAX=最大风速@最大风速
WIND_UD_AUTO=打开上下扫风@已打开上下扫风
WIND_UD_STOP=关闭上下扫风@已停止上下扫风
WIND_LR_AUTO=打开左右扫风@已打开左右扫风
WIND_LR_STOP=关闭左右扫风@已停止左右扫风
TIME_1H=定时一小时@已定时一小时
TIME_2H=定时二小时@已定时二小时
TIME_4H=定时四小时@已定时四小时
TIME_8H=定时八小时@已定时八小时
TIME_CANCEL=取消定时@已取消定时
BRAND_MATCH=匹配空调@请拿起空调遥控器对准我，按下开关键
BRAND_MATCH_ST=退出匹配@已退出匹配
BRAND_SET=设置空调品牌@请对我说出空调品牌,例如格力空调
BRAND_AUX=奥克斯空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_ZHIGAO=志高空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_SONGXIA=松下空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_GREE=格力空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_HAIXIN=海信空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_HAIER=海尔空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_KELON=科龙空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_MIDEA=美的空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_CHANGHONG=长虹空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_RILI=日立空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_DAJIN=大金空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_XIAOMI=小米空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_SANSUNG=三星空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_XTE=小天鹅空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_KANGJIA=康佳空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_YUETU=月兔空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_GELANSHI=格兰仕空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_CHUANGWEI=创维空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_DONGZHI=东芝空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_SANYANG=三洋空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_YINGHUA=樱花空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_XINKE=新科空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_FEILIPU=飞利浦空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_LG=LG空调@空调品牌已确认，如不能使用，请进行匹配空调
BRAND_TCL=TCL空调@空调品牌已确认，如不能使用，请进行匹配空调
SET_FAN_PAIR=匹配风扇@请拿起风扇遥控器对准我，按下遥控器打开键
FAN_OPEN=打开风扇@风扇已打开	
FAN_CLOSE=关闭风扇@风扇已关闭	
FAN_SWING=风扇摇头@风扇摇头	
FAN_SPEED=改变风速@已改变风扇风速	
FAN_SPEED_UP=增加风速@增加风扇风速	
FAN_SPEED_DM=减小风速@减小风扇风速	
FAN_SPEED_MODE=切换风类@切换风扇风类	
FAN_TIMER=风扇定时@风扇定时	



*/
//#define 	USER_EXIT eCMD_exitUni


#define SET_TIME_OUT 30


static const char* g_nlu_content_str_byle[][2] = {
  [eCMD_wakeup_uni] = {"wakeup_uni", "103"},
  [eCMD_wakeup_uni1] = {"wakeup_uni", "103"},
  [eCMD_default_open] = {"default_open", "106"},
  [eCMD_default_close] = {"default_close", "106"},
  [eCMD_brightthelight] = {"brightthelight", "106"},
  [eCMD_dimthelight] = {"dimthelight", "106"},
  [eCMD_changecolor] = {"changecolor", "106"},
  [eCMD_musicmode] = {"musicmode", "106"},
  [eCMD_ColorfulMode] = {"ColorfulMode", "106"},
#ifdef EN_US325
  [eCMD_BRAND_DEFAULT] = {"BRAND_DEFAULT", "106"},
  #else
  
  [eCMD_BRAND_DEFAULT] = {"BRAND_DEFAULT", "107"},
  #endif
  [eCMD_ACTION_CLOSE] = {"ACTION_CLOSE", "108"},
  [eCMD_ACTION_OPEN] = {"ACTION_OPEN", "109"},
  [eCMD_MODE_AUTO] = {"MODE_AUTO", "110"},
  [eCMD_MODE_COOL] = {"MODE_COOL", "111"},
  
#ifdef EN_US325
  [eCMD_MODE_CHUSHI] = {"MODE_CHUSHI", "106"},
  [eCMD_MODE_TONGF] = {"MODE_TONGF", "106"},
  #else
    [eCMD_MODE_CHUSHI] = {"MODE_CHUSHI", "112"},
  [eCMD_MODE_TONGF] = {"MODE_TONGF", "113"},
  #endif
  [eCMD_MODE_HOT] = {"MODE_HOT", "114"},
  [eCMD_ACTION_TEMP_16] = {"ACTION_TEMP_16", "115"},
  [eCMD_ACTION_TEMP_17] = {"ACTION_TEMP_17", "116"},
  [eCMD_ACTION_TEMP_18] = {"ACTION_TEMP_18", "117"},
  [eCMD_ACTION_TEMP_19] = {"ACTION_TEMP_19", "118"},
  [eCMD_ACTION_TEMP_20] = {"ACTION_TEMP_20", "119"},
  [eCMD_ACTION_TEMP_21] = {"ACTION_TEMP_21", "120"},
  [eCMD_ACTION_TEMP_22] = {"ACTION_TEMP_22", "121"},
  [eCMD_ACTION_TEMP_23] = {"ACTION_TEMP_23", "122"},
  [eCMD_ACTION_TEMP_24] = {"ACTION_TEMP_24", "123"},
  [eCMD_ACTION_TEMP_25] = {"ACTION_TEMP_25", "124"},
  [eCMD_ACTION_TEMP_26] = {"ACTION_TEMP_26", "125"},
  [eCMD_ACTION_TEMP_27] = {"ACTION_TEMP_27", "126"},
  [eCMD_ACTION_TEMP_28] = {"ACTION_TEMP_28", "127"},
  [eCMD_ACTION_TEMP_29] = {"ACTION_TEMP_29", "128"},
  [eCMD_ACTION_TEMP_30] = {"ACTION_TEMP_30", "129"},
  #ifdef EN_US325
  [eCMD_WIND_AUTO] = {"WIND_AUTO", "106"},
  [eCMD_WIND_MIN] = {"WIND_MIN", "106"},
  [eCMD_WIND_MAX] = {"WIND_MAX", "106"},
  [eCMD_WIND_UD_AUTO] = {"WIND_UD_AUTO", "106"},
  [eCMD_WIND_UD_STOP] = {"WIND_UD_STOP", "106"},
  [eCMD_WIND_LR_AUTO] = {"WIND_LR_AUTO", "106"},
  [eCMD_WIND_LR_STOP] = {"WIND_LR_STOP", "106"},
  #else
    [eCMD_WIND_AUTO] = {"WIND_AUTO", "130"},
  [eCMD_WIND_MIN] = {"WIND_MIN", "131"},
  [eCMD_WIND_MAX] = {"WIND_MAX", "132"},
  [eCMD_WIND_UD_AUTO] = {"WIND_UD_AUTO", "133"},
  [eCMD_WIND_UD_STOP] = {"WIND_UD_STOP", "134"},
  [eCMD_WIND_LR_AUTO] = {"WIND_LR_AUTO", "135"},
  [eCMD_WIND_LR_STOP] = {"WIND_LR_STOP", "136"},
  #endif
  [eCMD_TIME_1H] = {"TIME_1H", "137"},
  [eCMD_TIME_2H] = {"TIME_2H", "138"},
  [eCMD_TIME_4H] = {"TIME_4H", "139"},
  [eCMD_TIME_8H] = {"TIME_8H", "140"},
  [eCMD_TIME_CANCEL] = {"TIME_CANCEL", "141"},
  [eCMD_BRAND_MATCH] = {"BRAND_MATCH", "143"},
  [eCMD_BRAND_MATCH_ST] = {"BRAND_MATCH_ST", "144"},
  [eCMD_BRAND_SET] = {"BRAND_SET", "142"},
  [eCMD_BRAND_AUX] = {"BRAND_AUX", "145"},
  [eCMD_BRAND_ZHIGAO] = {"BRAND_ZHIGAO", "145"},
  [eCMD_BRAND_SONGXIA] = {"BRAND_SONGXIA", "145"},
  [eCMD_BRAND_GREE] = {"BRAND_GREE", "145"},
  [eCMD_BRAND_HAIXIN] = {"BRAND_HAIXIN", "145"},
  [eCMD_BRAND_HAIER] = {"BRAND_HAIER", "145"},
  [eCMD_BRAND_KELON] = {"BRAND_KELON", "145"},
  [eCMD_BRAND_MIDEA] = {"BRAND_MIDEA", "145"},
  [eCMD_BRAND_CHANGHONG] = {"BRAND_CHANGHONG", "145"},
  [eCMD_BRAND_RILI] = {"BRAND_RILI", "145"},
  [eCMD_BRAND_DAJIN] = {"BRAND_DAJIN", "145"},
  [eCMD_BRAND_XIAOMI] = {"BRAND_XIAOMI", "145"},
  [eCMD_BRAND_SANSUNG] = {"BRAND_SANSUNG", "145"},
  [eCMD_BRAND_XTE] = {"BRAND_XTE", "145"},
  [eCMD_BRAND_KANGJIA] = {"BRAND_KANGJIA", "145"},
  [eCMD_BRAND_YUETU] = {"BRAND_YUET", "145"},
  [eCMD_BRAND_GELANSHI] = {"BRAND_GELANSHI", "145"},
  [eCMD_BRAND_YANGZI] = {"BRAND_YANGZ", "145"},
  [eCMD_BRAND_CHUANGWEI] = {"BRAND_CHUANGWEI", "145"},
  [eCMD_BRAND_DONGZHI] = {"BRAND_DONGZHI", "145"},
  [eCMD_BRAND_SANYANG] = {"BRAND_SANYANG", "145"},
  [eCMD_BRAND_YINGHUA] = {"BRAND_YINGHUA", "145"},
  [eCMD_BRAND_XINKE] = {"BRAND_XINKE", "145"},
  [eCMD_BRAND_FEILIPU] = {"BRAND_FEILIPU", "145"},
  [eCMD_BRAND_LG] = {"BRAND_LG", "145"},
  [eCMD_BRAND_LG1] = {"BRAND_LG1", "145"},
[eCMD_BRAND_TCL] = {"BRAND_TCL", "145"},
[eCMD_BRAND_TCL1] = {"BRAND_TCL1", "145"},
[eCMD_BRAND_TCL2] = {"BRAND_TCL2", "145"},
[eCMD_BRAND_TCL3] = {"BRAND_TCL3", "145"},
[eCMD_BRAND_TCL4] = {"BRAND_TCL4", "145"},
  [eCMD_SET_FAN_PAIR] = {"SET_FAN_PAIR", "146"},

#ifdef EN_US325
  [eCMD_FAN_OPEN] = {"FAN_OPEN", "106"},
  [eCMD_FAN_CLOSE] = {"FAN_CLOSE", "106"},
  [eCMD_FAN_SWING] = {"FAN_SWING", "106"},
    [eCMD_FAN_SPEED] = {"FAN_SPEED", "106"},
  [eCMD_FAN_SPEED_UP] = {"FAN_SPEED_UP", "106"},
  [eCMD_FAN_SPEED_DM] = {"FAN_SPEED_DM", "106"},
  [eCMD_FAN_SPEED_MODE] = {"FAN_SPEED_MODE", "106"},
  [eCMD_FAN_TIMER] = {"FAN_TIMER", "106"},
  #else
    [eCMD_FAN_OPEN] = {"FAN_OPEN", "147"},
  [eCMD_FAN_CLOSE] = {"FAN_CLOSE", "148"},
  [eCMD_FAN_SWING] = {"FAN_SWING", "149"},
    [eCMD_FAN_SPEED] = {"FAN_SPEED", "150"},
  [eCMD_FAN_SPEED_UP] = {"FAN_SPEED_UP", "151"},
  [eCMD_FAN_SPEED_DM] = {"FAN_SPEED_DM", "152"},
  [eCMD_FAN_SPEED_MODE] = {"FAN_SPEED_MODE", "153"},
  
  [eCMD_FAN_TIMER] = {"FAN_TIMER", "154"},
  #endif
};


#define KEY_NULL1 KEY_NULL-1

static const u16 Byle_kws_msg_table[MAX_LED_CMD_INDEX+1]=
	{
	
              KEY_NULL,//    eCMD_wakeup_uni,//0小红 
              KEY_NULL1,//    eCMD_wakeup_uni,//0小红 
              MSG_LED_USB_NIGHT_ON,//default_open=开灯@好的
              MSG_LED_OFF,//default_close=关灯@好的
              MSG_LED_VOICE_BRIGHT_UP,//	brightthelight=亮一点@好的
              MSG_LED_VOICE_BRIGHT_DOWM	,//  dimthelight=暗一点@好的
              MSG_LED_COLOR_DISP_MODE_SEL_NO_WY,// changecolor=变颜色@好的
              MSG_LED_SENOR_MODE,//   musicmode=音乐模式@好的
              MSG_LED_COLOR_FULL_CHANGE,// ColorfulMode=七彩模式@好的

	};

static const u16 music_led_wyrgb_msg_table[MAX_LED_CMD_INDEX+1]=
	{
	
              KEY_NULL,//    eCMD_wakeup_uni,//0小红 
              KEY_NULL1,//    eCMD_wakeup_uni,//0小红 
              MSG_LED_USB_NIGHT_ON,//default_open=开灯@好的
              MSG_LED_OFF,//default_close=关灯@好的
              MSG_LED_VOICE_BRIGHT_UP,//	brightthelight=亮一点@好的
              MSG_LED_VOICE_BRIGHT_DOWM	,//  dimthelight=暗一点@好的
              MSG_LED_COLOR_SEL_WITH_WY,// changecolor=变颜色@好的
              MSG_LED_SENOR_MODE,//   musicmode=音乐模式@好的
              MSG_LED_COLOR_FULL_CHANGE,// ColorfulMode=七彩模式@好的

	};
static const u16 music_led_wrgb_msg_table[MAX_LED_CMD_INDEX+1]=
	{
	
              KEY_NULL,//    eCMD_wakeup_uni,//0小红               
              KEY_NULL1,//    eCMD_wakeup_uni,//0小红 
              MSG_LED_USB_NIGHT_ON,//default_open=开灯@好的
              MSG_LED_OFF,//default_close=关灯@好的
              MSG_LED_VOICE_BRIGHT_UP,//	brightthelight=亮一点@好的
              MSG_LED_VOICE_BRIGHT_DOWM	,//  dimthelight=暗一点@好的
              MSG_LED_COLOR_SEL_WITH_W,// changecolor=变颜色@好的
              MSG_LED_SENOR_MODE,//   musicmode=音乐模式@好的
              MSG_LED_COLOR_FULL_CHANGE,// ColorfulMode=七彩模式@好的

	};

static const u16 music_led_wy_msg_table[MAX_LED_CMD_INDEX+1]=
	{
	
              KEY_NULL,//    eCMD_wakeup_uni,//0小红 
              KEY_NULL1,//    eCMD_wakeup_uni,//0小红 
              MSG_LED_USB_NIGHT_ON,//default_open=开灯@好的
              MSG_LED_OFF,//default_close=关灯@好的
              MSG_LED_VOICE_BRIGHT_UP,//	brightthelight=亮一点@好的
              MSG_LED_VOICE_BRIGHT_DOWM	,//  dimthelight=暗一点@好的
              MSG_LED_VOICE_COLOR_TEMP,// changecolor=变颜色@好的
              KEY_NULL,//   musicmode=音乐模式@好的
              KEY_NULL,// ColorfulMode=七彩模式@好的

	};

static const u16 music_led_w_msg_table[MAX_LED_CMD_INDEX+1]=
	{
	
              KEY_NULL,//    eCMD_wakeup_uni,//0小红               
              KEY_NULL1,//    eCMD_wakeup_uni,//0小红 
              MSG_LED_USB_NIGHT_ON,//default_open=开灯@好的
              MSG_LED_OFF,//default_close=关灯@好的
              MSG_LED_VOICE_BRIGHT_UP,//	brightthelight=亮一点@好的
              MSG_LED_VOICE_BRIGHT_DOWM	,//  dimthelight=暗一点@好的
              KEY_NULL,// changecolor=变颜色@好的
              KEY_NULL,//   musicmode=音乐模式@好的
              KEY_NULL,// ColorfulMode=七彩模式@好的

	};


static const u16 spi_rgb_msg_table[MAX_LED_CMD_INDEX+1]=
		{
	
              KEY_NULL,//    eCMD_wakeup_uni,//0小红               
              KEY_NULL1,//    eCMD_wakeup_uni,//0小红 
              MSG_LED_USB_NIGHT_ON,//default_open=开灯@好的
              MSG_LED_OFF,//default_close=关灯@好的
              MSG_LED_VOICE_BRIGHT_UP,//	brightthelight=亮一点@好的
              MSG_LED_VOICE_BRIGHT_DOWM	,//  dimthelight=暗一点@好的
              MSG_SPILEDS_USERMODE_LOOP,// changecolor=变颜色@好的
              MSG_SPILEDS_COLOR_RHYTHM,//   musicmode=音乐模式@好的
              MSG_SPILEDS_RAINBALL_DOUBLE,// ColorfulMode=七彩模式@好的

	};

typedef struct tone_map_s {
	uint16_t idx;
	uint16_t name;
} tone_map_t;



/*

101.pcm    已是最大音量
102.pcm    已是最小音量
103.pcm    主人，我在
104.pcm    有需要再叫我
106.pcm    好的
107.pcm    已恢复出厂设置
108.pcm    空调已关闭
109.pcm    空调已打开
110.pcm    自动模式
111.pcm    制冷模式
112.pcm    除湿模式
113.pcm    送风模式
114.pcm    制热模式
115.pcm    十六度
116.pcm    十七度
117.pcm    十八度
118.pcm    十九度
119.pcm    二十度
120.pcm    二十一度
121.pcm    二十二度
122.pcm    二十三度
123.pcm    二十四度
124.pcm    二十五度
125.pcm    二十六度
126.pcm    二十七度
127.pcm    二十八度
128.pcm    二十九度
129.pcm    三十度
130.pcm    自动风速
131.pcm    最小风速
132.pcm    最大风速
133.pcm    已打开上下扫风
134.pcm    已停止上下扫风
135.pcm    已打开左右扫风
136.pcm    已停止左右扫风
137.pcm    已定时一小时
138.pcm    已定时二小时
139.pcm    已定时四小时
140.pcm    已定时八小时
141.pcm    已取消定时
142.pcm    请对我说出空调品牌,例如格力空调
143.pcm    请拿起空调遥控器对准我，按下开关键
144.pcm    已退出匹配
145.pcm    空调品牌已确认，如果还不能使用，请进行匹配空调
146.pcm    请拿起风扇遥控器对准我，按下遥控器打开键
147.pcm    风扇已打开
148.pcm    风扇已关闭
149.pcm    风扇摇头
150.pcm    已改变风扇风速
151.pcm    增加风扇风速
152.pcm    减小风扇风速
153.pcm    切换风扇风类
154.pcm    风扇定时

155.pcm	 请按关机键
156.pcm	 请按摇头键
157.pcm	 请按切换风速键
158.pcm	 请按风速加键
159.pcm	 请按风速减键
160.pcm	 请按风类模式键
161.pcm	 请按定时键
162.pcm	 请再说一次空调品牌
163.pcm	 匹配成功
power_on.pcm	主人你好，我是你的智能语音助手，请用小虹小虹或小爱小爱唤醒我


*/

enum {

    BYLE_KWS_IDEX_TONE_NUM_103,
    BYLE_KWS_IDEX_TONE_NUM_104,//10
    BYLE_KWS_IDEX_TONE_NUM_105,
    BYLE_KWS_IDEX_TONE_NUM_106,
    BYLE_KWS_IDEX_TONE_NUM_107,
    BYLE_KWS_IDEX_TONE_NUM_108,
    BYLE_KWS_IDEX_TONE_NUM_109,
   BYLE_KWS_IDEX_TONE_NUM_110,
   BYLE_KWS_IDEX_TONE_NUM_111,
   BYLE_KWS_IDEX_TONE_NUM_112,
   BYLE_KWS_IDEX_TONE_NUM_113,
   BYLE_KWS_IDEX_TONE_NUM_114,//20
   BYLE_KWS_IDEX_TONE_NUM_115,
   BYLE_KWS_IDEX_TONE_NUM_116,
   BYLE_KWS_IDEX_TONE_NUM_117,
   BYLE_KWS_IDEX_TONE_NUM_118,
   BYLE_KWS_IDEX_TONE_NUM_119,
   BYLE_KWS_IDEX_TONE_NUM_120,
   BYLE_KWS_IDEX_TONE_NUM_121,
   BYLE_KWS_IDEX_TONE_NUM_122,
   BYLE_KWS_IDEX_TONE_NUM_123,
   BYLE_KWS_IDEX_TONE_NUM_124,
   BYLE_KWS_IDEX_TONE_NUM_125,//30
   BYLE_KWS_IDEX_TONE_NUM_126,
   BYLE_KWS_IDEX_TONE_NUM_127,
   BYLE_KWS_IDEX_TONE_NUM_128,
   BYLE_KWS_IDEX_TONE_NUM_129,
   BYLE_KWS_IDEX_TONE_NUM_130,
   BYLE_KWS_IDEX_TONE_NUM_131,
   BYLE_KWS_IDEX_TONE_NUM_132,
   BYLE_KWS_IDEX_TONE_NUM_133,
   BYLE_KWS_IDEX_TONE_NUM_134,//40
   BYLE_KWS_IDEX_TONE_NUM_135,
   BYLE_KWS_IDEX_TONE_NUM_136,
   BYLE_KWS_IDEX_TONE_NUM_137,
   BYLE_KWS_IDEX_TONE_NUM_138,
  BYLE_KWS_IDEX_TONE_NUM_139,
  BYLE_KWS_IDEX_TONE_NUM_140,
BYLE_KWS_IDEX_TONE_NUM_141,
BYLE_KWS_IDEX_TONE_NUM_142,
 BYLE_KWS_IDEX_TONE_NUM_143,
BYLE_KWS_IDEX_TONE_NUM_144,
BYLE_KWS_IDEX_TONE_NUM_145,
BYLE_KWS_IDEX_TONE_NUM_146,
BYLE_KWS_IDEX_TONE_NUM_147,
BYLE_KWS_IDEX_TONE_NUM_148,
BYLE_KWS_IDEX_TONE_NUM_149,
BYLE_KWS_IDEX_TONE_NUM_150,
BYLE_KWS_IDEX_TONE_NUM_151,
BYLE_KWS_IDEX_TONE_NUM_152,
BYLE_KWS_IDEX_TONE_NUM_153,
BYLE_KWS_IDEX_TONE_NUM_154,//40
BYLE_KWS_IDEX_TONE_NUM_155,
BYLE_KWS_IDEX_TONE_NUM_156,
BYLE_KWS_IDEX_TONE_NUM_157,
BYLE_KWS_IDEX_TONE_NUM_158,
BYLE_KWS_IDEX_TONE_NUM_159,
BYLE_KWS_IDEX_TONE_NUM_160,
BYLE_KWS_IDEX_TONE_NUM_161,
BYLE_KWS_IDEX_TONE_NUM_162,
		BYLE_KWS_IDEX_TONE_NUM_163,
		BYLE_KWS_IDEX_TONE_NUM_164,
		
	BYLE_KWS_IDEX_TONE_NUM_165,
    BYLE_KWS_IDEX_TONE_NONE ,
};


#ifdef AC_TONE
#define AC_TONE_PAIROK BYLE_KWS_IDEX_TONE_NUM_163
#define AC_TONE_PAIRERR BYLE_KWS_IDEX_TONE_NUM_164
#define AC_TONE_ENTER_BRAND BYLE_KWS_IDEX_TONE_NUM_162
#define AC_TONE_BRAND_OK BYLE_KWS_IDEX_TONE_NUM_145
#define AC_TONE_FAN_IR_KEY  BYLE_KWS_IDEX_TONE_NUM_155

#define AC_TONE_SET_FAN_PAIR  BYLE_KWS_IDEX_TONE_NUM_146

#define AC_TONE_RESET_DEFAULT BYLE_KWS_IDEX_TONE_NUM_107
#define AC_TONE_SET_PAIR  BYLE_KWS_IDEX_TONE_NUM_143

#endif
//#define  POWER_ON_TONE   163

static const char *const Byle_kws_tone_index[] = {

    [BYLE_KWS_IDEX_TONE_NUM_103] = SDFILE_RES_ROOT_PATH"tone/103.*",
    [BYLE_KWS_IDEX_TONE_NUM_104] = SDFILE_RES_ROOT_PATH"tone/104.*",//10
    [BYLE_KWS_IDEX_TONE_NUM_105] = SDFILE_RES_ROOT_PATH"tone/105.*",
    [BYLE_KWS_IDEX_TONE_NUM_106] = SDFILE_RES_ROOT_PATH"tone/106.*",
    [BYLE_KWS_IDEX_TONE_NUM_107] = SDFILE_RES_ROOT_PATH"tone/107.*",
    [BYLE_KWS_IDEX_TONE_NUM_108] = SDFILE_RES_ROOT_PATH"tone/108.*",
    [BYLE_KWS_IDEX_TONE_NUM_109] = SDFILE_RES_ROOT_PATH"tone/109.*",
    [BYLE_KWS_IDEX_TONE_NUM_110] = SDFILE_RES_ROOT_PATH"tone/110.*",
    [BYLE_KWS_IDEX_TONE_NUM_111] = SDFILE_RES_ROOT_PATH"tone/111.*",
    [BYLE_KWS_IDEX_TONE_NUM_112] = SDFILE_RES_ROOT_PATH"tone/112.*",
    [BYLE_KWS_IDEX_TONE_NUM_113] = SDFILE_RES_ROOT_PATH"tone/113.*",//20
    [BYLE_KWS_IDEX_TONE_NUM_114] = SDFILE_RES_ROOT_PATH"tone/114.*",
    [BYLE_KWS_IDEX_TONE_NUM_115] = SDFILE_RES_ROOT_PATH"tone/115.*",
    [BYLE_KWS_IDEX_TONE_NUM_116] = SDFILE_RES_ROOT_PATH"tone/116.*",
    [BYLE_KWS_IDEX_TONE_NUM_117] = SDFILE_RES_ROOT_PATH"tone/117.*",
    [BYLE_KWS_IDEX_TONE_NUM_118] = SDFILE_RES_ROOT_PATH"tone/118.*",
    [BYLE_KWS_IDEX_TONE_NUM_119] = SDFILE_RES_ROOT_PATH"tone/119.*",
    [BYLE_KWS_IDEX_TONE_NUM_120] = SDFILE_RES_ROOT_PATH"tone/120.*",
    [BYLE_KWS_IDEX_TONE_NUM_121] = SDFILE_RES_ROOT_PATH"tone/121.*",
    [BYLE_KWS_IDEX_TONE_NUM_122] = SDFILE_RES_ROOT_PATH"tone/122.*",
    [BYLE_KWS_IDEX_TONE_NUM_123] = SDFILE_RES_ROOT_PATH"tone/123.*",//30
    [BYLE_KWS_IDEX_TONE_NUM_124] = SDFILE_RES_ROOT_PATH"tone/124.*",
    [BYLE_KWS_IDEX_TONE_NUM_125] = SDFILE_RES_ROOT_PATH"tone/125.*",
    [BYLE_KWS_IDEX_TONE_NUM_126] = SDFILE_RES_ROOT_PATH"tone/126.*",
    [BYLE_KWS_IDEX_TONE_NUM_127] = SDFILE_RES_ROOT_PATH"tone/127.*",
    [BYLE_KWS_IDEX_TONE_NUM_128] = SDFILE_RES_ROOT_PATH"tone/128.*",
    [BYLE_KWS_IDEX_TONE_NUM_129] = SDFILE_RES_ROOT_PATH"tone/129.*",
    [BYLE_KWS_IDEX_TONE_NUM_130] = SDFILE_RES_ROOT_PATH"tone/130.*",
    [BYLE_KWS_IDEX_TONE_NUM_131] = SDFILE_RES_ROOT_PATH"tone/131.*",
    [BYLE_KWS_IDEX_TONE_NUM_132] = SDFILE_RES_ROOT_PATH"tone/132.*",
    [BYLE_KWS_IDEX_TONE_NUM_133] = SDFILE_RES_ROOT_PATH"tone/133.*",
    [BYLE_KWS_IDEX_TONE_NUM_134] = SDFILE_RES_ROOT_PATH"tone/134.*",//40	  
    [BYLE_KWS_IDEX_TONE_NUM_135] = SDFILE_RES_ROOT_PATH"tone/135.*",
    [BYLE_KWS_IDEX_TONE_NUM_136] = SDFILE_RES_ROOT_PATH"tone/136.*",
    [BYLE_KWS_IDEX_TONE_NUM_137] = SDFILE_RES_ROOT_PATH"tone/137.*",
    [BYLE_KWS_IDEX_TONE_NUM_138] = SDFILE_RES_ROOT_PATH"tone/138.*",
     [BYLE_KWS_IDEX_TONE_NUM_139] = SDFILE_RES_ROOT_PATH"tone/139.*",
    [BYLE_KWS_IDEX_TONE_NUM_140] = SDFILE_RES_ROOT_PATH"tone/140.*",
    [BYLE_KWS_IDEX_TONE_NUM_141] = SDFILE_RES_ROOT_PATH"tone/141.*",
    [BYLE_KWS_IDEX_TONE_NUM_142] = SDFILE_RES_ROOT_PATH"tone/142.*",
   [BYLE_KWS_IDEX_TONE_NUM_143] = SDFILE_RES_ROOT_PATH"tone/143.*",
   [BYLE_KWS_IDEX_TONE_NUM_144] = SDFILE_RES_ROOT_PATH"tone/144.*",
   [BYLE_KWS_IDEX_TONE_NUM_145] = SDFILE_RES_ROOT_PATH"tone/145.*",
   [BYLE_KWS_IDEX_TONE_NUM_146] = SDFILE_RES_ROOT_PATH"tone/146.*",
   [BYLE_KWS_IDEX_TONE_NUM_147] = SDFILE_RES_ROOT_PATH"tone/147.*",
   [BYLE_KWS_IDEX_TONE_NUM_148] = SDFILE_RES_ROOT_PATH"tone/148.*",
   [BYLE_KWS_IDEX_TONE_NUM_149] = SDFILE_RES_ROOT_PATH"tone/149.*",
   [BYLE_KWS_IDEX_TONE_NUM_150] = SDFILE_RES_ROOT_PATH"tone/150.*",
   [BYLE_KWS_IDEX_TONE_NUM_151] = SDFILE_RES_ROOT_PATH"tone/151.*",
   [BYLE_KWS_IDEX_TONE_NUM_152] = SDFILE_RES_ROOT_PATH"tone/152.*",
   [BYLE_KWS_IDEX_TONE_NUM_153] = SDFILE_RES_ROOT_PATH"tone/153.*",
		[BYLE_KWS_IDEX_TONE_NUM_154] = SDFILE_RES_ROOT_PATH"tone/154.*",
		[BYLE_KWS_IDEX_TONE_NUM_155] = SDFILE_RES_ROOT_PATH"tone/155.*",
		[BYLE_KWS_IDEX_TONE_NUM_156] = SDFILE_RES_ROOT_PATH"tone/156.*",
		[BYLE_KWS_IDEX_TONE_NUM_157] = SDFILE_RES_ROOT_PATH"tone/157.*",
		[BYLE_KWS_IDEX_TONE_NUM_158] = SDFILE_RES_ROOT_PATH"tone/158.*",
		
		[BYLE_KWS_IDEX_TONE_NUM_159] = SDFILE_RES_ROOT_PATH"tone/159.*",
		[BYLE_KWS_IDEX_TONE_NUM_160] = SDFILE_RES_ROOT_PATH"tone/160.*",
		[BYLE_KWS_IDEX_TONE_NUM_161] = SDFILE_RES_ROOT_PATH"tone/161.*",
		[BYLE_KWS_IDEX_TONE_NUM_162] = SDFILE_RES_ROOT_PATH"tone/162.*",
		[BYLE_KWS_IDEX_TONE_NUM_163] = SDFILE_RES_ROOT_PATH"tone/163.*",
		[BYLE_KWS_IDEX_TONE_NUM_164] = SDFILE_RES_ROOT_PATH"tone/164.*",
		[BYLE_KWS_IDEX_TONE_NUM_165] = SDFILE_RES_ROOT_PATH"tone/165.*",

};

static const tone_map_t tone_mapping[] = {

     {BYLE_KWS_IDEX_TONE_NUM_103, 103},
     {BYLE_KWS_IDEX_TONE_NUM_104, 104},
     {BYLE_KWS_IDEX_TONE_NUM_105, 105},
     {BYLE_KWS_IDEX_TONE_NUM_106, 106},
     {BYLE_KWS_IDEX_TONE_NUM_107, 107},
     {BYLE_KWS_IDEX_TONE_NUM_108, 108},
     {BYLE_KWS_IDEX_TONE_NUM_109, 109},
    {BYLE_KWS_IDEX_TONE_NUM_110, 110},
    {BYLE_KWS_IDEX_TONE_NUM_111, 111},
    {BYLE_KWS_IDEX_TONE_NUM_112, 112},
    {BYLE_KWS_IDEX_TONE_NUM_113, 113},
    {BYLE_KWS_IDEX_TONE_NUM_114, 114},
    {BYLE_KWS_IDEX_TONE_NUM_115, 115},
    {BYLE_KWS_IDEX_TONE_NUM_116, 116},
    {BYLE_KWS_IDEX_TONE_NUM_117, 117},
    {BYLE_KWS_IDEX_TONE_NUM_118, 118},
    {BYLE_KWS_IDEX_TONE_NUM_119, 119},
    {BYLE_KWS_IDEX_TONE_NUM_120, 120},
    {BYLE_KWS_IDEX_TONE_NUM_121, 121},
    {BYLE_KWS_IDEX_TONE_NUM_122, 122},
    {BYLE_KWS_IDEX_TONE_NUM_123, 123},
    {BYLE_KWS_IDEX_TONE_NUM_124, 124},
    {BYLE_KWS_IDEX_TONE_NUM_125, 125},
    {BYLE_KWS_IDEX_TONE_NUM_126, 126},
    {BYLE_KWS_IDEX_TONE_NUM_127, 127},
    {BYLE_KWS_IDEX_TONE_NUM_128, 128},
    {BYLE_KWS_IDEX_TONE_NUM_129, 129},
    {BYLE_KWS_IDEX_TONE_NUM_130, 130},
    {BYLE_KWS_IDEX_TONE_NUM_131, 131},
    {BYLE_KWS_IDEX_TONE_NUM_132, 132},
    {BYLE_KWS_IDEX_TONE_NUM_133, 133},
    {BYLE_KWS_IDEX_TONE_NUM_134, 134},
    {BYLE_KWS_IDEX_TONE_NUM_135, 135},
    {BYLE_KWS_IDEX_TONE_NUM_136, 136},
    {BYLE_KWS_IDEX_TONE_NUM_137, 137},
    {BYLE_KWS_IDEX_TONE_NUM_138, 138},
    {BYLE_KWS_IDEX_TONE_NUM_139, 139},
    {BYLE_KWS_IDEX_TONE_NUM_140, 140},
    {BYLE_KWS_IDEX_TONE_NUM_141, 141},
    {BYLE_KWS_IDEX_TONE_NUM_142, 142},
    {BYLE_KWS_IDEX_TONE_NUM_143, 143},
    {BYLE_KWS_IDEX_TONE_NUM_144, 144},
     {BYLE_KWS_IDEX_TONE_NUM_145, 145},
    {BYLE_KWS_IDEX_TONE_NUM_146, 146},
    {BYLE_KWS_IDEX_TONE_NUM_147, 147},
    {BYLE_KWS_IDEX_TONE_NUM_148, 148},
    {BYLE_KWS_IDEX_TONE_NUM_149, 149},
    {BYLE_KWS_IDEX_TONE_NUM_150, 150},
    {BYLE_KWS_IDEX_TONE_NUM_151, 151},
    {BYLE_KWS_IDEX_TONE_NUM_152, 152},
    {BYLE_KWS_IDEX_TONE_NUM_153, 153},
    {BYLE_KWS_IDEX_TONE_NUM_154, 154},
    {BYLE_KWS_IDEX_TONE_NUM_155, 155},
    {BYLE_KWS_IDEX_TONE_NUM_156, 156},
    {BYLE_KWS_IDEX_TONE_NUM_157, 157},
    {BYLE_KWS_IDEX_TONE_NUM_158, 158},
    
     {BYLE_KWS_IDEX_TONE_NUM_159, 159},
     {BYLE_KWS_IDEX_TONE_NUM_160, 160},
     {BYLE_KWS_IDEX_TONE_NUM_161, 161},
     {BYLE_KWS_IDEX_TONE_NUM_162, 162},

     {BYLE_KWS_IDEX_TONE_NUM_163, 163},
     {BYLE_KWS_IDEX_TONE_NUM_164, 164},
    {BYLE_KWS_IDEX_TONE_NUM_165, 165},

};


static const u8 tone_cmd_table[]=
{
0x01,// 103: 主人，您好


};



#endif

