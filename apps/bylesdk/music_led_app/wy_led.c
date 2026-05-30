

#include "cpu.h"
#include "gpio.h"
#include "common/app_common.h"
#include "app_config.h"
#include "timer.h"
#include "os/os_api.h"
#include "app_action.h"
#include "asm/clock.h"
#include "ui/ui_api.h"
#include "audio_dec.h"
#include "byle_include.h"

#if WY_LED

WY_LED_INFO gLedContrl;

u8 ledoffcnt = 0;
u8 LED_PowerCnt = 3;
u16 ledfadeTimer;
u32 flashTimer;
u8 onoffcnt = 0;
u8 fadedir = 0;
u8 led_bright_dir_temp = 0;
u8 MyLed_save_Cnt = 0;

/*******************************************************************************
 * yk :
 ******************************************************************************/
#ifndef MAX_VOICE_BRIGHT_VALUE
#define MAX_VOICE_BRIGHT_VALUE 5
#endif

const u8 voice_bright_vaule[MAX_VOICE_BRIGHT_VALUE + 1] = {
    0,
    26,
    64,
    128,
    192,
    255,
    255,
};

const u8 bright_vaule[MAX_BRIGHT_VALUE + 1] = {
    0,
    2,
    3,
    5,
    7,
    9,
    15,
    20,
    30,
    35, //
    40, // 10
    50,
    70,
    90,
    100,
    140,
    255,
};

/*******************************************************************************
 * yk :
 ******************************************************************************/
void led_save_info(void)
{
    puts("led_save_info\n");
    local_irq_disable();
    syscfg_write(VM_LED_INFO, &gLedContrl, sizeof(WY_LED_INFO));
    local_irq_enable();
}

void led_read_info(void)
{
    int ret = 0;
    ret = syscfg_read(VM_LED_INFO, &gLedContrl, sizeof(WY_LED_INFO));
    if (ret != sizeof(WY_LED_INFO)) {
        puts("led_info is null\n");
        memset(&gLedContrl, 0x00, sizeof(WY_LED_INFO));
    }
}

/*******************************************************************************
 * yk :
 ******************************************************************************/
void led_close(u32 user_hw_port)
{
    gpio_set_die(user_hw_port, 0);
    gpio_set_direction(user_hw_port, 0);
    gpio_set_pull_up(user_hw_port, 0);
    gpio_set_pull_down(user_hw_port, 0);
    gpio_write(user_hw_port, 0);

	//yk：没有RGB,注释掉
//#if PWM_RGB_HIGH_ON == 0
//    if (user_hw_port == LED_R_PORT || user_hw_port == LED_G_PORT || user_hw_port == LED_B_PORT) {
//        gpio_write(user_hw_port, 1);
//   	}
//#endif

#if PWM_W_HIGH_ON == 0
    if (user_hw_port == LED_W_PORT
		#ifdef LED_W_PORT1
        || user_hw_port == LED_W_PORT1
		#endif
		#ifdef LED_W_PORT2
        || user_hw_port == LED_W_PORT2
		#endif
    ) {
        gpio_write(user_hw_port, 1);
	}
#endif

#if PWM_Y_HIGH_ON == 0
    if (user_hw_port == LED_Y_PORT
		#ifdef LED_Y_PORT1
        || user_hw_port == LED_Y_PORT1
		#endif
		#ifdef LED_Y_PORT2
        || user_hw_port == LED_Y_PORT2
		#endif
    ) {
        gpio_write(user_hw_port, 1);
	}
#endif
}

#ifdef LED_W_PORT
BL_TIMER_TypeDef *w_pwm_chanel = LEDW_PWM_TIMER;
u8 w_out_chanel = LEDW_PWM_OUTPUT_CHANNEL;
#endif

#ifdef LED_Y_PORT
BL_TIMER_TypeDef *y_pwm_chanel = LEDY_PWM_TIMER;
u8 y_out_chanel = LEDY_PWM_OUTPUT_CHANNEL;
#endif

void pwm_chanle_auto_cfg(void)
{
#ifdef LED_W_PORT
    w_pwm_chanel = get_pwm_channle_from_io(LED_W_PORT);
    if (w_pwm_chanel == NULL) {
        w_out_chanel = LEDW_PWM_OUTPUT_CHANNEL;
        w_pwm_chanel = get_idle_timer(NULL, NULL);
    } else {
        w_out_chanel = 0;
	}
#endif

#ifdef LED_Y_PORT
    y_pwm_chanel = get_pwm_channle_from_io(LED_Y_PORT);
    if (y_pwm_chanel == NULL) {
        y_out_chanel = LEDY_PWM_OUTPUT_CHANNEL;
        y_pwm_chanel = get_idle_timer(w_pwm_chanel, NULL);
    } else
        y_out_chanel = 0;
#endif
}

void led_w_init(void)
{
    user_pwm_init(LED_W_PORT, w_pwm_chanel, w_out_chanel, LED_W_PWM_FRE);
	#ifdef LEDW1_PWM_OUTPUT_CHANNEL
    user_pwm_init(LED_W_PORT1, LEDW1_PWM_TIMER, LEDW1_PWM_OUTPUT_CHANNEL, LED_Y_PWM_FRE);
	#endif
}
void led_y_init(void)
{
    user_pwm_init(LED_Y_PORT, y_pwm_chanel, y_out_chanel, LED_Y_PWM_FRE);
	#ifdef LEDY1_PWM_OUTPUT_CHANNEL
    user_pwm_init(LED_Y_PORT1, LEDY1_PWM_TIMER, LEDY1_PWM_OUTPUT_CHANNEL, LED_Y_PWM_FRE);
	#endif
}

void led_w_pwm(u8 duty)
{
#ifdef LEDW_PWM_OUTPUT_CHANNEL
	#if PWM_W_HIGH_ON == 0
    duty = 255 - duty;
	#endif
    if (duty && duty < MIN_PWM) {
        duty = MIN_PWM;
    }

    user_set_pwm_duty(w_pwm_chanel, duty);
	#ifdef LEDW1_PWM_TIMER
    user_set_pwm_duty(LEDW1_PWM_TIMER, duty);
	#endif
#endif
}

void led_y_pwm(u8 duty)
{
#ifdef LEDY_PWM_OUTPUT_CHANNEL
	#if PWM_Y_HIGH_ON == 0
    duty = 255 - duty;
	#endif
    if (duty && duty < MIN_PWM) {
        duty = MIN_PWM;
    }
    user_set_pwm_duty(y_out_chanel, duty);
	#ifdef LEDY1_PWM_TIMER
    user_set_pwm_duty(LEDY1_PWM_TIMER, duty);
	#endif
#endif
}

