#include "app_config.h"
#include "system/includes.h"
#include "cpu.h"
#include "common/app_common.h"
#include "asm/uart_dev.h"
#include "gpio.h"
#include "event.h"
#include "uart_app.h"
/*
    [[  注意!!!  ]]
    * 如果当系统任务较少时使用本demo，需要将低功耗关闭（#define TCFG_LOWPOWER_LOWPOWER_SEL    0//SLEEP_EN ），否则任务被串口接收函数调用信号量pend时会导致cpu休眠，串口中断和DMA接收将遗漏数据或数据不正确
*/
#ifdef ENABLE_UART

const uart_bus_t *uart0_bus = NULL;     //*!这里只是定义3个串口 具体对应串口几 看 uartx_arg 填写的串口
const uart_bus_t *uart1_bus = NULL;		//*!这里只是定义3个串口 具体对应串口几 看 uartx_arg 填写的串口
const uart_bus_t *uart2_bus = NULL;		//*!这里只是定义3个串口 具体对应串口几 看 uartx_arg 填写的串口


/**
 * \brief  以下为BLE透传串口IO定义
 *
 *
 */


#define UART0_DATA_LEN 			   (128)
#define UART1_DATA_LEN             (128)
#define UART2_DATA_LEN             (64)

static u8 uart0_rxbuf[UART0_DATA_LEN] __attribute__((aligned(4)));
static u8 uart1_rxbuf[UART1_DATA_LEN] __attribute__((aligned(4)));
static u8 uart2_rxbuf[UART2_DATA_LEN] __attribute__((aligned(4)));


static void uart0_isr_hook(void *arg, u32 status);
static void uart1_isr_hook(void *arg, u32 status);
static void uart2_isr_hook(void *arg, u32 status);





static u8 ut_tx_pin[] = {
    IO_PORTA_05, IO_PORTB_04, IO_PORTC_02, IO_PORTA_11, //UT0_TX
    IO_PORTB_00, IO_PORTC_00, IO_PORTA_00, IO_PORT_DP,  //UT1_TX
    IO_PORTA_02, IO_PORTA_09, IO_PORTB_09, IO_PORTC_04, //UT2_TX
};
static u8 ut_rx_pin[] = {
    IO_PORTA_06, IO_PORTB_06, IO_PORTC_03, IO_PORTA_12, //UT0_RX
    IO_PORTB_01, IO_PORTC_01, IO_PORTA_01, IO_PORT_DM,  //UT1_RX
    IO_PORTA_03, IO_PORTA_10, IO_PORTB_10, IO_PORTC_05, //UT2_RX
};

#define BLE_TRANS_TX_PIN  IO_PORTB_00
#define BLE_TRANS_RX_PIN  IO_PORTB_01


const struct uart_platform_data_t uart0_arg =
{
    .tx_pin = IO_PORTA_05 ,//*!这里选择实际串口 串口2无DMA模式 rx_cbuf 必须为NULL rx_cbuf_size必须为0 否则注册失败
    .rx_pin = IO_PORTA_06 ,//*!这里选择实际串口 串口2无DMA模式 rx_cbuf 必须为NULL rx_cbuf_size必须为0 否则注册失败
    .rx_cbuf = uart0_rxbuf,
    .rx_cbuf_size = UART0_DATA_LEN,
    .frame_length = 32,
    .rx_timeout = 100,
    .isr_cbfun = uart0_isr_hook,
    .baud = 115200,
    .is_9bit = 0,
};

const struct uart_platform_data_t uart1_arg =
{
    .tx_pin = BLE_TRANS_TX_PIN ,//*!这里选择实际串口 串口2无DMA模式 rx_cbuf 必须为NULL rx_cbuf_size必须为0 否则注册失败
    .rx_pin = BLE_TRANS_RX_PIN ,//*!这里选择实际串口 串口2无DMA模式 rx_cbuf 必须为NULL rx_cbuf_size必须为0 否则注册失败
    .rx_cbuf = uart1_rxbuf,
    .rx_cbuf_size = UART1_DATA_LEN,
    .frame_length = 32,
    .rx_timeout = 100,
    .isr_cbfun = uart1_isr_hook,
    .baud = 115200,
    .is_9bit = 0,
};


const struct uart_platform_data_t uart2_arg =
{
    .tx_pin = IO_PORTA_09,//*!这里选择实际串口 串口2无DMA模式 rx_cbuf 必须为NULL rx_cbuf_size必须为0 否则注册失败
    .rx_pin = IO_PORTA_10,//*!这里选择实际串口 串口2无DMA模式 rx_cbuf 必须为NULL rx_cbuf_size必须为0 否则注册失败
    .rx_cbuf = uart2_rxbuf,    //*!使用串口2
    .rx_cbuf_size = UART2_DATA_LEN,
    .frame_length = 32,
    .rx_timeout = 100,
    .isr_cbfun = uart2_isr_hook,

    .baud = 460800,
    .is_9bit = 0,
};





