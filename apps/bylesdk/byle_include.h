#ifndef _BYLE_INCLUED_H
#define _BYLE_INCLUED_H
#include "byle_cfg.h"
#include "byle_msg.h"
#include "user_app.h"
#include "ble_app.h"
#include "byle_cmd_lib.h"
#include "user_pwm.h"
#include "byle_Interface.h"
#include "byle_user_gpio.h"
#include "byle_audio_dec.h"
#include "soundbox_app.h"
#include "byle_kws_tone_player.h"
#include "byle_uart_api.h"
#include "byle_audio_pa.h"
#include "byleauidocoder.h"
#include "byle_aec.h"

#if  BYLE_APP_ENABLE
#include "le_byle_data.h"
#endif

#if  ADV_BLE_KEY_ENABLE
#include "ble_key.h"
#include "le_client_adv_key.h"
#endif

#if  WY_LED
#include "wy_led.h"
#endif 
#ifdef AC_ZERO_ADJ_LED
#include "ac_zero_det_led.h"
#endif
#ifdef MUSIC_LED
#include "music_led.h"
#endif
#if  SW_RTC_CLK_EN
#include "sw_rtc.h"
#endif

#ifdef USE_SPI_DRIVE_RGBLED
#include "spi_rgbled.h"
#endif

#if defined(FAN_MOTOR)||defined( FAN_APP_UART_CMD_EN)
#include "fan_motor.h"
#endif
#ifdef ACM6753
#include "ACM6753.h"
#endif

#ifdef BEEP_IO
#include "beep.h"
#endif


#if BYLE_TTS_ENABLE
#include "byle_tts.h"
#endif
#if (TCFG_MIC_EFFECT_ENABLE)
#include "Mic_Process.h"
#endif

#if BYLE_KWS_ASR_EN
#include "byle_kws_app.h"
#if TOOL_KWS_CMD_ACTION_EN
#include "tool_kws_gpio.h"
#endif
#endif

#ifdef BYLE_CMD_KWS
#include "byle_cmd_kws.h"
#endif

#if  BYLE_IR_EMITTER_ENABLE
#include "ir_emitter.h"
#endif

#if  EN_HEATUP_MASSAGE_FUNCTION
#include "masser_hot.h"
#endif

#if BYLE_AI_VOICE_EN
#include "byle_ai_voice.h"
#endif
#if TCFG_LRC_LYRICS_ENABLE
#include "lyrics_app.h"
#if LED_LYRICS_ENABLE
#include "led_lyric.h"
#include "asm/sh50_isp.h"

#endif
#ifdef LYRICS_TO_UART_ENABLE
#include "lyrics_uart_dev.h"
#endif
#endif
#if BYLE_RADAR_CMD_EN
#include "radar_cmd.h"
#endif
#endif
