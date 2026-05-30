#ifndef _BYLE_CFG_H_
#define _BYLE_CFG_H_


#define BYLE_STUDIO_UI_EN 0


/*******************************************************************************
 * yk :
 ******************************************************************************/
#if 1

// flash 512：  中英定制词条260K  高性能  大模型+2.4G 遥控器，不带提示音
// flash 1M:	中英定制词条300K 超高性能  大模型+2.4G 遥控器+TWG 提示音+红外码库
// flash 1M:	中英定制词条180K  性能小模型+2.4G 遥控器+TWG 提示音+红外码库+蓝牙音乐A2DP
// flash 1M: 	中英定制词条300K 超高性能  大模型+MP3  提示音+红外码库

//u8 = mp3 + 15K解码 + 500k模型 + 降噪
//u8 = 		 10K解码 	 + 800k模型 + 降噪
/*******************************************************************************/
#define KwsA_FAN_LIGHT_492_LIB 1

#define kwsB2_Air2_Conditioner_lib 54
#define kwsB1_Spanish_light_rgb_lib_v3 53
#define KwsA_switch_S1_lib 2
#define KwsA_Grammar_max 50
#define KwsA_FAN_LIGHT_D1_LIB 55
#define KwsA_HEATER_H1_LIB 56
#define KwsA_LIGHT_EN_E1_LIB 57
#define kwsA_Air_Conditioner_K1_lib 58
#define kwsA_music_M1_LIB 59
#define kwsA_light_libC2_lib 60
#define KwsA_LIGHT_EN_E3_LIB 61
#define kwsA_LIGHT_K2_lib 62

#define kwsA_MUSIC_BOX_M2_lib 63
#define KwsA_Light_Ac_Fan_K3_LIB 64
#define KwsA_teabar_LIB 65
#define KwsA_induction_cooker_LIB 66
#define KwsA_cooker_hood_LIB 67
#define KwsA_heater_desk_LIB 68
#define KwsA_FAN_LIGHT_F1_LIB 69
#define KwsA_FAN_F5_LIB 70
#define KwsA_FAN_YK_LIB 71

// 通用模型
#define KwsA_USE_SDK_LIB 108
// 自动匹配 训练库
#define KwsA_Auto_Match_LIB 109
#define KwsE_lamp_L1_lib   180

#define FLASH_512 0
#define FLASH_1M 1
#define FLASH_2M 2
#define FLASH_4M 3

#define SIZE_SDK 0
//#define SIZE_SSS 1
//#define SIZE_SS 2
#define SIZE_S 3
#define SIZE_M1 4 //  512 flash IC 空间不够SIZE_M 转SIZE_M1,节省空间
#define SIZE_M 5
#define SIZE_L 6
#define SIZE_XL 7
#define SIZE_XXL 8

#define kwsA 0
#define kwsB1 1 // 小语种
#define kwsB2 2 // 中文
#define kwsB3 3 //

#define kwsC 4
#define kwsE 5

#define kwsA_AEC 1
#define kwsB_AEC 2
#define kwsB_ES 3
#define kwsB_AEC_ES 4
#define kwsC_AEC 5
#define UART_AEC 6
#define kwsB_AEC_OR_ES 7

#define lib_irA 0
#define lib_irB 1
#define lib_irC 2

#define TTS_A 0
#define TTS_B 1

#define MIC_ANS_OFF 0
#define MIC_ANS_A 1
#define MIC_ANS_B 2
#define MIC_ANS_C 3

// 功放控制类型
#define DISABLE_MUTE 0
#define LOW_MUTE 1
#define HIGH_MUTE 2
#define AB_D_ONE_PIN_CTL 3
#define HH98XX_CTL 4
#define LTK53XX_CTL 5
#define MA12070_PA 6

// 风扇 控制方式
#define FAN_MOTOR_CTL_3_IO 1
#define FAN_MOTOR_CTL_PWM_IO 2
#define FAN_MOTOR_CTL_BLDC_ACM6753 3
#define FAN_MOTOR_CTL_UART_IO 4

#define DOT_OFF_LED 0
#define DOT_60821_UART_LED 1
#define DOT_AC101C0_LED 2
#define DOT_AC101C8_LED 3

// ble   广播遥控器
#define BLE_ADV_REMOTE_12KEY_LED 1      // 2.4G 遥控器功能类型  12键小米
#define BLE_ADV_REMOTE_12KEY_BOX 2      // 2.4G 遥控器功能类型  12键小米 音箱
#define BLE_ADV_REMOTE_24KEY_FAN 3      // 24 按键 风扇灯
#define BLE_ADV_REMOTE_LED_FAN_21_key 4 // yk：白色21键
#define BLE_ADV_REMOTE_WECHAT_MP 5      // yk：微信广播小程序

#define BLE_ADV_REMOTE_LED_FAN 11 // 2.4G 遥控器功能类型
#define BLE_ADV_REMOTE_LED 12
#define BLE_ADV_REMOTE_LED_FAN_24_key 13 // 24 按键

// 按键表
#define IDLE_POWER_KEY 0
#define POWER_MODE_KEY 1
#define EQ_MODE_KEY 2
#define NEXT_VOLUP_KEY 3
#define PREV_VOLDM_KEY 4
#define NEXT_KEY 5
#define PREV_KEY 6
#define PLAY_KEY 7
#define TWS_KEY 8
#define ENCODER_TYPE_KEY 9
#define LED_ENABLE_KEY 10
#define CHANGE_TWS_MODE 11
#define SPI_LED_KEY 12
#define ECHO_KEY 13
#define TEMPERATURE_SET_KEY 14
#define MASSOR_MODE_KEY 15
#define ENCODER2_TYPE_KEY 16
#define REC_KEY 17
#define REP_KEY 18
#define MIC_PITCH_KEY 19
#define PLAY_CH_EN_KEY 20
#define BASS_KEY 21
#define TALK_KEY 22
#define PLAY_ONLY_KEY 23
#define MIC_FIRST_KEY 24
#define LED_FIRST_KEY 25
#define MODE_IDLE_POWER_KEY 26
#define POWER_KEY 27
#define MODE_KEY 28
#define MUTE_KEY 29
#define POWER_PP_KEY 30
#define VOLUP_NEXT_KEY 31
#define VOLDM_PREV_KEY 32
#define FOLDER_PLAY 33
#define LED_MODE_KEY 34

#define BYLE_BOX_ADKEY_NUM 35

#define ENGINE_KWS_MODE_WAKEUP 0 // 需要唤醒 ENGINE_KWS_MODE_WAKEUP
#define ENGINE_KWS_MODE_CMD 1    // 不需要唤醒ENGINE_KWS_MODE_CMD
#define ENGINE_KWS_MODE_INVALID 2

#define Byle_Authorization_keyI 0X11 // 蓝牙音乐
#define Byle_Authorization_keyF 0X0F // 小语种
#define Byle_Authorization_keyS 0X1B // SDK API 录音训练通用版本+通用版本可修改词条
#define Byle_Authorization_keyT 0X1C /// 红外码库+蓝牙音乐

#define NO_APP 0
#define ILINK_APP 1
#define BTLIGHT_APP 2     // BT LIGHT
#define BTLINK_APP 3      // BT LINK
#define Beat_Boom_APP 4   // Beat_Boom
#define TTS_APP 5         // TTS
#define RADAR_APP 6       // RADAR
#define DIY_DISPLAY_APP 7 // led 文字显示
#define KWS_LAMP_APP 8    // 智能语音灯
#define MASSER_APP 9      // 颈部按摩仪
#define HOT_APP 10        // 颈部按摩仪

#define BYLE_MAX_APP 29
#define QUANMIN_APP 30 // 全民歌曲app
#define TUYA_APP 31    // 涂鸦app

#define IR_MUSIC_NOR_LED 1
#define IR_ADJ_WYRGB 2

#if BYLE_STUDIO_UI_EN
#include "byle_studio_cfg.h"
#else
// 取消board_XX_.h   部分常用 定义
#undef TCFG_USER_BT_CLASSIC_ENABLE
#define TCFG_USER_BT_CLASSIC_ENABLE 1
#undef TCFG_UART0_ENABLE
#undef TCFG_UART0_TX_PORT
#undef TCFG_APP_BT_EN // KWS 默认关闭蓝牙
#endif

#endif

/*******************************************************************************
 * yk : SDK总宏选择
 ******************************************************************************/
//#define BYLE_KWS_Spanish_KEY_J
//#define JLC_2301_U326E4_CH_V15
//#define JLC_2301_U326E4_Spanish_V15

//#define US324_irA_kwsA_180_K1lib_ch_WYRGB_V11
//#define US328_irA_kwsA_300_K1lib_ch_WYRGB_V11
//#define US325_irA_kwsB2_Air2lib_ch_WYRGB_V11
//#define US328_irA_kwsA_300_K1lib_ch_WYRGB_V11_BT
//#define US328_irA_kwsA_300_K2lib_ch_38K_IR

//#define BYLE_KWSA_SDK_DEMO

//#define BYLE_KWSA_SDK_DEMO_24G
//#define MBLX_WY001
//#define AC_ZERO_ADJ_LED_DMEO

//#define BYLE_KWSA_FAN_F2
//#define BYLE_KWS_SWITCH_demo
//#define BYLE_KWSA_ENLISH_SDK_DEMO
//#define BYLE_APP_TO_UART_DEMO
//#define BYLE_KWSA_SDK_BT_DEMO
//#define BY58_KWSB_AEC_AC_K2_BT_V1
//#define BYLE_TTS_DEMO
//#define BY58_KWSB_AEC_BT_demo_V1
//#define BY59_KWSB_AEC_BT_V1

//#define SPI_AND_WY_LED

/*----------------------------------------------------------------------------*/
// YK自定义Demo:
#define YK_KWSA_NOR_DEMO

/*******************************************************************************
 *								YK项目配置
*******************************************************************************/
#if BYLE_STUDIO_UI_EN == 0
// 用户ID:
#define BYLE_SDK_USE_ID         "userMjAyMzA0MTExNDE5NDMV2zv0e7KXOvY"

// SDK信息：
#define	YK_SDK_INFO             "yk000_ykzn\\01_demo"
#define	YK_SDK_TYPE             "byles_sdk_public-master20250421_yk"

//------------------------------------------------------------------------------
//yk：此处的byleU8不是具体的类型，C无法比较，故在不影响原SDK基础上，自定义一个YK_IC_TYPE
#define YK_U8					(0)
#define YK_E8					(1)
#define YK_E4					(2)
#define YK_D4					(3)

#define	YK_IC_TYPE				YK_E8	//选择芯片类型

#if YK_IC_TYPE==YK_U8
#define	SDK_IC_TYPE				byleU8
#else
#define	SDK_IC_TYPE				byleE8
#endif

#endif //BYLE_STUDIO_UI_EN


/******************************************************************************/
#ifdef YK_KWSA_NOR_DEMO

/* 串口配置 */
#define YK_MCU_COM_EN
#ifdef 	YK_MCU_COM_EN
#define	UART0_ENABLE
#define	UART0_BAUD							(9600)
#define UART0_TX_PIN 						IO_PORTC_04 //IO_PORTC_02
#define UART0_RX_PIN						IO_PORTC_05 //不使用时，填-1，即: NO_CONFIG_PORT
#define UART0_RX_FRAME_LEN					16			//产生RT中断长度
#define UART0_RX_TIMEOUT					30			//产生OT中断时间
#if (UART0_RX_PIN != NO_CONFIG_PORT)
#define	YK_MCU_RX_EN
#endif
#endif

/* 自定义唤醒逻辑 */
//#define YK_ASR_MODE_EN

/* PWM指示灯 */
//#define YK_PWM_LED_EN

/* 交流灯头 */
//#define YK_AC_LAMP_EN

/* IO收发 */
//#define YK_IO_SND_EN
//#define YK_IO_RCV_EN

/* 按键 */
//#define YK_IO_KEY_EN
//#define YK_ADC_KEY_EN

/*-------------以下可选功能Demo------------------*/
/* WYRGB灯Demo，【注】新unisound文件夹拷贝后，先执行Byle_build_pre.bat后再开下面*/
//#define YK_WYRGB_DEMO

/* 红外收发Demo */
//#define YK_IR_EMITTER_DEMO

/* 蓝牙2.4G配置(不能使用mp3播报，否则会内存不足死机) */
//#define YK_BLE_24G_DEMO

/* 蓝牙APP配置 */
#define YK_BLE_APP_DEMO

/* 低功耗开关机配置 */
//#define YK_LOW_POWER_DEMO