/*******************************************************************************
 * yk :
 ******************************************************************************/
#ifdef AC_DET_PORT

#define get_ac_det_in() gpio_read(AC_DET_PORT)
#ifdef AC_DET_50HZ

void ac_det_chage_color(void)
{
    static u8 ac_det_cnt1 = 0;
    static u8 ac_det_cnt2 = 0;
    static u8 ac_off_flag = 0;
    static u8 ac_50hz = 0;

    if (!get_ac_det_in()) {
        if (++ac_det_cnt1 > 30) {
            ac_det_cnt1 = 0;
            ac_det_cnt2 = 0;
        }
    } else {
        if (++ac_det_cnt2 > 30) {
            ac_det_cnt1 = 0;
            ac_det_cnt2 = 0;
        }
    }
    if (ac_det_cnt2 > 20 && ac_det_cnt1 > 20) // AC 50 hz	有变化 20ms 波形
    {
        ac_det_cnt2 = 0;
        ac_det_cnt1 = 0;
        if (ac_off_flag == 2)
            ac_off_flag = 0;
        printf("----ac_det high\n");
    }
    if (ac_det_cnt2 > 20 && ac_det_cnt1 < 3) // AC 50 hz   一直高
    {
        ac_det_cnt2 = 0;
        ac_det_cnt1 = 0;
        if (ac_off_flag == 0)
            ac_off_flag = 1;
    }
    if (ac_det_cnt1 > 20 && ac_det_cnt2 < 3) // AC 50 hz  一直低
    {

        printf("----ac_det low\n");
        ac_det_cnt2 = 0;
        ac_det_cnt1 = 0;
        if (ac_off_flag == 0)
            ac_off_flag = 1;
    }
    if (ac_off_flag == 1) {
        ac_off_flag = 2;
        printf("----ac_det off\n");
        gLedContrl.LED_power_flag = 1;
        power_on_switch_color();
        led_power_on();
    }
}
#else
void ac_det_chage_color(void)
{
    static u16 ac_det_cnt = 0, ac_det_cnt2 = 0;
    static int ac_det_temp;
    if (!get_ac_det_in()) {
        if (ac_det_cnt < 51) {
            ++ac_det_cnt;
            printf("----ac_det low=%d\n", ac_det_cnt);
        }
    } else {
        if (ac_det_cnt > 50) {
            printf("----ac_det_chage_color\n");
            if (++ac_det_cnt2 > 20) {
                gLedContrl.LED_power_flag = 1;
                power_on_switch_color();
                led_power_on();
                ac_det_cnt2 = 0;
                ac_det_cnt = 0;
            }
        } else {
            ac_det_cnt = 0;
        }
    }
}
#endif

#endif

void LED_Power_Handle(void)
{
    static u16 timer_500ms = 0, cnt = 0;

    cnt++;

    if (timer_500ms++ > 500) {
        timer_500ms = 0;
        if (ledoffcnt) {
            if (--ledoffcnt == 0) {
                wy_led_on_off(0);
            }
        }
        if (LED_PowerCnt) {
            if (--LED_PowerCnt == 0) {
                gLedContrl.LED_power_flag = 0;
                printf("\n 10S led_save_info = %d\n", LED_PowerCnt);
                led_save_info();
            }
        } else if (MyLed_save_Cnt) {
            if (--MyLed_save_Cnt == 0) {
                led_save_info();
            }
        }
    }
}

void led_timer_2ms(void)
{
    LED_Power_Handle();
    led_status_pross();
#ifdef AC_DET_PORT
    ac_det_chage_color();
#endif
}

void led_port_in(u32 user_hw_port)
{
    gpio_set_die(user_hw_port, 1);
    gpio_set_direction(user_hw_port, 1);
    gpio_set_pull_up(user_hw_port, 1);
    gpio_set_pull_down(user_hw_port, 0);
}

void MusicLedPortClose(void)
{
	#ifdef LED_W_PORT
    led_close(LED_W_PORT);
	#endif

	#ifdef LED_Y_PORT
    led_close(LED_Y_PORT);
	#endif
}

void wyLedPortInt(void)
{
    pwm_chanle_auto_cfg();

#ifdef AC_DET_PORT
    gpio_set_direction(AC_DET_PORT, 1);
    gpio_set_die(AC_DET_PORT, 1);
    gpio_set_pull_up(AC_DET_PORT, 1);
    gpio_set_pull_down(AC_DET_PORT, 0);
#endif
    led_w_init();
    led_y_init();
}

void led_pwm_updata(void)
{
    u32 temp;
    u8 Ytemp;
    u8 Wtemp;

    Ytemp = gLedContrl.LED_Y_buf * gLedContrl.LED_bright / 255;
    Wtemp = gLedContrl.LED_W_buf * gLedContrl.LED_bright / 255;

	#ifdef MAX_WY_PWM_PERCENT
    Ytemp = Ytemp * MAX_WY_PWM_PERCENT / 100;
    Wtemp = Wtemp * MAX_WY_PWM_PERCENT / 100;
	#endif

    if (Ytemp == 0 && gLedContrl.LED_bright && gLedContrl.LED_Y_buf) {
        Ytemp = MIN_PWM;
    }
    if (Wtemp == 0 && gLedContrl.LED_bright && gLedContrl.LED_W_buf) {
        Wtemp = MIN_PWM;
    }
    led_w_pwm(Wtemp);
	#ifdef LED_Y_PORT
    led_y_pwm(Ytemp);
	#endif
}

void led_bright_dir_set(u8 bright)
{
    u32 temp;
    gLedContrl.LED_bright = bright;
    led_pwm_updata();
}

void led_pwm_dir_set(u8 bright)
{
    if (gLedContrl.LED_W_buf) {
        led_w_pwm(bright);
    }
	#ifdef LED_Y_PORT
    if (gLedContrl.LED_Y_buf) {
        led_y_pwm(bright);
    }
	#endif
}

u8 get_nearest_userbright(u8 parameter)
{
    for (u8 i = 0; i <= MAX_BRIGHT_VALUE; i++) {
        if (bright_vaule[i] >= parameter) {
            printf("-get_nearest_userbright=%d \n", i);
            return i;
        }
    }
    return 0xff;
}

