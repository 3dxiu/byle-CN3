#include "app_config.h"
#include "system/includes.h"
#include "cpu.h"
#include "common/app_common.h"
#include "asm/uart_dev.h"
#include "gpio.h"
#include "event.h"

#include "wifi_uart.h"

/*******************************************************************************
 * yk :
*******************************************************************************/
#define	TAG							"\n--wifi_uart--> "

#ifndef UART_DATA_LEN
#define UART_DATA_LEN				(64)
#endif

#ifndef UART_RX_CBUF_SIZE
#define UART_RX_CBUF_SIZE   		(2 * UART_DATA_LEN)
#endif

#ifndef WIFI_UART_RX_FRAME_LEN
#define	WIFI_UART_RX_FRAME_LEN		(32)
#endif

#ifndef WIFI_UART_RX_TIMEOUT
#define	WIFI_UART_RX_TIMEOUT		(20)
#endif

/*******************************************************************************
 * yk :
*******************************************************************************/
#ifdef YK_WIFI_EN

const uart_bus_t *wifi_uart_bus = NULL;			//串口控制器
static u8 uart_dma_buff[UART_RX_CBUF_SIZE] __attribute__((aligned(4)));//dma缓冲区大小
OS_MUTEX wifi_tx_mutex;

//------------------------------------------------------------------------------
static void uart_isr_hook(void *arg, u32 status)
{
    const uart_bus_t *ubus = arg;
    u8 rxbuf[UART_DATA_LEN];
    u32 rxcnt = 0;

    if (status == UT_RX || status == UT_RX_OT) {
        rxcnt = ubus->read(rxbuf, UART_DATA_LEN, 0);
        if (rxcnt) {
            uart_receive_buff_input(rxbuf, rxcnt);
        }
    }

    if (status == UT_TX) {
    }
}

void wifi_uart_rx_task(void)
{
    while (1) {
    	os_time_dly(1);
		wifi_uart_service();
    }
}

#endif


void wifi_uart_init(void)
{
#ifdef YK_WIFI_EN

	const struct uart_platform_data_t uart_arg = {
	    .tx_pin = WIFI_UART_TX_PIN ,//*!这里选择实际串口 串口2无DMA模式 rx_cbuf 必须为NULL rx_cbuf_size必须为0 否则注册失败
	    .rx_pin = WIFI_UART_RX_PIN ,//*!这里选择实际串口 串口2无DMA模式 rx_cbuf 必须为NULL rx_cbuf_size必须为0 否则注册失败
	    .rx_cbuf = uart_dma_buff,
	    .rx_cbuf_size = UART_RX_CBUF_SIZE,
	    .frame_length = WIFI_UART_RX_FRAME_LEN,
	    .rx_timeout = WIFI_UART_RX_TIMEOUT,
	    .isr_cbfun = uart_isr_hook,
	    .baud = WIFI_UART_BAUD,
	    .is_9bit = 0,
	};

	wifi_uart_bus = uart_dev_open(&uart_arg);
	if(wifi_uart_bus) {
		os_mutex_create(&wifi_tx_mutex);
		int err = task_create(wifi_uart_rx_task, NULL, "yk_wifi_rx");
        if (err != OS_NO_ERR) {
            printf("\nwifi rx task fail.\n");
        }
		printf(TAG"wifi uart init ok.");
	} else {
		printf(TAG"wifi uart init fail.");
	}

#endif
}

void wifi_uart_send(u8 *buf, u16 len)
{
#ifdef YK_WIFI_EN

	os_mutex_pend(&wifi_tx_mutex, 0);
	if (wifi_uart_bus) {
		wifi_uart_bus->write(buf, len);
	}
	os_mutex_post(&wifi_tx_mutex);

#endif
}

void wifi_uart_set_baud(u32 baud)
{
#ifdef YK_WIFI_EN

	if (wifi_uart_bus) {
		wifi_uart_bus->set_baud(baud);
	}

#endif
}


