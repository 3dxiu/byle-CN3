#ifndef _YK_NOR_SDK_H_
#define _YK_NOR_SDK_H_

/*******************************************************************************
 * yk :
 ******************************************************************************/
//#ifdef KWSA_SDK_POWER_ON_TONE
//#undef KWSA_SDK_POWER_ON_TONE
//#endif



/*******************************************************************************
 * yk : 重新定义上电、退出、音量播报
 ******************************************************************************/
#if 0

#ifdef DEFAULT_PCM_ASR_TIMEOUT
#undef DEFAULT_PCM_ASR_TIMEOUT
#endif
#ifdef DEFAULT_PCM_WELCOME
#undef DEFAULT_PCM_WELCOME
#endif
#ifdef DEFAULT_PCM_VOL_MAX
#undef DEFAULT_PCM_VOL_MAX
#endif
#ifdef DEFAULT_PCM_VOL_MIN
#undef DEFAULT_PCM_VOL_MIN
#endif

#define DEFAULT_PCM_VOL_MAX        		"101"
#define DEFAULT_PCM_VOL_MIN      		"102"

#define DEFAULT_PCM_ASR_TIMEOUT   		"104"
#define DEFAULT_PCM_WELCOME       		"105"

#endif

#ifndef DEFAULT_PCM_WELCOME
#define DEFAULT_PCM_WELCOME				"-1"
#endif

/*******************************************************************************
 * yk : 重设超时时间、阈值灵敏度
 ******************************************************************************/
#ifdef BYLE_ASR_TIMEOUT
#undef BYLE_ASR_TIMEOUT
#define BYLE_ASR_TIMEOUT           		15			//ASR超时时间
#endif

//------------------------------------------------------------------------------
//唤醒词、命令词
#if 1

#ifdef KWS_WAKEUP_SCORE_THRED
#undef KWS_WAKEUP_SCORE_THRED
#endif
#ifdef KWS_CMD_SCORE_THRED
#undef KWS_CMD_SCORE_THRED
#endif

#define KWS_WAKEUP_SCORE_THRED    		(-2.48)		//唤醒词阈值
#define KWS_CMD_SCORE_THRED       		(-3.49)		//命令词阈值

#endif

//------------------------------------------------------------------------------
//深睡眠(进入深睡眠后，唤醒词灵敏度降低，唤醒后恢复)
//#define YK_WAKEUP_DEEP_SLEEP_EN						//使能(唤醒)深睡眠

#ifdef  YK_WAKEUP_DEEP_SLEEP_EN
#define YK_DEEP_SLEEP_WAKEUP_THRED		(2.63)		//深睡眠唤醒阈值(可取fa=0.04或fa=0.02的值,比正常的要低几档)
#define YK_TIME_TO_DEEP_SLEEP_S			(10*60)		//无操作进入深睡眠时间，单位s
#endif

//------------------------------------------------------------------------------
/* 打开下面宏定义，开启垃圾命令词过滤(垃圾唤醒词在代码中单独处理) */
//#define  YK_CMD_RUBBISH		eCMD_rubbish

//------------------------------------------------------------------------------
/* 重新定义错误的哈希值 */
//#define RE_DEFINE_MAPPING				(1738892521U)	//需要修改的目标哈希值
//#define RE_DEFINE_MAPPING_index			(eCMD_cmd05)	//需要修改的原命令索引

//------------------------------------------------------------------------------
/* 打开下面的宏，单独定义各个词条灵敏度 */
//#define  EN_SCORE_THRED_FOR_EVERY_CMD

static const float g_nlu_score_thred[] = {
	KWS_WAKEUP_SCORE_THRED,	// eCMD_wakeup_uni
	KWS_CMD_SCORE_THRED,	//
	KWS_CMD_SCORE_THRED,	//
	KWS_CMD_SCORE_THRED,	//
	KWS_CMD_SCORE_THRED,	//
	KWS_CMD_SCORE_THRED,	//
	KWS_CMD_SCORE_THRED,	//
	KWS_CMD_SCORE_THRED,	//
	KWS_CMD_SCORE_THRED,	//
	KWS_CMD_SCORE_THRED,	//
	KWS_CMD_SCORE_THRED,	//
	KWS_CMD_SCORE_THRED,	//
	KWS_CMD_SCORE_THRED,	//
	KWS_CMD_SCORE_THRED,	//
};

/*******************************************************************************
 * yk :
 ******************************************************************************/
//#define BYLE_KWS_CMD_MSG_TABLE

static const u16 Byle_kws_msg_table[] = {
	KEY_NULL,							//	eCMD_wakeup_uni,
};

/*******************************************************************************
 * yk : 红外相关
 ******************************************************************************/
#ifdef IR_EMITTER_PORT

#if defined(AC_TONE)

