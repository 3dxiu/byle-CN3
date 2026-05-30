


#ifndef BLE_CMD_LIB_H
#define BLE_CMD_LIB_H




#define SLAVE_NEXT_MODE				0X0101
#define SLAVE_SELECT_MODE			0X0102
#define SLAVE_GET_MODE              0X0103
#define SLAVE_GET_DEVICE_LINK       0X0104
#define SLAVE_SELECT_MODE_PENDING	0X0105
#define SLAVE_GET_VALID_FOLDER_SUM  0X0201
#define SLAVE_GET_FILE_SUM          0X0202
#define SLAVE_GET_FOLDER_INFO       0X0203
#define SLAVE_GET_FILE_INFO         0X0204
#define SLAVE_PLAY                  0X0301
#define SLAVE_PAUSE                 0X0302
#define SLAVE_STOP                  0X0303
#define SLAVE_NEXT                  0X0304
#define SLAVE_PRE                   0X0305
#define SLAVE_PLAY_PAUSE            0X0306
#define SLAVE_FF                    0X0307
#define SLAVE_FB                    0X0308
#define SLAVE_STOP_FF_FB            0X0309
#define SLAVE_SEEK_PLAY_TIME        0X030A
#define SLAVE_NEXT_FOLDER        	0X030B
#define SLAVE_PRE_FOLDER        	0X030C
#define SLAVE_SELECT_SONG        	0X030D
#define SLAVE_DIR_SELECT_SONG       0X030E
#define SLAVE_GET_PLAY_STATUS       0X0320
#define SLAVE_GET_SONG_INFO         0X0321
#define SLAVE_SET_REPEAT_MODE       0X0322
#define SLAVE_GET_REPEAT_MODE       0X0323
#define SLAVE_ENABLE_FOLDER         0X0324
#define SLAVE_DISABLE_FOLDER        0X0325
#define SLAVE_GET_TITLE             0X0330
#define SLAVE_GET_ARTIST            0X0331
#define SLAVE_GET_ALBUM             0X0332
#define SLAVE_GET_COMMENT           0X0333
#define SLAVE_GET_YEAR              0X0334

#define SLAVE_GET_INC_SONG_INFO         0X0335
#define SLAVE_MUSIC_PLAY_COMPLAETE         0X0336





#define SLAVE_VOLADD                0X0401
#define SLAVE_VOLSUB                0X0402
#define SLAVE_SET_VOL               0X0403
#define SLAVE_GET_VOL               0X0404
#define SLAVE_SET_EQ                0X0405
#define SLAVE_GET_EQ                0X0406
#define SLAVE_MUTE                  0X0407
#define SLAVE_UNMUTE                0X0408
#define SLAVE_SET_EQ_80HZ            0X040C
#define SLAVE_SET_EQ_200HZ            0X040D
#define SLAVE_SET_EQ_500HZ            0X040E
#define SLAVE_SET_EQ_2KHZ            0X040F
#define SLAVE_SET_EQ_8KHZ            0X0410
#define SLAVE_GET_EQ_POINT            0X0414




#define SLAVE_SET_GUTAR_VOL            0X0411
#define SLAVE_GET_GUTAR_VOL            0X0412

#define SLAVE_SET_BASS_GAIN            0X0421
#define SLAVE_GET_BASS_GAIN            0X0422

#define SLAVE_SET_TREBLE_GAIN            0X0423
#define SLAVE_GET_TREBLE_GAIN            0X0424

#define SLAVE_GET_SOUND_SETING            0X0425
#define SLAVE_GET_MIC_SETING            0X0426

#define SLAVE_SET_MIC_FIRST_SETING            0X0427
#define SLAVE_SET_MIC_DSP_MODE                0X0428
#define SLAVE_GET_MIC_DSP_MODE                0X0429

#define SLAVE_SET_MIC_BASS_GAIN            0X042C
#define SLAVE_SET_MIC_TREBLE_GAIN            0X042D



#define SLAVE_DC_BLOCKER_SWITCH                 0X0430
#define SLAVE_NOISE_GATE_SWITCH                  0X0431
#define SLAVE_SW_NOISE_GATE_SWITCH            0X0432
#define SLAVE_FREQ_SHIFT_SWITCH                  0X0433
#define SLAVE_HOWLING_MODE_SWITCH           0X0434
#define SLAVE_ECHO_SWITCH                           0X0435
#define SLAVE_REVERB_SWITCH                        0X0436
#define SLAVE_PITCH_SHIFT_SWITCH                0X0437
#define SLAVE_VOICE_CHANGER_SWITCH          0X0438

#define SLAVE_MIC_EFFECT_SWITCH                 0X0439// 0 ,1
#define SLAVE_MIC_ON_OFF_SWITCH                 0X043A// 0 ,1
#define SLAVE_REVERB_DRY_WET_VALUE           0X043E//+  0--200
#define SLAVE_VOICE_CHANGER_PITCH_MODE           0X043F// 0---3


