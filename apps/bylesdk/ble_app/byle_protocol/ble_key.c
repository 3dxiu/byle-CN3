
#include "key_event_deal.h"
#include "app_config.h"
#include "board_config.h"
#include "system/timer.h"
#include "app_task.h"
#include "key_driver.h"
#include "byle_include.h"

#if ADV_BLE_KEY_ENABLE

/*----------------------------------------------------------------------------*/
// 厂商码			静态ID				包序			固定值			设备ID			码值		长按标志位
// 4C 00		02  15 24 BE		XX			C0			XX 06			XX			00(01)
// 02 03		04  05 06 07		08			09			10 11			12			13
/*----------------------------------------------------------------------------*/
#define ADV_MANU_ID 				0x4C00
#define ADV_SYS_ID 					0x021524BE

ble_key_info g_ble_key;

/*******************************************************************************
 * yk : （键值，操作）-  消息映射表
*******************************************************************************/
#if (ADV_BLE_KEY_TYPE == BLE_ADV_REMOTE_LED_FAN_21_key)	// 白色遥控21键

/*******************************************************************************
			帧头		厂商码			系统ID			包序		用户码?	用户码?	键值		长按
onoff	:	0D FF	4C 00		02 15 24 BE 	FC 		98 93	2B 		01 		00		//遥控1
			0D FF	4C 00		02 15 24 BE 	21 		98 93	2B 		01 		01		//遥控1
			0D FF 	4C 00 		02 15 24 BE 	01 		38 92 	CA 		01 		00		//遥控2
			0D FF	4C 00 		02 15 24 BE 	14 		38 92 	CA 		01 		01		//遥控2
夜间		：	0D FF	4C 00		02 15 24 BE 	22 		98 93	2B 		15 		00
			0D FF	4C 00		02 15 24 BE 	5D 		98 93	2B 		15 		01
定时		：	0D FF	4C 00		02 15 24 BE 	60 		98 93	2B 		02 		00
			0D FF	4C 00		02 15 24 BE 	7B 		98 93	2B 		02 		01
风扇		：	0D FF	4C 00		02 15 24 BE 	7C 		98 93	2B 		11 		00
			0D FF	4C 00		02 15 24 BE 	AA 		98 93	2B 		11 		01
1		：	0D FF	4C 00		02 15 24 BE 	AB 		98 93	2B 		04 		00
			0D FF	4C 00		02 15 24 BE 	C7 		98 93	2B 		04 		01
2		：	0D FF	4C 00		02 15 24 BE 	C8 		98 93	2B 		03 		00
			0D FF	4C 00		02 15 24 BE 	E8 		98 93	2B 		03 		01
3		：	0D FF	4C 00		02 15 24 BE 	E9 		98 93	2B 		08 		00
			0D FF	4C 00		02 15 24 BE 	00 		98 93	2B 		08 		01
4		：	0D FF	4C 00		02 15 24 BE 	01 		98 93	2B 		12 		00
			0D FF	4C 00		02 15 24 BE 	16 		98 93	2B 		12 		01
5		：	0D FF	4C 00		02 15 24 BE 	17 		98 93	2B 		13 		00
			0D FF	4C 00		02 15 24 BE 	38 		98 93	2B 		13 		01
6		：	0D FF	4C 00		02 15 24 BE 	19 		98 93	2B 		06 		00
			0D FF	4C 00		02 15 24 BE 	4D 		98 93	2B 		06 		01
fan off	:	0D FF	4C 00		02 15 24 BE 	4E 		98 93	2B 		07 		00
			0D FF	4C 00		02 15 24 BE 	61 		98 93	2B 		07 		01
灯		：	0D FF	4C 00		02 15 24 BE 	62 		98 93	2B 		05 		00
			0D FF	4C 00		02 15 24 BE 	73 		98 93	2B 		05 		01
暂停		：	0D FF	4C 00		02 15 24 BE 	74 		98 93	2B 		14 		00
			0D FF	4C 00		02 15 24 BE 	89 		98 93	2B 		14 		01
上1		：	0D FF	4C 00		02 15 24 BE 	8A 		98 93	2B 		09 		00
			0D FF	4C 00		02 15 24 BE 	9B 		98 93	2B 		09 		01
下1 		：	0D FF	4C 00		02 15 24 BE 	9C 		98 93	2B 		0D 		00
			0D FF	4C 00		02 15 24 BE 	B2 		98 93	2B 		0D 		01
上2		：	0D FF	4C 00		02 15 24 BE 	B3 		98 93	2B 		0A 		00
			0D FF	4C 00		02 15 24 BE 	C3 		98 93	2B 		0A 		01
下2 		：	0D FF	4C 00		02 15 24 BE 	C4 		98 93	2B 		0E 		00
			0D FF	4C 00		02 15 24 BE 	DA 		98 93	2B 		0E 		01
上3		：	0D FF	4C 00		02 15 24 BE 	DB 		98 93	2B 		0B 		00
			0D FF	4C 00		02 15 24 BE 	EC 		98 93	2B 		0B 		01
下3 		：	0D FF	4C 00		02 15 24 BE 	ED 		98 93	2B 		0F 		00
			0D FF	4C 00		02 15 24 BE 	FF 		98 93	2B 		0F 		01
上4		：	0D FF	4C 00		02 15 24 BE 	00 		98 93	2B 		0C 		00
			0D FF	4C 00		02 15 24 BE 	00 		98 93	2B 		0C 		00
下4 		：	0D FF	4C 00		02 15 24 BE 	12 		98 93	2B 		10 		00
			0D FF	4C 00		02 15 24 BE 	25 		98 93	2B 		10 		01
*******************************************************************************/

