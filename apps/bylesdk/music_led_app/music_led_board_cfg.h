/*
原理图版本 U326D    V0 :    R=PA4;              B=PB5;             G=PC3;          W=PB1 ；  Y=PC5 ；   PC4=按键、红外(全部功能V0公版)
                                V1 :    R=PC4 ;             B=PC5 ;           G=PB5;              (LEDB) 带三级管
                               V2 :    R=PC4,PC3;       B=PB5,PB1;      G=PC5,PA4;      (LEDA) 不带三级管
                               V3 :    R=PC4,PC3;       B=PC5,PA4;      G=PB5,PB1;      (LEDB) 不带三级管
                               V4 :    R=PC5,PA4;       B=PC4,PC3;      G=PB5,PB1;      (LEDC) 不带三级管
                               V5 :    R=PA4;              B=PB5;             G=PC3;          W=PC4 ；  Y=PC5 ；   PB1=按键、红外、雷达检测(全部功能公版)
                               V5-B :    R=PA4;              G=PB5;             B=PC3;          W=PC4 ；  Y=PC5 ；   PB1=按键、红外、雷达检测(全部功能公版)
                               V6 :    灯头=PB5,   蜂鸣器=PB1;(公版灯头)
                               V7 :	W=PB1,PB5;  Y=PC4,PC5; LED 直驱150MA
                                V8 :   R=PB6; 			 B=PA3; 			G=PB4;			W=PC4 ；  Y=PC5 ；	 PA4=红外、    PB1=按键    DM=雷达检测	(全部功能公版)
                                V12 : R=PC4; 			 B=PC3; 			G=PB5;			 PB1=IR_RX	PC5 =IR_TX
                                V28 :    W=PC4 ；  Y=PC5 ；		 PB1=IR_RX	PB5 =IR_TX

原理图版本 U326E    V0 :    R=PA4;              B=PB5;             G=PC3;          W=PB1 ；  Y=PC5 ；   PC4=按键、红外(全部功能V0公版)
                               V1 :    R=PC4 ;             B=PC5 ;           G=PB5;             (LEDB) 带三级管
                               V2 :    R=PC4,PC3;       B=PB5,PB1;      G=PC5,PA4;      (LEDA) 不带三级管
                               V3 :    R=PC4,PC3;       B=PC5,PA4;      G=PB5,PB1;      (LEDB) 不带三级管
                               V4 :    R=PC5,PA4;       B=PC4,PC3;      G=PB5,PB1;      (LEDC) 不带三级管
                               V5 :    R=PB6;              B=PB5;             G=PB4;          W=PC4 ；  Y=PC5 ；   PA4=红外、    PB1=按键    DM=雷达检测  (全部功能公版)
                               V6 :    灯头=PB5,   蜂鸣器=PB1;(公版灯头)
                               V9 :   R=PB6; 			 B=PA3; 			G=PB4;			W=PC4 ；  Y=PC5 ；	 PA4=红外、    PB1=按键    DM=雷达检测	(全部功能公版)
                               V10 :   R=PB6; 			 B=PA3; 			G=PB4;			TX=PC4 ；  RX=PC5 ；	 PA4=红外、    PB1=按键    DM=雷达检测	(全部功能公版)
                               V11 :   R=PB6;			  B=PB7;			 G=PB4; 		       W=PC4 ；  Y=PC5 ；   PA4=IR_RX	PA3 =IR_TX      PB1=按键	 (全部功能公版)



原理图版本 U326X     V1 :    R=PB5 ;             B=PB3 ;                   G=PB1;             (LEDB)  带三级管     MIC_BIAS=PA2
                                 V2 :    R=PB5 ;             B=PB1 ;                   G=PB3;             (LEDA)  带三级管     MIC_BIAS=PA2
                                 V3 :    R=PB5 ;             B=PB1,PB3 ;            G=PA3,PC5;      (LEDA)  不带三级管  MIC_BIAS=3.3V-4,7K
                                 V4 :    R=PB5 ;             B= PA3,PC5;            G=PB1,PB3 ;     (LEDA)  不带三级管  MIC_BIAS=3.3V-4,7K
                                 V5 :    W=PB3 ；         Y=PB1 ；  MIC_BIAS=PA2
                                 V6 :    W=PB3 ；                          MIC_BIAS=PA2
硬件命名规则：


BY05_DX_RGB_V22
BY05 :硬件版本（USB 灯公版型号）   DX:  69D /69X           灯驱动类型 :1、RGB   2   、WY  3  、SPI       V22版本
RGB灯珠：1、 LED_B_02W（脚排列 B R G 0.2W）
                        2、 LED_B_05W（脚排列 B R G 0.5W）
                        3、 LED_B_02_05W（脚排列 B R G  兼容0.2 0.5W）
                        4、 LED_A_02W（脚排列 G R B 0.2W）



*/

