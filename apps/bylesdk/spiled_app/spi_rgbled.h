#ifndef	_RGBLED_5050_H_
#define _RGBLED_5050_H_

#ifdef USE_SPI_DRIVE_RGBLED

//#define TEST_SPILED_SPECIFY_MODE

#ifndef RGBLED_LED_NUM
#define RGBLED_LED_NUM  600//900 //300 //300//300//600 //48//512
#endif
#ifndef LITTLE_LIGHT_BRIGHT

#define LITTLE_LIGHT_BRIGHT	15
#endif

#ifdef EN_SPI_COLOR_AND_WHITE_ONE_BY_ONE
#define SPILED_TOTAL_NUM	(2*RGBLED_LED_NUM)
#else

#define SPILED_TOTAL_NUM	RGBLED_LED_NUM
#endif

#ifdef ENABLE_SENOR_TOP_LED
#if defined(SPI_LED_ARRANGE_MODE)&&(SPI_LED_ARRANGE_MODE==SPI_LED_LINE_CENTRE)
#define TOP_SENOR_CHIPNUM 0
#define SENOR_CHIPNUM RGBLED_LED_NUM/2-TOP_SENOR_CHIPNUM
#else
#define TOP_SENOR_CHIPNUM RGBLED_LED_NUM/6
#define SENOR_CHIPNUM RGBLED_LED_NUM-TOP_SENOR_CHIPNUM
#endif
#else
#define TOP_SENOR_CHIPNUM 0
#define SENOR_CHIPNUM RGBLED_LED_NUM
#endif
#ifndef MAX_MIC_SAMPLE_VAULE
#define MAX_MIC_SAMPLE_VAULE  13000
#endif
#define  FAST2_MODE_CNT1  50
#define  FAST3_MODE_CNT1 100

#define ONEBYTE_TOW_BIT

#define SPECIFY_MODE_HAVE_OWN_STATUS
#define SPECIFY_MODE_NUM 3


typedef struct rgbled_cfg {
    u8 io_pin;
    u8 high_duty;
    u8 low_duty;
    u8 opposition;
    u8 dma_en;
    u32 frequency_div;

    u8 high_data;
    u8 low_data;
//    u8 data[RGBLED_LED_NUM*3*8];
}RGBLED_CFG;

typedef enum {
    RGB_LED_PD1_CTRL = 0,
    RGB_LED_PB0_CTRL,
    RGB_LED_PB5_CTRL,
    RGB_LED_PC5_CTRL,
    RGB_LED_PB1_CTRL,
    RGB_LED_USBDM_CTRL,
}RGBLED_CTRL;

typedef struct rgbled_para {
    u8 r;
    u8 g;
    u8 b;
} RGBLED_PARA;


typedef struct wyled_para {
    u8 w;
    u8 y;
	u8 br;
} WYLED_PARA;


typedef struct rgbled_struct {
    RGBLED_PARA led[RGBLED_LED_NUM];
} RGBLED_HANDLE;


typedef struct pixlled_struct {
    RGBLED_PARA led[SPILED_TOTAL_NUM];
} PIXELLED_HANDLE;

typedef enum
{
  SPILED_INIT_PAGE = 0,
  SPILED_MAIN_PAGE,        //主情景
  SPILED_TEMPERATURE_PAGE, // 色温情景
  SPILED_FADEMODE_PAGE,   //模式情景
  PWMLED_TEMPERATURE_PAGE,
  SPILED_NOR_ON_PAGE,        // 照明模式
} spi_viewpage_e;


typedef enum
{
	SET_UP,
	SET_DOWN,
	SET_DIRECT,
} user_set_index_e;

typedef enum {
    NORMAL_DIRECTION=0,
    REVERSE_DIRECTION,
    CENTER_OPEN_DIRECTION,
    CENTER_CLOSE_DIRECTION,
} FLOW_DIRECTION;

typedef enum
{
	RHYTHM_NULL=0,
	SPEED_RHYTHM ,
	NUMBER_RHYTHM_OPENWAY,
	NUMBER_RHYTHM_CLOSEWAY,
	NUMBER_RHYTHM_UP,
	NUMBER_RHYTHM_DOWM,
}RHYTHM_TYPE;


/**
 *  \brief  模式情景模式
 *  \note
 */
