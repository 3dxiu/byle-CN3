#include "app_config.h"
#include "system/includes.h"
#include "cpu.h"
#include "clock_cfg.h"
#include "asm/uart_dev.h"
#include "gpio.h"
#include "event.h"
#include "byle_include.h"
#include "uart_update.h"
#include "led_lyric.h"



#if P08_DRIVER_EN//DOT_LED_TYPE==DOT_P08_LED
#include "led_p08.h"

u8 led_brightness;

 struct lrc_show_bt_music led_p08_info;


 
const static u8 LED_GRAM0[MAX_DISPLAY_Y_POINT*MAX_DISPLAY_X_LEN]=
{
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,

	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};

const static u8 LED_GRAM1[MAX_DISPLAY_Y_POINT*MAX_DISPLAY_X_LEN]=
{
	0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
	0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
	0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
	0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
	0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
	0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,

	0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
	0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
	0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
	0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
	0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
	0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
};

const static u8 LED_GRAM2[MAX_DISPLAY_Y_POINT*MAX_DISPLAY_X_LEN]=
{
	0x80,0x01,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,
	0x80,0x01,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,
	0x80,0x01,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,
	0x80,0x01,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,
	0x80,0x01,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,
	0x80,0x01,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,

	0x80,0x01,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,
	0x80,0x01,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,
	0x80,0x01,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,
	0x80,0x01,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,
	0x80,0x01,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,
	0x80,0x01,0x00,0x00,0x00,0x01,0x00,0x00,0x00,0x00,0x00,0x00,0x80,0x00,
};
static u8 LED_P08_BUF[MAX_DISPLAY_Y_POINT*MAX_DISPLAY_X_LEN];


/*****************************************************
鍑芥暟鍚嶇О锛歷oid write_595()
鍔熻兘璇存槑锛氱粰595鍐欐暟鎹?
鍙傛暟锛?    DR1銆丏G1-涓婂崐灞? DR2銆丏G2-涓嬪崐灞?  
杩斿洖鍊硷細  鏃?
****************************************************/

#define  POSITIVE_FONT   1
#define  NEGATIVE_FONT 0

AT_VOLATILE_RAM_CODE
void write_fm6124(u8 sData)
{
    for (u8 i=0;i<8;i++) {
        FM6124_CLK_L()
        if (sData&0x01) FM6124_DAT_H()
        else FM6124_DAT_L()
        FM6124_CLK_H()
        sData >>=1;
    }
    FM6124_CLK_L()
}

AT_VOLATILE_RAM_CODE
void sel_ruc7258(u8 selData)
{
    if (selData&0x01) RUC7258_A_H()
    else RUC7258_A_L()
    if (selData&0x02) RUC7258_B_H()
    else RUC7258_B_L()
    if (selData&0x04) RUC7258_C_H()
    else RUC7258_C_L()
}

AT_VOLATILE_RAM_CODE
void led_p08_scan(void)
	{
	/*
		L-3:第01行-0
		L-4:第02行-1
		L-5:第03行-2
		L-6:第04行-3
		L-7:第05行-4
		H-0:第06行-5
		H-1:第07行-6
		H-2:第08行-7
		H-3:第09行-8
		H-4:第10行-9
		H-5:第11行-10
		H-6:第12行-11
	*/
		u8 num,i,sData1,sData2;
		static u8 ms2_cnt=0;
	
		if(ms2_cnt)
		{
			ms2_cnt--;
			return;
		}
		ms2_cnt=2;
	
		//printf("### led_p08_scan...\n");
		RUC7258_SEL_L() //不选通RUC7258
		sel_ruc7258(0);
		for (num=0;num<MAX_DISPLAY_Y_POINT;num++)
		{
			FM6124_OE_H()		//关掉FM1624输出并行数据DAT0-DAT15
			FM6124_LATCH_L()	//打开FM1624接收串行数据
			i =0;
			do
			{
				//sData1 =LED_GRAM2[num*MAX_DISPLAY_X_LEN+(12-i)];
				//sData2 =LED_GRAM2[num*MAX_DISPLAY_X_LEN+(12-i)+1];
				sData1 =LED_P08_BUF[num*MAX_DISPLAY_X_LEN+(12-i)];
				sData2 =LED_P08_BUF[num*MAX_DISPLAY_X_LEN+(12-i)+1];
				write_fm6124(sData2);//
				write_fm6124(sData1);//
				//printf("### %03d=0x%02x,%03d=0x%02x",num*MAX_DISPLAY_X_LEN+i,sData1,num*MAX_DISPLAY_X_LEN+i+1,sData2);
				i =i+2;
			} while(i <MAX_DISPLAY_X_LEN);
			FM6124_LATCH_H()	//接收的串行数据传入到FM1624锁存器
			if (num <5) {
				RUC7258_SEL_L() //选择RUC7258-1
				sel_ruc7258(num+3);
			}
			else {
				RUC7258_SEL_H() //选择RUC7258-2
				sel_ruc7258(num-5);
			}
			FM6124_LATCH_L()	//打开FM1624接收串行数据
			FM6124_OE_L()		//打开DAT_OUT
			delay(800);
		}
		//printf("### led_p08_scan...,end\n");
		RUC7258_SEL_L() //不选通RUC7258
		sel_ruc7258(0);
	}