#define PAIRING_KEY_DATA 			0x01		//yk：定义匹配按键值，不定义默认广播都可以用
const u16 adv_ble_key_table[][KEY_EVENT_MAX] = {//yk：消息列表
	{ MSG_YK_24G_KEY01, MSG_YK_24G_KEY01, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY02, MSG_YK_24G_KEY02, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY03, MSG_YK_24G_KEY03, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY04, MSG_YK_24G_KEY04, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY05, MSG_YK_24G_KEY05, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY06, MSG_YK_24G_KEY06, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY07, MSG_YK_24G_KEY07, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY08, MSG_YK_24G_KEY08, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY09, MSG_YK_24G_KEY09, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY10, MSG_YK_24G_KEY10, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY11, MSG_YK_24G_KEY11, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY12, MSG_YK_24G_KEY12, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY13, MSG_YK_24G_KEY13, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY14, MSG_YK_24G_KEY14, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY15, MSG_YK_24G_KEY15, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY16, MSG_YK_24G_KEY16, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY17, MSG_YK_24G_KEY17, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY18, MSG_YK_24G_KEY18, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY19, MSG_YK_24G_KEY19, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY20, MSG_YK_24G_KEY20, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
	{ MSG_YK_24G_KEY21, MSG_YK_24G_KEY21, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL },
};
const u8 ADVTab[] = {//yk: 键值
	0x01,	//	按键01
	0x15,	//	按键02
	0x02,	//	按键03
	0x11,	//	按键04
	0x04,	//	按键05
	0x03,	//	按键06
	0x08,	//	按键07
	0x12,	//	按键08
	0x13,	//	按键09
	0x06,	//	按键10
	0x07,	//	按键11
	0x05,	//	按键12
	0x14,	//	按键13
	0x09,	//	按键14
	0x0D,	//	按键15
	0x0A,	//	按键16
	0x0E,	//	按键17
	0x0B,	//	按键18
	0x0F,	//	按键19
	0x0C,	//	按键20
	0x10,	//	按键21
};

#elif (ADV_BLE_KEY_TYPE == BLE_ADV_REMOTE_24KEY_FAN)

#define PAIRING_KEY_DATA 			0x12
const u16 adv_ble_key_table[][KEY_EVENT_MAX] = {
    {MSG_LED_ON_OFF, MSG_LED_ON_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_NIGHT, MSG_LED_NIGHT, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},

    {KEY_FAN_MOTOR_TIMER, KEY_FAN_MOTOR_CANCEL_TIMER, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_FanSwingOnOff, MSG_FanSwingOnOff, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_FAN_MOTOR_ON_OFF, KEY_FAN_MOTOR_ON_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_Windspeed2, MSG_Windspeed2, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_Windspeed3, MSG_Windspeed3, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_Windspeed4, MSG_Windspeed4, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_Windspeed1, MSG_Windspeed1, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_Windspeed6, MSG_Windspeed6, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_Windspeed5, MSG_Windspeed5, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},

    {MSG_LED_COLOR_TEMP, MSG_LED_COLOR_TEMP, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_MUSIC_PP, KEY_NULL, KEY_BT_DISCON_HOLD, KEY_NULL, KEY_BT_DISCON_UP, KEY_NULL},
    {MSG_LED_BRIGHT_UP, MSG_LED_BRIGHT_UP, MSG_LED_BRIGHT_UP, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_TEMP_DOWN, MSG_SPILEDS_TEMP_DOWN, MSG_SPILEDS_TEMP_DOWN, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_USERMODE_LOOP_WITH_RGB, MSG_SPILEDS_COLOR_RHYTHM, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_MUSIC_PREV, KEY_VOL_UP, KEY_VOL_UP, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_BRIGHT_DOWM, MSG_LED_BRIGHT_DOWM, MSG_LED_BRIGHT_DOWM, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_TEMP_UP, MSG_SPILEDS_TEMP_UP, MSG_SPILEDS_TEMP_UP, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_USERMODE_LOOP_WITH_RGB, MSG_SPILEDS_SPEED_RHYTHM1, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_MUSIC_NEXT, KEY_VOL_DOWN, KEY_VOL_DOWN, KEY_NULL, KEY_NULL, KEY_NULL},
};
const u8 ADVTab[] = {
    0x01,
    0x15,
    0x02,
    0x11,
    0x08,
    0X03,
    0x07,
    0x12,
    0x04,
    0x06,
    0x13,
    0x05,
    0x14,
    0x09,
    0x0A,
    0x0B,
    0x0C,
    0x0D,
    0x0E,
    0x0F,
    0x10,
};

#elif (ADV_BLE_KEY_TYPE==BLE_ADV_REMOTE_12KEY_LED||ADV_BLE_KEY_TYPE==BLE_ADV_REMOTE_12KEY_BOX)

#define PAIRING_KEY_DATA 			0x12
const u16 adv_ble_key_table[][KEY_EVENT_MAX] = {
// 单击             //长按          //hold         //抬起            //双击                //三击
	#if (TCFG_APP_BT_EN && TCFG_USER_BT_CLASSIC_ENABLE) || TCFG_APP_MUSIC_EN
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_CHANGE_MODE, KEY_TWS_SEARCH_REMOVE_PAIR, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_EQ_MODE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_MUSIC_PP, KEY_CALL_HANG_UP, KEY_BT_DISCON_HOLD, KEY_CALL_LAST_NO, KEY_BT_DISCON_UP, KEY_NULL},
    {KEY_MUSIC_PREV, KEY_VOL_DOWN, KEY_VOL_DOWN, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_MUSIC_NEXT, KEY_VOL_UP, KEY_VOL_UP, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_MUTE, KEY_MUTE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_LED_MODE, KEY_LED_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_REVERB_OPEN, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_SWITCH_PITCH_MODE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_VOL_UP, KEY_VOL_UP, KEY_VOL_UP, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_VOL_DOWN, KEY_VOL_DOWN, KEY_VOL_DOWN, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_IR_NUM_0, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_IR_NUM_1, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_IR_NUM_2, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_IR_NUM_3, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_IR_NUM_4, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_IR_NUM_5, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_IR_NUM_6, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_IR_NUM_7, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_IR_NUM_8, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_IR_NUM_9, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL}, // 21
	#endif

	#if MUSIC_LED
    {MSG_LED_BRIGHT_UP, MSG_LED_BRIGHT_UP, MSG_LED_BRIGHT_UP, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_BRIGHT_DOWM, MSG_LED_BRIGHT_DOWM, MSG_LED_BRIGHT_DOWM, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_ON, MSG_LED_ON, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_OFF, MSG_LED_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_ON_OFF, MSG_LED_ON_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_REG, MSG_LED_REG, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_GREEG, MSG_LED_GREEG, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_BLUE, MSG_LED_BLUE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_COLOR_TEMP_WHITE, MSG_LED_COLOR_TEMP_WHITE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_COLOR_TEMP_DOWM, MSG_LED_COLOR_TEMP_DOWM, MSG_LED_COLOR_TEMP_DOWM, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_COLOR_TEMP_UP, MSG_LED_COLOR_TEMP_UP, MSG_LED_COLOR_TEMP_UP, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_COLOR_TEMP, KEY_NULL, KEY_WIFI_PAIINEG_HOLD, KEY_WIFI_PAIINEG_HOLD_UP, KEY_NULL, KEY_NULL},
    {MSG_LED_STROBE, MSG_LED_STROBE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_FLASH, MSG_LED_SENOR_MODE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_COLOR_CHAGE_FAD, MSG_LED_COLOR_CHAGE_FAD, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_SMOOTH, MSG_LED_SMOOTH, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_COLOR_DISP_MODE_WITH_RGB, MSG_LED_SENOR_MODE, KEY_WIFI_TEST_HOLD, KEY_WIFI_TEST_HOLD_UP, KEY_NULL, KEY_NULL},
    {MSG_LED_REG1, MSG_LED_REG1, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_REG2, MSG_LED_REG2, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_REG3, MSG_LED_REG3, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_GREEG1, MSG_LED_GREEG1, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_GREEG2, MSG_LED_GREEG2, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_GREEG3, MSG_LED_GREEG3, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_BLUE1, MSG_LED_BLUE1, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_BLUE2, MSG_LED_BLUE2, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_BLUE3, MSG_LED_BLUE3, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_MIC_SENOR_MODE1, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_MIC_SENOR_MODE2, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_MIC_SENOR_MODE3, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_MIC_SENOR_MODE4, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_SENSITIVITY_UP, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_SENSITIVITY_DOWM, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_SLEEP_1HOUR_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_SLEEP_2HOUR_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_DISP_MODE_UP, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_DISP_MODE_DOWM, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},                                            // 57
    {MSG_LED_AUTO_PLAY_MOME, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},                                            // 58
    {MSG_LED_SENOR_MODE, MSG_LED_SENOR_MODE1, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},                                     // 59
    {MSG_LED_COLOR_DISP_MODE_WITH_RGB, MSG_LED_SENOR_MODE, KEY_WIFI_TEST_HOLD, KEY_WIFI_TEST_HOLD_UP, KEY_NULL, KEY_NULL}, // 60
    {MSG_LED_NIGHT, MSG_LED_NIGHT, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},                                                // 61
	#endif

	#ifdef USE_SPI_DRIVE_RGBLED
    {MSG_LED_BRIGHT_UP, MSG_LED_BRIGHT_UP, MSG_LED_BRIGHT_UP, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_BRIGHT_DOWM, MSG_LED_BRIGHT_DOWM, MSG_LED_BRIGHT_DOWM, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_ON, MSG_LED_ON, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_OFF, MSG_LED_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_ON_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},

    {MSG_SPILED_FADEMODE_AUTO_SWITCH, MSG_SPILED_FADEMODE_AUTO_SWITCH, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_MODE_DOWN, MSG_SPILED_MODE_DOWN, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_FADEMODE_PP, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_MODE_UP, MSG_SPILED_MODE_UP, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_NUMBERS_RHYTHM, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_SPEED_RHYTHM, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_FREQUENCY_RHYTHM, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_YELLOW, MSG_SPILED_YELLOW, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_RED, MSG_SPILED_RED, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_GREEN, MSG_SPILED_GREEN, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_BLUE, MSG_SPILED_BLUE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_MIX_WHITE, MSG_SPILED_MIX_WHITE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_DARK_ORANGE, MSG_SPILED_DARK_ORANGE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_LIGHT_GREEN, MSG_SPILED_LIGHT_GREEN, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_DARK_CYAN, MSG_SPILED_DARK_CYAN, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_ORANGE, MSG_SPILED_ORANGE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_DODER_BLUE, MSG_SPILED_DODER_BLUE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_PURPLE_RED, MSG_SPILED_PURPLE_RED, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_GOLD, MSG_SPILED_GOLD, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_CYAN, MSG_SPILED_CYAN, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILED_PURPLE, MSG_SPILED_PURPLE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},

    {MSG_SPILEDS_SPEED_UP, MSG_SPILEDS_SPEED_UP, MSG_SPILEDS_SPEED_UP, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_SPEED_DOWN, MSG_SPILEDS_SPEED_DOWN, MSG_SPILEDS_SPEED_DOWN, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_ONEHOUR_LATER_LED_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_TWOHOUR_LATER_LED_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPLEDS_MIC_SENSOR_MODE1, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPLEDS_MIC_SENSOR_MODE2, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPLEDS_MIC_SENSOR_MODE3, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},

    {MSG_SPILEDS_TEMP_DOWN, MSG_SPILEDS_TEMP_DOWN, MSG_SPILEDS_TEMP_DOWN, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_TEMP_UP, MSG_SPILEDS_TEMP_UP, MSG_SPILEDS_TEMP_UP, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_TEMP_SWITCH, KEY_NULL, KEY_WIFI_PAIINEG_HOLD, KEY_WIFI_PAIINEG_HOLD_UP, KEY_NULL, KEY_NULL},

    {MSG_SPILED_COLOR_SWITCH, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_STROBE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_USERMODE_LOOP, KEY_NULL, KEY_WIFI_TEST_HOLD, KEY_WIFI_TEST_HOLD_UP, KEY_NULL, KEY_NULL},

    {MSG_SPILEDS_TEMP_NIGHT, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_TEMP_NATURAL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},

    {MSG_HALFHOUR_LATER_LED_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_NAVIGATION_IRKEY_MUSIC_CTL, MSG_NAVIGATION_IRKEY_MUSIC_CTL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_NAVIGATION_IRKEY_LIGHT_CTL, MSG_NAVIGATION_IRKEY_LIGHT_CTL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_USER_STROBE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_USER_FLASH, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_USERMODE_LOOP_WITH_RGB, MSG_SPILEDS_SPEED_RHYTHM1, KEY_WIFI_TEST_HOLD, KEY_WIFI_TEST_HOLD_UP, KEY_NULL, KEY_NULL}, // 68
	#endif

	#ifdef FAN_MOTOR
    {MSG_LED_ON_OFF, MSG_LED_ON_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL}, // 69
    {KEY_FAN_MOTOR_ON_OFF, KEY_FAN_MOTOR_ON_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_NIGHT, MSG_LED_NIGHT, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_TEMP_LOOP, MSG_TEMP_LOOP, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_COLOR_TEMP_SUN, MSG_LED_COLOR_TEMP_SUN, KEY_NULL, KEY_WIFI_TEST_HOLD, KEY_WIFI_TEST_HOLD_UP, KEY_NULL},
    {MSG_LED_BRIGHT_LOOP, MSG_LED_BRIGHT_LOOP, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_COLOR_TEMP, MSG_LED_COLOR_TEMP, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_FAN_MOTOR_TIMER, KEY_FAN_MOTOR_CANCEL_TIMER, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_FanSwingOnOff, MSG_FanSwingOnOff, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_FAN_MOTOR_PN_RORATION, MSG_FAN_MOTOR_PN_RORATION, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_FAN_natural_wind, KEY_FAN_natural_wind, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_FAN_MOTOR_SPEED_MODE, KEY_FAN_MOTOR_SPEED_MODE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL}, // 78
	#endif

};
const u8 ADVTab[] = {
	#if (TCFG_APP_BT_EN && TCFG_USER_BT_CLASSIC_ENABLE) || TCFG_APP_MUSIC_EN
    0xff,0xff,0xff, // 0-2
    0x07,0x06,0x05, // 3-5
    0xff,0xff,0xff, // 6-8
    0xff,0x03,0x04, // 9-11
    0xff,0xff,0xff, // 12-14
    0xff,0xff,0xff, // 15-17
    0xff,0xff,0xff, // 18-20
    0xff, // 21
	#endif

	#if MUSIC_LED
    0x09,0x08, // 22-23
    0xff,0xff,0x01, // 24-26
    0xff,0xff,0xff, // 27-29
    0xff,0x0b,0x0c, // 30-32
    0x0a,0xff,0xff, // 33-35
    0xff,0xff,0xff, // 36-38
    0xff,0xff,0xff, // 39-41
    0xff,0xff,0xff, // 42-44
    0xff,0xff,0xff, // 45-47
    0xff,0xff,0xff, // 48-50
    0xff,0xff,0xff, // 51-53
    0xff,0xff,0xff, // 54-56
    0xff,0xff,0xff, // 57-59
    0x02,0xff,0xff, // 60-62
	#endif

	#ifdef USE_SPI_DRIVE_RGBLED
    0x09,0x08, // 22-23
    0xff,0xff,0x01, // 24-26
    0xff,0xff,0xff, // 27-29
    0xff,0xff,0xff, // 30-32  //BZ   0x0b 、0x0c 改0XFF 		 //BZ   黑色遥控器（新遥控器） 和 白色遥控器BLE_ADV_REMOTE_MUSIC_LED一样的功能     若白色遥控器配对后，黑色遥控器则超一段时间内不能遥控
    0xff,0xff,0xff, // 33-35	 //BZ   0x0a改0XFF
    0xff,0xff,0xff, // 36-38
    0xff,0xff,0xff, // 39-41
    0xff,0xff,0xff, // 42-44
    0xff,0xff,0xff, // 45-47
    0xff,0xff,0xff, // 48-50
    0xff,0xff,0xff, // 51-53
    0xff,0x0b,0x0c, // 54-56   //BZ   0XFF改0x0b 、0x0c    //BZ   黑色遥控器（新遥控器） 和 白色遥控器BLE_ADV_REMOTE_MUSIC_LED一样的功能     若白色遥控器配对后，黑色遥控器则超一段时间内不能遥控
    0x0a,0xff,0xff, // 57-59		 //BZ   0XFF改0x0a
    0xff,0xff,0xff, // 60-62
    0xff,0xff,0xff, // 63-65
    0xff,0xff,0x02, // 66-68
	#endif

	#ifdef FAN_MOTOR
    0x01,0x02,0x03, //
    0X06,0x07,0x05,
    0x04,0x08,0x09,
    0x0a,0x0b,0x0c,
	#endif
};

