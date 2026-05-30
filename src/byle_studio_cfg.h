

#include "tool_bylesdk_define.h"
#include "tool_kws_define.h"
#include "tool_updata_define.h"
#include "tool_display_define.h"


#if BYLE_TTS_ENABLE

#define  BYLE_TTS_APP  TTS_A
/*
16khz 中文+字母+小词典=601kb
16khz 中文+字母+正常词典=750kb
16khz 英文+字母+小词典=590kb
16khz 中文+英文+小词典=1878kb
*/

#ifndef Byle_TTS_Lib_Type
#define  Byle_TTS_Lib_Type    lib_ttsA_CN_1_3M.a// lib_ttsA_CN_3M.a// 
#endif
//#define AUDIO_TO_USB_MIC //PC USB  监听麦克风 ,调试使用
#define  BYLE_AUDIO_DEC
#define PCM_ENC2USB_OUTBUF_LEN		(16 * 1024)
#define BYLE_AUDIO_DEC_REV_BUF_LEN           1024*8
#endif  

#define TCFG_PWMLED_PIN  TCFG_PWMLED_RED_PIN
#if TCFG_PWMLED_BLUE_PIN!=NO_CONFIG_PORT&&TCFG_PWMLED_RED_PIN!=NO_CONFIG_PORT
#define TCFG_PWMLED_IOMODE  LED_TWO_IO_MODE
#else
#define TCFG_PWMLED_IOMODE  LED_ONE_IO_MODE
#endif



#if BYLE_IR_EMITTER_ENABLE
#define EN_FAN_IR 1
#define EN_TV_IR  1
#define EN_LAMP_IR  1
#if IR_LEARN_ENABLE
#ifndef IR_RECEIVE_IO
#define IR_RECEIVE_IO	IO_PORTB_03
#endif
#endif
#ifndef IR_LIB_TYPE
#define  IR_LIB_TYPE  lib_irA
#endif
#ifndef IR_EMITTER_PORT
#define  IR_EMITTER_PORT IO_PORTA_05
#endif
#ifndef IR_EMITTER_PWM_OUTPUT_CHANNEL
#define  IR_EMITTER_PWM_OUTPUT_CHANNEL 1
#endif
//#define byle_kwsA_Air_Conditioner_K1_size_SS_lib_H

#endif


#if BYLE_AI_VOICE_EN
#ifdef TCFG_BYLE_CVP_NS0_ENABLE
#define KWS_AEC_EN  kwsB_AEC_ES //双咪降噪
#define AEC_AUDIO_MIC_NUM     2
//#define BYLE_ES_E  1   //双咪降噪
#endif

//#define DISABLE_UPDATA

//#define  MIC_ADC_TO_DEBUG
#define AUDIO_TO_USB_MIC
#undef      TCFG_ENC_OPUS_ENABLE
//#undef      TCFG_ENC_SPEEX_ENABLE
#define    TCFG_ENC_OPUS_ENABLE      1
//#define    TCFG_ENC_SPEEX_ENABLE     1

#ifdef AUDIO_TO_USB_MIC
//#define  DISABLE_POWER_ON_TONE
#undef TCFG_APP_PC_EN
#define TCFG_APP_PC_EN 0x1 // PC模式

#undef TCFG_USB_SLAVE_AUDIO_MIC_ENABLE
#define TCFG_USB_SLAVE_AUDIO_MIC_ENABLE 0x1 // USB麦克风使能
#undef MIC_AUDIO_RATE_NUM
#define MIC_AUDIO_RATE_NUM 0x1 // MIC采样率数
#define MIC_AUDIO_RATE			16000
#undef MIC_CHANNEL
#define MIC_CHANNEL                 2

#endif


#ifdef MIC_ADC_TO_DEBUG
//#define  DISABLE_POWER_ON_TONE
#define POWER_ON_TASK APP_MODE_POWERON
//#define POWER_ON_TASK APP_MODE_BT//APP_MODE_POWERON
#undef TCFG_AUDIO_GLOBAL_SAMPLE_RATE
#define TCFG_AUDIO_GLOBAL_SAMPLE_RATE 16000 // 全局采样率

#endif


#endif

#if TCFG_UPDATE_ENABLE ==0
#define DISABLE_UPDATA 
#endif

#if  TCFG_APP_BT_EN==0
#undef TCFG_USER_BT_CLASSIC_ENABLE
#define   TCFG_USER_BT_CLASSIC_ENABLE 0
#endif

#undef TCFG_AEC_ENABLE
#define TCFG_AEC_ENABLE													USER_SUPPORT_PROFILE_HFP|TCFG_APP_PC_EN
#undef TCFG_DEV_MANAGER_ENABLE
#define TCFG_DEV_MANAGER_ENABLE											TCFG_APP_MUSIC_EN