/*-------------语音识别相关配置------------------*/
/* 降噪开关【注意：有播报时，就不要开降噪，因为串口打断播报直接打断语音识别都有问题！！】 */
#define MIC_ANS_TYPE						MIC_ANS_OFF	// 降噪类型： MIC_ANS_OFF, MIC_ANS_A
#define ANS_WORK_MODE						ANS_MODE_ENHANCE_ONLY	// 降噪工作模式

/* 提示音 */
#define KWS_TONE_EN							1	// 0-关，1-开
#define YK_DISABLE_SYS_PWR_TONE				//yk：不播系统上电播报音，在power_on.c中直接进入power_on_init()，代码中决定是否播报

/* 配置识别库 */
#define Byle_Kws_Lib_Type					KwsA_USE_SDK_LIB//KwsA_cooker_hood_LIB//KwsA_USE_SDK_LIB
#define Fix_Lib_size						SIZE_L
#define Fix_Lib_language					"cn"	//中文or英文："cn/en"

#define	YK_KWSA_ASR_DEMO

#endif

/*--------------------------【WYRGB灯模块配置】-------------------------------*/
#ifdef YK_WYRGB_DEMO

#define MUSIC_LED 							1
//#define WY_LED								1
#define BYLE_kws_music_led
#define US32E_WYRGB_V11

#endif

/*--------------------------【红外收发模块配置】------------------------------*/
#ifdef YK_IR_EMITTER_DEMO

//红外授权文件配置：
#define irA_tnk_file 						file--authrun-AC696X-id-127_irA_ykzn.tkn

#define BYLE_IR_EMITTER_ENABLE				1
#define IR_LIB_TYPE 						lib_irA
#define IR_EMITTER_PORT 					IO_PORTA_03
#define IR_EMITTER_PWM_TIMER				BL_TIMER4
#define IR_EMITTER_PWM_OUTPUT_CHANNEL 		USE_OUTPUT_CHANNEL_0

#define IR_LEARN_ENABLE						1			//空调匹配、单键学习使能
#define IR_RECEIVE_IO                       IO_PORTA_04

//#define EN_FAN_IR
//#define EN_TV_IR
//#define EN_LAMP_IR

//#define IR_LEARN_BY_YK_PROCESS				//自定义红外单键学习流程

#define AC_TONE

#ifndef CONFIG_VM_LEAST_SIZE
#define CONFIG_VM_LEAST_SIZE				16K	//20个红外按键需8K VM空间
#endif

#if TCFG_APP_BT_EN
#define KWS_DECODER_BUF_SIZE 				(10 * 1024)
#undef TCFG_EQ_ENABLE
#define TCFG_EQ_ENABLE 						0 // 支持EQ功能,EQ总使能
#endif

#endif

/*--------------------------【蓝牙2.4G模块配置】------------------------------*/
#ifdef YK_BLE_24G_DEMO

#define YK_BLE_24G_EN						//使能yk BLE-2.4G逻辑相关代码

#define TCFG_APP_BT_EN 						0
#define ADV_BLE_KEY_ENABLE					1
#define ADV_BLE_KEY_TYPE 					BLE_ADV_REMOTE_WECHAT_MP
#define CONFIG_SOUNDBOX_FLASH_256K

#endif

/*--------------------------【蓝牙APP模块配置】-------------------------------*/
#ifdef YK_BLE_APP_DEMO

#define YK_BLE_APP_EN						//使能yk BLE-APP逻辑相关代码

#define BLE_DEV_NAME 						"BLE-Heat"	// BLE-蓝牙名称
#define TCFG_APP_BT_EN 						0 			// 打开蓝牙共存，需要用小模型的语音识别库
#define BYLE_APP_ENABLE						1
#define BYLE_APP_TYPE 						BTLIGHT_APP

#undef TCFG_EQ_ENABLE
#define TCFG_EQ_ENABLE 						0 // 支持EQ功能,EQ总使能

#undef TCFG_SYS_LVD_EN
#define TCFG_SYS_LVD_EN 					0 // 电量检测使能

#endif

/*--------------------------【蓝牙音乐模块配置】------------------------------*/
#ifdef YK_KWSA_BT_DEMO

#define TCFG_APP_BT_EN 						1 				// 打开蓝牙共存，需要用小模型的语音识别库
#undef TCFG_USER_BT_CLASSIC_ENABLE
#define TCFG_USER_BT_CLASSIC_ENABLE 		1 				// 带蓝牙音乐
//#define BYLE_APP_TYPE 						BTLIGHT_APP 	// 带app
#define BT_DEV_NAME 						"BT Light"

#endif

/*--------------------------【低功耗开关机配置】-------------------------------*/
#ifdef YK_LOW_POWER_DEMO

#define TCFG_IOKEY_ENABLE					1
#define TCFG_IOKEY_POWER_CONNECT_WAY 		ONE_PORT_TO_LOW 	// 按键一端接低电平一端接IO
#define TCFG_IOKEY_POWER_ONE_PORT 			IO_PORTB_01        	// IO按键端口
#undef  TCFG_POWER_ON_NEED_KEY
#define TCFG_POWER_ON_NEED_KEY				1					//是否需要按按键开机配
#define WAKE_UP_PORT 						IO_PORTB_01
#define SHORT_KEY_TO_POWER_ON				//短按即可开机,不定义则需长按开机，长按时间在init.c中设置

#endif

/*--------------------------【基础语音识别 & 默认配置】-----------------------*/
#ifdef YK_KWSA_ASR_DEMO

//授权文件配置：
//需要使用自己多算法账号登陆：  https://fmfile.jieliapp.com/user/login    ，下载对应的tnk 文件 指定对应序号
#define byle_tnk_file   					file--authrun-AC696X-id-317_keyS_ykzn.tkn
#define kwsA_tnk_file	  					file--authrun-AC696X-id-318_kwsA_ykzn.tkn
//可以指定key，更换烧录器
//#define fix_key_file						byle_622.key

/*-------------------------------------*/
//库文件配置：Kws库类型_语言_大小_授权方式.a (例如：KwsA_USE_SDK_LIB_cn_SIZE_M_keyS.a) --> lib_kwsA.a
//Byle_Kws_Lib_Type为KwsA_USE_SDK_LIB时，默认使用SDK生成的参数：Kws_Lib_Type, Kws_Lib_size, Kws_Lib_language
#ifndef Byle_Kws_Lib_Type
#define Byle_Kws_Lib_Type					KwsA_USE_SDK_LIB	//指定库类型
#endif

#ifndef Fix_Lib_size
#define Fix_Lib_size						SIZE_M    			//指定库的大小，覆盖默认的Kws_Lib_size
#endif

#ifndef Fix_Lib_language
#define Fix_Lib_language					"cn" 				//指定中英文，覆盖默认的Kws_Lib_language
#endif

#ifndef Byle_Authorization_file
#define Byle_Authorization_file 			Byle_Authorization_keyS
#endif

/*-------------------------------------*/
#define BYLE_KWS_ASR

#ifdef YK_ASR_MODE_EN //自定唤醒模式时
#define KWS_CMD_MODE 						ENGINE_KWS_MODE_CMD				//默认模式
#define YK_INIT_MODE						ENGINE_KWS_MODE_CMD				//上电模式
#else
#define KWS_CMD_MODE 						ENGINE_KWS_MODE_WAKEUP			//默认模式
#define YK_INIT_MODE						ENGINE_KWS_MODE_WAKEUP			//上电模式
#endif

/*-------------------------------------*/
//串口打印：
#undef TCFG_UART0_ENABLE
#define TCFG_UART0_ENABLE 					1
#define TCFG_UART0_TX_PORT 					IO_PORT_DM

/*-------------------------------------*/
//低压(关机)检测
#undef TCFG_SYS_LVD_EN
#define TCFG_SYS_LVD_EN 					0 			//电量检测使能

#if TCFG_SYS_LVD_EN
#define LOW_POWER_SHUTDOWN                  290			//低电直接关机电压
#define LOW_POWER_OFF_VAL                   300			//低电关机电压
#define LOW_POWER_WARN_VAL                  300			//低电提醒电压
#define LOW_POWER_WARN_TIME                 (60 * 1000)	//低电提醒时间
#endif

/*-------------------------------------*/
// 配置VM区大小
#if (YK_IC_TYPE==YK_E4) || (YK_IC_TYPE==YK_D4)
#define CONFIG_VM_LEAST_SIZE				4K
#else
#define CONFIG_VM_LEAST_SIZE				8K
#endif

/*-------------------------------------*/
//提示音
#if KWS_TONE_EN

//yk：根据IC类型定义左右声道和功放控制脚
#if (YK_IC_TYPE==YK_U8)
#define TCFG_AUDIO_DAC_CONNECT_MODE			DAC_OUTPUT_MONO_R
#define MUTE_PORT 							IO_PORTB_03
#define MUTE_TYPE  							HIGH_MUTE
#else	//D4 E4 E8
#define TCFG_AUDIO_DAC_CONNECT_MODE			DAC_OUTPUT_MONO_L
#define MUTE_PORT 							IO_PORTA_00
#define MUTE_TYPE  							HIGH_MUTE
#endif

#ifdef YK_BLE_24G_DEMO		//蓝牙2.4G情况：当前版本需要选择twg，选mp3会内存不足
#define BYLE_KWS_TONE_MP3_EN				0	// mp3高音质
#define BYLE_KWS_TONE_TWS_EN				0	// wts低音质
#define BYLE_KWS_TONE_TWG_EN				1	// wtg最低音质
#else						//正常情况
#define BYLE_KWS_TONE_MP3_EN				1	// mp3高音质
#define BYLE_KWS_TONE_TWS_EN				0	// wts低音质
#define BYLE_KWS_TONE_TWG_EN				0	// wtg最低音质
#endif

#if BYLE_KWS_TONE_MP3_EN
#ifndef fix_tone_file
#define fix_tone_file 						..\apps\bylesdk\byle_kws_app\kwsA_source\kwstone.cfg  //mp3
#endif
#endif

#if BYLE_KWS_TONE_TWS_EN
#ifndef fix_tone_file
#define fix_tone_file 						..\apps\bylesdk\byle_kws_app\kwsA_source\tone_wts.cfg  //wts(需要用工具重新生成)
#endif
#endif

#if BYLE_KWS_TONE_TWG_EN
#ifndef fix_tone_file
#define fix_tone_file 						..\apps\bylesdk\byle_kws_app\kwsA_source\tone_wtg.cfg  //wtg(需要用工具重新生成)
#endif
#endif

#define SYS_DEFAULT_VOL 					25	// 系统默认音量
#undef APP_AUDIO_STATE_WTONE_BY_MUSIC
#define APP_AUDIO_STATE_WTONE_BY_MUSIC 		1
#undef TONE_MODE_DEFAULE_VOLUME
#define TONE_MODE_DEFAULE_VOLUME 			0	// 0:提示音不使用默认音量； >0:默认提示音音量值

#endif//KWS_TONE_EN


#endif	//YK_KWSA_ASR_DEMO


/*---------------------------【消息任务定义】---------------------------------*/
#if defined(YK_IO_KEY_EN) || 		\
	defined(YK_ADC_KEY_EN) || 		\
	defined(YK_IO_RCV_EN) ||		\
	defined(YK_ASR_MODE_EN) ||		\
	defined(YK_BLE_APP_EN) || 		\
	defined(YK_BLE_24G_EN)
#define YK_MSG_TASK_EN
#endif



/*******************************************************************************
 * yk : 						示例配置
 ******************************************************************************/
#ifdef SPI_AND_WY_LED

#define BT_DEV_NAME   "BT Light"
#define  MUTE_PORT  IO_PORTA_00
#define  ENABLE_HIGH_MUTE
#define TCFG_APP_BT_EN						1   ///打开蓝牙共存，需要用小模型的语音识别库
#define BYLE_APP_TYPE  BTLIGHT_APP
#define WY_LED  1
//#define MUSIC_LED 1

#define SAVE_ALL_COLOR
#define LED_WY_PWM_FRE  2000
#define LED_W_PORT  IO_PORTA_04//IO_PORTC_04
#define LED_Y_PORT IO_PORTB_07//IO_PORTC_05
#define  LEDY_PWM_TIMER   BL_TIMER5
#define  LEDY_PWM_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_2
#define  LEDW_PWM_TIMER   BL_TIMER2
#define  LEDW_PWM_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_1
#define  LED_SPI_CTL_PORT    IO_PORT_DM
#define POWER_ON_DEFAULT_VOL  MAX_SYS_VOL
#define DISABLE_POWER_ON_TONE

