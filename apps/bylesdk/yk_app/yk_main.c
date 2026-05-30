
/*******************************************************************************
 * yk :
*******************************************************************************/
#include "clock_cfg.h"
#include "system/includes.h"
#include "app_config.h"
#include "app_task.h"
#include "system/event.h"
#include "update.h"
#include "asm/includes.h"
#include "media/includes.h"
#include "asm/audio_src.h"
#include "audio_enc.h"
#include "audio_dec.h"
#include "app_main.h"
#include "audio_config.h"
#include "aec_user.h"
#include "avctp_user.h"
#include "debug.h"

#include "byle_kws_app.h"
#include "byle_include.h"

//------------------------------------------------------------------------------

#include "asm/irflt.h"
#include "yk_uart.h"

/*******************************************************************************
 * yk :
 ******************************************************************************/
#define 	TAG 		"\n--yk_main--> "

#define		PACKED 		__attribute__((packed))

/*******************************************************************************
 * yk : APP相关定义
 ******************************************************************************/
typedef enum {
    R_ERROR = -1,
    R_OK,
    R_VOL_MIN,
    R_VOL_MAX,
} RETURN;

typedef struct
{
    s8 isMute; // 是否关闭播报
    u8 wakeIdx;

	//普通唤醒 + 自定义唤醒流程（有主动退出等需求时）
	bool isWakeup;

} system_ctrl_t;

system_ctrl_t sysCtrl = {
	.isMute = 0,
	.wakeIdx = 0,

	.isWakeup = false,
};

//------------------------------函数声明----------------------------------------
#ifdef YK_ASR_MODE_EN
static void yk_asr_timer_del(void);
static void yk_asr_timer_update(u8 time_s);
static void yk_asr_goto_wakeup(u8 time_s);
static void yk_asr_goto_sleep(void);
static void yk_deal_asr_msg(u8 msg);
#endif

/*******************************************************************************
 * yk : 相关定义
*******************************************************************************/
#if 1

typedef struct
{
    const char 	*cmd;
    u8 			data[2];
} PACKED data_map_t;

static data_map_t data_map[] = {
	{ "welcome", 			{ 0x00, 0x00 }},	//
	{ "sleep", 				{ 0x00, 0x01 }},	//
	{ "wakeup", 			{ 0x00, 0x02 }},	//

	{ "fanOff",				{ 0x01, 0x00 }},	//	关闭风扇|关风扇@风扇已关闭
	{ "fanOff1",			{ 0x01, 0x00 }},	//	关机@风扇已关闭

	{ "fanOn",				{ 0x01, 0x01 }},	//	打开风扇|开风扇@风扇已打开
	{ "fanOn1",				{ 0x01, 0x01 }},	//	开机@风扇已打开

	{ "spd01",				{ 0x02, 0x00 }},	//	一档风@一挡风已打开
	{ "spd02",				{ 0x02, 0x01 }},	//	二挡风|两挡风@二挡风已打开
	{ "spd03",				{ 0x02, 0x02 }},	//	三挡风@三挡风已打开
	{ "spd04",				{ 0x02, 0x03 }},	//	四挡风@四挡风已打开
	{ "spd05",				{ 0x02, 0x04 }},	//	五挡风@五挡风已打开
	{ "spd06",				{ 0x02, 0x05 }},	//	六挡风@六挡风已打开
	{ "spd07",				{ 0x02, 0x06 }},	//	七挡风@七挡风已打开
	{ "spd08",				{ 0x02, 0x07 }},	//	八挡风@八挡风已打开
	{ "spd09",				{ 0x02, 0x08 }},	//	九挡风@九挡风已打开
	{ "spdUp",				{ 0x02, 0x0A }},	//	调大风量@风量已调大
	{ "spdDown",			{ 0x02, 0x0B }},	//	调小风量@风量已调小

	{ "swptOff",			{ 0x03, 0x00 }},	//	关闭左右摆头|关闭左右摇头@好的，左右摇头已关闭
	{ "swptOn",				{ 0x03, 0x01 }},	//	左右摆头|左右摇头|打开左右摆头|打开左右摇头@好的，左右摇头已打开

	{ "timerOff",			{ 0x04, 0x00 }},	//	取消定时|关闭定时@定时已取消
	{ "timer01h",			{ 0x04, 0x01 }},	//	定时一小时@好的，定时一小时
	{ "timer02h",			{ 0x04, 0x02 }},	//	定时二小时@好的，定时二小时
	{ "timer03h",			{ 0x04, 0x03 }},	//	定时三小时@好的，定时三小时
	{ "timer04h",			{ 0x04, 0x04 }},	//	定时四小时@好的，定时四小时
	{ "timer05h",			{ 0x04, 0x05 }},	//	定时五小时@好的，定时五小时
	{ "timer06h",			{ 0x04, 0x06 }},	//	定时六小时@好的，定时六小时
	{ "timer07h",			{ 0x04, 0x07 }},	//	定时七小时@好的，定时七小时
	{ "timer08h",			{ 0x04, 0x08 }},	//	定时八小时@好的，定时八小时
	{ "timer09h",			{ 0x04, 0x09 }},	//	定时九小时@好的，定时九小时

	{ "modeNorOn",			{ 0x05, 0x00 }},	//	强劲风@强劲风已打开
	{ "modeNorOff",			{ 0x05, 0x01 }},	//	关闭强劲风@强劲风已关闭
	{ "modeNatOn",			{ 0x05, 0x02 }},	//	自然风@自然风已打开
	{ "modeNatOff",			{ 0x05, 0x03 }},	//	关闭自然风@自然风已关闭
	{ "modeSlpOn",			{ 0x05, 0x04 }},	//	睡眠风@睡眠风已打开
	{ "modeSlpOff",			{ 0x05, 0x05 }},	//	关闭睡眠风@睡眠风已关闭

	{ "scrnOff",			{ 0x06, 0x00 }},	//	关闭显示@好的，显示已关闭
	{ "scrnOn",				{ 0x06, 0x01 }},	//	打开显示@好的，显示已打开

	{ "upDownOn",			{ 0x08, 0x00 }},	//	关闭上下摇头|关闭上下摆头@好的，上下摇头已关闭
	{ "upDownOff",			{ 0x08, 0x01 }},	//	上下摇头|上下摆头|打开上下摇头|打开上下摆头@好的，上下摇头已打开

	{ "quWenOn",			{ 0x09, 0x00 }},	//	关闭驱蚊@驱蚊已关闭
	{ "quWenOff",			{ 0x09, 0x01 }},	//	驱蚊|打开驱蚊@驱蚊已打开

	{ "ledOn",				{ 0x0A, 0x00 }},	//	关闭氛围灯@氛围灯已关闭
	{ "ledOff",				{ 0x0A, 0x01 }},	//	氛围灯|打开氛围灯@氛围灯已打开
};

static u8 * yk_get_data(const char *cmd)
{
	for(int i=0; i<sizeof(data_map)/sizeof(data_map[0]); i++) {
        if (0 == strcmp(data_map[i].cmd, cmd)) {
            return data_map[i].data;
        }
    }
	return NULL;
}

#endif

//------------------------------------------------------------------------
#if 1

typedef struct
{
	u8    	data[2];
	u8		tone_id;
} PACKED pcm_map_t;

static const pcm_map_t pcm_map[] = {
	{{ 0x01, 0x00 },	BYLE_KWS_IDEX_TONE_NUM_108 },	//	风扇已关闭
	{{ 0x01, 0x01 },	BYLE_KWS_IDEX_TONE_NUM_109 },	//	风扇已打开

	{{ 0x02, 0x00 },	BYLE_KWS_IDEX_TONE_NUM_110 },	//	一挡风已打开
	{{ 0x02, 0x01 },	BYLE_KWS_IDEX_TONE_NUM_111 },	//	二挡风已打开
	{{ 0x02, 0x02 },	BYLE_KWS_IDEX_TONE_NUM_112 },	//	三挡风已打开
	{{ 0x02, 0x03 },	BYLE_KWS_IDEX_TONE_NUM_113 },	//	四挡风已打开
	{{ 0x02, 0x04 },	BYLE_KWS_IDEX_TONE_NUM_114 },	//	五挡风已打开
	{{ 0x02, 0x05 },	BYLE_KWS_IDEX_TONE_NUM_115 },	//	六挡风已打开
	{{ 0x02, 0x06 },	BYLE_KWS_IDEX_TONE_NUM_116 },	//	七挡风已打开
	{{ 0x02, 0x07 },	BYLE_KWS_IDEX_TONE_NUM_117 },	//	八挡风已打开
	{{ 0x02, 0x08 },	BYLE_KWS_IDEX_TONE_NUM_118 },	//	九挡风已打开
	{{ 0x02, 0x0A },	BYLE_KWS_IDEX_TONE_NUM_119 },	//	风量已调大
	{{ 0x02, 0x0B },	BYLE_KWS_IDEX_TONE_NUM_120 },	//	风量已调小

	{{ 0x03, 0x00 },	BYLE_KWS_IDEX_TONE_NUM_121 },	//	好的，左右摇头已关闭
	{{ 0x03, 0x01 },	BYLE_KWS_IDEX_TONE_NUM_122 },	//	好的，左右摇头已打开

	{{ 0x04, 0x00 },	BYLE_KWS_IDEX_TONE_NUM_123 },	//	定时已取消
	{{ 0x04, 0x01 },	BYLE_KWS_IDEX_TONE_NUM_124 },	//	好的，定时一小时
	{{ 0x04, 0x02 },	BYLE_KWS_IDEX_TONE_NUM_125 },	//	好的，定时二小时
	{{ 0x04, 0x03 },	BYLE_KWS_IDEX_TONE_NUM_126 },	//	好的，定时三小时
	{{ 0x04, 0x04 },	BYLE_KWS_IDEX_TONE_NUM_127 },	//	好的，定时四小时
	{{ 0x04, 0x05 },	BYLE_KWS_IDEX_TONE_NUM_128 },	//	好的，定时五小时
	{{ 0x04, 0x06 },	BYLE_KWS_IDEX_TONE_NUM_129 },	//	好的，定时六小时
	{{ 0x04, 0x07 },	BYLE_KWS_IDEX_TONE_NUM_130 },	//	好的，定时七小时
	{{ 0x04, 0x08 },	BYLE_KWS_IDEX_TONE_NUM_131 },	//	好的，定时八小时
	{{ 0x04, 0x09 },	BYLE_KWS_IDEX_TONE_NUM_132 },	//	好的，定时九小时

	{{ 0x05, 0x00 },	BYLE_KWS_IDEX_TONE_NUM_133 },	//	强劲风已打开
	{{ 0x05, 0x01 },	BYLE_KWS_IDEX_TONE_NUM_134 },	//	强劲风已关闭
	{{ 0x05, 0x02 },	BYLE_KWS_IDEX_TONE_NUM_135 },	//	自然风已打开
	{{ 0x05, 0x03 },	BYLE_KWS_IDEX_TONE_NUM_136 },	//	自然风已关闭
	{{ 0x05, 0x04 },	BYLE_KWS_IDEX_TONE_NUM_137 },	//	睡眠风已打开
	{{ 0x05, 0x05 },	BYLE_KWS_IDEX_TONE_NUM_138 },	//	睡眠风已关闭

	{{ 0x06, 0x00 },	BYLE_KWS_IDEX_TONE_NUM_139 },	//	好的，显示已关闭
	{{ 0x06, 0x01 },	BYLE_KWS_IDEX_TONE_NUM_140 },	//	好的，显示已打开

	{{ 0x07, 0x00 },	BYLE_KWS_IDEX_TONE_NUM_700 },	//	滴,125ms~
	{{ 0x07, 0x01 },	BYLE_KWS_IDEX_TONE_NUM_701 },	//	滴,250ms~

	{{ 0x08, 0x00 },	BYLE_KWS_IDEX_TONE_NUM_141 },	//	好的，上下摇头已关闭
	{{ 0x08, 0x01 },	BYLE_KWS_IDEX_TONE_NUM_142 },	//	好的，上下摇头已打开

	{{ 0x09, 0x00 },	BYLE_KWS_IDEX_TONE_NUM_143 },	//	驱蚊已关闭
	{{ 0x09, 0x01 },	BYLE_KWS_IDEX_TONE_NUM_144 },	//	驱蚊已打开

	{{ 0x0A, 0x00 },	BYLE_KWS_IDEX_TONE_NUM_145 },	//	氛围灯已关闭
	{{ 0x0A, 0x01 },	BYLE_KWS_IDEX_TONE_NUM_146 },	//	氛围灯已打开
};

