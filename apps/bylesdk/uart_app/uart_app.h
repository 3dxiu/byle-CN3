#ifndef UART_APP_H
#define UART_APP_H

#include "asm/uart_dev.h"

void user_uart_tx_data(u8 *data, u16 len);
void user_uart_ble_trans_init(void);
void user_uart0_tx(u8 *data, u16 len);
void user_uart1_tx(u8 *data, u16 len);
void user_uart2_tx(u8 *data, u16 len);
void user_uart2_isr_rx(void *data, u32 len);
void user_uart0_open(struct uart_platform_data_t *uart);
void user_uart1_open(struct uart_platform_data_t *uart);
void user_uart2_open(struct uart_platform_data_t *uart);

#endif
