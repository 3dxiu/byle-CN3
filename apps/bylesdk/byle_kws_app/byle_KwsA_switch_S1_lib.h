#ifndef __LIBKWS_BYLE_H__
#define __LIBKWS_BYLE_H__

#define kwsappKey "zeep3urmdiekw3trwgnqkhux2ajldo4vncjezjaq"

#define kwsappSecret "c77ddf8004114affbb060204768eca4c"

#define kwsversion "1.0.0"

#define kwsappType "hb_b_sdk_500k-offline-ssnr"

#define Kws_Lib_language  "cn"

#define Kws_Lib_size   SIZE_M

#define BYLE_ASR_TONE_VOL           50//0--100%
#define BYLE_ASR_TIMEOUT           15    //ASR timeout Xs

#define MIC_ARRY_TYPE_LINER   0
#define MIC_ARRY_TYPE_CIRCLE  1
#define ACOUSTIC_MODEL_FIELD_NEAR 0
#define ACOUSTIC_MODEL_FIELD_FAR  1

#define KWS_WAKEUP_SCORE_THRED    (-1.2)
#define KWS_SLEEP_SCORE_THRED    (0.15)
#define KWS_CMD_SCORE_THRED       (-0.23)
#define KWS_HASHTABLE_SIZE        (0)

/*---MIC config---*/
#define ACOUSTIC_MODEL_FIELD  ACOUSTIC_MODEL_FIELD_FAR
#define BYLE_MIC_ARRY_NUM          1

#define LOCAL_TONE_MAX_VOLUME      "101"
#define LOCAL_TONE_MIN_VOLUME      "102"
#define DEFAULT_PCM_WAKEUP        "103"
#define DEFAULT_PCM_ASR_TIMEOUT   "104"
#define DEFAULT_PCM_WELCOME       "105"
//#define  KWSA_SDK_POWER_ON_TONE  DEFAULT_PCM_WELCOME 


#define Kws_Lib_Type         KwsA_FAN_LIGHT_D1_LIB
enum {
  eCMD_wakeup_uni,
  eCMD_setlight,
  eCMD_sleep10s,
  eCMD_sleep30s,
  eCMD_sleep1min,
  eCMD_sleep5min,
  eCMD_sleep10min,
  eCMD_cancelsleep,
  eCMD_defaultulton,
  eCMD_defaultultoff,
  eCMD_default_name,
  eCMD_default_open,
  eCMD_default_close,
  eCMD_defaultchangecolor,
  eCMD_mode1_name,
  eCMD_mode1_open,
  eCMD_mode1_close,
  eCMD_mode1_changecolor,
  eCMD_mode2_name,
  eCMD_mode2_open,
  eCMD_mode2_close,
  eCMD_mode2_changecolor,
  eCMD_mode3_name,
  eCMD_mode3_open,
  eCMD_mode3_close,
  eCMD_mode3_changecolor,
  eCMD_mode4_name,
  eCMD_mode4_open,
  eCMD_mode4_close,
  eCMD_mode4_changecolor,
  eCMD_mode5_name,
  eCMD_mode5_open,
  eCMD_mode5_close,
  eCMD_mode5_changecolor,
  eCMD_mode6_name,
  eCMD_mode6_open,
  eCMD_mode6_close,
  eCMD_mode6_changecolor,
  eCMD_mode7_name,
  eCMD_mode7_open,
  eCMD_mode7_close,
  eCMD_mode7_changecolor,
  eCMD_cmd_no1,
  eCMD_cmd_no2,
  eCMD_cmd_no3,
  eCMD_cmd_no4,
};


#define NLU_CONTENT_SIZE 46
#define NLU_CONTENT_MAP_SIZE 54

//#define  RE_DEFINE_MAPPING 3081464298U
//#define  RE_DEFINE_MAPPING_index  eCMD_brightthelight

