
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


#if  EN_HEATUP_MASSAGE_FUNCTION

extern APP_VAR app_var;

#define PU_RESISTOR  (10000)

#define FILTER_NUM  (50)


#if 1
#define M1_DUTY  (130)
#define M2_DUTY  (180)
#define M3_DUTY  (200)
#define M4_DUTY  (229)
#define M5_DUTY  (255)
#else
#define M1_DUTY  (100)
#define M2_DUTY  (130)
#define M3_DUTY  (180)
#define M4_DUTY  (200)
#define M5_DUTY  (255)
#endif

#define MODE1_ON_TIME  (100)
#define MODE1_OFF_TIME  (400)


#define ON_STA (0)
#define OFF_STA (!ON_STA)



#define HEAT_EN BIT(0)

#define MOROT_EN BIT(1)

#define TIME_TIMING_EN BIT(2)

u8 slave_dev = HEAT_EN | TIME_TIMING_EN|MOROT_EN;


u16 g_thermal_sensor_adc_val;
static u8 cmd_rsp_buffer[30];
cur_state_t state;

u16 g_overcurrent_protect_flag=0;



static u8 current_temperature = 0xff;
static bool test_flag = 0;

static int thermistor_adscan_timer_id =0;
static int overcurrent_adscan_timer_id =0;

static int heater_scan_timer_id = 0;
static int start_timer_id = 0;
static int btbox_timer_id =0;
static int massor_scan_timer_id = 0;
static int timing_status_timer_id =0;
static massor_mode_e massor_mode = MASSOR_OFF;
static u16 heater_off_dly = 0; //10ms
static bool massor_on_off_flag = 0;
static bool heater_run_flag = FALSE;
static s8 sync_state_timer_id = -1;
static bool heater_on_flag = 0;
static u8 dst_temperature = 0;
static bool reach_full_flag = FALSE;

static int timing_timer_id  = 0;

static bool massor_sensor_start_flag = 0;
static u32 filter_tbl[FILTER_NUM];

static int tmper_sync_timer_id =0;
static int tmper_sync_default_timer_id = 0;

static int massor_mode_sync_timer_id = 0;

static int status_sync_timer_id = 0;
static u16 timing_second = 0;


#ifdef USE_10K_NTC_THERMISTOR
const u32 temperature_tbl[][2]=
{
	{0,28223},
	{1,26978},
	{2,25795},
	{3,24673},
	{4,23607},
	{5,22594},
	{6,21632},
	{7,20717},
	{8,19847},
	{9,19019},

	{10,18231},
	{11,17481},
	{12,16767},
	{13,16086},
	{14,15438},
	{15,14820},
	{16,14231},
	{17,13669},
	{18,13133},
	{19,12621},

	{20,12133},
	{21,11666},
	{22,11221},
	{23,10795},
	{24,10388},
	{25,10000},
	{26,9628},
	{27,9272},
	{28,8932},
	{29,8606},

	{30,40905},
	{30,8294},
	{31,7996},
	{32,7710},
	{33,7436},
	{34,7173},
	{35,6921},
	{36,6680},
	{37,6449},
	{38,6227},
	{39,6014},

	{40,5809},
	{41,5613},
	{42,5425},
	{43,5244},
	{44,5070},
	{45,4903},
	{46,4742},
	{47,4588},
	{48,4440},
	{49,4297},

	{50,4160},
	{51,4028},
	{52,3900},
	{53,3778},
	{54,3660},
	{55,3547},
	{56,3437},
	{57,3332},
	{58,3231},
	{59,3133},

	{60,3039},
	{61,2948},
	{62,2860},
	{63,2776},
	{64,2694},
	{65,2615},
	{66,2539},
	{67,2466},
	{68,2395},
	{69,2327},

	{70,2612},
	{71,2197},
	{72,2135},
	{73,2076},
	{74,2018},
	{75,1962},
	{76,1909},
	{77,1857},
	{78,1806},
	{79,1758},

	{80,1710},
	{81,1665},
	{82,1621},
	{83,1578},
	{84,1536},
	{85,1496},
	{86,1458},
	{87,1420},
	{88,1384},
	{89,1348},

};
#elif defined(USE_50K_NTC_THERMISTOR)
const u32 temperature_tbl[][2]=
{
	{0,164159},
	{1,150782},
	{2,143258},
	{3,136161},
	{4,129468},
	{5,123156},
	{6,117203},
	{7,111589},
	{8,106293},
	{9,101296},
	{10,96581},
	{11,92131},
	{12,87929},
	{13,83960},
	{14,80210},
	{15,76665},
	{16,73312},
	{17,70139},
	{18,67135},
	{19,64289},
	{20,61590},
	{21,59029},
	{22,56598},
	{23,54288},
	{24,52019},
	{25,50000},
	{26,48008},
	{27,46108},
	{28,44295},
	{29,42562},
	{30,40905},
	{31,39319},
	{32,37799},
	{33,36341},
	{34,34940},
	{35,33594},
	{36,32298},
	{37,31050},
	{38,29847},
	{39,28686},
	{40,27564},
	{41,26479},
	{42,25430},
	{43,24413},
	{44,23428},
	{45,22472},
	{46,21545},
	{47,20645},
	{48,19770},
	{49,18921},
	{50,17940},
	{51,17425},
	{52,16782},
	{53,16167},
	{54,15576},
	{55,15010},
	{56,14467},
	{57,13947},
	{58,13447},
	{59,12967},
	{60,12507},
	{61,12065},
	{62,11640},
	{63,11233},
	{64,10841},
	{65,10465},
	{66,10103},
	{67,9755},
	{68,9421},
	{69,9100},
	{70,8791},
	{71,8494},
	{72,8208},
	{73,7933},
	{74,7668},
	{75,7413},
	{76,7168},
	{77,6932},
	{78,6705},
	{79,6486},
	{80,6275},
	{81,6072},
	{83,5688},
	{84,5506},
	{85,5331},
	{86,5162},
	{87,5000},
	{88,4843},
	{89,4691},

};
#endif