static u16 yk_get_pcm(u8 cmd, u8 data)
{
	for(int i=0; i<sizeof(pcm_map)/sizeof(pcm_map[0]); i++) {
        if (pcm_map[i].data[0] == cmd &&
            pcm_map[i].data[1] == data) {
            return pcm_map[i].tone_id;
        }
    }
	return BYLE_KWS_IDEX_TONE_NONE;
}

#endif

/*******************************************************************************
 * yk : 播报控制
*******************************************************************************/
//其他线程播报(非播报线程)用这个
static void yk_play_file_list(u8 play_type, const char* file_list, RETURN ret)
{
#if KWS_TONE_EN
	if(!sysCtrl.isMute) {
		switch(ret) {
		case R_OK:			user_play_file(play_type, file_list);break;
		case R_VOL_MAX:		user_play_file(YK_PLAY_RANDOM, LOCAL_TONE_MAX_VOLUME);break;
		case R_VOL_MIN:		user_play_file(YK_PLAY_RANDOM, LOCAL_TONE_MIN_VOLUME);break;
		default:break;
		}
	} else {
		//
	}
#endif
}
static void yk_play_file_id(u16 file_id, RETURN ret)
{
#if KWS_TONE_EN
	if(!sysCtrl.isMute) {
		switch(ret) {
		case R_OK:			user_play_id(file_id);break;
		case R_VOL_MAX:		user_play_file(YK_PLAY_RANDOM, LOCAL_TONE_MAX_VOLUME);break;
		case R_VOL_MIN:		user_play_file(YK_PLAY_RANDOM, LOCAL_TONE_MIN_VOLUME);break;
		default:break;
		}
	} else {
		//
	}
#endif
}
//------------------------------------------------------------------------------
//语音识别播报(播报线程内)用这个
static void yk_asr_play_list(u8 play_type, const char* file_list, RETURN ret)
{
#if KWS_TONE_EN
	if(!sysCtrl.isMute) {
		switch(ret) {
		case R_OK:			user_play_direct(play_type, file_list);break;
		case R_VOL_MAX:		user_play_direct(YK_PLAY_RANDOM, LOCAL_TONE_MAX_VOLUME);break;
		case R_VOL_MIN:		user_play_direct(YK_PLAY_RANDOM, LOCAL_TONE_MIN_VOLUME);break;
		default:break;
		}
	} else {
		//
	}
#endif
}

//------------------------------------------------------------------------------
#if KWS_TONE_EN
void yk_play_start_callback(void)
{
	printf(TAG"play start");

#ifdef YK_ASR_MODE_EN
	yk_asr_timer_update(BYLE_ASR_TIMEOUT);
#endif
}

void yk_play_end_callback(void)
{
	printf(TAG"play end");

#ifdef YK_ASR_MODE_EN
	yk_asr_timer_update(BYLE_ASR_TIMEOUT);
#endif
}
#endif

/*******************************************************************************
 * yk :  pwm指示灯（三种模式：常亮，闪烁，呼吸）
*******************************************************************************/
#ifdef YK_PWM_LED_EN
/*
 定时器pwm和io口固定搭配对应关系(见user_pwm.c)：
	timer0 - PA5
	timer1 - PC4	(timer1已用做系统定时器，一般不使用)
	timer2 - PB3
	timer3 - PB5
	timer4 - PA1
	timer5 - PA3|PB7
*/

#define LED_ON_LEVEL                (1)
#define LED_OFF_LEVEL               (0)

#define LED_PORT                    IO_PORTB_05 // 指示灯io
#define LED_PWM_FREQ                20000
#define LED_PWM_TIMER               BL_TIMER0
#define LED_PWM_OUTPUT_CHANNEL      USE_OUTPUT_CHANNEL_1

typedef enum {
	LED_MODE_NORMAL,
	LED_MODE_BREATH,
	LED_MODE_FLASH,
} LED_MODE;

typedef struct {
    bool isOn;				//
    u8 mode;    			//
    u16 ctrlTmr;			//
    u32 tick2ms;			//

    bool flashLoop;			// 是否循环闪烁
    u32 flashCnt;			// 非循环时，led闪烁次数计数
    u32 flashDelay;			// 闪烁控制延时(闪烁间隔，值越大，闪烁越慢)

    u8 fadeDir;				// 0-渐暗(fade out)，1-渐亮(fade in)
    u8 fadeBrightEn;		// 亮度渐变开启

    u8 brightSet;			// 目标亮度
    u8 brightCur;			// 当前亮度
} led_ctrl_t;

led_ctrl_t ledCtrl = {
    .isOn = false,
    .mode = LED_MODE_NORMAL,
    .ctrlTmr = 0,
    .tick2ms = 0,

    .flashLoop = false,
    .flashCnt = 0,
    .flashDelay = 80,

    .fadeDir = 0,
    .fadeBrightEn = 0,

    .brightSet = 0,
    .brightCur = 0,
};

//------------------------------------------------------------------------------
static void __led_bright_set(u8 bright)
{
    static int isPwmInited = 0;

    if (!isPwmInited) { //上电初始化pwm可能闪灯，等到实际调光时再初始化，避免上电闪烁
        isPwmInited = 1;
        user_pwm_init(LED_PORT, LED_PWM_TIMER, LED_PWM_OUTPUT_CHANNEL, LED_PWM_FREQ);
    }

    user_set_pwm_duty(LED_PWM_TIMER, ledCtrl.brightCur = bright);
}

static void __mode_normal(void)
{
	u8 tmpBright;

	if (ledCtrl.fadeBrightEn) {
        if (ledCtrl.brightSet > ledCtrl.brightCur) {
            tmpBright = ledCtrl.brightSet - ledCtrl.brightCur;
            if (tmpBright < 5) {
                ledCtrl.tick2ms = 4;
            } else if (tmpBright < 128) {
                ledCtrl.tick2ms = 2;
            } else {
                ledCtrl.tick2ms = 1;
          	}
            ledCtrl.brightCur++;
        } else if (ledCtrl.brightSet < ledCtrl.brightCur) {
            tmpBright = ledCtrl.brightCur - ledCtrl.brightSet;
            if (tmpBright < 5) {
                ledCtrl.tick2ms = 4;
            } else if (tmpBright < 128) {
                ledCtrl.tick2ms = 2;
            } else {
                ledCtrl.tick2ms = 1;
			}
            ledCtrl.brightCur--;
        } else {
            ledCtrl.brightCur = ledCtrl.brightSet;
            ledCtrl.fadeBrightEn = 0;
        }
        __led_bright_set(ledCtrl.brightCur);
    }
}
static void __mode_flash(void)
{
	if(ledCtrl.flashLoop) {//无线循环闪烁
		if (ledCtrl.tick2ms == 0) {
	  		ledCtrl.tick2ms = ledCtrl.flashDelay; //50
		   if (++ledCtrl.flashCnt % 2 == 0) {
                __led_bright_set(ledCtrl.brightSet<128 ? 128:ledCtrl.brightSet);
            } else {
                __led_bright_set(0);
            }
        }
    } else {//有限次数闪烁
		 if (ledCtrl.flashCnt) {
	        if (ledCtrl.tick2ms == 0) {
	            ledCtrl.tick2ms = ledCtrl.flashDelay; //80
	            ledCtrl.flashCnt--;
	            if (ledCtrl.flashCnt == 0) {
	                if (ledCtrl.isOn) {
	                    __led_bright_set(ledCtrl.brightSet);
	                } else {
	                    __led_bright_set(0);
	                }
					//ledCtrl.tick2ms = 500; // 闪烁完毕后，停顿约1s再执行下个灯状态
	            } else {
	                if (ledCtrl.flashCnt % 2 == 0) {
	                    __led_bright_set(ledCtrl.brightSet<128 ? 128:ledCtrl.brightSet);
	                } else {
	                    __led_bright_set(0);
	                }
	            }
	        }
	    }
    }
}
static void __mode_breath(void)
{
   if (ledCtrl.tick2ms == 0) {
        ledCtrl.tick2ms = 14;
        if (ledCtrl.fadeDir == 1) {//渐亮
            if (ledCtrl.brightCur > 250) {
                ledCtrl.fadeDir = 0;
            } else if (ledCtrl.brightCur < 15) {
                ledCtrl.brightCur++;
            } else if (ledCtrl.brightCur < 50) {
                ledCtrl.brightCur += 2;
            } else if (ledCtrl.brightCur < 250) {
                ledCtrl.brightCur += 5;
            } else {
                ledCtrl.brightCur++;
            }

            if (ledCtrl.brightCur < 1) {
                ledCtrl.brightCur = 1;
            }

        } else if (ledCtrl.fadeDir == 0) {//渐暗
            if (ledCtrl.brightCur == 0) {
                ledCtrl.fadeDir = 1;
            } else if (ledCtrl.brightCur < 15) {
                ledCtrl.brightCur--;
            } else if (ledCtrl.brightCur < 50) {
                ledCtrl.brightCur -= 2;
            } else {
                ledCtrl.brightCur -= 5;
            }
        } else {
            ledCtrl.fadeDir = 0;
        }
        __led_bright_set(ledCtrl.brightCur);
    }
}
static void __led_ctrl_timer_loop(void *p)
{
    if (ledCtrl.tick2ms) {
        ledCtrl.tick2ms--;
    }

    switch(ledCtrl.mode) {
    case LED_MODE_NORMAL:// 普通
    	__mode_normal();
    	break;

	case LED_MODE_FLASH:// 闪烁
		__mode_flash();
	    break;

	case LED_MODE_BREATH:// 呼吸
		__mode_breath();
	    break;
    }
}
static void yk_led_flash(int cnt, u32 delay)//cnt<=0,无限循环,cnt>0,闪烁cnt下; delay默认填0, 无限闪烁60，有限闪烁80;
{
	ledCtrl.mode = LED_MODE_FLASH;
	ledCtrl.flashDelay = delay;
	if(cnt>0) {
		ledCtrl.flashLoop = false;
		ledCtrl.flashCnt = 2 * cnt + 1;
		if(!ledCtrl.flashDelay) {
			ledCtrl.flashDelay = 80;
		}
	} else {
		ledCtrl.isOn = true;//无限循环时才设置为开灯状态
		ledCtrl.flashLoop = true;
		ledCtrl.flashCnt = 0;
		if(!ledCtrl.flashDelay) {
			ledCtrl.flashDelay = 60;
		}
	}

    ledCtrl.tick2ms = 4;
}
static void yk_led_breath(void)
{
	ledCtrl.isOn = true;//
	ledCtrl.mode = LED_MODE_BREATH;
	ledCtrl.fadeDir = 0;//进入呼吸先灭再开始
	ledCtrl.tick2ms = 0;
}
static void yk_led_onoff(bool onoff, bool fadeEn)
{
	ledCtrl.isOn = onoff;
	ledCtrl.mode = LED_MODE_NORMAL;
	ledCtrl.fadeBrightEn = fadeEn;

    if (onoff) {
    	if(fadeEn) {
			ledCtrl.brightSet = 255;
        } else {
			__led_bright_set(ledCtrl.brightSet = ledCtrl.brightCur = 255);
        }
    } else {
        if(fadeEn) {
			ledCtrl.brightSet = 0;
        } else {
			__led_bright_set(ledCtrl.brightSet = ledCtrl.brightCur = 0);
        }
    }
}
static void yk_led_init(void)
{
    gpio_set_die(LED_PORT, 0);
    gpio_set_direction(LED_PORT, 0);
    gpio_set_pull_down(LED_PORT, 0);
    gpio_set_pull_up(LED_PORT, 0);
    gpio_write(LED_PORT, LED_OFF_LEVEL);

//    PWMTimerPreInt(LED_PWM_TIMER, LED_PWM_FREQ, LED_OFF_LEVEL);

    ledCtrl.ctrlTmr = sys_hi_timer_add(NULL, __led_ctrl_timer_loop, 2);
}
static void yk_led_deinit(void)
{
    yk_led_onoff(false, false);
	if(ledCtrl.ctrlTmr) {
		sys_hi_timer_del(ledCtrl.ctrlTmr);
	}
    ledCtrl.ctrlTmr = 0;
}

