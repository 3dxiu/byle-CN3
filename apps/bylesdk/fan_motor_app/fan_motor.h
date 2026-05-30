#ifndef __FAN_MOTOR_H__
#define __FAN_MOTOR_H__


 typedef struct _FAN_INFO_
 {

  u8  fan_motor_on_off;
  u8   fan_motor_speed;
  u8   fan_motor_grade;
  u8   fan_motor_mode;
  u8   fan_swing_on_off;
  u8   fan_roration;
 u8  data_check;
 } FAN_INFO;


typedef enum _FAN_MODE_
{
	FAN_nor,	 
	FAN_natural_wind,	   
	FAN_breeze,
	FAN_strong_wind,
	
} FAN_MODE;
#ifdef FAN_SPEED_PORT1

#ifdef FAN_SPEED_PORT_LOW_EN

#define FAN_SPEED_PORT1_ON()  { gpio_set_die(FAN_SPEED_PORT1,0);gpio_direction_output(FAN_SPEED_PORT1,0);}
#define FAN_SPEED_PORT1_OFF() { gpio_set_die(FAN_SPEED_PORT1,0);gpio_direction_output(FAN_SPEED_PORT1,1);}

#define FAN_SPEED_PORT2_ON()  { gpio_set_die(FAN_SPEED_PORT2,0);gpio_direction_output(FAN_SPEED_PORT2,0); }
#define FAN_SPEED_PORT2_OFF() { gpio_set_die(FAN_SPEED_PORT2,0);gpio_direction_output(FAN_SPEED_PORT2,1); }

#define FAN_SPEED_PORT3_ON()  { gpio_set_die(FAN_SPEED_PORT3,0);gpio_direction_output(FAN_SPEED_PORT3,0); }
#define FAN_SPEED_PORT3_OFF() { gpio_set_die(FAN_SPEED_PORT3,0);gpio_direction_output(FAN_SPEED_PORT3,1); }
#else
#define FAN_SPEED_PORT1_ON()  { gpio_set_die(FAN_SPEED_PORT1,0);gpio_direction_output(FAN_SPEED_PORT1,1); }
#define FAN_SPEED_PORT1_OFF() { gpio_set_die(FAN_SPEED_PORT1,0);gpio_direction_output(FAN_SPEED_PORT1,0); }

#define FAN_SPEED_PORT2_ON()  { gpio_set_die(FAN_SPEED_PORT2,0);gpio_direction_output(FAN_SPEED_PORT2,1); }
#define FAN_SPEED_PORT2_OFF() { gpio_set_die(FAN_SPEED_PORT2,0);gpio_direction_output(FAN_SPEED_PORT2,0); }

#define FAN_SPEED_PORT3_ON()  { gpio_set_die(FAN_SPEED_PORT3,0);gpio_direction_output(FAN_SPEED_PORT3,1); }
#define FAN_SPEED_PORT3_OFF() { gpio_set_die(FAN_SPEED_PORT3,0);gpio_direction_output(FAN_SPEED_PORT1,0); }

#endif

#endif
#ifdef FAN_SWING_PORT
#define FAN_SWING_PORT_ON()  { gpio_set_die(FAN_SWING_PORT,0);gpio_direction_output(FAN_SWING_PORT,1); }
#define FAN_SWING_PORT_OFF() { gpio_set_die(FAN_SWING_PORT,0);gpio_direction_output(FAN_SWING_PORT,0);}
#endif
#ifndef FAN_MOTOR_PWM_FRE
#define  FAN_MOTOR_PWM_FRE    5000 //
#endif

#ifndef FAN_MOTOR_PWM_USER_SW_PWM
#ifndef FAN_MOTOR_PWM_TIMER
#define  FAN_MOTOR_PWM_TIMER   BL_TIMER4
#define  FAN_MOTOR_PWM_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_0  
#endif
#endif
extern u16 fan_motor_off_timer_cnt;

void  fan_motor_int(void);
void  fan_motor_off_timeout(void);
void  fan_motor_on_timeout(void);
void FanMotorMsgProccess(int Msg);
void fan_motor_io_off(void);

#endif
u16	user_fan_motor_data_handle(u16 command, u8 *CmdData,u8 len);
u16  user_fan_motor_uart_handle(u8 command, u8 *CmdData,u8 len);
int kws_auto_match_fan_action(int index,unsigned int key_word_hash_code);