void PWM_output_remap(u32 hw_port,BL_TIMER_TypeDef *BL_TIMERx,u8 outputchannl )
{
	u8 con3bitcnt=14;
   //     printf("---led  remapping io  \n");

    switch((u32)BL_TIMERx)
    {
    case (u32)BL_TIMER0://only  CHANNEL_0  CHANNEL_1
         con3bitcnt=2;
        break;
    case (u32)BL_TIMER1: //only  CHANNEL_0  CHANNEL_2
         con3bitcnt=3;
        break;
    case (u32)BL_TIMER2:  //only  CHANNEL_1  CHANNEL_2
         con3bitcnt=14;
        break;
    case (u32)BL_TIMER3:
         con3bitcnt=15;
        break;
    case (u32)BL_TIMER4:
         con3bitcnt=12;
        break;
    case (u32)BL_TIMER5:
         con3bitcnt=13;
        break;
    }

   if(outputchannl == USE_REMAP_CHANNEL_2)
   	{
   //     printf("---USE_OUTPUT_CHANNEL_2  \n");
    BL_IOMAP->CON3 &= ~(0b1111 << 24);
    BL_IOMAP->CON3 |= (con3bitcnt << 24);
	gpio_write(hw_port,1);
    gpio_set_die(hw_port,0);
    gpio_set_direction(hw_port,0);
    gpio_set_pull_up(hw_port,1);
    gpio_set_pull_down(hw_port,1);

   	}
   else    if(outputchannl == USE_REMAP_CHANNEL_1)
   	{
//        printf("---USE_OUTPUT_CHANNEL_1  \n");
    BL_IOMAP->CON3 &= ~(0b1111 << 20);
    BL_IOMAP->CON3 |= (con3bitcnt << 20);
    gpio_write(hw_port,0);
    gpio_set_die(hw_port,1);
    gpio_set_direction(hw_port,0);
    gpio_set_pull_up(hw_port,1);
    gpio_set_pull_down(hw_port,1);

   	}
   else    if(outputchannl == USE_REMAP_CHANNEL_0)
   	{
  //      printf("---USE_OUTPUT_CHANNEL_0  \n");

    BL_IOMAP->CON1 &= ~(0b1111 << 8);
    BL_IOMAP->CON1|= (con3bitcnt << 8);
    gpio_write(hw_port,0);
    gpio_set_die(hw_port,0);
    gpio_set_direction(hw_port,0);
    gpio_set_pull_up(hw_port,1);
    gpio_set_pull_down(hw_port,1);

   	}



}




#ifdef CHARGE_DET_IO

void   charge_det_port_in(void)
{
	gpio_direction_input(CHARGE_DET_IO);
	gpio_set_pull_down(CHARGE_DET_IO, 1);
	gpio_set_pull_up(CHARGE_DET_IO, 0);
	gpio_set_die(CHARGE_DET_IO, 1);
}

#endif

#ifdef STEP_UP_KEY_IO

u8 step_out_flag=0;
void step_up_on(void)
{
STEP_UP_KEY_ON() ;
os_time_dly(10);
STEP_UP_KEY_OFF() ;
step_out_flag=1;

}


void step_up_off(void)
{
STEP_UP_KEY_ON() ;
os_time_dly(10);
STEP_UP_KEY_OFF() ;
os_time_dly(10);
STEP_UP_KEY_ON() ;
os_time_dly(10);
STEP_UP_KEY_OFF() ;
step_out_flag=0;

}

#endif

void massor_on(u8 pwm)
{

	MOTOR_OPEN();
	MOTOR_PWM(pwm);
}

void massor_off(void)
{

	MOTOR_CLOSE();
}


void massor_rgb_set(bool r, bool g, bool b)
{
	MASSOR_R_OFF();
	MASSOR_G_OFF();
	MASSOR_B_OFF();
	if (r)
	{
		MASSOR_R_ON();
	}
	if (g)
	{
		MASSOR_G_ON();
	}
	if (b)
	{
		MASSOR_B_ON();
	}
}

void sensor_rgb_set(bool r, bool g, bool b)
{
	SENSOR_R_OFF();
	SENSOR_G_OFF();
	SENSOR_B_OFF();
	if (r)
	{
		SENSOR_R_ON();
	}
	if (g)
	{
		SENSOR_G_ON();
	}
	if (b)
	{
		SENSOR_B_ON();
	}
}

void heater_dly_set(void)
{
	heater_off_dly = 500;//10ms*500
}

static void temp_sync(void)
{

	cmd_rsp_buffer[0] = dst_temperature;
	
	ResponseCommand(HEATER_CMD_TEMPERATURE, cmd_rsp_buffer, 1);
	tmper_sync_timer_id = 0;
}

static void temp_sync_default(void)
{

	cmd_rsp_buffer[0] = 45;

	ResponseCommand(HEATER_CMD_TEMPERATURE, cmd_rsp_buffer, 1);
	tmper_sync_default_timer_id = -1;
}

static void massor_mode_sync(void)
{

	cmd_rsp_buffer[0] = massor_mode;
	ResponseCommand(MASSOR_CMD_MODE, cmd_rsp_buffer, 1);
	massor_mode_sync_timer_id = -1;
}

massor_mode_e user_get_cur_mode(void)
{
	return massor_mode;
}

void user_massor_onoff(bool flag )
{
	printf("user_massor_onoff :%d\n",flag);


	if (massor_on_off_flag == 0 && flag){
		massor_mode = MASSOR_M1;

		massor_rgb_set(0,1,0);
	}

	massor_on_off_flag  = flag;

	if (massor_mode_sync_timer_id == -1)
	{
	//	massor_mode_sync_timer_id = set_app_timer( TIMER_TYPE_SINGLE_SHOT, 20, massor_mode_sync );
	}
	if (massor_on_off_flag == 0){
		massor_mode = MASSOR_OFF;
		massor_rgb_set(0,0,0);
	}
}


void timing_timeout(void)
{
	static u8 rsp_data;
	static u8 predata;
	if (timing_second){
		timing_second--;

		if (timing_second > 0 && timing_second <= 59){
			rsp_data = 1;
		}else if (timing_second > 59){
			rsp_data = timing_second/60 + 1;
		}else{
			rsp_data = 0;
		}
		if (predata != rsp_data){
			predata = rsp_data;
			cmd_rsp_buffer[0] = rsp_data;
			ResponseCommand(SYSTEM_CMD_ONOFF, cmd_rsp_buffer, 1);
		}


	}else{
		kill_app_timer(&timing_timer_id);
		sensor_rgb_set(0, 0, 0);
		massor_rgb_set(0, 0, 0);
		heater_on_flag = 0;
		massor_on_off_flag = 0;
		dst_temperature = 0;
		massor_mode = MASSOR_OFF;
		user_updata_status();
	}
}

void user_timing_set(u16 minu)
{
	timing_second = minu*60;
	if (minu == 0){
		if (timing_timer_id != -1){
			sys_hi_timer_del(&timing_timer_id);
		}
	}else{

		if (timing_timer_id == -1){
			
			timing_timer_id = sys_hi_timer_add(NULL, timing_timeout, 500);//set_app_timer(TIMER_TYPE_NORMAL, 500, timing_timeout);
		}
	}
}