#define eCMD_max_cmd  eCMD_mode7_changecolor
/*
唤醒词：智能灯
setlight=设置灯光
sleep10s=十秒后关灯
sleep30s=三十秒后关灯
sleep1min=一分钟后关灯
sleep5min=五分钟后关灯
sleep10min=十分钟后关灯
cancelsleep=取消定时
defaultulton=上电开灯
defaultultoff=上电关灯
default_name=恢复出厂设置
default_open=开灯|打开灯
default_close=关灯|关闭灯
defaultchangecolor=变颜色
mode1_name=设置为客厅灯
mode1_open=客厅灯打开
mode1_close=客厅灯关闭
mode1_changecolor=客厅灯变颜色
mode2_name=设置为卧室灯
mode2_open=卧室灯打开
mode2_close=卧室灯关闭
mode2_changecolor=卧室灯变颜色
mode3_name=设置为餐厅灯
mode3_open=餐厅灯打开
mode3_close=餐厅灯关闭
mode3_changecolor=餐厅灯变颜色
mode4_name=设置为厨房灯
mode4_open=厨房灯打开
mode4_close=厨房灯关闭
mode4_changecolor=厨房灯变颜色
mode5_name=设置为厕所灯
mode5_open=厕所灯打开
mode5_close=厕所灯关闭
mode5_changecolor=厕所灯变颜色
mode6_name=设置为走廊灯
mode6_open=走廊灯打开
mode6_close=走廊灯关闭
mode6_changecolor=走廊灯变颜色
mode7_name=设置为床头灯
mode7_open=床头灯打开
mode7_close=床头灯关闭
mode7_changecolor=床头灯变颜色
cmd_no1=开
cmd_no2=关
cmd_no3=灯
cmd_no4=打开|闭灯|关闭|颜色|变颜|变色|打灯



?*/

#define SET_TIME_OUT   30 //s
#define SWITCH_GRID_NUM  4

#if BYLE_APP_ENABLE

#if defined(KWS_CMD_MODE)&&(KWS_CMD_MODE==ENGINE_KWS_MODE_CMD)
static const char*  wakeup_cmd_name[]=
{
{"你可以说："},
};
#else

static const char*  wakeup_cmd_name[]=
{
{"唤醒词：智能灯"},
};



#endif
#define DEFAULT_CMD_NUM   12

static const char*  default_cmd_name[DEFAULT_CMD_NUM]=
{
{"以下指令，需要说“设置灯光”，再说指令词:"},
{"十秒后关灯"},
{"三十秒后关灯"},
{"一分钟后关灯"},
{"五分钟后关灯"},
{"十分钟后关灯"},
{"取消定时"},
{"上电开灯"},
{"上电关灯"},
{"设置为客厅灯"},
{"设置为卧室灯"},
{"     ......      "},


};
#define SWITCH_NUM   9

static const char*  set_swich_name[]=
{
{"恢复出厂设置"},
{"开灯|打开灯"},
{"关灯|关闭灯"}, 
{"变颜色"},
{"设置为客厅灯"},
{"客厅灯打开"},
{"客厅灯关闭"},
{"客厅灯变颜色"},
{"设置为卧室灯"},
{"卧室灯打开"},
{"卧室灯关闭"},
{"卧室灯变颜色"},
{"设置为餐厅灯"},
{"餐厅灯打开"},
{"餐厅灯关闭"},
{"餐厅灯变颜色"},
{"设置为厨房灯"},
{"厨房灯打开"},
{"厨房灯关闭"},
{"厨房灯变颜色"},
{"设置为厕所灯"},
{"厕所灯打开"},
{"厕所灯关闭"},
{"厕所灯变颜色"},
{"设置为走廊灯"},
{"走廊灯打开"},
{"走廊灯关闭"},
{"走廊灯变颜色"},
{"设置为床头灯"},
{"床头灯打开"},
{"床头灯关闭"},
{"床头灯变颜色"},


};