void wy_led_pwm_on_off(u8 onoff_flag)
{
    if (onoff_flag) {
        led_pwm_updata();
    } else {
		#ifdef LED_W_PORT
        led_w_pwm(0);
		#endif
		#ifdef LED_Y_PORT
        led_y_pwm(0);
		#endif
    }
}

bool is_wy_led_on_off(void)
{
    return gLedContrl.LED_on_off;
}

void wy_led_on_off(bool onoff_flag)
{
    gLedContrl.LED_on_off = onoff_flag;

    if (onoff_flag) {
        led_pwm_updata();
    } else {
        led_w_pwm(0);
        led_y_pwm(0);
    }
}

void led_wy_bright_switch(void)
{
    u16 temp;

    if ((gLedContrl.LED_Y_buf + gLedContrl.LED_W_buf) >= (DEFAUFT_MAX_WY * 2))
        return;
    if (gLedContrl.LED_Y_buf >= 255 || gLedContrl.LED_W_buf >= 255 || gLedContrl.LED_bright <= 128)
        return;
    if (gLedContrl.LED_Y_buf == 0 && gLedContrl.LED_W_buf) {
        gLedContrl.LED_bright = gLedContrl.LED_W_buf;
        gLedContrl.LED_W_buf = 255;
    } else if (gLedContrl.LED_W_buf == 0 && gLedContrl.LED_Y_buf) {
        gLedContrl.LED_bright = gLedContrl.LED_Y_buf;
        gLedContrl.LED_Y_buf = 255;
    } else {
        if (gLedContrl.LED_Y_buf > gLedContrl.LED_W_buf && gLedContrl.LED_W_buf) {
            gLedContrl.LED_bright = gLedContrl.LED_Y_buf * 255 / DEFAUFT_MAX_WY;
            temp = 255 / gLedContrl.LED_bright;
            gLedContrl.LED_W_buf = gLedContrl.LED_W_buf * 255 / gLedContrl.LED_bright;
            gLedContrl.LED_Y_buf = DEFAUFT_MAX_WY;
        } else if (gLedContrl.LED_W_buf && gLedContrl.LED_Y_buf) {
            gLedContrl.LED_bright = gLedContrl.LED_W_buf * 255 / DEFAUFT_MAX_WY;
            temp = 255 / gLedContrl.LED_bright;
            gLedContrl.LED_Y_buf = gLedContrl.LED_Y_buf * temp;
            gLedContrl.LED_W_buf = DEFAUFT_MAX_WY;
        }
    }
}

void led_power_on(void)
{
    gLedContrl.LED_on_off = 1;
    if (gLedContrl.LED_bright < LITTLE_LIGHT_BRIGHT / 3) {
        gLedContrl.LED_bright = MAX_BRIGHT;
    }
    led_wy_bright_switch();
    printf("gLedContrl.LED_disp_mode IS LED_NOR \n");
    wy_led_on_off(gLedContrl.LED_on_off);

    printf("  gLedContrl.LED_power_flag= %d\n", gLedContrl.LED_power_flag);
    printf("  gLedContrl.LED_bright= %d\n", gLedContrl.LED_bright);
    printf("  gLedContrl.LED_W_buf= %d\n", gLedContrl.LED_W_buf);
    printf("  gLedContrl.LED_Y_buf= %d\n", gLedContrl.LED_Y_buf);
}

#ifndef DISABLE_POWER_SWITCH
void power_on_switch_color(void)
{
    if (gLedContrl.LED_power_flag) //  led_power_flag ????0
    {
        // gLedContrl.LED_power_flag++;
		#if defined(LED_Y_PORT)
        if (gLedContrl.LED_Y_buf == 0 && gLedContrl.LED_W_buf == 255) {
            gLedContrl.LED_bright = MAX_BRIGHT;
            gLedContrl.LED_Y_buf = 255;
            gLedContrl.LED_W_buf = 0;
        } else if (gLedContrl.LED_Y_buf == 255 && gLedContrl.LED_W_buf == 0) {
            gLedContrl.LED_bright = MAX_BRIGHT;
            gLedContrl.LED_W_buf = DEFAUFT_MAX_WY;
            gLedContrl.LED_Y_buf = DEFAUFT_MAX_WY;
        }
		#ifndef DISABLE_LITTLE_LIGHT
        else if (gLedContrl.LED_W_buf == DEFAUFT_MAX_WY && gLedContrl.LED_Y_buf == DEFAUFT_MAX_WY && gLedContrl.LED_bright == MAX_BRIGHT) {
            gLedContrl.LED_Y_buf = DEFAUFT_MAX_WY;
            gLedContrl.LED_W_buf = DEFAUFT_MAX_WY;
            gLedContrl.LED_bright = LITTLE_LIGHT_BRIGHT;
        }
		#endif
        else {
            gLedContrl.LED_bright = MAX_BRIGHT;
            gLedContrl.LED_Y_buf = 0;
            gLedContrl.LED_W_buf = 255;
        }
		#elif defined(LED_W_PORT)
        if (gLedContrl.LED_W_buf == 255 && gLedContrl.LED_bright != LITTLE_LIGHT_BRIGHT) {
            gLedContrl.LED_bright = LITTLE_LIGHT_BRIGHT;
            gLedContrl.LED_W_buf = 255;
            gLedContrl.LED_Y_buf = 0;
        } else {
            gLedContrl.LED_bright = MAX_BRIGHT;
            gLedContrl.LED_Y_buf = 0;
            gLedContrl.LED_W_buf = 255;
        }
		#endif
        printf(" LED_power_on switch= %d\n", gLedContrl.LED_W_buf);
    } else {
		#ifndef SAVE_ALL_COLOR
        gLedContrl.LED_bright = MAX_BRIGHT;
        gLedContrl.LED_W_buf = 255;
        gLedContrl.LED_Y_buf = 0;
		#endif
        gLedContrl.LED_power_flag = 1;
    }
    LED_PowerCnt = 3;
}
#endif

