#ifndef _YK_UART_H_
#define _YK_UART_H_

#include "asm/uart_dev.h"

typedef void (*uart_recv_cb)(u8 r_char);


void user_uart0_init(uart_recv_cb recv_cb);
void user_uart0_send(u8 *data, u16 len);
void user_uart0_set_baud(u32 baud);

void user_uart1_init(uart_recv_cb recv_cb);
void user_uart1_send(u8 *data, u16 len);
void user_uart1_set_baud(u32 baud);

#endif

