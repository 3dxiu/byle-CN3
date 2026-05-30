#include "app_config.h"
#include "system/includes.h"
#include "cpu.h"
#include "app_task.h"
#include "app_main.h"
#include "key_event_deal.h"
#include "btstack/avctp_user.h"
#include "common/app_common.h"
#include "asm/uart_dev.h"
#include "gpio.h"
#include "event.h"
#include "byle_include.h"

/*******************************************************************************
 * yk :
 ******************************************************************************/
void set_io_pull_down_input(u32 gpio)
{
    gpio_direction_input(gpio);
    gpio_set_pull_down(gpio, 1);
    gpio_set_pull_up(gpio, 0);
    gpio_set_die(gpio, 1);
}

void set_io_pull_up_input(u32 gpio)
{
    gpio_direction_input(gpio);
    gpio_set_pull_down(gpio, 0);
    gpio_set_pull_up(gpio, 1);
    gpio_set_die(gpio, 1);
}

void set_port_interrupt_edge(u32 port, u8 edge)
{
    if (edge) {
        BL_WAKEUP->CON1 &= ~BIT(0);
        gpio_set_pull_up(port, 1);
        gpio_set_pull_down(port, 0);
    } else {
        BL_WAKEUP->CON1 |= BIT(0);
        gpio_set_pull_up(port, 0);
        gpio_set_pull_down(port, 1);
    }
}

/*******************************************************************************
 * yk :
 ******************************************************************************/
#ifdef SHAKE_DET_PORT

#ifndef Earthquakealarm_LEVEL
#define Earthquakealarm_LEVEL 20
#endif
static u8 alarm_det_cnt = 0, alarm_time_out = 0;
u16 shake_timer_id = 0;

u16 alarm_disable_cnt = 300;

#if defined(LED_Y_PORT) && defined(LED_W_PORT)
#define shake_define_msg MSG_LED_VOICE_COLOR_TEMP
#else
#define shake_define_msg MSG_LED_COLOR_DISP_MODE_SEL_NO_WY
#endif

void shake_det_diable(u16 ms100)
{
    alarm_disable_cnt = ms100 * 10;
}
void shake_det_check(void)
{
    static u16 cnt, led_off_det_time_out;
    static u8 alarm_cnt, ran_index = 0, led_off_det_cnt = 0;

    cnt++;
    if (alarm_disable_cnt) {

        led_off_det_cnt = 0;
        alarm_disable_cnt--;
        alarm_det_cnt = 0;
        return;
    }
    if (alarm_time_out) {
        if (--alarm_time_out == 0) {
            if (alarm_det_cnt) {
                printf("\alarm_time_out=%d\n", alarm_det_cnt);
            }
            alarm_det_cnt = 0;
        }
    }

    if (led_off_det_time_out) {
        if (--led_off_det_time_out == 0) {

            printf("\led_off_det_time_out =%d\n", led_off_det_cnt);
            led_off_det_cnt = 0;
        }
    }

    if (alarm_det_cnt) {

        if (alarm_det_cnt > Earthquakealarm_LEVEL && alarm_cnt == 0) {
#ifdef CAIGAN_007
            if (gLedContrl.LED_on_off == 0 || a2dp_get_status() == BT_MUSIC_STATUS_STARTING) {
                return;
            }
#endif
            alarm_cnt = 60;
#ifdef LED_OFF_DUBLE_SHAKE_TO_ON
            if (gLedContrl.LED_on_off == 0) {
                led_off_det_cnt++;
                led_off_det_time_out = 200;
                alarm_det_cnt = 0;
                alarm_cnt = 30;
                printf("\led_off_det_cnt =%d\n", led_off_det_cnt);
                if (led_off_det_cnt < 2) {
                    return;
                }
            }
            led_off_det_cnt = 0;

            gLedContrl.LED_on_off = 1;
#endif
#ifdef shake_define_msg2
            user_send_key_msg(shake_define_msg2);
#endif

            user_send_key_msg(shake_define_msg);
            printf("\start =%d\n", alarm_det_cnt);
        }

        // printf("\alarm_det_cnt=%d\n",alarm_det_cnt);
    }

    if (alarm_cnt) {

        alarm_det_cnt = 0;
        alarm_cnt--;
        // printf("\alarm_cnt=%d\n",alarm_cnt);
    }
}

void shake_det_on_off(u8 on)
{
    printf("\shake_det_on of =%d\n", shake_timer_id);

    if (shake_timer_id == 0 && on) {

        led_set_flash(4);
        printf("\shake_det_on =%d\n", shake_timer_id);
        shake_timer_id = sys_s_hi_timer_add(NULL, shake_det_check, 10);
        port_interrupt_init(SHAKE_DET_PORT, 1); // 上升沿触发
    } else if (shake_timer_id && on == 0) {

        led_set_flash(2);
        printf("\shake_det__off =%d\n", shake_timer_id);
        sys_hi_timeout_del(shake_timer_id);
        shake_timer_id = 0;
        port_interrupt_close(SHAKE_DET_PORT); // 上升沿触发
    }
}