//#define ENABLE_GET_MIC_ENERGY
#define USE_SPI_DRIVE_RGBLED
#define USE_FOR_CIRCLE_LIGHT
#define USE_LOW_DATA_SPI_TRANSFER
#define RGBLED_LED_NUM   32
#define A_REEL_CHIPNUM   RGBLED_LED_NUM
#define LED_ONEWIRE_CHIP_TYPE  LEDS_CC16703//LEDS_CC16703 //LEDS_WS2811 //0 //

#define  IR_TYPE  JKS_ZSY_IR
#define  MUTE_PORT  IO_PORTA_00
#define  ENABLE_HIGH_MUTE

#endif

#ifdef BYLE_KWSA_SDK_BT_DEMO
#define BT_DEV_NAME   "BT Light"
#define  MUTE_PORT  IO_PORTA_00
#define  MUTE_TYPE  HIGH_MUTE
#define TCFG_APP_BT_EN						1   ///打开蓝牙共存，需要用小模型的语音识别库
#define BYLE_APP_ENABLE 1
#define BYLE_APP_TYPE  BTLIGHT_APP
#undef	TCFG_EQ_ENABLE
#define TCFG_EQ_ENABLE					0	 //支持EQ功能,EQ总使能
#undef TCFG_SYS_LVD_EN
#define TCFG_SYS_LVD_EN						1  //电量检测使能
//#define MUSIC_LED 1
#define USB_RGB_LIGHT
//#define BYLE_kws_music_led
#define LED_W_PORT IO_PORTC_04
#define LED_Y_PORT  IO_PORTC_05
#define BYLE_KWSA_SDK_DEMO


#endif

#ifdef  BYLE_KWSA_FAN_F2
#define  byle_kws_FAN_LIGHT_D1_LIB_H
#define BYLE_KWSA_SDK_DEMO
#define Byle_Kws_Lib_Type     KwsA_FAN_LIGHT_F1_LIB//    KwsA_Light_Ac_Fan_K3_LIB
#define Fix_Lib_size   SIZE_M1//SIZE_M
#define Fix_Lib_language  "cn"
#endif

#ifdef BYLE_KWSA_ENLISH_SDK_DEMO
#define Byle_Kws_Lib_Type        KwsA_LIGHT_EN_E3_LIB
//#define byle_KwsA_LIGHT_EN_E3_LIB_H
#define byle_KwsA_LIGHT_EN_E1_LIB_H
#define Fix_Lib_size   SIZE_M1
#define Fix_Lib_language  "en"
#define  BYLE_KWSA_SDK_DEMO
#define MUSIC_LED 1
#define USB_RGB_LIGHT
#define BYLE_kws_music_led
#define LED_W_PORT IO_PORTC_04
#define LED_Y_PORT  IO_PORTC_05
#endif



#ifdef  BYLE_KWSA_SDK_DEMO
//#define TCFG_APP_BT_EN						1

//#define MIC_ANS_TYPE  MIC_ANS_C//MIC_ANS_C// //降噪 20K RAM
//#define USER_UART_UPDATE_ENABLE 1


#define Fix_Lib_size   SIZE_L//直接指定库的大小，默认关闭根据unisound对应库类型
//#define Byle_Kws_Lib_Type		 KwsA_FAN_LIGHT_D1_LIB//	直接指定库类型，默认关闭根据unisound对应库类型
//#define Fix_Lib_language  "en" //  如果指定是通用库KwsA_USE_SDK_LIB 需要指定语音 en 英文  cn 中文s

#ifndef Byle_Kws_Lib_Type
#define  Byle_Kws_Lib_Type  KwsA_USE_SDK_LIB     // 云端 生成算法库  ：第一步:从copy  unisound文件夹
#endif
//#define BYLE_UATR_ENABLE
#define BYLE_UATR_TX_PIN   IO_PORTC_04//IO_PORTC_04//IO_PORTC_04// IO_PORT_DP//IO_PORTC_04//IO_PORT_DP//IO_PORTA_04                 //IO_PORTB_09// IO_PORTC_00
#define BYLE_UATR_RX_PIN   IO_PORTC_05//IO_PORT_DM// IO_PORTC_05// IO_PORT_DM//IO_PORTC_03            //IO_PORTB_10
#define BYLE_UART_BAUD 9600
#define BYLE_UATR_FRAME_LEN 32
#define BYLE_UATR_TIME_OUT  16 //ms
#define BYLE_KWS_ASR
#define  KWS_CMD_MODE  ENGINE_KWS_MODE_WAKEUP


#undef  TCFG_UART0_ENABLE
#define TCFG_UART0_ENABLE					1//ENABLE_THIS_MOUDLE                     //串口打印模块使能
#define TCFG_UART0_TX_PORT  				IO_PORT_DM//串口发送脚配置
//#define NEW_KWS_CMD_SCORE_THRED       (1.75)  //  可以在这修改灵敏
//#define NEW_KWS_WAKEUP_SCORE_THRED       (2.75)

#undef TCFG_SYS_LVD_EN
#define TCFG_SYS_LVD_EN						0  //电量检测使能

#define KWS_TONE_EN 1
#define  BYLE_KWS_TONE_MP3_EN 1 // 可以选择MP3  TWG格式(需要用工具重新生成)

//#define  KWS_TONE_PASSIVE_EN  1// 语音通过串口被动播放

#if KWS_TONE_EN
#define  MUTE_TYPE  HIGH_MUTE
#define  MUTE_PORT	IO_PORTB_03//IO_PORTA_00 // BY51 串口板子

#define TCFG_AUDIO_DAC_CONNECT_MODE			DAC_OUTPUT_MONO_R	//yk：T8/U8-右声道，E4/E8-左声道，未定义默认左声道

#if  BYLE_KWS_TONE_MP3_EN
#ifndef fix_tone_file
#define fix_tone_file     ..\apps\bylesdk\byle_kws_app\kwsA_source\kwstone.cfg  //mp3
#endif
#endif

#if  BYLE_KWS_TONE_TWG_EN

#ifndef fix_tone_file
#define fix_tone_file     ..\apps\bylesdk\byle_kws_app\kwsA_source\kwstonetwg.cfg  //twg   TWG格式(需要用工具重新生成)
#endif
#endif

#define SYS_DEFAULT_VOL         	25//(SYS_MAX_VOL/2)
#undef APP_AUDIO_STATE_WTONE_BY_MUSIC
#define  APP_AUDIO_STATE_WTONE_BY_MUSIC   1
#undef TONE_MODE_DEFAULE_VOLUME
#define TONE_MODE_DEFAULE_VOLUME        0
#endif

#endif




#ifdef BYLE_TTS_DEMO
#define  TCFG_UART0_ENABLE					1//ENABLE_THIS_MOUDLE
#define  TCFG_UART0_TX_PORT  				IO_PORTC_04//串口发送脚配置
#define  MUTE_TYPE  HIGH_MUTE
#define  MUTE_PORT  IO_PORTA_00
#define  BYLE_TTS_APP  TTS_A
#define  Byle_TTS_Lib_Type     lib_ttsA_CE_PE_16K.a//
#define  BYLE_AUDIO_DEC
#define BYLE_TTS_ENABLE 1

//#define AUDIO_TO_USB_MIC //PC USB  监听麦克风 ,调试使用
///#define PCM_ENC2USB_OUTBUF_LEN		(16 * 1024)

//#define TCFG_APP_BT_EN						1

#endif




#ifdef BYLE_KWS_SWITCH_demo

//#define MUTE_PORT  IO_PORTC_04
//#define MUTE_TYPE  HIGH_MUTE  //8002
//#define DISABLE_POWER_ON_TONE
//#define BYLE_KWS_TONE_MP3_EN 1
#define TCFG_UART0_ENABLE					1//ENABLE_THIS_MOUDLE //
#define TCFG_UART0_TX_PORT  			IO_PORTC_03
#define  BYLE_KWS_ASR
//#define byle_kws_light_libC2_H

#define  byle_KwsA_switch_S1_lib_H

//#define Byle_Kws_Lib_Type         kwsA_light_libC2_lib
#define  Byle_Kws_Lib_Type KwsA_USE_SDK_LIB
#define Fix_Lib_size   SIZE_M
#define Fix_Lib_language  "cn"
#define  KWS_CMD_MODE  ENGINE_KWS_MODE_WAKEUP
#undef  TONE_MODE_DEFAULE_VOLUME
#define TONE_MODE_DEFAULE_VOLUME        28
#define TCFG_IOKEY_ENABLE					1 //是否使能IO按键
#define TCFG_IOKEY_POWER_CONNECT_WAY		ONE_PORT_TO_LOW    //按键一端接低电平一端接IO
#define TCFG_IOKEY_POWER_ONE_PORT			IO_PORTB_01        //IO按键端口
#define BAT_LIGHT_POWER_KEY

#define  WAKE_UP_PORT                     IO_PORTB_01
#undef TCFG_POWER_ON_NEED_KEY
#define TCFG_POWER_ON_NEED_KEY			1	  //是否需要按按键开机配??
#undef TCFG_SYS_LVD_EN
#define TCFG_SYS_LVD_EN						1  //电量检测使??
#define LOW_POWER_SHUTDOWN      310  //低电直接关机电压
#define LOW_POWER_OFF_VAL   	310  //低电关机电压

#define POWER_ON_PORT                     IO_PORTB_05
//#define fix_tone_file   wczy001.cfg
#define BYLE_KWS_SWITCH_IO  IO_PORTC_05
#define BYLE_KWS_SWITCH

#endif


#ifdef  BY59_KWSB_AEC_BT_V1

#define BY55_KWSB_AEC_BT_V1

#define AEC_UATR_TX_PIN   IO_PORTB_06//
#define AEC_UATR_RX_PIN   IO_PORTB_04//
#define  MUTE_PORT  IO_PORTA_00
#define  MUTE_TYPE  HIGH_MUTE


#define EN_FAN_IR
#define  IR_LIB_TYPE lib_irA
#define IR_RECEIVE_IO	IO_PORTC_04
#define  IR_EMITTER_PORT  IO_PORTC_05
#define  IR_EMITTER_PWM_TIMER   BL_TIMER3
#define  IR_EMITTER_PWM_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_2
#define  irA_tnk_file        file--authrun-id-127.tkn
#define byle_kwsA_Air_Conditioner_K2_lib_h
#define Byle_Kws_Lib_Type         kwsA_Air_Conditioner_K1_lib

#define TCFG_UART0_ENABLE					1//ENABLE_THIS_MOUDLE                     //串口打印模块使能
#define TCFG_UART0_TX_PORT  				IO_PORTC_03//IO_PORTB_07//IO_PORT_DM//串口发送脚配置

//#define KWS_AEC_EN     kwsB_AEC_ES
#define BYLE_CMD_KWS

#define TCFG_APP_BT_EN						1
#define BT_DEV_NAME   "BY58-AEC"


#endif


#ifdef  BY58_KWSB_AEC_AC_K2_BT_V1

#define EN_FAN_IR
#define  IR_LIB_TYPE lib_irA
#define IR_RECEIVE_IO	IO_PORTC_04
#define  IR_EMITTER_PORT  IO_PORTC_05
#define  IR_EMITTER_PWM_TIMER   BL_TIMER3
#define  IR_EMITTER_PWM_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_2
#define  irA_tnk_file        file--authrun-id-127.tkn
#define byle_kwsA_Air_Conditioner_K2_lib_h
#define Byle_Kws_Lib_Type         kwsA_Air_Conditioner_K1_lib
#define  BYLE_KWS_TONE_MSBC_TWG_EN
#define fix_tone_file ..\byletools\tonefiles\k2msbc.cfg//k2p3.cfg// k2twg.cfg//  k2p3.cfg  //mp3 k2twg.cfg//
#define   KWS_TONE_EN 1
#define KWS_AEC_EN     kwsB_AEC_ES
#define  BYLE_KWS_TONE_MP3_EN 1
#define BYLE_CMD_KWS


#endif


#ifdef  BY58_KWSB_AEC_BT_demo_V1

#define  byle_kwsA_music_M1_lib_H
#define   KWS_TONE_EN 1
#define BYLE_KWS_TONE_MP3_EN 1
#define fix_tone_file  ..\byletools\tonefiles\M1p3.cfg//M1twg.cfg//M1msbc.cfg//  k2p3.cfg  //mp3 k2twg.cfg//
#define KWS_AEC_EN     kwsB_AEC_ES
#define BYLE_CMD_KWS
#define TCFG_UART0_ENABLE				   1//ENABLE_THIS_MOUDLE					 //串口打印模块使能
#define TCFG_UART0_TX_PORT				   IO_PORTC_04//IO_PORT_DM//串口发送脚配置
#define Byle_Kws_Lib_Type         kwsA_music_M1_LIB