/******************************************************************************/
/**  \brief   uart_send_data
 *  \note    串口数据直发
 *
 ******************************************************************************/
static void uart_send_data(uart_bus_t **ur_bus, u8 *data, u16 len)
{

	if (*ur_bus)
	{
        (*ur_bus)->write(data, len);		//把数据写到DMA
    }

}


static void my_put_u8hex(u8 dat)
{
    u8 tmp;
    tmp = dat / 16;
    if (tmp < 10) {
        putchar(tmp + '0');
    } else {
        putchar(tmp - 10 + 'A');
    }
    tmp = dat % 16;
    if (tmp < 10) {
        putchar(tmp + '0');
    } else {
        putchar(tmp - 10 + 'A');
    }
    putchar(0x20);
}

/******************************************************************************/
/**
 *  \brief   uart_event_handler
 *  \note    设备响应
 *
 ******************************************************************************/
static void uart_event_handler(struct sys_event *e)
{
    const uart_bus_t *uart_bus;
    u32 uart_rxcnt = 0;
    u8 cur_ut = 0;
	if ((u32)e->arg == DEVICE_EVENT_FROM_UART_RX_OVERFLOW){
        if (e->u.dev.event == DEVICE_EVENT_CHANGE) {
			uart_bus = (const uart_bus_t *)e->u.dev.value;
			if (uart_bus == uart0_bus) {
				cur_ut = 0;
				//printf("get_buffer0:\n");
			}
			else if (uart_bus == uart1_bus){
				cur_ut = 1;
				//printf("get_buffer1:\n");

			}
			else if (uart_bus == uart2_bus){
				cur_ut = 2;
				//printf("get_buffer2:\n");
				uart_rxcnt = uart_bus->read(uart2_rxbuf, sizeof(uart2_rxbuf), 0);
			}



        }
    }
	
	if ((u32)e->arg == DEVICE_EVENT_FROM_UART_RX_OUTTIME){
        if (e->u.dev.event == DEVICE_EVENT_CHANGE) {
			uart_bus = (const uart_bus_t *)e->u.dev.value;
			if (uart_bus == uart0_bus) {

				//printf("get_buffer0 1:\n");
			}
			else if (uart_bus == uart1_bus){
				//printf("get_buffer1 1:\n");

			}
			else if (uart_bus == uart2_bus){
				//printf("get_buffer2 1:\n");
				uart_rxcnt = uart_bus->read(uart2_rxbuf, sizeof(uart2_rxbuf), 0);
			}


        }
    }
}



SYS_EVENT_HANDLER(SYS_DEVICE_EVENT, uart_event_handler, 0);

static void uart0_isr_hook(void *arg, u32 status)
{
    const uart_bus_t *ubus = arg;
    struct sys_event e;

    //当 CONFIG_UART1_ENABLE_TX_DMA （x = 0, 1）为1时，不要在中断里面调用ubus->write()，因为中断不能pend信号量
    if (status == UT_RX) {
      //  printf("uart0_rx_isr\n");
        e.type = SYS_DEVICE_EVENT;
		e.consumed = 0;
        e.arg = (void *)DEVICE_EVENT_FROM_UART_RX_OVERFLOW;
        e.u.dev.event = DEVICE_EVENT_CHANGE;
        e.u.dev.value = (int)ubus;
        sys_event_notify(&e);
    }
    if (status == UT_RX_OT) {
       // printf("uart0_rx_ot_isr\n");
        e.type = SYS_DEVICE_EVENT;
		e.consumed = 0;
        e.arg = (void *)DEVICE_EVENT_FROM_UART_RX_OUTTIME;
        e.u.dev.event = DEVICE_EVENT_CHANGE;
        e.u.dev.value = (int)ubus;
        sys_event_notify(&e);
    }
}

static void uart1_isr_hook(void *arg, u32 status)
{
    const uart_bus_t *ubus = arg;
    struct sys_event e;

    //当 CONFIG_UART1_ENABLE_TX_DMA （x = 0, 1）为1时，不要在中断里面调用ubus->write()，因为中断不能pend信号量
    if (status == UT_RX) {
      //  printf("uart1_rx_isr\n");
        e.type = SYS_DEVICE_EVENT;
		e.consumed = 0;
        e.arg = (void *)DEVICE_EVENT_FROM_UART_RX_OVERFLOW;
        e.u.dev.event = DEVICE_EVENT_CHANGE;
        e.u.dev.value = (int)ubus;
        sys_event_notify(&e);
    }
    if (status == UT_RX_OT) {
       // printf("uart1_rx_ot_isr\n");
        e.type = SYS_DEVICE_EVENT;
		e.consumed = 0;
        e.arg = (void *)DEVICE_EVENT_FROM_UART_RX_OUTTIME;
        e.u.dev.event = DEVICE_EVENT_CHANGE;
        e.u.dev.value = (int)ubus;
        sys_event_notify(&e);
    }
}