#define SLAVE_THREE_D_SWITCH                      0X0439




#define  SLAVE_SET_VOCAL_CUT        0X0450
#define SLAVE_GET_MIC_ADC_LEVEL            0X0451
#define SLAVE_GET_MIC_VERSION        0X0452
#define SLAVE_SET_MUSIC_VOCAL_CUT        0X0453

#define SLAVE_GET_DAC_ENERGY_VAULE          0X0454


#define SLAVE_SET_LINEIN_CHANNEL    		0X0460
#define SLAVE_SET_LINEIN_GAIN       		0X0461

#define SLAVE_DISABLE_MIC           		0X0463
#define SLAVE_GET_LINEIN_GAIN       		0X0464
#define SLAVE_SET_MIC_RECORD                0X0465
#define SLAVE_SET_3D                        0X0466
#define SLAVE_SET_VB                        0X0467
#define SLAVE_SET_SAMPLE_RATE       		0X0468
#define SLAVE_SET_ALL_DU161_DATA       		0X0470
#define SLAVE_SET_EQ_EqStyleConfigure      		0X0471
#define SLAVE_SET_POINT_EQ_EqStyleConfigure      		0X0472




#define SLAVE_SET_TIME              0X0501
#define SLAVE_GET_TIME              0X0502
#define SLAVE_SET_ALARM_TIME        0X0503
#define SLAVE_GET_ALARM_TIME        0X0504
#define SLAVE_ENABLE_ALARM			0x0505
#define SLAVE_DISABLE_ALARM			0x0506

#define SLAVE_SET_ALARM2_TIME        0X0507
#define SLAVE_GET_ALARM2_TIME        0X0508
#define SLAVE_ENABLE_ALARM2			0x0509
#define SLAVE_DISABLE_ALARM2			0x050A



#define SLAVE_SET_ALARM3_TIME        0X050B
#define SLAVE_GET_ALARM3_TIME        0X050C
#define SLAVE_ENABLE_ALARM3	  0x050D
#define SLAVE_DISABLE_ALARM3	 0x050E

#define SLAVE_GET_ALARM_STATUS      0X0507
#define SLAVE_GET_ALARM_FLAG		0x0508
#define SLAVE_GET_MONTH_DAYS        0X0510
#define SLAVE_SOLAR_TO_LUNAR        0X0511
#define SLAVE_GET_HEAVENLY_STEM     0X0512
#define SLAVE_GET_EARTHLY_BRANCH    0X0513

#define SLAVE_SET_LED_ON_TIME        0X0514
#define SLAVE_SET_LED_OFF_TIME        0X0515
#define SLAVE_ENABLE_LED_ON_TIME			0x0516
#define SLAVE_DISABLE_LED_ON_TIME			0x0517
#define SLAVE_GET_LED_TIME			0x0523
#define SLAVE_SET_MUISIC_ON_TIME        0X0518
#define SLAVE_SET_MUISIC_OFF_TIME        0X0519
#define SLAVE_ENABLE_MUISIC_ON_TIME			0x0520
#define SLAVE_DISABLE_MUISIC_ON_TIME			0x0521
#define SLAVE_GET_MUISIC_TIME        0X0522

#define SLAVE_RETURN_MUSIC_ALARM_ON      0X0524
#define SLAVE_RETURN_MUSIC_ALARM_OFF      0X0525

#define SLAVE_ENABLE_MUISIC_OFF_TIME			0x0526
#define SLAVE_DISABLE_MUISIC_OFF_TIME			0x0527

#define SLAVE_ENABLE_LED_OFF_TIME			0x0528
#define SLAVE_DISABLE_LED_OFF_TIME			0x0529



#define SLAVE_SET_FAN_ON_TIME        0X0530
#define SLAVE_SET_FAN_OFF_TIME        0X0531
#define SLAVE_ENABLE_FAN_ON_TIME			0x0532
#define SLAVE_DISABLE_FAN_ON_TIME			0x0533
#define SLAVE_ENABLE_FAN_OFF_TIME			0x0534
#define SLAVE_DISABLE_FAN_OFF_TIME			0x0535
#define SLAVE_GET_FAN_TIME        0X0536
#define SLAVE_SET_AC_ON_TIME        0X0540
#define SLAVE_SET_AC_OFF_TIME        0X0541
#define SLAVE_ENABLE_AC_ON_TIME			0x0542
#define SLAVE_DISABLE_AC_ON_TIME			0x0543
#define SLAVE_ENABLE_AC_OFF_TIME			0x0544
#define SLAVE_DISABLE_AC_OFF_TIME			0x0545
#define SLAVE_GET_AC_TIME        0X0546

#define SLAVE_GET_ALL_SET_TIME        0X05A0
#define SLAVE_SET_ALL_SET_TIME        0X05A1


