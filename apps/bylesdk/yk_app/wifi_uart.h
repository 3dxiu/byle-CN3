#ifndef _WIFI_UART_H_
#define _WIFI_UART_H_

#include "asm/uart_dev.h"

void wifi_uart_init(void);
void wifi_uart_send(u8 *data, u16 len);
void wifi_uart_set_baud(u32 baud);

#endif