typedef enum
{
	SPILEDS_NOR=0 ,	// 空闲
	SPILEDS_OFF,	  // 播放

	SPILEDS_RAINBOW_FADE,	  									//2.彩虹呼吸
	SPILEDS_RAINBOW_SLOW_FADE,									//3.漫彩虹
	SPILEDS_HEARTBEAT, 		  									//4.心跳呼吸
	SPILEDS_RED_SLOW_BREATH, 									//5.漫红呼吸
	SPILEDS_GREEN_SLOW_BREATH, 									//6.漫绿呼吸
	SPILEDS_BLUE_SLOW_BREATH,									//7.漫蓝呼吸
	SPILEDS_SOS_ALARM, 											//8.报警灯
	SPILEDS_FLASH_STACK,	 									//9.闪烁
	SPILEDS_RAINBOW_SLOW_BREATH,								//10.漫彩呼吸
	SPILEDS_GREEN_MOOD,	  										//11.绿色心情
	SPILEDS_SUNSET,												//12.夕阳美景
#if 1
	SPILEDS_RAINBOW_DOUBLE_WAY_FADE,							//13.正向幻彩

	SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE,						//14.混色流星效果
	SPILEDS_RED_BLANK_FLOWING_FADE,								//15.红色流星效果
	SPILEDS_BLUE_BLANK_FLOWING_FADE,							//16.蓝色流星效果
	SPILEDS_GREEN_BLANK_FLOWING_FADE,							//17.绿色流星效果
	SPILEDS_PURPLE_BLANK_FLOWING_FADE,							//18.紫色流星效果	
	SPILEDS_CYAN_BLANK_FLOWING_FADE,							//19.青色流星效果
	SPILEDS_YELLOW_BLANK_FLOWING_FADE,							//20.黄色流星效果
	SPILEDS_WHITE_BLANK_FLOWING_FADE,							//21.白色流星效果
	SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE,					//22.白混色流星效果	BT-Light APP漏掉了

	SPILEDS_MIXCOLOR_WAVE_FLOWING_FADE,							//23.彩色追光
	SPILEDS_RED_FLOWING_FADE,									//24.红色追光
	SPILEDS_BLUE_FLOWING_FADE,									//25.蓝色追光	
	SPILEDS_GREEN_FLOWING_FADE,									//26.绿色追光
	SPILEDS_PURPLE_FLOWING_FADE,								//27.紫色追光
	SPILEDS_CYAN_FLOWING_FADE,									//28.青色追光
	SPILEDS_YELLOW_FLOWING_FADE,								//29.黄色追光
	SPILEDS_WHITE_FLOWING_FADE,									//30.白色追光	

	SPILEDS_MIXCOLOR_FLOWING_NO_FADE,							//31.彩色流动
	SPILEDS_W_RED_W_FLOWING_NO_FADE,							//32.白红白流动
	SPILEDS_W_BLUE_W_FLOWING_NO_FADE,							//33.白蓝白流动
	SPILEDS_W_GREEN_W_FLOWING_NO_FADE,							//34.白绿白流动
	SPILEDS_W_PURPLE_W_FLOWING_NO_FADE,							//35.白紫白流动
	SPILEDS_W_CYAN_W_FLOWING_NO_FADE,							//36.白青白流动
	SPILEDS_W_YELLOW_W_FLOWING_NO_FADE,							//37.白黄白流动

	SPILEDS_SINGLELED_MIXCOLOR_FLOWING_NO_FADE,					//38.黑底彩色单点流动
	SPILEDS_SINGLELED_RED_FLOWING_NO_FADE,						//39.黑底红点流动
	SPILEDS_SINGLELED_BLUE_FLOWING_NO_FADE,						//40.黑底蓝点流动
	SPILEDS_SINGLELED_GREEN_FLOWING_NO_FADE,					//41.黑底绿点流动
	SPILEDS_SINGLELED_PURPLE_FLOWING_NO_FADE,					//42.黑底紫点流动	
	SPILEDS_SINGLELED_CYAN_FLOWING_NO_FADE,						//43.黑底青点流动
	SPILEDS_SINGLELED_YELLOW_FLOWING_NO_FADE,					//44.黑底黄点流动
	SPILEDS_SINGLELED_WHITE_FLOWING_NO_FADE,					//45.黑底白点流动


	SPILEDS_FRONT_RED_BACK_BLUE_FLOWING_FADE,					//46.蓝底红色流水
	SPILEDS_FRONT_RED_BACK_GREEN_FLOWING_FADE,					//47.绿底红色流水
	SPILEDS_FRONT_RED_BACK_PURPLE_FLOWING_FADE,					//48.紫底红色流水
	SPILEDS_FRONT_RED_BACK_CYAN_FLOWING_FADE,					//49.青底红色流水
	SPILEDS_FRONT_RED_BACK_YELLOW_FLOWING_FADE,					//50.黄底红色流水
	SPILEDS_FRONT_RED_BACK_WHITE_FLOWING_FADE,					//51.白底红色流水

	SPILEDS_FRONT_BLUE_BACK_GREEN_FLOWING_FADE,					//52.绿底蓝色流水
	SPILEDS_FRONT_BLUE_BACK_PURPLE_FLOWING_FADE,				//53.紫底蓝色流水
	SPILEDS_FRONT_BLUE_BACK_CYAN_FLOWING_FADE,					//54.青底蓝色流水
	SPILEDS_FRONT_BLUE_BACK_YELLOW_FLOWING_FADE,				//55.黄底蓝色流水
	SPILEDS_FRONT_BLUE_BACK_WHITE_FLOWING_FADE,					//56.白底蓝色流水

	SPILEDS_FRONT_GREEN_BACK_PURPLE_FLOWING_FADE,				//57.紫底绿色流水
	SPILEDS_FRONT_GREEN_BACK_CYAN_FLOWING_FADE,					//58.青底绿色流水
	SPILEDS_FRONT_GREEN_BACK_YELLOW_FLOWING_FADE,				//59.黄底绿色流水
	SPILEDS_FRONT_GREEN_BACK_WHITE_FLOWING_FADE,				//60.白底绿色流水

	SPILEDS_FRONT_PURPLE_BACK_CYAN_FLOWING_FADE,				//61.青底紫色流水
	SPILEDS_FRONT_PURPLE_BACK_YELLOW_FLOWING_FADE,				//62.黄底紫色流水
	SPILEDS_FRONT_PURPLE_BACK_WHITE_FLOWING_FADE,				//63.白底紫色流水

	SPILEDS_FRONT_CYAN_BACK_YELLOW_FLOWING_FADE,				//64.白底青色流水
	SPILEDS_FRONT_CYAN_BACK_WHITE_FLOWING_FADE,					//65.黄底青色流水

	SPILEDS_FRONT_YELLOW_BACK_WHITE_FLOWING_FADE,				//66.白底黄色流水

	SPILEDS_RED_BUILDING_BLOCKS,								//67.红色堆积

	SPILEDS_BLUE_BUILDING_BLOCKS,								//68.蓝色堆积
	SPILEDS_GREEN_BUILDING_BLOCKS,								//69.绿色堆积
	SPILEDS_PURPLE_BUILDING_BLOCKS,								//70.紫色堆积
	SPILEDS_CYAN_BUILDING_BLOCKS,								//71.青色堆积	
	SPILEDS_YELLOW_BUILDING_BLOCKS,								//72.黄色堆积
	SPILEDS_WHITE_BUILDING_BLOCKS,								//73.白色堆积

	SPILEDS_B_W_P_MIXCOLOR_FLOWING_NO_FADE,						//74.蓝白紫流水
	SPILEDS_G_W_R_MIXCOLOR_FLOWING_NO_FADE,						//75.绿白红流水
	SPILEDS_B_W_R_MIXCOLOR_FLOWING_NO_FADE,						//76.蓝白红流水
	SPILEDS_R_P_MIXCOLOR_FLOWING_NO_FADE,						//77.红紫流水
	SPILEDS_R_W_MIXCOLOR_FLOWING_NO_FADE,						//78.红白流水
	SPILEDS_R_B_MIXCOLOR_FLOWING_NO_FADE,						//79.红蓝流水

	SPILEDS_FRONT_10R_BACK_1B_FLOWING_NOFADE,					//80.蓝底红点流动
	SPILEDS_FRONT_10B_BACK_1G_FLOWING_NOFADE,					//81.绿底蓝点流动	
	SPILEDS_FRONT_10G_BACK_1P_FLOWING_NOFADE,					//82.紫底绿点流动
	SPILEDS_FRONT_10P_BACK_1C_FLOWING_NOFADE,					//83.青底紫点流动
	SPILEDS_FRONT_10C_BACK_1Y_FLOWING_NOFADE,					//84.黄底青点流动
	SPILEDS_FRONT_10W_BACK_1R_FLOWING_NOFADE,					//85.红底白点流动

	SPILEDS_METEOR_FLOWING,										//86.流星炫彩

	SPILEDS_PURPLE_BUILDING_BLOCKS_OPENWAY,						//87.多彩堆积开幕
	SPILEDS_PURPLE_BUILDING_BLOCKS_CLOSEWAY,					//88.多彩堆积闭幕

	SPILEDS_RAINBOW_DOUBLE_WAY_OPEN_SENSOR,						//89.律动幻彩开幕
	SPILEDS_RAINBOW_DOUBLE_WAY_CLOSE_SENSOR,					//90.律动幻彩闭幕
	SPILEDS_CYAN_FLOWING_FADE_OPEN_SENSOR,						//91.律动流动开幕	
	SPILEDS_CYAN_FLOWING_FADE_CLOSE_SENSOR,						//92.律动流动闭幕
	SPILEDS_W_MIXCOLOR_RAINFALL_FLOWING_FADE_OPEN_SENSOR,		//93.律动流水开幕
	SPILEDS_MIXCOLOR_RAINFALL_FLOWING_FADE_OPEN_SENSOR,			//94.律动流星效果开幕

	SPILEDS_SENSOR_NUM=200, //音乐律动个数
	SPILEDS_SENSOR_MODE,	//音乐律动亮度
	SPILEDS_SENSOR_SPEED,  //音乐律动速度
	SPILEDS_SENSOR_COLOR_MODE,
	
	SPILEDS_SENSOR_MODE1,
	SPILEDS_SENSOR_MODE2,
	SPILEDS_SENSOR_MODE3,


	SPILEDS_USER_MODE_AUTO_SWITCH,
	
	SPILEDS_USER_MIXCOLOR_SLOW_BREATH,							//208.
	SPILEDS_USER_COLOR_SLOW_BREATH,								//209.
	SPILEDS_USER_W_MIXCOLOR_RAINFALL_FLOWING_FADE,				//210.
	SPILEDS_USER_BLANK_FLOWING_FADE,							//211.

	SPILEDS_USER_MIXCOLOR_WAVE_FLOWING_FADE,					//212.
	SPILEDS_USER_WAVE_FLOWING_FADE,								//213.

	SPILEDS_USER_MIXCOLOR_FLOWING_NO_FADE,						//214.
	SPILEDS_W_USER_W_FLOWING_NO_FADE,							//215.

	SPILEDS_USER_SINGLELED_MIXCOLOR_FLOWING_NO_FADE,			//216.
	SPILEDS_USER_SINGLELED_FLOWING_NO_FADE,						//217.
	
	SPILEDS_USER_FRONT_BACK_COLOR_FLOWING_FADE,					//218.
	SPILEDS_USER_FRONT_BACK_COLOR_FLOWING_NOFADE,				//219.
	
	SPILEDS_USER_BUILDING_BLOCKS,								//220.
	SPILEDS_USER_BUILDING_BLOCKS_OPEN,							//221.
	SPILEDS_USER_BUILDING_BLOCKS_CLOSE,							//222.


	SPILEDS_G_R_B_MIXCOLOR_FLOWING_NO_FADE,						//223.
	SPILEDS_Y_P_C_MIXCOLOR_SINGLE_FLOWING_NO_FADE,				//224.	
	SPILEDS_SIXCOLOR_MIXCOLOR_SINGLE_FLOWING_NO_FADE,			//225.
	
	//SPILEDS_RGB_MODE,//音乐RGB律动
	//SPILEDS_COLOR_CHASING,

	//SPILEDS_AUTO_SWITCH_THREE_MODE,
	//SPILEDS_AUTO_SWITCH_FADEMODES,
 #endif
	SPILEDS_SLOW_FLASH,
	SPILEDS_SPEEDY_FADE_IN_OUT,
	SPILEDS_BI_DIR_FLASHING,
	SPILEDS_SLOW_FADE_IN_OUT,
	SPILEDS_ALT_FLASH,
	SPILEDS_FULLY_FUNCTIONAL,
	SPILEDS_COMBINATION,

	SPILEDS_FLASH, // 切换下一首中
	SPILEDS_FADE,	// 切换上一首中
	SPILEDS_SMOOTH,	 // 播放
	SPILEDS_RAN_FLASH, 	// 播放

	SPILEDS_ALARM_WHITE_FADELIGHT,


	SPILEDS_MAX,

}spiled_fademode_e;