#endif

/*******************************************************************************
 * yk : 交流灯头
*******************************************************************************/
#ifdef YK_AC_LAMP_EN

//(可控硅G极)控制IO及触发电平定义
#define	TRIAC_GPIO				IO_PORTC_05
#define TRIAC_ON				(0)				//可控硅G极触发电平(拉低触发)
#define TRIAC_OFF				(1)				//可控硅G极空闲电平
#define TRIAC_TRIGGER_PULSE  	(150)			//可控硅触发脉冲时长，us
//------------------------------------------------------------------------------
//定时器参数：
#define	LAMP_TIMER_REG			BL_TIMER0
#define	LAMP_TIMER_IRQ			IRQ_TIME0_IDX
#define	LAMP_TIMER_CLK			(64000000)		//即clk_get("lsb")
#define	LAMP_TIMER_PRD			(50)			//定时周期，us

//(半周10ms)过零点延迟打开时间，第1个10000(刚好在零点)的没用, 单位：us
// 注：导通角 = 360°-2*过零点延时 = 360°-2*180*(半周期延时时间/半周期总时长)
//			  = 360°-2*180*(zeroDelay/10000)
static u32 zeroDelay[] = {10000, 5800, 5100, 4300, 2500};//灭-->最亮（值根据实际调整）
#define BRI_IDX_MAX 			(sizeof(zeroDelay)/sizeof(zeroDelay[0]) - 1)
#define BRI_IDX_MIN 			(1)
#define BRI_IDX_MID 			((BRI_IDX_MAX + BRI_IDX_MIN)/2)
#define BRI_IDX_DEF				BRI_IDX_MAX	//默认亮度索引

//------------------------------
typedef struct{
    bool	isOn;				//是否开灯
	u8		briIdxSet;			//台灯目标状态；0-关灯，1~N-亮度1~N
	u8		briIdxSta;			//台灯当前状态

	u32 	delayTick;			//用于过零点触发可控硅导通脉冲
} yk_lamp_ctrl_t;

yk_lamp_ctrl_t lampCtrl = {
	.isOn = false,
	.briIdxSet = 0,
	.briIdxSta = 0,

	.delayTick = 0,
};

//------------------------------------------------------------------------------
___interrupt static void __lamp_ctrl_timer_isr(void *p)
{
	//清中断
	LAMP_TIMER_REG->CON |= BIT(14);

	if(lampCtrl.briIdxSta) { //亮度不为0(开灯时)
		lampCtrl.delayTick++;

		//延时时间到，给可控硅一个脉冲触发导通（可控硅导通后，直到下个过零点才会自动关断，直接关闭无作用）
		if(lampCtrl.delayTick==(zeroDelay[lampCtrl.briIdxSta] / LAMP_TIMER_PRD)) {
			gpio_write(TRIAC_GPIO, TRIAC_ON);

		//脉冲时间TRIAC_TRIGGER_PULSE_US到
		} else if(lampCtrl.delayTick==((zeroDelay[lampCtrl.briIdxSta] + TRIAC_TRIGGER_PULSE)/LAMP_TIMER_PRD)) {
			gpio_write(TRIAC_GPIO, TRIAC_OFF);
		}
	}
}

static void __lamp_set_bright(u8 briIdx)
{
	lampCtrl.briIdxSta = briIdx;

	if(briIdx==0) {
		gpio_write(TRIAC_GPIO, TRIAC_OFF);
	}
}

//------------------------------------------------------------------------------
static void yk_lamp_on(void)
{
	if(lampCtrl.isOn) {
		return;
	}
	lampCtrl.isOn = true;
	if(lampCtrl.briIdxSet==0) {
		lampCtrl.briIdxSet = BRI_IDX_DEF;
	}

	__lamp_set_bright(lampCtrl.briIdxSet);
	printf(TAG"lamp on, bri_idx = %d\n", lampCtrl.briIdxSet);
}
static void yk_lamp_off(void)
{
	lampCtrl.isOn = false;
	__lamp_set_bright(0);

	printf(TAG"lamp off");
}
static void yk_lamp_bright_set(u8 briIdx)
{
	if(lampCtrl.isOn) {
		return;
	}
	__lamp_set_bright(lampCtrl.briIdxSet = briIdx);
	printf(TAG"bri set, bri_idx = %d\n", lampCtrl.briIdxSet);
}
static void yk_lamp_bright_up(void)
{
	if(lampCtrl.isOn) {
		return;
	}
	if(++lampCtrl.briIdxSet > BRI_IDX_MAX) {
		lampCtrl.briIdxSet = BRI_IDX_MAX;
	}
	__lamp_set_bright(lampCtrl.briIdxSet);
	printf(TAG"bri up, bri_idx = %d\n", lampCtrl.briIdxSet);
}
static void yk_lamp_bright_down(void)
{
	if(lampCtrl.isOn) {
		return;
	}
	if(--lampCtrl.briIdxSet < BRI_IDX_MIN) {
		lampCtrl.briIdxSet = BRI_IDX_MIN;
	}
	__lamp_set_bright(lampCtrl.briIdxSet);
	printf(TAG"bri down, bri_idx = %d\n", lampCtrl.briIdxSet);
}
static void yk_lamp_init(void)
{
	//io初始化
	gpio_set_die(TRIAC_GPIO, 1);
	gpio_set_pull_up(TRIAC_GPIO, 0);
	gpio_set_pull_down(TRIAC_GPIO, 0);
	gpio_set_direction(TRIAC_GPIO, 0);
	gpio_write(TRIAC_GPIO, TRIAC_OFF);

	//定时器初始化
	LAMP_TIMER_REG->CON = BIT(14);
	LAMP_TIMER_REG->CON |= (0b00)<<2;	//时钟源：lsb
	LAMP_TIMER_REG->CON |= (0b0001)<<4;	//分频：4
    LAMP_TIMER_REG->CNT = 0;
    LAMP_TIMER_REG->PRD = LAMP_TIMER_CLK / (4 * 1000000L) * LAMP_TIMER_PRD;
	request_irq(LAMP_TIMER_IRQ, 5, __lamp_ctrl_timer_isr, 0);

	LAMP_TIMER_REG->CON |= BIT(0); 	//启动定时器

	printf(TAG"yk AC lamp init ok\n");
}

#endif

/*******************************************************************************
 * yk :  MCU串口收发
*******************************************************************************/
#ifdef YK_MCU_COM_EN

typedef struct
{
    u8 head;
    u8 cmd;
    u8 data;
    u8 check;
} PACKED yk_mcu_packet_t;

#define USER_TX_HEAD		(0xAA)
//#define USER_TX_CMD  		(0x01)

#define USER_RX_HEAD     	(0xAA)
//#define USER_RX_CMD      	(0x01)

/*-------------------------------串口发送-------------------------------------*/
static void yk_mcu_send_asr_result(const char *cmd)
{
	u8 *pData = yk_get_data(cmd);

	if(pData) {
		yk_mcu_packet_t p = {
			.head 	= USER_TX_HEAD,
			.cmd 	= pData[0],
			.data 	= pData[1],
			.check 	= p.head + p.cmd + p.data,
		};
		user_uart0_send((u8 *)&p, sizeof(p));
	}
}

/*-------------------------------串口接收-------------------------------------*/
#ifdef YK_MCU_RX_EN

typedef enum {
    STEP_HEAD,
    STEP_CMD,
    STEP_DATA,
    STEP_CHECK,
} YK_MCU_RX_STATE;

static bool yk_mcu_uart_rcv_timeout(void)
{
	static u32 last_time;
	u32 now_time;
	u32 timeout;

	extern u32 timer_get_ms(void);
	now_time = timer_get_ms();
	timeout = (now_time - last_time);
	last_time = now_time;

	return (timeout > 500);
}

static void yk_mcu_uart_deal_pkg(yk_mcu_packet_t  *p)
{
	printf(TAG"mcu uart rcv!");

	//------------------------
	u16 tone_id = yk_get_pcm(p->cmd, p->data);
	if(tone_id < BYLE_KWS_IDEX_TONE_NONE) {
		yk_play_file_id(tone_id, R_OK);
	}
}

