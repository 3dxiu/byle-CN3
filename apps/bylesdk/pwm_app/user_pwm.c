#include "cpu.h"
#include "gpio.h"
#include "common/app_common.h"
#include "app_config.h"
#include "user_pwm.h"
#include "timer.h"

void PWM_output_channle(u32 hw_port, BL_TIMER_TypeDef *BL_TIMERx, u8 outputchannl)
{
    u8 con3bitcnt = 14;

    switch ((u32)BL_TIMERx) {
    case (u32)BL_TIMER0: // only  CHANNEL_0  CHANNEL_1
        con3bitcnt = 2;
        break;
    case (u32)BL_TIMER1: // only  CHANNEL_0  CHANNEL_2
        con3bitcnt = 3;
        break;
    case (u32)BL_TIMER2: // only  CHANNEL_1  CHANNEL_2
        con3bitcnt = 14;
        break;
    case (u32)BL_TIMER3:
        con3bitcnt = 15;
        break;
    case (u32)BL_TIMER4:
        con3bitcnt = 12;
        break;
    case (u32)BL_TIMER5:
        con3bitcnt = 13;
        break;
    }

    if (outputchannl == USE_OUTPUT_CHANNEL_2) {
        printf("---USE_OUTPUT_CHANNEL_2  \n");

        BL_IOMAP->CON3 &= ~(0b1111 << 24);
        BL_IOMAP->CON3 |= (con3bitcnt << 24);
        gpio_write(hw_port, 1);
        gpio_set_die(hw_port, 0);
        gpio_set_direction(hw_port, 0);
        gpio_set_pull_up(hw_port, 1);
        gpio_set_pull_down(hw_port, 1);

    } else if (outputchannl == USE_OUTPUT_CHANNEL_1) {
        printf("---USE_OUTPUT_CHANNEL_1  \n");

        BL_IOMAP->CON3 &= ~(0b1111 << 20);
        BL_IOMAP->CON3 |= (con3bitcnt << 20);
        gpio_write(hw_port, 0);
        gpio_set_die(hw_port, 1);
        gpio_set_direction(hw_port, 0);
        gpio_set_pull_up(hw_port, 1);
        gpio_set_pull_down(hw_port, 1);

    } else if (outputchannl == USE_OUTPUT_CHANNEL_0) {
        printf("---USE_OUTPUT_CHANNEL_0  \n");

        BL_IOMAP->CON1 &= ~(0b1111 << 8);
        BL_IOMAP->CON1 |= (con3bitcnt << 8);
        gpio_write(hw_port, 0);
        gpio_set_die(hw_port, 0);
        gpio_set_direction(hw_port, 0);
        gpio_set_pull_up(hw_port, 1);
        gpio_set_pull_down(hw_port, 1);
    }
}

BL_TIMER_TypeDef *get_idle_timer(BL_TIMER_TypeDef *withtout_timer1, BL_TIMER_TypeDef *withtout_timer2)
{
    if ((withtout_timer1 != BL_TIMER0 && withtout_timer2 != BL_TIMER0) && ((BL_TIMER0->CON & 0x03) == 0)) {
        printf("BL_TIMER0");
        return BL_TIMER0;
    }
    if ((withtout_timer1 != BL_TIMER2 && withtout_timer2 != BL_TIMER2) && ((BL_TIMER2->CON & 0x03) == 0)) {
        printf("BL_TIMER2");
        return BL_TIMER2;
    }
    if ((withtout_timer1 != BL_TIMER3 && withtout_timer2 != BL_TIMER3) && ((BL_TIMER3->CON & 0x03) == 0)) {
        printf("BL_TIMER3");
        return BL_TIMER3;
    }
#if TCFG_AUDIO_DAC_CONNECT_MODE != DAC_OUTPUT_MONO_R || TCFG_AUDIO_ADC_ENABLE == 0 /// PB7在 DAC 上
    if ((withtout_timer1 != BL_TIMER5 && withtout_timer2 != BL_TIMER5) && ((BL_TIMER5->CON & 0x03) == 0)) {
        printf("BL_TIMER5");
        return BL_TIMER5;
    }
#endif
    if ((withtout_timer1 != BL_TIMER4 && withtout_timer2 != BL_TIMER4) && ((BL_TIMER4->CON & 0x03) == 0)) {
        printf("BL_TIMER4");
        return BL_TIMER4;
    }

    printf("BL_TIMER NULL");
    return NULL;
}

bool check_timer_is_idle(BL_TIMER_TypeDef *BL_TIMERx)
{
    if (BL_TIMERx->CON & (BIT(0) | BIT(1)) == 0) {
        return 1;
    }
    return 0;
}

