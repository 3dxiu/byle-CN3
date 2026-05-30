#include "app_config.h"
#include "system/includes.h"
#include "app_task.h"
#include "system/event.h"
#include "avctp_user.h"
#include "cpu.h"
#include "cpu_includes.h"
#include "clock_cfg.h"
#include "byle_include.h"


#ifdef KWS_AEC_EN
#define    AEC_FRAME_SIZE    (128)
#define    AEC_FRAME_LEN      AEC_FRAME_SIZE*4
#define    AEC_BUF_LEN           1024*4


 
  byle_aec_ctl  gbyle_aec_ctl;
u16 set_aec_timeout_id=0;
 u8 last_state=0;
void set_aec_timeout(void)
{
set_aec_state(last_state);
set_aec_timeout_id=0;
}


 void delay_set_aec_run(u8 state,u16 ms)
 {
 last_state=state;

  printf("	last_state  %d   aec_state=%d\n",last_state,gbyle_aec_ctl.aec_state);

 
  if(set_aec_timeout_id)
  	{
	  sys_hi_timeout_del(set_aec_timeout_id);

  	}
      set_aec_timeout_id=sys_hi_timeout_add(NULL, set_aec_timeout,ms);
 }


void set_aec_state(u8 state)
{
   u8 cmd_data[2];

     #ifdef  BYLE_CMD_KWS

	 
	 printf("  set_aec_state%d  %d\n",state,gbyle_aec_ctl.aec_state);
  if(state!=gbyle_aec_ctl.aec_state)
  	{
  	
	gbyle_aec_ctl.aec_state=state;
      cmd_data[0]=gbyle_aec_ctl.aec_state;
        if(tone_get_dec_status())
         cmd_data[1]=0;
        else
        cmd_data[1]=gVar.is_audio_on;
	#ifdef BYLE_UATR_ENABLE
         uart_send_cmd(KWS_SET_AEC_EN,cmd_data);
	#endif
        #ifdef BYLE_LIB_CMD_UART_EN
	uartResponseCommand(SLAVE_USER_KWS_SET_AEC_EN, cmd_data,2);
	#endif
  	}
   #endif
     #if(KWS_AEC_EN==kwsB_AEC_ES)
            #if TCFG_APP_MUSIC_EN
             if(APP_MUSIC_TASK==app_get_curr_task())
            kwsB_aec_es_set(0);
           else
            kwsB_aec_es_set(1);
           #endif
     #endif
   last_state= gbyle_aec_ctl.aec_state;


}

void cmd_set_aec_state(u8 state)
{

gbyle_aec_ctl.aec_state=state;
last_state= gbyle_aec_ctl.aec_state;

}
void wakup_set_aec_state(void)
{

	  u8 cmd_data[2];

	  if(gbyle_aec_ctl.aec_state==AEC_RUN)
		  {
		  
		  gbyle_aec_ctl.aec_state=AEC_STOP; 	   
		
				 printf(" cmd wakup_set_aec_state%d \n",gbyle_aec_ctl.aec_state);
				 
                        #if(KWS_AEC_EN==UART_AEC)
		                  os_time_dly(2);
				 cmd_data[0]=gbyle_aec_ctl.aec_state;
                                cmd_data[1]=gVar.is_audio_on;

                             #ifdef BYLE_UATR_ENABLE
				 uart_send_cmd(KWS_SET_AEC_EN,cmd_data);
                               #endif
                              #ifdef BYLE_LIB_CMD_UART_EN
                              uartResponseCommand(SLAVE_USER_KWS_SET_AEC_EN, cmd_data,2);
                              #endif
			   #endif
		  }
   
}

  u8  get_aec_state(void)
  {

   
   return gbyle_aec_ctl.aec_state;
  }




 void aec_rx_cb(s16 *data, int len)
{


	   if(gbyle_aec_ctl.aec_state==AEC_RUN)
	 	{
	         int wlen = cbuf_write(&gbyle_aec_ctl.input_cbuffer, data, len);			 
		  if (wlen != len) {
                printf("mic :%d-%d",wlen,len);
                }
              if(cbuf_get_data_len(&gbyle_aec_ctl.input_cbuffer)>=AEC_FRAME_LEN)		
         	os_sem_post(&gbyle_aec_ctl.aec_sem);		
                     
	 	}




}

 int exchangelr(s16 *data, int len)
 {
	 s16 tmp_l,tmp_r;
 
			 for(u16 i=0; i<len/2; i++) ///lrlrlr......
			 {
			 tmp_l = data[i*2];
			 tmp_r = data[i*2+1];
			 data[i*2] = tmp_r;
			 data[i*2+1] = tmp_l;
			 }
 
 
 
 return len/2;
 }