#elif (ADV_BLE_KEY_TYPE == BLE_ADV_REMOTE_LED_FAN_FR902_UART_21_BUTTON2) // BZ	 FR902_UART_69D

#define PAIRING_KEY_DATA 0x16 // 0X12     //BZ  新21键 遥控器配对值为0X16

const u16 adv_ble_key_table[][KEY_EVENT_MAX] = {
    // FR902
    {MSG_LED_ON_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL}, //	,		//BZ   长按断开蓝牙  KEY_BT_DISCONNET
    {MSG_LED_NIGHT, MSG_LED_NIGHT, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},

    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},

    {MSG_LED_COLOR_TEMP, MSG_LED_COLOR_TEMP, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_RGBWY_MODE, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},

    {MSG_LED_BRIGHT_UP, MSG_LED_BRIGHT_UP, MSG_LED_BRIGHT_UP, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_TEMP_DOWN, MSG_SPILEDS_TEMP_DOWN, MSG_SPILEDS_TEMP_DOWN, KEY_NULL, KEY_NULL, KEY_NULL}, //{ MSG_SPILEDS_TEMP_UP,	MSG_SPILEDS_TEMP_UP,	  KEY_NULL, 	KEY_NULL,	  KEY_NULL, 	KEY_NULL},
    {MSG_SPILED_COLOR_SWITCH, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},                         //{ MSG_SPILEDS_USERMODE_LOOP_WITH_RGB,	MSG_SPILEDS_COLOR_RHYTHM,   KEY_NULL, 	KEY_NULL,   KEY_NULL,		KEY_NULL},
    {MSG_SPILEDS_SPEED_UP, MSG_SPILEDS_SPEED_UP, MSG_SPILEDS_SPEED_UP, KEY_NULL, KEY_NULL, KEY_NULL},

    {MSG_LED_BRIGHT_DOWM, MSG_LED_BRIGHT_DOWM, MSG_LED_BRIGHT_DOWM, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_TEMP_UP, MSG_SPILEDS_TEMP_UP, MSG_SPILEDS_TEMP_UP, KEY_NULL, KEY_NULL, KEY_NULL}, //{ MSG_SPILEDS_TEMP_DOWN,	MSG_SPILEDS_TEMP_DOWN,	  KEY_NULL, 	KEY_NULL,	  KEY_NULL, 	KEY_NULL},
    {MSG_SPILEDS_USERMODE_LOOP, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},                 //{ MSG_SPILEDS_USERMODE_LOOP_WITH_RGB,	USER_MSG_SPILEDS_COLOR_RHYTHM,   KEY_NULL, 	KEY_NULL,   KEY_NULL,		KEY_NULL},
    {MSG_SPILEDS_SPEED_DOWN, MSG_SPILEDS_SPEED_DOWN, MSG_SPILEDS_SPEED_DOWN, KEY_NULL, KEY_NULL, KEY_NULL},
};

