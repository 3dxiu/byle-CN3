// ./src/tool_led_define.h

#define TCFG_PWMLED_ENABLE 0 // LED配置
#define TCFG_PWMLED_RED_PIN IO_PORTA_05 // LED_RED_IO
#define TCFG_PWMLED_BLUE_PIN NO_CONFIG_PORT // LED_BLUE_IO

#define TCFG_UI_PWMLED_STA_ENABLE 0 // LED状态配置
#define CFG_LED0_LIGHT 100 // LED_RED亮度
#define CFG_LED1_LIGHT 100 // LED_bule亮度
#define CFG_SINGLE_FAST_FLASH_FREQ 500 // LED单独快闪速度
#define CFG_SINGLE_FAST_LIGHT_TIME 100 // 单灯快闪灯亮持续时间
#define CFG_SINGLE_SLOW_FLASH_FREQ 2000 // LED单独慢闪速度
#define CFG_SINGLE_SLOW_LIGHT_TIME 100 // 单灯慢闪灯亮持续时间
#define CFG_DOUBLE_FAST_FLASH_FREQ 500 // LED交替快闪速度,
#define CFG_DOUBLE_SLOW_FLASH_FREQ 2000 // LED交替快闪速度
#define CFG_LED_5S_FLASH_LIGHT_TIME 100 // LED 5S 闪烁时灯亮持续时间
#define CFG_LED_BREATH_TIME 1000 // 呼吸时间灭->亮->灭
#define CFG_LED0_BREATH_BRIGHT 300 // red呼吸亮度
#define CFG_LED1_BREATH_BRIGHT 300 // bule呼吸亮度
#define CFG_LED_BREATH_BLINK_TIME 1000 // 灭灯延时
