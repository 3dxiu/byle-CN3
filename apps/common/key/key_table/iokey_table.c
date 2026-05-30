#include "key_event_deal.h"
#include "key_driver.h"
#include "app_config.h"
#include "board_config.h"
#include "app_task.h"
#include "byle_msg.h"

/***********************************************************
 *				bt 模式的 iokey table
 ***********************************************************/
#if TCFG_APP_BT_EN||TCFG_IOKEY_ENABLE


#ifdef JLC_2301_KEY
const u16 bt_key_io_table[KEY_IO_NUM_MAX][KEY_EVENT_MAX] = {
    //单击             //长按          //hold         //抬起            //双击                //三击
	{MSG_LED_ON_OFF, KEY_POWEROFF, 	 KEY_POWEROFF_HOLD, 	  KEY_POWEROFF_UP,		  MSG_SHAKE_ON_OFF, 		  KEY_NULL},

};
#elif  defined (THERMAL_SENSOR_BAT)
	
	const u16 bt_key_io_table[KEY_IO_NUM_MAX][KEY_EVENT_MAX] = {
		//单击			 //长按		   //hold		  //抬起			  //双击				  //三击
		{MSG_MASSOR_MODE, KEY_POWEROFF, 	 KEY_POWEROFF_HOLD, 	  KEY_POWEROFF_UP,		  KEY_NULL, 		  KEY_NULL},
		//{MSG_MASSOR_MODE,   MSG_MASSOR_ONOFF, 	  KEY_NULL, 	  KEY_NULL, 	  KEY_NULL, 		  KEY_NULL},
		
		{MSG_TEMPERATURE_SET,	  MSG_HEATER_OFF,	  KEY_NULL, 	  KEY_NULL, 	  KEY_NULL, 		  KEY_NULL},
		
		{MSG_TEMPERATURE_MASSOR_SET,	  MSG_TEMPERATURE_MASSOR_SET,	  KEY_NULL, 	  KEY_NULL, 	  KEY_NULL, 		  KEY_NULL},
		{MSG_TEMPERATURE_MASSOR_SET,	  MSG_TEMPERATURE_MASSOR_SET,	  KEY_NULL, 	  KEY_NULL, 	  KEY_NULL, 		  KEY_NULL},
	
	};

#elif defined(BT_LED_LYRICS_KEY)
	
const u16 bt_key_io_table[KEY_IO_NUM_MAX][KEY_EVENT_MAX] = {
//单击			   //长按		   //hold		  //抬起			//双击				  //三击
{MSG_LYRICS_DISPLAY, KEY_POWEROFF,	 KEY_POWEROFF_HOLD, 	  KEY_POWEROFF_UP,		  MSG_SPECTUM_DISPLAY, 		  KEY_NULL},

};

#elif defined(BAT_LIGHT_POWER_KEY)

const u16 bt_key_io_table[KEY_IO_NUM_MAX][KEY_EVENT_MAX] = {
    //单击             //长按          //hold         //抬起            //双击                //三击
	{MSG_LED_ON_OFF, KEY_POWEROFF, 	 KEY_POWEROFF_HOLD, 	  KEY_POWEROFF_UP,		  KEY_NULL, 		  KEY_NULL},

};