#define SLAVE_SET_GPIO_REG          0X0601
#define SLAVE_GET_GPIO_REG          0X0602
#define SLAVE_SET_GPIO_REG_BIT      0X0603
#define SLAVE_CLR_GPIO_REG_BIT      0X0604
#define SLAVE_ENABLE_ADC_CHANNEL    0X0701
#define SLAVE_DISABLE_ADC_CHANNEL   0X0702
#define SLAVE_GET_ADC_CHANNEL_VALUE 0X0703
#define SLAVE_GET_VIN_VOLTAGE       0X0704
#define SLAVE_PWM_CONFIG_CHANNEL    0X0801
#define SLAVE_ENABLE_PWM_CHANNEL    0X0802
#define SLAVE_DISABLE_PWM_CHANNEL   0X0803





#define SLAVE_LED_YELLOW    0X0818
#define SLAVE_LED_BRIGHT    0X0801
#define SLAVE_LED_COLOR    0X0802
#define SLAVE_LED_MUSIC_FLASH    0X0803
#define SLAVE_LED_FLASH    0X0804
#define SLAVE_LED_ON_OFF    0X0805
#define SLAVE_GET_LED_STATUS    0X0815
#define SLAVE_MULIT_LED_STATUS    0X0816
#define SLAVE_WY_LED_STATUS    0X0817
#define SLAVE_SET_LED_STATUS    0X0818
#define SLAVE_LEDS_MODE_AUTOSWITCH 0X0830
#define SLAVE_LEDS_MODE_AUTOSWITCH_OFF 0X0831

#define SLAVE_LED_FADE    0X0806
#define SLAVE_LED_COOL_WARM_TEMPERATURE   0X0807
#define SLAVE_LED_COLOR_TEMPERATURE            0X0808
#define SLAVE_LED_COLOR_TEMPERATURE_MODE   0X0809
#define SLAVE_LED_NUNBER_SET       0X080A
#define SLAVE_LED_WHITE_COLOR_SET       0X080B
#define SLAVE_LED_Music_sensitivity       0X080C
#define SLAVE_LED_ALL_SYNC     0X0820




#define SLAVE_PROJECTOR_LED_COUNTDOWN 0X0850
//本地mic音乐律动(可下发可上报)
//备注:利用本地mic采集声音，实现灯光跟随音乐节奏有规律的跳动??
#define SLAVE_PROJECTOR_LED_MIC_MUSIC_DATA 0X0851
//激光开??可下发可上报)
//备注:
#define SLAVE_PROJECTOR_LED_LASER_SWITCH 0X0852
//激光模??
#define SLAVE_PROJECTOR_LED_LASER_STATE 0X0853
//马达开??可下发可上报)
//备注:
#define SLAVE_PROJECTOR_LED_MOTOR_SWITCH 0X0854
//马达速度(可下发可上报)
//备注:
#define SLAVE_PROJECTOR_LED_MOTOR_SPEED 0X0855
//白光开??可下发可上报)


//备注:
#define SLAVE_PROJECTOR_LED_WHITE_SWITCH 0X0856
//激光工作状??可下发可上报)
//备注:设置一个或多个激光灯的工作状态。客户可根据自身硬件产品的实际配置对枚举值进行增删，app控制界面会根据枚举值的数量自动适配展示相应数量的选项。枚举值数量支??-4个??
#define DSLAVE_PROJECTOR_LED_LASER_STATE 0X0857
//情景模式(可下发可上报)
//备注:实现静态或动态的灯光变化情景效果??
#define SLAVE_PROJECTOR_LED_STAR_SCENE_DATA   0X0858

#define SLAVE_PROJECTOR_LED_LASER_BRIGHT  0X0859

#define SLAVE_GET_PROJECTOR_LED_STATUS    0X085C

#define SLAVE_PROJECTOR_W_LED_BRIGHT 0X085D
#define SLAVE_PROJECTOR_W_LED_STATE 0X085E
#define SLAVE_PROJECTOR_W_LED_SPEED  0X085F
#define SLAVE_PROJECTOR_SCENE_W_LED_BRIGHT 0X0870

#define SLAVE_PROJECTOR_RGB_LED_BRIGHT 0X0860
#define SLAVE_PROJECTOR_RGB_LED_STATE 0X0861
#define SLAVE_PROJECTOR_RGB_LED_SPEED  0X0862

#define SLAVE_PROJECTOR_LED_LASER_SPEED 0X0863
#define SLAVE_PROJECTOR_ALL_ON_OFF   0X0864

#define SLAVE_SET_WAKEUP_MODE       0X0901
#define SLAVE_GOTO_DEEP_SLEEP       0X0902
#define HEATER_CMD_ON   			0x1000
#define HEATER_CMD_OFF  			0x1001
#define MASSOR_CMD_ON               0x1002
#define MASSOR_CMD_OFF              0x1003
#define MASSOR_CMD_MODE             0x1004
#define HEATER_CMD_TEMPERATURE      0x1005
#define SYSTEM_CMD_ONOFF            0x1006
#define SYS_STATUS                  0x1007
#define GET_STATUS                  0x1008
#define SLAVE_SET_RADIO_PARAM        0X0A01
#define SLAVE_SAVE_STATION        0X0A02
#define SLAVE_NEXT_STEP        0X0A03
#define SLAVE_PREV_STEP        0X0A04
#define SLAVE_NEXT_STATION        0X0A05
#define SLAVE_PREV_STATION        0X0A06