#define TCFG_APP_BT_EN						1
#define BT_DEV_NAME   "BY58-AEC"
#endif

#if defined( KWS_AEC_EN)&&(KWS_AEC_EN==kwsB_AEC_ES)
#define  BYLE_LIB_CMD_UART_EN
#define BYLE_BLE_PROTOCOL_VERSION 0x02
#define AEC_UATR_ENABLE
#define BYLE_UART_AEC
#ifndef AEC_UATR_TX_PIN
#define AEC_UATR_TX_PIN   IO_PORTB_06//
#endif
#ifndef AEC_UATR_RX_PIN
#define AEC_UATR_RX_PIN   IO_PORTB_04//
#endif
#define AEC_UART_BAUD 2000000
#define  AEC_UATR_TX_FRAME_LEN 72//260//72
#define  AEC_UATR_RX_FRAME_LEN 268// 140
#define  AEC_UART_DATA_LEN    1024// 512
#define  AEC_UART_RX_CBUF_LEN      1024*2
#define AEC_UATR_TIME_OUT  5//ms
#define MIC_FRAME_LEN     512

#ifndef MUTE_PORT
#define  MUTE_PORT  IO_PORTA_00
#endif
#define  MUTE_TYPE  HIGH_MUTE


#define SYS_DEFAULT_VOL         	20//(SYS_MAX_VOL/2)
#undef APP_AUDIO_STATE_WTONE_BY_MUSIC
#define  APP_AUDIO_STATE_WTONE_BY_MUSIC   1
#undef TONE_MODE_DEFAULE_VOLUME
#define TONE_MODE_DEFAULE_VOLUME        0

#define TONE_MODE_MAX_VOLUME       28
#define TONE_MODE_MIN_VOLUME       10
#define USER_MIN_VOL  10

//#define  DISABLE_POWER_ON_TONE
//#define AUTO_MUTE_DISABLE_PA_MUTE

#define LIMIT_MAX_VOL             (23)


#ifndef Byle_Kws_Lib_Type
#define  Byle_Kws_Lib_Type KwsA_USE_SDK_LIB
#endif


#ifdef BYLE_KWS_TONE_MP3_EN 1
#define CONFIG_SOUNDBOX_FLASH_256K
#undef	TCFG_EQ_ENABLE
#define TCFG_EQ_ENABLE					0	 //支持EQ功能,EQ总使能
#endif

 #if TCFG_UART0_ENABLE==0
 #undef  TCFG_UART0_ENABLE
 #define TCFG_UART0_ENABLE					1//ENABLE_THIS_MOUDLE                     //串口打印模块使能
 #define TCFG_UART0_TX_PORT  				IO_PORT_DM//IO_PORT_DM//串口发送脚配置
 #endif

#endif


#ifdef BYLE_APP_TO_UART_DEMO
#define ADV_BLE_KEY_ENABLE  1
#define  ADV_BLE_KEY_TYPE BLE_ADV_REMOTE_LED_FAN_24_key//  BLE_ADV_REMOTE_LED_FAN
#define BYLE_APP_ENABLE 1
#define BYLE_APP_TYPE  BTLIGHT_APP
#define BT_DEV_NAME   "BT Light"
#define BYLE_UATR_ENABLE 1
#define BYLE_UATR_TX_PIN   IO_PORTC_04//IO_PORTC_04//IO_PORTC_04// IO_PORT_DP//IO_PORTC_04//IO_PORT_DP//IO_PORTA_04                 //IO_PORTB_09// IO_PORTC_00
#define BYLE_UATR_RX_PIN   IO_PORTC_05//IO_PORT_DM// IO_PORTC_05// IO_PORT_DM//IO_PORTC_03            //IO_PORTB_10
#define BYLE_UART_BAUD 9600
#define BYLE_UATR_FRAME_LEN 32
#define BYLE_UATR_TIME_OUT  16 //ms
#define FAN_APP_UART_CMD_EN
#define  LED_SPI_CTL_PORT    IO_PORTB_01
#define  USE_SPI_DRIVE_RGBLED
#define S_PWM_LED_W IO_PORTC_04
#define S_PWM_LED_Y  IO_PORTC_05
#define TCFG_APP_BT_EN						1
#undef  TCFG_USER_BT_CLASSIC_ENABLE
#define TCFG_USER_BT_CLASSIC_ENABLE 1  // 带蓝牙音乐
//#define  BYLE_KWS_TONE_MP3_EN  1// 可以选择MP3  TWG格式(需要用工具重新生成)
//#define fix_tone_file     ..\byletools\tonefiles\bttone.cfg //mp3
#define TCFG_UART0_ENABLE					1//ENABLE_THIS_MOUDLE                     //串口打印模块使能
#define TCFG_UART0_TX_PORT  				IO_PORT_DM//串口发送脚配置

#endif



#ifdef  BYLE_KWSA_SDK_DEMO_24G
#define  byle_kws_light_lib_155_h
#define  Byle_Kws_Lib_Type  KwsA_FAN_LIGHT_F1_LIB//kwsA_LIGHT_K2_lib //
#define Fix_Lib_size   SIZE_M1//SIZE_M
#define Fix_Lib_language  "cn"
#define ADV_BLE_KEY_ENABLE  1
#define  ADV_BLE_KEY_TYPE   BLE_ADV_REMOTE_LED_FAN//  BLE_ADV_REMOTE_LED_FAN
#define BYLE_KWS_ASR
#define TCFG_APP_BT_EN						0
#define WY_LED 1
#define SAVE_ALL_COLOR
#define BYLE_kws_music_led
#define PWM_HIGH_ON 1
#define CONFIG_SOUNDBOX_FLASH_256K
#define LED_W_PORT  IO_PORTC_04
#define LED_Y_PORT IO_PORTC_05
#define  LEDY_PWM_TIMER   BL_TIMER5
#define  LEDY_PWM_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_2
#define  LEDW_PWM_TIMER   BL_TIMER2
#define  LEDW_PWM_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_1
#define AC_DET_PORT  IO_PORTB_01
#define TCFG_UART0_ENABLE					0//ENABLE_THIS_MOUDLE //
#define TCFG_UART0_TX_PORT  		IO_PORT_DP

#endif

#ifdef AC_ZERO_ADJ_LED_DMEO
#define  Byle_Kws_Lib_Type  KwsA_Light_Ac_Fan_K3_LIB//kwsA_LIGHT_K2_lib //
#define Fix_Lib_size   SIZE_M1//SIZE_M
#define Fix_Lib_language  "cn"
#define ADV_BLE_KEY_ENABLE  1
#define  ADV_BLE_KEY_TYPE   BLE_ADV_REMOTE_LED_FAN//  BLE_ADV_REMOTE_LED_FAN
#define BYLE_KWS_ASR
#define CONFIG_SOUNDBOX_FLASH_256K
#define  DISABLE_POWER_ON_TONE
#define byle_kws_light_lib_156_h
#define AC_ZERO_ADJ_LED
#define AC_zero_port  IO_PORTB_05
#define LED_W_PORT IO_PORTC_04
#define TCFG_APP_BT_EN						0
#define TCFG_UART0_ENABLE					1//ENABLE_THIS_MOUDLE                     //串口打印模块使能
#define TCFG_UART0_TX_PORT  				IO_PORT_DP//串口发送脚配置

#endif

#ifdef THERMAL_SENSOR_BAT
  #define  THERMAL_SENSOR
//#define TCFG_ADKEY_PORT                IO_PORTB_01
//#define TCFG_ADKEY_AD_CHANNEL           AD_CH_PB1
//#define  Temperature_5_GRID


#define TCFG_IOKEY_ENABLE					ENABLE_THIS_MOUDLE
#define TCFG_IOKEY_POWER_CONNECT_WAY          ONE_PORT_TO_LOW
#define TCFG_IOKEY_POWER_ONE_PORT                IO_PORTB_01
#define TCFG_IOKEY_MOTOR_CONNECT_WAY		ONE_PORT_TO_LOW
#define TCFG_IOKEY_MOTOR_ONE_PORT			IO_PORTC_04
#define WAKE_UP_PORT                     IO_PORTB_01
#undef MULT_KEY_ENABLE
#define MULT_KEY_ENABLE						1
#define  TEMP_DET_DOWM 5

#undef TCFG_SYS_LVD_EN
#define TCFG_SYS_LVD_EN						1  //??????????
#undef TCFG_POWER_ON_NEED_KEY
#define TCFG_POWER_ON_NEED_KEY				1	  //是否需要按按键开机配置
#define LOW_POWER_SHUTDOWN      310  //低电直接关机电压

#define LOW_POWER_OFF_VAL   	340  //低电关机电压
#define LOW_POWER_WARN_VAL   	350  //低电提醒电压
#define LOW_POWER_ON_VAL   	360  //低电开机电压

#define TCFG_UART0_ENABLE					0//ENABLE_THIS_MOUDLE //DISABLE_THIS_MOUDLE
#define TCFG_UART0_TX_PORT  			IO_PORTC_05//	IO_PORTA_05//IO_PORTB_01 //IO_PORTA_05 //IO_PORT_DP//IO_PORTB_05//IO_PORTA_00 //IO_PORTC_05
#define POWER_ON_TASK  APP_BT_TASK
#define  AUTO_POWER_DOWM_TIMER  10*60 //S
#define POWER_LED_PORT                    IO_PORTA_01// IO_PORTA_01
//#define HEATER_IO		 IO_PORTA_00
#define HEATER_IO		 IO_PORTC_03
#define STEP_UP_KEY_IO   IO_PORTA_00


#define CHARGE_DET_IO   IO_PORTB_05

#define WAKE_UP_PORT1 IO_PORTB_05
#define  WAKE_UP_PORT1_RISING_EDGE

#define MASSOR_R_IO 	 IO_PORTA_03
#define MASSOR_G_IO 	IO_PORTC_05// IO_PORTC_05
#define MASSOR_B_IO 	 IO_PORT_DP

#define SENSOR_R_IO		IO_PORTA_02
#define SENSOR_G_IO		IO_PORTB_06
#define SENSOR_B_IO		IO_PORTB_04

#endif
#ifdef THERMAL_SENSOR
//#define FOR_TEST_ON_LEDBOARD

#define BYLE_APP_TYPE  HOT_APP

#define BT_DEV_NAME  "hotup"



#define  HEAT_PWM_USER_SW_PWM


#define MOTOR_IO  IO_PORTB_07
#define MOTOR_PWM_TIMER	BL_TIMER2
#define MOTOR_PWM_REMAP_CHANNEL	USE_REMAP_CHANNEL_1
#define MOTOR_PWM_FREQUENCY		20000



#define DISABLE_POWER_ON_TONE
//#define IR_TYPE  IR_SHUJUN_LED
//#define IR_TYPE2  IR_SPIRGB

#define EN_HEATUP_MASSAGE_FUNCTION

//#define TCFG_USED_TIMER

#define THERMISTOR_AD_IO	IO_PORTA_04
#define THERMISTOR_AD_CHANNEL	AD_CH_PA4
#define USE_10K_NTC_THERMISTOR


#define DISABLE_MULIT_BLE

#define BLE_RESPONSE_USE_NOTIFY

#define DISABLE_DISCONNECT_TESTBOX_TRIGGER_RESET



#if 1
//#undef USER_SUPPORT_PROFILE_AVCTP
#undef USER_SUPPORT_PROFILE_A2DP
//#define USER_SUPPORT_PROFILE_AVCTP 0
#define USER_SUPPORT_PROFILE_A2DP   0
#define DISABLE_POWER_ON_TONE
//#define BREDR_DISABLE_DISCOVER_OR_CONNECTABLE
//#define DISABLE_DISCOVER_AFTER_BTINIT_10S
#endif

#define MASSAGER_MAXMODE_WORK_5S_REST_200MS

#endif


#ifdef MBLX_WY001
//#define  FIX_KWS_LIB_NAME  KwsA_FAN_LIGHT_492_LIB_cn_SIZE_S_keyB

#define  Byle_Kws_Lib_Type KwsA_USE_SDK_LIB//KwsA_USE_SDK_LIB// KwsA_FAN_LIGHT_492_LIB//KwsA_Light_Ac_Fan_K3_LIB//kwsA_LIGHT_K2_lib //
#define Fix_Lib_size   SIZE_M1//SIZE_M
#define byle_kws_light_lib_155_h