typedef enum {
	OUTSIDE_SEND_DATA=0,
	IMMEDIATE_SEND_DATA,
}SPIUPDATE_WAY;



/*

1// 渐变
2// 拖尾
3// 流水
4// 追光
5// 堆积
6// 白x白流动
7// 单点跑马

8// 多点跑马

9// 拉/闭幕

10// 单灯渐变

11// 单灯跳变
12// 单灯频闪

*/

/*
rhythm// melody

速度
亮度
個數
朝兩邊
朝中間

mic 亮度變換

*/

#ifndef SPI_FADEMODE_SPEED_DEFAULT
#define SPI_FADEMODE_SPEED_DEFAULT  40
#endif

#if (RGBLED_LED_NUM>=80&&RGBLED_LED_NUM<=200)
// group num
#define DESTINY_BRANCHGROUP_NUM  20
#define SCAN_TIMEES_MULTIPLE   2

//w+color+w_nofade
#define W_COLOR_W_EMPTY_NUM 8
#define W_COLOR_W_LIGHT_NUM 12

//rainfall  2+18
#define RAINFALL_BLANK_NUM  2

//w_mixcolor_rainfall   // 1+1+18
#define W_MIXCOLOR_RAINFALL 0
//w+mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL_W_N 1

//singleled_nofade
#define SINGLLED_NOFADE_EMPTY_NUM 17
#define SINGLLED_NOFADE_LIGHT_NUM 3