#define SLAVE_AUTO_SCAN        0X0A07
#define SLAVE_NEXT_SEEK        0X0A08
#define SLAVE_PREV_SEEK        0X0A09
#define SLAVE_SET_RADIO_FREQ        0X0A0A
#define SLAVE_GET_RADIO_FREQ        0X0A0E
#define SLAVE_GET_RADIO_CHANNLE_NUNBER       0X0A0F
#define SLAVE_SET_MONO_MODE        0X0A0B
#define SLAVE_GET_CUR_STATUS       0X0A0C

#define SLAVE_GET_STORED_STATION      0X0A0D

#define SLAVE_SET_STORED_STATION      0X0A10

#define SLAVE_ENABLE_VIRTUAL_BASS   0X7001
#define SLAVE_DISABLE_VIRTUAL_BASS  0X7002

#define SLAVE_GET_RADIO_SEEK_STATUS      0X0A11
#define SLAVE_SAVE_RADIO_CHANNLE_FRE       0X0A12




#define SLAVE_ENABLE_VIRTUAL_BASS   0X7001
#define SLAVE_DISABLE_VIRTUAL_BASS  0X7002

#define SLAVE_GET_VERSION        0X0B01
#define  SLAVE_GET_FM_ONLINE        0X0B02
#define  SLAVE_SET_BT_NAME        0X0B03
#define  SLAVE_SET_BT_PASS        0X0B04
#define  SLAVE_SET_BT_RESET        0X0B05
#define SLAVE_SELECT_MODE_OK		0X0B06
#define    SLAVE_SET_CMD_PASS      0x0B07
#define  SLAVE_GET_MIC_ONLINE        0X0B08
#define  SLAVE_GET_GUITA_ONLINE        0X0B09
#define  SLAVE_GET_ONLINE_DECIVE        0X0B0A
#define  SLAVE_GET_Software_Compiled_Time        0X0B0B
#define  SLAVE_GET_BT_STATUS_CONNET         0X0B0C
#define  SLAVE_SET_BT_DISCONNET         0X0B0D
#define  SLAVE_SET_ONLINE_DECIVE        0X0B0E
#define  SLAVE_SET_CHIP_POWER_OFF        0X0B0F
#define   SLAVE_GET_BT_ADD        0X0B10
#define   SLAVE_SET_BT_ADD        0X0B11
#define SLAVE_SET_STAND_BY              0X0B12

#define SLAVE_SET_RECORD              0X0B13
#define SLAVE_SET_CALL_WITH_NUMBER             0X0B14
#define SLAVE_SET_REMODE_CONTROL             0X0B15

#define  SLAVE_GET_BLE_ADDR        0X0B20
#define  SLAVE_SET_CUR_CON_BLE_ADDR        0X0B21
#define SLAVE_USER_KEY_EVENT    0X0B22
#define  SLAVE_SET_BLE_IR_CLEAR_PARI         0X0B23
#define  SLAVE_GET_PHONE_BT_ADDR        0X0B24

#define  SLAVE_SET_PLAY_TONE        0X0B25
#define  SLAVE_RET_PLAY_TONE_END        0X0B26
#define  SLAVE_UINSOUND_CMD        0X0B27
#define SLAVE_battery_value             0X0B28

#define SLAVE_GET_USER_ID             0X0B29








#define SLAVE_SET_SPI_LEDS_MODE			0X0E20
#define SLAVE_SET_SPI_LEDS_BRIGHTNESS	0X0E21
#define SLAVE_SET_SPI_LEDS_REFLASHSPEED		0X0E22

#define SLAVE_GET_SPI_LEDS_STATUS		0X0E23

#define SLAVE_SPI_LEDS_MODE_AUTOSWITCH 0X0E24
#define SLAVE_SPI_LEDS_SPECIFY_MODE_AUTOSWITCH 0X0E25



#define SLAVE_SPI_LEDS_SPEED_RHYTHM     0X0E26
#define SLAVE_SPI_LEDS_NUMBERS_RHYTHM   0X0E27
#define SLAVE_SPI_LEDS_FREQUENCY_RHYTHM 0X0E28
#define SLAVE_SPI_LEDS_REVERSE_ONOFF	0X0E29
#define SLAVE_SPI_LEDS_SYNC     0X0E2A

#define SLAVE_SPI_LEDS_SPECIFY_MODE_AUTOSWITCH_OFF 0X0E30

#define SLAVE_SPI_LEDS_USER_MODE_AUTOSWITCH 0x0E31
#define SLAVE_GET_CUSTOM_LED_INFO	0x0E32