static void yk_mcu_uart_rcv_char(u8 r_char)
{
	static yk_mcu_packet_t  p = {0};
	static u8 step = STEP_HEAD;
    u8 check8;

    if(yk_mcu_uart_rcv_timeout()) {
    	step = STEP_HEAD;
    }

    switch(step) {
    case STEP_HEAD:
        if(r_char == USER_RX_HEAD) {
            p.head = r_char;
            step = STEP_CMD;
        } else {
            step = STEP_HEAD;
      	}
        break;

    case STEP_CMD:
		p.cmd = r_char;
  		step = STEP_DATA;
        break;

    case STEP_DATA:
       	p.data = r_char;
		step = STEP_CHECK;
        break;

	case STEP_CHECK:
		check8 = p.head + p.cmd + p.data;
		if(check8 == r_char) {
			p.check = r_char;
			yk_mcu_uart_deal_pkg(&p);
		} else {
			printf(TAG"check fail. (r_check, c_check)=(0x%02X, 0x%02X)", r_char, check8);
		}
		step = STEP_HEAD;
		break;

    default:
        step = STEP_HEAD;
        break;
    }
}

#endif

/*-------------------------------初始化---------------------------------------*/
static void yk_mcu_uart_init(void)
{
#ifdef YK_MCU_RX_EN
	user_uart0_init(yk_mcu_uart_rcv_char);
#else
	user_uart0_init(NULL);
#endif

	printf(TAG"yk mcu uart init ok\n");
}

#endif

/*******************************************************************************
 * yk : IO按键输入
*******************************************************************************/
#ifdef YK_IO_KEY_EN

//按键参数
#define	KEY_IDLE_VALUE			(1)				// 按键空闲(按键释放)电平
#define KEY_SCAN_TIME_MS		(10)			// 按键扫描间隔,ms
#define KEY_SHORT_TIME_MS		(20)			// 按键按下时间,ms
#define KEY_LONG_TIME_MS		(1500)			// 按键长按时间,ms
#define KEY_KEEP_TIME_MS		(500)			// 按键长按保持时间,ms
#define KEY_RELEASE_TIME_MS		(40)			// 按键释放时间,ms

//按键定义
#define IO_KEY_PWR				IO_PORTC_04
#define	IO_KEY_UP				IO_PORTC_05
#define IO_KEY_CHG				IO_PORTB_05
#define	IO_KEY_DWN				IO_PORTB_04

static const u32 key_list[] = {
	IO_KEY_PWR,
//	IO_KEY_UP,
//	IO_KEY_CHG,
//	IO_KEY_DWN,
};

//按键数量
#define KEY_NUM		(sizeof(key_list)/sizeof(key_list[0]))

//按键动作
typedef enum {
    CLICK_NULL,  // 无效
    CLICK_DOWN,  // 按下
    CLICK_SHORT, // 短按
    CLICK_LONG,  // 长按
    CLICK_KEEP,  // 保持
    CLICK_UP,    // 抬起
} CLICK_TYPE;

typedef struct {
	u32 		gpio;
	int 		lastVal;			//上次采样值
	bool		rcvFalling;			//接收到下降沿
	bool		rcvRaising;			//接收到上升沿
	u32			lowTick;			//按键按下时长计数
	u32			highTick;			//按键抬起时长计数
	CLICK_TYPE	click;				//按键操作类型
} key_info_t;

typedef struct {
	u16				scanTmr;		//按键扫描定时器
	key_info_t		keyInfo[KEY_NUM];
} yk_key_ctrl_t;

yk_key_ctrl_t keyCtrl = {
	.scanTmr = 0,
	.keyInfo = {0},
};

//------------------------------------------------------------------------------
//按键扫描
static void yk_io_key_scan_single(key_info_t *keyInfo)
{
	int key_val = gpio_read(keyInfo->gpio);

	if(keyInfo->lastVal==1 && key_val==0) { //下降沿
		keyInfo->rcvFalling = true;
		keyInfo->rcvRaising = false;
		keyInfo->lowTick = 0;
	} else if(keyInfo->lastVal==0 && key_val==1) { //上升沿
		keyInfo->rcvFalling = false;
		keyInfo->rcvRaising = true;
		keyInfo->highTick = 0;
	} else {

	#if (KEY_IDLE_VALUE==1)//按键低电平有效
		bool isPressDown = keyInfo->rcvFalling;
		bool isPressUp = keyInfo->rcvRaising;
		u32 *downTick = &keyInfo->lowTick;
		u32 *upTick = &keyInfo->highTick;
	#else//按键高电平有效
		bool isPressDown = keyInfo->rcvRaising;
		bool isPressUp = keyInfo->rcvFalling;
		u32 *downTick = &keyInfo->highTick;
		u32 *upTick = &keyInfo->lowTick;
	#endif

		if(isPressDown) { //当前按下时
			(*downTick)++;
			if(*downTick == (KEY_SHORT_TIME_MS/KEY_SCAN_TIME_MS)) { //按下
				if(keyInfo->click == CLICK_NULL) {//确认没有按下才发按下消息
					keyInfo->click = CLICK_DOWN;
					os_taskq_post_event("yk_msg", 3, YK_MSG_IO_KEY, keyInfo->gpio, keyInfo->click);
				}
			} else if(*downTick == (KEY_LONG_TIME_MS/KEY_SCAN_TIME_MS)) { //长按
				if(keyInfo->click != CLICK_NULL) {
					keyInfo->click = CLICK_LONG;
					os_taskq_post_event("yk_msg", 3, YK_MSG_IO_KEY, keyInfo->gpio, keyInfo->click);
				}
			} else if(*downTick > (KEY_LONG_TIME_MS/KEY_SCAN_TIME_MS)) { //保持
				if((*downTick - (KEY_LONG_TIME_MS/KEY_SCAN_TIME_MS))%(KEY_KEEP_TIME_MS/KEY_SCAN_TIME_MS)==0) {
					if(keyInfo->click != CLICK_NULL) {
						keyInfo->click = CLICK_KEEP;
						os_taskq_post_event("yk_msg", 3, YK_MSG_IO_KEY, keyInfo->gpio, keyInfo->click);
					}
				}
			}
		} else if(isPressUp) { //当前抬起时
			(*upTick)++;
			if(*upTick == (KEY_RELEASE_TIME_MS/KEY_SCAN_TIME_MS)) { //抬起
				if(keyInfo->click != CLICK_NULL) {//确定按下过时，才发送抬起消息

					#if 0
					keyInfo->click = CLICK_UP;
					os_taskq_post_event("yk_msg", 3, YK_MSG_IO_KEY, keyInfo->gpio, keyInfo->click);
					#else
					if(*downTick < (KEY_LONG_TIME_MS/KEY_SCAN_TIME_MS)) {
						keyInfo->click = CLICK_SHORT;
						os_taskq_post_event("yk_msg", 3, YK_MSG_IO_KEY, keyInfo->gpio, keyInfo->click);
					}
					#endif
				}

				keyInfo->click = CLICK_NULL;
				keyInfo->rcvFalling = false;
				keyInfo->rcvRaising = false;
			}
		}
	}

	keyInfo->lastVal = key_val;
}

static void yk_io_key_scan_process(void *p)
{
	for(int i=0; i<KEY_NUM; i++) {
		yk_io_key_scan_single(&keyCtrl.keyInfo[i]);
	}
}

static void yk_io_key_init(void)
{
	for(int i=0; i<KEY_NUM; i++) {
		keyCtrl.keyInfo[i].gpio = key_list[i],
		keyCtrl.keyInfo[i].lastVal = -1;	// KEY_IDLE_VALUE,
		keyCtrl.keyInfo[i].rcvFalling = 0,
		keyCtrl.keyInfo[i].rcvRaising = 0,
		keyCtrl.keyInfo[i].lowTick = 0,
		keyCtrl.keyInfo[i].highTick = 0,
		keyCtrl.keyInfo[i].click = CLICK_NULL,

		gpio_set_die(keyCtrl.keyInfo[i].gpio, 1);
	    gpio_set_direction(keyCtrl.keyInfo[i].gpio, 1);
	#if (KEY_IDLE_VALUE==1)//按键低电平有效
	    gpio_set_pull_up(keyCtrl.keyInfo[i].gpio, 1);
	    gpio_set_pull_down(keyCtrl.keyInfo[i].gpio, 0);
	#else
		gpio_set_pull_up(keyCtrl.keyInfo[i].gpio, 0);
	    gpio_set_pull_down(keyCtrl.keyInfo[i].gpio, 1);
	#endif
	}

	keyCtrl.scanTmr = sys_hi_timer_add(NULL, yk_io_key_scan_process, KEY_SCAN_TIME_MS);

	printf(TAG"yk key init ok\n");
}

//------------------------------------------------------------------------------
static void yk_deal_io_key_msg(u32 gpio, u8 clickType)
{
	printf(TAG"keyIo,clickType = 0x%08X, 0x%02X", gpio, clickType);

	if(gpio == IO_KEY_PWR) {

	}
}

#endif

/*******************************************************************************
 * yk : ADC按键输入
*******************************************************************************/
#ifdef YK_ADC_KEY_EN

#define	ADC_KEY_CHNL			AD_CH_PC4
#define	ADC_KEY_GPIO			IO_PORTC_04

typedef enum {
    KEY_IDX_NULL = -1,
    KEY_IDX_PWR,
    KEY_IDX_SPD,
    KEY_IDX_TMR,
    KEY_IDX_SCN,

    KEY_NUM,
} KEY_TYPE;

typedef enum {
    CLICK_NULL,  // 无效
    CLICK_DOWN,  // 按下
    CLICK_SHORT, // 短按
    CLICK_LONG,  // 长按
    CLICK_KEEP,  // 保持
    CLICK_UP,    // 抬起
} CLICK_TYPE;

typedef	struct {
	u32					lowTick;			//按键按下时长计数
	u32					highTick;			//按键抬起时长计数

	KEY_TYPE			tmp;				//暂存按键
	KEY_TYPE			keyIdx;				//当前操作按键类型
	CLICK_TYPE			click;				//按下操作类型
} adc_key_t;

adc_key_t adcKeyCtrl = {
	.lowTick = 0,
	.highTick = 0,
	.tmp = KEY_IDX_NULL,
	.keyIdx = KEY_IDX_NULL,
	.click = CLICK_NULL,
};