//led buiding
#define LED_BUILDING_NUM 20

#define LED_BUILDING_NUM_OPENFLOW 20
#define LED_BUILDING_NUM_CLOSEFLOW 20

//mixcolornofade
#define MIXCOLOR_NOFADE_LIGHT_NUM 20

//frontbackfade
#define FRONTBACK_FADE_STEP 15
#define FRONTBACK_FADE_EMPTY_NUM 0

//frontback_nofade
#define FRONTBACK_NOFADE_EMPTY_NUM 17
#define FRONTBACK_NOFADE_LIGHT_NUM 3
#define FRONTBACK_NOFADE_BACKCOLOR_BRIGHT 15

//mixcolor_wave
#define MIXCOLOR_WAVE_EMPTY_NUM 0
//"wave"
#define WAVE_EMPTY_NUM 0

//"RAINBOW_DOUBLE_WAY_FADE"
#define RAINBOW_FADE_STEP  12

#define BRIGHTNUM_CHANGE_DETECT_SPEED 15

#elif (RGBLED_LED_NUM==48)

//#define LAST_USERMODE_ENABLE_AUTOSWITCH

#define OPEN_CLOSE_SENSOR_MLTIPLE 4

#define SCAN_TIMEES_MULTIPLE   2

#define DESTINY_BRANCHGROUP_NUM  16    // froncolor number limit  ???????????

//w+color+w_nofade
#define W_COLOR_W_EMPTY_NUM 0
#define W_COLOR_W_LIGHT_NUM 16

//rainfall
#define RAINFALL_BLANK_NUM  3

//w_mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL 2  // dependon meteor_wave_bright_table
//w+mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL_W_N 1

//singleled_nofade
#define SINGLLED_NOFADE_EMPTY_NUM 10
#define SINGLLED_NOFADE_LIGHT_NUM 2

//led buiding
#define LED_BUILDING_NUM 16

#define LED_BUILDING_NUM_OPENFLOW 16
#define LED_BUILDING_NUM_CLOSEFLOW 16


//mixcolornofade
#define MIXCOLOR_NOFADE_LIGHT_NUM 16

//frontbackfade
#define FRONTBACK_FADE_STEP 25
#define FRONTBACK_FADE_EMPTY_NUM 0

//frontback_nofade
#define FRONTBACK_NOFADE_EMPTY_NUM 10
#define FRONTBACK_NOFADE_LIGHT_NUM 2
#define FRONTBACK_NOFADE_BACKCOLOR_BRIGHT 20

//mixcolor_wave
#define MIXCOLOR_WAVE_EMPTY_NUM 0
//"wave"
#define WAVE_EMPTY_NUM 0

//"RAINBOW_DOUBLE_WAY_FADE"
#define RAINBOW_FADE_STEP  20

#define BRIGHTNUM_CHANGE_DETECT_SPEED 5


#elif (RGBLED_LED_NUM==60)
// group num
#define DESTINY_BRANCHGROUP_NUM  20

//w+color+w_nofade
#define W_COLOR_W_EMPTY_NUM 8
#define W_COLOR_W_LIGHT_NUM 12

//rainfall  2+18
#define RAINFALL_BLANK_NUM  2

//w_mixcolor_rainfall   // 1+1+18
#define W_MIXCOLOR_RAINFALL 0
//w+mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL_W_N 1

//singleled_nofade
#define SINGLLED_NOFADE_EMPTY_NUM 17
#define SINGLLED_NOFADE_LIGHT_NUM 3

//led buiding
#define LED_BUILDING_NUM 20

#define LED_BUILDING_NUM_OPENFLOW 20
#define LED_BUILDING_NUM_CLOSEFLOW 20

//mixcolornofade
#define MIXCOLOR_NOFADE_LIGHT_NUM 20

//frontbackfade
#define FRONTBACK_FADE_STEP 15
#define FRONTBACK_FADE_EMPTY_NUM 0

//frontback_nofade
#define FRONTBACK_NOFADE_EMPTY_NUM 17
#define FRONTBACK_NOFADE_LIGHT_NUM 3
#define FRONTBACK_NOFADE_BACKCOLOR_BRIGHT 15

//mixcolor_wave
#define MIXCOLOR_WAVE_EMPTY_NUM 0
//"wave"
#define WAVE_EMPTY_NUM 0

//"RAINBOW_DOUBLE_WAY_FADE"
#define RAINBOW_FADE_STEP  12

#define BRIGHTNUM_CHANGE_DETECT_SPEED 15