void wyLedCtlInt(void)
{
    u8 i = 0;

    led_read_info();
    gLedContrl.LED_on_off = 1;
    if (gLedContrl.data_check != 0x55) {
        gLedContrl.data_check = 0x55;
        printf("----first power reset data \n");
        gLedContrl.LED_bright = MAX_BRIGHT;
        gLedContrl.LED_power_flag = 0;
        gLedContrl.LED_W_buf = DEFAUFT_MAX_WY;
		#ifdef LED_Y_PORT
        gLedContrl.LED_Y_buf = DEFAUFT_MAX_WY;
		#endif
    }

#ifndef DISABLE_POWER_SWITCH
    power_on_switch_color();
#endif

    if (gLedContrl.LED_bright < LITTLE_LIGHT_BRIGHT) {
        gLedContrl.LED_bright = LITTLE_LIGHT_BRIGHT;
    }

#ifndef SAVE_ALL_COLOR
    gLedContrl.LED_W_buf = 255;
	#ifdef LED_Y_PORT
    gLedContrl.LED_Y_buf = DEFAUFT_MAX_WY;
	#endif
    gLedContrl.LED_bright = MAX_BRIGHT;
#endif

#ifdef POWER_ON_MAX_LIGHT
    gLedContrl.LED_bright = POWER_ON_MAX_LIGHT;
#endif

    wy_led_on_off(gLedContrl.LED_on_off);
    gLedContrl.LED_userbright = get_nearest_userbright(gLedContrl.LED_bright);

    printf("  gLedContrl.LED_W_buf= %d\n", gLedContrl.LED_W_buf);
    printf("  gLedContrl.LED_Y_buf= %d\n", gLedContrl.LED_Y_buf);
    printf("  gLedContrl.LED_bright= %d\n", gLedContrl.LED_bright);

    sys_hi_timer_add(NULL, led_timer_2ms, 2);
}


u8 fadebright = 0;
u8 fadecnt = 0;

void wy_led_set_flash(u8 cnt)
{
    onoffcnt = cnt;
    fadecnt = 0;
    fadebright = 80;
}
void wy_led_set_flash_with(u8 cnt, u8 bright)
{
    onoffcnt = cnt;
    fadecnt = 0;
    fadebright = bright;
}
void wy_led_set_fade(u8 cnt, u8 bright)
{
    fadecnt = cnt;
    fadebright = bright;
    onoffcnt = 0;

    if (gLedContrl.LED_on_off) {
        if (fadebright > gLedContrl.LED_bright) {
            fadebright = gLedContrl.LED_bright;
        }
        led_bright_dir_temp = fadebright;
        fadedir = 0;
    } else {
        led_bright_dir_temp = 0;
        fadedir = 1;
    }
}

/*******************************************************************************
 * yk :
 ******************************************************************************/
#if (TCFG_CLOCK_SYS_SRC == SYS_CLOCK_INPUT_PLL_RCL)
#define BRIGHT_FADE_DEFAULT_TIME 1
#endif

#ifndef BRIGHT_FADE_DEFAULT_TIME
#define BRIGHT_FADE_DEFAULT_TIME 3
#endif

void led_status_pross(void)
{
    static u8 temp;
    static u8 on_off = 0;

    if (flashTimer) {
        flashTimer--;
    }

    if (onoffcnt) {
        fadecnt = 0;
        if (flashTimer == 0) {
            onoffcnt--;
            if (onoffcnt == 0) {
                if (gLedContrl.LED_on_off) {
                    led_bright_dir_set(gLedContrl.LED_bright);
                } else {
                    led_pwm_dir_set(0);
                }
            } else if (onoffcnt % 2 == 0) {
                led_pwm_dir_set(50);
            } else {
                led_pwm_dir_set(0);
            }
            flashTimer = 80;
        }
        return;
    } else if (fadecnt) {
        if (flashTimer == 0) {
            if (fadedir == 0) {
                led_pwm_dir_set(led_bright_dir_temp);
                if (led_bright_dir_temp) {
                    led_bright_dir_temp--;
                } else {
                    fadecnt--;
                    fadedir = 1;
                }
            } else {
                led_pwm_dir_set(led_bright_dir_temp);
                if (++led_bright_dir_temp > fadebright) {
                    fadecnt--;
                    fadedir = 0;
                }
            }
            if (fadecnt == 0) {
                if (gLedContrl.LED_on_off) {
                    led_bright_dir_set(gLedContrl.LED_bright);
                } else {
                    led_pwm_dir_set(0);
                }
            }
            flashTimer = 2;
        }
        return;
    }
}

