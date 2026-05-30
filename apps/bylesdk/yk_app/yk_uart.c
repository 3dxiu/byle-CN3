#include "app_config.h"
#include "system/includes.h"
#include "cpu.h"
#include "common/app_common.h"
#include "asm/uart_dev.h"
#include "gpio.h"
#include "event.h"
#include "byle_include.h"

#include "yk_uart.h"


#define	TAG							"\n--yk_uart--> "
/*******************************************************************************
 * yk : UART0
*******************************************************************************/
#ifndef UART0_BUF_LEN
#define UART0_BUF_LEN				(64)
#endif

#ifndef UART0_RX_CBUF_SIZE
#define UART0_RX_CBUF_SIZE   		(2 * UART0_BUF_LEN)
#endif

#ifndef UART0_RX_FRAME_LEN
#define	UART0_RX_FRAME_LEN			(32)
#endif

#ifndef UART0_RX_TIMEOUT
#define	UART0_RX_TIMEOUT		    (20)
#endif

//------------------------------------------------------------------------------
#ifdef UART0_ENABLE

const uart_bus_t *uart0_bus = NULL;			//串口控制器
static uart_recv_cb uart0_rcv_cb = NULL;	//接收回调
static u8 uart0_dma_buff[UART0_RX_CBUF_SIZE] __attribute__((aligned(4)));//dma缓冲区大小

static u8 *uart0_rx_buff = NULL;			//接收循环缓冲区
static cbuffer_t uart0_rx_cbuf;				//接收循环缓冲控制器
OS_SEM uart0_rx_sem;
OS_MUTEX uart0_tx_mutex;

//------------------------------------------------------------------------------
static void uart0_isr_hook(void *arg, u32 status)
{
    const uart_bus_t *ubus = arg;
    u8 rxbuf[UART0_BUF_LEN];
    u32 rxcnt = 0;

    if (status == UT_RX || status == UT_RX_OT) {
        rxcnt = ubus->read(rxbuf, UART0_BUF_LEN, 0);
        if (rxcnt) {
            u16 w_len = cbuf_write(&(uart0_rx_cbuf), rxbuf, rxcnt);
            if (rxcnt != w_len) {
            }
            os_sem_post(&uart0_rx_sem);
        }
    }

    if (status == UT_TX) {
    }
}

void user_uart0_rx_task(void)
{
	u8 r_char;

    while (1) {
        os_sem_pend(&uart0_rx_sem, 10);

		while(cbuf_get_data_size(&(uart0_rx_cbuf))>0) {
			cbuf_read(&(uart0_rx_cbuf), &r_char, 1);
			if(uart0_rcv_cb) {
				uart0_rcv_cb(r_char);
			}
		}
    }
}

#endif

void user_uart0_init(uart_recv_cb recv_cb)
{
#ifdef UART0_ENABLE

	const struct uart_platform_data_t uart0_arg = {
	    .tx_pin = UART0_TX_PIN ,//*!这里选择实际串口 串口2无DMA模式 rx_cbuf 必须为NULL rx_cbuf_size必须为0 否则注册失败
	    .rx_pin = UART0_RX_PIN ,//*!这里选择实际串口 串口2无DMA模式 rx_cbuf 必须为NULL rx_cbuf_size必须为0 否则注册失败
	    .rx_cbuf = uart0_dma_buff,
	    .rx_cbuf_size = UART0_RX_CBUF_SIZE,
	    .frame_length = UART0_RX_FRAME_LEN,
	    .rx_timeout = UART0_RX_TIMEOUT,
	    .isr_cbfun = uart0_isr_hook,
	    .baud = UART0_BAUD,
	    .is_9bit = 0,
	};

	uart0_bus = uart_dev_open(&uart0_arg);
	if(uart0_bus) {
		os_mutex_create(&uart0_tx_mutex);
		uart0_rcv_cb = recv_cb;
		if(recv_cb) {
			uart0_rx_buff = malloc(UART0_RX_CBUF_SIZE);
			ASSERT(uart0_rx_buff, "uart0_rx_buff malloc err\n");
			cbuf_init(&(uart0_rx_cbuf), uart0_rx_buff, UART0_RX_CBUF_SIZE);

    		os_sem_create(&uart0_rx_sem, 0);
			int err = task_create(user_uart0_rx_task, NULL, "yk_uart0_rx");
            if (err != OS_NO_ERR) {
                printf("\nuart0 rx task fail.\n");
            }
        }
		printf(TAG"uart0 init ok.");
	} else {
		uart0_rcv_cb = NULL;
		printf(TAG"uart0 init fail.");
	}

#endif
}

void user_uart0_send(u8 *buf, u16 len)
{
#ifdef UART0_ENABLE
	os_mutex_pend(&uart0_tx_mutex, 0);
	if (uart0_bus) {
		uart0_bus->write(buf, len);
	}
	os_mutex_post(&uart0_tx_mutex);
#endif
}