static const char*  disaply_swich_name[]=
{
	{"智能灯"},
	{"开灯|打开灯"},
	{"关灯|关闭灯"}, 
	{"变颜色"},
	{"客厅灯"},
	{"客厅灯打开"},
	{"客厅灯关闭"},
	{"客厅灯变颜色"},
	{"卧室灯"},
	{"卧室灯打开"},
	{"卧室灯关闭"},
	{"卧室灯变颜色"},
	{"餐厅灯"},
	{"餐厅灯打开"},
	{"餐厅灯关闭"},
	{"餐厅灯变颜色"},
	{"厨房灯"},
	{"厨房灯打开"},
	{"厨房灯关闭"},
	{"厨房灯变颜色"},
	{"厕所灯"},
	{"厕所灯打开"},
	{"厕所灯关闭"},
	{"厕所灯变颜色"},
	{"走廊灯"},
	{"走廊灯打开"},
	{"走廊灯关闭"},
	{"走廊灯变颜色"},
	{"床头灯"},
	{"床头灯打开"},
	{"床头灯关闭"},
	{"床头灯变颜色"},
};
#endif
static const char* g_nlu_content_str_byle[][2] = {
  [eCMD_wakeup_uni] = {"wakeup_uni", "[103]"},
  [eCMD_setlight] = {"setlight", "[]"},
  [eCMD_sleep10s] = {"sleep10s", "[]"},
  [eCMD_sleep30s] = {"sleep30s", "[]"},
  [eCMD_sleep1min] = {"sleep1min", "[]"},
  [eCMD_sleep5min] = {"sleep5min", "[]"},
  [eCMD_sleep10min] = {"sleep10min", "[]"},
  [eCMD_cancelsleep] = {"cancelsleep", "[]"},
  [eCMD_defaultulton] = {"defaultulton", "[]"},
  [eCMD_defaultultoff] = {"defaultultoff", "[]"},
  [eCMD_default_name] = {"default_name", "[]"},
  [eCMD_default_open] = {"default_open", "[]"},
  [eCMD_default_close] = {"default_close", "[]"},
  [eCMD_defaultchangecolor] = {"defaultchangecolor", "[]"},
  [eCMD_mode1_name] = {"mode1_name", "[]"},
  [eCMD_mode1_open] = {"mode1_open", "[]"},
  [eCMD_mode1_close] = {"mode1_close", "[]"},
  [eCMD_mode1_changecolor] = {"mode1_changecolor", "[]"},
  [eCMD_mode2_name] = {"mode2_name", "[]"},
  [eCMD_mode2_open] = {"mode2_open", "[]"},
  [eCMD_mode2_close] = {"mode2_close", "[]"},
  [eCMD_mode2_changecolor] = {"mode2_changecolor", "[]"},
  [eCMD_mode3_name] = {"mode3_name", "[]"},
  [eCMD_mode3_open] = {"mode3_open", "[]"},
  [eCMD_mode3_close] = {"mode3_close", "[]"},
  [eCMD_mode3_changecolor] = {"mode3_changecolor", "[]"},
  [eCMD_mode4_name] = {"mode4_name", "[]"},
  [eCMD_mode4_open] = {"mode4_open", "[]"},
  [eCMD_mode4_close] = {"mode4_close", "[]"},
  [eCMD_mode4_changecolor] = {"mode4_changecolor", "[]"},
  [eCMD_mode5_name] = {"mode5_name", "[]"},
  [eCMD_mode5_open] = {"mode5_open", "[]"},
  [eCMD_mode5_close] = {"mode5_close", "[]"},
  [eCMD_mode5_changecolor] = {"mode5_changecolor", "[]"},
  [eCMD_mode6_name] = {"mode6_name", "[]"},
  [eCMD_mode6_open] = {"mode6_open", "[]"},
  [eCMD_mode6_close] = {"mode6_close", "[]"},
  [eCMD_mode6_changecolor] = {"mode6_changecolor", "[]"},
  [eCMD_mode7_name] = {"mode7_name", "[]"},
  [eCMD_mode7_open] = {"mode7_open", "[]"},
  [eCMD_mode7_close] = {"mode7_close", "[]"},
  [eCMD_mode7_changecolor] = {"mode7_changecolor", "[]"},
  [eCMD_cmd_no1] = {"cmd_no", "[]"},
  [eCMD_cmd_no2] = {"cmd_no", "[]"},
  [eCMD_cmd_no3] = {"cmd_no", "[]"},
  [eCMD_cmd_no4] = {"cmd_no", "[]"},
};