/*******************************************************************************
 * yk :
 ******************************************************************************/
#ifdef US32D_WYRGB_V0

#define LED_R_PORT IO_PORTA_04
#define LED_G_PORT IO_PORTC_03
#define LED_B_PORT IO_PORTB_05
#define LED_W_PORT IO_PORTB_01 // IO_PORTC_04
#define LED_Y_PORT IO_PORTC_05

#endif

//------------------------------------------------------------------------------
#ifdef US32E_WYRGB_V11

/* RGB配置 */
//#define LED_RGB_PORT_EN			1
//#define PWM_RGB_HIGH_ON			1
//#define LED_RGB_PWM_FRE			20000
//#define LED_R_PORT 				IO_PORTB_06
//#define LED_G_PORT				IO_PORTB_04
//#define LED_B_PORT				IO_PORTB_07

/* WY配置 */
#define LED_W_PORT_EN			1
#define PWM_W_HIGH_ON			1
#define LED_W_PWM_FRE			20000
#define LED_W_PORT				IO_PORTC_04

#define LED_Y_PORT_EN 			1
#define PWM_Y_HIGH_ON 			1
#define LED_Y_PWM_FRE 			20000
#define LED_Y_PORT				IO_PORTC_05

/* WYRGB自定检测配置 */
#define AUTO_DET_WYRGB_IO		0 				// WYRGB自动识别
#define AC_DET_EN				0 				// AC交流检测切换开关
#define AC_DET_TYPE				AC_DET_LOW 		// AC检测方式
#define AC_DET_PORT				IO_PORTA_03 	// AC交流检测IO

/* 其他配置 */
#define WAKE_UP_LED_FLASH
//#define DISABLE_POWER_SWITCH
#define SAVE_ALL_COLOR
#define DC_POWER_ON_TO_WY
//#define POWER_ON_SAVE_ALL_COLOR
#define MAX_MIN_LIGHT_FLASH_LED
#define COLOR_TEMP_KEY_DISABLE_NIGHT_LIGHT	//无小夜灯

#endif

//------------------------------------------------------------------------------
#ifdef US32D_WY_V5
// #define POWER_ON_MAX_LIGHT  80
//  #define MAX_WY_PWM_PERCENT 65 //80
#define LED_W_PORT IO_PORTC_04
#define LED_Y_PORT IO_PORTC_05
#define DC_POWER_ON_TO_WY
#endif

//------------------------------------------------------------------------------
#ifdef US32D_RGB_V4
// #define POWER_ON_MAX_LIGHT  80
#define LED_R_PORT IO_PORTC_05
#define LED_G_PORT IO_PORTB_01
#define LED_B_PORT IO_PORTC_04
#define LED_RR_PORT IO_PORTA_04
#define LED_GG_PORT IO_PORTB_05
#define LED_BB_PORT IO_PORTC_03

#define LED_R_IO_DRIVER 1
#define LED_G_IO_DRIVER 1
#define LED_B_IO_DRIVER 1

#define LED_GG_IO_DRIVER 1
#define LED_BB_IO_DRIVER 1

#define PWM_RGB_HIGH_ON 0

#define LED_R_FOR_TIMER_PWM
#define LED_G_FOR_TIMER_PWM
#define LED_B_FOR_TIMER_PWM

#undef TCFG_LOWPOWER_VDDIOM_LEVEL
#define TCFG_LOWPOWER_VDDIOM_LEVEL VDDIOM_VOL_36V

#endif

//------------------------------------------------------------------------------
#ifdef US32D_RGB_V2
// #define POWER_ON_MAX_LIGHT  80
#define LED_R_PORT IO_PORTC_03
#define LED_G_PORT IO_PORTB_02
#define LED_B_PORT IO_PORTB_01
#define LED_R_FOR_TIMER_PWM
#define LED_G_FOR_TIMER_PWM
#define LED_B_FOR_TIMER_PWM
#endif