static void adc_key_down(KEY_TYPE keyIdx)//按键按下处理逻辑
{
	if(adcKeyCtrl.tmp == KEY_IDX_NULL) {//高电平(KEY_NULL)->低电平(KEYx)，即按下时刻
		adcKeyCtrl.tmp = keyIdx;
		adcKeyCtrl.lowTick = 0;
	} else { //已按下
		if(adcKeyCtrl.tmp == keyIdx) { //是同一个按键按下，按下时间计数累加
			if(adcKeyCtrl.lowTick == 2) {
				adcKeyCtrl.keyIdx = keyIdx;//按下稳定，记录当前的按键类型
				adcKeyCtrl.click = CLICK_DOWN;
				os_taskq_post_event("yk_msg", 3, YK_MSG_ADC_KEY, adcKeyCtrl.keyIdx, adcKeyCtrl.click);
			}
		} else {
			//按下其他按键不处理
		}
	}
}

static void adc_key_up(void)//按键抬起处理逻辑
{
	if(adcKeyCtrl.tmp != KEY_IDX_NULL) {//低电平(KEYx)->高电平(KEY_NULL)，即抬起时刻
		adcKeyCtrl.tmp = KEY_IDX_NULL;//清除记录
		adcKeyCtrl.highTick = 0;//高电平计数清零
	} else {//已抬起
		if(adcKeyCtrl.highTick == 1) {//抬起时间达到10ms
			adcKeyCtrl.tmp = KEY_IDX_NULL;
			adcKeyCtrl.keyIdx = KEY_IDX_NULL;
		}
	}
}

static void yk_adc_key_scan_process(void *p)
{
	u32 volt = adc_get_voltage(ADC_KEY_CHNL);		//电压采样值,mv

	if(volt<3030) {	//按下时
		adcKeyCtrl.lowTick++;//低电平时间计数
		printf("\n%d",volt);
		if(volt<850) 						adc_key_down(KEY_IDX_PWR);		//按键(0Ω)
		else if(volt>=850 && volt<1840) 	adc_key_down(KEY_IDX_SPD);  	//按键(24kΩ)
		else if(volt>=1840 && volt<2140) 	adc_key_down(KEY_IDX_TMR); 		//按键(33kΩ)
		else if(volt>=2140 && volt<3030) 	adc_key_down(KEY_IDX_SCN); 		//按键(51kΩ)
	} else { //抬起时(3.3v)
		adcKeyCtrl.highTick++;//高电平时间计数
		adc_key_up();
	}
}

static void yk_adc_key_init(void)
{
	//IO口设置模拟输入
	gpio_set_die(ADC_KEY_GPIO, 0);
	gpio_set_direction(ADC_KEY_GPIO, 1);
	gpio_set_pull_up(ADC_KEY_GPIO, 0);
	gpio_set_pull_down(ADC_KEY_GPIO, 0);

	//添加对应ADC通道
	adc_add_sample_ch(ADC_KEY_CHNL);

	sys_hi_timer_add(NULL, yk_adc_key_scan_process, 20);
}

//------------------------------------------------------------------------------
static void yk_deal_adc_key_msg(u8 keyIdx, u8 clickType)
{
	printf(TAG"keyIdx,clickType  = 0x%02X, 0x%02X", keyIdx, clickType);

}

#endif

/*******************************************************************************
 * yk :  IO接收
*******************************************************************************/
#ifdef YK_IO_RCV_EN
/*
* 帧格式：帧头 + 数据（8Bit）+ 帧尾
* 符号定义示例：
*	帧头：8msH + 4msL
*	bit1: 3msH + 1msL
*	bit0: 1msH + 3msL
*	帧尾：1msH (+1msL)
*/

#define RCV_GPIO     			IO_PORTC_04//IO_PORTC_04
//------------------------------------------------------------------------------
//定时器参数：
#define RCV_TIMER          		TIMER5
#define RCV_TIMER_IRQ 			IRQ_TIME5_IDX
#define RCV_TIMER_REG   		BL_TIMER5
#define	RCV_TIMER_CLK			12000000	//yk:选择使用timer5，其输入信号选择pll12m
#define TICK_1US				(RCV_TIMER_CLK / (4 * 1000000))	//(定时器输入4分频，初始化时设置)

//符号参数：
#define RCV_LSB					(0)				//低位先接收
#define RCV_MSB					(1)				//高位先接收

#define	RCV_IDLE_LEVEL			(0)				//空闲电平: 0~1
#define RCV_T0_LEVEL			(1)				//BIT符号第一段电平
#define RCV_T1_LEVEL			(0)				//BIT符号第二段电平
#define RCV_BIT_LEN				(16)				//接收bit数量(不含帧头帧尾)
#define RCV_FIRST				RCV_MSB			//接收顺序，需和发送相同

// 帧头符号定义
#define RX_HEAD_T0				(8000 * TICK_1US)
#define RX_HEAD_T1				(4000 * TICK_1US)
// bit0符号定义
#define RX_BIT0_T0				(1000 * TICK_1US)
#define RX_BIT0_T1				(3000 * TICK_1US)
// bit1符号定义
#define RX_BIT1_T0				(3000 * TICK_1US)
#define RX_BIT1_T1				(1000 * TICK_1US)
// 符号误差定义
#define RX_ERR_T 				(400 * TICK_1US)
// 接收超时
#define	IO_RCV_TIMEOUT			(40 / 2)		//以2ms一次计数，根据接收帧总时长定义大小

//------------------------------
typedef	struct {
	bool		rcvSync;			//是否接收到同步头
	bool		rcvStartEnd;		//是否接收到符号起始边沿(两个符号，起始和结束边沿是一个)
	bool		rcvMiddle;			//是否接收到符号半边沿
	u32			rcvTmrCnt;			//io接收超时计数
} yk_io_rcv_t;

yk_io_rcv_t	ioRcv = {
	.rcvSync = false,
	.rcvStartEnd = false,
	.rcvMiddle = false,
	.rcvTmrCnt = 0,
};

//------------------------------
#ifndef YK_AC_LAMP_EN	//交流灯头不需要
static void _io_recv_timeout(void *p)
{
	if(ioRcv.rcvTmrCnt) {
		if(--ioRcv.rcvTmrCnt==0) {
			ioRcv.rcvSync = false;
			ioRcv.rcvMiddle = false;
			ioRcv.rcvStartEnd = false;
		}
	}
}
#endif

static void _io_recv_process(bool isRising, u32 catchTick)
{
#ifndef YK_AC_LAMP_EN

	static u32 	tick0;	//符号第1段计数
	static u32 	tick1;	//符号第2段计数
	static u8	bCnt;	//发送bit计数
	static u32 	tData;	//接收数据缓存

	#if (RCV_T0_LEVEL==1)	//高+低符号：上升沿为符号结束，上升沿判断
	bool isSymbolEnd = isRising;
	#else					//低+高符号：下降沿为符号结束，下降沿判断
	bool isSymbolEnd = !isRising;
	#endif

	if(!isSymbolEnd) {//符号半边沿(第1段边沿)
		ioRcv.rcvMiddle = true;
		if(ioRcv.rcvStartEnd) {
			tick0 = catchTick;
			ioRcv.rcvStartEnd = false;
		} else {
			tick0 = 0;
		}
	} else {//符号起始or结束边沿(第2段边沿)
		ioRcv.rcvStartEnd = true;
		if(ioRcv.rcvMiddle) {
			tick1 = catchTick;
			ioRcv.rcvMiddle = false;
		} else {
			tick1 = 0;
		}

		if(!ioRcv.rcvSync) { //未接收到同步头时，只接收同步头
			if(tick0>=(RX_HEAD_T0 - 3 * RX_ERR_T) && tick0<=(RX_HEAD_T0 + 3 * RX_ERR_T) &&
				tick1>=(RX_HEAD_T1 - 3 * RX_ERR_T) && tick1<=(RX_HEAD_T1 + 3 * RX_ERR_T)) {
				ioRcv.rcvSync = true;
				tData = 0;
				bCnt = 0;
				ioRcv.rcvTmrCnt = IO_RCV_TIMEOUT;//重置接收超时计数器
			}
		} else {
			if(tick0>=(RX_BIT0_T0 - RX_ERR_T) && tick0<=(RX_BIT0_T0 + RX_ERR_T) &&
				tick1>=(RX_BIT0_T1 - RX_ERR_T) && tick1<=(RX_BIT0_T1 + RX_ERR_T)) { //数据比特0
				#if RCV_FIRST==RCV_MSB
				tData <<= 1;
				#else
				tData >>= 1;
				tData &= ~0x80000000;
				#endif
				bCnt++;
				ioRcv.rcvTmrCnt = IO_RCV_TIMEOUT;//重置接收超时计数器
			} else if(tick0>=(RX_BIT1_T0 - RX_ERR_T) && tick0<=(RX_BIT1_T0 + RX_ERR_T) &&
				tick1>=(RX_BIT1_T1 - RX_ERR_T) && tick1<=(RX_BIT1_T1 + RX_ERR_T)) { //数据比特1
				#if RCV_FIRST==RCV_MSB
				tData <<= 1;
				tData |= 0x00000001;
				#else
				tData >>= 1;
				tData |= 0x80000000;
				#endif
				bCnt++;
				ioRcv.rcvTmrCnt = IO_RCV_TIMEOUT;//重置接收超时计数器
			} else { //非法数据
				printf(TAG"x");
			}

			if(bCnt == RCV_BIT_LEN) { //已经接收完毕
				ioRcv.rcvTmrCnt = 0;	//停止接收超时定时
				#if RCV_FIRST==RCV_LSB//lsb情况，把数据移位到最右端
				tData >>=(32-RCV_BIT_LEN);
				#endif
				os_taskq_post_event("yk_msg", 2, YK_MSG_IO, tData);
				ioRcv.rcvSync = false;
				ioRcv.rcvMiddle = false;
				ioRcv.rcvStartEnd = false;
			}
		}
	}

#else

	//过零点，移相开始一个控制周期
	if(lampCtrl.briIdxSta) {
		lampCtrl.delayTick = 0;
	}

#endif
}

___interrupt static void _io_catch_isr(void)
{
	bool isRising;

    RCV_TIMER_REG->CON |= BIT(14);				//清中断
    u32 bCap1 = RCV_TIMER_REG->PRD;  			//上次中断到这次的计数值(16bit长度,定时器输入12m,4分频,每微秒3个计数值,最长捕获65536/3=21845us=21ms)
    RCV_TIMER_REG->CNT = 0;						//清除计数值
	if((RCV_TIMER_REG->CON & 0x03) == 0b10) {	//当前上升沿捕获，切换为下降沿捕获
		isRising = true;
		RCV_TIMER_REG->CON &= ~0x00000003;
		RCV_TIMER_REG->CON |= (0b11 << 0);
	} else {									//当前下降沿捕获，切换为上升沿捕获
		isRising = false;
		RCV_TIMER_REG->CON &= ~0x00000003;
		RCV_TIMER_REG->CON |= (0b10 << 0);
	}

	_io_recv_process(isRising, bCap1);			//捕获数据处理
}

