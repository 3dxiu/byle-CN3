/**********************************Copyright (c)**********************************

*********************************************************************************/
/**
 * @file    byle_api.c

******************************************************************************/

#include "app_config.h"
#include "system/includes.h"
#include "cpu.h"
#include "common/app_common.h"
#include "asm/uart_dev.h"
#include "gpio.h"
#include "event.h"
#include "byle_include.h"


u8 is_uart_cmd=0;

#if  BYLE_UATR_ENABLE
#if defined(BYLE_UATR_TX_PIN)
extern void printf_buf(u8 *buf, u32 len);

#ifndef BYLE_UATR_TX_FRAME_LEN
#define BYLE_UATR_TX_FRAME_LEN  32
#endif


#ifndef BYLE_UATR_RX_FRAME_LEN
#define BYLE_UATR_RX_FRAME_LEN  32
#endif

#ifndef UART_DATA_LEN
#define UART_DATA_LEN     64
#endif


static u8 uart_cbuf[UART_DATA_LEN] __attribute__((aligned(4)));
 // OS_SEM byle_rx_sem;
   cbuffer_t  byle_cmd_rx_cbuffer;
   u8 *byle_cmd_r_buf;
   cbuffer_t  byle_cmd_tx_cbuffer;
   u8 *byle_cmd_t_buf;
   OS_SEM uart_rx_sem;
   OS_SEM uart_tx_sem;


#ifndef  UART_RX_CBUF_LEN
#define UART_RX_CBUF_LEN      UART_DATA_LEN*2
#endif

#ifndef  UART_TX_CBUF_LEN
#define UART_TX_CBUF_LEN      UART_DATA_LEN*2
#endif


 uart_bus_t *byle_uart_bus ;     //*!这里只是定义3个串口 具体对应串口几 看 uartx_arg 填写的串口
   OS_MUTEX uart_mutex;



void byle_uart_dev_tx(u8 *data, u16 len)
{
    os_mutex_pend(&uart_mutex, 0);
#ifdef BYLE_UATR_TX_PIN
if(byle_uart_bus&&len>0)
	{
	
	  (byle_uart_bus)->write(data, len);		//把数据写到DMA
	  
	 }
#endif
        os_mutex_post(&uart_mutex);
}



void uart_rx_data_save(u8 *data, u16 len)
{

u16 w_len=cbuf_write(&(byle_cmd_rx_cbuffer), data, len);
if(len!=w_len)
	{
 printf("over=%d %d :\n",len,w_len);
	}
os_sem_post(&uart_rx_sem); 	
//printf_buf(data, len);



}




static void uart_isr_hook(void *arg, u32 status)
	{
		const uart_bus_t *ubus = arg;
		u8 uart_rxbuf[UART_DATA_LEN];
		u32 uart_rxcnt = 0;
	
		
		if (status == UT_RX||status == UT_RX_OT) {
			uart_rxcnt = ubus->read(uart_rxbuf, UART_DATA_LEN, 0);
			if(uart_rxcnt)
				{
                      #ifdef BYLE_LIB_CMD_UART_EN
                      	byle_lib_cmd_uart_rx(uart_rxbuf,uart_rxcnt);
                      	#endif
			 #ifdef BYLE_UART_CMD_TO_BLE	
			 user_ble_tx_data(uart_rxbuf,uart_rxcnt);
			 #endif
			   uart_rx_data_save(uart_rxbuf,uart_rxcnt);
				}
			}
	
		  if(status==UT_TX)
		  {
		 //printf("tx");
		  }
	}



#ifdef  KWS_SDK_UATR_ENABLE 
const  struct uart_platform_data_t byle_uart_arg =
{
.tx_pin = Kws_uart_baud_tx ,//
.rx_pin = Kws_uart_baud_rx ,//*!这里选择实际串口 串口2无DMA模式 rx_cbuf 必须为NULL rx_cbuf_size必须为0 否则注册失败
.rx_cbuf = uart_cbuf,
.rx_cbuf_size = UART_DATA_LEN,
.frame_length = BYLE_UATR_RX_FRAME_LEN,
.rx_timeout =BYLE_UATR_TIME_OUT,
.isr_cbfun = uart_isr_hook,
.baud = Kws_uart_baud_rate,
.is_9bit = 0,
};

#else
const  struct uart_platform_data_t byle_uart_arg =
{
	.tx_pin = BYLE_UATR_TX_PIN ,//
	.rx_pin = BYLE_UATR_RX_PIN ,//*!这里选择实际串口 串口2无DMA模式 rx_cbuf 必须为NULL rx_cbuf_size必须为0 否则注册失败
	.rx_cbuf = uart_cbuf,
	.rx_cbuf_size = UART_DATA_LEN,
	.frame_length = BYLE_UATR_RX_FRAME_LEN,
	.rx_timeout =BYLE_UATR_TIME_OUT,
	.isr_cbfun = uart_isr_hook,
	.baud = BYLE_UART_BAUD,
	.is_9bit = 0,
};
#endif


void uart_rx_task(void)
{

       while(1)        
       {
	   os_sem_pend(&uart_rx_sem, 10);

	    byle_uart_service();
       }

}