static void uart2_isr_hook(void *arg, u32 status)
{
    const uart_bus_t *ubus = arg;
    struct sys_event e;

    //当 CONFIG_UART1_ENABLE_TX_DMA （x = 0, 1）为1时，不要在中断里面调用ubus->write()，因为中断不能pend信号量
    if (status == UT_RX) {
       // printf("uart2_rx_isr\n");
        e.type = SYS_DEVICE_EVENT;
		e.consumed = 0;
        e.arg = (void *)DEVICE_EVENT_FROM_UART_RX_OVERFLOW;
        e.u.dev.event = DEVICE_EVENT_CHANGE;
        e.u.dev.value = (int)ubus;
        sys_event_notify(&e);
    }
    if (status == UT_RX_OT) {
        //printf("uart2_rx_ot_isr\n");
        e.type = SYS_DEVICE_EVENT;
		e.consumed = 0;
        e.arg = (void *)DEVICE_EVENT_FROM_UART_RX_OUTTIME;
        e.u.dev.event = DEVICE_EVENT_CHANGE;
        e.u.dev.value = (int)ubus;
        sys_event_notify(&e);
    }
}


void user_uart_open(uart_bus_t **uart_bus, struct uart_platform_data_t *arg)
{

    *uart_bus = uart_dev_open(arg);

    if (*uart_bus != NULL) {
        printf("uart_dev_open() success\n");
    }else{
		printf("uart open fail\n");
		while(1);
	}

}

/******************************************************************************/
/**
 *  \brief   user_uart0_open
 *  \note    打开串口
 *
 *******************************************************************************/
void user_uart0_open(struct uart_platform_data_t *uart)
{
	if (uart != NULL){
		user_uart_open(&uart0_bus,uart);
	}else{
		user_uart_open(&uart0_bus,&uart0_arg);//使用默认串口
	}

}

/******************************************************************************/

/**
 *  \brief   user_uart1_open
 *  \note    打开串口
 *
 ******************************************************************************/
void user_uart1_open(struct uart_platform_data_t *uart)
{
	if (uart != NULL){
		user_uart_open(&uart1_bus,uart);
	}else{
		user_uart_open(&uart1_bus,&uart1_arg);//使用默认串口
	}

}
/******************************************************************************/

/**
 *  \brief   user_uart2_open
 *  \note    打开串口
 *
 ******************************************************************************/
void user_uart2_open(struct uart_platform_data_t *uart)
{
	if (uart != NULL){
		user_uart_open(&uart2_bus,uart);
	}else{
		user_uart_open(&uart2_bus,&uart2_arg);//使用默认串口
	}

}
/******************************************************************************/

/**
 *  \brief   user_uart_ble_trans_init
 *  \note    BLE数据串口透传初始化
 *
 ******************************************************************************/
void user_uart_ble_trans_init(void)
{
	user_uart1_open(NULL);
}


/******************************************************************************/

/**
 *  \brief   user_uart0_tx
 *  \note    串口0发送用户接口
 *
 ******************************************************************************/
void user_uart0_tx(u8 *data, u16 len)
{
	if (uart0_bus != NULL)
	{
		uart_bus_t **ptr = &uart0_bus;
		uart_send_data(ptr,data,len);
	}
}
/******************************************************************************/

/**
 *  \brief   user_uart1_tx
 *  \note    串口1发送用户接口
 *
 *
 ******************************************************************************/

void user_uart1_tx(u8 *data, u16 len)
{
	if (uart1_bus != NULL)
	{
		uart_bus_t **ptr = &uart1_bus;
		uart_send_data(ptr,data,len);
	}
}

/******************************************************************************/
/**
 *  \brief   user_uart2_tx
 *  \note    串口2发送用户接口
 *
 ******************************************************************************/
void user_uart2_tx(u8 *data, u16 len)
{
	if (uart2_bus != NULL)
	{
		uart_bus_t **ptr = &uart2_bus;
		uart_send_data(ptr,data,len);
	}

}
/******************************************************************************/

/**
 *  \brief   user_uart_tx_data
 *  \note    串口数据直发
 *
 ******************************************************************************/
void user_uart_tx_data(u8 *data, u16 len)
{
#ifdef UART_TRANS_BLE_DATA
	user_uart1_tx(data,len);
#endif
}
#endif