//------------------------------------------------------------------------------
#ifdef US32D_RGB_V1
// #define POWER_ON_MAX_LIGHT  80
#define LED_R_PORT IO_PORTC_03
#define LED_G_PORT IO_PORTB_01
#define LED_B_PORT IO_PORTB_02

#define LED_R_FOR_TIMER_PWM
#define LED_G_FOR_TIMER_PWM
#define LED_B_FOR_TIMER_PWM

#endif

//------------------------------------------------------------------------------
#ifdef US32E_RGB_V3
// #define POWER_ON_MAX_LIGHT  80

#define LED_R_PORT IO_PORTB_06
#define LED_G_PORT IO_PORTB_04
#define LED_B_PORT IO_PORTB_07

#define LED_RR_PORT IO_PORTB_05
#define LED_GG_PORT IO_PORTC_04
#define LED_BB_PORT IO_PORTC_05

#define LED_R_IO_DRIVER 1
#define LED_G_IO_DRIVER 1
#define LED_B_IO_DRIVER 1

#define LED_RR_IO_DRIVER 1
#define LED_GG_IO_DRIVER 1
#define LED_BB_IO_DRIVER 1

#define PWM_RGB_HIGH_ON 0

#define LED_R_FOR_TIMER_PWM
#define LED_G_FOR_TIMER_PWM
#define LED_B_FOR_TIMER_PWM

// #define MAX_R_PWM_PERCENT 100
// #define MAX_G_PWM_PERCENT 50//60
// #define MAX_B_PWM_PERCENT 50//60
#define LED_G_PORT_SET_HD0_VALUE 1 // BZ
#define LED_G_PORT_SET_HD1_VALUE 0

#define LED_B_PORT_SET_HD0_VALUE 1 // BZ
#define LED_B_PORT_SET_HD1_VALUE 0

#define LED_R_PORT_SET_HD0_VALUE 1 // BZ
#define LED_R_PORT_SET_HD1_VALUE 0 // 1

#define LED_RR_PORT_SET_HD0_VALUE 1 // BZ
#define LED_RR_PORT_SET_HD1_VALUE 0

#define LED_BB_PORT_SET_HD0_VALUE 0 // 0             //BZ
#define LED_BB_PORT_SET_HD1_VALUE 0

#define LED_GG_PORT_SET_HD0_VALUE 0 // 0             //BZ
#define LED_GG_PORT_SET_HD1_VALUE 0

#define MAX_MIN_LIGHT_FLASH_LED
#undef TCFG_LOWPOWER_VDDIOM_LEVEL
#define TCFG_LOWPOWER_VDDIOM_LEVEL VDDIOM_VOL_36V

#endif

//------------------------------------------------------------------------------
#ifdef US32D_RGB_V3
// #define POWER_ON_MAX_LIGHT  80

#define LED_R_PORT IO_PORTC_04
#define LED_G_PORT IO_PORTB_01
#define LED_B_PORT IO_PORTC_05

#define LED_RR_PORT IO_PORTC_03
#define LED_GG_PORT IO_PORTB_05
#define LED_BB_PORT IO_PORTA_04

#define LED_R_IO_DRIVER 1
#define LED_G_IO_DRIVER 1
#define LED_B_IO_DRIVER 1

#define LED_RR_IO_DRIVER 1
#define LED_GG_IO_DRIVER 1
#define LED_BB_IO_DRIVER 1

#define PWM_RGB_HIGH_ON 0

#define LED_R_FOR_TIMER_PWM
#define LED_G_FOR_TIMER_PWM
#define LED_B_FOR_TIMER_PWM

// #define MAX_R_PWM_PERCENT 100
// #define MAX_G_PWM_PERCENT 50//60
// #define MAX_B_PWM_PERCENT 50//60
#define LED_G_PORT_SET_HD0_VALUE 1 // BZ
#define LED_G_PORT_SET_HD1_VALUE 0

#define LED_B_PORT_SET_HD0_VALUE 1 // BZ
#define LED_B_PORT_SET_HD1_VALUE 0