#elif (RGBLED_LED_NUM ==36||RGBLED_LED_NUM ==40 )

//#define LAST_USERMODE_ENABLE_AUTOSWITCH

#define OPEN_CLOSE_SENSOR_MLTIPLE 4

#define SCAN_TIMEES_MULTIPLE   2

#define DESTINY_BRANCHGROUP_NUM  12    // froncolor number limit  ???????????

//w+color+w_nofade
#define W_COLOR_W_EMPTY_NUM 0
#define W_COLOR_W_LIGHT_NUM 12

//rainfall
#define RAINFALL_BLANK_NUM  3

//w_mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL 2  // dependon meteor_wave_bright_table
//w+mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL_W_N 1

//singleled_nofade
#define SINGLLED_NOFADE_EMPTY_NUM 10
#define SINGLLED_NOFADE_LIGHT_NUM 2

//led buiding
#define LED_BUILDING_NUM 12

#define LED_BUILDING_NUM_OPENFLOW 12
#define LED_BUILDING_NUM_CLOSEFLOW 12


//mixcolornofade
#define MIXCOLOR_NOFADE_LIGHT_NUM 12

//frontbackfade
#define FRONTBACK_FADE_STEP 25
#define FRONTBACK_FADE_EMPTY_NUM 0

//frontback_nofade
#define FRONTBACK_NOFADE_EMPTY_NUM 10
#define FRONTBACK_NOFADE_LIGHT_NUM 2
#define FRONTBACK_NOFADE_BACKCOLOR_BRIGHT 20

//mixcolor_wave
#define MIXCOLOR_WAVE_EMPTY_NUM 0
//"wave"
#define WAVE_EMPTY_NUM 0

//"RAINBOW_DOUBLE_WAY_FADE"
#define RAINBOW_FADE_STEP  20

#define BRIGHTNUM_CHANGE_DETECT_SPEED 5
#elif (RGBLED_LED_NUM==30||RGBLED_LED_NUM ==32 )


#define DESTINY_BRANCHGROUP_NUM  10  // froncolor number limit  ???????????

//w+color+w_nofade
#define W_COLOR_W_EMPTY_NUM 2
#define W_COLOR_W_LIGHT_NUM 8

//rainfall
#define RAINFALL_BLANK_NUM  3

//w_mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL 2
//w+mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL_W_N 1

//singleled_nofade
#define SINGLLED_NOFADE_EMPTY_NUM 8
#define SINGLLED_NOFADE_LIGHT_NUM 2

//led buiding
#define LED_BUILDING_NUM 10

#define LED_BUILDING_NUM_OPENFLOW 10
#define LED_BUILDING_NUM_CLOSEFLOW 10


//mixcolornofade
#define MIXCOLOR_NOFADE_LIGHT_NUM 10

//frontbackfade
#define FRONTBACK_FADE_STEP 26
#define FRONTBACK_FADE_EMPTY_NUM 0

//frontback_nofade
#define FRONTBACK_NOFADE_EMPTY_NUM 8
#define FRONTBACK_NOFADE_LIGHT_NUM 2
#define FRONTBACK_NOFADE_BACKCOLOR_BRIGHT 15

//mixcolor_wave
#define MIXCOLOR_WAVE_EMPTY_NUM 1
//"wave"
#define WAVE_EMPTY_NUM 1

//"RAINBOW_DOUBLE_WAY_FADE"
#define RAINBOW_FADE_STEP  10

#define BRIGHTNUM_CHANGE_DETECT_SPEED 15

#define MIXCOLOR_SINGLE_FLOWING_NO_FADE_LIGHT_NUM 1

#elif (RGBLED_LED_NUM==27)

#define DESTINY_BRANCHGROUP_NUM  9

//w+color+w_nofade
#define W_COLOR_W_EMPTY_NUM 1
#define W_COLOR_W_LIGHT_NUM 8

//rainfall
#define RAINFALL_BLANK_NUM  1

//w_mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL 0
//w+mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL_W_N 1

//singleled_nofade
#define SINGLLED_NOFADE_EMPTY_NUM 7
#define SINGLLED_NOFADE_LIGHT_NUM 2

//led buiding
#define LED_BUILDING_NUM 9

#define LED_BUILDING_NUM_OPENFLOW 9
#define LED_BUILDING_NUM_CLOSEFLOW 9


//mixcolornofade
#define MIXCOLOR_NOFADE_LIGHT_NUM 9

//frontbackfade
#define FRONTBACK_FADE_STEP 30
#define FRONTBACK_FADE_EMPTY_NUM 0

//frontback_nofade
#define FRONTBACK_NOFADE_EMPTY_NUM 8
#define FRONTBACK_NOFADE_LIGHT_NUM 1
#define FRONTBACK_NOFADE_BACKCOLOR_BRIGHT 15

//mixcolor_wave
#define MIXCOLOR_WAVE_EMPTY_NUM 1
//"wave"
#define WAVE_EMPTY_NUM 1

//"RAINBOW_DOUBLE_WAY_FADE"
#define RAINBOW_FADE_STEP  10

#define BRIGHTNUM_CHANGE_DETECT_SPEED 15

#elif (RGBLED_LED_NUM==18||RGBLED_LED_NUM==15)

//w+color+w_nofade
#define W_COLOR_W_EMPTY_NUM 3
#define W_COLOR_W_LIGHT_NUM 6

//rainfall
#define RAINFALL_BLANK_NUM  1

//w_mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL 0
//w+mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL_W_N 1

//singleled_nofade
#define SINGLLED_NOFADE_EMPTY_NUM 6
#define SINGLLED_NOFADE_LIGHT_NUM 1

//led buiding
#define LED_BUILDING_NUM 6

#define LED_BUILDING_NUM_OPENFLOW 6
#define LED_BUILDING_NUM_CLOSEFLOW 6