//#define KwsA_FAN_LIGHT_492_LIB_h

#define Fix_Lib_language  "cn"
#define ADV_BLE_KEY_ENABLE  1
#define  ADV_BLE_KEY_TYPE   BLE_ADV_REMOTE_12KEY_LED//  BLE_ADV_REMOTE_LED_FAN
#define BYLE_KWS_ASR
//#define  MIC_ANS_EN


#define CONFIG_SOUNDBOX_FLASH_256K
#define  DISABLE_POWER_ON_TONE
#define CONFIG_BTIF_LEN		0x0001
#define TCFG_APP_IDLE_EN                  0
#define TCFG_APP_POWER_OFF_EN                 0
#define CONFIG_VM_LEAST_SIZE	4K
///#define AREA_ALIGN_EN 0x1
#if 1
//#define MUSIC_LED 1
#define WY_LED  1
#define SAVE_ALL_COLOR
#define BYLE_kws_music_led
#define PWM_HIGH_ON 1

#define BEEP_IO            IO_PORTC_04
#define BEEP_IO_USER_TIMER            BL_TIMER4
#define BEEP_PWM    2300
#define BEEP_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_0

//#define LED_W_PORT  IO_PORTC_05
//#define LED_Y_PORT IO_PORTC_03
#define   LED_WY_PWM_FRE  2000

#define LED_W_PORT  IO_PORTA_04//IO_PORTC_04
#define LED_Y_PORT IO_PORTB_07//IO_PORTC_05

#define  LEDY_PWM_TIMER   BL_TIMER5
#define  LEDY_PWM_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_2

#define  LEDW_PWM_TIMER   BL_TIMER2
#define  LEDW_PWM_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_1

#define AC_DET_PORT  IO_PORTB_01
#define  AC_DET_50HZ
#endif
#define TCFG_APP_BT_EN						0
#define TCFG_UART0_ENABLE					0//ENABLE_THIS_MOUDLE                     //串口打印模块使能
#define TCFG_UART0_TX_PORT  				IO_PORT_DP//串口发送脚配置



#endif




#ifdef US328_irA_kwsA_300_K1lib_ch_WYRGB_V11_BT
#define TCFG_APP_BT_EN						1  ///打开蓝牙共存，需要用小模型的语音识别库
#undef  TCFG_USER_BT_CLASSIC_ENABLE
#define TCFG_USER_BT_CLASSIC_ENABLE 1  // 带蓝牙音乐
#define US328_irA_kwsA_300_K1lib_ch_WYRGB_V11
//#define BYLE_APP_TYPE  BTLIGHT_APP  //  带app
#define BYLE_APP_ENABLE 1
#define BT_DEV_NAME   "BT Light"
#define fix_tone_file     ..\byletools\tonefiles\ac_p3.cfg//mp3
#define KWS_TONE_EN 1
#define  BYLE_KWS_TONE_MP3_EN 1

#endif
#ifdef  US328_irA_kwsA_300_K1lib_ch_WYRGB_V11
#define  US326E_IR_EMITTER_demo
#define KWS_TYPE  kwsA
#define  byle_kwsA_Air_Conditioner_K1_lib_H
#define Byle_Kws_Lib_Type    KwsA_Light_Ac_Fan_K3_LIB
#define Fix_Lib_size   SIZE_M1
#define Fix_Lib_language  "cn"
#define  WAIT_IR_SEND_TO_TONE

#define  IR_LIB_TYPE lib_irA
#define IR_RECEIVE_IO	IO_PORTA_04
#define  AC_TONE

#define  EN_FAN_IR
#define  EN_TV_IR
#define  EN_LAMP_IR

//#define SLAVE_REV_BUF_LEN           1024*10
#define  BYLE_KWS_TONE_MP3_EN 1
#define   fix_tone_file     ..\byletools\tonefiles\ac_p3.cfg//mp3
#define AC_TONE



#ifndef fix_tone_file
#define fix_tone_file     ..\byletools\tonefiles\ac_twg.cfg//mp3
#define  BYLE_KWS_TONE_TWG_EN 1
#define KWS_TONE_EN 1
//#define fix_tone_file     ..\byletools\tonefiles\ac_p3.cfg//mp3
//#define  BYLE_KWS_TONE_MP3_EN 1
#endif
#define TCFG_UART0_ENABLE					1//ENABLE_THIS_MOUDLE //
#define TCFG_UART0_TX_PORT  		IO_PORTC_03//	IO_PORT_DP
#define MAX_WY_PWM_PERCENT 60//255
#define MUSIC_LED 1
#define BYLE_kws_music_led
#define  US32E_WYRGB_V11


#endif


#ifdef  US324_irA_kwsA_180_K1lib_ch_WYRGB_V11
#define  US326E_IR_EMITTER_demo
#define CONFIG_SOUNDBOX_FLASH_256K

#define KWS_TYPE  kwsA
#define  byle_kwsA_Air_Conditioner_K1_size_SS_lib_H
#define Byle_Kws_Lib_Type    kwsA_Air_Conditioner_K1_lib
#define Fix_Lib_size   SIZE_SS
#define Fix_Lib_language  "cn"

#define KWS_WAKEUP_SCORE_THRED    (9.64)
#define KWS_CMD_SCORE_THRED       (9.73)
#define TCFG_UART0_ENABLE					1//ENABLE_THIS_MOUDLE //
#define TCFG_UART0_TX_PORT  		IO_PORTC_03//	IO_PORT_DP

//#define EN_FAN_IR
#define  IR_LIB_TYPE lib_irA
#define IR_RECEIVE_IO	IO_PORTA_04
#define SLAVE_REV_BUF_LEN           1024*8

#define BEEP_IO            IO_PORTA_00
#define BEEP_IO_USER_TIMER            BL_TIMER5
#define BEEP_PWM    2300
#define BEEP_OUTPUT_CHANNEL   0

#define MAX_WY_PWM_PERCENT 60//255
#define MUSIC_LED 1
#define BYLE_kws_music_led
#define  US32E_WYRGB_V11
#endif

#ifdef  US325_irA_kwsB2_Air2lib_ch_WYRGB_V11
#define  US326E_IR_EMITTER_demo

#define  EN_FAN_IR
#define  IR_LIB_TYPE lib_irA
#define IR_RECEIVE_IO	IO_PORTA_04
#define SLAVE_REV_BUF_LEN           1024*8
#define  EN_US325
#define  BYLE_KWS_TONE_TWG_EN 1
#define  AC_TONE
#define TCFG_UART0_ENABLE					0//ENABLE_THIS_MOUDLE //
#define TCFG_UART0_TX_PORT  		IO_PORTC_03//	IO_PORT_DP
#define DISABLE_POWER_SWITCH
#define KWS_TYPE  kwsB2
#define fix_tone_file     ..\byletools\tonefiles\ac_twg.cfg//mp3
#define  FIX_KWS_LIB_NAME  kwsB2_Air2_Conditioner_lib
#define CONFIG_VM_LEAST_SIZE	8K
#define MAX_WY_PWM_PERCENT 60//255s
#define MUSIC_LED 1
#define  US32E_WYRGB_V11
#endif



#ifdef     US328_irA_kwsA_300_K2lib_ch_38K_IR

#define  IR_EMITTER_PORT  IO_PORTB_05
#define  IR_EMITTER_PWM_TIMER   BL_TIMER3
#define  IR_EMITTER_PWM_OUTPUT_CHANNEL   0

#define  WAIT_IR_SEND_TO_TONE

#define  EN_FAN_IR
#define  EN_TV_IR
#define  EN_LAMP_IR

#define  IR_LIB_TYPE lib_irA
#define  IR_RECEIVE_IO	IO_PORTB_07
#define  SLAVE_REV_BUF_LEN           1024*8


#define IR_POWER_PORT IO_PORTA_03
#define  IR_POWER_ON_LEVEL  0
#define  IR_POWER_OFF_LEVEL  1

#define  SYS_DEFAULT_VOL  25
#define   KWS_TONE_EN
#define   fix_tone_file     ..\byletools\tonefiles\ac_p3.cfg//mp3
#define  AC_TONE
#define  BYLE_KWS_TONE_MP3_EN 1
#undef   APP_AUDIO_STATE_WTONE_BY_MUSIC
#undef   TONE_MODE_DEFAULE_VOLUME
#define  APP_AUDIO_STATE_WTONE_BY_MUSIC      (0)
#define  TONE_MODE_DEFAULE_VOLUME            (22)

#define  MUTE_PORT  IO_PORTB_01
//#define  ENABLE_HIGH_MUTE

#define  KWS_CMD_MODE  ENGINE_KWS_MODE_CMD
#define  BYLE_KWS_ASR
#define  byle_kwsA_Air_Conditioner_K1_lib_H
#define  Byle_Kws_Lib_Type    KwsA_Light_Ac_Fan_K3_LIB
#define  Fix_Lib_language  "cn"
#define  Fix_Lib_size   SIZE_M1

#define TCFG_SW_POWER_PORT_ENABLE 1
#define WAKE_UP_PORT                     IO_PORTB_04
#define  SW_POWER_PORT IO_PORTB_04
#define SW_KEY_POWER_CONNECT_WAY	1//	ONE_PORT_TO_LOW    //按键一端接高电平一端接IO

#define TCFG_UART0_ENABLE					1//ENABLE_THIS_MOUDLE //
#define TCFG_UART0_TX_PORT  		IO_PORTC_03//	IO_PORT_DP
#endif



#ifdef  US326E_IR_EMITTER_demo



#ifndef CONFIG_VM_LEAST_SIZE
#define CONFIG_VM_LEAST_SIZE	24K
#endif

//#define  IR_EMITTER_PORT  IO_PORTB_07
//#define  IR_EMITTER_PWM_TIMER   BL_TIMER3
//#define  IR_EMITTER_PWM_OUTPUT_CHANNEL  USE_OUTPUT_CHANNEL_0
#define  IR_EMITTER_PORT  IO_PORTA_03
#define  IR_EMITTER_PWM_TIMER   BL_TIMER4
#define  IR_EMITTER_PWM_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_0


#ifdef AC_TONE
#define  SYS_DEFAULT_VOL  18
#define KWS_TONE_EN 1

#undef APP_AUDIO_STATE_WTONE_BY_MUSIC
#undef  TONE_MODE_DEFAULE_VOLUME
#define APP_AUDIO_STATE_WTONE_BY_MUSIC      (0)
// 0:提示音不使用默认音量； 1:默认提示音音量值
#define TONE_MODE_DEFAULE_VOLUME            (22)

#define  MUTE_PORT  IO_PORTA_00
#define  MUTE_TYPE  HIGH_MUTE

#endif
//#define  IR_EMITTER_PORT  IO_PORTB_04
//#define  IR_EMITTER_PWM_TIMER   BL_TIMER4
//#define  IR_EMITTER_PWM_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_0

//#define  IR_B_LIB
#define  KWS_CMD_MODE  ENGINE_KWS_MODE_WAKEUP

#define BYLE_KWS_ASR


         #if TCFG_APP_BT_EN
           #define KWS_DECODER_BUF_SIZE (10* 1024)
           #undef  TCFG_EQ_ENABLE
           #define TCFG_EQ_ENABLE				  0    //支持EQ功能,EQ总使能
           #endif
#endif





#ifdef BYLE_KWS_Spanish_KEY_J
#define KWS_TYPE  kwsB1
#define  FIX_KWS_LIB_NAME  kwsB1_Spanish_light_rgb_lib_v3
#define Byle_Authorization_file  Byle_Authorization_keyJ// //西班牙
#define BYLE_KWS_ASR
#define  KWS_CMD_MODE  ENGINE_KWS_MODE_WAKEUP
//#define KWS_TONE_EN
//#define  BYLE_KWS_TONE_MP3_EN 1
	//#define  BYLE_KWS_TONE_TWG_EN 1
	//#define  MUTE_PORT  IO_PORTA_00
	//#define  ENABLE_HIGH_MUTE
#if  KWS_TONE_EN
#define KWS_LIB_C2_TONE
#endif




#undef  TCFG_UART0_ENABLE
#define TCFG_UART0_ENABLE					1//ENABLE_THIS_MOUDLE                     //串口打印模块使能
#define TCFG_UART0_TX_PORT  				IO_PORTC_03                        //串口发送脚配置

#define MUSIC_LED 1
#define USB_RGB_LIGHT
#define US32D_WY_V5