void wyLEDMsgProccess(int Msg)
{
    u16 temp;
    u8 static pairing_hold_key_cnt = 0;
    u8 static wifi_test = 0;

    if (Msg < MSG_LED_MIN || Msg > MSG_LED_MAX) {
        return;
    }

    MyLed_save_Cnt = 3;

    printf("wyLEDMsgProccess:%d\r\n", Msg);

    switch (Msg) {
    case MSG_LED_SLEEP_CANSEL:
        ledoffcnt = 0;
        led_sleep_off(0);
        onoffcnt = 2;
        printf("MSG_LED_SLEEP_CANSEL\n");
        break;

    case MSG_LED_SLEEP_10S_OFF:
        if (gLedContrl.LED_on_off) {
            led_sleep_off(10);
            onoffcnt = 2;
        }
        printf("MSG_LED_SLEEP_10S_OFF\n");
        break;

    case MSG_LED_SLEEP_30S_OFF:
        if (gLedContrl.LED_on_off) {
            led_sleep_off(30);
            onoffcnt = 2;
        }
        printf("MSG_LED_SLEEP_30S_OFF\n");
        break;

    case MSG_LED_SLEEP_1MIN_OFF:
        if (gLedContrl.LED_on_off) {
            led_sleep_off(60);
            onoffcnt = 4;
        }
        printf("MSG_LED_SLEEP_1HOUR_OFF\n");
        break;

    case MSG_LED_SLEEP_10MIN_OFF:
        if (gLedContrl.LED_on_off) {
            led_sleep_off(10 * 60);
            onoffcnt = 4;
        }
        printf("MSG_LED_SLEEP_10MIN_OFF\n");
        break;

    case MSG_LED_SLEEP_15MIN_OFF:
        if (gLedContrl.LED_on_off) {
            led_sleep_off(15 * 60);
            onoffcnt = 4;
        }
        printf("MSG_LED_SLEEP_1HOUR_OFF\n");
        break;

    case MSG_LED_SLEEP_30MIN_OFF:
        if (gLedContrl.LED_on_off) {
            led_sleep_off(30 * 60);
            onoffcnt = 6;
        }
        printf("MSG_LED_SLEEP_30MIN_OFF\n");
        break;

    case MSG_LED_SLEEP_1HOUR_OFF:
        if (gLedContrl.LED_on_off) {
            led_sleep_off(60 * 60);
            onoffcnt = 4;
        }
        printf("MSG_LED_SLEEP_1HOUR_OFF\n");
        break;

    case MSG_LED_SLEEP_2HOUR_OFF:
        if (gLedContrl.LED_on_off) {
            led_sleep_off(60 * 2 * 60);
            onoffcnt = 6;
        }
        printf("MSG_LED_SLEEP_2HOUR_OFF\n");
        break;

    case MSG_LED_USB_NIGHT_ON:
        if (gLedContrl.LED_bright < LITTLE_LIGHT_BRIGHT) {
            gLedContrl.LED_bright = LITTLE_LIGHT_BRIGHT;
        }
        printf("MSG_LED_USB_NIGHT_ON==%d\n", gLedContrl.LED_on_off);
        gLedContrl.LED_on_off = 1;
        wy_led_on_off(gLedContrl.LED_on_off);
        printf("-MSG_LED_USB_NIGHT_ON55555555555 ");
        break;

    case MSG_LED_ON:
        if (gLedContrl.LED_on_off == 0) {
            gLedContrl.LED_on_off = 1;
            wy_led_on_off(gLedContrl.LED_on_off);
        }
        break;

    case MSG_LED_OFF:
        printf("---------- led_off msg ");
        gLedContrl.LED_on_off = 0;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case MSG_LED_ON_OFF:
        printf("LED_on_off==%d!\r\n", gLedContrl.LED_on_off);
        if (gLedContrl.LED_on_off) {
            gLedContrl.LED_on_off = 0;
            wy_led_on_off(gLedContrl.LED_on_off);
        } else {
            led_power_on();
        }
        break;

#ifdef LED_Y_PORT
    case MSG_LED_VOICE_COLOR_TEMP:
        if (gLedContrl.LED_on_off == 0) {
            break;
        }
    case MSG_LED_COLOR_TEMP:
        if (gLedContrl.LED_W_buf == 255 && gLedContrl.LED_Y_buf == 0) {
            gLedContrl.LED_W_buf = 0;
            gLedContrl.LED_Y_buf = 255;
        } else if (gLedContrl.LED_W_buf == 0 && gLedContrl.LED_Y_buf == 255) {
            gLedContrl.LED_W_buf = DEFAUFT_MAX_WY;
            gLedContrl.LED_Y_buf = DEFAUFT_MAX_WY;
        }
        #ifndef COLOR_TEMP_KEY_DISABLE_NIGHT_LIGHT
        else if ((gLedContrl.LED_W_buf == DEFAUFT_MAX_WY) &&
                 (gLedContrl.LED_Y_buf == DEFAUFT_MAX_WY) &&
                 gLedContrl.LED_bright == MAX_BRIGHT &&
                 Msg != MSG_LED_VOICE_COLOR_TEMP) {
            gLedContrl.LED_W_buf = LITTLE_LIGHT_BRIGHT;
            gLedContrl.LED_Y_buf = LITTLE_LIGHT_BRIGHT;
        }
        #endif
        else {
            gLedContrl.LED_W_buf = 255;
            gLedContrl.LED_Y_buf = 0;
        }
        gLedContrl.LED_on_off = 1;
        wy_led_on_off(gLedContrl.LED_on_off);
        printf("W=%d  Y=%d\n", gLedContrl.LED_W_buf, gLedContrl.LED_Y_buf);
        break;

    case MSG_LED_VOICE_COLOR_TEMP_YELLOW:
        if (gLedContrl.LED_on_off == 0) {
            break;
        }
    case MSG_LED_COLOR_TEMP_YELLOW:
        printf("--MSG_LED_COLOR_TEMP_YELLOW \n");
        gLedContrl.LED_Y_buf = 255;
        gLedContrl.LED_W_buf = 0;
        gLedContrl.LED_on_off = 1;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case MSG_LED_VOICE_COLOR_TEMP_WHITE:
        if (gLedContrl.LED_on_off == 0) {
            break;
        }
    case MSG_LED_COLOR_TEMP_WHITE:
        printf("--MSG_LED_COLOR_TEMP_WHITE \n");
        gLedContrl.LED_Y_buf = 0;
        gLedContrl.LED_W_buf = 255;
        gLedContrl.LED_on_off = 1;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case MSG_LED_COLOR_TEMP_MOON:
        gLedContrl.LED_Y_buf = DEFAUFT_MAX_WY * 1 / 4;
        gLedContrl.LED_W_buf = DEFAUFT_MAX_WY * 3 / 4;
        gLedContrl.LED_on_off = 1;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case MSG_LED_VOICE_COLOR_TEMP_SUN:
        if (gLedContrl.LED_on_off == 0) {
            break;
        }
    case MSG_LED_COLOR_TEMP_SUN:
        gLedContrl.LED_Y_buf = DEFAUFT_MAX_WY;
        gLedContrl.LED_W_buf = DEFAUFT_MAX_WY;
        gLedContrl.LED_on_off = 1;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case MSG_LED_COLOR_TEMP_SUNSET:
        gLedContrl.LED_Y_buf = DEFAUFT_MAX_WY;
        gLedContrl.LED_W_buf = DEFAUFT_MAX_WY / 2;
        gLedContrl.LED_on_off = 1;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case MSG_LED_COLOR_TEMP_CANDLE:
        gLedContrl.LED_Y_buf = DEFAUFT_MAX_WY;
        gLedContrl.LED_W_buf = 0;
        gLedContrl.LED_on_off = 1;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;
#endif

    case MSG_LED_VOICE_MAX_BRIGHT:
        if (gLedContrl.LED_on_off == 0) {
            break;
        }
    case MSG_LED_MAX_BRIGHT:
    case MSG_LED_WY_MAX_BRIGHT:
    case MSG_LED_BRIGHT_SET_100PERCENT:
        gLedContrl.LED_Y_buf = DEFAUFT_MAX_WY;
        gLedContrl.LED_W_buf = DEFAUFT_MAX_WY;
        gLedContrl.LED_bright = 255;
        gLedContrl.LED_on_off = 1;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case MSG_LED_MID_BRIGHT:
        gLedContrl.LED_on_off = 1;
        gLedContrl.LED_bright = 255 / 2;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case MSG_LED_VOICE_MIN_BRIGHT:
        if (gLedContrl.LED_on_off == 0) {
            break;
        }
    case MSG_LED_MIN_BRIGHT:
        gLedContrl.LED_on_off = 1;
        gLedContrl.LED_bright = MIN_BRIGHT;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case MSG_LED_VOICE_BRIGHT_UP:
        if (gLedContrl.LED_on_off == 0) {
            break;
        }
        if (gLedContrl.LED_userbright < MAX_VOICE_BRIGHT_VALUE) {
            gLedContrl.LED_userbright++;
        } else {
			#ifdef MAX_MIN_LIGHT_FLASH_LED
            onoffcnt = 2;
			#endif
            gLedContrl.LED_userbright = MAX_BRIGHT_VALUE;
            gLedContrl.LED_bright = 255;
			#ifdef BEEP_IO
            deep_timer_start(1);
			#endif
            break;
        }
        if (gLedContrl.LED_userbright > MAX_VOICE_BRIGHT_VALUE) {
            gLedContrl.LED_userbright = MAX_VOICE_BRIGHT_VALUE;
        }
        gLedContrl.LED_bright = voice_bright_vaule[gLedContrl.LED_userbright];
        printf("voice 	LED_bright%d   LED_userbright=%d \n", gLedContrl.LED_bright, gLedContrl.LED_userbright);
        gLedContrl.LED_on_off = 1;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case MSG_LED_BRIGHT_UP:
        printf("-gLedContrl.LED_bright=%d \n", gLedContrl.LED_bright);
        if (gLedContrl.LED_userbright < MAX_BRIGHT_VALUE) {
            gLedContrl.LED_userbright++;
        } else {
            printf("MAX_BRIGHT_VALUE=%d \n", MAX_BRIGHT_VALUE);
            gLedContrl.LED_userbright = MAX_BRIGHT_VALUE;
            gLedContrl.LED_bright = 255;
			#ifdef BEEP_IO
            deep_timer_start(2);
			#endif
            break;
        }
        if (gLedContrl.LED_userbright > MAX_VOICE_BRIGHT_VALUE) {
            gLedContrl.LED_userbright = MAX_VOICE_BRIGHT_VALUE;
        }
        gLedContrl.LED_bright = bright_vaule[gLedContrl.LED_userbright];
        printf(" 	LED_bright%d   LED_userbright=%d \n", gLedContrl.LED_bright, gLedContrl.LED_userbright);
        gLedContrl.LED_on_off = 1;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case MSG_LED_VOICE_BRIGHT_DOWM:
        if (gLedContrl.LED_on_off == 0) {
            break;
        }
        if (gLedContrl.LED_userbright > MAX_VOICE_BRIGHT_VALUE) {
            gLedContrl.LED_userbright = MAX_VOICE_BRIGHT_VALUE;
        }
        if (gLedContrl.LED_userbright > MIN_BRIGHT) {
            gLedContrl.LED_userbright--;
        }
		#ifdef MAX_MIN_LIGHT_FLASH_LED
        else {
			#ifdef BEEP_IO
            deep_timer_start(1);
			#endif
            onoffcnt = 2;
        }
		#endif
        gLedContrl.LED_bright = voice_bright_vaule[gLedContrl.LED_userbright];
        printf("voice 	LED_bright%d   LED_userbright=%d \n", gLedContrl.LED_bright, gLedContrl.LED_userbright);
        gLedContrl.LED_on_off = 1;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case MSG_LED_BRIGHT_DOWM:
        printf("-gLedContrl.LED_bright=%d  gLedContrl.LED_Y_buf =%d gLedContrl.LED_W_buf=%d\n", gLedContrl.LED_bright, gLedContrl.LED_Y_buf, gLedContrl.LED_W_buf);
        if (gLedContrl.LED_bright < bright_vaule[MIN_BRIGHT]) {
            gLedContrl.LED_bright = bright_vaule[MIN_BRIGHT];
        }
        if (gLedContrl.LED_userbright > MAX_BRIGHT_VALUE) {
            gLedContrl.LED_userbright = MAX_BRIGHT_VALUE;
        }
        if (gLedContrl.LED_userbright > MIN_BRIGHT) {
            gLedContrl.LED_userbright--;
        }
		#ifdef MAX_MIN_LIGHT_FLASH_LED
        else if (Msg == MSG_LED_VOICE_BRIGHT_DOWM) {
            onoffcnt = 2;
        }
		#endif

        gLedContrl.LED_bright = bright_vaule[gLedContrl.LED_userbright];
        printf(" 	LED_bright%d   LED_userbright=%d \n", gLedContrl.LED_bright, gLedContrl.LED_userbright);
        gLedContrl.LED_on_off = 1;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;
    }
}

