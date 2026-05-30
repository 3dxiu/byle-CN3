// ./src/tool_kws_define.h

#define BYLE_KWS_ASR_EN 1 // 语音识别配置
#define KWS_MIC_NUM 1 // 麦克风数量:
#define KWS_ACOUSTIC_MODEL_FIELD 1 // 识别距离:
#define MIC_ANS_TYPE MIC_ANS_A // 降噪功能
#define ANS_WORK_MODE ANS_MODE_ENHANCE_ONLY // 工作模式
#define Byle_Kws_Lib_language "cn" // 识别语言类型
#define Byle_Kws_Lib_Type KwsA_USE_SDK_LIB // 识别库类型
#define Fix_Lib_size SIZE_XL // 识别模型大小

#define KWS_TONE_EN 1 // 回复语配置
#define BYLE_KWS_TONE_DEC_TYPE 0 // 提示音品质:
#define KWS_TONE_DEFAULT_VOL 11 // 提示音默认音量
#define KWS_TONE_PASSIVE_EN 0 // 被动播报使能
#define KWS_EXIT_TONE_EN 0 // 退出命令使能

#define TOOL_KWS_UART_EN 0 // 识别结果串口输出配置
#define TOOL_KWS_UART_TX_PIN IO_PORTC_04 // 输出TX_IO
#define TOOL_KWS_UART_RX_PIN IO_PORTC_05 // 输入RX_IO
#define TOOL_KWS_UART_BAUD 9600 // 波特率
#define TOOL_KWS_UART_TIME_OUT 16 // 接收超时时间(ms)
#define TOOL_KWS_UART_FRAME_LEN 16 // 接收单帧数据长度(字节)
#define power_on_uart_cmd {0x55,0xaa,0x88,0x99}
#define TOOL_KWS_IO1_EN 0 // 识别结果IO1输出配置
#define TOOL_KWS_IO1_PIN IO_PORTC_04 // 输出IO1
#define TOOL_KWS_IO1_POWER_ON 1 // 开机输出

#define TOOL_KWS_IO2_EN 0 // 识别结果IO2输出配置
#define TOOL_KWS_IO2_PIN IO_PORTC_05 // 输出IO2
#define TOOL_KWS_IO2_POWER_ON 1 // 开机输出

#define TOOL_KWS_PWM1_EN 0 // 识别结果PWM1输出配置
#define TOOL_KWS_PWM1_IO IO_PORTA_04 // PWM1_IO
#define TOOL_KWS_PWM1_FRE 5000 // PWM1频率
#define TOOL_KWS_PWM1_POWER_ON_VAULE 100 // 开机PWM1输出值

#define TOOL_KWS_PWM2_EN 0 // 识别结果PWM2输出配置
#define TOOL_KWS_PWM2_IO IO_PORTC_03 // PWM2_IO
#define TOOL_KWS_PWM2_FRE 5000 // PWM2频率
#define TOOL_KWS_PWM2_POWER_ON_VAULE 100 // 开机PWM2输出值
#define TOOL_KWS_WAKEUP_SCORE_THRED_TYPE thred_middle // 唤醒词灵敏度:
#define TOOL_KWS_WAKEUP_SCORE_THRED -2 // 自定义灵敏度
#define kws_wakeup_table {{"你好小艾",FUNC_GPIO1_FLASH,{50,3}},\
{"小艾小艾",FUNC_GPIO1_FLASH,{50,3}}}
#define wakeup_tone_table {"我在","有什么吩咐"}
#define TOOL_KWS_CMD_SCORE_THRED_EN 0 // 命令词灵敏度:
#define TOOL_KWS_CMD_SCORE_THRED 0 // 自定义灵敏度
#define KWS_CMD_MODE 0 // 免唤醒使能
#define kws_cmd_table {{"打开风扇","风扇已打开",FUNC_UART_TX,{0xaa,0x55,0x01},{0x55,0xaa,0x00,0x0b}},\
{"关闭风扇","风扇已关闭",FUNC_PWM1,{0}},\
{"打开一档","一档风",FUNC_UART_TX,{0xaa,0x55,0x03}},\
{"开灯","已开灯",FUNC_GPIO1_HIGH,{1}},\
{"关灯","已关灯",FUNC_GPIO1_LOW,{0}}}