void user_uart0_set_baud(u32 baud)
{
#ifdef UART0_ENABLE
	if (uart0_bus) {
		uart0_bus->set_baud(baud);
	}
#endif
}

/*******************************************************************************
 * yk : UART1
*******************************************************************************/
#ifndef UART1_BUF_LEN
#define UART1_BUF_LEN				(64)
#endif

#ifndef UART1_RX_CBUF_SIZE
#define UART1_RX_CBUF_SIZE   		(2 * UART1_BUF_LEN)
#endif

#ifndef UART1_RX_FRAME_LEN
#define	UART1_RX_FRAME_LEN			(32)
#endif

#ifndef UART1_RX_TIMEOUT
#define	UART1_RX_TIMEOUT		    (20)
#endif

//------------------------------------------------------------------------------
#ifdef UART1_ENABLE

const uart_bus_t *uart1_bus = NULL;			//串口控制器
static uart_recv_cb uart1_rcv_cb = NULL;	//接收回调
static u8 uart1_dma_buff[UART1_RX_CBUF_SIZE] __attribute__((aligned(4)));//dma缓冲区大小

static u8 *uart1_rx_buff = NULL;			//接收循环缓冲区
static cbuffer_t uart1_rx_cbuf;				//接收循环缓冲控制器
OS_SEM uart1_rx_sem;
OS_MUTEX uart1_tx_mutex;

//------------------------------------------------------------------------------
static void uart1_isr_hook(void *arg, u32 status)
{
    const uart_bus_t *ubus = arg;
    u8 rxbuf[UART1_BUF_LEN];
    u32 rxcnt = 0;

    if (status == UT_RX || status == UT_RX_OT) {
        rxcnt = ubus->read(rxbuf, UART1_BUF_LEN, 0);
        if (rxcnt) {
            u16 w_len = cbuf_write(&(uart1_rx_cbuf), rxbuf, rxcnt);
            if (rxcnt != w_len) {
            }
            os_sem_post(&uart1_rx_sem);
        }
    }

    if (status == UT_TX) {
    }
}

void user_uart1_rx_task(void)
{
	u8 r_char;

    while (1) {
        os_sem_pend(&uart1_rx_sem, 10);

		while(cbuf_get_data_size(&(uart1_rx_cbuf))>0) {
			cbuf_read(&(uart1_rx_cbuf), &r_char, 1);
			if(uart1_rcv_cb) {
				uart1_rcv_cb(r_char);
			}
		}
    }
}

#endif

void user_uart1_init(uart_recv_cb recv_cb)
{
#ifdef UART1_ENABLE

	const struct uart_platform_data_t uart1_arg = {
	    .tx_pin = UART1_TX_PIN ,//*!这里选择实际串口 串口2无DMA模式 rx_cbuf 必须为NULL rx_cbuf_size必须为0 否则注册失败
	    .rx_pin = UART1_RX_PIN ,//*!这里选择实际串口 串口2无DMA模式 rx_cbuf 必须为NULL rx_cbuf_size必须为0 否则注册失败
	    .rx_cbuf = uart1_dma_buff,
	    .rx_cbuf_size = UART1_RX_CBUF_SIZE,
	    .frame_length = UART1_RX_FRAME_LEN,
	    .rx_timeout = UART1_RX_TIMEOUT,
	    .isr_cbfun = uart1_isr_hook,
	    .baud = UART1_BAUD,
	    .is_9bit = 0,
	};

	uart1_bus = uart_dev_open(&uart1_arg);
	if(uart1_bus) {
		os_mutex_create(&uart1_tx_mutex);
		uart1_rcv_cb = recv_cb;
		if(recv_cb) {
			uart1_rx_buff = malloc(UART1_RX_CBUF_SIZE);
			ASSERT(uart1_rx_buff, "uart1_rx_buff malloc err\n");
			cbuf_init(&(uart1_rx_cbuf), uart1_rx_buff, UART1_RX_CBUF_SIZE);

    		os_sem_create(&uart1_rx_sem, 0);
			int err = task_create(user_uart1_rx_task, NULL, "yk_uart1_rx");
            if (err != OS_NO_ERR) {
                printf("\nuart1 rx task fail.\n");
            }
        }
		printf(TAG"uart1 init ok.");
	} else {
		uart1_rcv_cb = NULL;
		printf(TAG"uart1 init fail.");
	}

#endif
}

void user_uart1_send(u8 *buf, u16 len)
{
#ifdef UART1_ENABLE
	os_mutex_pend(&uart1_tx_mutex, 0);
	if (uart1_bus) {
		uart1_bus->write(buf, len);
	}
	os_mutex_post(&uart1_tx_mutex);
#endif
}

void user_uart1_set_baud(u32 baud)
{
#ifdef UART1_ENABLE
	if (uart1_bus) {
		uart1_bus->set_baud(baud);
	}
#endif
}

/*******************************************************************************
 * yk : UART2
*******************************************************************************/