int byle_aec_run(void)
{
u16  nAECOut_len = 0, tx_len=0;
u8  input_buf[AEC_FRAME_LEN];
u8 aecOutput[AEC_FRAME_LEN/2+4];

u16 len=cbuf_read(&gbyle_aec_ctl.input_cbuffer, input_buf,AEC_FRAME_LEN);

 if (AEC_FRAME_LEN <=len) {
	                      nAECOut_len=kwsB_aec_run(input_buf,aecOutput,AEC_FRAME_SIZE);										 
                          #ifdef MIC_ES_TO_DAC_EN
                          int wlen = app_audio_output_write(aecOutput, nAECOut_len);
                          if (wlen != nAECOut_len) {
                          printf("wlen:%d-%d",wlen,nAECOut_len);
                          }
                          #endif
						 #if defined(AEC_UATR_TX_PIN)&&defined(AEC_UATR_ENABLE)
					     aec_audio_tx(aecOutput,nAECOut_len);
						 #endif
					   #ifdef BYLE_KWS_ASR
					   byle_kws_audio_rx_cb(aecOutput,nAECOut_len);
					   #endif


		              if(cbuf_get_data_len(&(gbyle_aec_ctl.input_cbuffer))>=AEC_FRAME_LEN)
		              os_sem_post(&gbyle_aec_ctl.aec_sem);		
          }

 return nAECOut_len ;
}



void byle_aec_task(void)
{
			  
         while(1)
           {
           os_sem_pend(&gbyle_aec_ctl.aec_sem, 10);
           wdt_clear();
           if(gbyle_aec_ctl.aec_state==AEC_RUN)
           byle_aec_run();
	   
            }

		   
}
void aec_test()
{
static u8 es_on=0;

if(es_on)
{
es_on=0;
 kwsB_aec_es_set(0);
}
else
{
	es_on=1;
	 kwsB_aec_es_set(1);

}

}

#ifdef MIC_ES_TO_UART_EN

#define LADC_MIC_BUF_NUM        2
#define LADC_MIC_CH_NUM         1

#define ADC_IRQ_POINTS   128// 256
#define LADC_MIC_IRQ_POINTS   128//  256
#define AUDIO_ONE_BUF_LEN (ADC_IRQ_POINTS/2)
#define LADC_MIC_BUFS_SIZE      (LADC_MIC_CH_NUM * LADC_MIC_BUF_NUM * LADC_MIC_IRQ_POINTS)


struct aec_ladc_mic_demo {
	struct audio_adc_output_hdl adc_output;
	s16 adc_buf[LADC_MIC_BUFS_SIZE];	//align 4Bytes
	struct adc_mic_ch mic_ch;

};
struct aec_ladc_mic_demo *aec_ladc_mic = NULL;

 extern struct adc_platform_data adc_data;
extern struct audio_adc_hdl adc_hdl;
s16 mic_input_buf[256];
static void aec_mic_demo_output(void *priv, s16 *data, int len)
{
	 for(u16 i=0; i<len/2; i++) ///lrlrlr......
			 {			
			 mic_input_buf[i*2] = data[i];
			 mic_input_buf[i*2+1] = 0;
			 }
			 
	aec_rx_cb(mic_input_buf,len*2);
}
 ___interrupt
 static void adc_audio_irq_handler()
 {

	 if (BL_AUDIO->ADC_CON & BIT(7)) {
		 BL_AUDIO->ADC_CON |= BIT(6);
		 if ((BL_AUDIO->ADC_CON & BIT(5)) && (BL_AUDIO->ADC_CON & BIT(4))) {
			 audio_adc_irq_handler(&adc_hdl);

		 }
	 }
 }