/*******************************************************************************
 * yk :
 ******************************************************************************/
#if BYLE_APP_ENABLE
void updata_led_to_app(void)
{
    u8 cmd_rsp_buffer[30];
    cmd_rsp_buffer[0] = 0;
    cmd_rsp_buffer[1] = 0;
    cmd_rsp_buffer[2] = 0;
    cmd_rsp_buffer[3] = gLedContrl.LED_W_buf;
    cmd_rsp_buffer[4] = gLedContrl.LED_Y_buf;
    cmd_rsp_buffer[5] = gLedContrl.LED_bright;
    cmd_rsp_buffer[6] = gLedContrl.LED_on_off;
    cmd_rsp_buffer[7] = 1;
    user_ble_send_packege(SLAVE_SET_LED_STATUS, cmd_rsp_buffer, 9, SEND_NOW);
}

u16 user_ble_led_data_handle(u16 command, u8 *CmdData, u8 len)
{
    // u8 segdata[30] ;
    u8 cmd_rsp_buffer[30];
    u8 ret = BLE_PARSE_SUCCESS;
    LED_PowerCnt = 5;

    switch (command) {
    case SLAVE_WY_LED_STATUS:
		#if LED_Y_PORT
        cmd_rsp_buffer[0] = 0x55;
		#endif
        ResponseCommand(SLAVE_WY_LED_STATUS, cmd_rsp_buffer, 1);
        break;

    case SLAVE_MULIT_LED_STATUS:
        printf("SLAVE_MULIT_LED_STATUS\r\n");
        ResponseCommand(SLAVE_MULIT_LED_STATUS, cmd_rsp_buffer, 0);
        break;

    case SLAVE_GET_LED_STATUS:
        printf("GET_LED_STATUS\r\n");
        cmd_rsp_buffer[0] = 0;
        cmd_rsp_buffer[1] = 0;
        cmd_rsp_buffer[2] = 0;
        cmd_rsp_buffer[3] = gLedContrl.LED_W_buf;
        cmd_rsp_buffer[4] = gLedContrl.LED_Y_buf;
        cmd_rsp_buffer[5] = gLedContrl.LED_bright;
        cmd_rsp_buffer[6] = gLedContrl.LED_on_off;
        cmd_rsp_buffer[7] = 1;
        cmd_rsp_buffer[9] = 255;
        ResponseCommand(SLAVE_GET_LED_STATUS, cmd_rsp_buffer, 10);
        break;

    case SLAVE_LED_ON_OFF: // refer to pwm.h
        printf("SLAVE_LED_ON_OFF==%d\r\n", CmdData[0]);
        gLedContrl.LED_on_off = CmdData[0];

        if ((gLedContrl.LED_W_buf == 0 || gLedContrl.LED_W_buf > 128) && CmdData[0]) {
            gLedContrl.LED_W_buf = DEFAUFT_MAX_WY;
        }
		#if LED_Y_PORT
        if ((gLedContrl.LED_Y_buf == 0 || gLedContrl.LED_Y_buf > 128) && CmdData[0]) {
            gLedContrl.LED_Y_buf = DEFAUFT_MAX_WY;
        }
		#endif
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case SLAVE_LED_COLOR_TEMPERATURE:
        //   printf("BRIGHT ==%d\r\n",CmdData[2]);
        gLedContrl.LED_on_off = 1;
        if (gLedContrl.LED_W_buf == 0 && gLedContrl.LED_Y_buf == 0) {
            gLedContrl.LED_W_buf = DEFAUFT_MAX_WY;
            gLedContrl.LED_Y_buf = DEFAUFT_MAX_WY;
        }
        if (gLedContrl.LED_bright == 0) {
            gLedContrl.LED_bright = 255;
            gLedContrl.LED_userbright = MAX_BRIGHT_VALUE;
        }
        gLedContrl.LED_bright = CmdData[0];
        wy_led_on_off(gLedContrl.LED_on_off);
        ledfadeTimer = 0;
        break;

    case SLAVE_LED_YELLOW:
        printf("WY==%d!\r\n", CmdData[0]);
        gLedContrl.LED_Y_buf = CmdData[0] * 255 / 32;
        gLedContrl.LED_userbright = gLedContrl.LED_Y_buf * MAX_BRIGHT_VALUE / 255;
        gLedContrl.LED_on_off = 1;
        gLedContrl.LED_W_buf = DEFAUFT_MAX_WY;
        gLedContrl.LED_W_buf = 255 - gLedContrl.LED_Y_buf;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case SLAVE_LED_COOL_WARM_TEMPERATURE:
        printf("CW==%d!\r\n", CmdData[0]);
        gLedContrl.LED_Y_buf = CmdData[0];
        gLedContrl.LED_W_buf = 255 - CmdData[0];
        gLedContrl.LED_userbright = gLedContrl.LED_Y_buf * MAX_BRIGHT_VALUE / 255;
        gLedContrl.LED_on_off = 1;
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case SLAVE_LED_COLOR_TEMPERATURE_MODE:
        ledfadeTimer = 50;
        gLedContrl.LED_on_off = 1;
        printf("YW_MODE==%d!\r\n", CmdData[0]);
        switch (CmdData[0]) {
        case 1:
            gLedContrl.LED_Y_buf = 0;
            gLedContrl.LED_W_buf = 255;
            break;
        case 2:
            gLedContrl.LED_Y_buf = 70;
            gLedContrl.LED_W_buf = 185;
            break;
        case 3:
            gLedContrl.LED_Y_buf = DEFAUFT_MAX_WY; // 180;
            gLedContrl.LED_W_buf = DEFAUFT_MAX_WY; // 70;
            break;
        case 4:
            gLedContrl.LED_Y_buf = 200;
            gLedContrl.LED_W_buf = 55;
            break;
        case 5:
            gLedContrl.LED_Y_buf = 255;
            gLedContrl.LED_W_buf = 0;
            break;
        }
        if (gLedContrl.LED_bright == 0) {
            gLedContrl.LED_bright = 255;
            gLedContrl.LED_userbright = MAX_BRIGHT_VALUE;
        }
        printf("YW==%d %d!\r\n", gLedContrl.LED_Y_buf, gLedContrl.LED_W_buf);
        wy_led_on_off(gLedContrl.LED_on_off);
        break;

    case SLAVE_LED_BRIGHT: // refer to pwm.h
        printf("BRIGHT==%d\r\n", CmdData[0]);
        gLedContrl.LED_bright = CmdData[0];
        gLedContrl.LED_on_off = 1;
        wy_led_on_off(gLedContrl.LED_on_off);
        printf("gLedContrl.LED_bright=%d \n", gLedContrl.LED_bright);
        ledfadeTimer = 50;
        break;

    case SLAVE_LED_NUNBER_SET:
        printf("SLAVE_LED_NUNBER_SET==%d\r\n", CmdData[0]);
        break;
    }
    return ret;
}
#else
void updata_led_to_app(void)
{
}
#endif

