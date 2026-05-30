// ./src/tool_key_define.h

#define TCFG_LONG_PRESS_RESET_ENABLE 0 // 非按键长按复位配置
#define TCFG_LONG_PRESS_RESET_PORT IO_PORTB_01 // 复位IO
#define TCFG_LONG_PRESS_RESET_TIME 8 // 复位时间
#define TCFG_LONG_PRESS_RESET_LEVEL 0 // 复位电平
#define TCFG_LONG_PRESS_RESET_INSIDE_PULL_UP_DOWN 1 // 使用IO内置上下拉

#define TCFG_SW_POWER_PORT_ENABLE 0 // IO开关机配置
#define SW_POWER_PORT IO_PORTB_01 // 开关机IO
#define SW_KEY_POWER_CONNECT_WAY 1 // 开机电平
#define TCFG_SW_PORT_PULL_UP_DOWN 1 // 使用IO内置上下拉

#define BYLE_IOKEY_ENABLE 0 // IO按键配置
#define TCFG_IO_KEY1_EN 1 // IO按键1使能
#define TCFG_IO_KEY1_FOUNDTION POWER_PP_KEY // 功能
#define TCFG_IOKEY1_CONNECT_WAY 0 // 检测
#define TCFG_IOKEY1_IN_PORT IO_PORTB_01 // 输入IO
#define TCFG_IOKEY1_OUT_PORT NO_CONFIG_PORT // 输出IO
#define TCFG_IO_KEY2_EN 1 // IO按键2使能
#define TCFG_IO_KEY2_FOUNDTION NEXT_VOLUP_KEY // 功能
#define TCFG_IOKEY2_CONNECT_WAY 0 // 检测
#define TCFG_IOKEY2_IN_PORT IO_PORTB_00 // 输入IO
#define TCFG_IOKEY2_OUT_PORT NO_CONFIG_PORT // 输出IO
#define TCFG_IO_KEY3_EN 1 // IO按键3使能
#define TCFG_IO_KEY3_FOUNDTION PREV_VOLDM_KEY // 功能
#define TCFG_IOKEY3_CONNECT_WAY 0 // 检测
#define TCFG_IOKEY3_IN_PORT IO_PORTB_02 // 输入IO
#define TCFG_IOKEY3_OUT_PORT NO_CONFIG_PORT // 输出IO
#define TCFG_IO_KEY4_EN 1 // IO按键4使能
#define TCFG_IO_KEY4_FOUNDTION EQ_MODE_KEY // 功能
#define TCFG_IOKEY4_CONNECT_WAY 2 // 检测
#define TCFG_IOKEY4_IN_PORT IO_PORTB_00 // 输入IO
#define TCFG_IOKEY4_OUT_PORT IO_PORTB_01 // 输出IO
#define TCFG_IO_KEY5_EN 1 // IO按键5使能
#define TCFG_IO_KEY5_FOUNDTION LED_MODE_KEY // 功能
#define TCFG_IOKEY5_CONNECT_WAY 2 // 检测
#define TCFG_IOKEY5_IN_PORT IO_PORTB_02 // 输入IO
#define TCFG_IOKEY5_OUT_PORT IO_PORTB_01 // 输出IO
#define TCFG_IO_KEY6_EN 1 // IO按键6使能
#define TCFG_IO_KEY6_FOUNDTION LED_ENABLE_KEY // 功能
#define TCFG_IOKEY6_CONNECT_WAY 2 // 检测
#define TCFG_IOKEY6_IN_PORT IO_PORTB_01 // 输入IO
#define TCFG_IOKEY6_OUT_PORT IO_PORTB_00 // 输出IO

#define BYLE_AD_KEY_ENABLE 0 // AD按键配置
#define BYLE_ADKEY_PORT IO_PORTB_01 // AD按键IO
#define TCFG_ADKEY_EXTERN_UP_ENABLE 1 // 上拉电阻类型
#define ADKEY_UP_VAULE 221 // 上拉电阻值(6.8k电阻请填写68，22k请填写220)
#define ADKEY_MAX_VAULE 1023 // 最大AD值
#define ADKEY_IO_RESET_EN 1 // 长按复位
#define ADKEY_IO_RESET_TIME 8 // 长按时间
#define TCFG_ADKEY_R0_KEY_FOUNDTION POWER_KEY // 按键0
#define TCFG_ADKEY_R0 0 // 电阻值(0电阻请填写0)
#define TCFG_ADKEY_R1_KEY_FOUNDTION POWER_MODE_KEY // 按键1
#define TCFG_ADKEY_R1 30 // 电阻值(3k电阻请填写30)
#define TCFG_ADKEY_R2_KEY_FOUNDTION EQ_MODE_KEY // 按键2
#define TCFG_ADKEY_R2 62 // 电阻值(6.2k电阻请填写62)
#define TCFG_ADKEY_R3_KEY_FOUNDTION NEXT_VOLUP_KEY // 按键3
#define TCFG_ADKEY_R3 91 // 电阻值(9.1k电阻请填写91)
#define TCFG_ADKEY_R4_KEY_FOUNDTION PREV_VOLDM_KEY // 按键4
#define TCFG_ADKEY_R4 150 // 电阻值(15k电阻请填写150)
#define TCFG_ADKEY_R5_KEY_FOUNDTION PLAY_KEY // 按键5
#define TCFG_ADKEY_R5 240 // 电阻值(24k电阻请填写240)
#define TCFG_ADKEY_R6_KEY_FOUNDTION LED_ENABLE_KEY // 按键6
#define TCFG_ADKEY_R6 330 // 电阻值(33k电阻请填写330)
#define TCFG_ADKEY_R7_KEY_FOUNDTION LED_MODE_KEY // 按键7
#define TCFG_ADKEY_R7 510 // 电阻值(51k电阻请填写510)
#define TCFG_ADKEY_R8_KEY_FOUNDTION POWER_MODE_KEY // 按键8
#define TCFG_ADKEY_R8 1000 // 电阻值(100k电阻请填写1000)
#define TCFG_ADKEY_R9_KEY_FOUNDTION POWER_PP_KEY // 按键9
#define TCFG_ADKEY_R9 2200 // 电阻值(220k电阻请填写2200)