//#define LED_R_PORT  IO_PORTA_04
//#define LED_G_PORT  IO_PORTC_03
//#define LED_B_PORT  IO_PORTB_05
	//#define  USE_SPI_DRIVE_RGBLED
#define SYS_DEFAULT_VOL         	20//(SYS_MAX_VOL/2)

#endif


#ifdef  JLC_2301_U326E4_Spanish_V15
#define KWS_TYPE  kwsB1
#define FIX_KWS_LIB_NAME  kwsB1_Spanish_light_rgb_lib_v3
#define Byle_Authorization_file  Byle_Authorization_keyF//
#define BYLE_KWS_ASR
#define KWS_CMD_MODE  ENGINE_KWS_MODE_WAKEUP
#define JLC_2301_U326E_RGB_BAT_BOARD_V15
#endif



#ifdef JLC_2301_U326E_RGB_BAT_BOARD_V15
#define BAT_LIGHT_POWER_KEY
#define JLC_2301_KEY
#define LED_OFF_DUBLE_SHAKE_TO_ON
#define KEY_EVENT_CLICK_ONLY_SUPPORT	0
#define ALL_KEY_EVENT_CLICK_ONLY	0
#define SHAKE_DET_PORT                     IO_PORTB_05
#define POWER_ON_PORT                     IO_PORTA_00
#define Earthquakealarm_LEVEL 50
#define DISABLE_LED_ADJ_FADE
#define DISABLE_TIMER_CMD
#undef  TCFG_LOWPOWER_VDDIOM_LEVEL
#define TCFG_LOWPOWER_VDDIOM_LEVEL			VDDIOM_VOL_32V
#define MAX_RGB_PWM_PERCENT  80
#define MUSIC_LED 1
#define USB_RGB_LIGHT
#define LED_R_PORT  IO_PORTB_06
#define LED_G_PORT  IO_PORTB_04
#define LED_B_PORT  IO_PORTB_07
#define shake_define_msg   MSG_LED_COLOR_DISP_MODE_SEL_NO_WY
#endif

#ifdef BAT_LIGHT_POWER_KEY
#define TCFG_IOKEY_ENABLE			1//		ENABLE_THIS_MOUDLE
#define TCFG_IOKEY_POWER_CONNECT_WAY          ONE_PORT_TO_LOW
#define TCFG_IOKEY_POWER_ONE_PORT                IO_PORTB_01
#define WAKE_UP_PORT                     IO_PORTB_01
#undef  TCFG_POWER_ON_NEED_KEY
#define TCFG_POWER_ON_NEED_KEY			1
#undef  TCFG_SYS_LVD_EN
#define TCFG_SYS_LVD_EN						1
#define LOW_POWER_SHUTDOWN      330
#define LOW_POWER_OFF_VAL   	330
#undef  KEY_IO_NUM_MAX
#define KEY_IO_NUM_MAX						1
#endif





#ifdef  BY41_US326E8_BLDC_FAN_ASR_KEY_S

#define  MOTOR_18V_A_20W 0
#define   MOTOR_12V_B_20W 1
#define BYLE_APP_ENABLE 1
//#define BYLE_APP_TYPE BTLIGHT_APP//BTLIGHT_APP
//#define ADV_BLE_KEY_ENABLE  1
//#define  ADV_BLE_KEY_TYPE   BLE_ADV_REMOTE_LED_FAN
#define ACM6753_BLDC_TYPE MOTOR_18V_A_20W//  RUCH_12V_12W
#define  BLDC_FAN_ASR
#endif

#ifdef BLDC_FAN_ASR

//#define MUTE_PORT  IO_PORTA_03
#define TCFG_UART0_ENABLE					1//ENABLE_THIS_MOUDLE //DISABLE_THIS_MOUDLE
#define TCFG_UART0_TX_PORT  			IO_PORTC_03//	IO_PORTA_03//IO_PORT_DP//


#define BYLE_KWS_ASR
#define Byle_Kws_Lib_Type         KwsA_FAN_LIGHT_D1_LIB
#define  KWS_CMD_MODE  ENGINE_KWS_MODE_WAKEUP




//#define KWS_TONE_EN

#if KWS_TONE_EN
#define  BYLE_KWS_TONE_TWG_EN 1
#define  MUTE_PORT  IO_PORTA_00
#define  MUTE_TYPE  HIGH_MUTE
#define KWS_LIB_FAN_TONE
#endif

//#define  LED_WY_PWM_FRE  20000
//#define MUTE_TYPE  HIGH_MUTE  //8002

#ifndef ACM6753_BLDC_TYPE
#define ACM6753_BLDC_TYPE MOTOR_18V_A_20W//  RUCH_12V_12W

#define  FAN_SPEED_GRADE1  100
#define  FAN_SPEED_GRADE2  150
#define  FAN_SPEED_GRADE3   180
#define  FAN_SPEED_GRADE4    200
#define  FAN_SPEED_GRADE5    220
#define  FAN_SPEED_GRADE6   255

#endif
#define FAN_MOTOR
#define ACM6753
#define ENABLE_FAN_GRADE6

#undef TCFG_SW_I2C0_CLK_PORT
#undef TCFG_SW_I2C0_DAT_PORT
#undef TCHFG_SOFT_I2C_ENABLE
#define TCHFG_SOFT_I2C_ENABLE               1                     //软件IIC使能
#define TCFG_SW_I2C0_CLK_PORT               IO_PORTC_05                            //软件IIC  CLK脚选择
#define TCFG_SW_I2C0_DAT_PORT               IO_PORTC_04                             //软件IIC  DAT脚选择T1 PWM


#define BEEP_IO            IO_PORTB_07
#define BEEP_IO_USER_TIMER            BL_TIMER5
#define BEEP_PWM    2300
#define BEEP_OUTPUT_CHANNEL   0


//#define MUSIC_LED 1

//#define LED_R_PORT  IO_PORTA_04
//#define LED_G_PORT  IO_PORTC_03
///#define LED_B_PORT  IO_PORTB_05
//#define LED_W_PORT IO_PORTC_04
//#define LED_Y_PORT  IO_PORTC_05
#define  LED_SPI_CTL_PORT    IO_PORTB_07
#define  USE_SPI_DRIVE_RGBLED

#endif


#ifdef USE_SPI_DRIVE_RGBLED
#define LEDS_CC16703  2
#define LEDS_WS2811   3  // 50 ic  1 to 3
#define LEDS_SK6812  4

#define  SPI_LED_CIRCLE  0
#define  SPI_LED_LINE_DOWM  1
#define  SPI_LED_LINE_UP    2
#define   SPI_LED_LINE_CENTRE  3
#ifndef LED_SPI_CTL_PORT
#define  LED_SPI_CTL_PORT    IO_PORTB_07
#endif
#define OPEN_CLOSE_SENSOR_MLTIPLE 4   // ????????
#define ENABLE_GET_MIC_ENERGY
#define LED_ONEWIRE_CHIP_TYPE  LEDS_CC16703//LEDS_CC16703 //LEDS_WS2811 //0 //
#define A_REEL_CHIPNUM   RGBLED_LED_NUM

#ifndef RGBLED_LED_NUM
#define RGBLED_LED_NUM   30
#define ONE_CHIP_DRIVE_THREE_LEDS
#define A_REEL_CHIPNUM RGBLED_LED_NUM
#endif

#ifndef A_REEL_CHIPNUM
#define A_REEL_CHIPNUM  300
#endif
#define HALF_REEL_CHIPNUM  (A_REEL_CHIPNUM/2)

#ifndef REMEMBER_MUSICLED_POWERON_STATUS_TIME
#define REMEMBER_MUSICLED_POWERON_STATUS_TIME 10
#endif

#endif





#if  MUSIC_LED==1 || WY_LED==1//yk:
#ifdef BYLE_KWS_ASR
//#define BYLE_kws_music_led
#endif
#include "music_led_board_cfg.h"
#endif




#ifndef TCFG_ADKEY_ENABLE
#define TCFG_ADKEY_ENABLE  0
#endif

#if  TCFG_ADKEY_ENABLE


#ifndef TCFG_ADKEY_LED_SPI_IO_REUSE
#define TCFG_ADKEY_LED_SPI_IO_REUSE 0
#endif
#ifndef TCFG_ADKEY_IR_IO_REUSE
#define  TCFG_ADKEY_IR_IO_REUSE 0
#endif

#ifndef TCFG_ADKEY_EXTERN_UP_ENABLE
 #define TCFG_ADKEY_EXTERN_UP_ENABLE  1
#endif

#if defined(ADKEY_MIC_DET_CHANNLE)|| defined(ADKEY_LINEIN_DET_CHANNLE)
#define  ADKEY_220K_DET
#endif

#ifndef ADKEY_IO_RESET_TIME
#define ADKEY_IO_RESET_TIME 8
#endif

#ifndef  R_UP
 #define R_UP    100                 //10K
#endif

#ifndef TCFG_ADKEY_R0
#define TCFG_ADKEY_R0   0 // 0R
#define TCFG_ADKEY_R1   30//3      // 3K
#define TCFG_ADKEY_R2   62  // 6.2K
#define TCFG_ADKEY_R3   91// 9.1K
#define TCFG_ADKEY_R4   150// 15K
#define TCFG_ADKEY_R5   240 //24K
#define TCFG_ADKEY_R6   330//33K
#define TCFG_ADKEY_R7   510//51K
#define TCFG_ADKEY_R8   1000//100K
#define TCFG_ADKEY_R9   2200//220K
 #endif

#define TCFG_ADKEY_AD0      (TCFG_ADKEY_R0)                                 //0R
#define TCFG_ADKEY_AD1      (0x3ffL * TCFG_ADKEY_R1   / (TCFG_ADKEY_R1   + R_UP))    // //3k  236
#define TCFG_ADKEY_AD2      (0x3ffL * TCFG_ADKEY_R2   / (TCFG_ADKEY_R2   + R_UP))     //6.2k  391
#define TCFG_ADKEY_AD3      (0x3ffL * TCFG_ADKEY_R3   / (TCFG_ADKEY_R3   + R_UP))     //9.1k   487
#define TCFG_ADKEY_AD4      (0x3ffL * TCFG_ADKEY_R4  / (TCFG_ADKEY_R4  + R_UP))     //15k  613
#define TCFG_ADKEY_AD5      (0x3ffL * TCFG_ADKEY_R5  / (TCFG_ADKEY_R5  + R_UP))     //24k  722
#define TCFG_ADKEY_AD6      (0x3ffL * TCFG_ADKEY_R6  / (TCFG_ADKEY_R6  + R_UP))     //33k
#define TCFG_ADKEY_AD7      (0x3ffL * TCFG_ADKEY_R7  / (TCFG_ADKEY_R7  + R_UP))     //51k
#define TCFG_ADKEY_AD8      (0x3ffL * TCFG_ADKEY_R8 / (TCFG_ADKEY_R8 + R_UP))     //100k
#define TCFG_ADKEY_AD9      (0x3ffL * TCFG_ADKEY_R9 / (TCFG_ADKEY_R9 + R_UP))     //220k
#define TCFG_ADKEY_VDDIO    (0x3ffL)

#define TCFG_ADKEY_VOLTAGE0 ((TCFG_ADKEY_AD0 + TCFG_ADKEY_AD1) / 2)// 118
#define TCFG_ADKEY_VOLTAGE1 ((TCFG_ADKEY_AD1 + TCFG_ADKEY_AD2) / 2)//313
#define TCFG_ADKEY_VOLTAGE2 ((TCFG_ADKEY_AD2 + TCFG_ADKEY_AD3) / 2)//439
#define TCFG_ADKEY_VOLTAGE3 ((TCFG_ADKEY_AD3 + TCFG_ADKEY_AD4) / 2)//550
#define TCFG_ADKEY_VOLTAGE4 ((TCFG_ADKEY_AD4 + TCFG_ADKEY_AD5) / 2)//667
#define TCFG_ADKEY_VOLTAGE5 ((TCFG_ADKEY_AD5 + TCFG_ADKEY_AD6) / 2)
#define TCFG_ADKEY_VOLTAGE6 ((TCFG_ADKEY_AD6 + TCFG_ADKEY_AD7) / 2)
#define TCFG_ADKEY_VOLTAGE7 ((TCFG_ADKEY_AD7 + TCFG_ADKEY_AD8) / 2)
#define TCFG_ADKEY_VOLTAGE8 ((TCFG_ADKEY_AD8 + TCFG_ADKEY_AD9) / 2)
#define TCFG_ADKEY_VOLTAGE9 ((TCFG_ADKEY_AD9 + TCFG_ADKEY_VDDIO) / 2)