static const byle_nlu_content_mapping_t g_nlu_content_mapping[] = {
  {1305103898U/*智能灯*/, eCMD_wakeup_uni, NULL},
  {2080910260U/*设置灯光*/, eCMD_setlight, NULL},
  {1389751692U/*十秒后关灯*/, eCMD_sleep10s, NULL},
  {367697463U/*三十秒后关灯*/, eCMD_sleep30s, NULL},
  {2808045894U/*一分钟后关灯*/, eCMD_sleep1min, NULL},
  {3893916340U/*五分钟后关灯*/, eCMD_sleep5min, NULL},
  {3237664537U/*十分钟后关灯*/, eCMD_sleep10min, NULL},
  {3946143584U/*取消定时*/, eCMD_cancelsleep, NULL},
  {1581345214U/*上电开灯*/, eCMD_defaultulton, NULL},
  {1532070900U/*上电关灯*/, eCMD_defaultultoff, NULL},
  {121111656U/*恢复出厂设置*/, eCMD_default_name, NULL},
  {2438769644U/*开灯*/, eCMD_default_open, NULL},
  {3196940412U/*打开灯*/, eCMD_default_open, NULL},
  {2389495330U/*关灯*/, eCMD_default_close, NULL},
  {745154473U/*关闭灯*/, eCMD_default_close, NULL},
  {2810246524U/*变颜色*/, eCMD_defaultchangecolor, NULL},
  {4118125068U/*设置为客厅灯*/, eCMD_mode1_name, NULL},
  {331402763U/*客厅灯打开*/, eCMD_mode1_open, NULL},
  {300035582U/*客厅灯关闭*/, eCMD_mode1_close, NULL},
  {2598398602U/*客厅灯变颜色*/, eCMD_mode1_changecolor, NULL},
  {2612986163U/*设置为卧室灯*/, eCMD_mode2_name, NULL},
  {3493067762U/*卧室灯打开*/, eCMD_mode2_open, NULL},
  {3461700581U/*卧室灯关闭*/, eCMD_mode2_close, NULL},
  {3127582531U/*卧室灯变颜色*/, eCMD_mode2_changecolor, NULL},
  {2139843272U/*设置为餐厅灯*/, eCMD_mode3_name, NULL},
  {3813548487U/*餐厅灯打开*/, eCMD_mode3_open, NULL},
  {3782181306U/*餐厅灯关闭*/, eCMD_mode3_close, NULL},
  {2856561998U/*餐厅灯变颜色*/, eCMD_mode3_changecolor, NULL},
  {942672593U/*设置为厨房灯*/, eCMD_mode4_name, NULL},
  {1376966416U/*厨房灯打开*/, eCMD_mode4_open, NULL},
  {1345599235U/*厨房灯关闭*/, eCMD_mode4_close, NULL},
  {3882354533U/*厨房灯变颜色*/, eCMD_mode4_changecolor, NULL},
  {1259018526U/*设置为厕所灯*/, eCMD_mode5_name, NULL},
  {355153821U/*厕所灯打开*/, eCMD_mode5_open, NULL},
  {323786640U/*厕所灯关闭*/, eCMD_mode5_close, NULL},
  {1496563640U/*厕所灯变颜色*/, eCMD_mode5_changecolor, NULL},
  {1887356478U/*设置为走廊灯*/, eCMD_mode6_name, NULL},
  {1261472957U/*走廊灯打开*/, eCMD_mode6_open, NULL},
  {1230105776U/*走廊灯关闭*/, eCMD_mode6_close, NULL},
  {3485521560U/*走廊灯变颜色*/, eCMD_mode6_changecolor, NULL},
  {3753478383U/*设置为床头灯*/, eCMD_mode7_name, NULL},
  {4076914350U/*床头灯打开*/, eCMD_mode7_open, NULL},
  {4045547169U/*床头灯关闭*/, eCMD_mode7_close, NULL},
  {1883736839U/*床头灯变颜色*/, eCMD_mode7_changecolor, NULL},
  {226025U/*开*/, eCMD_cmd_no1, NULL},
  {224371U/*关*/, eCMD_cmd_no2, NULL},
  {226165U/*灯*/, eCMD_cmd_no3, NULL},
  {2420865113U/*打开*/, eCMD_cmd_no4, NULL},
  {2520456566U/*闭灯*/, eCMD_cmd_no4, NULL},
  {2389497932U/*关闭*/, eCMD_cmd_no4, NULL},
  {2530110062U/*颜色*/, eCMD_cmd_no4, NULL},
  {2397929109U/*变颜*/, eCMD_cmd_no4, NULL},
  {2397927395U/*变色*/, eCMD_cmd_no4, NULL},
  {2420865253U/*打灯*/, eCMD_cmd_no4, NULL},
};