const u8 ADVTab[] = {
    0x01,0x15,
    0x02,0x11,
    0x08,
    0X03,0x07,0x12,
    0X04,0x06,0x13,
    0x05,0x14,
    0X09,0x0A,0x0B,0x0C,
    0X0D,0x0E,0x0F,0x10,
}; // BZ

#elif (ADV_BLE_KEY_TYPE == BLE_ADV_REMOTE_LED_FAN_FR902_UART_21_BUTTON) // BZ	 FR902_UART_69D

#define PAIRING_KEY_DATA 0X16 // 0X12     //BZ  新21键 遥控器配对值为0X16

const u16 adv_ble_key_table[][KEY_EVENT_MAX] = {
    // FR902
    {MSG_LED_ON_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL}, //	{ MSG_LED_ON_OFF,		MSG_LED_ON_OFF, 	KEY_NULL,		KEY_NULL,		KEY_NULL,		KEY_NULL},		//BZ   长按断开蓝牙  KEY_BT_DISCONNET
    {MSG_LED_NIGHT, MSG_LED_NIGHT, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},

    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},

    {MSG_LED_COLOR_TEMP, MSG_LED_COLOR_TEMP, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_MUSIC_PP, KEY_BT_DISCONNET, KEY_BT_DISCONNET, KEY_NULL, KEY_NULL, KEY_NULL},

    {MSG_LED_BRIGHT_UP, MSG_LED_BRIGHT_UP, MSG_LED_BRIGHT_UP, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_TEMP_DOWN, MSG_SPILEDS_TEMP_DOWN, MSG_SPILEDS_TEMP_DOWN, KEY_NULL, KEY_NULL, KEY_NULL}, //{ MSG_SPILEDS_TEMP_UP,	MSG_SPILEDS_TEMP_UP,	  KEY_NULL, 	KEY_NULL,	  KEY_NULL, 	KEY_NULL},
    {MSG_SPILEDS_USERMODE_LOOP_WITH_RGB, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},              //{ MSG_SPILEDS_USERMODE_LOOP_WITH_RGB,	MSG_SPILEDS_COLOR_RHYTHM,   KEY_NULL, 	KEY_NULL,   KEY_NULL,		KEY_NULL},
    {KEY_MUSIC_PREV, KEY_VOL_UP, KEY_VOL_UP, KEY_NULL, KEY_NULL, KEY_NULL},

    {MSG_LED_BRIGHT_DOWM, MSG_LED_BRIGHT_DOWM, MSG_LED_BRIGHT_DOWM, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_TEMP_UP, MSG_SPILEDS_TEMP_UP, MSG_SPILEDS_TEMP_UP, KEY_NULL, KEY_NULL, KEY_NULL}, //{ MSG_SPILEDS_TEMP_DOWN,	MSG_SPILEDS_TEMP_DOWN,	  KEY_NULL, 	KEY_NULL,	  KEY_NULL, 	KEY_NULL},
    {USER_MUTIL_MSG_SPILEDS_COLOR_RHYTHM, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},       //{ MSG_SPILEDS_USERMODE_LOOP_WITH_RGB,	USER_MSG_SPILEDS_COLOR_RHYTHM,   KEY_NULL, 	KEY_NULL,   KEY_NULL,		KEY_NULL},
    {KEY_MUSIC_NEXT, KEY_VOL_DOWN, KEY_VOL_DOWN, KEY_NULL, KEY_NULL, KEY_NULL},
};