void aec_audio_adc_mic_demo(u16 sr)
 {

	 printf("aec_audio_adc_mic_demo:%d\n", sr);
	 if (aec_ladc_mic == NULL) {
	 aec_ladc_mic = zalloc(sizeof(struct aec_ladc_mic_demo));
	 if (aec_ladc_mic)
	 {

            #ifdef EN_MIC_BIAS_IO_PORT
            MIC_BIAS_POWER(1);
           #endif
		   byle_mic_analog_init(adc_data.mic_ldo_vsel, adc_data.mic_bias_res);
          audio_adc_mic_open(&aec_ladc_mic->mic_ch, AUDIO_ADC_MIC_CH, &adc_hdl);
		 audio_adc_mic_set_sample_rate(&aec_ladc_mic->mic_ch, sr);
		 audio_adc_mic_set_gain(&aec_ladc_mic->mic_ch, MIC_GAIN);
		 audio_adc_mic_set_buffs(&aec_ladc_mic->mic_ch, aec_ladc_mic->adc_buf, LADC_MIC_IRQ_POINTS * 2, LADC_MIC_BUF_NUM);
		 aec_ladc_mic->adc_output.handler = aec_mic_demo_output;
		 aec_ladc_mic->adc_output.priv = &adc_hdl;
		 audio_adc_add_output_handler(&adc_hdl, &aec_ladc_mic->adc_output);
		 audio_adc_mic_start(&aec_ladc_mic->mic_ch);
		    byle_audio_irq_init(adc_audio_irq_handler);
		 printf("aec audio_adc_mic_start OK:%d\n", sr);
           #ifdef  MIC_ES_TO_DAC_EN
          app_audio_output_samplerate_set(16000);
          app_audio_output_start();
		  #endif
	 }

	 }
 }

#endif


int kwsinitAec(void)
{
  int err = 0;

gbyle_aec_ctl.input_buf=malloc(AEC_BUF_LEN);
cbuf_init(&(gbyle_aec_ctl.input_cbuffer), gbyle_aec_ctl.input_buf, AEC_BUF_LEN);
os_sem_create(&gbyle_aec_ctl.aec_sem, 0);


#if(KWS_AEC_EN==kwsB_AEC||KWS_AEC_EN==kwsB_AEC_ES||KWS_AEC_EN==kwsB_ES)

#if(KWS_AEC_EN==kwsB_ES)
int nSize=40*1024;
#endif

#if(KWS_AEC_EN==kwsB_AEC)
int nSize=30*1024;
#endif

#if(KWS_AEC_EN==kwsB_AEC_ES)
int nSize=40*1024;
#endif

printf("kwsinitAec  ram nSize :%u\n",nSize);

#ifdef  EC_ES_SUPPORT_SEPERATE_MEM
 nSize=32*1024;
void *pBuffer =malloc(nSize);
int nSize1=4*1024;
void *pBuffer1 =malloc(nSize1);
printf("nSize1 :%u  nSize2 :%u\n",nSize,nSize1);
kwsBinitAec(nSize,pBuffer,nSize1,pBuffer1);	  
#else

void *pBuffer =malloc(nSize);
kwsBinitAec(nSize,pBuffer);	  
#endif
clock_add_set(ASR_CLK);
err=task_create(byle_aec_task, NULL, "byle_aec");
if (err != OS_NO_ERR) {
	printf("%s creat fail %x\n", __FUNCTION__,  err);
}
#endif	





#ifdef AEC_UATR_ENABLE
//aec_uart_init();
#if  KWS_TONE_EN==0
set_aec_state(AEC_STOP);
#else
set_aec_state(AEC_KWS_STOP);

#endif
#endif

#ifdef MIC_ES_TO_UART_EN
aec_audio_adc_mic_demo(16000);
gbyle_aec_ctl.aec_state=AEC_RUN;
#endif

//sys_hi_timer_add(NULL, aec_test, 5000); // 测试降噪效果 用USB audio 耳机监听
//aec_test();



printf("kwsinitAec ok ram:%u\n",xPortGetFreeHeapSize());
return 0;


}


 void	aecCmdProcess(u16  Cmd,u8* CmdData,u8 datalen)
 	{
	u8 resp_data[3];

	
	 switch(Cmd)
	 	{

    	   case  SLAVE_USER_KWS_SET_AEC_EN:
    	   printf("KWS_SET_AEC_EN=%x\n",CmdData[0]);
    	   cmd_set_aec_state(CmdData[0]);
    	   gVar.is_audio_on=CmdData[1];
        #ifdef BYLE_KWS_ASR
     	   printf("gVar.is_audio_on=%d\n",gVar.is_audio_on);
     	   set_kws_score_osffset(gVar.is_audio_on*(-2));
        #endif
    	   
    	   break ;
    	   case  SLAVE_USER_KWS_GET_AEC_EN:
    	   resp_data[0]=get_aec_state();
    	   resp_data[2]=gVar.is_audio_on;
    	   printf("KWS_GET_AEC_EN=%x\n",CmdData[0]);
          #ifdef BYLE_LIB_CMD_UART_EN
    	   uartResponseCommand(SLAVE_USER_KWS_SET_AEC_EN,CmdData,2);
	  #endif
    	   break ;
				   

	 	}

 	}