#elif defined(BYLE_BOX_ADKEY_VAULE)
const u16 bt_key_io_table[BYLE_BOX_ADKEY_NUM+1][KEY_EVENT_MAX] = {
    //单击             //长按          //hold         //抬起            //双击                //三击
 { KEY_NULL, KEY_IR_POWER,		KEY_NULL,	KEY_NULL,	    KEY_NULL,			KEY_NULL  },
{ KEY_CHANGE_MODE,	KEY_POWEROFF,		KEY_POWEROFF_HOLD,		KEY_POWER_UP,	 KEY_NULL,	KEY_NULL},
 { KEY_EQ_MODE,		KEY_EQ_MODE,		KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
  {KEY_MUSIC_NEXT,	KEY_VOL_UP,		KEY_VOL_UP,		KEY_NULL,		KEY_NULL,			KEY_NULL},
 { KEY_MUSIC_PREV,	KEY_VOL_DOWN,	KEY_VOL_DOWN,	KEY_NULL,		KEY_NULL,			KEY_NULL},	
  {KEY_MUSIC_NEXT,	KEY_NULL,	KEY_NEXT_HOLD,		KEY_NEXT_UP,			KEY_NULL,			KEY_NULL},
 { KEY_MUSIC_PREV,	KEY_BT_DISCONNET,	KEY_NULL,	KEY_NULL,		KEY_NULL,			KEY_NULL},	
 { KEY_MUSIC_PP,		KEY_TWS_SEARCH_REMOVE_PAIR,	KEY_VERSION,	KEY_VERSION_CLEAN,		KEY_NULL,			KEY_NULL},
 { KEY_TWS_SEARCH_REMOVE_PAIR,		KEY_NULL,			KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
 { KEY_ENCODER_TYPE, KEY_NULL,		KEY_VERSION,	KEY_VERSION_CLEAN,		KEY_NULL,			KEY_NULL},
 { KEY_LED_ENABLE,		KEY_LED_OFF,			KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
  { KEY_CHANGE_MODE,	KEY_TWS_SEARCH_REMOVE_PAIR,		KEY_NULL,	 KEY_NULL,	KEY_NULL,		KEY_NULL},
 { MSG_SPILEDS_USERMODE_LOOP,		MSG_LED_ON_OFF,			KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
 { KEY_REVERB_DEEPVAL,		KEY_EQ_MODE,		KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
 { MSG_TEMPERATURE_SET,	 	MSG_HEATER_ONOFF,		KEY_NULL,		KEY_NULL,	    KEY_NULL,			KEY_NULL },
 {MSG_MASSOR_MODE,		MSG_MASSOR_ONOFF,		KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
 { KEY_ENCODER2_TYPE, KEY_NULL,		KEY_VERSION,	KEY_VERSION_CLEAN,		KEY_NULL,			KEY_NULL},
  {KEY_ENC_START,		KEY_ENC_START,		KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
  {KEY_MUSIC_CHANGE_REPEAT,		KEY_MUSIC_CHANGE_REPEAT,		KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
{ KEY_MIC_PITCH,		KEY_REVERB_OPEN,			KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
 { KEY_MUSIC_PP,		KEY_CH_EN_VOICE,	KEY_NULL,	KEY_NULL,		KEY_NULL,			KEY_NULL},
  { KEY_XBASS, 	   KEY_XBASS,    KEY_NULL,   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
 { KEY_NULL, 	   MSG_TALK_START,    KEY_NULL,   MSG_TALK_END,	   KEY_NULL,		   KEY_NULL},
{ KEY_MUSIC_PP, 	   KEY_NULL,    KEY_VERSION,    KEY_VERSION_CLEAN,	   KEY_NULL,		   KEY_NULL},
{ KEY_MIC_PITCH,		KEY_VOICE_CUT,			KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
{ KEY_LED_ENABLE,	   KEY_MIC_FIRST,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
{ KEY_CHANGE_MODE, KEY_IR_POWER,	   KEY_NULL,   KEY_NULL,	   KEY_NULL,		   KEY_NULL  },
{ KEY_NULL,	KEY_POWEROFF,		KEY_POWEROFF_HOLD,		KEY_POWER_UP,		KEY_NULL},
{ KEY_CHANGE_MODE,	KEY_CHANGE_MODE,		KEY_NULL,		KEY_NULL,		KEY_NULL},
{ KEY_MUTE, 	   KEY_MUTE, 		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
{ KEY_MUSIC_PP, KEY_POWEROFF,		KEY_POWEROFF_HOLD,		KEY_POWER_UP,		KEY_NULL},
{KEY_VOL_UP,KEY_MUSIC_NEXT,			KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
{KEY_VOL_DOWN, KEY_MUSIC_PREV,	KEY_NULL,	KEY_NULL,		KEY_NULL,			KEY_NULL},		
{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
{ KEY_NULL,    KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
{ KEY_LED_ENABLE,	   KEY_CHANGE_MODE, 		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},

};

#else
const u16 bt_key_io_table[KEY_IO_NUM_MAX][KEY_EVENT_MAX] = {
    //单击             //长按          //hold         //抬起            //双击                //三击
    [0] = {
        KEY_MUSIC_PP,	KEY_CALL_HANG_UP,	KEY_NULL,	KEY_NULL,	KEY_CALL_LAST_NO,	KEY_NULL
    },
    [1] = {
        KEY_MUSIC_NEXT,	KEY_VOL_UP,			KEY_VOL_UP,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [2] = {
        KEY_MUSIC_NEXT,	KEY_VOL_UP,			KEY_VOL_UP,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [3] = {
        KEY_CHANGE_MODE, KEY_NULL,			KEY_NULL,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [4] = {
        KEY_NULL,		KEY_NULL,			KEY_NULL,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [5] = {
        KEY_NULL,		KEY_NULL,			KEY_NULL,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
};
#endif
#endif

/***********************************************************
 *				fm 模式的 iokey table
 ***********************************************************/
#if TCFG_APP_FM_EN
#if defined(BYLE_BOX_ADKEY_VAULE)
	const u16 fm_key_io_table[BYLE_BOX_ADKEY_NUM+1][KEY_EVENT_MAX] = {
		//单击			 //长按		   //hold		  //抬起			  //双击				  //三击
	 { KEY_NULL, KEY_IR_POWER,		KEY_NULL,	KEY_NULL,		KEY_NULL,			KEY_NULL  },
	{ KEY_CHANGE_MODE,	KEY_POWEROFF,		KEY_POWEROFF_HOLD,		KEY_POWER_UP,	 KEY_NULL,	KEY_NULL},
	 { KEY_EQ_MODE, 	KEY_EQ_MODE,		KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	  {KEY_FM_NEXT_STATION, KEY_VOL_UP, 	KEY_VOL_UP, 	KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_FM_PREV_STATION, KEY_VOL_DOWN,	KEY_VOL_DOWN,	KEY_NULL,		KEY_NULL,			KEY_NULL},		
 #ifdef NEXT_KEY_CLICK_FOR_STEP_FREQ
	  {KEY_FM_NEXT_FREQ,	KEY_FM_NEXT_STATION,	KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
	{ KEY_FM_PREV_FREQ, KEY_FM_PREV_STATION,	KEY_NULL,	KEY_NULL,		KEY_NULL,			KEY_NULL},
#else
	  {KEY_FM_NEXT_STATION, KEY_NULL,	KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
	{ KEY_FM_PREV_STATION,	KEY_NULL,	KEY_NULL,	KEY_NULL,		KEY_NULL,			KEY_NULL},
	
#endif
	{ KEY_MUSIC_PP, 	KEY_FM_SCAN_ALL,			KEY_VERSION,			KEY_VERSION_CLEAN,		KEY_NULL,			KEY_NULL},
	 { KEY_TWS_SEARCH_REMOVE_PAIR,		KEY_NULL,			KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_ENCODER_TYPE, KEY_NULL,		KEY_VERSION,	KEY_VERSION_CLEAN,		KEY_NULL,			KEY_NULL},
	 { KEY_LED_ENABLE,		KEY_LED_OFF,			KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	  { KEY_CHANGE_MODE,	KEY_TWS_SEARCH_REMOVE_PAIR, 	KEY_NULL,	 KEY_NULL,	KEY_NULL,		KEY_NULL},
	 { MSG_SPILEDS_USERMODE_LOOP,		MSG_LED_ON_OFF, 		KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_REVERB_DEEPVAL,		KEY_EQ_MODE,		KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { MSG_TEMPERATURE_SET, 	MSG_HEATER_ONOFF,		KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL },
	 {MSG_MASSOR_MODE,		MSG_MASSOR_ONOFF,		KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_ENCODER2_TYPE, KEY_NULL, 	KEY_VERSION,	KEY_VERSION_CLEAN,		KEY_NULL,			KEY_NULL},
	  {KEY_ENC_START,		KEY_ENC_START,		KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
	  {KEY_MUSIC_CHANGE_REPEAT, 	KEY_MUSIC_CHANGE_REPEAT,		KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
	{ KEY_MIC_PITCH,		KEY_REVERB_OPEN,			KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_FM_SCAN_ALL, 	KEY_CH_EN_VOICE,	KEY_NULL,	KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_XBASS,	  KEY_XBASS,	KEY_NULL,	KEY_NULL,	  KEY_NULL, 		  KEY_NULL},
	{ KEY_NULL, 	  MSG_TALK_START,	 KEY_NULL,	 MSG_TALK_END,	  KEY_NULL, 		  KEY_NULL},
	{ KEY_MUSIC_PP, 	   KEY_FM_SCAN_ALL, KEY_VERSION,	KEY_VERSION_CLEAN,	   KEY_NULL,		   KEY_NULL},
	{ KEY_MIC_FIRST,		KEY_VOICE_CUT,			KEY_VERSION,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	{ KEY_LED_ENABLE,	   KEY_MIC_FIRST,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_CHANGE_MODE, KEY_IR_POWER,	   KEY_NULL,   KEY_NULL,	   KEY_NULL,		   KEY_NULL  },
	{ KEY_NULL, KEY_POWEROFF,		KEY_POWEROFF_HOLD,		KEY_POWER_UP,		KEY_NULL},
	{ KEY_CHANGE_MODE,	KEY_NULL,		KEY_NULL,		KEY_NULL,		KEY_NULL},
	{ KEY_MUTE, 	   KEY_MUTE,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_MUSIC_PP, KEY_POWEROFF,		KEY_POWEROFF_HOLD,		KEY_POWER_UP,		KEY_NULL},
	  {KEY_VOL_UP,KEY_FM_NEXT_STATION,			KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
	  {KEY_VOL_DOWN, KEY_FM_PREV_STATION,	KEY_NULL,	KEY_NULL,		KEY_NULL,			KEY_NULL},		
	{ KEY_NULL,    KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_LED_ENABLE,	   KEY_CHANGE_MODE, 		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	
	};
#else
const u16 fm_key_io_table[KEY_IO_NUM_MAX][KEY_EVENT_MAX] = {
    //单击             //长按          //hold         //抬起            //双击                //三击
    [0] = {
        KEY_MUSIC_PP,			KEY_POWEROFF,			KEY_POWEROFF_HOLD,	KEY_NULL,	KEY_CALL_LAST_NO,	KEY_NULL
    },
    [1] = {
        KEY_FM_NEXT_STATION,	KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [2] = {
        KEY_FM_PREV_STATION,	KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [3] = {
        KEY_CHANGE_MODE,		KEY_FM_SCAN_ALL,		KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [4] = {
        KEY_FM_NEXT_FREQ,		KEY_FM_SCAN_ALL_DOWN,	KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [5] = {
        KEY_FM_PREV_FREQ,		KEY_FM_SCAN_ALL_UP,		KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
};
#endif
#endif

/***********************************************************
 *				linein 模式的 iokey table
 ***********************************************************/
#if TCFG_APP_LINEIN_EN
#if defined(BYLE_BOX_ADKEY_VAULE)
	const u16 linein_key_io_table[BYLE_BOX_ADKEY_NUM+1][KEY_EVENT_MAX] = {
		//单击			 //长按		   //hold		  //抬起			  //双击				  //三击
	 { KEY_NULL, KEY_IR_POWER,		KEY_NULL,	KEY_NULL,		KEY_NULL,			KEY_NULL  },
	{ KEY_CHANGE_MODE,	KEY_POWEROFF,		KEY_POWEROFF_HOLD,		KEY_POWER_UP,	 KEY_NULL,	KEY_NULL},
	 { KEY_EQ_MODE, 	KEY_EQ_MODE,		KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	  {KEY_VOL_UP,	KEY_VOL_UP, 	KEY_VOL_UP, 	KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_VOL_DOWN,	KEY_VOL_DOWN,	KEY_VOL_DOWN,	KEY_NULL,		KEY_NULL,			KEY_NULL},		
	  {KEY_NULL,	KEY_NULL,		KEY_NEXT_HOLD,		KEY_NEXT_UP,			KEY_NULL,			KEY_NULL},
	 { KEY_NULL,	KEY_NULL,	KEY_NULL,	KEY_NULL,		KEY_NULL,			KEY_NULL},	
	 { KEY_MUSIC_PP,		KEY_TWS_SEARCH_REMOVE_PAIR, 		KEY_VERSION,			KEY_VERSION_CLEAN,		KEY_NULL,			KEY_NULL},
	 { KEY_TWS_SEARCH_REMOVE_PAIR,		KEY_NULL,			KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_ENCODER_TYPE, KEY_NULL,		KEY_VERSION,	KEY_VERSION_CLEAN,		KEY_NULL,			KEY_NULL},
	 { KEY_LED_ENABLE,		KEY_LED_OFF,			KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	  { KEY_CHANGE_MODE,	KEY_TWS_SEARCH_REMOVE_PAIR, 	KEY_NULL,	 KEY_NULL,	KEY_NULL,		KEY_NULL},
	 { MSG_SPILEDS_USERMODE_LOOP,		MSG_LED_ON_OFF, 		KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_REVERB_DEEPVAL,		KEY_EQ_MODE,		KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { MSG_TEMPERATURE_SET, 	MSG_HEATER_ONOFF,		KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL },
	 {MSG_MASSOR_MODE,		MSG_MASSOR_ONOFF,		KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_ENCODER2_TYPE, KEY_NULL, 	KEY_VERSION,	KEY_VERSION_CLEAN,		KEY_NULL,			KEY_NULL},
	  {KEY_ENC_START,		KEY_ENC_START,		KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
	  {KEY_MUSIC_CHANGE_REPEAT, 	KEY_MUSIC_CHANGE_REPEAT,		KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
	{ KEY_MIC_PITCH,		KEY_REVERB_OPEN,			KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_MUSIC_PP,		KEY_CH_EN_VOICE,		KEY_VERSION,	KEY_VERSION_CLEAN,		KEY_NULL,			KEY_NULL},
	 { KEY_XBASS,	  KEY_XBASS,	KEY_NULL,	KEY_NULL,	  KEY_NULL, 		  KEY_NULL},
	{ KEY_NULL, 	  MSG_TALK_START,	 KEY_NULL,	 MSG_TALK_END,	  KEY_NULL, 		  KEY_NULL},
	{ KEY_MUSIC_PP, 	   KEY_NULL, KEY_VERSION,	KEY_VERSION_CLEAN,	   KEY_NULL,		   KEY_NULL},
	{ KEY_MIC_FIRST,		KEY_VOICE_CUT,			KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	{ KEY_LED_ENABLE,	   KEY_MIC_FIRST,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_CHANGE_MODE, KEY_IR_POWER,	   KEY_NULL,   KEY_NULL,	   KEY_NULL,		   KEY_NULL  },
	{ KEY_NULL, KEY_POWEROFF,		KEY_POWEROFF_HOLD,		KEY_POWER_UP,		KEY_NULL},
	{ KEY_CHANGE_MODE,	KEY_NULL,		KEY_NULL,		KEY_NULL,		KEY_NULL},
	{ KEY_MUTE, 	   KEY_MUTE,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_MUSIC_PP, KEY_POWEROFF,		KEY_POWEROFF_HOLD,		KEY_POWER_UP,		KEY_NULL},
	{KEY_VOL_UP,KEY_VOL_UP, 	  KEY_VOL_UP,	  KEY_NULL, 	  KEY_NULL, 		  KEY_NULL},
	{KEY_VOL_DOWN, KEY_VOL_DOWN,  KEY_VOL_DOWN,   KEY_NULL, 	  KEY_NULL, 		  KEY_NULL},  
	{ KEY_NULL,    KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},		
	{ KEY_LED_ENABLE,	   KEY_CHANGE_MODE, 		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	
	};

#else

const u16 linein_key_io_table[KEY_IO_NUM_MAX][KEY_EVENT_MAX] = {
    //单击             //长按          //hold         //抬起            //双击                //三击
    [0] = {
        KEY_MUSIC_PP,			KEY_POWEROFF,			KEY_POWEROFF_HOLD,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [1] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [2] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [3] = {
        KEY_CHANGE_MODE,		KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [4] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [5] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
};
		
#endif
#endif

/***********************************************************
 *				music 模式的 iokey table
 ***********************************************************/
#if TCFG_APP_MUSIC_EN
#if defined(BYLE_BOX_ADKEY_VAULE)
	const u16 music_key_io_table[BYLE_BOX_ADKEY_NUM+1][KEY_EVENT_MAX] = {
		//单击			 //长按		   //hold		  //抬起			  //双击				  //三击
	 { KEY_NULL, KEY_IR_POWER,		KEY_NULL,	KEY_NULL,		KEY_NULL,			KEY_NULL  },
	{ KEY_CHANGE_MODE,	KEY_POWEROFF,		KEY_POWEROFF_HOLD,		KEY_POWER_UP,	 KEY_NULL,	KEY_NULL},
	 { KEY_EQ_MODE, 	KEY_EQ_MODE,		KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	 {KEY_MUSIC_NEXT,	KEY_VOL_UP, 	KEY_VOL_UP, 	KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_MUSIC_PREV,	KEY_VOL_DOWN,	KEY_VOL_DOWN,	KEY_NULL,		KEY_NULL,			KEY_NULL},	
	 {KEY_MUSIC_NEXT,	KEY_NULL,		KEY_NEXT_HOLD,		KEY_NEXT_UP,		KEY_NULL,			KEY_NULL},
	 { KEY_MUSIC_PREV,	KEY_NULL,	KEY_NULL,	KEY_NULL,		KEY_NULL,			KEY_NULL},		
	 { KEY_MUSIC_PP,		KEY_TWS_SEARCH_REMOVE_PAIR, KEY_VERSION,	KEY_VERSION_CLEAN,		KEY_NULL,			KEY_NULL},
	 { KEY_TWS_SEARCH_REMOVE_PAIR,		KEY_NULL,			KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_ENCODER_TYPE, KEY_NULL,		KEY_VERSION,	KEY_VERSION_CLEAN,		KEY_NULL,			KEY_NULL},
	 { KEY_LED_ENABLE,		KEY_LED_OFF,			KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_CHANGE_MODE, KEY_TWS_SEARCH_REMOVE_PAIR, 	KEY_NULL,		KEY_NULL,	 KEY_NULL,	KEY_NULL},
	 { MSG_SPILEDS_USERMODE_LOOP,		MSG_LED_ON_OFF, 		KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_REVERB_DEEPVAL,		KEY_EQ_MODE,		KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { MSG_TEMPERATURE_SET, 	MSG_HEATER_ONOFF,		KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL },
	 {MSG_MASSOR_MODE,		MSG_MASSOR_ONOFF,		KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_ENCODER2_TYPE, KEY_NULL, 	KEY_VERSION,	KEY_VERSION_CLEAN,		KEY_NULL,			KEY_NULL},
	  {KEY_ENC_START,		KEY_ENC_START,		KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
	  {KEY_MUSIC_CHANGE_REPEAT, 	KEY_MUSIC_CHANGE_REPEAT,		KEY_NULL,		KEY_NULL,		KEY_NULL,			KEY_NULL},
	{ KEY_MIC_PITCH,		KEY_REVERB_OPEN,			KEY_NULL,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	 { KEY_MUSIC_PP,		KEY_CH_EN_VOICE,	KEY_VERSION,	KEY_VERSION_CLEAN,			KEY_NULL,			KEY_NULL},
	{ KEY_XBASS,	  KEY_XBASS,	KEY_NULL,	KEY_NULL,	  KEY_NULL, 		  KEY_NULL},
	{ KEY_NULL, 	  MSG_TALK_START,	 KEY_NULL,	 MSG_TALK_END,	  KEY_NULL, 		  KEY_NULL},
	{ KEY_MUSIC_PP, 	   KEY_NULL, KEY_VERSION,	KEY_VERSION_CLEAN,	   KEY_NULL,		   KEY_NULL},
	{ KEY_MIC_FIRST,		KEY_VOICE_CUT,			KEY_VERSION,			KEY_NULL,		KEY_NULL,			KEY_NULL},
	{ KEY_LED_ENABLE,	   KEY_MIC_FIRST,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},\
	{ KEY_CHANGE_MODE, KEY_IR_POWER,	   KEY_NULL,   KEY_NULL,	   KEY_NULL,		   KEY_NULL  },
	{ KEY_NULL, KEY_POWEROFF,		KEY_POWEROFF_HOLD,		KEY_POWER_UP,		KEY_NULL},
	{ KEY_CHANGE_MODE,	KEY_NULL,		KEY_NULL,		KEY_NULL,		KEY_NULL},
	{ KEY_MUTE, 	   KEY_MUTE,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_MUSIC_PP, KEY_POWEROFF,		KEY_POWEROFF_HOLD,		KEY_POWER_UP,		KEY_NULL},
	{KEY_VOL_UP,KEY_MUSIC_NEXT, 		  KEY_NULL, 	  KEY_NULL, 	  KEY_NULL, 		  KEY_NULL},
	{KEY_VOL_DOWN, KEY_MUSIC_PREV,	  KEY_NULL,   KEY_NULL, 	  KEY_NULL, 		  KEY_NULL},	  
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_MUSIC_PLAYE_PREV_FOLDER,	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_LED_ENABLE,	   KEY_CHANGE_MODE, 		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	
	};

#else

const u16 music_key_io_table[KEY_IO_NUM_MAX][KEY_EVENT_MAX] = {
    //单击             //长按          //hold         //抬起            //双击                //三击
    [0] = {
        KEY_MUSIC_PP,			KEY_POWEROFF,			KEY_POWEROFF_HOLD,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [1] = {
        KEY_MUSIC_NEXT,			KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [2] = {
        KEY_MUSIC_PREV,			KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [3] = {
        KEY_CHANGE_MODE,		KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [4] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [5] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
};
	#endif
#endif

/***********************************************************
 *				pc 模式的 iokey table
 ***********************************************************/
#if TCFG_APP_PC_EN
const u16 pc_key_io_table[KEY_IO_NUM_MAX][KEY_EVENT_MAX] = {
    //单击             //长按          //hold         //抬起            //双击                //三击
    [0] = {
        KEY_MUSIC_PP,			KEY_POWEROFF,			KEY_POWEROFF_HOLD,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [1] = {
        KEY_VOL_UP,				KEY_VOL_UP,				KEY_VOL_UP,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [2] = {
        KEY_VOL_DOWN,			KEY_VOL_DOWN,			KEY_VOL_DOWN,		KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [3] = {
        KEY_CHANGE_MODE,		KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [4] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [5] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
};
#endif

/***********************************************************
 *				record 模式的 iokey table
 ***********************************************************/
#if TCFG_APP_RECORD_EN
const u16 record_key_io_table[KEY_IO_NUM_MAX][KEY_EVENT_MAX] = {
    //单击             //长按          //hold         //抬起            //双击                //三击
    [0] = {
        KEY_MUSIC_PP,			KEY_POWEROFF,			KEY_POWEROFF_HOLD,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [1] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [2] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [3] = {
        KEY_CHANGE_MODE,		KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [4] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [5] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
};
#endif

/***********************************************************
 *				rtc 模式的 iokey table
 ***********************************************************/
#if TCFG_APP_RTC_EN
const u16 rtc_key_io_table[KEY_IO_NUM_MAX][KEY_EVENT_MAX] = {
    //单击             //长按          //hold         //抬起            //双击                //三击
    [0] = {
        KEY_MUSIC_PP,			KEY_POWEROFF,			KEY_POWEROFF_HOLD,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [1] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [2] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [3] = {
        KEY_CHANGE_MODE,		KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [4] = {
        KEY_RTC_SW_POS,			KEY_RTC_SW,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [5] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
};
#endif

/***********************************************************
 *				spdif 模式的 iokey table
 ***********************************************************/
#if TCFG_APP_SPDIF_EN
const u16 spdif_key_io_table[KEY_IO_NUM_MAX][KEY_EVENT_MAX] = {
    //单击             //长按          //hold         //抬起            //双击                //三击
    [0] = {
        KEY_MUSIC_PP,			KEY_POWEROFF,			KEY_POWEROFF_HOLD,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [1] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_SPDIF_SW_SOURCE, KEY_NULL
    },
    [2] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_SPDIF_SW_SOURCE, KEY_NULL
    },
    [3] = {
        KEY_CHANGE_MODE,		KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [4] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [5] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
};
#endif

/***********************************************************
 *				idle 模式的 iokey table
 ***********************************************************/
 
#ifdef JLC_2301_KEY
const u16 idle_key_io_table[KEY_IO_NUM_MAX][KEY_EVENT_MAX] = {
    //单击             //长按          //hold         //抬起            //双击                //三击
	{MSG_LED_ON_OFF, KEY_POWER_ON, 	 KEY_POWER_ON_HOLD, 	  KEY_NULL,		  MSG_SHAKE_ON_OFF, 		  KEY_NULL},

};

#elif defined(BAT_LIGHT_POWER_KEY)

const u16 idle_key_io_table[KEY_IO_NUM_MAX][KEY_EVENT_MAX] = {
    //单击             //长按          //hold         //抬起            //双击                //三击
	{MSG_LED_ON_OFF, KEY_POWER_ON, 	 KEY_POWER_ON_HOLD, 	  KEY_NULL,		  KEY_NULL, 		  KEY_NULL},

};
#elif defined(BYLE_BOX_ADKEY_VAULE)
 
 const u16 idle_key_io_table[BYLE_BOX_ADKEY_NUM+1][KEY_EVENT_MAX] = {
#ifdef  SHORT_CLICK_POWER_ON
        { MSG_POWER_ON, MSG_POWER_ON,		KEY_NULL,	KEY_NULL,	    KEY_NULL,			KEY_NULL  },
        #else
        { KEY_NULL, MSG_POWER_ON,		KEY_NULL,	KEY_NULL,	    KEY_NULL,			KEY_NULL  },
#endif		
    { KEY_NULL,	KEY_POWER_ON,		KEY_POWER_ON_HOLD,		KEY_POWER_UP,		KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
    { KEY_NULL, MSG_POWER_ON,	   KEY_NULL,   KEY_NULL,	   KEY_NULL,		   KEY_NULL  },

	{ KEY_NULL, MSG_POWER_ON,		KEY_NULL,		KEY_NULL,	 KEY_NULL,	KEY_NULL},
	{ KEY_NULL,	KEY_NULL,		KEY_NULL,		KEY_NULL,		 KEY_NULL,KEY_NULL},
	{ KEY_NULL,	KEY_NULL,		KEY_NULL,		KEY_NULL,		 KEY_NULL,KEY_NULL},
	{ KEY_NULL, 	   KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	{ KEY_NULL,    KEY_NULL,		   KEY_NULL,		   KEY_NULL,	   KEY_NULL,		   KEY_NULL},
	};
			
#else
const u16 idle_key_io_table[KEY_IO_NUM_MAX][KEY_EVENT_MAX] = {
    //单击             //长按          //hold         //抬起            //双击                //三击
    [0] = {
        KEY_NULL,			    KEY_POWER_ON,			KEY_POWER_ON_HOLD,	KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [1] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,           KEY_NULL
    },
    [2] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,           KEY_NULL
    },
    [3] = {
        KEY_NULL,		        KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [4] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
    [5] = {
        KEY_NULL,				KEY_NULL,				KEY_NULL,			KEY_NULL,	KEY_NULL,			KEY_NULL
    },
};
#endif