//mixcolornofade
#define MIXCOLOR_NOFADE_LIGHT_NUM 6

//frontbackfade
#define FRONTBACK_FADE_STEP 25
#define FRONTBACK_FADE_EMPTY_NUM 0

//frontback_nofade
#define FRONTBACK_NOFADE_EMPTY_NUM 5
#define FRONTBACK_NOFADE_LIGHT_NUM 1
#define FRONTBACK_NOFADE_BACKCOLOR_BRIGHT 10

//mixcolor_wave
#define MIXCOLOR_WAVE_EMPTY_NUM 1
//"wave"
#define WAVE_EMPTY_NUM 1

//"RAINBOW_DOUBLE_WAY_FADE"
#define RAINBOW_FADE_STEP  10

#define BRIGHTNUM_CHANGE_DETECT_SPEED 5

#elif (RGBLED_LED_NUM==24)

//w+color+w_nofade
#define W_COLOR_W_EMPTY_NUM 6
#define W_COLOR_W_LIGHT_NUM 8

//rainfall
#define RAINFALL_BLANK_NUM  1

//w_mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL 0
//w+mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL_W_N 1

//singleled_nofade
#define SINGLLED_NOFADE_EMPTY_NUM 8
#define SINGLLED_NOFADE_LIGHT_NUM 1

//led buiding
#define LED_BUILDING_NUM 8

#define LED_BUILDING_NUM_OPENFLOW 8
#define LED_BUILDING_NUM_CLOSEFLOW 8


//mixcolornofade
#define MIXCOLOR_NOFADE_LIGHT_NUM 8

//frontbackfade
#define FRONTBACK_FADE_STEP 22
#define FRONTBACK_FADE_EMPTY_NUM 0

//frontback_nofade
#define FRONTBACK_NOFADE_EMPTY_NUM 7
#define FRONTBACK_NOFADE_LIGHT_NUM 1
#define FRONTBACK_NOFADE_BACKCOLOR_BRIGHT 10

//mixcolor_wave
#define MIXCOLOR_WAVE_EMPTY_NUM 1
//"wave"
#define WAVE_EMPTY_NUM 1

//"RAINBOW_DOUBLE_WAY_FADE"
#define RAINBOW_FADE_STEP  10

#define BRIGHTNUM_CHANGE_DETECT_SPEED 5


#elif (RGBLED_LED_NUM==6)

//#define LAST_USERMODE_ENABLE_AUTOSWITCH

#define OPEN_CLOSE_SENSOR_MLTIPLE 4

#define SCAN_TIMEES_MULTIPLE   2

#define DESTINY_BRANCHGROUP_NUM  4

//w+color+w_nofade
#define W_COLOR_W_EMPTY_NUM 0
#define W_COLOR_W_LIGHT_NUM 2

//rainfall
#define RAINFALL_BLANK_NUM 0

//w_mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL 0
//w+mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL_W_N 1

//singleled_nofade
#define SINGLLED_NOFADE_EMPTY_NUM 3
#define SINGLLED_NOFADE_LIGHT_NUM 1

//led buiding
#define LED_BUILDING_NUM 3

#define LED_BUILDING_NUM_OPENFLOW 3
#define LED_BUILDING_NUM_CLOSEFLOW 3


//mixcolornofade
#define MIXCOLOR_NOFADE_LIGHT_NUM 2

//frontbackfade
#define FRONTBACK_FADE_STEP 25
#define FRONTBACK_FADE_EMPTY_NUM 1

//frontback_nofade
#define FRONTBACK_NOFADE_EMPTY_NUM 3
#define FRONTBACK_NOFADE_LIGHT_NUM 1
#define FRONTBACK_NOFADE_BACKCOLOR_BRIGHT 20

//mixcolor_wave
#define MIXCOLOR_WAVE_EMPTY_NUM 0
//"wave"
#define WAVE_EMPTY_NUM 0

//"RAINBOW_DOUBLE_WAY_FADE"
#define RAINBOW_FADE_STEP  20

#define BRIGHTNUM_CHANGE_DETECT_SPEED 5

#elif (RGBLED_LED_NUM==12)

//#define LAST_USERMODE_ENABLE_AUTOSWITCH

#define OPEN_CLOSE_SENSOR_MLTIPLE 4

#define SCAN_TIMEES_MULTIPLE   2

#define DESTINY_BRANCHGROUP_NUM  12

//w+color+w_nofade
#define W_COLOR_W_EMPTY_NUM 0
#define W_COLOR_W_LIGHT_NUM 4

//rainfall
#define RAINFALL_BLANK_NUM 0

//w_mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL 0
//w+mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL_W_N 1

//singleled_nofade
#define SINGLLED_NOFADE_EMPTY_NUM 5
#define SINGLLED_NOFADE_LIGHT_NUM 1

//led buiding
#define LED_BUILDING_NUM 6

#define LED_BUILDING_NUM_OPENFLOW 6
#define LED_BUILDING_NUM_CLOSEFLOW 6


//mixcolornofade
#define MIXCOLOR_NOFADE_LIGHT_NUM 4

//frontbackfade
#define FRONTBACK_FADE_STEP 25
#define FRONTBACK_FADE_EMPTY_NUM 1

//frontback_nofade
#define FRONTBACK_NOFADE_EMPTY_NUM 5
#define FRONTBACK_NOFADE_LIGHT_NUM 1
#define FRONTBACK_NOFADE_BACKCOLOR_BRIGHT 20

//mixcolor_wave
#define MIXCOLOR_WAVE_EMPTY_NUM 0
//"wave"
#define WAVE_EMPTY_NUM 0

//"RAINBOW_DOUBLE_WAY_FADE"
#define RAINBOW_FADE_STEP  20

#define BRIGHTNUM_CHANGE_DETECT_SPEED 5

#elif defined(ONE_CHIP_DRIVE_THREE_LEDS)


