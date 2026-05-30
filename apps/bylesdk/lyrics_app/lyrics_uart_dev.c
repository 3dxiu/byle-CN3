#include "app_config.h"
#include "system/includes.h"
#include "cpu.h"
#include "common/app_common.h"
#include "asm/uart_dev.h"
#include "gpio.h"
#include "event.h"
#include "led_lyric.h"
#include "lyrics_api.h"
#include "byle_include.h"


#if TCFG_LRC_LYRICS_ENABLE


#if(DOT_LED_TYPE==DOT_60821_UART_LED)



void displayCmdframe(u8 Cmd, u8* Buf, u8 Len)
{
	u8 CheckSum;
	u8 RespHead[Len+6];
	u8 LenTemp;
	u8 Lenoffset=0;

	RespHead[Lenoffset++] = FRAME_HEAD;
	RespHead[Lenoffset++] = Cmd;
	RespHead[Lenoffset++] = Len;
	if(Len)
	{
		memcpy(RespHead+Lenoffset,Buf, Len);
		Lenoffset+=Len;
	}
	RespHead[Lenoffset++]=FRAME_END;

	lyrics_uart_send(RespHead, Lenoffset);

}
#endif


#ifdef LYRICS_TO_UART_ENABLE


void uart_display_text(u8 *text,u16 len)
{
 
#if(DOT_LED_TYPE==DOT_60821_UART_LED)
    displayCmdframe(DISPLAY_CMD,text,len);
   #endif
}
#define BYTE_HI4(w)         (((w & 0xf0) >> 4)) //(w&0xF0)
#define BYTE_LO4(w)          (w&0x0F)

void uart_display_ram(u8 *ram,u16 len)
{
#if(DOT_LED_TYPE==DOT_60821_UART_LED)
    u16 r_len=0;
   u8 panel_ram[LED_WIDTH*2];
   
    for(u16 i=0;i<len/3;i++)
    	{
         panel_ram[4*i]=ram[3*i];  // 1 列
         panel_ram[4*i+1]=BYTE_LO4(ram[3*i+1]);		 
         panel_ram[4*i+2]=BYTE_HI4(ram[3*i+1])+((ram[3*i+2]&0x0f)<<4);// 2列
         panel_ram[4*i+3]=BYTE_HI4(ram[3*i+2]);	
	 r_len+=4;
    	}
		
    displayCmdframe(RAM_CMD,panel_ram,r_len);
   #endif
}

void uart_display_seting(u8 *data,u16 len)
{

#if(DOT_LED_TYPE==DOT_60821_UART_LED)
  data[3]=data[3]*3/10; //  
  if(data[1]>3)
  	data[1]=3;
  
   displayCmdframe(SET_CMD,data,len);
  #endif

}
void lyrics_scroll_control(u8 flag)
{

  //  gdisContrl.lyrics_scroll_flag = flag;
}


void lyrics_update_font(u8 *str, u16 len, LRC_SHOW_INFO *show_info)
{     
	static u8 lyric_info[APP_TEXT_LEN];
	static u8 lyric_len=0;


       if(memcmp(lyric_info,str,len)||len!=lyric_len)
       	{
       	
	memset(lyric_info,0x00,APP_TEXT_LEN);
	 memcpy(lyric_info,str,len);
	 lyric_len=len;
	 printf("lyric_info=%s %d\n",lyric_info,lyric_len);
	 
     #ifdef LYRICS_TO_UART_ENABLE
        uart_display_text(str,len);
        #endif
       	}

}

void lyrics_tws_sync_muisc_info(void)
{
    bt_music_info.lyric_len = bt_music_info.tws_lyric_len;
    memcpy(bt_music_info.lyric_info, bt_music_info.tws_lyric_info, bt_music_info.tws_lyric_len);
    lyrics_update_font(bt_music_info.lyric_info, bt_music_info.lyric_len, NULL);
	
}

void lyrics_bt_muisc_info_set(u8 *info, u16 len)
{

    bt_music_info.lyric_len = (len < 150) ? len : 150;
    memcpy(bt_music_info.lyric_info, info, bt_music_info.lyric_len);
  //  lyrics_update_font(bt_music_info.lyric_info, bt_music_info.lyric_len, NULL);

}



void lyrics_show_status_set(u16 scroll_speed, u8 rotate, u8 flip)
{

    lyrics_update_font(bt_music_info.lyric_info, bt_music_info.lyric_len, NULL);
	
}


#define LED_UART_DATA_LEN         8//   256
static u8 lyrics_uart_cbuf[LED_UART_DATA_LEN] __attribute__((aligned(4)));
const uart_bus_t *lyrics_uart_bus ;  
static u8 lyrics_tx_buf[LED_WIDTH*2+20];

void lyrics_uart_send(u8 *data, u16 len)
{
 //   puts("dis_data:\n");
	//printf_buf(data, len);
       memcpy(lyrics_tx_buf, data,len);
	if(lyrics_uart_bus)
	{
        lyrics_uart_bus->write(lyrics_tx_buf, len);		//把数据写到DMA
         }

}

const  struct uart_platform_data_t lyrics_uart_arg =
{
	.tx_pin = LYRICS_UATR_TX_PIN ,//
	.rx_pin = NO_CONFIG_PORT ,//
	.rx_cbuf = lyrics_uart_cbuf,
	.rx_cbuf_size =LED_UART_DATA_LEN ,
	.frame_length =  LYRICS_UATR_TX_FRAME_LEN,
	.rx_timeout =10,
	.isr_cbfun = NULL,
	.baud =  LYRICS_UART_BAUD,
	.is_9bit = 0,
};
/**
 * @brief  协议串口初始化函数
 * @param  Null
 * @return Null
 * @note   在MCU初始化代码中调用该函数
 */
const u8 test_table[LED_DISPLAY_RAM_LEN]=
{
0xFE,0x01,0x00,0x00,0xE0,0x0F,0x00,0xE0,0x1F,0x00,0xE0,0x1F,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
};




void lyrics_uart_init(void)
{
//	os_sem_create(&wifi_tx_sem, 0);
    printf("display_uart_init\n");

    lyrics_uart_bus =uart_dev_open(&lyrics_uart_arg);
    if (lyrics_uart_bus != NULL) {
        printf("led_uart_bus() success\n");
		
	//gAppdisinfo.app_disp_flag=2;
	//	memset(test_table,0xff,LED_DISPLAY_RAM_LEN);
//	uart_display_ram(test_table,LED_DISPLAY_RAM_LEN);
    }



}

#endif
#endif