void uart_tx_task(void)
{
	static u8 tx_uart_buf[BYLE_UATR_TX_FRAME_LEN];
        u8 txlen=0;
       while(1)        
       {
	   os_sem_pend(&uart_tx_sem, 0);


	  txlen= cbuf_get_data_len(&(byle_cmd_tx_cbuffer));
	  	if(txlen>BYLE_UATR_TX_FRAME_LEN)
	  		{
	          txlen=BYLE_UATR_TX_FRAME_LEN;
			  os_sem_post(&uart_tx_sem);  
	  		}
	   cbuf_read(&(byle_cmd_tx_cbuffer),tx_uart_buf,txlen);	
          byle_uart_dev_tx(tx_uart_buf,txlen); 

       }

}



void byle_uart_init(void)
{
	int  err=0;


	printf("byle_uart_init..................................................................444444444\n");
       byle_cmd_r_buf= malloc(UART_RX_CBUF_LEN);
       ASSERT(byle_cmd_r_buf, "byle_cmd_r_buf malloc err\n");
       cbuf_init(&(byle_cmd_rx_cbuffer), byle_cmd_r_buf, UART_RX_CBUF_LEN);

       byle_cmd_t_buf= malloc(UART_RX_CBUF_LEN);
       ASSERT(byle_cmd_t_buf, "byle_cmd_t_buf malloc err\n");
       cbuf_init(&(byle_cmd_tx_cbuffer), byle_cmd_t_buf, UART_TX_CBUF_LEN);

	os_sem_create(&uart_tx_sem, 0);
       os_sem_create(&uart_rx_sem, 0);
      os_mutex_create(&uart_mutex);
       byle_uart_bus =uart_dev_open(&byle_uart_arg);

    if (byle_uart_bus != NULL) {
        printf("byle_uart_init() success baud =%d \n",BYLE_UART_BAUD);
       
	    int  err=task_create(uart_rx_task, NULL, "uart_rx");
		if (err != OS_NO_ERR) {
			printf("%s creat fail %x\n", __FUNCTION__,	err);
		}

		
		  err=task_create(uart_tx_task, NULL, "uart_tx");
		if (err != OS_NO_ERR) {
				printf("%s creat fail %x\n", __FUNCTION__,	err);
			}


    }
   else
   {
   

	   printf("uart_dev_open() error 000000000000000000000\n");
   }
	
//	sys_s_hi_timer_add(NULL,test_uart,1000);

}
static u8 rx_cnt=0;
void  byle_uart_service(void)
{
	u8 Temp;
	u16 CheckSum;
	u16 CheckSum1;
	u8 i;
        unsigned short offset = 0;
	static s16  SlaveRxIndex=-2;
        static  u16 rx_value_len = 0;
	unsigned char byle_data_process_buf[FRAME_DATA_LEN]; 
	
	while(cbuf_get_data_len(&(byle_cmd_rx_cbuffer))>0)
	{
                       cbuf_read(&(byle_cmd_rx_cbuffer),&Temp,1);	

       

			//  put_u8hex(Temp);
			
                         #if defined(KWS_SDK_UATR_ENABLE)&&defined(UART_TX_AS_RX_CMD)
                        if(kws_sdk_rx_data_handle(Temp))
                          SlaveRxIndex=-2;
           		#endif
				
			if(SlaveRxIndex == -2)
			{
			
				if(Temp == FRAME_HEAD1)       
				{
				offset=0;		
				
				byle_data_process_buf[offset++] = Temp; 
                              #ifdef FRAME_HEAD2
				SlaveRxIndex = -1;	
				#else
				SlaveRxIndex =0;	
				#endif
				
				}
		
					
				
			}
			
                      #ifdef FRAME_HEAD2
 			else if(SlaveRxIndex == -1)
 				{
 					if(Temp == FRAME_HEAD2)	   
 					{
 					
					byle_data_process_buf[offset++] = Temp; 
 					SlaveRxIndex = 0;	
 					}
					else
						SlaveRxIndex=-2;
						
 					
 				}
                       #endif

			else  
			{
				      byle_data_process_buf[offset++] = Temp; 
					SlaveRxIndex++;
					
		                      if(SlaveRxIndex==(FRAME_DATA_LEN-2)
                                                 #ifdef FRAME_END
						&&Temp==FRAME_END
                                                  #endif
                                             )
		                      	{
	                           	SlaveRxIndex = -2;
						printf("ok\n");
                                           #if defined(KWS_SDK_UATR_ENABLE)&&defined(UART_TX_AS_RX_CMD)
						rx_cnt=0;
					    #endif
						
					byle_rx_data_handle(byle_data_process_buf);
					
		                      	}
				  else    if(SlaveRxIndex>FRAME_DATA_LEN)
				  {
					 printf("er");
					 SlaveRxIndex = -2;

				  }
			}
	}
}
#endif
void byle_uart_tx(u8 *data, u16 len)
{

u16 w_len=cbuf_write(&(byle_cmd_tx_cbuffer), data, len);
if(len!=w_len)
	{
 printf("over=%d %d :\n",len,w_len);
	}
os_sem_post(&uart_tx_sem); 	
//printf_buf(data, len);






}