//w+color+w_nofade
#define W_COLOR_W_EMPTY_NUM 6
#define W_COLOR_W_LIGHT_NUM 8

//rainfall
#define RAINFALL_BLANK_NUM  3
//w_mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL 3

//singleled_nofade
#define SINGLLED_NOFADE_EMPTY_NUM 8
#define SINGLLED_NOFADE_LIGHT_NUM 1

//led buiding
#define LED_BUILDING_NUM 10
#define LED_BUILDING_NUM_OPENFLOW 12
#define LED_BUILDING_NUM_CLOSEFLOW 12

//mixcolornofade
#define MIXCOLOR_NOFADE_LIGHT_NUM 8

//frontbackfade
#define FRONTBACK_FADE_STEP 15
#define FRONTBACK_FADE_EMPTY_NUM 0

//frontback_nofade
#define FRONTBACK_NOFADE_EMPTY_NUM 8
#define FRONTBACK_NOFADE_LIGHT_NUM 1
#define FRONTBACK_NOFADE_BACKCOLOR_BRIGHT 10

//w+mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL_W_N 2

//mixcolor_wave
#define MIXCOLOR_WAVE_EMPTY_NUM 1

//"wave"
#define WAVE_EMPTY_NUM 1

//"RAINBOW_DOUBLE_WAY_FADE"
#define RAINBOW_FADE_STEP  10

#define BRIGHTNUM_CHANGE_DETECT_SPEED 15

#else
//w+color+w_nofade
#define W_COLOR_W_EMPTY_NUM 12
#define W_COLOR_W_LIGHT_NUM 24

//rainfall
#define RAINFALL_BLANK_NUM 18

//w_mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL 10

//singleled_nofade
#define SINGLLED_NOFADE_EMPTY_NUM 15
#define SINGLLED_NOFADE_LIGHT_NUM 3

//led buiding
#define LED_BUILDING_NUM 30
#define LED_BUILDING_NUM_OPENFLOW 30
#define LED_BUILDING_NUM_CLOSEFLOW 30

//mixcolornofade
#define MIXCOLOR_NOFADE_LIGHT_NUM 25

//frontbackfade
#define FRONTBACK_FADE_STEP 10
#define FRONTBACK_FADE_EMPTY_NUM 5

//frontback_nofade
#define FRONTBACK_NOFADE_EMPTY_NUM 15
#define FRONTBACK_NOFADE_LIGHT_NUM 3
#define FRONTBACK_NOFADE_BACKCOLOR_BRIGHT 5

//w+mixcolor_rainfall
#define W_MIXCOLOR_RAINFALL_W_N 2

//mixcolor_wave
#define MIXCOLOR_WAVE_EMPTY_NUM 0

//"wave"
#define WAVE_EMPTY_NUM 0

//"RAINBOW_DOUBLE_WAY_FADE"
#define RAINBOW_FADE_STEP  10

#define BRIGHTNUM_CHANGE_DETECT_SPEED 15

#endif

#ifndef MIXCOLOR_SINGLE_FLOWING_NO_FADE_LIGHT_NUM
#define MIXCOLOR_SINGLE_FLOWING_NO_FADE_LIGHT_NUM 2
#endif

#ifdef ENABLE_WY_PWM_WHEN_SPISYS

#define PWM_MAX_DUTY_VALUE      255       ///pwm占空比最大值10000，不用改
#define USE_OUTPUT_CHANNEL_0     1   ///使用output channel 0
#define USE_OUTPUT_CHANNEL_1     2   ///使用output channel 1
#define USE_OUTPUT_CHANNEL_2     3   ///使用output channel 2
#define PWM_SYS_OSC_HZ          24000000    ///PWM的晶振源选择24M


#ifndef SLED_WY_PWM_FRE
#define SLED_WY_PWM_FRE  20000//2400*5*5/4  // 800 k
#endif

#ifndef SLED_RGB_PWM_FRE
#define SLED_RGB_PWM_FRE  20000//2400*5*5/4  // 800 k
#endif

#define SLED_W_PWM_FRE    SLED_WY_PWM_FRE
#define SLED_Y_PWM_FRE    SLED_WY_PWM_FRE
#define SLED_R_PWM_FRE    SLED_RGB_PWM_FRE
#define SLED_G_PWM_FRE    SLED_RGB_PWM_FRE
#define SLED_B_PWM_FRE    SLED_RGB_PWM_FRE

#ifndef SLEDW_PWM_TIMER
#define SLEDW_PWM_TIMER   BL_TIMER2 //BL_TIMER2
#define SLEDW_PWM_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_1
#endif
#ifndef SLEDY_PWM_TIMER
#define SLEDY_PWM_TIMER   BL_TIMER5//BL_TIMER3
#define SLEDY_PWM_OUTPUT_CHANNEL   USE_OUTPUT_CHANNEL_2
#endif

#endif

typedef enum
{
  TEMP_COLDWHITE = 1,
  TEMP_NATURALLIGHT,
  TEMP_SUNSHINE,
  TEMP_SUNSET,
  TEMP_CANDLELIGHT,
 // TEMP_WARMYELLOW,
 // TEMP_MIDDLELIGHT,
 // TEMP_LITTLELIGHT,

  TEMP_USER,
} spiled_pwm_tempmode;


typedef struct{
	u8 specify_brightness;
	u8 specify_speed;
	spiled_fademode_e specify_fademode;
	u8 reverse_and_speedrhythm_flag; //reverse =bit(1),speedrhythm =bit(0)
#if defined (SUPPORT_CUSTOMER_CONFIG_LEDMODE)
	u8 reverse_flag;
	u8 rhythm_type;
#endif
}SPECIFY_MODE_VAR;