void heater_led_display(u8 temp,bool on)
{

#ifdef THERMAL_SENSOR_BAT
		  if(vbat_is_power_off())
			  return;
#endif
	if (btbox_timer_id !=0)
		return;
	if (!on){
		sensor_rgb_set(0,0,0);
		return;
	}

	
#ifdef Temperature_5_GRID
	if (temp <=45){
		sensor_rgb_set(0,1,0);
	}else if (temp <= 50){
		sensor_rgb_set(0,1,1);
       }else if (temp <=55){
		sensor_rgb_set(1,0,1);
	}else if (temp <=60){
		 sensor_rgb_set(1,1,0);
	}else  {
		sensor_rgb_set(1,0,0);
	}

#else
if (temp < 50){
	sensor_rgb_set(0,1,0);
}else if (temp < 60){
	sensor_rgb_set(0,0,1);
}else  {
	sensor_rgb_set(1,0,0);
}

#endif
}


void massor_scan_2ms(void)
{
	
	static massor_mode_e massormode_backup = MASSOR_OFF;
	static u32 massor_count  = 0;
	massor_count++;
	
	if (massor_count % 1000 == 0){
		//printf("massor scan:%d massor_on_off_flag=%d  massor_sensor_start_flag=%d\n",massor_mode,massor_on_off_flag,massor_sensor_start_flag);
	}

	if (!massor_sensor_start_flag)
		return;
	if (massor_on_off_flag == 0){
		massor_off();
		if (btbox_timer_id !=0)
		return;
		#ifdef THERMAL_SENSOR_BAT
		  if(vbat_is_power_off())
			  return;
                   #endif
		massor_rgb_set(0, 0, 0);
		return;
	}

	if(massormode_backup!=massor_mode)
	{
		massormode_backup=massor_mode;
		massor_count=0;
	}
	
	switch (massor_mode)
	{
		case MASSOR_M1:
			if (massor_count == 1
				||massor_count == MODE1_ON_TIME+MODE1_OFF_TIME
				||massor_count == MODE1_ON_TIME*2+2*MODE1_OFF_TIME
				||(massor_count == MODE1_ON_TIME*3+3*MODE1_OFF_TIME)
				||(massor_count == MODE1_ON_TIME*4+4*MODE1_OFF_TIME)
				||(massor_count == MODE1_ON_TIME*5+5*MODE1_OFF_TIME)
			)
			{
				massor_on(M1_DUTY);
			}
			else if (massor_count == MODE1_ON_TIME
					||(massor_count == MODE1_ON_TIME*2+MODE1_OFF_TIME)
				||(massor_count == MODE1_ON_TIME*3+2*MODE1_OFF_TIME)
				||(massor_count == MODE1_ON_TIME*4+3*MODE1_OFF_TIME)
				||(massor_count == MODE1_ON_TIME*5+4*MODE1_OFF_TIME)
				||(massor_count == MODE1_ON_TIME*13+5*MODE1_OFF_TIME)
			){
                massor_off();
			}
			else if (massor_count >= MODE1_ON_TIME*13+6*MODE1_OFF_TIME)
			{
				massor_count = 0;
			}

			break;
		case MASSOR_M2:
			if (massor_count == 1)
			{
				massor_on(M2_DUTY);
			}
			else if (massor_count == 1000)
			{
				massor_off();
			}
			else if (massor_count >= 1500)
			{
				massor_count = 0;
			}
			break;
		case MASSOR_M3:
			if (massor_count == 1
				|| massor_count == 100
				|| massor_count == 200
				|| massor_count == 300
				|| massor_count == 350+400
			)
			{
				massor_on(M3_DUTY);
			}
			else if (massor_count == 50
					|| massor_count == 150
					|| massor_count == 250
					|| massor_count == 350
					|| massor_count == 350+400+400
			)
			{
				massor_off();
			}
			else if (massor_count >= 350+400+400+200)
			{
				massor_count = 0;
			}

			break;
		case MASSOR_M4:
			if (massor_count == 1){
				massor_on(M4_DUTY);
			}else if (massor_count == 500){
				massor_off();
			}else if (massor_count >= 1000){
				massor_count = 0;
			}
			break;
			
		case MASSOR_M5:
#if defined(MASSAGER_MAXMODE_WORK_5S_REST_200MS)
						if (massor_count >= 2600){
									   massor_count = 0;
								   }
						else if(massor_count==2500)
							{
							massor_off();
							}
									else if(massor_count<2500)
										{
									  if (massor_count%300==0&&massor_count!=0){
											massor_off();
										}
										else  if (massor_count == 1||massor_count%100==0){
											massor_on(M5_DUTY);
										}  
										}
						break;
#else
						massor_on(M5_DUTY);
#endif
			break;

		 default:
			massor_off();
			break;

	}
}

void user_heater_onoff(bool on, bool flag)
{
	if (!massor_sensor_start_flag)
		return;
	printf("heater onoff:%d\n",on);
	heater_on_flag = on;
	if (on)
	{
		heater_dly_set();
		dst_temperature = 65;
	}else{
		dst_temperature = 0;
	}

}

void user_temperature_set(u8 tempera)
{
	if (!massor_sensor_start_flag)
		return;

	printf("user_temperature_set :%d\n",tempera);
	if (tempera >= 35 && tempera <= 80){
		dst_temperature = tempera;
		heater_dly_set();
	}
}
//extern u8 g_cur_battery;


void user_rsp_cur_status(void)
{
	u8 g_cur_battery=10;
	u8  cmd_rsp_buffer[30];
#ifdef THERMAL_SENSOR_BAT
	g_cur_battery =get_cur_battery_level()*5/9;

#else 
     g_cur_battery =user_get_bat_grade();

#endif
	if (g_cur_battery == 0)
		return;

	
	state.temperature = current_temperature;

	if(current_temperature>100||current_temperature==0)
		state.temperature = dst_temperature;
	
	state.battery = g_cur_battery;
	memcpy(cmd_rsp_buffer, &state, sizeof(cur_state_t));
	ResponseCommand(SYS_STATUS, cmd_rsp_buffer, sizeof(cur_state_t));

}
void user_rsp_cur_dev(void)
{
	u8  cmd_rsp_buffer[30];
	cmd_rsp_buffer[0] = slave_dev;

	ResponseCommand(GET_STATUS, cmd_rsp_buffer, 1);

}

/******************************************************************************/
/*!
 * \par  Description:
 *  					???: ????????? + ????????С?
 * \param[in]    none
 * \param[out]   none
 * \return       none
 * \ingroup      vad
 * \note
 *******************************************************************************/