void uart_send_cmd(u8 command, u8 *data)
{
   
  unsigned char	tx_cmd_table[FRAME_DATA_LEN]={FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,0x00,0x00,0x00,0x00,0x00,FRAME_END};
 u8 i;
 tx_cmd_table[CMD_OFSET]=command;
 tx_cmd_table[DATA1_OFSET]=data[0]; 
 tx_cmd_table[DATA2_OFSET]=data[1]; 
 for ( i = 0; i < CHECK_SUM_OFSET; i++) 
{	 
 tx_cmd_table[CHECK_SUM_OFSET]+=tx_cmd_table[i];
 tx_cmd_table[CHECK_SUM_OFSET+1]^= tx_cmd_table[i];	
}
 byle_uart_tx(tx_cmd_table,BYLE_UART_SEND_USER_CMD_TABLE);
 printf_buf(tx_cmd_table,BYLE_UART_SEND_USER_CMD_TABLE);

}


#if defined(KWS_SDK_UATR_ENABLE)&&defined(UART_TX_AS_RX_CMD)
unsigned char sdk_uart_rx[KWS_UART_CMD_LEN]; 


bool  kws_sdk_rx_data_handle(u8 data)
{
          sdk_uart_rx[rx_cnt++]=data;
		  
        if(rx_cnt==KWS_UART_CMD_LEN)
        	{
			rx_cnt=0;

			for(u8 i=0;i<KWS_UART_TABLE_LEN;i++)
			{
			 for(u8 j=1;j<=KWS_UART_CMD_LEN;j++)
			 	{
			 	
               			 if(sdk_uart_rx[j-1]==kws_sdk_uart_cmd_table[i][j])
               			 	{
               			 	if(j==KWS_UART_CMD_LEN)
               			 		{
                                               printf("kws_sdk_uart_RX cmd %d:\n",i);
                                               is_uart_cmd=1;
                                               user_handle_action(i+1); 	 
                                               is_uart_cmd=0;
						return 1;
               			 		}
                                       
               			 	}
					 else
						 	break;
			 	}
           		
			}
                

        	}
  return 0;
}


#endif





#define   SET_ASR_TIMEOUT_CMD  0Xa0
#define    KWS_SET_TONE_STATUS  0Xa1

void byle_rx_data_handle(u8 *data)
{
u8 i;
	u8 resp_data[2];

	printf("cmd=%x\n",data[CMD_OFSET]);
	printf("data=%x\n",data[DATA1_OFSET]);

   switch(data[CMD_OFSET])
   	{
   	
     #ifdef AEC_UATR_ENABLE
     
     	case  KWS_SET_AEC_EN:
     		
     		printf("set aec_state=%x\n",data[DATA1_OFSET]);
     		set_aec_state(data[DATA1_OFSET]);
     		
     	  break ;
     	  case	KWS_GET_AEC_EN:
     	 resp_data[0]=get_aec_state();
     	 printf("get_aec_state=%x\n",resp_data[0]);
     	  uart_send_cmd(KWS_SET_AEC_EN,resp_data);
     	break ;
     
     
      #endif

	#if  defined(BYLE_CMD_KWS)
   	 case KWS_SET_TONE_STATUS:
	 	set_tone_play_state(data[DATA1_OFSET]);
	 break ;
	 #endif
        #ifdef FAN_APP_UART_CMD_EN
 	  case  FAN_APP_UART_CMD:
           user_fan_motor_uart_handle(data[DATA1_OFSET],data+DATA2_OFSET,2);
           #endif
          break ;

	 #ifdef VOLUME_UART_CMD	  
          case VOLUME_UART_CMD: 
	extern void user_set_app_audio_volume(u8 volume_val);
	user_set_app_audio_volume(data[DATA1_OFSET]);
	  break ;
         #endif
	 #ifdef TONE_ON_OFF_CMD
	 case TONE_ON_OFF_CMD :
		MyContrl.vioce_off=data[DATA1_OFSET];
		my_user_save_info();
             break ;
        #endif
		 
         #if defined(BYLE_KWS_ASR)||defined(BYLE_CMD_KWS)
         case KWS_INDEX_CMD :
	 is_uart_cmd=1;
	user_handle_action(data[DATA1_OFSET]-1);	 
	is_uart_cmd=0;
	 break ;
         #endif
	 #if defined(BYLE_KWS_ASR)
	  case SET_ASR_TIMEOUT_CMD :
            byle_kws_timer_out_set(data[DATA1_OFSET]);
	break ;
	#endif
		   
	 #if defined(TONE_UART_CMD)&&KWS_TONE_EN&&defined(BYLE_KWS_ASR)	  
          case TONE_UART_CMD :
         #ifdef TONE_CMD_TABLE
         	for(i=0;i<BYLE_KWS_IDEX_TONE_NONE;i++)
         	{
         	if(tone_cmd_table[i]==data[DATA1_OFSET])
         		{
         		
         		 kws_play_tone(i);
         		}
         	}
	
         #endif
		   break ;
         #endif

   	}
}

#endif
void byle_uart_data_handle(void)
{



}