void LED_P08_io_Init(void)
{
    RUC7258_A_INIT()
    RUC7258_B_INIT()
    RUC7258_C_INIT()
    RUC7258_SEL_INIT()
    FM6124_OE_INIT()
    FM6124_LATCH_INIT()
    FM6124_DAT_INIT()
    FM6124_CLK_INIT()
    RUC7258_A_L()
    RUC7258_B_L()
    RUC7258_C_L()
    RUC7258_SEL_L()
    FM6124_OE_H()       //鍏虫柇FM1624鐨凞AT0-DAT15
    FM6124_LATCH_L()
    FM6124_DAT_L()
    FM6124_CLK_L()
    RUC7258_SEL_L()     //涓嶉€夐€歊UC7258
    sel_ruc7258(0);

}




/*----------------------------------------------------------------------------*/
/**@brief   led7娈垫暟鐮佺?″垵濮嬪寲
   @param   void
   @return  void
   @author  Change.tsai
   @note    void led7_init(void)
*/
/*----------------------------------------------------------------------------*/
static const u32 timer_div[] = {
    /*0000*/    1,
    /*0001*/    4,
    /*0010*/    16,
    /*0011*/    64,
    /*0100*/    2,
    /*0101*/    8,
    /*0110*/    32,
    /*0111*/    128,
    /*1000*/    256,
    /*1001*/    4 * 256,
    /*1010*/    16 * 256,
    /*1011*/    64 * 256,
    /*1100*/    2 * 256,
    /*1101*/    8 * 256,
    /*1110*/    32 * 256,
    /*1111*/    128 * 256,
};

#define APP_TIMER_CLK        64000000L//  clk_get("lsb")//  clk_get("timer")
#define MAX_TIME_CNT            0x7fff
#define MIN_TIME_CNT            0x100

#define TIMER_UNIT_MS           2
#define MAX_TIMER_PERIOD_MS     (500*TIMER_UNIT_MS)

#define TIMER_CON               BL_TIMER2->CON
#define TIMER_CNT               BL_TIMER2->CNT
#define TIMER_PRD               BL_TIMER2->PRD
#define TIMER_VETOR             IRQ_TIME2_IDX


void (*timer_led_scan)(void *param);

static void app_timer_led_scan(void (*led_scan)(void *))
{
    timer_led_scan = led_scan;
}

___interrupt
AT_VOLATILE_RAM_CODE
static void led_scan_timer_isr()
{
    static u32 cnt1 = 0;
    TIMER_CON |= BIT(14);
   if (timer_led_scan) {
        timer_led_scan(NULL);
    }
   cnt1++;
      if (cnt1 == 500) { //500ms
	//  printf("%d", cnt1);
        cnt1 = 0;
    }
}

static void  led_p08_timer_init(void)
{
    u32 prd_cnt;
    u8 timer_div_index;

    printf("------------%s :%d", __func__, __LINE__);

	for (timer_div_index = 0; timer_div_index < (sizeof(timer_div) / sizeof(timer_div[0])); timer_div_index++) {
		prd_cnt = MAX_TIMER_PERIOD_MS * (APP_TIMER_CLK / 1000000) / timer_div[timer_div_index];
		if (prd_cnt > MIN_TIME_CNT && prd_cnt < MAX_TIME_CNT) {
			break;
		}
	}

    TIMER_CNT = 0;
    TIMER_PRD = prd_cnt; //1ms
    request_irq(TIMER_VETOR, 1, led_scan_timer_isr, 0);
    TIMER_CON = (timer_div_index << 4)| BIT(0) ; //lsb clk
    printf("PRD : 0x%x / %d", TIMER_PRD, clk_get("lsb"));
	app_timer_led_scan(led_p08_scan);

}


void led_p08_updata_display_buf(u8 *buf, u32 len)
{

memcpy(LED_P08_BUF, buf, len);

}

void led_p08_Init(void)
{

	printf("LED_P08_Init\n");
	 clock_add(LCD_UI_CLK);

	LED_P08_io_Init();
  	led_p08_timer_init();

}
early_initcall(led_p08_Init);


#endif

#if UART_UPDATE_RX_CMD_EN

static protocal_frame_t  rx_protocal_frame __attribute__((aligned(4)));
static u8  ready_index;
static u8  protocal_frame_index;
static u16	uart_recv_data_count;
static bool  uart_data_ready;
static OS_SEM uart_rx_sem;