#define thred_middle 2
#define thred_low 0
#define thred_high 1

#if   BYLE_KWS_ASR_EN
#if IC_FLASH_SIZE==FLASH_512&&TCFG_APP_BT_EN==0
#define CONFIG_SOUNDBOX_FLASH_256K
#define  DISABLE_AUDIO_MIX
#define  DISABLE_POWER_ON_TONE
#define CONFIG_BTIF_LEN		0x0001
#define TCFG_APP_IDLE_EN                  0
#define TCFG_APP_POWER_OFF_EN                 0
#define CONFIG_VM_LEAST_SIZE	4K
#endif
#if TOOL_KWS_WAKEUP_SCORE_THRED_TYPE==thred_high
#define NEW_KWS_WAKEUP_SCORE_THRED     TOOL_KWS_WAKEUP_SCORE_THRED
#endif

#if TOOL_KWS_CMD_SCORE_THRED_EN
#define NEW_KWS_CMD_SCORE_THRED     TOOL_KWS_CMD_SCORE_THRED
#endif

#define BYLE_KWS_ASR
#define TOOL_KWS_CMD_ACTION_EN  1
#define TOOL_CMD_AUTO_MATCH_ACTION_EN 1 // 自动配命令动作

#define  KWS_CMD_AUTO_MATCH_ACTION_EN TOOL_CMD_AUTO_MATCH_ACTION_EN

//#if Byle_Kws_Lib_Type==kwsA_Air_Conditioner_K1_lib
//#define byle_kwsA_Air_Conditioner_K1_lib_H
//#endif
//
//#if Byle_Kws_Lib_Type==kwsA_music_M1_LIB
//#define byle_kwsA_music_M1_lib_H
//#endif
//
//#if Byle_Kws_Lib_Type==KwsA_switch_S1_lib
//#define byle_KwsA_switch_S1_lib_H
//#endif

#if Fix_Lib_size==SIZE_SDK
#undef  Fix_Lib_size   
#endif

#ifndef Byle_Authorization_file
#define Byle_Authorization_file Byle_Authorization_keyS
#endif

#ifndef KWS_TYPE
#define KWS_TYPE  kwsA
#endif
//#define KWS_TONE_EN 1
//#define  KWS_CMD_MODE  ENGINE_KWS_MODE_WAKEUP

#if  KWS_TONE_EN
#if BYLE_KWS_TONE_DEC_TYPE==1//||MIC_ANS_TYPE
#define  BYLE_KWS_TONE_TWG_EN 1 // 提示音默认mp3 格式
#define  fix_tone_file     ..\apps\bylesdk\byle_kws_app\kwsA_source\sdktwg.cfg // 需要提示音工具转换
#else
#define  fix_tone_file     ..\apps\bylesdk\byle_kws_app\kwsA_source\kwstone.cfg
#define  BYLE_KWS_TONE_MP3_EN 1// 提示音默认mp3 格式
#endif
//#undef TCFG_DEC_G729_ENABLE
//#define TCFG_DEC_G729_ENABLE               1

#ifndef MUTE_TYPE
#define  MUTE_PORT	IO_PORTB_05 // BY51 串口板子
#define  MUTE_PORT1	IO_PORTA_00 // B008 模块 开放板
#define  MUTE_TYPE  HIGH_MUTE
#endif
#define SYS_DEFAULT_VOL         	KWS_TONE_DEFAULT_VOL//(SYS_MAX_VOL/2)

#undef APP_AUDIO_STATE_WTONE_BY_MUSIC
#define  APP_AUDIO_STATE_WTONE_BY_MUSIC   1
#undef TONE_MODE_DEFAULE_VOLUME
#define TONE_MODE_DEFAULE_VOLUME        0

#endif


#endif


#if TCFG_UI_ENABLE&&CONFIG_UI_STYLE==STYLE_BL_LED_LYRICS
#undef TCFG_LRC_LYRICS_ENABLE
#define TCFG_LRC_LYRICS_ENABLE 1 // 歌词获取
#endif

#if TCFG_UI_ENABLE==0
#undef  LED_LYRICS_ENABLE   
#define LED_LYRICS_ENABLE 0
#undef 	TCFG_LRC_LYRICS_ENABLE
#define  TCFG_LRC_LYRICS_ENABLE 0
#endif

#if MUSIC_LED&&LED_RGB_PORT_EN==0
#undef MUSIC_LED 
#define MUSIC_LED 0
#define WY_LED 1

#if LED_Y_PORT_EN==0
#undef   LED_Y_PORT
#endif

#if LED_W_PORT_EN==0
#undef   LED_W_PORT
#endif

#endif



#if FAN_MOTOR_EN

#define FAN_MOTOR

