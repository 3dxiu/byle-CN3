#ifndef _LYRICS_UART_DEV_H_
#define _LYRICS_UART_DEV_H_
#include <math.h>

#if(DOT_LED_TYPE==DOT_60821_UART_LED)
 
 /*
 设置DATA0 DATA1 DATA2 DATA3 DATA4
 ‘D’ ‘S’ n 字数方向首字停留时长滚动速度亮度
 n*100ms(def 8) n*10ms(def 10) 0~3 def 0(0=3 最亮)
 
 
 如上： 一列共12bit ，占2Byte，低字节在前
 Byte0 占8bit ； Byte1 占低4bit，舍弃高4bit
 黑色为点亮，指令：
 Header= 'D' CMD='D' Length=n(byte).......‘#’
 发送数据为： 0x55 0x06 1 列
 0x00 0x00 2 列
 0xc6 0x08 3 列.....
 */
 
#define  FRAME_HEAD        'D'
#define  DISPLAY_CMD        'C'
#define  TEST_CMD        'T'
#define  SET_CMD        'S'
#define  RAM_CMD        'D'
#define  FRAME_END        '#'
#endif

 void lyrics_uart_init(void);
 void lyrics_uart_send(u8 *data, u16 len);
 void displayCmdframe(u8 Cmd, u8* Buf, u8 Len);
 void uart_display_ram(u8 *ram,u16 len);
 #endif