typedef struct
{
	u8 data_check;
	bool fade_pause_flag:1;
	u8 enable;
	u8 init_flag;
	u8 immediately_reflash_flag;

	u8 poweronmode_switchflag;
	
       u8 led_r_buf;
	u8 led_g_buf;
	u8 led_b_buf;
	u8 led_y_buf;
	u8 led_w_buf;

	u8 led_bright;
	//u8 bright_fade;
	
	u8 ledbrigt_userindex;
	u8 led_reflash_speed;

	u8 led_sounds_sensitivity;

	u8 fademode_auto_switch;
	//u8 choicemode_auto_switch;
	u8 irkey_switch_flag;

	u8 halfs_cnt;
	u8 autoswitch_num;
	u64 tm_2ms_cnt;
	u8 flowing_reverse_on;
	u8 speed_rhythm_onoff;
	u8 num_rhythm_onoff;
	u8 freq_rhythm_onoff;
	u16 off_timer;
	u8 led_number;
	
	spi_viewpage_e cur_page;  //当前界面
	spiled_fademode_e fade_mode; //情景状态各种模式
	spiled_fademode_e fademode_backup;  //备份下模式

	spiled_pwm_tempmode pwm_temp_mode;  //色温状态各种模式
	WYLED_PARA wyled_fade;
	/*
	union {
		rgb_breathe_t rgb_breathe;// 情景模式呼吸灯
		led_flash_t led_flash;    //情景模式闪烁
	} u;
	*/
	RGBLED_PARA frontColor;
	RGBLED_PARA backGroundColor;
	RGBLED_PARA scan_duty;
	SPECIFY_MODE_VAR spispecify_table[SPECIFY_MODE_NUM];
	
	FLOW_DIRECTION flowing_direction;
	u32 user_colors_table[8];
	u8  user_colors_num;
	RHYTHM_TYPE  user_rhythm_type;
	
} _SPI_LED_CONTROL_;


extern u8 	MyLed_uptoapp_Cnt;
#if defined(SUPPORT_CUSTOMER_CONFIG_LEDMODE)

//remember  user spicontrol var
#ifdef TUYA_BT

#define MAX_CUSTOM_COLOR_NUM 20
#define MAX_CUSTOMMODE_NUM   20
#define MAX_DEFAULT_MODENUM 14

#else
#define MAX_CUSTOM_COLOR_NUM 8
#define MAX_CUSTOMMODE_NUM   12
#define MAX_DEFAULT_MODENUM 14

#endif
#define MAX_CODE_LIST_NUM	(MAX_CUSTOMMODE_NUM+MAX_DEFAULT_MODENUM)


typedef struct  _CUSTIOM_LEDMODE_INFO_
{
	u8 index;
	u8 enable;
	spiled_fademode_e type;
	FLOW_DIRECTION flow_way;
	u8 bright;
	u8 speed;
	u8 color_num;
	u8 colornum_modify_allowable;
	u32 color_table[MAX_CUSTOM_COLOR_NUM];
	u8 name_length;
	char modeName[24];

} CUSTOM_LEDMODE_INFO;


typedef struct _SPILEDS_SEQUENCE_ {
	CUSTOM_LEDMODE_INFO  modes_table[MAX_CUSTOMMODE_NUM];
	u8 list_length;
}SPILEDS_SEQUENCE;
extern CUSTOM_LEDMODE_INFO  custom_spiledmode_info;


void spiled_customer_fademode_set(void*a);
#endif

extern RGBLED_HANDLE rgb_led;
extern _SPI_LED_CONTROL_ spiLedControl;
void spi_led_pwm_on_off(u8 onoff_flag);
void spileds_color_update(u8 r, u8 g, u8 b);
u8 get_whether_speedrhythm(void);

void rgbled_all_update(u8 r, u8 g, u8 b);
int rgbled_status_process(u8 ledmode);
void regbled_mode_display_int(void);
//void spiLedCmdProcess(u8* CmdData, u8 datalen);
u16 spiLedCmdProcess(u16  Cmd,u8* CmdData,u8 datalen);
void spiled_onoff_set(bool onoff);
bool  is_spi_led_music_mode(void);
void spi_led_set_fade(u8 cnt,u8 bright);
u8	get_mic_onoff(void);
bool  is_spi_led_on_off(void);

void usermode_switch_halfs_process(void);
u8 get_spi_musicled_fade_mode(void);
void user_spi_mus_led_mode_set(u8 index, u8 mode);
void user_spi_mus_led_bright_set(u8 index, u8 bright);
u8  get_spi_musicled_bright(void);
void new_MicAudio_spec_display(u8 senor_display_mode);
void spiLedMsgProccess(int Msg);
void spiLeds_spec_display(u32 spec_cur);
void spiLeds_spec_change_speed(u32 spec_cur);
void spiLeds_spec_change_color(void);
void spiled_usermode_set(u8 index) ;
 void spi_led_sync_color(u8 *data);
 void spi_led_tx_sync_info(void);
 void spi_led_rx_sync_info(u8 *data);
 void ah_led_sync(void);
 void spiled_color_set(u8 *data);
 void user_spiled_color_set(u8 r,u8 g, u8 b);
 void user_spiled_segment_color_set(uint32_t  *colors, u8 *ervery_segment_numer,u8 segment);
 void user_spiled_post_color_set(uint32_t  colors, u8 start_post,u8 number,u8 updata);
 void spiled_fademode_set(spiled_fademode_e  mode);

void spileds_init(void);
void sLedPortInt(void);
void spi_led_set_flash(u8 cnt);
void spi_led_set_fade(u8 cnt,u8 bright);
void power_on_dir_power();

void spiled_early_init_clear(void);
u8 get_spi_user_display_mode(void);
void user_spi_mus_led_mode_set(u8 index, u8 mode);
#else
u16 spiLedCmdProcess(u16  Cmd,u8* CmdData,u8 datalen);

int kws_auto_match_spi_led_action(int index,unsigned int key_word_hash_code);
#endif

#endif