#if(FAN_MOTOR_CTL_TYPE==FAN_MOTOR_CTL_BLDC_ACM6754)
#define ACM6753_BLDC_TYPE MOTOR_18V_A_20W//  RUCH_12V_12W
#define  FAN_SPEED_GRADE1  100
#define  FAN_SPEED_GRADE2  150
#define  FAN_SPEED_GRADE3   180
#define  FAN_SPEED_GRADE4    200
#define  FAN_SPEED_GRADE5    220
#define  FAN_SPEED_GRADE6   255
#define ACM6753
#define ENABLE_FAN_GRADE6
#undef TCFG_SW_I2C0_CLK_PORT
#undef TCFG_SW_I2C0_DAT_PORT
#undef TCHFG_SOFT_I2C_ENABLE
#define TCHFG_SOFT_I2C_ENABLE               1                     //软件IIC使能
#define TCFG_SW_I2C0_CLK_PORT               FAN_I2C_SCL_PORT                            //软件IIC  CLK脚选择
#define TCFG_SW_I2C0_DAT_PORT               FAN_I2C_SDA_PORT                             //软件IIC  DAT脚选择T1 PWM
#endif

#if(FAN_MOTOR_CTL_TYPE==FAN_MOTOR_CTL_PWM_IO)
#define FAN_MOTOR_PWM_OUTPUT_CHANNEL  CH2_CH1_PWM_H
#define FAN_MOTOR_PORT FAN_MOTOR_PWM_PORT
#endif

#if(FAN_MOTOR_CTL_TYPE==FAN_MOTOR_CTL_UART_IO)
#define FAN_APP_UART_CMD_EN
#undef  FAN_MOTOR
#endif
#if FAN_SW_IO_EN
#define FAN_SWING_PORT FAN_MOTOR_SWING_PORT
#endif


#endif


#if  BYLE_COLORFUL_RGB_LED_EN//USE_SPI_DRIVE_RGBLED

#define LED_SPI_CTL_PORT COLORFUL_RGB_CTL_PORT
#define SPI_LED_ARRANGE_MODE COLORFUL_RGB_ARRANGE_MODE // led灯珠排列方式

#define USE_SPI_DRIVE_RGBLED
#define LEDS_CC16703  2
#define LEDS_WS2811   3  // 50 ic  1 to 3
#define LEDS_SK6812  4

#define  NEW_LEDC_DRIVER


#define  SPI_LED_CIRCLE  0
#define  SPI_LED_LINE_DOWM  1
#define  SPI_LED_LINE_UP    2
#define   SPI_LED_LINE_CENTRE  3
#define OPEN_CLOSE_SENSOR_MLTIPLE 4   // ????????
#if GET_MIC_ENERGY_EN
#define ENABLE_GET_MIC_ENERGY
#endif
#define LED_ONEWIRE_CHIP_TYPE  LEDS_CC16703//LEDS_CC16703 //LEDS_WS2811 //0 //

#ifndef RGBLED_LED_NUM
#define RGBLED_LED_NUM   30
#define A_REEL_CHIPNUM RGBLED_LED_NUM
#endif

#ifndef A_REEL_CHIPNUM
#define A_REEL_CHIPNUM  RGBLED_LED_NUM
#endif

#define HALF_REEL_CHIPNUM  (A_REEL_CHIPNUM/2)

#ifndef REMEMBER_MUSICLED_POWERON_STATUS_TIME
#define REMEMBER_MUSICLED_POWERON_STATUS_TIME 10
#endif

#if S_LED_W_PORT_EN==0
#undef   S_PWM_LED_W
#endif

#if S_LED_Y_PORT_EN==0
#undef   S_PWM_LED_Y
#endif
#if S_LED_W_PORT_EN
//#define SLEDW_PWM_TIMER   BL_TIMER2 //BL_TIMER2
#define SLEDW_PWM_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_1
#endif

#if S_LED_Y_PORT_EN
//#define SLEDY_PWM_TIMER   BL_TIMER5//BL_TIMER3
#define SLEDY_PWM_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_2

#endif

#if S_LED_W_PORT_EN||S_LED_Y_PORT_EN
#define ENABLE_WY_PWM_WHEN_SPISYS
#endif
#endif


#if TCFG_MIC_IO_POWER_ENANLE==0
#undef EN_MIC_BIAS_IO_PORT
#endif

#if TCFG_BEEP_ENABLE
#define BEEP_IO            TCFG_BEEP_IO_PORT
#define BEEP_PWM    TCFG_BEEP_PWM
#endif