u32 adc_data_filter(u32 data)
{
	u32 ret = 0;
	u32 sum = 0;
	u32 temp = 0;
	u32 data_tmp[FILTER_NUM];
	//printf("e1:%d ",data);


	memcpy(filter_tbl,&filter_tbl[1],(FILTER_NUM -1)*sizeof(u32));

	filter_tbl[FILTER_NUM -1] = data;

	memcpy(data_tmp,filter_tbl,FILTER_NUM*sizeof(u32));

	//????
    for (u8 j = 0; j < FILTER_NUM - 1; j++)
    {
    	for (u8 i = 0; i < FILTER_NUM - 1 - j; i++)
        {
        	 if (data_tmp[i] > data_tmp[i + 1])
        	 {
        		temp = data_tmp[i+1];
        		data_tmp[i+1] = data_tmp[i];
        		data_tmp[i] = temp;
        	 }
         }
	 }
	// ????????С?
	for (u8 i = 1 ; i < FILTER_NUM - 2 ; i++)
	{
		sum += data_tmp[i];
	}


	ret = sum / (FILTER_NUM -2);
///	printf("e2:%d ",ret);
	return ret;
}


void cur_temperature_check(void)
{
	static u8 filter_cnt = 0;

	static u16 cnt;
	cnt++;
	static u8 single_temperature = 0;


	u32 resistor = (PU_RESISTOR * g_thermal_sensor_adc_val) / (1024 - g_thermal_sensor_adc_val);

	resistor = adc_data_filter(resistor);
	static u8 filter_count = 0;
	if (filter_count < 50){
		filter_count++;
		return;
	}
	u8 index = 0;
	bool flag = TRUE;

	while (temperature_tbl[index][1] > resistor){
		index++;
		if (index >= 90){
			flag = FALSE;
			break;
		}
	}

	if (flag){

		single_temperature = temperature_tbl[index][0];
		if (single_temperature != current_temperature){
			if (filter_cnt < 50){
				filter_cnt++;
			}else{
				filter_cnt = 0;
				current_temperature = single_temperature;
				#ifdef TEMP_DET_DOWM
				if(current_temperature>TEMP_DET_DOWM)
				current_temperature-=TEMP_DET_DOWM ;
				#endif
				printf("current_temperature:%d\n",current_temperature);
			}
		}else{
			filter_cnt = 0;
		}
	}

}



extern u8 get_bt_connect_status(void);

void bt_box_status_play(void)
{
	static u16 count;
	count++;
	{
		if (count & 0x01){
			sensor_rgb_set(1, 1, 1);
			massor_rgb_set(1, 1, 1);
		}else{
			sensor_rgb_set(0, 0, 0);
			massor_rgb_set(0, 0, 0);
		}
	}
}



void heater_proc(void)
{
	static u16 cnt;
	cnt++;
	static bool run_flag = 0;
	static bool presta = 0;

#if 1
	if(BT_STATUS_PLAYING_MUSIC == get_bt_connect_status())
	{
		test_flag = 1;
	}
	else
	{
		test_flag = 0;
	}

	if (presta != test_flag){
		presta = test_flag;
		if (test_flag){
			if (btbox_timer_id ==0){
				btbox_timer_id = sys_hi_timer_add(NULL, bt_box_status_play, 200);//set_app_timer(TIMER_TYPE_NORMAL , 200, bt_box_status_play );
			}
		}
	}
#endif


	if (!massor_sensor_start_flag){
		return;
	}


	if (heater_on_flag)
	{

		if(current_temperature>100||current_temperature==0)
			{

			    if(dst_temperature<49)
			    	{
                               heat_pwm_set(50);
			    	}
                 	else  if(dst_temperature<55)
			    	{
                               heat_pwm_set(70);
			    	}
                           else
                               heat_pwm_set(100);
			}

	
	    else	if (dst_temperature > current_temperature)
		{
			HEATER_ON();
			heater_run_flag = 1;
		}
		else
		{
			if (!heater_off_dly)
			{
				reach_full_flag = TRUE;
				heater_run_flag = 0;

				HEATER_OFF();
				//heater_on_flag = 0;
			}
			else
			{
				if (heater_off_dly){
					heater_off_dly--;
				}
			}
		}
	}
	else
	{
		heater_run_flag = 0;
		HEATER_OFF();
	}


	if (heater_run_flag != run_flag)
	{
		run_flag = heater_run_flag;
		if (run_flag){
			printf("heater on\n");
		}else{
			printf("heater off\n");
		}
	}


	heater_led_display(dst_temperature, heater_on_flag);
	cur_temperature_check();

}


void user_massor_led_mode_set(massor_mode_e mode)
{
	if (!massor_sensor_start_flag)
		return;

	massor_mode = mode;
	printf("user_massor_set:%d \n",mode);
	if (btbox_timer_id !=0)
		return;
	switch (mode)
	{
		case MASSOR_M1:
			massor_rgb_set(0,1,0);
			break;
		case MASSOR_M2:
			massor_rgb_set(0,0,1);
			break;
		case MASSOR_M3:
			massor_rgb_set(1,0,1);
			break;
		case MASSOR_M4:
			massor_rgb_set(0,1,1);
			break;
		case MASSOR_M5:
			massor_rgb_set(1,0,0);
			break;
		 default:
			massor_rgb_set(0,0,0);
			break;
	}
}


/*
由内而外
开机	红蓝绿交替

*/


void start_led_scan(void)
{
	static u8 count = 0;
	static u8 second = 0;
	count++;
	if (count % 5 == 0)
		second ++;


	if (second == 0){
		sensor_rgb_set(1, 0, 0);
		massor_rgb_set(1, 0, 0);
	}else if (second == 1){

		sensor_rgb_set(0, 0, 1);
		massor_rgb_set(0, 0, 1);

	}else if (second == 2){

		sensor_rgb_set(0, 1, 0);
		massor_rgb_set(0, 1, 0);

	}
	else if (second == 3){

	    massor_sensor_start_flag = TRUE;
		
		printf("massor_sensor_start_flag:%d heater_on_flag%d\n",massor_sensor_start_flag,heater_on_flag);
		//kill_app_timer(&start_timer_id);
		sensor_rgb_set(0, 0, 0);
		massor_rgb_set(0, 0, 0);
	}

}


extern bool IsBleConnected(void);