int byle_aec_msg(int msg,int value)
{

  switch (msg) {
    case MSG_BYLE_AEC_RUN:
      break;
    case MSG_BYLE_AEC_STOP:
      break;
    default:
      break;
  }
  return 0;
}


#endif

#ifdef AEC_UATR_ENABLE
OS_MUTEX aec_uart_mutex;

#ifdef AEC_UATR_TX_PIN

uart_bus_t *aec_tx_uart_bus ;
OS_SEM aec_uart_tx_sem;


#ifndef AEC_UART_DATA_LEN
#define AEC_UART_DATA_LEN      16
#endif

cbuffer_t  cmd_cbuffer;
u8 *cmd_buf;
u8 *aex_tx_buf;
static u8 aec_tx_uart_cbuf[128] __attribute__((aligned(4)));

const  struct uart_platform_data_t aec_tx_uart_arg =
{
	.tx_pin = AEC_UATR_TX_PIN ,//
	.rx_pin = -1 ,
	.rx_cbuf = aec_tx_uart_cbuf,
	.rx_cbuf_size = 128,
	.frame_length = AEC_UATR_TX_FRAME_LEN,
	.rx_timeout =AEC_UATR_TIME_OUT,
	.isr_cbfun = NULL,
	.baud = AEC_UART_BAUD,
	.is_9bit = 0,
};
void aec_uart_cmd_tx(u8 *data, u16 len)
{
	u16 w_len;

	 w_len=cbuf_write(&(cmd_cbuffer), data, len);
	if(len!=w_len)
		{
	 printf("over=%d %d :\n",len,w_len);
		}
	os_sem_post(&aec_uart_tx_sem);	


}


void aec_uart_dev_tx(u8 *data, u16 len)
{


       os_mutex_pend(&aec_uart_mutex, 0);

	if(aec_tx_uart_bus&&len>0)
	{
	(aec_tx_uart_bus)->write(data, len);		//把数据写到DMA

         }
	os_mutex_post(&aec_uart_mutex);

}
void aec_uart_tx_task(void)
{
  u8 tx_buf[64];
  int tx_len=0;

       while(1)        
       {
	   os_sem_pend(&aec_uart_tx_sem, 10);
	   
	   os_mutex_pend(&aec_uart_mutex, 0);
	   os_time_dly(1);
	   tx_len=cbuf_get_data_len(&(cmd_cbuffer));
           if(tx_len>64)
	  tx_len=64;
	  tx_len=cbuf_read(&(cmd_cbuffer), tx_buf,tx_len);
       	if(aec_tx_uart_bus)
        	{
        	(aec_tx_uart_bus)->write(tx_buf, tx_len);		//把数据写到DMA
            }	
	os_time_dly(1);
 	os_mutex_post(&aec_uart_mutex);
       }

}