#if TCFG_APP_BT_EN||BT_MUSIC_ENABLE
#undef TCFG_CLOCK_SYS_SRC
#define TCFG_CLOCK_SYS_SRC			SYS_CLOCK_INPUT_PLL_BT_OSC
#undef TCFG_APP_BT_EN
#define TCFG_APP_BT_EN 1
 #undef TCFG_USER_BT_CLASSIC_ENABLE
#define TCFG_USER_BT_CLASSIC_ENABLE  1
 #undef USER_SUPPORT_PROFILE_A2DP
#define USER_SUPPORT_PROFILE_A2DP  1
#ifndef fix_tone_file
#define fix_tone_file  ..\byletools\tonefiles\bttone.cfg
#endif
#endif



#if BT_HFP_ENABLE
#undef TCFG_CLOCK_SYS_SRC
#define TCFG_CLOCK_SYS_SRC			SYS_CLOCK_INPUT_PLL_BT_OSC
#undef TCFG_APP_BT_EN
#define TCFG_APP_BT_EN 1
 #undef TCFG_USER_BT_CLASSIC_ENABLE
#define TCFG_USER_BT_CLASSIC_ENABLE  1
#undef USER_SUPPORT_PROFILE_HFP
 #define USER_SUPPORT_PROFILE_HFP 1
#ifndef fix_tone_file
#define fix_tone_file  ..\byletools\tonefiles\bttone.cfg
#endif

#endif

#if TCFG_IRKEY_ENABLE
 #define  IR_BYLE_UI_DEFIND 1
#define  TCFG_IRKEY_PORT BYLE_IRKEY_PORT
#endif

#if BYLE_IOKEY_ENABLE
#undef TCFG_IOKEY_ENABLE
 #define  TCFG_IOKEY_ENABLE 1
  #define BYLE_BOX_ADKEY_VAULE
#endif

#if TCFG_APP_BT_EN==0
#undef  TCFG_USER_TWS_ENABLE 
#define TCFG_USER_TWS_ENABLE 0
#undef TCFG_USER_BT_CLASSIC_ENABLE
#define TCFG_USER_BT_CLASSIC_ENABLE 0
#endif


#if BYLE_UATR_ENABLE

#ifndef BYLE_UATR_RX_FRAME_LEN
#define BYLE_UATR_RX_FRAME_LEN 32
#endif
#ifndef BYLE_UATR_TX_FRAME_LEN
#define BYLE_UATR_TX_FRAME_LEN 128
#endif
#ifndef BYLE_UATR_TIME_OUT
#define BYLE_UATR_TIME_OUT  32 //ms
#endif
#endif

#if BYLE_AD_KEY_ENABLE

#undef  TCFG_ADKEY_ENABLE 
 #define  TCFG_ADKEY_ENABLE        ENABLE_THIS_MOUDLE

#define TCFG_ADKEY_PORT BYLE_ADKEY_PORT
#define BYLE_BOX_ADKEY_VAULE
#if  ADKEY_IO_RESET_EN
#define  AD_KEY_FOR_LONG_RESET 
#endif
#define R_UP  ADKEY_UP_VAULE

#endif


#ifndef TCFG_AUDIO_DAC_CONNECT_MODE
#define TCFG_AUDIO_DAC_CONNECT_MODE   DAC_OUTPUT_MONO_L
#endif

#ifndef TCFG_DEC_G729_ENABLE
#define TCFG_DEC_G729_ENABLE                0
#endif
#if TCFG_LOCAL_TWS_ENABLE ==1
#define CONFIG_LOCAL_TWS_ENABLE
#endif



#if TCFG_APP_MUSIC_EN==0
#undef  TCFG_UDISK_ENABLE
#define TCFG_UDISK_ENABLE 0
#undef  TCFG_SD1_ENABLE
#define TCFG_SD1_ENABLE 0
#undef  TCFG_SD0_ENABLE
#define TCFG_SD0_ENABLE 0
#endif

#if TCFG_APP_SPDIF_EN==0
#undef  TCFG_HDMI_ARC_ENABLE
#define TCFG_HDMI_ARC_ENABLE 0
#undef  TCFG_OPT_ENABLE
#define TCFG_OPT_ENABLE 0
#undef  TCFG_COA_ENABLE
#define TCFG_COA_ENABLE 0
#endif


#if(AUDIO_OUTPUT_WAY==AUDIO_OUTPUT_WAY_IIS)
#undef  TCFG_IIS_OUTPUT_EN
#define TCFG_IIS_OUTPUT_EN 1 // I2S输出配置
#endif

#if USER_KEY_ENABLE
#define fix_key_file user_key_file
#endif
#ifndef FORMAT_VM_ENABLE
#define  FORMAT_VM_ENABLE 1 // 下载 擦除 vm 
#endif
#ifndef FORMAT_ALL_ENABLE
#define  FORMAT_ALL_ENABLE 0 // 下载 擦除 flash 
#endif