extern bool g_ble_connect_flag;
static u8 sync_count = 0;
static void status_sync(void)
{
	static u8 ble_cnnt_flag = 0;
	static u8 ble_cnnt_sta = 0;


	sync_count++;
	if (sync_count == 21)
	{
		cmd_rsp_buffer[0] = massor_mode;
		ResponseCommand(MASSOR_CMD_MODE, cmd_rsp_buffer, 1);
		sync_count = 0;
		sys_hi_timer_del(status_sync_timer_id);
	}
	else if (sync_count == 19)
	{
	//	if (heater_on_flag)
		{
			cmd_rsp_buffer[0] = dst_temperature;
                 
			ResponseCommand(HEATER_CMD_TEMPERATURE, cmd_rsp_buffer, 1);
		}
	}
	else if (sync_count == 15)
	{
		cmd_rsp_buffer[0] = 1;

		if (heater_on_flag == true)
		{
			ResponseCommand(HEATER_CMD_ON, cmd_rsp_buffer, 1);
		}
		else
		{
			ResponseCommand(HEATER_CMD_OFF, cmd_rsp_buffer, 1);
		}
	}
	else if (sync_count == 13)
	{
		cmd_rsp_buffer[0] = 1;

		if (massor_on_off_flag == true)
		{
			ResponseCommand(MASSOR_CMD_ON, cmd_rsp_buffer, 1);
		}
		else
		{
			ResponseCommand(MASSOR_CMD_OFF, cmd_rsp_buffer, 1);
		}

	}
	else if (sync_count == 17)
	{

		if (timing_second > 0 && timing_second <= 59){
			cmd_rsp_buffer[0] = 1;
		}else if (timing_second > 59){
			cmd_rsp_buffer[0] = (timing_second)/60 + 1;
		}else{
			cmd_rsp_buffer[0] = 0;
		}
		ResponseCommand(SYSTEM_CMD_ONOFF, cmd_rsp_buffer, 1);
	}
}
#if 0
static void timing_status_check(void)
{
	static u8 time = 0;
	if (timing_timer_id != -1)
	{
		if (get_app_timer_remind_time(timing_timer_id)/(500*60) != time)
		{
			time = get_app_timer_remind_time(timing_timer_id)/(500*60);
			cmd_rsp_buffer[0] = time;
			ResponseCommand(SYSTEM_CMD_ONOFF, cmd_rsp_buffer, 1);
		}
	}

}
#endif


void thermalMsgProcess(int Msg)
{
	printf("Msg44444444444444:%d\n",Msg);

	switch(Msg)
	{
                 case MSG_TEMPERATURE_MASSOR_SET:

        		  if (massor_on_off_flag==0)
        		{
        		user_key_massor_onoff();
        		}
        		else if(massor_mode ==MASSOR_M5&&massor_on_off_flag)
        			{
        			   user_key_massor_onoff();
        			}
        		else
        		user_key_massor_setmode();

		if(heater_on_flag==0)
			{
			user_key_heater_onoff();
			}
		else	   if (dst_temperature == 49&&heater_on_flag)	
			{
			user_key_heater_onoff();
					
			}
		else
		     user_key_temperature_set();

		break;

	
		case MSG_MASSOR_MODE:
			
                       #ifdef THERMAL_SENSOR_BAT
                          if (massor_on_off_flag==0)
                          	{
			        user_key_massor_onoff();
				 
				 break;
                          	}
			else if(massor_mode ==MASSOR_M5&&massor_on_off_flag)
				{
			       user_key_massor_onoff();
				   break;
				}
                       #endif

			user_key_massor_setmode();
			break;
		case MSG_TEMPERATURE_SET:

                #ifdef THERMAL_SENSOR_BAT

			if(heater_on_flag==0)
				{
				user_key_heater_onoff();
				
				break;
				}
			else 	   if (dst_temperature <= 49&&heater_on_flag)	
				{
				user_key_heater_onoff();
				break;
					  	
				}
                 #endif

			
			user_key_temperature_set();
			break;
             case  MSG_HEATER_OFF:
		heater_on_flag=1;
		 user_key_heater_onoff();
		break;
					
		case MSG_HEATER_ONOFF:
			if(g_overcurrent_protect_flag)
			{
				break;
			}
	
			user_key_heater_onoff();
			break;

		case MSG_MASSOR_ONOFF:
			user_key_massor_onoff();
			break;
	}
}

u16  thermalCmdProcess(u16  Cmd,u8* CmdData,u8 datalen)
{
	u8 cmd_rsp_buffer[30];
	u8 dat_startpos =0; //2
	u16 ret = BLE_PARSE_SUCCESS;

	if(g_overcurrent_protect_flag)
	{
		if(Cmd==HEATER_CMD_ON)
		{
			return ret;
		}
	}

	switch (Cmd)
	{
		case HEATER_CMD_ON:
		user_heater_onoff(1, 1);
		cmd_rsp_buffer[0] = 65;
		ResponseCommand(Cmd, cmd_rsp_buffer, 1);
		break;

		case HEATER_CMD_OFF:
		user_heater_onoff(0, 1);
		cmd_rsp_buffer[0] = 0;
		ResponseCommand(Cmd, cmd_rsp_buffer, 1);
		break;

		case MASSOR_CMD_ON:
		user_massor_onoff(1);
		cmd_rsp_buffer[0] = user_get_cur_mode();
		printf("massor mode1:%d\n",cmd_rsp_buffer[0]);
		ResponseCommand(Cmd, cmd_rsp_buffer, 1);
		break;

		case MASSOR_CMD_OFF:
		user_massor_onoff(0);
		cmd_rsp_buffer[0] = 0;
		ResponseCommand(Cmd, cmd_rsp_buffer, 1);
		break;

		case HEATER_CMD_TEMPERATURE:
		if (CmdData[dat_startpos] != 0){
		user_heater_onoff(1,0);
		}else{
		user_heater_onoff(0,0);
		}
		user_temperature_set(CmdData[dat_startpos]);

		cmd_rsp_buffer[0] = CmdData[dat_startpos];
		ResponseCommand(Cmd, cmd_rsp_buffer, 1);
		break;

		case SYS_STATUS:
		user_rsp_cur_status();
		break;

		case GET_STATUS:
		user_rsp_cur_dev();
		break;

		case MASSOR_CMD_MODE:
		if (CmdData[dat_startpos]){
		user_massor_onoff(1);
		}else{
		user_massor_onoff(0);
		}
		user_ble_massor_setmode((massor_mode_e)CmdData[dat_startpos]);

		printf("massor mode2:%d\n",CmdData[dat_startpos]);
		cmd_rsp_buffer[0] = CmdData[dat_startpos];
		ResponseCommand(Cmd, cmd_rsp_buffer, 1);
		break;

		case SYSTEM_CMD_ONOFF:
		cmd_rsp_buffer[0] = CmdData[dat_startpos];
		ResponseCommand(Cmd, cmd_rsp_buffer, 1);
		user_timing_set(CmdData[dat_startpos]);
		break;
	}

	return ret;
}