void  aec_audio_tx(s16 *aecOutput, int AECOut_len)
{
	static u16 cnt=0;
	int tx_mic_len=0;
	u8	tx_buf[AECOut_len/4+8];
	int offset=0;
	s16	dec_buf[AECOut_len/2];
	 static	 struct code_state mic_pcm_enc_sta={
	  .valprev = 0,
	  .index = 0,
	  };
	static	struct code_state mic_pcm_dec_sta={
	.valprev = 0,
	.index = 0,
	};

	if(gbyle_aec_ctl.aec_state==AEC_RUN)
		{
		
     tx_buf[offset++]=AUDIO_FRAME_HEAD1;
     tx_buf[offset++]=AUDIO_FRAME_HEAD2;
         	tx_mic_len=byle_audio_code_lib(aecOutput,AECOut_len/2,tx_buf+4);
         	tx_buf[offset++]=HIBYTE(tx_mic_len);
         	tx_buf[offset++]=LOBYTE(tx_mic_len);
         	offset+=tx_mic_len;

           #ifdef AEC_UATR_ENABLE
		  aec_uart_dev_tx(tx_buf,offset);
          #endif
		 cnt++;  
		 if(cnt%(1000/2)==0) // 8ms
		{
		printf("t in%d out=%d\n",AECOut_len,offset);
		
		}		
		}
	


}


#endif

#ifdef AEC_UATR_RX_PIN
uart_bus_t *aec_rx_uart_bus ;
OS_SEM aec_uart_rx_sem;
cbuffer_t  aec_uart_rx_cbuffer;
u8 *aec_uart_r_buf;
static u8 aec_rx_uart_cbuf[AEC_UART_DATA_LEN] __attribute__((aligned(4)));

void aec_uart_rx_data(u8 *data, u16 len)
{

u16 w_len=cbuf_write(&(aec_uart_rx_cbuffer), data, len);
if(len!=w_len)
	{
 printf("over=%d %d :\n",len,w_len);
	}
os_sem_post(&aec_uart_rx_sem); 	
//printf_buf(data, len);



}

static void aec_uart_isr_hook(void *arg, u32 status)
{
    const uart_bus_t *ubus = arg;
    u8 uart_rxbuf[AEC_UART_DATA_LEN];
    u32 uart_rxcnt = 0;

	
    if (status == UT_RX||status == UT_RX_OT) {
		uart_rxcnt = ubus->read(uart_rxbuf, AEC_UART_DATA_LEN, 0);
              aec_uart_rx_data(uart_rxbuf,uart_rxcnt);
    	}

      if(status==UT_TX)
      {
	 //printf("tx");
      }
}
const  struct uart_platform_data_t aec_rx_uart_arg =
{
	.tx_pin = -1 ,//
	.rx_pin = AEC_UATR_RX_PIN ,//*!这里选择实际串口 串口2无DMA模式 rx_cbuf 必须为NULL rx_cbuf_size必须为0 否则注册失败
	.rx_cbuf = aec_rx_uart_cbuf,
	.rx_cbuf_size = AEC_UART_DATA_LEN,
	.frame_length = AEC_UATR_RX_FRAME_LEN,
	.rx_timeout =AEC_UATR_TIME_OUT,
	.isr_cbfun = aec_uart_isr_hook,
	.baud = AEC_UART_BAUD,
	.is_9bit = 0,
};

void audio_decode_rx(u8 *data, int len)
{
s16 outdata[(len-8)*4];
static u8 cnt=0;
#ifdef KWS_AEC_EN
int adpcmldeclen=byle_audio_double_decode_lib(data,len,outdata);
aec_rx_cb(outdata,adpcmldeclen);  
#endif

#ifdef RX_UART_MIC_DATA
int adpcmldeclen=byle_audio_decode_lib(data,len,outdata);
byle_kws_audio_rx_cb(outdata,adpcmldeclen);  

	 cnt++;  
		 if(cnt%(1000/2)==0) // 8ms
		{
		printf("r in%d \n",adpcmldeclen);
		
		}
#endif

}