BL_TIMER_TypeDef *get_pwm_channle_from_io(u32 hw_port)
{
    BL_TIMER_TypeDef *BL_TIMERx = NULL;

    switch (hw_port) {
    case IO_PORTA_05:
        BL_TIMERx = BL_TIMER0;
        break;
        // case IO_PORTC_04:
        //     BL_TIMERx = BL_TIMER1;
        //     break;
    case IO_PORTB_03:
        BL_TIMERx = BL_TIMER2;
        break;
    case IO_PORTB_05:
        BL_TIMERx = BL_TIMER3;
        break;
    case IO_PORTA_01:
        BL_TIMERx = BL_TIMER4;
        break;
    case IO_PORTA_03:
    case IO_PORTB_07:
        BL_TIMERx = BL_TIMER5;
        break;
    }

    return BL_TIMERx;
}

void user_pwm_init(u32 user_hw_port, BL_TIMER_TypeDef *BL_TIMERx, u8 outputchannl, u32 freq)
{
    u32 hw_port;
    switch ((u32)BL_TIMERx) {
    case (u32)BL_TIMER0:
        hw_port = IO_PORTA_05;
        break;
    case (u32)BL_TIMER1:
        hw_port = IO_PORTC_04;
        break;
    case (u32)BL_TIMER2:
        hw_port = IO_PORTB_03;
        break;
    case (u32)BL_TIMER3:
        bit_clr_ie(IRQ_TIME3_IDX);
        hw_port = IO_PORTB_05;
        break;
    case (u32)BL_TIMER4:
        hw_port = IO_PORTA_01;
        break;
    case (u32)BL_TIMER5:
        hw_port = IO_PORTB_07;
        break;
    }

    if (hw_port != user_hw_port) {
        PWM_output_channle(user_hw_port, BL_TIMERx, outputchannl);
    } else {
        gpio_set_die(hw_port, 1);
        gpio_set_pull_up(hw_port, 0);
        gpio_set_pull_down(hw_port, 0);
        gpio_set_direction(hw_port, 0);
    }

    BL_TIMERx->CON = 0;
    BL_TIMERx->CON |= (0b10 << 2);
    BL_TIMERx->CON |= (0b0001 << 4);
    BL_TIMERx->PRD = PWM_SYS_OSC_HZ / (freq * 4);
    BL_TIMERx->CNT = 0;
    BL_TIMERx->CON |= (0b01 << 0);
    BL_TIMERx->CON |= BIT(8);
    // #if PWM_HIGH_ON
    BL_TIMERx->CON &= ~BIT(9);
    // #else
    // BL_TIMERx->CON |=BIT(9);
    // #endif

#if BYLE_IR_EMITTER_ENABLE
    if (user_hw_port == IR_EMITTER_PORT) {
        BL_TIMERx->CON &= ~BIT(9);
    }
#endif

#if (TCFG_CLOCK_SYS_SRC == SYS_CLOCK_INPUT_PLL_RCL)
    BL_TIMERx->CON &= ~BIT(3);
#endif
    BL_TIMERx->PWM = 0;
}

void PWMTimerPreInt(BL_TIMER_TypeDef *BL_TIMERx, u32 freq, u8 pwm_off_levle)
{
    if ((u32)BL_TIMERx == (u32)BL_TIMER3) {
        bit_clr_ie(IRQ_TIME3_IDX);
    }
    BL_TIMERx->CON = 0;
    BL_TIMERx->CON |= (0b10 << 2);
    BL_TIMERx->CON |= (0b0001 << 4);
    BL_TIMERx->PRD = PWM_SYS_OSC_HZ / (freq * 4);
    BL_TIMERx->CNT = 0;
    BL_TIMERx->CON |= (0b01 << 0);
    BL_TIMERx->CON &= ~BIT(8);
    //    BL_TIMERx->CON |= BIT(8);
    BL_TIMERx->PWM = 0;
    if (pwm_off_levle) {
        BL_TIMERx->CON &= ~BIT(9);
    } else {
        BL_TIMERx->CON |= BIT(9);
    }
}

void user_set_pwm_duty(BL_TIMER_TypeDef *BL_TIMERx, u8 duty)
{
    u32 duty1;
    BL_TIMERx->PWM = (BL_TIMERx->PRD * duty) / PWM_MAX_DUTY_VALUE;
}

void pwm_io_close(u32 user_hw_port, u8 high_low)
{
    gpio_set_die(user_hw_port, 0);
    gpio_set_direction(user_hw_port, 0);
    gpio_set_pull_up(user_hw_port, 0);
    gpio_set_pull_down(user_hw_port, 0);
    gpio_write(user_hw_port, high_low);
}

void PWM_dis_output_channle(u32 hw_port, BL_TIMER_TypeDef *BL_TIMERx)
{
    printf("PWM_dis_output_channle\n", hw_port);

    BL_TIMERx->CON = 0;
    BL_TIMERx->PWM = 0;
    gpio_set_direction(hw_port, 1);
    gpio_set_pull_up(hw_port, 0);
    gpio_set_pull_down(hw_port, 0);
}
