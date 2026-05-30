#ifndef __WY_LED_H__
#define __WY_LED_H__

#if WY_LED

#ifndef LED_WY_PWM_FRE
#define LED_WY_PWM_FRE 20000 // 2400*5*5/4  // 800 k
#endif

#define LED_W_PWM_FRE LED_WY_PWM_FRE //
#ifndef LED_Y_PWM_FRE
#define LED_Y_PWM_FRE LED_WY_PWM_FRE //
#endif

#ifdef LED_W_PORT
#ifndef LEDW_PWM_TIMER
#define LEDW_PWM_TIMER BL_TIMER2
#define LEDW_PWM_OUTPUT_CHANNEL USE_OUTPUT_CHANNEL_1
#endif
#endif

#ifdef LED_Y_PORT
#ifndef LEDY_PWM_TIMER
#define LEDY_PWM_TIMER BL_TIMER3
#define LEDY_PWM_OUTPUT_CHANNEL USE_OUTPUT_CHANNEL_2
#endif
#endif

#ifndef PWM_HIGH_ON
#define PWM_HIGH_ON 1
#endif

typedef struct _WY_LED_INFO_ {
    bool LED_on_off;
    u8 LED_bright;
    u8 LED_userbright;
    u8 LED_W_buf;
    u8 LED_Y_buf;
    u8 LED_power_flag;
    u8 is_dc_power_on_led_off;
    u8 data_check;
} WY_LED_INFO;

extern u8 LED_W_fade_set;
extern u8 LED_Y_fade_set;
extern u8 LED_PowerCnt;
extern WY_LED_INFO gLedContrl; // __attribute__((section("data"))) = {0};

#define FLASH_MAX_TIME 10

#define MAX_BRIGHT 255
#ifndef DEFAUFT_MAX_WY
#define DEFAUFT_MAX_WY 255 //
#endif

#define STEP_BRIGHT 1
#ifndef MAX_BRIGHT_VALUE
#define MAX_BRIGHT_VALUE 30
#endif

#ifndef RGB_MIN_BRIGHT
#define RGB_MIN_BRIGHT 0 // 255
#endif
#ifndef MIN_PWM
#define MIN_PWM 1
#endif

#ifndef LITTLE_LIGHT_BRIGHT
#define LITTLE_LIGHT_BRIGHT 30
#endif

#ifndef MIN_BRIGHT
#define MIN_BRIGHT 1 // 255
#endif

#ifndef W_OFF_LEVEL
#define W_OFF_LEVEL 0
#endif

#ifndef Y_OFF_LEVEL
#define Y_OFF_LEVEL 0
#endif

void wy_led_set_flash(u8 cnt);
void wy_led_set_fade(u8 cnt, u8 bright);
int kws_auto_match_wy_led_action(int index, unsigned int key_word_hash_code);
int wy_led_handle_action(int cmd_index);
void led_pwm_updata(void);
void wy_led_on_off(bool onoff_flag);
bool is_wy_led_on_off(void);
void led_bright_dir_set(u8 bright);
void wyLedPortInt(void);
void LED_Power_Handle(void);
void wyLedCtlInt(void);
void led_status_pross(void);
void wyLEDMsgProccess(int Msg);
void led_power_on(void);
void power_on_switch_color(void);
u8 get_nearest_userbright(u8 parameter);
#endif

#endif