#ifndef TCFG_ADKEY_R0_KEY_FOUNDTION
#define TCFG_ADKEY_R0_KEY_FOUNDTION       0
#endif

#ifndef TCFG_ADKEY_R1_KEY_FOUNDTION
#define TCFG_ADKEY_R1_KEY_FOUNDTION       1
#endif
#ifndef TCFG_ADKEY_R2_KEY_FOUNDTION
#define TCFG_ADKEY_R2_KEY_FOUNDTION       2
#endif
#ifndef TCFG_ADKEY_R3_KEY_FOUNDTION
#define TCFG_ADKEY_R3_KEY_FOUNDTION       3
#endif
#ifndef TCFG_ADKEY_R4_KEY_FOUNDTION
#define TCFG_ADKEY_R4_KEY_FOUNDTION       4
#endif
#ifndef TCFG_ADKEY_R5_KEY_FOUNDTION
#define TCFG_ADKEY_R5_KEY_FOUNDTION       5
#endif
#ifndef TCFG_ADKEY_R6_KEY_FOUNDTION
#define TCFG_ADKEY_R6_KEY_FOUNDTION       6
#endif
#ifndef  TCFG_ADKEY_R7_KEY_FOUNDTION
#define TCFG_ADKEY_R7_KEY_FOUNDTION       7
#endif
#ifndef TCFG_ADKEY_R8_KEY_FOUNDTION
#define TCFG_ADKEY_R8_KEY_FOUNDTION       8
#endif
#ifndef  TCFG_ADKEY_R9_KEY_FOUNDTION
#define TCFG_ADKEY_R9_KEY_FOUNDTION       9
#endif



#define TCFG_ADKEY_VALUE0                   TCFG_ADKEY_R0_KEY_FOUNDTION
#define TCFG_ADKEY_VALUE1                   TCFG_ADKEY_R1_KEY_FOUNDTION
#define TCFG_ADKEY_VALUE2                    TCFG_ADKEY_R2_KEY_FOUNDTION
#define TCFG_ADKEY_VALUE3                   TCFG_ADKEY_R3_KEY_FOUNDTION
#define TCFG_ADKEY_VALUE4                   TCFG_ADKEY_R4_KEY_FOUNDTION
#define TCFG_ADKEY_VALUE5                  TCFG_ADKEY_R5_KEY_FOUNDTION
#define TCFG_ADKEY_VALUE6                   TCFG_ADKEY_R6_KEY_FOUNDTION
#define TCFG_ADKEY_VALUE7                  TCFG_ADKEY_R7_KEY_FOUNDTION
#define TCFG_ADKEY_VALUE8                   TCFG_ADKEY_R8_KEY_FOUNDTION
#define TCFG_ADKEY_VALUE9                  TCFG_ADKEY_R9_KEY_FOUNDTION

#endif


#if ADV_BLE_KEY_ENABLE

#undef TCFG_USER_BLE_ENABLE
#define TCFG_USER_BLE_ENABLE 1
#undef TCFG_CLOCK_SYS_SRC
#define TCFG_CLOCK_SYS_SRC			SYS_CLOCK_INPUT_PLL_BT_OSC
#undef TRANS_DATA_EN
#define TRANS_DATA_EN         0//  TCFG_USER_BLE_ENABLE  //not surport

#endif

#if BYLE_APP_ENABLE

#ifndef BT_DEV_NAME
#define BT_DEV_NAME   "byle app"
#endif

#if(BYLE_APP_TYPE==QUANMIN_APP)
#define APP_AUTH_CODE 1  // 烧录全民 3元组 码
#undef USER_SUPPORT_PROFILE_SPP
#define USER_SUPPORT_PROFILE_SPP   1
#endif

#if(BYLE_APP_TYPE==ILINK_APP)
#undef BYLE_BLE_PROTOCOL_VERSION
#define BYLE_BLE_PROTOCOL_VERSION 0x01
#endif

#ifndef BYLE_BLE_PROTOCOL_VERSION
#define BYLE_BLE_PROTOCOL_VERSION 0x02
#endif
#ifndef SW_RTC_CLK_EN
#define SW_RTC_CLK_EN 1
#endif

#undef TRANS_DATA_EN
#define TRANS_DATA_EN        0

#undef TCFG_CLOCK_SYS_SRC
#define TCFG_CLOCK_SYS_SRC			SYS_CLOCK_INPUT_PLL_BT_OSC

#undef TCFG_USER_BLE_ENABLE
#define TCFG_USER_BLE_ENABLE 1


#endif

#ifndef SW_RTC_CLK_EN
#define SW_RTC_CLK_EN 0
#endif


#ifndef TCFG_APP_BT_EN
#define  TCFG_APP_BT_EN 0
#undef TCFG_USER_BT_CLASSIC_ENABLE
#define   TCFG_USER_BT_CLASSIC_ENABLE 0
#endif



#ifndef fix_key_file
#define fix_key_file		 ..\byletools\keyfiles\byle_622.key
#endif

#ifndef Byle_Authorization_file
#define Byle_Authorization_file    Byle_Authorization_keyS
#endif


#if TCFG_APP_MUSIC_EN||TCFG_APP_LINEIN_EN||TCFG_APP_FM_EN||(TCFG_USER_BT_CLASSIC_ENABLE&&TCFG_APP_BT_EN)
#undef AUDIO_OUTPUT_AUTOMUTE
#define AUDIO_OUTPUT_AUTOMUTE    ENABLE
#define BYLE_PLAY_MUSIC_EN 1
#else
#define BYLE_PLAY_MUSIC_EN 0
#endif




#ifdef BYLE_KWS_ASR
#undef BYLE_KWS_ASR_EN
#define BYLE_KWS_ASR_EN 1

#ifndef KWS_TYPE
#define KWS_TYPE  kwsA
#endif

//#define fix_kwsmodel_file ..\apps\bylesdk\byle_kws_app\kwsA_source_LIGHT_EN_E1\kwsmodel.dat // 可以指定模型库--会 copy到默认下载路径下
//#define fix_keyword_file ..\apps\bylesdk\byle_kws_app\kwsA_source_LIGHT_EN_E1\keyword.dat // 可以指定语法

#ifndef kwsmodel_file
#define kwsmodel_file  ..\apps\bylesdk\byle_kws_app\kwsmodel.dat //默认下载路径
#endif
#ifndef keyword_file
#define keyword_file ..\apps\bylesdk\byle_kws_app\kwsA_source\keyword.dat //默认下载路径
#endif

#if(KWS_TYPE== kwsE)
#undef BYLE_MIC_FRAME_LEN
#define BYLE_MIC_FRAME_LEN     960
#define SLAVE_REV_BUF_LEN           960*4
#endif

#if(KWS_TYPE== kwsA)
#define BYLE_MIC_FRAME_LEN     512
#endif


#if(KWS_TYPE== kwsB1||KWS_TYPE== kwsB2)
#define  kwsB_lib
#define BYLE_MIC_FRAME_LEN     320
#endif


#ifndef MIC_ANS_TYPE
#define MIC_ANS_TYPE 0
#undef CONFIG_SPI_DATA_WIDTH
#define CONFIG_SPI_DATA_WIDTH				2
#endif

#if  MIC_ANS_TYPE


   #if(BYLE_KWS_TONE_MP3_EN)
   #if Fix_Lib_size==SIZE_XL
   #undef Fix_Lib_size
   #define  Fix_Lib_size SIZE_L
   #endif
  // #define KWS_DECODER_BUF_SIZE   (12* 1024)
   #define TONE_DEC_PROTECT_LIST_PLAY	0
   //#elif Fix_Lib_size==SIZE_XL
  // #define KWS_DECODER_BUF_SIZE   (8* 1024)
   // #define SLAVE_REV_BUF_LEN         512
   #else
  // #define KWS_DECODER_BUF_SIZE   (15* 1024)
   #endif

   	#undef SLAVE_REV_BUF_LEN
	#define SLAVE_REV_BUF_LEN		  BYLE_MIC_FRAME_LEN
#endif





#if BYLE_APP_ENABLE&&KWS_TONE_EN
#undef MIC_ANS_TYPE
#define MIC_ANS_TYPE 0
#define KWS_DECODER_BUF_SIZE   (15* 1024)
#define TONE_DEC_PROTECT_LIST_PLAY	0
#endif


#ifndef SLAVE_REV_BUF_LEN
#define SLAVE_REV_BUF_LEN           1024*3
#endif

#ifndef RESET_DAC_BUF_LEN
#define RESET_DAC_BUF_LEN			(SLAVE_REV_BUF_LEN/2)
#endif

#if BYLE_PLAY_MUSIC_EN
 #undef Byle_Authorization_file
#define  Byle_Authorization_file  Byle_Authorization_keyI
#endif

#if(Byle_Authorization_file==Byle_Authorization_keyS)
#define  byle_key_event_en
#endif


#ifndef KWS_CMD_MODE
#define KWS_CMD_MODE  ENGINE_KWS_MODE_WAKEUP
#endif

#if KWS_TONE_EN==1

 #if KWS_TONE_PASSIVE_EN||defined(KWSA_SDK_POWER_ON_TONE) || defined(YK_DISABLE_SYS_PWR_TONE)//yk：
 #define DISABLE_POWER_ON_TONE
 #else
 #undef  DISABLE_POWER_ON_TONE
 #endif

#endif


#if  KWS_TONE_EN==0
#undef	TCFG_DEC_G729_ENABLE
#define TCFG_DEC_G729_ENABLE                0

#undef	TCFG_DEC_G726_ENABLE
#define TCFG_DEC_G726_ENABLE              0

#undef  TCFG_DEC_MP3_ENABLE
#define TCFG_DEC_MP3_ENABLE				0

#endif


#endif
//#define USER_PC_UPDATA_EN 1


#if USER_PC_UPDATA_EN
#define  TCFG_APP_PC_EN  1
#undef TCFG_PC_ENABLE
#define  TCFG_PC_ENABLE TCFG_APP_PC_EN
#undef TCFG_OTG_MODE
#define TCFG_OTG_MODE                       (TCFG_OTG_MODE_HOST|TCFG_OTG_MODE_SLAVE|OTG_DET_DP_ONLY)
#undef USB_DEVICE_CLASS_CONFIG
#define     USB_DEVICE_CLASS_CONFIG   (AUDIO_CLASS)
#endif



#ifndef TCFG_MIC_BIAS_ENANLE
#define TCFG_MIC_BIAS_ENANLE 1
#endif


#ifndef MIC_GAIN
#define MIC_GAIN                8
#endif


#if (TCFG_APP_BT_EN==0&&TCFG_USER_BLE_ENABLE==0)
 #undef TCFG_CLOCK_SYS_SRC
#define TCFG_CLOCK_SYS_SRC					SYS_CLOCK_INPUT_PLL_RCL   //系统时钟源选择
#endif

    #if TCFG_APP_BT_EN==0
	 #undef TCFG_BLUETOOTH_BACK_MODE
#define TCFG_BLUETOOTH_BACK_MODE			0
    #undef	   TWFG_APP_POWERON_IGNORE_DEV
    #define TWFG_APP_POWERON_IGNORE_DEV 		0000//
    #undef  TCFG_EQ_ENABLE
    #define TCFG_EQ_ENABLE                     0     //支持EQ功能,EQ总使能
  #define DISABLE_UPDATA
	#undef  TCFG_ENC_ADPCM_ENABLE
          #define TCFG_ENC_ADPCM_ENABLE              0

          #undef USER_SUPPORT_PROFILE_HID
          #define USER_SUPPORT_PROFILE_HID    0
          #undef     USER_SUPPORT_PROFILE_PNP
          #define USER_SUPPORT_PROFILE_PNP   0
	  #undef   TCFG_USER_BT_CLASSIC_ENABLE
          #define TCFG_USER_BT_CLASSIC_ENABLE   0
    #else


    #undef	   TWFG_APP_POWERON_IGNORE_DEV
    #define TWFG_APP_POWERON_IGNORE_DEV 		3000//
     #define BACKGROUND_GOBACK             0
   #endif




#if TCFG_USER_BT_CLASSIC_ENABLE==0
#define  CONFIG_SOUNDBOX_FLASH_256K
#define  DISABLE_AUDIO_MIX
#undef TCFG_USER_EDR_ENABLE
#define TCFG_USER_EDR_ENABLE 0

#define DISABLE_UPDATA

 #undef USER_SUPPORT_PROFILE_A2DP
#define USER_SUPPORT_PROFILE_A2DP  0