#define SLAVE_SET_CUSTOM_LED_INFO	0x0E33

#define SLAVE_GET_DEFAULT_LED_INFO	0x0E34

#define SLAVE_DELETE_INDEX_LED_INFO	0x0E35

#define SLAVE_MODIFY_RGB_LED_INFO		0x0E36

#define SLAVE_MODIFY_BRIGHT_LED_INFO	0x0E37

#define SLAVE_MODIFY_SPEED_LED_INFO	0x0E38

#define SLAVE_MODIFY_FLOW_WAY_LED_INFO  0x0E39

#define SLAVE_SPI_LEDS_CUSTOM_ID_FADE 		0X0E3A

#define SLAVE_GET_CUSTOMLIST_MAX_NUM 		0X0E3B

#define SLAVE_SPI_LEDS_RHYTHM_SET 		0X0E3C



#define SLAVE_SET_AUDIO_PCM_START		  0X0F00
#define SLAVE_SET_AUDIO_PCM_STOP            0X0F01
#define SLAVE_SET_USER_START		  0X0F02
#define SLAVE_SET_USER_STOP		  0X0F03

#define SLAVE_SET_AUDIO_OPUS_START	    0X0F05
#define SLAVE_SET_AUDIO_OPUS_STOP              0X0F06




//#define APP_CODE_VERSION        0X0553

#define APP_CODE_VERSION        0X0217  //


#define APP_CODE_NEW_VERSION        0X0219



#define SLAVE_FAN_MOTOR_ON_OFF           0X2001
#define SLAVE_FAN_MOTOR_SPEED            0X2002
#define SLAVE_FAN_MOTOR_DIR                 0X2003
#define SLAVE_FAN_MOTOR_MODE             0X2004
#define SLAVE_FAN_MOTOR_COUNTDOWN 0X2005
#define SLAVE_GET_FAN_MOTOR_STATUS 0X2006
#define SLAVE_FAN_FanSwing_on_off            0X2007









#define SLAVE_SET_AUDIO_SAMPLE_RATE        	0X2020
#define SLAVE_SET_TO_TALK_START       	0X2021
#define SLAVE_SET_TO_TALK_END      	0X2022
#define SLAVE_GET_PREV_FRAME       	0X2023



#define SLAVE_BYUNI_SWITCH_ONOFF_SET       	0X2100
#define SLAVE_BYUNI_SWITCH_NAME_SET       	0X2102
#define SLAVE_BYUNI_SWITCH_SLEEP_SET       	0X2103
#define SLAVE_BYUNI_SWITCH_POWER_ON_OFF_SET       	0X2104


#define SLAVE_BYUNI_SWITCH_ON_TIMER_SET       	0X2105
#define SLAVE_BYUNI_SWITCH_ON_TIMER_GET       	0X2106
#define SLAVE_BYUNI_SWITCH_OFF_TIMER_SET       	0X2107
#define SLAVE_BYUNI_SWITCH_OFF_TIMER_GET       	0X2108

#define SLAVE_GET_BYUNI_SWITCH_STATUS 0X2109
#define SLAVE_GET_BYUNI_SWITCH_NAME_LIST       	0X2110
#define SLAVE_GET_BYUNI_SWITCH_DEFAULT_CMD_NAME_LIST       	0X2111

#define SLAVE_GET_BYUNI_SWITCH_DEFAULT_CMD_NAME_NEXT_LIST      	0X2112
#define SLAVE_BYUNI_SWITCH_CHANGE_COLOR       	0X2113


#define SLAVE_BYUNI_UPDATA_START      	0X2120
#define SLAVE_BYUNI_UPDATA_GRAMMAR_START      	0X2120
#define SLAVE_BYUNI_UPDATA_GET_GRAMMAR_DATA      	0X2121
#define SLAVE_BYUNI_UPDATA_GRAMMAR_RESULT     	0X2123
#define SLAVE_BYUNI_UPDATA_GRAMMAR_END     	0X2122

#define SLAVE_BYUNI_UPDATA_HASH_DATA      	0X2124

#define SLAVE_BYUNI_UPDATA_FINISH      	0X2125

#define SLAVE_BYUNI_GET_HASH_DATA      	0X2126


#define SLAVE_BYUNI_SET_WAKEUP_NAME     	0X2127
#define SLAVE_BYUNI_GET_WAKEUP_NAME     	0X2128

#define SLAVE_BYUNI_SET_WAKEUP_CMD_NAME     	0X2129
#define SLAVE_BYUNI_GET_WAKEUP_CMD_NAME     	0X212A

#define SLAVE_BYUNI_SET_CMD_NAME     	0X212B
#define SLAVE_BYUNI_GET_CMD_NAME     	0X212C
#define SLAVE_BYUNI_SET_NEXT_CMD_NAME     	0X212D
#define SLAVE_BYUNI_GET_NEXT_CMD_NAME     	0X212E