/*******************************************************************************
 * yk :
 ******************************************************************************/
#ifdef BYLE_kws_music_led
void send_led_msg(uint8_t cmd_index)
{
	#ifdef LED_Y_PORT
    if (music_led_wy_msg_table[cmd_index] != KEY_NULL) {
        printf("music_led_wy_msg_table %d\n", cmd_index);
        wyLEDMsgProccess(music_led_wy_msg_table[cmd_index]);
    }
	#else
    if (music_led_w_msg_table[cmd_index] != KEY_NULL) {
        printf("music_led_w_msg_table %d\n", cmd_index);
        wyLEDMsgProccess(music_led_w_msg_table[cmd_index]);
    }
	#endif
}

int wy_led_handle_action(int cmd_index)
{
    int msg = KEY_NULL;
    printf("lite_music_led=%d \n", cmd_index);

    switch (cmd_index) {
	#ifdef user_wakeup_uni1
    case user_wakeup_uni1:
	#endif
    case eCMD_wakeup_uni:
		#if (KWS_CMD_MODE == ENGINE_KWS_MODE_WAKEUP)
		#ifdef BEEP_IO
        deep_timer_start(1);
		#else

        if (is_wy_led_on_off()) {
			#ifdef ASR_FLASH_LED
            asr_led_flash_start();
			#endif

			#ifdef WAKE_UP_LED_FLASH
            wy_led_set_flash(2);
			#else
            wy_led_set_fade(2, 50); //	 led_set_flash(2);
			#endif
        } else {
			#ifdef ASR_FLASH_LED
            asr_led_flash_start();
			#endif

			#ifdef WAKE_UP_LED_FLASH
            wy_led_set_flash(3);
			#else
            wy_led_set_fade(2, 30); // led_set_flash(3);
			#endif
        }
		#endif
		#endif
        break;

#ifdef USER_open0
    case USER_open0:
#endif
#ifdef USER_open2
    case USER_open2:
#endif
#ifdef USER_open3
    case USER_open3:
#endif
#ifdef USER_open4
    case USER_open4:
#endif
#ifdef USER_open5
    case USER_open5:
#endif
    case eCMD_default_open:
        printf("open light	\n");
        if (is_wy_led_on_off() == 0) {
            printf("eCMD_default_open \n");
            send_led_msg(cmd_index);
        }
        break;

    default:
		#ifdef MAX_LED_CMD_INDEX
        if (cmd_index > MAX_LED_CMD_INDEX) {
            break;
        }
		#endif
        if (is_wy_led_on_off()) {
            printf("eCMD_led5555 %d \n", cmd_index);
            send_led_msg(cmd_index);
        }
        break;
    }
    return KEY_NULL;
}
#endif