static void yk_io_recv_init(void)
{
    //IO口配置(开启红外滤波)
    gpio_irflt_in(RCV_GPIO);
    gpio_set_direction(RCV_GPIO, 1);
    gpio_set_die(RCV_GPIO, 1);
    gpio_set_pull_up(RCV_GPIO, 0);
    gpio_set_pull_down(RCV_GPIO, 0);

	//IO口红外信号滤波
	BL_IR->RFLT_CON = 0;
    /* BL_IR->RFLT_CON |= BIT(7);			//256 div */
    /* BL_IR->RFLT_CON |= BIT(3);			//osc 24m */
    BL_IR->RFLT_CON |= BIT(7) | BIT(4);		//512 div
    BL_IR->RFLT_CON |= BIT(3) | BIT(2);		//PLL_48m（兼容省晶振）
    BL_IR->RFLT_CON |= BIT(0);				//irflt enable
    SFR(BL_IOMAP->CON0, 5, 3, RCV_TIMER);	//irflt.h，红外滤波后信号输入到RCV_TIMER

    //红外接收定时器配置
    BL_IOMAP->CON0 |= BIT(21);									//选择了timer5，IO信号(里面的pll12M)作为timer的clk
    RCV_TIMER_REG->CON = BIT(14);								//清中断
    RCV_TIMER_REG->CON |= (0b01 << 2);                			//选择IO信号源(选pll12M)
    RCV_TIMER_REG->CON |= (0b0001 << 4);                    	//时钟源4分频
#if RCV_IDLE_LEVEL==0
	RCV_TIMER_REG->CON |= (0b10 << 0);							//模式：(初始)上升沿捕获
#else
	RCV_TIMER_REG->CON |= (0b11 << 0);							//模式：(初始)下降沿捕获
#endif

    request_irq(RCV_TIMER_IRQ, 5, _io_catch_isr, 0);			//注册中断
#ifndef YK_AC_LAMP_EN	//交流灯头不需要
    sys_hi_timer_add(NULL, _io_recv_timeout, 2);				//接收超时定时器
#endif

    printf(TAG"yk io recv init ok\n");
}

static void yk_deal_io_rcv_msg(u32 data32)
{
	printf(TAG"io rcv data = 0x%08X", data32);
}

#endif

/*******************************************************************************
 * yk :  IO发送
*******************************************************************************/
#ifdef YK_IO_SND_EN
/*
* 帧格式：帧头 + 数据（8Bit）+ 帧尾
* 符号定义示例：
*	帧头：8msH + 4msL
*	bit1: 3msH + 1msL
*	bit0: 1msH + 3msL
*	帧尾：1msH (+1msL)
*/

//U8: IO_PORTC_02, E4/8: IO_PORTC_04【U8虽然重映射了PC4, 但作为IO使用时没有生效】
#define SND_GPIO    			IO_PORTC_04
//------------------------------------------------------------------------------
//定时器参数：
#define	SND_TIMER_REG			BL_TIMER0
#define	SND_TIMER_IRQ			IRQ_TIME0_IDX
#define	SND_TIMER_CLK			(64000000)		//定时器时钟(下面使用了系统时钟)
#define	SND_TIMER_PRD			(50)			//定时周期，us

//符号参数：
#define	SND_LSB					(0)				//低位先发
#define	SND_MSB					(1)				//高位先发

#define	SND_IDLE_LEVEL			(0)				//空闲电平: 0~1
#define SND_T0_LEVEL			(1)				//BIT符号第一段电平
#define SND_T1_LEVEL			(0)				//BIT符号第二段电平
#define SND_BIT_LEN				(16)				//发送bit数量(不含帧头帧尾)
#define SND_FIRST				SND_MSB			//发送顺序，需和接收相同

// 发送延时，不需要时注释掉
// #define TX_DELAY				(5000 / SND_TIMER_PRD)
// 帧头符号定义
#define TX_HEAD_T0				(8000 / SND_TIMER_PRD)
#define TX_HEAD_T1				(4000 / SND_TIMER_PRD)
// bit0符号定义
#define TX_BIT0_T0				(1000 / SND_TIMER_PRD)
#define TX_BIT0_T1				(3000 / SND_TIMER_PRD)
// bit1符号定义
#define TX_BIT1_T0				(3000 / SND_TIMER_PRD)
#define TX_BIT1_T1				(1000 / SND_TIMER_PRD)
// 帧尾符号定义，不需要时注释掉
#define TX_TAIL_T0				(1000 / SND_TIMER_PRD)
#define TX_TAIL_T1				(1000 / SND_TIMER_PRD)

//------------------------------
typedef enum {
    S_INIT,
    S_DELAY,
    S_SYNC,
    S_DATA,
    S_BUFF,
    S_TAIL,
    S_STOP,
} IO_SND_STEP;

typedef	struct {
	bool	sndEn;
	u8 		sndType;
	u8		step;
	u32		data;

	u8		*buff;
	u8		len;
} yk_io_snd_t;

yk_io_snd_t	ioSnd = {
	.sndEn = false,
	.sndType = 1,
	.step = S_INIT,
	.data = 0,

	.buff = NULL,
	.len = 0,
};

___interrupt static void _io_snd_timer_isr(void *p)
{
	static u32 tick;//时钟节拍
	static u8 bCnt;//发送比特计数
	static u8 cnt;//发送字节计数

	//清中断
	SND_TIMER_REG->CON |= BIT(14);

	local_irq_disable();
	if(ioSnd.sndEn) {
		switch(ioSnd.step) {
			case S_INIT:
				tick = 0;
				ioSnd.step = S_DELAY;
				break;

			case S_DELAY:
				#ifdef TX_DELAY
				if(tick==0) {
					gpio_write(SND_GPIO, SND_IDLE_LEVEL);
				} else if(tick>=(TX_DELAY-1)) {
					ioSnd.step = S_SYNC;
					break;
				}
				tick++;
				break;
				#endif

			case S_SYNC:
				if(tick==0) {
					gpio_write(SND_GPIO, SND_T0_LEVEL);
				} else if(tick==TX_HEAD_T0) {
					gpio_write(SND_GPIO, SND_T1_LEVEL);
				} else if(tick>=(TX_HEAD_T0+TX_HEAD_T1-1)) {
					bCnt = 0;
					cnt = 0;
					tick = 0;
					if(ioSnd.sndType==0) {
						ioSnd.step = S_DATA;
					} else {
						ioSnd.step = S_BUFF;
					}
					break;
				}
				tick++;
				break;

			case S_DATA:
				if(bCnt < SND_BIT_LEN) {
					#if SND_FIRST==SND_MSB
					if(((ioSnd.data<<bCnt)&(1<<(SND_BIT_LEN-1)))==0x00000000) //高位先发
					#else
					if(((ioSnd.data>>bCnt)&0x00000001)==0x00000000) //低位先发
					#endif
					{
						//发bit0
						if(tick==0) {
							gpio_write(SND_GPIO, SND_T0_LEVEL);
						} else if(tick==TX_BIT0_T0){
							gpio_write(SND_GPIO, SND_T1_LEVEL);
						} else if(tick>=(TX_BIT0_T0+TX_BIT0_T1-1)) {
							if(++bCnt>=SND_BIT_LEN) {
								bCnt = 0;
								#ifdef TX_TAIL_T0
								ioSnd.step = S_TAIL;
								#else
								ioSnd.step = S_STOP;
								#endif
							}
							tick = 0;
							break;
						}
					} else {
						//发bit1
						if(tick==0) {
							gpio_write(SND_GPIO, SND_T0_LEVEL);
						} else if(tick==TX_BIT1_T0) {
							gpio_write(SND_GPIO, SND_T1_LEVEL);
						} else if(tick>=(TX_BIT1_T0+TX_BIT1_T1-1)) {
							if(++bCnt>=SND_BIT_LEN) {
								bCnt = 0;
								#ifdef TX_TAIL_T0
								ioSnd.step = S_TAIL;
								#else
								ioSnd.step = S_STOP;
								#endif
							}
							tick = 0;
							break;
						}
					}
				}
				tick++;
				break;

			case S_BUFF:
				if(bCnt < 8) {
					#if SND_FIRST==SND_MSB
					if(((ioSnd.buff[cnt]<<bCnt)&0x80)==0x00) //高位先发
					#else
					if(((ioSnd.buff[cnt]>>bCnt)&0x01)==0x00) //低位先发
					#endif
					{
						//发bit0
						if(tick==0) {
							gpio_write(SND_GPIO, SND_T0_LEVEL);
						} else if(tick==TX_BIT0_T0){
							gpio_write(SND_GPIO, SND_T1_LEVEL);
						} else if(tick>=(TX_BIT0_T0+TX_BIT0_T1-1)) {
							if(++bCnt>=8) {
								bCnt = 0;
								if(++cnt<ioSnd.len) {
									//继续下个字节发送
								} else {
									#ifdef TX_TAIL_T0
									ioSnd.step = S_TAIL;
									#else
									ioSnd.step = S_STOP;
									#endif
								}
							}
							tick = 0;
							break;
						}
					} else {
						//发bit1
						if(tick==0) {
							gpio_write(SND_GPIO, SND_T0_LEVEL);
						} else if(tick==TX_BIT1_T0) {
							gpio_write(SND_GPIO, SND_T1_LEVEL);
						} else if(tick>=(TX_BIT1_T0+TX_BIT1_T1-1)) {
							if(++bCnt>=8) {
								bCnt = 0;
								if(++cnt<ioSnd.len) {
									//继续下个字节发送
								} else {
									#ifdef TX_TAIL_T0
									ioSnd.step = S_TAIL;
									#else
									ioSnd.step = S_STOP;
									#endif
								}
							}
							tick = 0;
							break;
						}
					}
				}
				tick++;
				break;

			#ifdef TX_TAIL_T0
			case S_TAIL://结束码
				if(tick==0) {
					gpio_write(SND_GPIO, SND_T0_LEVEL);
				} else if(tick==TX_TAIL_T0) {
					gpio_write(SND_GPIO, SND_T1_LEVEL);
				} else if(tick>=(TX_TAIL_T0+TX_TAIL_T1-1)) {
					ioSnd.step = S_STOP;
					break;
				}
				tick++;
				break;
			#endif

			case S_STOP:
			default:
				SND_TIMER_REG->CON &= ~BIT(0); //停止定时器
				ioSnd.sndEn = false;
				gpio_write(SND_GPIO, SND_IDLE_LEVEL);
				break;
		}
	}
	local_irq_enable();
}

//指定4字节数据发送(发送bit，数据右对齐)
static void yk_io_snd_bits(u32 bit_data)
{
	ioSnd.sndType = 0;
	ioSnd.data = bit_data;
	ioSnd.step = S_INIT;
	ioSnd.sndEn = true;
	SND_TIMER_REG->CON |= BIT(0); //开始定时器
}
//指定buff长度发送(发送字节)
static void yk_io_snd_buff(u8 *buff, u8 len)
{
	if(buff==NULL || len==0) {
		return;
	}

	ioSnd.sndType = 1;
	ioSnd.buff = buff;
	ioSnd.len = len;
	ioSnd.step = S_INIT;
	ioSnd.sndEn = true;
	SND_TIMER_REG->CON |= BIT(0); //开始定时器
}