#define AC_TONE_PAIROK			BYLE_KWS_IDEX_TONE_NUM_600	// 匹配成功，请使用
#define	AC_TONE_PAIRERR			BYLE_KWS_IDEX_TONE_NUM_601	// 匹配失败

//
//请按风扇打开键【已经在action中生成了，不用重新生成】
//请按风扇关闭键
//请按风扇摇头键
//请按风扇风速键
//请按风类模式键
//请按风扇定时键
#define AC_TONE_FAN_IR_KEY   BYLE_KWS_IDEX_TONE_NUM_700
#define AC_TONE_FAN_IR_KEY1  BYLE_KWS_IDEX_TONE_NUM_701
#define AC_TONE_FAN_IR_KEY2  BYLE_KWS_IDEX_TONE_NUM_702
#define AC_TONE_FAN_IR_KEY3  BYLE_KWS_IDEX_TONE_NUM_703
#define AC_TONE_FAN_IR_KEY4  BYLE_KWS_IDEX_TONE_NUM_704

//
//请按灯具打开键【已经在action中生成了，不用重新生成】
//请按灯具关闭键
//请按色温加键
//请按色温减键
//请按亮度加键
//请按亮度减键
//请按小夜灯开键
//请按小夜灯关键
#define AC_TONE_LAMP_IR_KEY   BYLE_KWS_IDEX_TONE_NUM_705
#define AC_TONE_LAMP_IR_KEY1  BYLE_KWS_IDEX_TONE_NUM_706
#define AC_TONE_LAMP_IR_KEY2  BYLE_KWS_IDEX_TONE_NUM_707
#define AC_TONE_LAMP_IR_KEY3  BYLE_KWS_IDEX_TONE_NUM_708
#define AC_TONE_LAMP_IR_KEY4  BYLE_KWS_IDEX_TONE_NUM_709
#define AC_TONE_LAMP_IR_KEY5  BYLE_KWS_IDEX_TONE_NUM_710
#define AC_TONE_LAMP_IR_KEY6  BYLE_KWS_IDEX_TONE_NUM_711

#if defined(IR_LEARN_BY_YK_PROCESS)
//红外单键学习提示音
static const u8 ir_key_match_tone[] = {
/*
//请拿起风扇遥控器对准我，按下遥控器打开键
请按关闭键
请按摇头键
请按风速键
请按加一挡键
请按减一挡键
请按风类模式键
请按定时键

//请拿起电视遥控器对准我，按下遥控器开关键
请按频道加键
请按频道减键
请按音量加键
请按音量减键
请按静音键
请按信号源键

//请拿起灯具遥控器对准我，按下遥控器打开键
请按关闭键
请按亮度加键
请按亮度减键
请按色温加键
请按色温减键
*/
	#ifdef EN_FAN_IR
	BYLE_KWS_IDEX_TONE_NUM_145,//占位用
	BYLE_KWS_IDEX_TONE_NUM_501,
	BYLE_KWS_IDEX_TONE_NUM_502,
	BYLE_KWS_IDEX_TONE_NUM_503,
	BYLE_KWS_IDEX_TONE_NUM_504,
	BYLE_KWS_IDEX_TONE_NUM_505,
	BYLE_KWS_IDEX_TONE_NUM_506,
	BYLE_KWS_IDEX_TONE_NUM_507,
	#endif

	#ifdef EN_TV_IR
	BYLE_KWS_IDEX_TONE_NUM_154,//占位用
	BYLE_KWS_IDEX_TONE_NUM_509,
	BYLE_KWS_IDEX_TONE_NUM_510,
	BYLE_KWS_IDEX_TONE_NUM_511,
	BYLE_KWS_IDEX_TONE_NUM_512,
	BYLE_KWS_IDEX_TONE_NUM_513,
	BYLE_KWS_IDEX_TONE_NUM_514,
	#endif

	#ifdef EN_LAMP_IR
	BYLE_KWS_IDEX_TONE_NUM_164,//占位用
	BYLE_KWS_IDEX_TONE_NUM_516,
	BYLE_KWS_IDEX_TONE_NUM_517,
	BYLE_KWS_IDEX_TONE_NUM_518,
	BYLE_KWS_IDEX_TONE_NUM_519,
	BYLE_KWS_IDEX_TONE_NUM_520,
	#endif
};
#endif

#endif