#define SLAVE_BYUNI_GET_APP_KEY     	0X2130


 #define SLAVE_AC_ON_OFF           0X2201
#define SLAVE_AC_TEMP            0X2202
#define SLAVE_AC_MODE                 0X2203
#define SLAVE_AC_WIND_SPEED             0X2204
#define SLAVE_AC_WIND_UD_MODE          0X2205
#define SLAVE_AC_WIND_LR_MODE          0X2206

#define SLAVE_AC_BRAND_SET                      0X2207
#define SLAVE_AC_MATCH            0X2208
#define SLAVE_FAN_MATCH            0X2209
#define SLAVE_AC_DEFAULT       0X220A
 
#define SLAVE_AC_POWER_OFF_TIMER    0X220B
#define SLAVE_AC_POWER_ON_TIMER    0X220C

#define SLAVE_AC_GET_STATUS    0X220D

#define   SLAVE_USER_KWS_INDEX_CMD               0XFD01
#define   SLAVE_USER_KWS_TONE_CMD                 0XFD02
#define   SLAVE_USER_KWS_SET_ASR_TIMEOUT_CMD   0XFD03

#define   SLAVE_USER_KWS_SET_AEC_EN             0XFD04
#define   SLAVE_USER_KWS_GET_AEC_EN             0XFD05
#define   SLAVE_USER_KWS_ASR_TIMEOUT_CMD   0XFD06

#ifndef SLAVE_SET_LED_DISPLAY_BUF
#define  SLAVE_SET_LED_DISPLAY_BUF        0XFD20
#endif
#define  SLAVE_SET_LED_DISPLAY_TEXT       0X2400 
#define  SLAVE_SET_LED_DISPLAY_RAM        0X2401 //  
#define  SLAVE_SET_LED_DISPLAY_SETING        0X2402 //  
#define  SLAVE_GET_LED_DISPLAY_SETING        0X2403 //  
#define  SLAVE_GET_LED_PANEL_INFO        0X2405// 
#define  SLAVE_SET_LED_CLEAR_DISPLAY        0X2406// 
#define  SLAVE_SET_LED_SPECTRUM_DISPLAY        0X2407// 
#define  SLAVE_SET_LED_DISPLAY_MODE        0X2408// 
#define  SLAVE_SET_LYRICS_MASK_OFFSET        0X2409// 
#define  SLAVE_SET_LED_DISPLAY_SPECTRUM           0X240A// 

#define   SLAVE_BYLE_TTS_CMD                 0X2301
#define   SLAVE_BYLE_SET_TTS_ROLE_CMD                 0X2302
#define   SLAVE_BYLE_SET_TTS_CODE_CMD                 0X2303
#define   SLAVE_BYLE_SET_TTS_LANGUAGE_CMD                 0X2304
#define   SLAVE_BYLE_SET_TTS_SPEED_CMD                 0X2305
#define   SLAVE_BYLE_GET_TTS_SETING                 0X2306
#define   SLAVE_USER_MSG             0XFDF5
#define  SLAVE_SET_AI_AUDIO_START	       0x2600
#define  SLAVE_SET_AI_AUDIO_STOP	       0x2601
#define  SLAVE_GET_AI_AUDIO_FRAME            0x2602
#define  SLAVE_SET_AI_AUDIO_ENC_FMT        0x2603
#define  SLAVE_GET_AI_AUDIO_ENC_FMT        0x2604
#define  SLAVE_GET_AI_AUDIO_STATUS          0x2605
#define  SLAVE_SET_AI_AUDIO_RX_OPEN        0x2606
#define  SLAVE_SET_AI_AUDIO_RX_CLOSE       0x2607
#define  SLAVE_SET_AI_AUDIO_RX_EN          0x2608
#define  SLAVE_GET_AI_AUDIO_RX_STATUS      0x2609
#define  SLAVE_SET_AI_AUDIO_TX_OPEN        0x260A
#define  SLAVE_SET_AI_AUDIO_TX_CLOSE       0x260B
#define  SLAVE_SET_AI_AUDIO_TX_EN          0x260C
#define  SLAVE_GET_AI_AUDIO_TX_STATUS      0x260d
#define  SLAVE_SET_AI_AUDIO_TX2_OPEN       0x260e
#define  SLAVE_SET_AI_AUDIO_TX2_CLOSE      0x260f
#define  SLAVE_SET_AI_AUDIO_TX2_EN         0x2610
#define  SLAVE_GET_AI_AUDIO_TX2_STATUS     0x2611

#define  SLAVE_SET_RADAR_RARM         0X2500
#define  SLAVE_GET_RADAR_RARM         0X2501

#define  SLAVE_SET_RADAR_RANG        0X2502  //感应距离：默认5m (m) 参考值2~6m
#define  SLAVE_SET_RADAR_MODE        0X2503
#define  SLAVE_SET_RADAR_FREQ        0X2504
#define  SLAVE_SET_RADAR_VELOCITY_MM        0X2505  // 检测速度
#define  SLAVE_SET_RADAR_VELOCITY_RESOL        0X2506