#define TCFG_IRKEY_ENABLE 0 // IR按键配置
#define BYLE_IRKEY_PORT IO_PORTC_04 // 红外按键 IO
#define IR_BYLE_UI_MANU_ID 0xff00 // 遥控器系统码（请填写16进制，如：0xff00）
#define TCFG_IRKEY1_FOUNDTION 0 // 按键1
#define TCFG_IRKEY1_VAULE 0x45 // 键值 （请填写16进制，如：0x45）
#define TCFG_IRKEY2_FOUNDTION 1 // 按键2
#define TCFG_IRKEY2_VAULE 0x46 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY3_FOUNDTION 2 // 按键3
#define TCFG_IRKEY3_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY4_FOUNDTION 3 // 按键4
#define TCFG_IRKEY4_VAULE 0x44 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY5_FOUNDTION 4 // 按键5
#define TCFG_IRKEY5_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY6_FOUNDTION 5 // 按键6
#define TCFG_IRKEY6_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY7_FOUNDTION 6 // 按键7
#define TCFG_IRKEY7_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY8_FOUNDTION 7 // 按键8
#define TCFG_IRKEY8_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY9_FOUNDTION 8 // 按键9
#define TCFG_IRKEY9_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY10_FOUNDTION 9 // 按键10
#define TCFG_IRKEY10_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY11_FOUNDTION 10 // 按键11
#define TCFG_IRKEY11_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY12_FOUNDTION 11 // 按键12
#define TCFG_IRKEY12_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY13_FOUNDTION 12 // 按键13
#define TCFG_IRKEY13_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY14_FOUNDTION 13 // 按键14
#define TCFG_IRKEY14_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY15_FOUNDTION 14 // 按键15
#define TCFG_IRKEY15_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY16_FOUNDTION 15 // 按键16
#define TCFG_IRKEY16_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY17_FOUNDTION 16 // 按键17
#define TCFG_IRKEY17_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY18_FOUNDTION 17 // 按键18
#define TCFG_IRKEY18_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY19_FOUNDTION 18 // 按键19
#define TCFG_IRKEY19_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY20_FOUNDTION 19 // 按键20
#define TCFG_IRKEY20_VAULE 0x47 // 键值 （请填写16进制，如：0x12）
#define TCFG_IRKEY21_FOUNDTION 20 // 按键21
#define TCFG_IRKEY21_VAULE 0x47 // 键值 （请填写16进制，如：0x12）

#define TCFG_SLIDE_KEY_ENABLE 0 // 旋转电位器使能
#define SLIDE_MUSIC_VOL_EN 1 // 音量使能
#define SLIDE_MUSIC_VOL_PORT IO_PORTB_01 // 音量IO
#define SLIDE_MUSIC_VOL_MAX_AD 1023 // 最大AD值
#define SLIDE_MUSIC_TREBLE_EN 1 // 音乐高音
#define SLIDE_MUSIC_TREBLE_PORT IO_PORTA_05 // 高音IO
#define SLIDE_MUSIC_TREBLE_MAX_AD 1023 // 最大AD值
#define SLIDE_MUSIC_BASS_EN 1 // 音乐低音
#define SLIDE_MUSIC_BASS_PORT IO_PORTA_06 // 低音IO
#define SLIDE_MUSIC_BASS_MAX_AD 1023 // 最大AD值
#define SLIDE_MIC_ECHO_EN 1 // 话筒音量使能
#define SLIDE_MIC_VOL_PORT IO_PORTA_12 // MIC音量IO
#define SLIDE_MIC_VOL_MAX_AD 1023 // 最大AD值
#define SLIDE_MIC_ECHO_EN 1 // 混响旋钮使能
#define SLIDE_MIC_ECHO_PORT IO_PORTA_10 // 混响IO
#define SLIDE_MIC_ECHO_MAX_AD 1023 // 最大AD值
#define SLIDE_MIC_DELAY_EN 1 // 话筒延时使能
#define SLIDE_MIC_DELAY_PORT IO_PORTA_12 // 延时IO
#define SLIDE_MIC_DELAY_MAX_AD 1023 // 最大AD值
#define SLIDE_MIC_TREBLE_EN 1 // 话筒高音使能
#define SLIDE_MIC_TREBLE_PORT IO_PORTB_03 // 话筒高音IO
#define SLIDE_MIC_TREB_MAX_AD 1023 // 最大AD值
#define SLIDE_MIC_BASS_EN 1 // 话筒低音使能
#define SLIDE_MIC_BASS_PORT IO_PORTB_04 // 话筒低音IO
#define SLIDE_MIC_BASS_MAX_AD 1023 // 最大AD值
