#ifndef __USER_PWM_H__
#define __USER_PWM_H__

#define PWM_MAX_DUTY_VALUE 255 /// pwmռ�ձ����ֵ10000�����ø�
#define USE_OUTPUT_CHANNEL_0 1 /// ʹ��output channel 0
#define USE_OUTPUT_CHANNEL_1 2 /// ʹ��output channel 1
#define USE_OUTPUT_CHANNEL_2 3 /// ʹ��output channel 2

#if (TCFG_CLOCK_SYS_SRC == SYS_CLOCK_INPUT_PLL_RCL)
#define PWM_SYS_OSC_HZ 64000000 /// BZ
#else
#define PWM_SYS_OSC_HZ 24000000 /// PWM�ľ���Դѡ��24M
#endif

void PWM_output_channle(u32 hw_port, BL_TIMER_TypeDef *BL_TIMERx, u8 outputchannl);
void user_pwm_init(u32 user_hw_port, BL_TIMER_TypeDef *BL_TIMERx, u8 outputchannl, u32 freq);
void PWMTimerPreInt(BL_TIMER_TypeDef *BL_TIMERx, u32 freq, u8 pwm_off_levle);
void user_set_pwm_duty(BL_TIMER_TypeDef *BL_TIMERx, u8 duty);
void pwm_io_close(u32 user_hw_port, u8 high_low);
BL_TIMER_TypeDef *get_pwm_channle_from_io(u32 hw_port);
BL_TIMER_TypeDef *get_idle_timer(BL_TIMER_TypeDef *withtout_timer1, BL_TIMER_TypeDef *withtout_timer2);
bool check_timer_is_idle(BL_TIMER_TypeDef *BL_TIMERx);

#endif
