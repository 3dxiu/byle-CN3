#ifndef THERMAL_SENSOR_H
#define THERMAL_SENSOR_H

#if EN_HEATUP_MASSAGE_FUNCTION

extern u16 g_thermal_sensor_adc_val;


#define  USE_REMAP_CHANNEL_0     1   ///使用output channel 0
#define  USE_REMAP_CHANNEL_1     2   ///使用output channel 1
#define  USE_REMAP_CHANNEL_2     3   ///使用output channel 2


#ifdef STEP_UP_KEY_IO
#define STEP_UP_KEY_ON()    {gpio_set_die(STEP_UP_KEY_IO,0);gpio_direction_output(STEP_UP_KEY_IO,0);}
#define STEP_UP_KEY_OFF()   {gpio_set_die(STEP_UP_KEY_IO,0);gpio_direction_output(STEP_UP_KEY_IO,1);}
#endif


#define MASSOR_R_ON()    {gpio_set_die(MASSOR_R_IO,0);GPIO_OUT(MASSOR_R_IO); gpio_direction_output(MASSOR_R_IO,1);}
#define MASSOR_R_OFF()   {gpio_set_die(MASSOR_R_IO,0);GPIO_OUT(MASSOR_R_IO); gpio_direction_output(MASSOR_R_IO,0);}

#define MASSOR_G_ON()    {gpio_set_die(MASSOR_G_IO,0);gpio_direction_output(MASSOR_G_IO,1);}
#define MASSOR_G_OFF()   {gpio_set_die(MASSOR_G_IO,0);gpio_direction_output(MASSOR_G_IO,0);}

#define MASSOR_B_ON()    {gpio_set_die(MASSOR_B_IO,0);gpio_direction_output(MASSOR_B_IO,1);}
#define MASSOR_B_OFF()   {gpio_set_die(MASSOR_B_IO,0);gpio_direction_output(MASSOR_B_IO,0);}

#define SENSOR_R_ON()    {gpio_set_die(SENSOR_R_IO,0);gpio_direction_output(SENSOR_R_IO,1);}
#define SENSOR_R_OFF()   {gpio_set_die(SENSOR_R_IO,0);gpio_direction_output(SENSOR_R_IO,0);}

#define SENSOR_G_ON()    {gpio_set_die(SENSOR_G_IO,0);gpio_direction_output(SENSOR_G_IO,1);}
#define SENSOR_G_OFF()   {gpio_set_die(SENSOR_G_IO,0);gpio_direction_output(SENSOR_G_IO,0);}

#define SENSOR_B_ON()    {gpio_set_die(SENSOR_B_IO,0);gpio_direction_output(SENSOR_B_IO,1);}
#define SENSOR_B_OFF()   {gpio_set_die(SENSOR_B_IO,0);gpio_direction_output(SENSOR_B_IO,0);}





#define HEATER_ON()  	 {gpio_set_die(HEATER_IO,0);gpio_direction_output(HEATER_IO,1);}
#define HEATER_OFF() 	 {gpio_set_die(HEATER_IO,0);gpio_direction_output(HEATER_IO,0);heat_pwm_set(0);}



#define MOTOR_OPEN()  	user_pwm_init(MOTOR_IO,MOTOR_PWM_TIMER,MOTOR_PWM_REMAP_CHANNEL,MOTOR_PWM_FREQUENCY)//  {pwm_init(MOTOR_IO,MOTOR_PWM_TIMER,MOTOR_PWM_REMAP_CHANNEL,MOTOR_PWM_FREQUENCY);}//

#define MOTOR_CLOSE()	 {gpio_set_die(MOTOR_IO,0);gpio_set_direction(MOTOR_IO,0);\
						 gpio_set_pull_up(MOTOR_IO,0);gpio_set_pull_down(MOTOR_IO,0);gpio_write(MOTOR_IO,0);}


#define MOTOR_PWM(pwm) 	user_set_pwm_duty(MOTOR_PWM_TIMER,pwm);// set_pwm_duty(MOTOR_PWM_TIMER,pwm)//

typedef enum
{
	MASSOR_OFF,
	MASSOR_M1,
	MASSOR_M2,
	MASSOR_M3,
	MASSOR_M4,
	MASSOR_M5,
} massor_mode_e;

typedef struct 
{
	unsigned char temperature;
	unsigned char battery;
} cur_state_t;
void heat_pwm_set(u8 set_pwm);

void user_rsp_cur_dev(void);
void user_ble_massor_setmode(massor_mode_e mode);
void user_timing_set(u16 minu);
void user_heater_onoff(bool on, bool flag);
void user_massor_mode_set(massor_mode_e mode);
void user_temperature_set(u8 tempera);
void user_thermal_sensor_timer_init(void);
void user_massor_onoff(bool flag );
void user_dst_temp_set(u8 temp);
void thermal_sensor_key_init(void);
bool user_is_heater_key(void);
bool user_is_massor_key(void);
void user_key_massor_setmode(void);
void user_key_temperature_set(void);
void user_key_massor_onoff(void);
void user_key_heater_onoff(void);
void user_set_ble_connect(void);
massor_mode_e user_get_cur_mode(void);
void user_updata_status(void);
void user_stop_updata(void);
u16 thermalCmdProcess(u16  Cmd,u8* CmdData,u8 datalen);
void thermalMsgProcess(int Msg);
void charge_power_on_check(void);
void user_thermal_sensor_uninit(void);
void Thermal_IO_off(void);
u8 get_heat_grade(void);

#endif

#endif