static void uart_recv_data(u8 *buf, u32 len)
{
    u16 crc, crc0, i, ch;
    /* printf("decode_len:%d\n", len); */
    /* put_buf(buf, len); */
    for (i = 0; i < len; i++) {
        ch = buf[i];
__recheck:
        if (uart_recv_data_count == 0) {
            if (ch == SYNC_MARK0) {
                rx_protocal_frame.raw_data[uart_recv_data_count++] = ch;
            }
        } else if (uart_recv_data_count == 1) {
            rx_protocal_frame.raw_data[uart_recv_data_count++] = ch;
            if (ch != SYNC_MARK1) {
                uart_recv_data_count = 0;
                goto __recheck;
            }
        } else if (uart_recv_data_count < 4) {
            rx_protocal_frame.raw_data[uart_recv_data_count++] = ch;
        } else {
            rx_protocal_frame.raw_data[uart_recv_data_count++] = ch;
            if (uart_recv_data_count == (rx_protocal_frame.data.length + SYNC_SIZE)) {
                uart_recv_data_count = 0;
                      uart_data_ready = 1;
                        os_sem_post(&uart_rx_sem);
            }
        }
    }
}





static void uart_data_decode()  
{
    if (uart_data_ready == 0) {
        return;
    }
    u8 cmd[2];
    u16 data_len=0;	
    uart_data_ready = 0;
    u16 crc0;
     u16	crc = CRC16(rx_protocal_frame.raw_data, rx_protocal_frame.data.length + SYNC_SIZE - 2);
	 memcpy(&crc0, &rx_protocal_frame.raw_data[rx_protocal_frame.data.length + SYNC_SIZE - 2], 2);

	
    if (crc0 == crc) {
        switch (rx_protocal_frame.data.data[0]) {
	case CMD_UART_DISLAYMODE:
		set_app_display_mode(rx_protocal_frame.data.data[1]);
		break;
        case CMD_UART_UPDATE_END:
        case CMD_UART_SEND_DATA:
         //   put_msg_fifo(MSG_ACT_162);
            break;
        case CMD_UART_UI_PIXEL_MATRIX:
			
            data_len = rx_protocal_frame.data.length - 1;	
	 #if P08_DRIVER_EN
            memcpy(LED_P08_BUF, rx_protocal_frame.data.data + 1, data_len);
			
            printf("CMD_UART_UI_PIXEL_MATRIX :\n");
           printf_buf(LED_P08_BUF,sizeof(LED_P08_BUF)); 
	   #endif
            break;
        case CMD_UART_UI_STRING:
			
        #if P08_DRIVER_EN
            led_p08_info.lyric_len = rx_protocal_frame.data.length - 1;
            led_p08_info.lyric_len = led_p08_info.lyric_len > 64 ? 64 : led_p08_info.lyric_len;
            memcpy(led_p08_info.lyric_info, rx_protocal_frame.data.data + 1, led_p08_info.lyric_len);
           lyrics_update_font(led_p08_info.lyric_info, led_p08_info.lyric_len, NULL);
        #endif
			
            break;
        case CMD_UART_UI_CMD: //
            u8 rotate = rx_protocal_frame.data.data[1];
            u8 flip = rx_protocal_frame.data.data[2];
             u8 scroll_speed = rx_protocal_frame.data.data[3];
			 
          #if P08_DRIVER_EN
           led_brightness = rx_protocal_frame.data.data[4];
          #endif
	    lyrics_show_status_set(scroll_speed,rotate,flip);

            cmd[0] = CMD_UART_UI_CMD;
            cmd[1] = 0;
            os_time_dly(1);
             uart_update_tx_packet(0, cmd, 0, sizeof(cmd), 1);

            break;
        case CMD_UART_CHECK_ONLINE:
            cmd[0] = CMD_UART_CHECK_ONLINE;
            cmd[1] = 0;
            os_time_dly(1);
	  uart_update_tx_packet(0, cmd, 0, sizeof(cmd), 1);
            break;
        case CMD_UART_SLEEP:
			
            printf("CMD_UART_SLEEP ...\n");
		sys_enter_soft_poweroff(NULL);
            break;
        case CMD_UART_ENERGY:
         dot_show_spectrum(rx_protocal_frame.data.data + 1,data_len);
          break;
        default:
            printf("unkown cmd...\n");
            break;
        }
    } else {
        printf(rx_protocal_frame.raw_data, PROTOCAL_SIZE + SYNC_SIZE);
        /* printf_u16(crc0); */
        printf("crc not match");
        /* printf_u16(crc); */
        /* printf_u16(rx_protocal_frame[ready_index].data.length + SYNC_SIZE); */
    }

}


extern void (*uart_update_isr_callback)(void *buf, u32 len);

static void rec_task(void * priv)
{
 os_sem_create(&uart_rx_sem, 1);

 while (1)
 	 {
 	 
	    os_sem_pend(&uart_rx_sem, 100);
	    uart_data_decode();
		
 	  }
}

void uart_updata_rx_Init(void)
{

	printf("uart_updata_rx_Init\n");
       os_task_create(rec_task, NULL, 3, 128, 128, "updata_rx");
     uart_update_isr_callback=uart_recv_data;

}

early_initcall(uart_updata_rx_Init);

#endif