static void yk_io_send_asr_result(char *cmd)
{
	u8 *pData;

	pData = yk_get_data(cmd);
	if(pData) {
//		yk_io_snd_bits(pData[1]<<8 | pData[0]);//发送指定bit数
		yk_io_snd_buff(pData, 2);//发送指定字节数
	}
}

static void yk_io_send_init(void)
{
	//io初始化
	gpio_set_die(SND_GPIO, 1);
#if (SND_IDLE_LEVEL==0)	//空闲低电平
    gpio_set_pull_up(SND_GPIO, 0);
  	gpio_set_pull_down(SND_GPIO, 1);
#else
	gpio_set_pull_up(SND_GPIO, 1);
  	gpio_set_pull_down(SND_GPIO, 0);
#endif
  	gpio_set_direction(SND_GPIO, 0);
  	gpio_write(SND_GPIO, SND_IDLE_LEVEL);

	//定时器初始化
	SND_TIMER_REG->CON = BIT(14);
	SND_TIMER_REG->CON |= (0b00)<<2;	//时钟源：lsb
	SND_TIMER_REG->CON |= (0b0001)<<4;	//分频：4
    SND_TIMER_REG->CNT = 0;
    SND_TIMER_REG->PRD = SND_TIMER_CLK / (4 * 1000000L) * SND_TIMER_PRD;
	request_irq(SND_TIMER_IRQ, 5, _io_snd_timer_isr, 0);

	printf(TAG"yk io send init ok\n");
}

#endif

/*******************************************************************************
 * yk :  蓝牙APP握手
*******************************************************************************/
#ifdef YK_BLE_APP_EN

#define HAND_SHAKE_PERIOD_S			(5)		//握手周期

u16 blehandshakeTmr = 0;
static void __ble_handshake_timeout(void *p)
{
	os_taskq_post_event("yk_msg", 3, YK_MSG_BLE_APP, BLE_MSG_HAND_SHAKE, 0);//握手请求
}

static void yk_ble_handshake_start(void)
{
	if(blehandshakeTmr) {
		sys_hi_timer_del(blehandshakeTmr);
		blehandshakeTmr = 0;
	}
	blehandshakeTmr = sys_hi_timer_add(NULL, __ble_handshake_timeout, HAND_SHAKE_PERIOD_S * 1000);
}

static void yk_ble_handshake_stop(void)
{
	if(blehandshakeTmr) {
		sys_hi_timer_del(blehandshakeTmr);
		blehandshakeTmr = 0;
	}
}

#endif

/*******************************************************************************
 * yk :  蓝牙APP
*******************************************************************************/
#ifdef YK_BLE_APP_EN

//设备类型定义：
#define DEV_TYPE			(0x01)
//设备型号定义：
#define DEV_TYPE_SUB		(0x02)

#define BLE_MAX_DAT_LEN		(10)

typedef struct
{
	u8 head;
	u8 len;		//len=cmd+data
	u8 cmd;
	u8 data[BLE_MAX_DAT_LEN-1];
	u8 check;
} PACKED yk_ble_packet_t;

#define BLE_SHK_HEAD		(0xAA)	//握手帧头
#define BLE_DAT_HEAD		(0xAB)	//数据帧头

/*------------------------------蓝牙发送--------------------------------------*/
static void yk_ble_send_dev_state(void)
{
#if 1
	if(!bt_ble_is_connected()) {
		return;
	}

	//此处构建发送包
	u8 buff[14];


	user_ble_tx_data(buff, sizeof(buff));
#endif
}

static void yk_ble_send_handshake_request(void)//发送握手请求
{

}

static void yk_ble_send_handshake_check(void)//发送握手校验
{

}

/*------------------------------蓝牙接收--------------------------------------*/
 typedef enum {
    STEP_BLE_HEAD,
    STEP_DAT_LEN,
    STEP_DAT_CMD,
    STEP_DAT_DATA,
    STEP_DAT_CHECK,

} YK_BLE_RX_STATE;

static bool yk_ble_uart_rcv_timeout(void)
{
	static u32 last_time;
	u32 now_time;
	u32 timeout;

	extern u32 timer_get_ms(void);
	now_time = timer_get_ms();
	timeout = (now_time - last_time);
	last_time = now_time;

	return (timeout > 500);
}

static bool yk_ble_uart_deal_pkg(yk_ble_packet_t *p)
{
	printf(TAG"ble uart rcv!");

}

static void yk_ble_rcv_char(u8 r_char)
{
	static yk_ble_packet_t p = {0};
	static u8 step = STEP_BLE_HEAD;
	static u8 datCnt = 0;;
	static u8 check8;

    if(yk_ble_uart_rcv_timeout()) {
    	step = STEP_BLE_HEAD;
    }

	printf("\r\n(step, r_char)=%d : %02X", step, r_char);
    switch(step) {
    case STEP_BLE_HEAD:
    	if(r_char == BLE_DAT_HEAD) {
        	p.head = r_char;
            step = STEP_DAT_LEN;
        } else {
        	step = STEP_BLE_HEAD;
      	}
        break;

	//--------------------------------------------------------------------------
    case STEP_DAT_LEN:
		p.len = r_char;
        if(p.len>BLE_MAX_DAT_LEN) {
            step = STEP_BLE_HEAD;
            break;
        }
        step = STEP_DAT_CMD;
        break;

    case STEP_DAT_CMD:
    	p.cmd = r_char;
    	datCnt = 0;
        step = STEP_DAT_DATA;
        break;

    case STEP_DAT_DATA:
    	p.data[datCnt++] = r_char;
        if(datCnt>=p.len - 1) {
            step = STEP_DAT_CHECK;
        }
        break;

    case STEP_DAT_CHECK:
    	check8 = p.head + p.len + p.cmd;
    	for(int i=0;i<datCnt;i++) {
			check8 += p.data[i];
    	}
		if(check8==r_char) {
			p.check = r_char;
			yk_ble_uart_deal_pkg(&p);
		} else {
			printf(TAG"check fail. (r_check, c_check)=(0x%02X, 0x%02X)", r_char, check8);
		}
		step = STEP_BLE_HEAD;
        break;

	//--------------------------------------------------------------------------
    default:
        step = STEP_BLE_HEAD;
        break;
    }
}

void yk_ble_rcv(uint8_t *buffer, uint16_t buffer_size)
{
	for(int i=0;i<buffer_size;i++) {
		yk_ble_rcv_char(buffer[i]);
	}
}

//------------------------------------------------------------------------------
static void yk_deal_ble_app_msg(u8 msgType, u8 msgData)
{
	printf(TAG"yk rcv ble msg!\n");

	switch(msgType) {
	case BLE_MSG_CONN: //蓝牙连接消息
		if(msgData==0) { //蓝牙断开连接
			printf(TAG"ble dis-conn!\n");
		} else if(msgData==1) { //蓝牙已连接
			printf(TAG"ble conn!\n");
		}
		break;

	case BLE_MSG_HAND_SHAKE://握手相关
		break;

	case BLE_MSG_UPDATE://更新APP的设备状态
		yk_ble_send_dev_state();
		break;
	}
}

#endif

/*******************************************************************************
 * yk :  蓝牙2.4G
*******************************************************************************/
#ifdef YK_BLE_24G_EN

//#define TONE_IDX_MATCH_DONE	BYLE_KWS_IDEX_TONE_NUM_500	//对码成功
//#define TONE_IDX_CLEAR_DONE	BYLE_KWS_IDEX_TONE_NUM_501	//清码成功

static void yk_deal_ble_24g_msg(u8 cmd, u8 para0, u8 para1)
{
	printf(TAG"yk rcv 24g msg!\n");

}

#endif

/*******************************************************************************
 * yk :  消息处理
*******************************************************************************/
#ifdef YK_MSG_TASK_EN

static void yk_msg_process(void *p)
{
	int msg[6 + 1] = {0, 0, 0, 0, 0, 0};

    while (1) {
        if (OS_TASKQ != os_task_pend("yk_msg", msg, ARRAY_SIZE(msg))) {
            continue;
		}
        if (msg[0] != Q_EVENT) {
        	continue;
		}

		switch (msg[1]) {
		#ifdef YK_IO_RCV_EN
		case YK_MSG_IO:
			yk_deal_io_rcv_msg(msg[2]);
			break;
		#endif

		#ifdef YK_IO_KEY_EN
		case YK_MSG_IO_KEY:
			yk_deal_io_key_msg(msg[2], msg[3]);
			break;
		#endif

		#ifdef YK_ADC_KEY_EN
		case YK_MSG_ADC_KEY:
			yk_deal_adc_key_msg(msg[2], msg[3]);
			break;
		#endif

		#ifdef YK_ASR_MODE_EN
		case YK_MSG_ASR:
			yk_deal_asr_msg(msg[2]);
			break;
		#endif

		#ifdef YK_BLE_APP_EN
		case YK_MSG_BLE_APP:
			yk_deal_ble_app_msg(msg[2], msg[3]);
			break;
		#endif

		#ifdef YK_BLE_24G_EN
		case YK_MSG_BLE_24G:
			yk_deal_ble_24g_msg(msg[2], msg[3], msg[4]);
			break;
		#endif

		default:
			break;
		}
    }
}

#endif

/*******************************************************************************
 * yk :  自定义唤醒休眠
*******************************************************************************/
#ifdef YK_ASR_MODE_EN

typedef enum {
	ASR_TIMEOUT,
	ASR_GOTO_SLEEP,
	ASR_GOTO_WAKEUP,
} ASR_MSG;

u16 wakeTmr = 0;
static void __asr_timeout(void *p)
{
	printf(TAG"yk asr timeout");
	sysCtrl.isWakeup = false;
	wakeTmr = 0;

	os_taskq_post_event("yk_msg", 2, YK_MSG_ASR, ASR_TIMEOUT);
}

static void yk_asr_timer_del(void)
{
	if(wakeTmr) {
		sys_hi_timeout_del(wakeTmr);
		wakeTmr = 0;
	}
}
static void yk_asr_timer_update(u8 time_s)
{
	if(sysCtrl.isWakeup) {

		printf(TAG"yk asr time update: %u s", time_s);

		yk_asr_timer_del();
		wakeTmr = sys_hi_timeout_add(NULL, __asr_timeout, time_s * 1000);
	}
}
static void yk_asr_goto_wakeup(u8 time_s)
{
	printf(TAG"yk asr goto-wakeup");

	sysCtrl.isWakeup = true;
	yk_asr_timer_del();
	wakeTmr = sys_hi_timeout_add(NULL, __asr_timeout, time_s * 1000);

	os_taskq_post_event("yk_msg", 2, YK_MSG_ASR, ASR_GOTO_WAKEUP);
}
static void yk_asr_goto_sleep(void)
{
	printf(TAG"yk asr goto-sleep");

	sysCtrl.isWakeup = false;
	yk_asr_timer_del();

	os_taskq_post_event("yk_msg", 2, YK_MSG_ASR, ASR_GOTO_SLEEP);
}
//------------------------------------------------------------------------------
static void yk_deal_asr_msg(u8 msg)
{
	switch(msg) {
	case ASR_TIMEOUT:
		#ifdef YK_MCU_COM_EN
		yk_mcu_send_asr_result("sleep");
		#endif
		break;

	case ASR_GOTO_SLEEP:
		break;

	case ASR_GOTO_WAKEUP:
		break;

	}
}