bool  audio_rx_data_handle(u8 data)
{
	static s16  SlaveRxIndex=-3;
	static unsigned short data_len = 0;
	u16 r_len=0;
	
	 unsigned char audio_buf[AEC_UATR_RX_FRAME_LEN-4]; 
	if(SlaveRxIndex == -3)
			{
			
				 if(data == AUDIO_FRAME_HEAD1)	   
				{
				
			//	put_u8hex(data);
				SlaveRxIndex = -2;	
				
				return 0;
				}
			   
				
			}
			
 			else if(SlaveRxIndex == -2)
 				{
 				
					 if(data == AUDIO_FRAME_HEAD2)	
 					{
 					
 					SlaveRxIndex =-1;	
					
					return 1;
 					}
				    else
					SlaveRxIndex = -3;	
						
 					
 				}
			else if(SlaveRxIndex == -1)
 				{
 				data_len=data<<8;
 				SlaveRxIndex=0;	
				return 1;
 				}
			else if(SlaveRxIndex ==0)
 				{
 				data_len+=data;
				r_len=cbuf_get_data_len(&(aec_uart_rx_cbuffer));
				 if(r_len<data_len)
				 	{
					//printf("c=%d %d\n",r_len,data_len);
				        os_sem_pend(&aec_uart_rx_sem, 1);
         				 r_len=cbuf_get_data_len(&(aec_uart_rx_cbuffer));
         				 if(r_len>data_len)
         				 	r_len=data_len;
				        }	 
				 
				 if(r_len>((AEC_UATR_RX_FRAME_LEN-4)/4))
					{
					//printf("d=%d %d\n",r_len,data_len);
					if(r_len>data_len)
					r_len=data_len;
					r_len=cbuf_read(&(aec_uart_rx_cbuffer), audio_buf,r_len);
				         audio_decode_rx(audio_buf,data_len);
					}
				
				SlaveRxIndex=-3;
				
                                  if(r_len==data_len)
                                  {
                                  return 1;
                                  }
  			
				return 0;
 				}

					

	


return 0;


}

void  aec_uart_service(void)
{
	u8 Temp;
	u16 CheckSum;
	u16 CheckSum1;
	u8 i;
        unsigned short offset = 0;
	static s16  SlaveRxIndex=-2;
        static  u16 rx_value_len = 0;
	
	while(cbuf_get_data_len(&(aec_uart_rx_cbuffer))>0)
	{
            cbuf_read(&(aec_uart_rx_cbuffer),&Temp,1);	
          #ifdef AEC_UATR_ENABLE
          if(audio_rx_data_handle(Temp)&&SlaveRxIndex==-2)
          continue;
          #endif
          #ifdef BYLE_LIB_CMD_UART_EN
          byle_cmd_buf_rx_data(&Temp,1) ;
          #endif
          if(Temp!=AUDIO_FRAME_HEAD1)
          put_u8hex(Temp);
			
			
	}
}


void aec_uart_rx_task(void)
{

       while(1)        
       {
	   os_sem_pend(&aec_uart_rx_sem, 10);

	    aec_uart_service();
       }

}
#endif

void aec_uart_init(void)
{

	printf("aec_uart_init\n");

	
	os_mutex_create(&aec_uart_mutex);

#ifdef AEC_UATR_TX_PIN
     aec_tx_uart_bus =uart_dev_open(&aec_tx_uart_arg);
    if (aec_tx_uart_bus != NULL) {
        printf("tx aec_uart_init() success baud =%d \n",AEC_UART_BAUD);
		
	     cmd_buf= malloc(64);
	     ASSERT(cmd_buf, "cmd_r_buf malloc err\n");
	     cbuf_init(&(cmd_cbuffer), cmd_buf, 64);
		os_sem_create(&aec_uart_tx_sem, 0);
		  int  err=task_create(aec_uart_tx_task, NULL, "aec_tx");
	  if (err != OS_NO_ERR) {
		  printf("%s creat fail %x\n", __FUNCTION__,  err);
	  }
    }
   else
   {
	   printf(" tx uart_dev_open() error \n");
   }
#endif
#ifdef AEC_UATR_RX_PIN
   
aec_uart_r_buf= malloc(AEC_UART_RX_CBUF_LEN);
ASSERT(aec_uart_r_buf, "aec_uart_r_buf malloc err\n");
cbuf_init(&(aec_uart_rx_cbuffer), aec_uart_r_buf, AEC_UART_RX_CBUF_LEN);


os_sem_create(&aec_uart_rx_sem, 0);

  int  err=task_create(aec_uart_rx_task, NULL, "aec_rx");
	  if (err != OS_NO_ERR) {
		  printf("%s creat fail %x\n", __FUNCTION__,  err);
	  }

  aec_rx_uart_bus =uart_dev_open(&aec_rx_uart_arg);
 if (aec_rx_uart_bus != NULL) {
	 printf("rx aec_uart_init() success baud =%d \n",AEC_UART_BAUD);
 }
else
{
	printf("rx aec uart_dev_open() error \n");
}
#endif
	

}








#endif