#define  SLAVE_GET_RADAR_VERSION         0X2510 //版本信息：v1.0.0_20240801
#define  SLAVE_SET_RADAR_TRIG_DELAY_TIME           0X2511// 触发延迟时间：默认1秒（秒）参考值1~5秒
#define  SLAVE_SET_RADAR_NOBODY_DELAY_TIME           0X2512//无人延迟时间：默认30分钟 （min）参考值至少30分钟 （建议30~60分钟）
#define  SLAVE_SET_RADAR_SENSOR_SNR           0X2513 //感应灵敏度：默认中 （低 0 中1 高2）
#if TCFG_APP_LINEIN_EN
#define APP_LINEIN_EN  BIT(0)
#else
#define APP_LINEIN_EN  0
#endif

#if 0//TCFG_FM_ENABLE
#define APP_FM_EN       BIT(1)
#else
#define APP_FM_EN       0
#endif

#if TCFG_UDISK_ENABLE
#define APP_USB_EN    BIT(2)
#else
#define APP_USB_EN     0
#endif

#if TCFG_SD0_ENABLE || TCFG_SD1_ENABLE
#define APP_SD_EN     BIT(3)
#else
#define APP_SD_EN     0
#endif

#if (TCFG_RTC_ENABLE || SW_RTC_CLK_EN)
#define APP_RTC_EN     BIT(4)
#else
#define APP_RTC_EN     0
#endif



#define RGB_EN   0
#define W_EN   0
#define Y_EN   0

#if  MUSIC_LED 
     #if LED_RGB_PORT_EN
     #undef RGB_EN
     #define RGB_EN  BIT(5)
     #endif

     #if LED_W_PORT_EN
     #undef W_EN   
     #define W_EN   BIT(6)
     #endif
 
     #if LED_Y_PORT_EN
     #undef Y_EN
     #define Y_EN	 BIT(7)
     #endif

#endif


#if  BYLE_COLORFUL_RGB_LED_EN
#undef RGB_EN
#define RGB_EN  BIT(5)
   #if S_LED_W_PORT_EN
  #undef W_EN   
  #define W_EN   BIT(6)
  #endif

    #if S_LED_Y_PORT_EN
    #undef Y_EN
    #define Y_EN   BIT(7)
    #endif
#endif


#define LIGHT_EN  RGB_EN|W_EN|Y_EN//

#if TCFG_MIC_EN
#define MIC_DSP_EN     BIT(8)
#define TCFG_MIC_EN 1
#else
#define MIC_DSP_EN    0
#define TCFG_MIC_EN 0
#endif

#ifdef OPT_EN
#define OPT_IN_EN     BIT(9)
#else
#define OPT_IN_EN    0
#endif

#ifdef MP5_EN
#define MP5_IN_EN     BIT(10)
#else
#define MP5_IN_EN    0
#endif

#ifdef  BAXI_FM
#define BAXI_FM_EN     BIT(11)
#else
#define BAXI_FM_EN    0
#endif

#ifdef SMART_SOUNDBOX_EN
#define AI_EN     BIT(12)
#else
#define AI_EN     0
#endif

#if (BYLE_COLORFUL_RGB_LED_EN ||defined(AEC_UART_SPI_LED))
#define SPILED_EN     BIT(13)
#else
#define SPILED_EN     0
#endif

#if BYLE_APP_ENABLE&&(BYLE_APP_TYPE==ILINK_APP)

#ifdef RGB_BELT
#define RGB_BELT_DISABLE BIT(14)
#else
#define RGB_BELT_DISABLE    0
#endif

#else
#ifdef RGB_BELT
#define RGB_BELT_DISABLE 0
#else
#define RGB_BELT_DISABLE     BIT(14)
#endif
#endif


#if (TCFG_HDMI_ARC_ENABLE&&TCFG_SPDIF_ENABLE)
#define HDMI_ARC_EN BIT(13)
#else
#define HDMI_ARC_EN 0
#endif




#if TCFG_AUX_ENABLE
#define  LINE_AUX_EN BIT(0)
#else
#define  LINE_AUX_EN 0
#endif


#if TCFG_HDMI_ARC_ENABLE
#define LINE_HDMI_EN  BIT(1)
#else
#define LINE_HDMI_EN  0
#endif

#if TCFG_OPT_ENABLE
#define LINE_OPT_EN  BIT(2)
#else
#define LINE_OPT_EN  0
#endif

#if TCFG_COA_ENABLE
#define LINE_COA_EN  BIT(3)
#else
#define LINE_COA_EN   0
#endif

#if TCFG_MIC_EFFECT_ENABLE||defined(FUNC_AP8224_EN)
#define MIC_EFFECT_EN  BIT(5)
#else
#define MIC_EFFECT_EN 0

#endif