#define LOCAL_TONE_MAX_VOLUME      "101"
#define LOCAL_TONE_MIN_VOLUME      "102"
#define DEFAULT_PCM_WAKEUP        "103"
#define DEFAULT_PCM_ASR_TIMEOUT   "104"
#define DEFAULT_PCM_SLEEP         "104"
#define DEFAULT_PCM_VOL_UP        "123"
#define DEFAULT_PCM_VOL_DOWN      "124"
#define DEFAULT_PCM_VOL_MAX       "125"
#define DEFAULT_PCM_VOL_MIN       "126"
#define DEFAULT_PCM_VOL_MID       "127"
#define DEFAULT_PCM_WELCOME       "540"




typedef struct tone_map_s {
	uint16_t idx;
	uint16_t name;
} tone_map_t;


enum {
   BYLE_KWS_IDEX_TONE_NUM_100,
   BYLE_KWS_IDEX_TONE_NUM_101,
   BYLE_KWS_IDEX_TONE_NUM_102,
   BYLE_KWS_IDEX_TONE_NUM_103,
   BYLE_KWS_IDEX_TONE_NUM_104,
   BYLE_KWS_IDEX_TONE_NUM_105,
   BYLE_KWS_IDEX_TONE_NUM_106,
   BYLE_KWS_IDEX_TONE_NUM_107,
   BYLE_KWS_IDEX_TONE_NUM_108,
   BYLE_KWS_IDEX_TONE_NUM_109,
   BYLE_KWS_IDEX_TONE_NUM_110,
   BYLE_KWS_IDEX_TONE_NUM_111,
   BYLE_KWS_IDEX_TONE_NUM_112,
   BYLE_KWS_IDEX_TONE_NUM_113,
   BYLE_KWS_IDEX_TONE_NUM_114,
   BYLE_KWS_IDEX_TONE_NUM_115,
   BYLE_KWS_IDEX_TONE_NUM_116,
   BYLE_KWS_IDEX_TONE_NUM_117,
   BYLE_KWS_IDEX_TONE_NUM_118,
   BYLE_KWS_IDEX_TONE_NUM_119,

	
    BYLE_KWS_IDEX_TONE_NONE ,
};

#define  KWSA_SDK_POWER_ON_TONE "100"

	static const u8 tone_cmd_table[]=
{
0x01,//	103: 主人，您好
0xf1,//	104: 谢谢使用
0xf2,//		106: 好的，增大音量
0xf3,//		107  好的，减小音量
0xf4,//		108 主人，已是最大音量
0xf5,//		109 主人，已是最小音量


};

static const char *const unisound_tone_index[] = {
    [BYLE_KWS_IDEX_TONE_NUM_103] = SDFILE_RES_ROOT_PATH"tone/103.*",
    [BYLE_KWS_IDEX_TONE_NUM_104] = SDFILE_RES_ROOT_PATH"tone/104.*",
    [BYLE_KWS_IDEX_TONE_NUM_106] = SDFILE_RES_ROOT_PATH"tone/106.*",
    [BYLE_KWS_IDEX_TONE_NUM_107] = SDFILE_RES_ROOT_PATH"tone/107.*",
    [BYLE_KWS_IDEX_TONE_NUM_108] = SDFILE_RES_ROOT_PATH"tone/108.*",
    [BYLE_KWS_IDEX_TONE_NUM_109] = SDFILE_RES_ROOT_PATH"tone/109.*",


	
};

static const tone_map_t tone_mapping[] = {
    {BYLE_KWS_IDEX_TONE_NUM_103, 103},
    {BYLE_KWS_IDEX_TONE_NUM_104, 104},
    {BYLE_KWS_IDEX_TONE_NUM_106, 106},
    {BYLE_KWS_IDEX_TONE_NUM_107, 107},
    {BYLE_KWS_IDEX_TONE_NUM_108, 108},
    {BYLE_KWS_IDEX_TONE_NUM_109, 109},

};






#define DEFAULT_PCM_LIGHT_ON   BYLE_KWS_IDEX_TONE_NUM_106//"[107]"
#define DEFAULT_PCM_LIGHT_OFF   BYLE_KWS_IDEX_TONE_NUM_107//"[108]"
#define DEFAULT_PCM_FAN_ON  BYLE_KWS_IDEX_TONE_NUM_108// "[105]"
#define DEFAULT_PCM_FAN_OFF  BYLE_KWS_IDEX_TONE_NUM_109// "[106]"



#endif