#define LED_R_PORT_SET_HD0_VALUE 1 // BZ
#define LED_R_PORT_SET_HD1_VALUE 0 // 1

#define LED_RR_PORT_SET_HD0_VALUE 1 // BZ
#define LED_RR_PORT_SET_HD1_VALUE 0

#define LED_BB_PORT_SET_HD0_VALUE 0 // 0             //BZ
#define LED_BB_PORT_SET_HD1_VALUE 0

#define LED_GG_PORT_SET_HD0_VALUE 0 // 0             //BZ
#define LED_GG_PORT_SET_HD1_VALUE 0

#define MAX_MIN_LIGHT_FLASH_LED
#undef TCFG_LOWPOWER_VDDIOM_LEVEL
#define TCFG_LOWPOWER_VDDIOM_LEVEL VDDIOM_VOL_36V

#endif

//------------------------------------------------------------------------------
#ifdef US32D_WY_V7
#define LED_W_PORT_SET_HD0_VALUE 0
#define LED_W_PORT_SET_HD1_VALUE 1
#define LED_Y_PORT_SET_HD0_VALUE 0
#define LED_Y_PORT_SET_HD1_VALUE 1
#define LED_W1_PORT_SET_HD0_VALUE 0
#define LED_W1_PORT_SET_HD1_VALUE 1
#define LED_Y1_PORT_SET_HD0_VALUE 0
#define LED_Y1_PORT_SET_HD1_VALUE 1
#define PWM_W_HIGH_ON 0
#define PWM_Y_HIGH_ON 0

#define LED_W_PORT IO_PORTB_01  // IO_PORTB_02//IO_PORTB_01
#define LED_W_PORT1 IO_PORTB_05 // IO_PORTB_03//IO_PORTC_04

#define LED_Y_PORT IO_PORTC_04 //
#define LED_Y_PORT1 IO_PORTC_05

#define LED_W_IO_DRIVER 1
#define LED_Y_IO_DRIVER 1
#define LED_W1_IO_DRIVER 1
#define LED_Y1_IO_DRIVER 1

#define LEDW1_PWM_OUTPUT_CHANNEL 0
#define LEDW1_PWM_TIMER BL_TIMER3

#define LEDY1_PWM_OUTPUT_CHANNEL USE_OUTPUT_CHANNEL_0
#define LEDY1_PWM_TIMER BL_TIMER4

#define MAX_MIN_LIGHT_FLASH_LED
#define DC_POWER_ON_TO_WY
#undef TCFG_LOWPOWER_VDDIOM_LEVEL
#define TCFG_LOWPOWER_VDDIOM_LEVEL VDDIOM_VOL_36V
#endif

/*******************************************************************************
 * yk :
 ******************************************************************************/
#ifndef PWM_HIGH_ON
#define PWM_HIGH_ON 1
#endif

#ifndef PWM_W_HIGH_ON
#define PWM_W_HIGH_ON 1
#endif

#ifndef PWM_Y_HIGH_ON
#define PWM_Y_HIGH_ON 1
#endif

#ifndef PWM_RGB_HIGH_ON
#define PWM_RGB_HIGH_ON 1
#endif

#if PWM_HIGH_ON
#define PWM_ON 1
#define PWM_OFF 0
#else
#define PWM_ON 0
#define PWM_OFF 1
#endif

#if defined(LED_B_FOR_TIMER_PWM) || defined(LED_G_FOR_TIMER_PWM) || defined(LED_R_FOR_TIMER_PWM) || defined(LED_W_FOR_TIMER_PWM) || defined(LED_Y_FOR_TIMER_PWM)
#define USE_TIMER_FOR_PWM
#define PWM_TIMER BL_TIMER2
#define PWM_IRQ_TIME_IDX IRQ_TIME2_IDX

#ifdef LED_B_FOR_TIMER_PWM
#define LED_B_ON gpio_direction_output(LED_B_PORT, PWM_ON);
#define LED_B_OFF gpio_direction_output(LED_B_PORT, PWM_OFF);
#endif

#ifdef LED_R_FOR_TIMER_PWM
#define LED_R_ON gpio_direction_output(LED_R_PORT, PWM_ON);
#define LED_R_OFF gpio_direction_output(LED_R_PORT, PWM_OFF);
#endif