void thermistor_ad_scan( void )
{
	static u16 scan_cnt;

	g_thermal_sensor_adc_val = adc_get_value(THERMISTOR_AD_CHANNEL);

#if 1
	if(scan_cnt++>500)
	{
		scan_cnt=0;
		printf("-------------------thermistor_ad_value=%d \n",g_thermal_sensor_adc_val);
	}
#endif
}

void init_thermistor_detect(void )
{

	adc_add_sample_ch(THERMISTOR_AD_CHANNEL);

	gpio_set_die(THERMISTOR_AD_IO, 0);
	gpio_set_direction(THERMISTOR_AD_IO, 1);
	gpio_set_pull_down(THERMISTOR_AD_IO, 0);
	gpio_set_pull_up(THERMISTOR_AD_IO, 0);

/*	if(thermistor_adscan_timer_id==-1)
	{
		thermistor_adscan_timer_id = set_app_timer(TIMER_TYPE_NORMAL ,  6,  thermistor_ad_scan);
	}*/
}



void overcurrent_ad_scan( void )
{
#ifdef OVER_CURRENT_PROTECT

	static u16 scan_cnt=0;
	static u16 oc_judge_cnt=0;

	u16 oc_r=50; // mo


	u16 oc_desti_value=OVERCURRENT_DST_MAXVALUE; //ma

	u16 oc_v=0;

	u16  v_ad_value= adc_get_value(OVERCURRENT_DETECT_AD_CHANNEL);
	oc_v =v_ad_value*3300/1024;

	u16 oc_current_value = oc_v*1000/oc_r ;

	if(oc_current_value)
		oc_current_value=oc_current_value+100;

	if((oc_current_value>=oc_desti_value)&&(g_overcurrent_protect_flag==0))
	{
		if(oc_judge_cnt++>100)
		{
			oc_judge_cnt=0;
			printf("-----------overcurrent protect\n");
			g_overcurrent_protect_flag=1;

			if(heater_on_flag)
			{
				user_heater_onoff(0, 1);
				cmd_rsp_buffer[0] = 0;
				ResponseCommand(HEATER_CMD_OFF, cmd_rsp_buffer, 1);
				if (tmper_sync_timer_id ==0)
				{
					tmper_sync_timer_id = sys_hi_timeout_add(NULL, temp_sync, 20);//set_app_timer( TIMER_TYPE_SINGLE_SHOT, 20, temp_sync );
				}

			}
		}
	}
	else
	{
		oc_judge_cnt=0;
		g_overcurrent_protect_flag=0;
	}

	if(scan_cnt++>500)
	{
		scan_cnt=0;
		printf("v_ad_value=%d oc_v=%d mv,oc_r=%d mo,oc_desti_value=%d ma,oc_current_value=%d ma\n",v_ad_value,oc_v,oc_r,oc_desti_value,oc_current_value);
	}
#endif
}

void init_overcurrent_detect(void )
{
#ifdef OVER_CURRENT_PROTECT

	adc_add_sample_ch(OVERCURRENT_DETECT_AD_CHANNEL);

	gpio_set_die(OVERCURRENT_DETECT_IO, 0);
	gpio_set_direction(OVERCURRENT_DETECT_IO, 1);
	gpio_set_pull_down(OVERCURRENT_DETECT_IO, 0);
	gpio_set_pull_up(OVERCURRENT_DETECT_IO, 0);

/*	if(overcurrent_adscan_timer_id==-1)
	{
		overcurrent_adscan_timer_id = set_app_timer(TIMER_TYPE_NORMAL ,  4,  overcurrent_ad_scan);
	}*/
#endif
}
#ifdef HEAT_PWM_USER_SW_PWM
#define PWM_MAX_DUTY  16
#define PWM_MIN_DUTY  1

static    u8 heat_pwm=0;
   void heat_pwm_set(u8 set_pwm)
	{

	  heat_pwm=set_pwm*PWM_MAX_DUTY/100;  
           if(heat_pwm==0&&set_pwm)
           	{
	     heat_pwm=PWM_MIN_DUTY;
           	}
            if(heat_pwm==0)
	      gpio_direction_output(HEATER_IO,0); 
	}

   static void heat_pwm_timer_isr(void)
   {
	   static u8 pwm_cnt=0,pwm_temp=0;
	   if(heat_pwm)
	   	{
	 pwm_cnt++;
		if(pwm_cnt>PWM_MAX_DUTY)
		   pwm_cnt=0;
  
		if(pwm_cnt < heat_pwm)  gpio_direction_output(HEATER_IO,1);  
		else  gpio_direction_output(HEATER_IO,0); 
	   	}

   }
 
#endif

void user_scan_2ms(void)
{
static u16  cnt=0;
static u8 led_flash=1;
static u16 auto_power_off_cnt=0;
static u16  charge_cnt=0;


cnt++;


#ifdef HEAT_PWM_USER_SW_PWM
heat_pwm_timer_isr();
#endif
if(cnt%100==0)
{
  #ifdef	CHARGE_DET_IO
  	 if(gpio_read(CHARGE_DET_IO))
  		{
  		 if(++charge_cnt>5)
  		 	{
  		         charge_cnt=0;
  			 user_thermal_sensor_uninit();
			 
			 cpu_reset();
  			// power_set_soft_poweroff();
  		 	}
  		}
  	 else
  		 charge_cnt=0;
   #endif
}


massor_scan_2ms();
if(cnt%4==0)
overcurrent_ad_scan();
if(cnt%5==0)
heater_proc();
if(cnt%6==0)
thermistor_ad_scan();
if(massor_sensor_start_flag==0)
{
if(cnt%50==0)
{
start_led_scan();
}
}
if(cnt%1000==0)
user_rsp_cur_status();
 if(cnt%500==0)
 {


 
#ifdef THERMAL_SENSOR_BAT
 if(app_var.goto_poweroff_flag==0)
	{

      if(vbat_is_power_off())
	 {


	 
	   if(led_flash==1)
			 {
			 led_flash=0;
		          sensor_rgb_set(0,0,0);
			  massor_rgb_set(0, 0, 0);
                         #ifdef POWER_LED_PORT
			   POWER_LED_OFF() ;
		           #endif

		
			 }
		   else
			 {
			 led_flash=1;
			    sensor_rgb_set(1,0,0);
			  massor_rgb_set(1, 0, 0);
	      #ifdef POWER_LED_PORT
			   POWER_LED_ON() ;
		           #endif
				   
			 }
	 }
 else
 	{
 	
	led_flash=1;
           #ifdef POWER_LED_PORT
                      POWER_LED_ON() ;
           #endif
 	}
 	}
 if(heater_on_flag==0&&massor_on_off_flag==0)
 	{
                if(++ auto_power_off_cnt>=AUTO_POWER_DOWM_TIMER)
                	{
                	auto_power_off_cnt=0;
					printf("power on low power , enter softpoweroff!\n");
					#ifdef POWER_ON_PORT
                                          POWER_OFF();
                                         #endif
					#ifdef POWER_LED_PORT
                                            POWER_LED_OFF()  ; 
                                            #endif					 
					power_set_soft_poweroff();

                	}
 	}
 else
      auto_power_off_cnt=0;
#endif
 
 }

}

