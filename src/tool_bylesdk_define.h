// ./src/tool_bylesdk_define.h
#define BYLE_SDK_USE_ID "" // bylesdkid
#define USER_KEY_ENABLE 0 // 配置key使能
#define user_key_file "" // 
#define SDK_IC_TYPE byleU8 // IC 选择

#define BYLE_FLASH_TOOL_EN 1 // 生成加密文件配置
#define outfileexname "blhex" // 后缀名

#define BYLE_UATR_ENABLE 0 // 串口通信配置
#define BYLE_UATR_TX_PIN IO_PORTC_04 // 输出TX_IO
#define BYLE_UATR_RX_PIN IO_PORTC_05 // 输入RX_IO
#define BYLE_UART_BAUD 9600 // 波特率

#define BYLE_APP_ENABLE 0 // 手机 app
#define BYLE_APP_TYPE KWS_LAMP_APP // app 类型
#define BLE_DEV_NAME "byle_app" // BLE蓝牙名

#define BYLE_AI_VOICE_EN 0 // BLE-AI语音使能
#define BYLE_AI_AUDIO_CODING_TYPE AUDIO_CODING_OPUS // 编码类型
#define BYLE_AI_AUDIO_SAMPLE_RATE 16000 // 编码采样率
#define AI_AUDIO_ANS_TYPE MIC_ANS_A // 降噪选择

#define BYLE_TTS_ENABLE 0 // TTS 配置
#define DEFAULT_TTS_POWER_ON_TEXT "深圳百里科技有限公司，位于广东省深圳市宝安区，是一家高新技术科技公司" // 开机播报语
#define Byle_TTS_Lib_Type lib_ttsA_CE_PE_16K.a // TTS 库类型
#define DEFAULT_TTS_ROLE TTS_ROLE_NANNAN // 播报角色
#define DEFAULT_TTS_AUTO TTS_LANGUAGE_AUTO // 语种
#define DEFAULT_TTS_CODEPAGE TTS_CODEPAGE_UTF16LE // 文字编码类型
#define DEFAULT_TTS_SPEED 0 // 语速

#define TCFG_BEEP_ENABLE 0 // 蜂鸣器配置
#define TCFG_BEEP_IO_PORT IO_PORTA_05 // 蜂鸣器输出IO
#define TCFG_BEEP_PWM 1200 // 蜂鸣器频率
#define BEEP_IO_PWM_CHANNLE_EN 1 // 硬件PWM使能

#define BYLE_IR_EMITTER_ENABLE 0 // 红外发射配置
#define IR_LIB_TYPE lib_irA // 空调码库类型
#define IR_EMITTER_PORT IO_PORTA_01 // 红外发射IO
#define IR_LEARN_ENABLE 1 // 红外学习使能
#define IR_RECEIVE_IO IO_PORTA_04 // 红外学习IO

#define ADV_BLE_KEY_ENABLE 0 // ble遥控器
#define ADV_BLE_KEY_TYPE BLE_ADV_REMOTE_12KEY_LED // ble遥控器类型

#define BYLE_PA_IO_ENABLE 1 // 功放控制配置
#define MUTE_TYPE HIGH_MUTE // 功放控制选择
#define MUTE_PORT IO_PORTB_05 // PA_MUTE_IO
#define PA_AD_D_PORT_EN 0 // AB/D控制IO
#define PA_ABD_PORT IO_PORTA_04 // PA_ABD_IO

#define BYLE_COLORFUL_RGB_LED_EN 0 // byle幻彩灯配置
#define RGBLED_LED_NUM 12 // 灯带led灯珠数量
#define GET_MIC_ENERGY_EN 0 // 麦克风律动使能
#define COLORFUL_RGB_ARRANGE_MODE SPI_LED_LINE_CENTRE // led灯珠排列方式
#define COLORFUL_RGB_CTL_PORT IO_PORTB_01 // LED控制IO
#define TCFG_RGB_POWER_IO_EN 0 // 供电控制IO使能
#define TCFG_RGB_POWER_IO IO_PORTD_05 // RGB供电IO

#define S_LED_W_PORT_EN 0 // 幻彩+白光使能
#define S_PWM_W_HIGH_ON 1 // 高电平亮灯
#define SLED_W_PWM_FRE 5000 // SW白光PWM频率
#define S_PWM_LED_W IO_PORTC_04 // W白光PWM_IO

#define S_LED_Y_PORT_EN 0 // 幻彩+黄光使能
#define S_PWM_Y_HIGH_ON 1 // 高电平亮灯
#define SLED_Y_PWM_FRE 5000 // S黄光PWM频率
#define S_PWM_LED_Y IO_PORTC_05 // Y黄光PWM_IO

#define MUSIC_LED 0 // PWM灯控配置

#define LED_W_PORT_EN 1 // W白光配置
#define PWM_W_HIGH_ON 1 // W高电平亮灯
#define LED_W_PWM_FRE 5000 // 白光PWM频率
#define LED_W_PORT IO_PORTB_03 // W白光PWM_IO

#define LED_Y_PORT_EN 1 // Y黄光配置
#define PWM_Y_HIGH_ON 1 // Y高电平亮灯
#define LED_Y_PWM_FRE 5000 // 黄光PWM频率
#define LED_Y_PORT IO_PORTB_02 // Y黄光PWM_IO

#define LED_RGB_PORT_EN 1 // RGB彩光配置
#define PWM_RGB_HIGH_ON 1 // RGB高电平亮灯
#define LED_RGB_PWM_FRE 5000 // 彩光PWM频率
#define LED_R_PORT IO_PORTC_04 // R红光PWM_IO
#define LED_G_PORT IO_PORTA_04 // G绿光PWM_IO
#define LED_B_PORT IO_PORTC_05 // B蓝光PWM_IO
#define AUTO_DET_WYRGB_IO 0 // WYRGB自动识别
#define AC_DET_EN 0 // AC交流检测切换开关
#define AC_DET_TYPE AC_DET_LOW // AC检测方式
#define AC_DET_PORT IO_PORTA_03 // AC交流检测IO

#define BYLE_KWS_SWITCH_EN 0 // 开关灯头配置
#define BYLE_KWS_SWITCH_IO IO_PORTB_05 // 开关_IO
#define SWITCH_CHANGE_COLOR_TIME 500 // 切换灯光时间(ms)

#define FAN_MOTOR_EN 0 // 风扇控制配置
#define FAN_MOTOR_CTL_TYPE FAN_MOTOR_CTL_3_IO // 控制方式
#define FAN_SW_IO_EN 1 // 摇头控制使能
#define FAN_MOTOR_SWING_PORT IO_PORTA_03 // 摇头控制_IO
#define FAN_SPEED_PORT1 IO_PORTA_02 // 控制速度IO1
#define FAN_SPEED_PORT2 IO_PORTA_01 // 控制速度IO2
#define FAN_SPEED_PORT3 IO_PORTA_04 // 控制速度IO3
#define FAN_MOTOR_PWM_PORT IO_PORTA_03 // 控制速度PWM-IO
#define FAN_MOTOR_PWM_FRE 5000 // PWM频率
#define FAN_I2C_SCL_PORT IO_PORTA_02 // I2C SCL IO
#define FAN_I2C_SDA_PORT IO_PORTA_03 // I2C_SDA IO