#ifdef LED_G_FOR_TIMER_PWM
#define LED_G_ON gpio_direction_output(LED_G_PORT, PWM_ON);
#define LED_G_OFF gpio_direction_output(LED_G_PORT, PWM_OFF);
#endif

#ifdef LED_BB_PORT
#define LED_BB_ON gpio_direction_output(LED_BB_PORT, PWM_ON);
#define LED_BB_OFF gpio_direction_output(LED_BB_PORT, PWM_OFF);
#endif

#ifdef LED_RR_PORT
#define LED_RR_ON gpio_direction_output(LED_RR_PORT, PWM_ON);
#define LED_RR_OFF gpio_direction_output(LED_RR_PORT, PWM_OFF);
#endif

#ifdef LED_GG_PORT
#define LED_GG_ON gpio_direction_output(LED_GG_PORT, PWM_ON);
#define LED_GG_OFF gpio_direction_output(LED_GG_PORT, PWM_OFF);
#endif

//    #ifdef LED_R_PORT
//  #define LED_R_ON		gpio_direction_output(LED_R_PORT,PWM_ON);
//  #define LED_R_OFF		 gpio_direction_output(LED_R_PORT,PWM_OFF);
//  #endif

#ifdef LED_W_FOR_TIMER_PWM
#define LED_W_ON gpio_direction_output(LED_W_PORT, PWM_ON);
#define LED_W_OFF gpio_direction_output(LED_W_PORT, PWM_OFF);

#ifdef LED_W_PORT1
#define LED_W1_ON gpio_direction_output(LED_W_PORT1, PWM_ON);
#define LED_W1_OFF gpio_direction_output(LED_W_PORT1, PWM_OFF);
#endif

#endif

#ifdef LED_Y_FOR_TIMER_PWM
#define LED_Y_ON gpio_direction_output(LED_Y_PORT, PWM_ON);
#define LED_Y_OFF gpio_direction_output(LED_Y_PORT, PWM_OFF);

#ifdef LED_Y_PORT1
#define LED_Y1_ON gpio_direction_output(LED_Y_PORT1, PWM_ON);
#define LED_Y1_OFF gpio_direction_output(LED_Y_PORT1, PWM_OFF);
#endif
#endif

#endif

//------------------------------------------------------------------------------
#if MUSIC_LED

#ifndef MAX_BRIGHT_VALUE
#define MAX_BRIGHT_VALUE 15
#endif

#ifndef MIN_BRIGHT
#define MIN_BRIGHT 1 // 255
#endif

#ifndef LITTLE_LIGHT_BRIGHT
#define LITTLE_LIGHT_BRIGHT 32
#endif

#ifndef AC_DET_EN
#define AC_DET_EN 0
#endif

#if AC_DET_EN
#define AC_DET_LOW 0
#define AC_DET_HIGH 1
#define AC_DET_50HZ 2
#ifndef AC_DET_TYPE
#define AC_DET_TYPE AC_DET_50HZ
#endif
#endif

#if LED_Y_PORT_EN == 0
#undef LED_Y_PORT
#endif

#if LED_W_PORT_EN == 0
#undef LED_W_PORT
#endif

#if LED_RGB_PORT_EN == 0
#undef LED_R_PORT
#undef LED_G_PORT
#undef LED_B_PORT
#endif

#if LED_RGB_PORT_EN
#define ENABLE_GET_MIC_ENERGY
#endif

#if defined(LED_R_PORT) || defined(LED_G_PORT) || defined(LED_B_PORT)
#else
#define DISABLE_RGB_LED
#endif

#ifdef LED_Y_PORT
#define ENABLE_YELLOW 1
#else
#define ENABLE_YELLOW 0
#endif

#ifndef KWS_CMD_AUTO_MATCH_ACTION_EN
#define KWS_CMD_AUTO_MATCH_ACTION_EN BYLE_KWS_ASR_EN // 自动配命令动作
#endif

#ifdef BYLE_kws_music_led
#define USB_RGB_LIGHT
// #define BYLE_kws_music_led
#define CHANGE_COLOR_REPEAT_CMD
#define MUSIC_MODE_NEED_REPEAT_CMD
#define COLOR_TEMP_KEY_DISABLE_NIGHT_LIGHT
//#define DISABLE_LED_ADJ_FADE			//yk：需要渐变，注释这个
#ifndef DISABLE_RGB_LED
#define ENABLE_GET_MIC_ENERGY
#endif
#endif