const u8 ADVTab[] = {
    0x01,0x15,
    0x02,0x11,
    0x08,
    0X03,0x07,0x12,
    0X04,0x06,0x13,
    0x05,0x14,
    0X09,0x0A,0x0B,0x0C,
    0X0D,0x0E,0x0F,0x10,
}; // BZ

#elif (ADV_BLE_KEY_TYPE == BLE_ADV_REMOTE_LED_FAN_FR902_UART) // BZ FR902_UART_69D

#define PAIRING_KEY_DATA 0X12

const u16 adv_ble_key_table[][KEY_EVENT_MAX] = {
    // FR902
    {MSG_LED_ON_OFF, KEY_BT_DISCONNET, KEY_BT_DISCONNET, KEY_NULL, KEY_NULL, KEY_NULL}, //	{ MSG_LED_ON_OFF,		MSG_LED_ON_OFF, 	KEY_NULL,		KEY_NULL,		KEY_NULL,		KEY_NULL},		//BZ   长按断开蓝牙  KEY_BT_DISCONNET
    {KEY_FAN_MOTOR_ON_OFF, KEY_FAN_MOTOR_ON_OFF, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_NIGHT, MSG_LED_NIGHT, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_TEMP_LOOP, MSG_TEMP_LOOP, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_SPILEDS_USERMODE_LOOP_WITH_RGB, MSG_SPILEDS_COLOR_RHYTHM, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_BRIGHT_LOOP, MSG_LED_BRIGHT_LOOP, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {MSG_LED_COLOR_TEMP, MSG_LED_COLOR_TEMP, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
    {KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL, KEY_NULL},
};

const u8 ADVTab[] = {
    0x01, 0x02,
    0x03,
    0X06, 0x07, 0x05,
    0x04,
    0x08, 0x09,
    0x0a,
    0x0b, 0x0c}; // BZ

#else

//#define PAIRING_KEY_DATA 			0x12
//#define USER_CODE 0x76
//const u16 adv_ble_key_table[][KEY_EVENT_MAX] = {
//
//};
//const u8 ADVTab[] = {
//    0x01,
//    0x02,
//    0x03,
//    0x06,
//    0x07,
//    0x05,
//    0x04,
//    0x08,
//    0x09,
//    0x0a, 0x0b,
//    0x0c,
//};

#endif

/*******************************************************************************
 * yk : 2.4G遥控器
*******************************************************************************/
#if 0

ADV_BLE_CODE adv_code;
static u8 key_up_timer_id = 0;
static u8 last_key_vaule = 0xff;	//yk：上个按下按键的在ADVTab中的索引
static u8 last_index = 0xff;		//yk：包序
static u16 key_timer = 0;			//yk：按键长按计时器
static u16 pair_key_timer = 0;		//yk：匹配计时器
static u8 save_timer_id = 0;		//yk：(匹配成功后)延时保存定时器
static u8 is_adv_ble_pari_en = 1;	//yk：匹配使能，上电20s之内可以匹配遥控器
static u16 yk_match_timer;			//yk: 添加匹配超时定时器(上电20s内可以匹配)
static u16 yk_match_end_timer;		//yk：添加匹配结束定时器
static u8 delay_save_cnt;


#define KEY_PAIR_TIMEOUT_S		(20)	//上电匹配超时时间，s
//------------------------------------------------------------------------------
void ble_remote_id_save_info(void)
{
    puts("ble_remote_id_save_info\n");

    save_timer_id = 0;
    syscfg_write(VM_BLE_KEY_INFO, &g_ble_key, sizeof(ble_key_info));
}

void ble_remote_id_read_info(void)
{
    int ret = 0;
    ret = syscfg_read(VM_BLE_KEY_INFO, &g_ble_key, sizeof(ble_key_info));
    if (ret != sizeof(ble_key_info)) {
        puts("ble_remote_id_read_info\n");
        memset(&g_ble_key, 0x00, sizeof(ble_key_info));
    }
}

//------------------------------------------------------------------------------
#if BYLE_UATR_ENABLE
#define BLE_KEY_CMD 0x88
static void ble_key_uart_cmd(u8 keyvaule, u8 key_event)
{
    u8 i;
    u16 check_sum = 0;
    u8 ble_key_cmd_table[FRAME_DATA_LEN] = {FRAME_HEAD1, FRAME_HEAD2, FRAME_ID, BLE_KEY_CMD, 0X00, 0x00, 0x00, 0x00, FRAME_END};
    ble_key_cmd_table[DATA1_OFSET] = keyvaule;
    ble_key_cmd_table[DATA2_OFSET] = key_event;
    for (i = 0; i < CHECK_SUM_OFSET; i++) {
        ble_key_cmd_table[CHECK_SUM_OFSET] += ble_key_cmd_table[i];
        ble_key_cmd_table[CHECK_SUM_OFSET + 1] ^= ble_key_cmd_table[i];
    }

    byle_uart_tx(ble_key_cmd_table, BYLE_UART_SEND_USER_CMD_TABLE);
    printf_buf(ble_key_cmd_table, BYLE_UART_SEND_USER_CMD_TABLE);
}
#endif

//------------------------------------------------------------------------------
void send_key_sys_event(u8 keyvaule, u8 key_event)
{
    printf("ble key_value: 0x%x, event: %d\n", keyvaule, key_event);

	#if BYLE_UATR_ENABLE
    ble_key_uart_cmd(keyvaule, key_event);
	#endif

    user_send_key_msg(adv_ble_key_table[keyvaule][key_event]);
}


u8 byle_key_long_time = 15;
u8 byle_key_hold_time = 10;
void set_ble_key_filter_time(u8 long_time, u8 hold_time)
{
    byle_key_long_time = long_time;
    byle_key_hold_time = hold_time;
}

void delay_save_ble_remote_id_save_info(u16 user_code)
{
    g_ble_key.remote_user_code = user_code;
	printf("key pair ok! user_code = 0x%X\n", user_code);
	//is_adv_ble_pari_en = 0;//yk：这里先注释，要不然匹配成功后会发按下消息，需改为等按键抬起才禁用匹配

    //yk：开启延时保存
    if (save_timer_id) {
        sys_hi_timeout_del(save_timer_id);
    }
    save_timer_id = sys_hi_timeout_add(0, ble_remote_id_save_info, 2000);

	//yk: 停止匹配超时定时器
    if(yk_match_timer) {
		sys_hi_timeout_del(yk_match_timer);
		yk_match_timer = 0;
    }

	//yk：匹配成功提示
	//os_taskq_post_event("yk_msg", 2, 4, 1);

	#ifdef USE_SPI_DRIVE_RGBLED
    led_set_flash(6);
	#endif

	#if MUSIC_LED
    led_set_flash(6);
	#endif
}

static void yk_match_end_callback(void *p)
{
	yk_match_end_timer = 0;
	is_adv_ble_pari_en = 0;//禁用匹配
	printf("key pair end\n");
}

static void key_up_check(void)
{
    if (last_key_vaule != 0xff) {
        printf("last_key_vaule up=%d\n", last_key_vaule);
        send_key_sys_event(last_key_vaule, KEY_EVENT_UP);
        last_key_vaule = 0xff;
        last_index = 0xff;
        key_timer = 0;
    }
    key_up_timer_id = 0;
}

void adv_ble_key(u8 *data, u8 len)
{
    u32 sys_id = 0;
    u16 manu_id = 0;
    u16 user_code = 0;
    u8 event = 0;
    u8 cur_index = 0;
    u8 key_event = KEY_EVENT_CLICK;
    u8 tkey = 0xff;			//yk：查找到的按键在表格中的索引
    u8 i;

	//--------------------------------------------------------------------------
	//yk：获取遥控器厂参数
    manu_id = (data[2] << 8) + data[3];
    if (manu_id != ADV_MANU_ID) {
        return;
    }
    sys_id = (data[4] << 24) + (data[5] << 16) + (data[6] << 8) + data[7];
    if (sys_id != ADV_SYS_ID) {
        return;
    }
	//printf_buf(data,len);

	//--------------------------------------------------------------------------
	//yk: 匹配遥控器
	#ifdef PAIRING_KEY_DATA
    if (data[12] == PAIRING_KEY_DATA && data[13] == 1 && is_adv_ble_pari_en) {
        pair_key_timer++;
        if (pair_key_timer == 15) {
//            printf("lkey long=%d\n", pair_key_timer);
            if (data[12] == PAIRING_KEY_DATA) {
                user_code = (data[9] << 8) + data[10];
                delay_save_ble_remote_id_save_info(user_code);
            }
        }

        //----------------------------------------------------------------------
		//yk：匹配成功以后，开启匹配结束定时器(松开匹配键约200ms后清除匹配使能标志)
		if(pair_key_timer>=15) {
			if (yk_match_end_timer) {
	            sys_hi_timeout_del(yk_match_end_timer);
	        }
	        yk_match_end_timer = sys_hi_timeout_add(0, yk_match_end_callback, 200);
		}
        //----------------------------------------------------------------------

        return;
    }
    pair_key_timer = 0;
    user_code = (data[9] << 8) + data[10];
    //yk：上电未匹配(g_ble_key.remote_user_code上电为0) or 匹配后才能使用，其他情况直接返回
    if (g_ble_key.remote_user_code && g_ble_key.remote_user_code != user_code) {
        return;
    }
	#endif

	//--------------------------------------------------------------------------
	//yk：查找按键索引
    for (i = 0; i < (sizeof(ADVTab) / sizeof(ADVTab[0])); i++) {
        if (ADVTab[i] == data[12]) { //
            tkey = i;
            break;
        }
    }
    if (tkey == 0xff) {
        printf("advkey=%d\n", data[12]);
    } else {
        pair_key_timer = 0;
        if (key_up_timer_id == 0) {
            key_up_timer_id = sys_timeout_add(0, key_up_check, 800);
        } else {
            sys_timer_re_run(key_up_timer_id);
        }

        cur_index = data[8]; //yk：包序

        if (last_key_vaule != tkey || last_key_vaule == 0xff) {//yk: 切换不同按键(键值变化)
            last_key_vaule = tkey;
            last_index = cur_index;
            key_timer = 0;
            printf("KEY_CLICK1=%d\n", last_key_vaule);
            send_key_sys_event(tkey, KEY_EVENT_CLICK);
        } else if (last_key_vaule == tkey && data[13] == 0 && last_index != cur_index) {//yk：同一个按键再次按下(包序变化)
            printf("KEY_CLICK2=%d\n", last_key_vaule);
            last_index = cur_index;
            send_key_sys_event(tkey, KEY_EVENT_CLICK);
        } else if (last_key_vaule == tkey && data[13] == 1) {//yk：按键长按(长按指示变化)
            last_index = cur_index;
            key_timer++;
            if (key_timer == byle_key_long_time) {
                printf("key long=%d\n", key_timer);
                send_key_sys_event(tkey, KEY_EVENT_LONG);
            } else if (key_timer % byle_key_hold_time == 0 && key_timer > byle_key_long_time) {
                printf("key hold=%d\n", key_timer);
                send_key_sys_event(tkey, KEY_EVENT_HOLD);
            }
        }
    }
}

void disable_adv_ble_pair(void)
{
	yk_match_timer = 0;
    is_adv_ble_pari_en = 0;
    printf("------------adv_ble_key match en timeout!------------\n");
}

int adv_ble_key_init(void)
{
    printf("------------adv_ble_key_ini------------\n");

	ble_remote_id_read_info();//yk：读取保存用户按键信息

    is_adv_ble_pari_en = 1;
    if(yk_match_timer) {
		sys_hi_timeout_del(yk_match_timer);
		yk_match_timer = 0;
    }
    yk_match_timer = sys_hi_timeout_add(NULL, disable_adv_ble_pair, KEY_PAIR_TIMEOUT_S * 1000);

    return 0;
}

#endif

/*******************************************************************************
 * yk : 微信小程序
*******************************************************************************/
#if ADV_BLE_KEY_TYPE == BLE_ADV_REMOTE_WECHAT_MP

#define MP_COMP_ID				(0x17)	//yk：客户id
#define MP_BRAND_ID				(0x01)	//yk：产品id
#define MP_DEV_TYPE				(0x04)	//yk：设备标识类型
#define MP_DEV_GROUP			(0x00)	//yk：标识分组号

static u8 is_adv_ble_pari_en = 1;	//yk：匹配使能，上电XXs之内可以匹配遥控器
static u16 match_en_timer;			//yk: 匹配使能超时定时器(上电XXs内可以匹配)
static u16 pair_key_cnt = 0;		//yk：匹配接收计数器
static u16 pair_end_timer = 0;		//yk：等待匹配完毕定时器（匹配按键抬起xx毫秒）
static u16 key_up_timer = 0;
static u8 last_cmd = 0xFF;
static u8 last_para0 = 0xFF;
static u8 last_para1 = 0xFF;
static u8 last_count = 0;

#define KEY_PAIR_TIMEOUT_S			(20)	//上电匹配超时时间，s
//------------------------------------------------------------------------------
static void save_key_info(void)
{
    printf("------------save_key_info------------\n");

    syscfg_write(VM_BLE_KEY_INFO, &g_ble_key, sizeof(ble_key_info));
}

static void read_key_info(void)
{
    int ret = 0;
    ret = syscfg_read(VM_BLE_KEY_INFO, &g_ble_key, sizeof(ble_key_info));
    if (ret != sizeof(ble_key_info)) {
        printf("\n------------no adv key info, set default!------------\n");
        memset(&g_ble_key, 0x00, sizeof(ble_key_info));
    }

    printf("------------addr=%08X------------\n",g_ble_key.address);
}

//------------------------------------------------------------------------------
static void pair_end_callback(void *p)
{
	pair_end_timer = 0;
	pair_key_cnt = 0;
	is_adv_ble_pari_en = 0;//禁用匹配
	printf("------------key pair end------------\n");
}

static void adv_ble_key_up_check(void)
{
    key_up_timer = 0;

	last_cmd = 0xFF;
	last_para0 = 0xFF;
	last_para1 = 0xFF;
	last_count = 0;
    printf("------------key up------------\n");
}

void adv_ble_key(u8 *data, u8 length)
{
	//	i:							0  1    2  3    4   5  6  7  8  9   10 11 12 13   14 15 16 17
	//安卓对码：					        11 07 ( 04 A5 | 0E 0E FF 0E 06 0D | 3A 70 29 A1 | 01 14 01 10 )
	//苹果对码：02 01 1A 02 0A 07   11 07 ( 0B 20 | 8B 8B 7A 8B 8A 88 | 58 70 5B A1 | 01 14 01 10 )
	//苹果清码：02 01 1A 02 0A 07   11 07 ( 75 E1 | 4A 4A BA 4A 48 49 | 58 70 5B A1 | 01 14 01 10 )
	//接收数据反向输出的
	//--------------------------------------------------------------------------
//	printf_buf(data,length);

	int offset = 0;
	if(length<18) {
		return;
	}
	//定位(11 07 |   ... 01 14 01 10)
	if( data[length-1-0]==0x10 &&
		data[length-1-1]==0x01 &&
		data[length-1-2]==MP_COMP_ID &&
		data[length-1-3]==MP_BRAND_ID &&
		data[length-1-16]==0x07 &&
		data[length-1-17]==0x11 ) {
		offset = length - 18;
	} else {
		return;
	}
	//头两个字节
//	if(data[0+offset]!=0x11 || data[1+offset]!=0x07){
//		return;
//	}

	//广播数据检查(len,ADType,CompID,Brand)
	u8 len = data[17+offset];
	u8 adType = data[16+offset];
	u8 compID = data[15+offset];
	u8 brand = data[14+offset];

	//Len=0x10, ADType=0x01, CompID=0x14, Brand=0x01
	if(len!=0x10 || adType!=0x01 || compID!=MP_COMP_ID || brand!=MP_BRAND_ID) {
//		printf("------------yk111------------\n");
		return;
	}

	//yk：数据解密
	u8 rand = data[3+offset] ^ 0xAB;
	u8 devType = data[9+offset] ^ rand;
	u8 count = data[8+offset] ^ rand;
	u8 group = data[7+offset] ^ rand;
	u8 cmd = data[6+offset] ^ rand;
	u8 para0 = data[5+offset] ^ rand;
	u8 para1 = data[4+offset] ^ rand;
	u8 crc = data[2+offset] ^ rand;

	//yk：devType,group检查
	if(	devType!=MP_DEV_TYPE || group!=MP_DEV_GROUP) {
		printf("------------yk222:------------\n");
		return;
	}

	//yk：Crc检查
	u8 check = devType + count + group + cmd + para0 + para1 + rand;
	if(check != crc){
		printf("------------yk333------------\n");
		return;
	}

	//yk：Address检查
	u32 addr = (u32)((data[13+offset]<<24) + (data[12+offset]<<16) + (data[11+offset]<<8) + data[10+offset]);//不知道为什么“<<”不用括号就结果为0
	//yk：对码指令 or 其他指令
	if((cmd==0xF0 || cmd==0xF1) && para0==0x00 && para1==0x00) {//清码、对码指令
		if(is_adv_ble_pari_en) {//允许对码、清码
			pair_key_cnt++;
	        if (++pair_key_cnt == 2) {//连续接收对码、清码到第二帧时，算接收成功，开始对码、清码
				if(cmd==0xF0) {//清码
					g_ble_key.address = 0;
					printf("------------clear addr:%08X------------\n",g_ble_key.address);
				} else if(cmd==0xF1) {//对码
					g_ble_key.address = addr;
					printf("------------match addr:%08X------------\n",g_ble_key.address);
				} else {
					return;
				}
				save_key_info();
				//yk：匹配成功后，清除上电匹配使能定时器
				if(match_en_timer) {
					sys_hi_timeout_del(match_en_timer);
					match_en_timer = 0;
			    }
			    //yk：发出对码、清码成功消息
				os_taskq_post_event("yk_msg", 4, YK_MSG_BLE_24G, cmd, para0, para1);
	        }

	        //------------------------------------------------------------------
			//yk：匹配成功以后，开启匹配结束定时器(松开匹配键约200ms后清除匹配使能标志)
			if(pair_key_cnt>=2) {
				if (pair_end_timer) {
		            sys_hi_timeout_del(pair_end_timer);
		        }
		        pair_end_timer = sys_hi_timeout_add(0, pair_end_callback, 200);
			}
		}

		return;
	} else {//其他指令(地址码相同 or 是后门指令[低3字节为0]时有效)
		pair_key_cnt = 0;
		if((addr != g_ble_key.address) && ((addr&0x00FFFFFF) != 0x00000000)) {
			return;
		}
	}

	//printf_buf(data,length);
//	printf("\nframe data:\n%02X %02X %02X %02X %08X %02X %02X %02X %02X %02X %02X %02X %02X\n",
//		len,adType,compID,brand,addr,devType,count,group,cmd,para0,para1,rand, crc);

	//--------------------------------------------------------------------------
	//yk：解析操作
	if(key_up_timer) {
		sys_hi_timeout_del(key_up_timer);
		key_up_timer = 0;
	}
	key_up_timer = sys_hi_timeout_add(NULL, adv_ble_key_up_check, 800);

	//yk: 命令变化
    if (cmd != last_cmd || para0 != last_para0 || para1 != last_para1) {
        last_cmd = cmd;
        last_para0 = para0;
        last_para1 = para1;
        last_count = count;
        printf("------------new Cmd: (%02X,%02X,%02X : %02X)------------\n", cmd, para0, para1, count);
        os_taskq_post_event("yk_msg", 4, YK_MSG_BLE_24G, cmd, para0, para1);

  	//yk: 同一个命令再次按下了（包序变化）
    } else if (count != last_count) {
    	last_count = count;
        printf("------------new Cnt: (%02X,%02X,%02X : %02X)------------\n", cmd, para0, para1, count);
        os_taskq_post_event("yk_msg", 4, YK_MSG_BLE_24G, cmd, para0, para1);
	} else {
		//
	}
}

/*******************************************************************************
 * yk : 初始化
*******************************************************************************/
void adv_ble_key_match_en_timeout(void)
{
	match_en_timer = 0;
    is_adv_ble_pari_en = 0;
    printf("------------adv_ble_key match en timeout!------------\n");
}

int adv_ble_key_init(void)
{
    printf("------------adv_ble_key_ini------------\n");

	read_key_info();//yk：读取保存用户按键信息

    is_adv_ble_pari_en = 1;
    if(match_en_timer) {
		sys_hi_timeout_del(match_en_timer);
		match_en_timer = 0;
    }
    match_en_timer = sys_hi_timeout_add(NULL, adv_ble_key_match_en_timeout, KEY_PAIR_TIMEOUT_S * 1000);

    return 0;
}


#endif


#endif // ADV_BLE_KEY_ENABLE