void charge_power_on_check(void)
{
	#ifdef	CHARGE_DET_IO
		 charge_det_port_in();
		os_time_dly(1);
		 if(gpio_read(CHARGE_DET_IO))
			{
			
			printf("get_vbat_level()%d \n",get_vbat_level());
			os_time_dly(1);
			if(gpio_read(CHARGE_DET_IO))
				{
						printf("charge power off \n");
				                 MyContrl.low_power_off_flag=0;
					           my_user_save_info(); 
                                                          #ifdef POWER_LED_PORT
                              				POWER_LED_OFF() ;
                                                          #endif
                                                          #ifdef STEP_UP_KEY_IO
                              				step_up_off();
                                                          #endif
								MOTOR_CLOSE();		 
								massor_off();
								sensor_rgb_set(0, 0, 0);
								massor_rgb_set(0, 0, 0);

							  while(gpio_read(CHARGE_DET_IO))
                                               	             {
                                               		   	wdt_clear();
								os_time_dly(10);
                                               		      }
							     power_set_soft_poweroff();
							 
						
				}
			}
	
	           my_user_read_info();

			   
			   printf("low_power_off_flag==%x \n",MyContrl.low_power_off_flag);
			if(MyContrl.low_power_off_flag==0x55)
				{
			os_time_dly(10);
			if(get_vbat_value<LOW_POWER_ON_VAL)
			power_set_soft_poweroff();
			
				}
	
	
		MyContrl.low_power_off_flag=0;
		my_user_save_info();	
#endif



}

void user_thermal_sensor_timer_init(void)
{
	/*if (massor_scan_timer_id == -1){
		massor_scan_timer_id = set_app_timer(TIMER_TYPE_NORMAL , 1, massor_scan_2ms);
	}

	if (heater_scan_timer_id == -1)
	{
		heater_scan_timer_id = set_app_timer(TIMER_TYPE_NORMAL ,  5,  heater_proc);
	}

	if (start_timer_id == -1){
		start_timer_id = set_app_timer(TIMER_TYPE_NORMAL, 50, start_led_scan);
	}

	if (timing_status_timer_id == -1){
		//timing_status_timer_id = set_app_timer(TIMER_TYPE_NORMAL, 10, timing_status_check);
	}

	if (sync_state_timer_id  == -1){
		sync_state_timer_id = set_app_timer(TIMER_TYPE_NORMAL , 500*2,  user_rsp_cur_status);
	}
*/



//	charge_power_on_check();



		
	  #ifdef POWER_LED_PORT
	POWER_LED_ON() ;
	 #endif
        #ifdef STEP_UP_KEY_IO
         step_up_on();
         #endif
	init_thermistor_detect();
	init_overcurrent_detect();
	
	sys_s_hi_timer_add(NULL, user_scan_2ms, 2);
	printf("user_thermal_sensor_timer_init%d \n",MSG_LED_FAST);
}




void user_updata_status(void)
{
	if (status_sync_timer_id == 0)
	{
		status_sync_timer_id = sys_hi_timer_add(NULL, temp_sync, 50);//set_app_timer(TIMER_TYPE_NORMAL, 50, status_sync);
	}

}

void user_stop_updata(void)
{
	sys_hi_timer_del(status_sync_timer_id);
}

void thermal_sensor_key_init(void)
{
#if 0//ndef __DEBUG
	BL_USB->CON0 = (BIT(0));
	BL_USB->IO_CON0 |= (BIT(11) | BIT(10) | BIT(9));
	USB_DP_DIE(1);
	USB_DM_DIE(1);

	USB_DP_PU(1);
	USB_DM_PU(1);

	USB_DP_DIR(1);
	USB_DM_DIR(1);
#endif
}
bool user_is_heater_key(void)
{
#if 0//ndef __DEBUG

	return USB_DM_IN()?0:1;
#else
	return 0;
#endif
}

bool user_is_massor_key(void)
{
#if 0//ndef __DEBUG
	return  USB_DP_IN()?0:1;
#else
	return 0;
#endif
}


void user_key_massor_setmode(void)
{
	if (!massor_sensor_start_flag)
		return;
	if (!massor_on_off_flag)
		return;
	sys_hi_timer_del(btbox_timer_id));;
	printf("user_massor_key_set:%d\n",massor_mode);
	massor_mode++;
	if (massor_mode > MASSOR_M5)
	{
		massor_mode = MASSOR_M1;
	}
	user_massor_led_mode_set(massor_mode);


	cmd_rsp_buffer[0] = massor_mode;
	ResponseCommand(MASSOR_CMD_MODE, cmd_rsp_buffer, 1);
	//user_ble_send_packege(MASSOR_CMD_MODE, cmd_rsp_buffer, 1,SEND_NOW);


}

void user_ble_massor_setmode(massor_mode_e mode)
{
	if (!massor_sensor_start_flag)
		return;
	sys_hi_timer_del(btbox_timer_id));;

	printf("user_ble_massor_setmode:%d\n",mode);
	if (massor_mode >= MASSOR_OFF && massor_mode <= MASSOR_M5){
		massor_mode = mode;
		user_massor_led_mode_set(massor_mode);
	}
}

void user_key_temperature_set(void)
{

	printf("massor_sensor_start_flag:%d heater_on_flag%d\n",massor_sensor_start_flag,heater_on_flag);

	if (!massor_sensor_start_flag || !heater_on_flag)
		return;

	sys_hi_timer_del(btbox_timer_id));;
//0 49 59 65
	heater_dly_set();
	heater_on_flag = 1;
#ifdef Temperature_5_GRID
	if (dst_temperature == 0){
		dst_temperature = 65;
	}else if (dst_temperature == 65){
		dst_temperature = 60;
	}else if(dst_temperature == 60){
		dst_temperature = 55;
	}else if(dst_temperature == 55){
		dst_temperature = 50;

  }else if(dst_temperature == 50){
		dst_temperature = 45;
	}else
	       dst_temperature = 65;