#endif

//------------------------------------------------------------------------------
#ifdef LED_GG_IO_DRIVER
#ifndef LED_GG_PORT_SET_HD0_VALUE
#define LED_GG_PORT_SET_HD0_VALUE 1
#endif
#ifndef LED_GG_PORT_SET_HD1_VALUE
#define LED_GG_PORT_SET_HD1_VALUE 1
#endif
#define LED_GG_IO_DRIVER_INT()                                \
    {                                                         \
        gpio_set_hd0(LED_GG_PORT, LED_GG_PORT_SET_HD0_VALUE); \
        gpio_set_hd(LED_GG_PORT, LED_GG_PORT_SET_HD1_VALUE);  \
        gpio_direction_output(LED_GG_PORT, PWM_OFF);          \
    }
// #define LED_GG_IO_DRIVER_INT()      { gpio_set_die(LED_GG_PORT,0);gpio_set_direction(LED_GG_PORT,0); gpio_direction_output(LED_GG_PORT,PWM_OFF); }
#endif

#ifdef LED_BB_IO_DRIVER
#ifndef LED_BB_PORT_SET_HD0_VALUE
#define LED_BB_PORT_SET_HD0_VALUE 1
#endif
#ifndef LED_BB_PORT_SET_HD1_VALUE
#define LED_BB_PORT_SET_HD1_VALUE 1
#endif
#define LED_BB_IO_DRIVER_INT()                                \
    {                                                         \
        gpio_set_hd0(LED_BB_PORT, LED_BB_PORT_SET_HD0_VALUE); \
        gpio_set_hd(LED_BB_PORT, LED_BB_PORT_SET_HD1_VALUE);  \
        gpio_direction_output(LED_BB_PORT, PWM_OFF);          \
    }
// #define LED_BB_IO_DRIVER_INT()      { gpio_set_die(LED_BB_PORT,0);gpio_set_direction(LED_BB_PORT,0); gpio_direction_output(LED_BB_PORT,PWM_OFF); }
#endif

#ifdef LED_RR_IO_DRIVER
#ifndef LED_RR_PORT_SET_HD0_VALUE
#define LED_RR_PORT_SET_HD0_VALUE 1
#endif
#ifndef LED_RR_PORT_SET_HD1_VALUE
#define LED_RR_PORT_SET_HD1_VALUE 1
#endif
#define LED_RR_IO_DRIVER_INT()                                \
    {                                                         \
        gpio_set_hd0(LED_RR_PORT, LED_RR_PORT_SET_HD0_VALUE); \
        gpio_set_hd(LED_RR_PORT, LED_RR_PORT_SET_HD1_VALUE);  \
        gpio_direction_output(LED_RR_PORT, PWM_OFF);          \
    }
#endif

#ifdef LED_R_IO_DRIVER
#ifndef LED_R_PORT_SET_HD0_VALUE
#define LED_R_PORT_SET_HD0_VALUE 1
#endif
#ifndef LED_R_PORT_SET_HD1_VALUE
#define LED_R_PORT_SET_HD1_VALUE 1
#endif
#define LED_R_IO_DRIVER_INT()                               \
    {                                                       \
        gpio_set_hd0(LED_R_PORT, LED_R_PORT_SET_HD0_VALUE); \
        gpio_set_hd(LED_R_PORT, LED_R_PORT_SET_HD1_VALUE);  \
        gpio_direction_output(LED_R_PORT, PWM_OFF);         \
    }
#endif

#ifdef LED_B_IO_DRIVER
#ifndef LED_B_PORT_SET_HD0_VALUE
#define LED_B_PORT_SET_HD0_VALUE 1
#endif
#ifndef LED_B_PORT_SET_HD1_VALUE
#define LED_B_PORT_SET_HD1_VALUE 1
#endif
#define LED_B_IO_DRIVER_INT()                               \
    {                                                       \
        gpio_set_hd0(LED_B_PORT, LED_B_PORT_SET_HD0_VALUE); \
        gpio_set_hd(LED_B_PORT, LED_B_PORT_SET_HD1_VALUE);  \
        gpio_direction_output(LED_B_PORT, PWM_OFF);         \
    }