/* 此部分为红外功能代码中未用到需要屏蔽的action(不用一个个去注释掉)*/
enum {
	eCMD_WIND_MID = NLU_CONTENT_SIZE + 1,
	eCMD_WIND_UDLR_AUTO,
	eCMD_WIND_UDLR_STOP,
	eCMD_WIND_JZ,
	eCMD_BRAND_SEARCH,
	eCMD_BRAND_SEARCH_STOP,
	eCMD_BRAND_SANLING,
	eCMD_BRAND_HUALING,
	eCMD_BRAND_YUETU,
	eCMD_BRAND_SANLINGDIANJI,
	eCMD_BRAND_YANGZI,
	eCMD_BRAND_SANYANG,
	eCMD_BRAND_YORK,
	eCMD_BRAND_YINGHUA,
	eCMD_BRAND_NEITIAN,
	eCMD_BRAND_XINKE,
	eCMD_BRAND_HUABAO,
	eCMD_BRAND_CHANGLING,
	eCMD_BRAND_LESHENG,
	eCMD_BRAND_MAIKEWEIER,
	eCMD_BRAND_FEILIPU,
	eCMD_BRAND_LG1,
	eCMD_BRAND_TCL1,
	eCMD_BRAND_TCL2,
	eCMD_BRAND_TCL3,
	eCMD_BRAND_TCL4,
};
#endif

/*******************************************************************************
 * yk : 音乐灯相关
 ******************************************************************************/
#if defined(MUSIC_LED) || defined(WY_LED)

//#define	MAX_LED_CMD_INDEX	eCMD_lgtModeColor
#define eCMD_default_open	eCMD_lgtOn
//------------------------------------------------------------------------------
static const u16 music_led_msg_table[] = {
	KEY_NULL,							//	eCMD_wakeup_uni,
};
static const u16 music_led_wy_msg_table[] = {
	KEY_NULL,							//	eCMD_wakeup_uni,
	KEY_NULL,							//	eCMD_volumeUp,
	KEY_NULL,							//	eCMD_volumeDown,
	KEY_NULL,							//	eCMD_fanOff,
	KEY_NULL,							//	eCMD_fanOff1,
	KEY_NULL,							//	eCMD_fanOn,
	KEY_NULL,							//	eCMD_fanOn1,
	MSG_LED_VOICE_COLOR_TEMP_WHITE,							//	eCMD_spd01,
	MSG_LED_VOICE_COLOR_TEMP_YELLOW,							//	eCMD_spd02,
	MSG_LED_VOICE_COLOR_TEMP_SUN,							//	eCMD_spd03,
	KEY_NULL,							//	eCMD_spd04,
	KEY_NULL,							//	eCMD_spd05,
	KEY_NULL,							//	eCMD_spd06,
	KEY_NULL,							//	eCMD_spd07,
	KEY_NULL,							//	eCMD_spd08,
	KEY_NULL,							//	eCMD_spd09,
	KEY_NULL,							//	eCMD_spdUp,
	KEY_NULL,							//	eCMD_spdDown,
	KEY_NULL,							//	eCMD_swptOff,
	KEY_NULL,							//	eCMD_swptOn,
	MSG_LED_SLEEP_CANSEL,							//	eCMD_timerOff,
	MSG_LED_SLEEP_10S_OFF,							//	eCMD_timer01h,
	MSG_LED_SLEEP_2HOUR_OFF,							//	eCMD_timer02h,
	MSG_LED_SLEEP_3HOUR_OFF,							//	eCMD_timer03h,
	KEY_NULL,							//	eCMD_timer04h,
	KEY_NULL,							//	eCMD_timer05h,
	KEY_NULL,							//	eCMD_timer06h,
	KEY_NULL,							//	eCMD_timer07h,
	KEY_NULL,							//	eCMD_timer08h,
	KEY_NULL,							//	eCMD_timer09h,
	KEY_NULL,							//	eCMD_modeNorOn,
	KEY_NULL,							//	eCMD_modeNorOff,
	KEY_NULL,							//	eCMD_modeNatOn,
	KEY_NULL,							//	eCMD_modeNatOff,
	KEY_NULL,							//	eCMD_modeSlpOn,
	KEY_NULL,							//	eCMD_modeSlpOff,
	KEY_NULL,							//	eCMD_scrnOff,
	KEY_NULL,							//	eCMD_scrnOn,
	KEY_NULL,							//	eCMD_upDownOn,
	KEY_NULL,							//	eCMD_upDownOff,
	KEY_NULL,							//	eCMD_quWenOn,
	KEY_NULL,							//	eCMD_quWenOff,
	MSG_LED_USB_NIGHT_ON,				//	eCMD_ledOn,
	MSG_LED_OFF,						//	eCMD_ledOff,
	KEY_NULL,							//	eCMD_rubbish,
};
static const u16 music_led_wyrgb_msg_table[] = {
	KEY_NULL,							//	eCMD_wakeup_uni,
};
static const u16 music_led_w_msg_table[] = {
	KEY_NULL,							//	eCMD_wakeup_uni,
};
static const u16 music_led_wrgb_msg_table[] = {
	KEY_NULL,							//	eCMD_wakeup_uni,
};

#endif


//------------------------------------------------------------------------------
#endif //_YK_NOR_SDK_H_