#else
if (dst_temperature == 0){
	dst_temperature = 65;
}else if (dst_temperature == 65){
	dst_temperature = 59;
}else if(dst_temperature == 59){
	dst_temperature = 49;
}else
	   dst_temperature = 65;

#endif

	
	printf("user_key_temperature_set:%d   current_temperature%d\n",dst_temperature,current_temperature);

	cmd_rsp_buffer[0] = dst_temperature;
	ResponseCommand(HEATER_CMD_TEMPERATURE, cmd_rsp_buffer, 1);
	//user_ble_send_packege(HEATER_CMD_TEMPERATURE, cmd_rsp_buffer, 1,SEND_NOW);

}

u8 get_heat_grade(void)
{
      if(heater_on_flag)
      	{
        if(dst_temperature>=45)
              return 1;
        if(dst_temperature>=55)
              return 2;
        if(dst_temperature>=60)
              return 3;

		
      	}
    
       return 0;
}
void user_key_heater_onoff(void)
{
	if (!massor_sensor_start_flag)
		return;
	sys_hi_timer_del(btbox_timer_id));;

	heater_on_flag = 1 - heater_on_flag;
	printf("user_key_heater_onoff:%d\n",heater_on_flag);

	if (heater_on_flag){
		dst_temperature = 65;
	}else{
		dst_temperature = 0;
	}


	if (heater_on_flag == true)
	{
		cmd_rsp_buffer[0] = 1;
		ResponseCommand(HEATER_CMD_ON, cmd_rsp_buffer, 1);
	}
	else
	{
		cmd_rsp_buffer[0] = 0;
		ResponseCommand(HEATER_CMD_OFF, cmd_rsp_buffer, 1);
	}

	if (tmper_sync_timer_id == 0)
	{
		tmper_sync_timer_id = sys_hi_timeout_add(NULL, temp_sync, 20);//set_app_timer( TIMER_TYPE_SINGLE_SHOT, 20, temp_sync );
	}
}


void user_key_massor_onoff(void)
{
	if (!massor_sensor_start_flag)
		return;
	sys_hi_timer_del(btbox_timer_id));;

	massor_on_off_flag = 1 - massor_on_off_flag;
	printf("user_key_massor_onoff:%d\n",massor_on_off_flag);
	if (massor_on_off_flag == 0)
		massor_mode = MASSOR_OFF;
	else
		massor_mode = MASSOR_M1;
	user_massor_led_mode_set(massor_mode);


	if (massor_on_off_flag == true)
	{
		cmd_rsp_buffer[0] = 1;
		ResponseCommand(MASSOR_CMD_ON, cmd_rsp_buffer, 1);
	}
	else
	{
		cmd_rsp_buffer[0] = 0;
		ResponseCommand(MASSOR_CMD_OFF, cmd_rsp_buffer, 1);
	}

	if (massor_mode_sync_timer_id == -1)
	{
		massor_mode_sync_timer_id = sys_hi_timeout_add(NULL, massor_mode_sync, 20);//set_app_timer( TIMER_TYPE_SINGLE_SHOT, 20, massor_mode_sync );
	}
}





void user_thermal_sensor_uninit(void)
{

/*	if(timing_timer_id!=-1)
	kill_app_timer(&timing_timer_id);


	heater_on_flag = 0;
	massor_on_off_flag = 0;
	dst_temperature = 0;
	massor_mode = MASSOR_OFF;
	user_updata_status();




	do
	{
		os_time_dly(5);
		if(status_sync_timer_id==-1)
			break;
	}while(1);

	if(overcurrent_adscan_timer_id!=-1)
	{
		printf("kill overcurrent_adscan_timer_id\n ");
		kill_app_timer(&overcurrent_adscan_timer_id);
	}

	if(thermistor_adscan_timer_id!=-1)
	{
		printf("kill thermistor_adscan_timer_id\n ");

		kill_app_timer(&thermistor_adscan_timer_id);
	}

	if (massor_scan_timer_id != -1)
	{
		printf("kill massor_scan_timer_id\n ");

		kill_app_timer(&massor_scan_timer_id);
	}

	if (heater_scan_timer_id != -1)
	{
		kill_app_timer(&heater_scan_timer_id);

		printf("kill heater_scan_timer_id\n ");
	}

	if (start_timer_id != -1)
	{
		kill_app_timer(&start_timer_id);

		printf("kill start_timer_id\n ");
	}

	if (sync_state_timer_id  != -1)
	{
		kill_app_timer(&sync_state_timer_id);
		printf("kill sync_state_timer_id\n ");
	}

*/
	cmd_rsp_buffer[0] = 0;
	ResponseCommand(SYSTEM_CMD_ONOFF, cmd_rsp_buffer, 1);

	#ifdef THERMAL_SENSOR_BAT
	#ifdef POWER_LED_PORT
	 POWER_LED_OFF() ;
      #endif

         #endif
		 user_heater_onoff(0, 1);
		 
		 user_massor_onoff(0);
         #ifdef STEP_UP_KEY_IO
         step_up_off();
         #endif

		 
	MOTOR_CLOSE();		 
		 massor_off();
	sensor_rgb_set(0, 0, 0);
	massor_rgb_set(0, 0, 0);
	
	  #ifdef HEATER_IO
		  gpio_set_die(HEATER_IO,0);
		  gpio_set_direction(HEATER_IO,0); 
		  gpio_write(HEATER_IO,0);
          #endif
}

void Thermal_IO_off(void)
          {

          #ifdef HEATER_IO
		  gpio_set_die(HEATER_IO,0);
		  gpio_set_direction(HEATER_IO,0); 
		  gpio_write(HEATER_IO,0);
          #endif


		  
      /*    massor_rgb_set(0, 0, 0);
	  sensor_rgb_set(0, 0, 0);
		   
          MOTOR_CLOSE();

		 
	#ifdef POWER_LED_PORT
	 POWER_LED_OFF() ;
      #endif

	  #ifdef CHARGE_DET_IO
	gpio_direction_input(CHARGE_DET_IO);
	gpio_set_pull_down(CHARGE_DET_IO, 0);
	gpio_set_pull_up(CHARGE_DET_IO, 0);
	gpio_set_die(CHARGE_DET_IO, 1);
         #endif
	  #ifdef TCFG_IOKEY_MOTOR_ONE_PORT
	gpio_direction_input(TCFG_IOKEY_MOTOR_ONE_PORT);
	gpio_set_pull_down(TCFG_IOKEY_MOTOR_ONE_PORT, 0);
	gpio_set_pull_up(TCFG_IOKEY_MOTOR_ONE_PORT, 0);
	gpio_set_die(TCFG_IOKEY_MOTOR_ONE_PORT, 1);
          #endif
		 */ 

          }

#endif