#endif

#ifdef LED_G_IO_DRIVER
#ifndef LED_G_PORT_SET_HD0_VALUE
#define LED_G_PORT_SET_HD0_VALUE 1
#endif
#ifndef LED_G_PORT_SET_HD1_VALUE
#define LED_G_PORT_SET_HD1_VALUE 1
#endif
#define LED_G_IO_DRIVER_INT()                               \
    {                                                       \
        gpio_set_hd0(LED_G_PORT, LED_G_PORT_SET_HD0_VALUE); \
        gpio_set_hd(LED_G_PORT, LED_G_PORT_SET_HD1_VALUE);  \
        gpio_direction_output(LED_G_PORT, PWM_OFF);         \
    }
#endif

#ifdef LED_W_IO_DRIVER
#ifndef LED_W_PORT_SET_HD0_VALUE
#define LED_W_PORT_SET_HD0_VALUE 1
#endif
#ifndef LED_W_PORT_SET_HD1_VALUE
#define LED_W_PORT_SET_HD1_VALUE 1
#endif
#define LED_W_IO_DRIVER_INT()                               \
    {                                                       \
        gpio_set_hd0(LED_W_PORT, LED_W_PORT_SET_HD0_VALUE); \
        gpio_set_hd(LED_W_PORT, LED_W_PORT_SET_HD1_VALUE);  \
        gpio_direction_output(LED_W_PORT, PWM_OFF);         \
    }
#endif

#ifdef LED_W1_IO_DRIVER
#ifndef LED_W1_PORT_SET_HD0_VALUE
#define LED_W1_PORT_SET_HD0_VALUE 1
#endif
#ifndef LED_W1_PORT_SET_HD1_VALUE
#define LED_W1_PORT_SET_HD1_VALUE 1
#endif
#define LED_W1_IO_DRIVER_INT()                                \
    {                                                         \
        gpio_set_hd0(LED_W_PORT1, LED_W1_PORT_SET_HD0_VALUE); \
        gpio_set_hd(LED_W_PORT1, LED_W1_PORT_SET_HD1_VALUE);  \
        gpio_direction_output(LED_W_PORT1, PWM_OFF);          \
    }
#endif

#ifdef LED_Y_IO_DRIVER
#ifndef LED_Y_PORT_SET_HD0_VALUE
#define LED_Y_PORT_SET_HD0_VALUE 1
#endif
#ifndef LED_Y_PORT_SET_HD1_VALUE
#define LED_Y_PORT_SET_HD1_VALUE 1
#endif
#define LED_Y_IO_DRIVER_INT()                               \
    {                                                       \
        gpio_set_hd0(LED_Y_PORT, LED_Y_PORT_SET_HD0_VALUE); \
        gpio_set_hd(LED_Y_PORT, LED_Y_PORT_SET_HD1_VALUE);  \
        gpio_direction_output(LED_Y_PORT, PWM_OFF);         \
    }
#endif

#ifdef LED_Y1_IO_DRIVER
#ifndef LED_Y1_PORT_SET_HD0_VALUE
#define LED_Y1_PORT_SET_HD0_VALUE 1
#endif
#ifndef LED_Y1_PORT_SET_HD1_VALUE
#define LED_Y1_PORT_SET_HD1_VALUE 1
#endif
#define LED_Y1_IO_DRIVER_INT()                                \
    {                                                         \
        gpio_set_hd0(LED_Y_PORT1, LED_Y1_PORT_SET_HD0_VALUE); \
        gpio_set_hd(LED_Y_PORT1, LED_Y1_PORT_SET_HD1_VALUE);  \
        gpio_direction_output(LED_Y_PORT1, PWM_OFF);          \
    }
#endif

#define AC_ZERO_DET_PORT GPIOB //  GPIOA
#define AC_ZERO_DET_PIN GPIOB4 //	GPIOA10
#define AC_ZERO_DET_PIN_INIT() nspGpioInit(AC_ZERO_DET_PORT, AC_ZERO_DET_PIN, GPIO_MODE_IN_PU_NO_DS)
#define GET_AC_ZERO_DET_STATUS() (GpioGetReg(AC_ZERO_DET_PORT) & AC_ZERO_DET_PIN)