#undef	TCFG_DEC_SBC_ENABLE
#define TCFG_DEC_SBC_ENABLE 				   0
 #define TCFG_DEC_SBC_CLOSE
#define TCFG_DEC_SBC_HWACCEL_CLOSE
 #define TCFG_DEC_CVSD_CLOSE

#undef TCFG_ENC_MSBC_ENABLE
#undef  TCFG_ENC_SBC_ENABLE
#define TCFG_ENC_MSBC_ENABLE				  0
#define TCFG_ENC_SBC_ENABLE				  0
#undef BT_SUPPORT_MUSIC_VOL_SYNC
#define BT_SUPPORT_MUSIC_VOL_SYNC           0   //是否使能音量同步

#undef USER_SUPPORT_PROFILE_HFP
 #define USER_SUPPORT_PROFILE_HFP 0


#undef	TCFG_DEC_PCM_ENABLE
#undef	TCFG_DEC_CVSD_ENABLE
#define TCFG_DEC_PCM_ENABLE 				   1
#define TCFG_DEC_CVSD_ENABLE			   0

#endif


#if BYLE_PLAY_MUSIC_EN==0
#define  DISABLE_AUDIO_MIX
#undef	TCFG_EQ_ENABLE
#define TCFG_EQ_ENABLE					   0	 //支持EQ功能,EQ总使能
#undef TCFG_USE_EQ_FILE
#define TCFG_USE_EQ_FILE                    0    //开在线调试时，打开使用离线配置文件宏定义
#endif


#ifndef TCFG_AUDIO_DAC_CONNECT_MODE
#define TCFG_AUDIO_DAC_CONNECT_MODE   DAC_OUTPUT_MONO_L
#endif



#if USER_SUPPORT_PROFILE_A2DP==0
#undef TCFG_ENC_SBC_ENABLE
#define TCFG_ENC_SBC_ENABLE                 0
#undef	TCFG_DEC_SBC_ENABLE
#define TCFG_DEC_SBC_ENABLE 				   0

#endif

#if  (TCFG_USER_BT_CLASSIC_ENABLE==0)&&(KWS_TONE_EN==0&&TCFG_APP_MUSIC_EN==0)&&(!defined(BYLE_AUDIO_DEC))
 #define TCFG_DEC_MSBC_CLOSE
 #undef TCFG_AUDIO_DAC_ENABLE
#define TCFG_AUDIO_DAC_ENABLE				0
  #define TCFG_DEC_PCM_CLOSE
 #define   DISABLE_POWER_ON_TONE
#endif

#ifdef MIC_ES_TO_DAC_EN
 #undef TCFG_AUDIO_DAC_ENABLE
#define TCFG_AUDIO_DAC_ENABLE				1
#endif

#ifdef MIC_ES_TO_UART_EN
 #undef TCFG_AUDIO_ADC_ENABLE
#define TCFG_AUDIO_ADC_ENABLE				1
#endif

//--------------------------------------------------------
#if BYLE_KWS_TONE_TWG_EN
#undef	TCFG_DEC_G729_ENABLE
#define TCFG_DEC_G729_ENABLE                1
#define TCFG_DEC_MSBC_CLOSE
#undef  TCFG_DEC_WTGV2_ENABLE
#define TCFG_DEC_WTGV2_ENABLE				0	//yk:
#undef  TCFG_DEC_MP3_ENABLE
#define TCFG_DEC_MP3_ENABLE					0
#endif

//yk: 添加wts音频配置
#if BYLE_KWS_TONE_TWS_EN
#undef	TCFG_DEC_G729_ENABLE
#define TCFG_DEC_G729_ENABLE                1
#undef  TCFG_DEC_WTGV2_ENABLE
#define TCFG_DEC_WTGV2_ENABLE				1
#undef  TCFG_DEC_MP3_ENABLE
#define TCFG_DEC_MP3_ENABLE					0
#endif
//--------------------------------------------------------

#if BYLE_KWS_TONE_MSBC_TWG_EN
#undef	TCFG_DEC_G729_ENABLE
#define TCFG_DEC_G729_ENABLE                1
#undef  TCFG_DEC_MP3_ENABLE
#define TCFG_DEC_MP3_ENABLE					0
#endif


#if TCFG_USER_BT_CLASSIC_ENABLE&&TCFG_APP_BT_EN&&USER_SUPPORT_PROFILE_A2DP
#ifndef fix_tone_file
#define fix_tone_file 	..\byletools\tonefiles\bttone.cfg// lamp_tone.cfg//mp3
#endif
#define BYLE_KWS_TONE_MP3_EN 1
#endif

//--------------------------------------------------------
#if BYLE_KWS_TONE_MP3_EN
#undef	TCFG_DEC_G729_ENABLE
#define TCFG_DEC_G729_ENABLE                1
#undef  TCFG_DEC_WTGV2_ENABLE
#define TCFG_DEC_WTGV2_ENABLE				0	//yk:
#undef  TCFG_DEC_MP3_ENABLE
#define TCFG_DEC_MP3_ENABLE					1
#endif
//--------------------------------------------------------

#undef  TCFG_ENC_G726_ENABLE
#define TCFG_ENC_G726_ENABLE               0

#undef  TCFG_ENC_MP3_ENABLE
#undef	TCFG_ENC_CVSD_ENABLE
#undef	TCFG_ENC_ADPCM_ENABLE

#define TCFG_ENC_MP3_ENABLE                0
#define TCFG_ENC_CVSD_ENABLE                0
#define TCFG_ENC_ADPCM_ENABLE               0

#if TCFG_APP_MUSIC_EN==0
 #undef CONFIG_FATFS_ENABLE
#define CONFIG_FATFS_ENABLE					0
#endif

#ifndef TCFG_APP_IDLE_EN
#define TCFG_APP_IDLE_EN                  1
#endif
#ifndef TCFG_APP_POWER_OFF_EN
#define TCFG_APP_POWER_OFF_EN                1
#endif


#ifndef TCFG_UART0_ENABLE
#define TCFG_UART0_ENABLE 0
#endif

#if TCFG_UART0_ENABLE
#define CONFIG_DEBUG_ENABLE
#endif

#ifdef EN_MIC_BIAS_IO_PORT
#define MIC_BIAS_POWER(x) {gpio_set_die(EN_MIC_BIAS_IO_PORT,0);gpio_set_direction(EN_MIC_BIAS_IO_PORT,0); gpio_set_pull_up(EN_MIC_BIAS_IO_PORT,0);gpio_set_pull_down(EN_MIC_BIAS_IO_PORT,0);gpio_write(EN_MIC_BIAS_IO_PORT,x);}
#endif



#ifdef POWER_ON_PORT
#define POWER_ON()    { gpio_set_die(POWER_ON_PORT,0);gpio_set_direction(POWER_ON_PORT,0); gpio_write(POWER_ON_PORT,1);}
#define POWER_OFF()    { gpio_set_die(POWER_ON_PORT,0);gpio_set_direction(POWER_ON_PORT,0); gpio_write(POWER_ON_PORT,0);}
#endif



#ifndef MIC_NO_AUDIO_VAULE
#if TCFG_MIC_CAPLESS_ENABLE
#define  MIC_NO_AUDIO_VAULE 6500
#elif MIC_GAIN>=8
#define  MIC_NO_AUDIO_VAULE 12000
#else
#define  MIC_NO_AUDIO_VAULE 6000
#endif

#endif


#define _IC_NAME(a,b,c) a##b##c
#define IC_NAME(a,b,c) _NAME(a,b,c)


#define SDK_COMPANY byle
#define SDK_COMPANY_NUBMER 317
#define KWSA_COMPANY_NUBMER 318
#define KWSA1_COMPANY_NUBMER 128
#define KWSB_COMPANY_NUBMER 100
#define AECB_COMPANY_NUBMER 101
#define IR_COMPANY_NUBMER 127
#define CHIP A
#define NUBUMER1 6

//------------------------------------------------------------------------------
//yk：重新根据芯片选择定义一下配置，原来的byleU8不是任何类型，无法比较
#if 0
#ifndef SDK_IC_TYPE
#define SDK_IC_TYPE byleU8//IC_NAME(COMPY,NUBUMER1,CHIP)
#endif

#if SDK_IC_TYPE==byleU8
#define RE_DEFINE_NEW_IO_EN 1 // PC4 TO  PC2   T8-TO-U8
#undef IO_PORTC_04
#define IO_PORTC_04 				(IO_GROUP_NUM * 2 + 2)
#else
#undef CONFIG_SPI_DATA_WIDTH
#define CONFIG_SPI_DATA_WIDTH			 2
#endif

#else

#ifndef YK_IC_TYPE
#define YK_IC_TYPE 						YK_U8
#endif

#if YK_IC_TYPE==YK_U8
#define RE_DEFINE_NEW_IO_EN 			1 // PC4 TO  PC2   T8-TO-U8
#else
#undef CONFIG_SPI_DATA_WIDTH
#define CONFIG_SPI_DATA_WIDTH			2
#endif

#endif

//------------------------------------------------------------------------------


#ifndef outfileexname
#define outfileexname   blhex//
#endif

#ifndef updatafileexname
#define updatafileexname 	  ublhex//
#endif

#ifndef Authorization_file_path
 #define Authorization_file_path ..\byletools\tnkfiles
 #endif

    #ifndef byle_tnk_file
   #if(Byle_Authorization_file==Byle_Authorization_keyI)
   #define	byle_tnk_file	   file--authrun-id-317_keyI.tkn
   #define	 SDK_TNK_NUBMER 317
	#ifdef BYLE_KWS_ASR
   #define	kwsA_tnk_file	 file--authrun-id-128.tkn
   #define   KWA_TNK_NUBMER 128
   #endif
	 #elif(Byle_Authorization_file==Byle_Authorization_keyS)
	 #define  byle_tnk_file    file--authrun-id-317_keyS.tkn
	  #if(KWS_TYPE== kwsA)&&defined(BYLE_KWS_ASR)
	  #define  kwsA_tnk_file   file--authrun-id-318.tkn
     #endif
   #elif(Byle_Authorization_file==Byle_Authorization_keyT)
   #define	byle_tnk_file	  file--authrun-id-317_keyT.tkn
   #elif(Byle_Authorization_file==Byle_Authorization_keyJ)
	#define  byle_tnk_file	   file--authrun-id-317_keyJ.tkn
	  #elif(Byle_Authorization_file==Byle_Authorization_keyF)
	#define  byle_tnk_file	   file--authrun-id-317_keyF.tkn
	#else
	 #define  byle_tnk_file 	 file--authrun-id-317_keyI.tkn
   #endif
   #endif

 #if(KWS_TYPE== kwsE)&&defined(BYLE_KWS_ASR)
 #define  kwsE_tnk_file   file--authrun-id-212.tkn
#endif

  #if  BYLE_TTS_ENABLE
   #ifndef TTS_tnk_file
   #define  TTS_tnk_file	file--authrun-id-102.tkn
   #endif
  #endif


  #ifdef KWS_AEC_EN
   #ifndef AEC_tnk_file
   #define	AEC_tnk_file  file--authrun-id-101.tkn
   #endif
  #endif

   #if(KWS_TYPE== kwsA)&&defined(BYLE_KWS_ASR)
   #ifndef kwsA_tnk_file
   #define	kwsA_tnk_file	 file--authrun-id-128.tkn
   #endif
   #endif

   #if(KWS_TYPE== kwsB2)&&defined(BYLE_KWS_ASR)
   #ifndef kwsB_tnk_file
   #define	kwsB_tnk_file	 file--authrun-id-100_kwsB2.tkn
   #endif
   #endif

   #if(KWS_TYPE== kwsB1)&&defined(BYLE_KWS_ASR)
   #ifndef kwsB_tnk_file
	#define  kwsB_tnk_file	   file--authrun-id-100_kwsB1.tkn
   #endif
   #endif

   #if BYLE_IR_EMITTER_ENABLE
   #ifndef irA_tnk_file
   #if(IR_LIB_TYPE== lib_irA)
   #define	irA_tnk_file file--authrun-id-127.tkn
   #endif
   #if(IR_LIB_TYPE== lib_irC)
   #define	irA_tnk_file file--authrun-id-127.tkn
   #endif
   #endif
   #endif

#define CONFIG_ENTRY_ADDRESS                    0x1e00120             //程序入口地址，一般不需要修改(RESERVED_OPT=0合并到一个配置项)

#define CONFIG_DOWNLOAD_MODEL                 USB                   //下载模式选择，可选配置USB\SERIAL


#endif