#endif

/*******************************************************************************
 * yk : 语音ASR处理
 ******************************************************************************/
#ifdef BYLE_KWS_ASR

#define BLOCK_LIST_EN			(0)		// 开启黑名单
#define CHANGE_WAKEUP_EN		(0)		// 开启多唤醒词（单个）切换

#if BLOCK_LIST_EN
const char * block_words[] = { //黑名单词条
	"小虹小",
};
#define BLOCK_LIST_SIZE		(sizeof(block_words)/sizeof(block_words[0]))
#endif

#if CHANGE_WAKEUP_EN
const char * wake_list[] = { //
	"你好魔点",
	"魔点一号",
	"魔点二号",
	"魔点三号",
	"魔点四号",
	"魔点五号",
	"魔点六号",
	"魔点七号",
	"魔点八号",
	"魔点九号",
};
#define WAKE_WORD_NUM	(sizeof(wake_list)/sizeof(wake_list[0]))
#define DEF_WAKE_IDX	(0)

static void yk_wakeup_words_init(void)
{
	int ret = syscfg_read(VM_YK_WAKE_IDX, &sysCtrl.wakeIdx, sizeof(sysCtrl.wakeIdx));
	if (ret != sizeof(sysCtrl.wakeIdx) || sysCtrl.wakeIdx >= WAKE_WORD_NUM) {
		printf(TAG"wake idx not found, set default = %d\n", DEF_WAKE_IDX);
		sysCtrl.wakeIdx = DEF_WAKE_IDX;
		syscfg_write(VM_YK_WAKE_IDX, &sysCtrl.wakeIdx, sizeof(sysCtrl.wakeIdx));
	}
	printf(TAG"read sysCtrl.wakeIdx=%d", sysCtrl.wakeIdx);
}
static int yk_set_wakeup_idx(u8 idx)
{
	if(idx < WAKE_WORD_NUM) {
		sysCtrl.wakeIdx = idx;
		syscfg_write(VM_YK_WAKE_IDX, &sysCtrl.wakeIdx, sizeof(sysCtrl.wakeIdx));
		printf(TAG"set sysCtrl.wakeIdx=%d", sysCtrl.wakeIdx);
		return 0;
	}
	return -1;
}
static int yk_get_wakeup_idx(const char *words)
{
	for(int i=0;i<WAKE_WORD_NUM;i++) {
		if(0==strcmp(wake_list[i], words)) {
			return i;
		}
	}
	return -1;
}
#endif

/*语音识别结果预处理(返回：true-有效，false-无效，丢弃)*/
bool yk_asr_words_pre_process(const char *words)
{
#if BLOCK_LIST_EN
	for(int i=0; i<BLOCK_LIST_SIZE; i++) {
		if(0==strcmp(words, block_words[i])) {
			return false;
		}
	}
#endif

#if CHANGE_WAKEUP_EN
	int wakeIdx = yk_get_wakeup_idx(words);
	if(wakeIdx>=0) {//是唤醒词（其他：命令词，垃圾词）
		if(sysCtrl.wakeIdx != wakeIdx) {//无效唤醒词
			return false;
		}
	}
#endif

#ifdef YK_ASR_MODE_EN
	if( 0==strcmp(words, "小虹小虹")) {//自定义模式时，需填入实际的唤醒词命令
		//唤醒词任何时间可用
	} else {
		//命令词需唤醒后才可用
		if(!sysCtrl.isWakeup) {
			printf(TAG"not wakeup yet!");
			return false;
		}
	}
#endif

	return true;
}

//------------------------------------------------------------------------------
void yk_asr_welcome(const char *cmd, const char *pcm)
{
	printf(TAG"lsb clk: %d Hz", clk_get("lsb"));
	printf(TAG"(cmd, pcm)=(%s, \"%s\")\n", cmd, pcm);

	yk_play_file_list(YK_PLAY_RANDOM, pcm, R_OK);
//	yk_play_file_list(YK_PLAY_RANDOM, "100", R_OK); //【注意】yk: 上电不用播报时暂时可以播一个静音，比如100.mp3，否则无法语音识别

#ifdef YK_MCU_COM_EN
	yk_mcu_send_asr_result("welcome");
#endif

#ifdef YK_IO_SND_EN
	os_time_dly(2);
	yk_io_send_asr_result("welcome");
#endif
}

void yk_asr_sleep(const char *cmd, const char *pcm)
{
	printf(TAG"(cmd, pcm)=(%s, \"%s\")\n", cmd, pcm);

	sysCtrl.isWakeup = false;
	yk_asr_play_list(YK_PLAY_RANDOM, pcm, R_OK);

#ifdef YK_MCU_COM_EN
	yk_mcu_send_asr_result("sleep");
#endif

#ifdef YK_IO_SND_EN
	yk_io_send_asr_result("sleep");
#endif
}

void yk_asr_wakeup(int idx, const char *cmd, const char *words, const char *pcm)
{
	printf(TAG"(id, cmd, pcm)=(%d, %s, \"%s\")\n", idx, cmd, pcm);

	sysCtrl.isWakeup = true;
	yk_asr_play_list(YK_PLAY_RANDOM, pcm, R_OK);

#ifdef YK_ASR_MODE_EN
	yk_asr_goto_wakeup(BYLE_ASR_TIMEOUT);
#endif

#ifdef YK_MCU_COM_EN
	yk_mcu_send_asr_result("wakeup");
#endif

#ifdef YK_IO_SND_EN
	yk_io_send_asr_result("wakeup");
#endif
}

void yk_asr_cmds(int idx, const char *cmd, const char *words, const char *pcm)
{
	printf(TAG"(id, cmd, pcm)=(%d, %s, \"%s\")\n", idx, cmd, pcm);
	yk_asr_play_list(YK_PLAY_RANDOM, pcm, R_OK);

#ifdef YK_ASR_MODE_EN
	if(0==strcmp(cmd, "exit")) {//"退下"直接退出唤醒
		yk_asr_goto_sleep();
	} else {
		yk_asr_timer_update(BYLE_ASR_TIMEOUT);
	}
#endif

#ifdef YK_MCU_COM_EN
	yk_mcu_send_asr_result(cmd);
#endif

#ifdef YK_IO_SND_EN
	yk_io_send_asr_result(cmd);
#endif
}

void yk_asr_volume(int idx, const char *cmd, const char *words, const char *pcm)
{
	printf(TAG"volume = %s\n", cmd);

#if KWS_TONE_EN
	int ret = 0;

	#if TONE_MODE_DEFAULE_VOLUME == 0 //未固定提示音音量
    if (0 == strncmp(cmd, "volumeUp", strlen("volumeUp"))) {
        ret = user_player_set_volume_up();
	} else if (0 == strncmp(cmd, "volumeDown", strlen("volumeDown"))) {
        ret = user_player_set_volume_down();
	} else if (0 == strncmp(cmd, "volumeMin", strlen("volumeMin"))) {
        ret = user_player_set_volume_min();
    } else if (0 == strncmp(cmd, "volumeMid", strlen("volumeMid"))) {
        ret = user_player_set_volume_mid();
    } else if (0 == strncmp(cmd, "volumeMax", strlen("volumeMax"))) {
        ret = user_player_set_volume_max();
	}
	#endif
    yk_asr_play_list(YK_PLAY_RANDOM, pcm, (RETURN)ret);

#ifdef YK_MCU_COM_EN
    yk_mcu_send_asr_result(cmd);
#endif

#ifdef YK_IO_SND_EN
	yk_io_send_asr_result(cmd);
#endif

#endif

#ifdef YK_ASR_MODE_EN
	yk_asr_timer_update(BYLE_ASR_TIMEOUT);
#endif

}

#endif

/*******************************************************************************
 * yk : 初始化
*******************************************************************************/
void yk_io_init(void)//上电需要尽早初始化的io（比如有毛刺的PC4, PB1等)
{
	printf(TAG"yk io init");
}

void yk_io_deinit(void)//软关机前需要处理的io
{
	//此处无法打印，DM、DP、PB1系统已默认保留
}

//------------------------------------------------------------------------------
#ifdef YK_SDK_INFO
static void yk_show_info(void)
{
	printf("\n---------------------------------------------------");
	printf("\nproject:\t%s", YK_SDK_INFO);
	printf("\nappType:\t%s", YK_SDK_TYPE);
	printf("\nicType:\t\t%s", YK_IC_TYPE==YK_U8?"U8":"E4/E8");
	printf("\nkwsVers:\tv%s", kwsversion);
	printf("\nlanguage:\t%s", Fix_Lib_language);// Kws_Lib_language);
	printf("\nbuildTime:\t%s, %s", __DATE__, __TIME__);
	printf("\n---------------------------------------------------\n\n");
}
#endif

#if KWS_TONE_EN
static void yk_volume_init(void)
{
	s8 vol;

	int ret = syscfg_read(VM_YK_VOL_INFO, &vol, sizeof(vol));
	if (ret != sizeof(vol) || vol<USER_MIN_VOL || vol>USER_MAX_VOL) {
		printf(TAG"vol not found, set default\n");
		vol = SYS_DEFAULT_VOL;
		syscfg_write(VM_YK_VOL_INFO, &vol, sizeof(vol));
	}

	user_player_set_volume(vol);
	printf(TAG"power on vol = %d", vol);
}
#endif

//------------------------------------------------------------------------------
void yk_power_on_init(void)
{
#ifdef YK_SDK_INFO
	yk_show_info();
#endif

#if KWS_TONE_EN
	yk_volume_init();
#endif

#ifdef YK_MCU_COM_EN
	yk_mcu_uart_init();
#endif

#if CHANGE_WAKEUP_EN
	yk_wakeup_words_init();
#endif

#ifdef YK_PWM_LED_EN
	yk_led_init();
#endif

#ifdef YK_AC_LAMP_EN
	yk_lamp_init();
#endif

#ifdef YK_IO_KEY_EN
	yk_io_key_init();
#endif

#ifdef YK_ADC_KEY_EN
	yk_adc_key_init();
#endif

#ifdef YK_IO_RCV_EN
	yk_io_recv_init();
#endif

#ifdef YK_IO_SND_EN
	yk_io_send_init();
#endif

#ifdef YK_MSG_TASK_EN
	task_create(yk_msg_process, NULL, "yk_msg");
#endif

	printf(TAG"yk power init ok.\n\n");

}