/*******************************************************************************
 * yk :
 ******************************************************************************/
#if KWS_CMD_AUTO_MATCH_ACTION_EN
int kws_auto_match_wy_led_action(int index, unsigned int key_word_hash_code)
{
    switch (index) {
    case eCMD_wakeup_uni:
		#if (KWS_CMD_MODE == ENGINE_KWS_MODE_WAKEUP)
        if (is_wy_led_on_off()) {
			#ifdef ASR_FLASH_LED
            asr_led_flash_start();
			#endif
			#ifdef WAKE_UP_LED_FLASH
            wy_led_set_flash(2);
			#else
            wy_led_set_fade(2, 50); //   led_set_flash(2);
			#endif
        } else {
			#ifdef ASR_FLASH_LED
            asr_led_flash_start();
			#endif

			#ifdef WAKE_UP_LED_FLASH
            wy_led_set_flash(3);
			#else
            wy_led_set_fade(2, 30); // led_set_flash(3);
			#endif
        }
		#ifdef BEEP_IO
        deep_timer_start(1);
		#endif
		#endif
        break;
    }

    switch (key_word_hash_code) {
    case 3196940412U: // 打开灯
    case 2438769644U: // 开灯
    case 3447216717U: // 打开灯光
    case 3464944198U: // 打开电灯
    case 3188949546U: // 回来了
        user_send_key_msg(MSG_LED_ON);
        break;

    case 745154473U:  // 关闭灯
    case 2506143744U: // 关闭灯光
    case 2389495330U: // 关灯
    case 2523871225U: // 关闭电灯
    case 1492864401U: // 睡觉了
    case 1730953942U: // 出去了
        user_send_key_msg(MSG_LED_OFF);
        break;

    case 2810246524U: // 变颜色
    case 778411985U:  // 改变颜色
    case 349759545U:  // 改颜色
    case 2397924347U: // 变光changemode
    case 691240471U:  // 改变灯光changemode1
        user_send_key_msg(MSG_LED_VOICE_COLOR_TEMP);
        break;

    case 3149927727U: // 音乐律动
    case 3158896343U: // 音乐模式
        user_send_key_msg(MSG_LED_SENOR_MODE);
        break;

    case 2552483103U: ///*黄色
        user_send_key_msg(MSG_LED_YELLOW);
        break;

    case 2496982470U: ///*绿色
        user_send_key_msg(MSG_LED_GREEG);
        break;

    case 2487657887U: ///*蓝色
        user_send_key_msg(MSG_LED_BLUE);
        break;

    case 2495195010U: ///*红色
        user_send_key_msg(MSG_LED_REG);
        break;

    case 2489922003U: ///*紫色
        user_send_key_msg(MSG_LED_PURPLE);
        break;

    case 2525194547U: ///*青色
        user_send_key_msg(MSG_LED_cyan);
        break;

    case 2465523174U: ///*白色
        user_send_key_msg(MSG_LED_WHITE);
        break;

    case 367697463U: // 三十秒后关灯
        user_send_key_msg(MSG_LED_SLEEP_30S_OFF);
        break;

    case 3237664537U: // 十分钟后关灯
        user_send_key_msg(MSG_LED_SLEEP_10MIN_OFF);
        break;

    case 2243289742U: // 三十分钟后关灯
        user_send_key_msg(MSG_LED_SLEEP_30MIN_OFF);
        break;

    case 3946143584U: // 取消定时
        user_send_key_msg(MSG_LED_WHITE);
        break;

    case 2165372067U: // 白色光
    case 3469798295U: // 打开白光coolmode2
    case 2465520126U: // 白光coolmode
        user_send_key_msg(MSG_LED_VOICE_COLOR_TEMP_WHITE);
        break;

    case 2923337418U: // 黄色光
    case 2552480055U: // 黄光warmmode
    case 3556758224U: // 打开黄光warmmode2
        user_send_key_msg(MSG_LED_VOICE_COLOR_TEMP_YELLOW);
        break;

    case 104258997U:  // 中性光sunmode1
    case 3631241595U: // 自然光
        user_send_key_msg(MSG_LED_VOICE_COLOR_TEMP_SUN);
        break;

    case 175714954U:  // 亮一点brightthelight
    case 1648810031U: // 调亮一点
        user_send_key_msg(MSG_LED_VOICE_BRIGHT_UP);
        break;

    case 1982669269U: // 暗一点dimthelight
    case 3455764346U: // 调暗一点
        user_send_key_msg(MSG_LED_VOICE_BRIGHT_DOWM);
        break;

    case 150556503U: // 最大亮度
        user_send_key_msg(MSG_LED_VOICE_MAX_BRIGHT);
        break;

    case 4059159475U: // 最小亮度
        user_send_key_msg(MSG_LED_VOICE_MIN_BRIGHT);
        break;

    case 3489330275U: // 中等亮度
        user_send_key_msg(MSG_LED_VOICE_MID_BRIGHT);
        break;

    case 4274869873U: // 夜灯模式
    case 683176124U:  // 小夜灯nightlight
        user_send_key_msg(MSG_LED_USB_NIGHT_ON);
        break;

    default:
        return index;
    }
    return -1;
}
#endif

#endif