#ifdef PROJECTOR_LED
#define PROJECTOR_LED_EN    BIT(6)
#else
#define PROJECTOR_LED_EN 0
#endif


#if(TCFG_USER_BT_CLASSIC_ENABLE==0||USER_SUPPORT_PROFILE_A2DP==0)

#define MUSIC_OFF_EN   BIT(7)
#else
#define MUSIC_OFF_EN 0
#endif


#if TCFG_APP_BT_EN==1&&TCFG_EQ_ENABLE==1

#undef  MUSIC_OFF_EN 
#define MUSIC_OFF_EN   0
#endif

#if defined( FAN_MOTOR)||defined(FAN_APP_UART_CMD_EN)
#define FAN_EN     BIT(8)
#else
#define FAN_EN 0
#endif

#ifdef MULTI_DECIVE
#define MULTI_DECIVE_EN     BIT(9)
#else
#define MULTI_DECIVE_EN 0
#endif

#if  BYLE_IR_EMITTER_ENABLE

#define APP_AC_EN  BIT(10)
#else
#define APP_AC_EN  0
#endif
#if TCFG_LRC_LYRICS_ENABLE&&(defined(LYRICS_TO_UART_ENABLE)||LED_LYRICS_ENABLE)
#define LED_DISPLAP_EN  BIT(11)
#else
#define LED_DISPLAP_EN  0
#endif

#if BYLE_RADAR_CMD_EN
#define RADAR_EN  BIT(12)
#else
#define RADAR_EN 0
#endif

#if BYLE_TTS_ENABLE
#define TTS_EN  BIT(13)
#else
#define TTS_EN 0
#endif



#define ON_LINE_DECIVE2    0X0000|LINE_AUX_EN|LINE_HDMI_EN|LINE_OPT_EN|LINE_COA_EN|MIC_EFFECT_EN|PROJECTOR_LED_EN|FAN_EN|MUSIC_OFF_EN|MULTI_DECIVE_EN|APP_AC_EN|LED_DISPLAP_EN|RADAR_EN|TTS_EN


#define ON_LINE_DECIVE    0X0000|APP_LINEIN_EN|APP_FM_EN|BAXI_FM_EN|APP_USB_EN|APP_SD_EN|APP_RTC_EN|LIGHT_EN|MIC_DSP_EN|RGB_BELT_DISABLE|SPILED_EN|HDMI_ARC_EN

#define APP_CODE_NEW_VERSION        0X0219

typedef enum
{
	EQ_INDEX_0 = 0,
	EQ_INDEX_1,
	EQ_INDEX_2,
	EQ_INDEX_3,
	EQ_INDEX_4,
	EQ_INDEX_5,
	EQ_INDEX_6,
	EQ_INDEX_7,
	EQ_INDEX_8,
	EQ_INDEX_9,
	EQ_INDEX_10,
	EQ_INDEX_11,
	EQ_INDEX_12,
} eq_center_freq_e;


#ifdef FUNC_AP8224_EN
 
#define EQ_FREQ_80HZ    0
#define EQ_FREQ_200HZ   1
#define EQ_FREQ_500HZ   2
#define EQ_FREQ_2KHZ    3
#define EQ_FREQ_8KHZ    4
#else
#define EQ_FREQ_80HZ    EQ_INDEX_1
#define EQ_FREQ_200HZ   EQ_INDEX_3
#define EQ_FREQ_500HZ   EQ_INDEX_5
#define EQ_FREQ_2KHZ    EQ_INDEX_6
#define EQ_FREQ_8KHZ    EQ_INDEX_8
 
#endif



 void uartResponseCommand(u16	Cmd,u8* CmdData,u8 datalen);
 void ResponseCommand(u16 Cmd, u8* Buf, u8 Len);
 void set_uart_cmd_flag(void);
 void byle_cmd_buf_rx_data(u8 *addr, u16 len);
void byle_lib_cmd_check(void);
 void byle_cmd_lib_check_int(u8 Authorization_type,char * useid);
 void app_sync_online_device_setting(void);
 void CmdRxQueueInit(u8 *buf,u16 len);
 void set_lib_protocol_ver( u8 protocol_ver);
 u8 set_byle_adv_data(u8 *buf,u8 uuid);
 void byle_cmd_lib_key_msg(int key_event, int key_vaule);
 int byle_cmd_tx_data(u8 *tx_buf, u16 len);
void  byle_cmd_rx_data(u8 *rx_buf, u16 len);
void byle_lib_int(void);
bool get_app_app_authorization(void);
u16 byle_new_cmd_handle(u16  Cmd,u8* CmdData,u8 datalen);
bool user_get_ble_connect_state(void);
int user_ble_tx_data( u8 *data, u16 len);
int user_ble_app_read_cbk(uint8_t *buf);
void  byle_cmd_tws_tx(u8* Data,u16 len);
void  byle_lib_cmd_uart_rx(u8 *rx_buf, u16 len);

#endif
