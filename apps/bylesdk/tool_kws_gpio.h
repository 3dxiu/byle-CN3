/**************************************************************************
 * Copyright (C) 2017-2024  byle

 * Description : user_gpio.h
 * Author      : bylezhou
 * Date        : 2024.11.04
 *
 **************************************************************************/
#ifndef _TOOL_KWS_GPIO_H_
#define _TOOL_KWS_GPIO_H_



#if TOOL_KWS_UART_EN
#ifndef TOOL_KWS_UART_RX_PIN
#define TOOL_KWS_UART_RX_PIN IO_PORTC_05//-1
#endif

#ifndef TOOL_KWS_UART_FRAME_LEN
#define TOOL_KWS_UART_FRAME_LEN 16
#endif

#ifndef TOOL_KWS_UART_DATA_LEN
#define TOOL_KWS_UART_DATA_LEN TOOL_KWS_UART_FRAME_LEN*3
#endif


#ifndef TOOL_KWS_UART_TIME_OUT
#define TOOL_KWS_UART_TIME_OUT  16 //ms
#endif

#endif

typedef struct {
  const char *cmd_str; /* UTF8 KWS CMD str */
  const char *tone_str; /* UTF8 KWS CMD str */
  unsigned char  cmd_action;/* action type*/
  unsigned char cmd_table[32]; /* action vaule*/
  #if TOOL_KWS_UART_RX_PIN>0&&TOOL_KWS_UART_EN
  unsigned char rx_cmd_table[32]; /* uart vaule*/
  #endif
} byle_kws_cmd_mapping_t;

typedef struct {
  const char *wakeup_str; /* UTF8 KWS CMD str */
  unsigned char  cmd_action;/* action type*/
  unsigned char cmd_table[32]; /* action vaule*/
#if TOOL_KWS_UART_RX_PIN>0&&TOOL_KWS_UART_EN
  unsigned char rx_cmd_table[32]; /* uart vaule*/
  #endif
} byle_kws_wakeup_mapping_t;



typedef enum {
  FUNC_NONE, // 没有输出
  FUNC_AUTO_MATCH,//根据命令去匹配灯、风扇等动作
  FUNC_PWM1,//  PWM1输出
  FUNC_PWM2,// PWM2输出
  FUNC_GPIO1_HIGH,// 输出高 1
  FUNC_GPIO1_LOW,//输出低      0
  FUNC_GPIO1_FLASH,// IO闪： 频率、亮的时间
  FUNC_GPIO2_HIGH,// 输出高 1
  FUNC_GPIO2_LOW,//输出低      0
  FUNC_GPIO2_FLASH,// IO闪： 频率、亮的时间
  FUNC_UART_TX,// 串口输出指令例如：0x55,0xaa,...
} KWS_CMD_FUNC_E;



int tool_kws_cmd_action(unsigned int hashCode,int cmd_index, const char *command);
void tool_kws_io_init(void);
void tool_kws_io_uninit(void);

#endif