void shake_det_irq_fun(void)
{
    alarm_det_cnt++;
    alarm_time_out = 20;
}

void shake_det_int(void)
{
    gpio_set_die(SHAKE_DET_PORT, 1);
    gpio_set_direction(SHAKE_DET_PORT, 1);
    gpio_set_pull_down(SHAKE_DET_PORT, 0);
    gpio_set_pull_up(SHAKE_DET_PORT, 1);
    if (MyContrl.shake_en != 0x55) {
        shake_timer_id = sys_s_hi_timer_add(NULL, shake_det_check, 10);
        port_wkup_interrupt_init(SHAKE_DET_PORT, 1, shake_det_irq_fun); // 下升沿触发
    }
}

int shake_msg(int msg, int value)
{
    static u8 ran_index = 0;

    switch (msg) {
    case MSG_SHAKE_TONE_CHANGE:
#ifdef PAIPAI_TONE1

        ran_index = ~ran_index;
        if (ran_index)
            kws_play_tone(PAIPAI_TONE2);
        else
            kws_play_tone(PAIPAI_TONE1);
#endif

        break;
    case MSG_SHAKE_ON_OFF:
        if (MyContrl.shake_en != 0x55) {
            shake_det_on_off(0);
            MyContrl.shake_en = 0x55;
        } else {

            MyContrl.shake_en = 0;
            shake_det_on_off(1);
        }
        printf("MSG_SHAKE_ON_OFF =%x \n", MyContrl.shake_en);
        my_user_save_info();

        break;
    }
}

#endif

/*******************************************************************************
 * yk :
 ******************************************************************************/
#if TCFG_SW_POWER_PORT_ENABLE

void sw_power_check(void *priv)
{
    static u8 sw_key_cnt = 4, sw_on_key_cnt = 4;

    if (!get_power_on_status()) {
        sw_on_key_cnt = 0;
        if (gVar.user_power_off == 0) {
            printf("sw_key_cnt %d\r\n", sw_key_cnt);
            if (++sw_key_cnt > 3) {
                printf("MSG_POWER_OFF %d\r\n", sw_key_cnt);
                MyPowerOffHandle();
				#if TCFG_CHARGE_ENABLE
                if (!get_charge_online_flag())
				#endif
                    power_set_soft_poweroff();
            }
        }
    } else {
        if (gVar.user_power_off) {
            if (++sw_on_key_cnt > 3) {
                // user_send_key_msg(MSG_POWER_ON);
                MyPowerOnHandle();
            }
        }
        sw_key_cnt = 0;
    }
}

void sw_power_init(void)
{
#if SW_KEY_POWER_CONNECT_WAY == 0
    set_io_pull_down_input(SW_POWER_PORT);
#else
    set_io_pull_up_input(SW_POWER_PORT);
#endif
    sys_s_hi_timer_add(NULL, sw_power_check, 50);
}

#endif

/*******************************************************************************
 * yk :
 ******************************************************************************/
u32 led_off_timer_cnt = 0;
u16 led_off_timer = 0;

static void led_off_timeout(void)
{
    led_off_timer_cnt = 0;
	led_off_timer = 0;

//    app_task_put_key_msg(MSG_LED_OFF, 0);//yk：用这个发消息没反应
    user_send_key_msg(MSG_LED_OFF);//yk: 用这个替代可以
}

void led_sleep_off(u32 second)
{
    led_off_timer_cnt = second;

    if (led_off_timer) {
        sys_hi_timeout_del(led_off_timer);
        led_off_timer = 0;
    }
    if (led_off_timer_cnt) {
        led_off_timer = sys_hi_timeout_add(NULL, led_off_timeout, led_off_timer_cnt * 1000);
	}
}

/*******************************************************************************
 * yk :
 ******************************************************************************/
#ifdef LED_OFF_TO_POWER_OFF_TIMER

// #define LED_OFF_TO_POWER_OFF_TIMER  60*60// 1小时
u32 power_off_cnt = LED_OFF_TO_POWER_OFF_TIMER;
void led_power_off_check(void)
{
    u8 cmd_rsp_buffer[50] = {0};
    u8 offset = 0, i;

    if (is_led_on_off()) {
        if (power_off_cnt
#if TCFG_CHARGE_ENABLE
            && !get_charge_online_flag()
#endif
        ) {

            if (--power_off_cnt == 0) {
                MyPowerOffHandle();
                power_set_soft_poweroff();
            }
        }

    } else {
        power_off_cnt = LED_OFF_TO_POWER_OFF_TIMER;
    }
}

void led_power_off_init(void)
{
    sys_hi_timer_add(NULL, led_power_off_check, 1000);
}
late_initcall(led_power_off_init);

#endif
