
#include "app_config.h"
#include "system/includes.h"
#include "audio_dec.h"
#include "clock_cfg.h"
#include "byle_tts.h"
#include "app_task.h"
#include "byle_include.h"


#if BYLE_AI_VOICE_EN
#ifndef BYLE_AI_AUDIO_CODING_TYPE
#define BYLE_AI_AUDIO_CODING_TYPE  AUDIO_CODING_MSBC
#endif
#ifndef BYLE_AI_AUDIO_SAMPLE_RATE 
#define BYLE_AI_AUDIO_SAMPLE_RATE  16000
#endif

  struct byle_ai_voice	*gbyle_ai_voice=NULL;
 #define   BYLE_AUDIO_CBUF_LEN             SEND_ENC_FRAME_LEN_NUMBER*62

  struct byle_ai_audio {
       u8 enable; 	 
        u8 frame_cnt;	   
	   u16 frame_len;
	   cbuffer_t cbuffer;
	   struct  ai_fmt  codefmt;
       u8 audio_buf[BYLE_AUDIO_CBUF_LEN];
	   u8 frame_buf[255][BLE_FRAME_LEN];// 
  };

 struct byle_ai_audio   *gbyle_tx_audio=NULL;
 struct byle_ai_audio   *gbyle_tx2_audio=NULL;
 struct byle_ai_audio   *gbyle_rx_audio=NULL;


 __attribute__((weak)) 
 int user_ble_audio_tx_data( u8 *data, u16 len)
 {
 
 
 }
 __attribute__((weak)) 
 int user_ble_audio_tx2_data( u8 *data, u16 len)
 {
 
 
 }


 void ai_fmt_dump(struct ai_fmt *codefmt)
{

 printf("ai_type:%d\n", codefmt->ai_type);
 printf("quality:%d\n", codefmt->quality);
 printf("complexity:%d\n", codefmt->complexity);
 printf("channel:%x\n", codefmt->channel);
 printf("complexity:%x\n", codefmt->bit_rate);
 printf("sample_rate:%x\n", codefmt->sample_rate);
 printf("coding_type:%x\n", codefmt->coding_type);
 printf("mic_irq_point_unit:%x\n", codefmt->mic_irq_point_unit);
 }

 
 cbuffer_t ble_audio_rx_cbuffer;
 u8 *ble_audio_rx_buf;

int	get_ai_rx_audio_len(void)
  	{
  	
	if(gbyle_rx_audio==NULL)
		return 0;
	return cbuf_get_data_len(&(gbyle_rx_audio->cbuffer));
  	}


  int	get_ai_rx_audio(u8 *data ,u16 len)
 {
   u16 r_len=0;

		if(gbyle_rx_audio==NULL)
			return r_len;

   
            if(cbuf_get_data_len(&(gbyle_rx_audio->cbuffer))<=len)
		  return r_len;
             r_len=cbuf_read(&gbyle_rx_audio->cbuffer, data,len);
	      if (r_len != len) {
			   printf("rd :%d-%d ",r_len,len);
			   }   
 
           return r_len;
 }

 
 void  ai_audio_rx_dec(u8 *data ,u16 len)
{
	 int wlen = cbuf_write(&gbyle_rx_audio->cbuffer, data, len);		   
	  if (wlen != len) {
			  printf("auido in :%d-%d ",wlen,len);
			  }   


}

 
 void ai_rx_audio_int(struct ai_fmt *codefmt)
   {
      if(gbyle_rx_audio==NULL)
      {
        gbyle_rx_audio = malloc(sizeof(struct byle_ai_audio));
         cbuf_init(&(gbyle_rx_audio->cbuffer), gbyle_rx_audio->audio_buf, BYLE_AUDIO_CBUF_LEN);
		 if(codefmt==NULL)
	 	{
	    struct ai_fmt setcodefmt;
	   setcodefmt.coding_type=BYLE_AI_AUDIO_CODING_TYPE;
	   setcodefmt.sample_rate=BYLE_AI_AUDIO_SAMPLE_RATE;
	   setcodefmt.quality=1;
	   setcodefmt.ai_type=0;
	   setcodefmt.complexity=0;
	   setcodefmt.channel=AUDIO_CH_MIX;
	   setcodefmt.bit_rate=64;
	   setcodefmt.mic_irq_point_unit=128;
	    set_ai_rx_audio_codefmt(&setcodefmt);
	 	}
	 else
	 	{
	    set_ai_rx_audio_codefmt(codefmt);
	 	}
      }
   }

 void ai_rx_audio_unint(void)
 	{
	 if(gbyle_rx_audio)
       {
       
       free(gbyle_rx_audio);
       gbyle_rx_audio=NULL;
       }


 	}

 void ai_rx_audio_enable(u8 en)
 	{
	 if(gbyle_rx_audio)
		{
		 gbyle_rx_audio->enable=en;

		}

 	}



 bool is_ai_rx_audio_en(void)
 	{
	 if(gbyle_rx_audio==NULL)
      return 0;
      return gbyle_rx_audio->enable;

 	}
 void ai_rx_audio_rsp_status(void)
 {
   u8 cmd_rsp_buffer[50];
   u8 len=0;
 
	 cmd_rsp_buffer[len++]=is_ai_rx_audio_en();
	 if(gbyle_rx_audio)
	 	{
     	 len+=sizeof(struct ai_fmt);
     	 memcpy(cmd_rsp_buffer+1, &gbyle_rx_audio->codefmt,sizeof(struct ai_fmt));
	 	}
	  ResponseCommand(SLAVE_GET_AI_AUDIO_RX_STATUS, cmd_rsp_buffer,len);
 
 }
 void set_ai_rx_audio_codefmt(struct ai_fmt *codefmt)
 {
if(gbyle_rx_audio)
 memcpy(&gbyle_rx_audio->codefmt,codefmt,sizeof(struct ai_fmt));
 }


void  ai_audio_rx_data(u8 *data ,u16 len)
{
 	u16 static cnt=0,rlen=0;	
	u8 mic_frame_buf[len];
	u8 static mic_frame_cnt=0,less_mic_frame_number=0,less_frame_cnt=0,buf_cnt=0;

	if(gbyle_rx_audio==NULL)
			return ;
		cnt++;
	  if(cnt%(1000/8)==0)
	  printf("ai_rx= %d ",len);
	  
	 memcpy(&gbyle_rx_audio->frame_buf[data[0]][0],data,len);// 继续缓存帧
           if(less_mic_frame_number==data[0]&&less_frame_cnt)
           	{
		 
		 printf("less frame ra %d ",data[0]);   
           	}
          else   if(mic_frame_cnt!=data[0])
          	{
		   printf("less frame rx:%d- %d ",data[0],mic_frame_cnt);	
		   less_mic_frame_number=mic_frame_cnt;//记录少的帧
		   less_frame_cnt++;// 统计少帧数量		   
		   mic_frame_cnt= data[0]+1;
		   ResponseCommand(SLAVE_GET_AI_AUDIO_FRAME, &less_mic_frame_number,1);
		   return ;
          	}		  
		 ai_audio_rx_dec(&gbyle_rx_audio->frame_buf[mic_frame_cnt][2],gbyle_rx_audio->frame_buf[data[mic_frame_cnt]][1]);
		  mic_frame_cnt= data[0]+1;

}


int get_next_frame_data_out(u8 check_frame_cnt)
{
	  static u8 get_frame_cnt=0;
	  u8 data_len=0;
	 data_len= gbyle_rx_audio->frame_buf[get_frame_cnt][1];
	 if(data_len==0)
	 	{
		 printf("less frame wait= %d ",get_frame_cnt);
	 	}
	 else 
         ai_audio_rx_dec(&gbyle_rx_audio->frame_buf[get_frame_cnt][2],data_len);
	 gbyle_rx_audio->frame_buf[get_frame_cnt][1]=0;
         return data_len;
}


 void  ai_audio_rx_data1(u8 *data ,u16 len)  //     只是缓存帧
 {
	 u16 static cnt=0,rlen=0;	 
	 u8 mic_frame_buf[len];
	 u8 static mic_frame_cnt=0,less_mic_frame_number=0,get_frame_cnt=0;
         cnt++;
	   if(cnt%(1000/8)==0)
	   printf("ai_rx= %d ",len);
            memcpy(&gbyle_rx_audio->frame_buf[data[0]][0],data,len);// 继续缓存帧
				
	   
		  if(mic_frame_cnt!=data[0])
			 {
			printf("less frame rx:%d- %d ",data[0],mic_frame_cnt);	
			less_mic_frame_number=mic_frame_cnt;//记录少的帧
			ResponseCommand(SLAVE_GET_AI_AUDIO_FRAME, &less_mic_frame_number,1);
			 }
		   
		   mic_frame_cnt= data[0]+1;

		   
               
 }




   void ai_tx2_audio_int(struct ai_fmt *codefmt)
{
	   if(gbyle_tx2_audio==NULL)
	  {
		gbyle_tx2_audio = malloc(sizeof(struct byle_ai_audio));
	   cbuf_init(&(gbyle_tx2_audio->cbuffer), gbyle_tx2_audio->audio_buf, BYLE_AUDIO_CBUF_LEN);
		 if(codefmt==NULL)
	 	{
	    struct ai_fmt setcodefmt;
	   setcodefmt.coding_type=BYLE_AI_AUDIO_CODING_TYPE;
	   setcodefmt.sample_rate=BYLE_AI_AUDIO_SAMPLE_RATE;
	   setcodefmt.quality=1;
	   setcodefmt.ai_type=0;
	   setcodefmt.complexity=0;
	   setcodefmt.channel=AUDIO_CH_MIX;
	   setcodefmt.bit_rate=64;
	   setcodefmt.mic_irq_point_unit=128;
	    set_ai_tx2_audio_codefmt(&setcodefmt);
	 	}
	 else
	 	{
	    set_ai_tx2_audio_codefmt(codefmt);
	 	}

	  }
}
   void ai_tx2_audio_unint(void)
	  {
	   if(gbyle_tx2_audio)
		 {
		 
		 free(gbyle_tx2_audio);
		 gbyle_tx2_audio=NULL;
		 }
   
   
	  }
   
   void ai_tx2_audio_enable(u8 en)
	  {
	   if(gbyle_tx2_audio)
		  {
		   gbyle_tx2_audio->enable=en;
   
		  }
   
	  }


 bool is_ai_tx2_audio_en(void)
 	{
	 if(gbyle_tx2_audio==NULL)
      return 0;
      return gbyle_tx2_audio->enable;

 	} 


 
 void ai_tx2_audio_rsp_status(void)
 {
   u8 cmd_rsp_buffer[20];
   u8 len=0;
 
	 cmd_rsp_buffer[len++]=is_ai_tx_audio_en();
	 if(gbyle_tx2_audio)
	 	{
     	 len+=sizeof(struct ai_fmt);
     	 memcpy(cmd_rsp_buffer+1, &gbyle_tx2_audio->codefmt,sizeof(struct ai_fmt));
	 	}
	  ResponseCommand(SLAVE_GET_AI_AUDIO_TX2_STATUS, cmd_rsp_buffer,len);
 
 }
  
  void set_ai_tx2_audio_codefmt(struct ai_fmt *codefmt)
  {
  if(gbyle_tx2_audio)
  memcpy(&gbyle_tx2_audio->codefmt,codefmt,sizeof(struct ai_fmt));
  }
  void ai_audio_tx2(u8 *data ,u16 len)
  {
	 u16 static cnt=0;	 
	 u8 offset=0;
      if(gbyle_tx2_audio==NULL)
     return ;
	  cnt++;
		int wlen = cbuf_write(&gbyle_tx2_audio->cbuffer, data, len); 		  
		 if (wlen != len) {
				 printf("ai in :%d-%d ",wlen,len);
				 }		 
		 
		 if(cbuf_get_data_len(&(gbyle_tx2_audio->cbuffer))>=SEND_ENC_FRAME_LEN_NUMBER*len)
		 {
  
			 offset=gbyle_tx2_audio->frame_cnt%MIC_FRAME_BUF_NUMBER;
			 gbyle_tx2_audio->frame_buf[offset][0]=gbyle_tx2_audio->frame_cnt++;
			 gbyle_tx2_audio->frame_buf[offset][1]=SEND_ENC_FRAME_LEN_NUMBER*len;
			 u16 r_len=cbuf_read(&gbyle_tx2_audio->cbuffer, &gbyle_tx2_audio->frame_buf[offset][2],SEND_ENC_FRAME_LEN_NUMBER*len);
			 //memcpy(&gbyle_tx_audio->frame_buf[offset][2],data,BLE_FRAME_LEN); 
			 //if(gbyle_tx_audio->frame_cnt!=100) 丢包测试
			 user_ble_audio_tx2_data(&gbyle_tx2_audio->frame_buf[offset][0],gbyle_tx2_audio->frame_buf[offset][1]+2);
			 if(cnt%(1000/8)==0)  
		 printf("ai_tx2= %d %d  %d ",len,gbyle_tx2_audio->frame_buf[offset][1]+2,gbyle_tx2_audio->frame_buf[offset][10]);
  
		 }
  
  }


  void ai_tx_audio_int(struct ai_fmt *codefmt)
  	{
     if(gbyle_tx_audio==NULL)
     {
     gbyle_tx_audio = malloc(sizeof(struct byle_ai_audio));
     cbuf_init(&(gbyle_tx_audio->cbuffer), gbyle_tx_audio->audio_buf, BYLE_AUDIO_CBUF_LEN);
     }
     gbyle_rx_audio->enable=1;
	 if(codefmt==NULL)
	 	{
	    struct ai_fmt setcodefmt;
	   setcodefmt.coding_type=BYLE_AI_AUDIO_CODING_TYPE;
	   setcodefmt.sample_rate=BYLE_AI_AUDIO_SAMPLE_RATE;
	   setcodefmt.quality=1;
	   setcodefmt.ai_type=0;
	   setcodefmt.complexity=0;
	   setcodefmt.channel=AUDIO_CH_MIX;
	   setcodefmt.bit_rate=64;
	   setcodefmt.mic_irq_point_unit=128;
	    set_ai_tx_audio_codefmt(&setcodefmt);
	 	}
	 else
	 	{
	    set_ai_tx_audio_codefmt(codefmt);
	 	}
	 }

  void ai_tx_audio_unint(void)
	 {
	  if(gbyle_tx_audio)
		{
		
		free(gbyle_tx_audio);
		gbyle_tx_audio=NULL;
		}
  
  
	 }
  
  void ai_tx_audio_enable(u8 en)
	 {
	  if(gbyle_tx_audio)
		 {
		  gbyle_tx_audio->enable=en;
  
		 }
  
	 }


 bool is_ai_tx_audio_en(void)
 	{
	 if(gbyle_tx_audio==NULL)
      return 0;
      return gbyle_tx_audio->enable;

 	}

 
 void ai_tx_audio_rsp_status(void)
 {
   u8 cmd_rsp_buffer[20];
   u8 len=0;
 
	 cmd_rsp_buffer[len++]=is_ai_tx_audio_en();
	 if(gbyle_tx_audio)
	 	{
     	 len+=sizeof(struct ai_fmt);
     	 memcpy(cmd_rsp_buffer+1, &gbyle_tx_audio->codefmt,sizeof(struct ai_fmt));
	 	}
	  ResponseCommand(SLAVE_GET_AI_AUDIO_TX_STATUS, cmd_rsp_buffer,len);
 
 }
  
  void set_ai_tx_audio_codefmt(struct ai_fmt *codefmt)
  {

  if(gbyle_tx_audio)
  memcpy(&gbyle_tx_audio->codefmt,codefmt,sizeof(struct ai_fmt));
  }

 
 void ai_audio_tx(u8 *data ,u16 len)
 {
 	u16 static cnt=0;	
	u8 offset=0;
    if(gbyle_tx_audio==NULL)
     return ;
	 cnt++;
	   int wlen = cbuf_write(&gbyle_tx_audio->cbuffer, data, len);			 
	    if (wlen != len) {
                printf("ai in :%d-%d ",wlen,len);
                }		
		
	    if(cbuf_get_data_len(&(gbyle_tx_audio->cbuffer))>=SEND_ENC_FRAME_LEN_NUMBER*len)
		{

         	offset=gbyle_tx_audio->frame_cnt%MIC_FRAME_BUF_NUMBER;
         	gbyle_tx_audio->frame_buf[offset][0]=gbyle_tx_audio->frame_cnt++;
         	gbyle_tx_audio->frame_buf[offset][1]=SEND_ENC_FRAME_LEN_NUMBER*len;
         	u16 r_len=cbuf_read(&gbyle_tx_audio->cbuffer, &gbyle_tx_audio->frame_buf[offset][2],SEND_ENC_FRAME_LEN_NUMBER*len);
         	//memcpy(&gbyle_tx_audio->frame_buf[offset][2],data,BLE_FRAME_LEN);	
         	//if(gbyle_tx_audio->frame_cnt!=100) 丢包测试
         	user_ble_audio_tx_data(&gbyle_tx_audio->frame_buf[offset][0],gbyle_tx_audio->frame_buf[offset][1]+2);
         //	user_ble_audio_tx2_data(&gbyle_tx_audio->frame_buf[offset][0],gbyle_tx_audio->frame_buf[offset][1]+2);
			
         	if(cnt%(1000/8)==0)  
		printf("ai_tx= %d %d  %d ",len,gbyle_tx_audio->frame_buf[offset][1]+2,gbyle_tx_audio->frame_buf[offset][10]);

		}

 }

  void ai_audio_tx_frame(u8 mic_frame_cnt)
 {
	u8 offset=0;
	
	printf("get mic_frame_cnt= %d  ",mic_frame_cnt);	  
	offset=mic_frame_cnt%MIC_FRAME_BUF_NUMBER;
	user_ble_audio_tx_data(&gbyle_tx_audio->frame_buf[offset][0],gbyle_tx_audio->frame_buf[offset][1]+1);

 }


 int byle_ai_voice_open(struct ai_fmt *codefmt)
 {

	 struct encoder_fmt enc_fmt;

 
	 int err;
	// u16 sr = 16000;

	if (gbyle_ai_voice) 
		{
		
		printf("byle_ai_voice_open now  \n");
		return -EFAULT;
		}

	 if (!gbyle_ai_voice) {

	 gbyle_ai_voice = malloc(sizeof(*gbyle_ai_voice));
	 if (!gbyle_ai_voice) {
		 return -ENOMEM;
	 }
	 
	 if(codefmt==NULL)	 
		  {
		 gbyle_ai_voice->codefmt.coding_type=BYLE_AI_AUDIO_CODING_TYPE;
		 gbyle_ai_voice->codefmt.sample_rate=BYLE_AI_AUDIO_SAMPLE_RATE;
		 gbyle_ai_voice->codefmt.quality=1;
		 gbyle_ai_voice->codefmt.ai_type=0;
		 gbyle_ai_voice->codefmt.complexity=0;
		 gbyle_ai_voice->codefmt.channel=AUDIO_CH_MIX;
		 gbyle_ai_voice->codefmt.bit_rate=64;
            #ifdef KWS_AEC_EN
		 gbyle_ai_voice->codefmt.mic_irq_point_unit=128;
		 #else
		 gbyle_ai_voice->codefmt.mic_irq_point_unit=320;
		 #endif
		  }
		else
			{
			memcpy(&gbyle_tx_audio->codefmt,codefmt,sizeof(struct ai_fmt));
			}

	 ai_fmt_dump(&gbyle_ai_voice->codefmt);

		
	 if( gbyle_ai_voice->codefmt.channel==AUDIO_CH_LR)
			enc_fmt.ch_num=2;
         else
			 enc_fmt.ch_num=1;
	 
	 switch (gbyle_ai_voice->codefmt.coding_type) {
	 case AUDIO_CODING_OPUS:
		 //1. quality:bitrate	  0:16kbps	  1:32kbps	  2:64kbps
		 //   quality: MSB_2:(bit7_bit6)	 format_mode	//0:百度_无头.					 1:酷狗_eng+range.
		 //   quality:LMSB_2:(bit5_bit4)	 low_complexity //0:高复杂度,高质量.兼容之前库.  1:低复杂度,低质量.
		 //2. sample_rate		  sample_rate=16k		  ignore
		 enc_fmt.quality =BIT(1);//BIT(gbyle_ai_voice->codefmt.quality)| gbyle_ai_voice->codefmt.ai_type/*| LOW_COMPLEX*/;		 
		 enc_fmt.complexity = 0;
		 fmt.sample_rate = gbyle_ai_voice->codefmt.sample_rate;
		 fmt.coding_type = gbyle_ai_voice->codefmt.coding_type;
		 fmt.channel_mode =  gbyle_ai_voice->codefmt.channel;
          
		 break;
	 case AUDIO_CODING_SPEEX:
		 enc_fmt.quality = gbyle_ai_voice->codefmt.quality;
		 enc_fmt.complexity = gbyle_ai_voice->codefmt.complexity;
		 fmt.sample_rate = gbyle_ai_voice->codefmt.sample_rate;
		 fmt.coding_type = gbyle_ai_voice->codefmt.coding_type;
		 fmt.channel_mode =  gbyle_ai_voice->codefmt.channel;
		 break;
		 
	 case AUDIO_CODING_MSBC:
         	 enc_fmt.quality =  gbyle_ai_voice->codefmt.quality;
         	 enc_fmt.complexity = gbyle_ai_voice->codefmt.complexity;
         	 fmt.sample_rate = gbyle_ai_voice->codefmt.sample_rate;
         	 fmt.coding_type = gbyle_ai_voice->codefmt.coding_type;			 
         	  fmt.channel_mode =  gbyle_ai_voice->codefmt.channel;
         	 break;

		 
	 default:
		 printf("do not support this type !!!\n");
		 err = -ENOMEM;
		 goto __exit1;
		 break;
	 }
	 
	 clock_add_set(AI_SPEECH_CLK);
	 
	 byle_audio_adc_mic_demo(gbyle_ai_voice->codefmt.sample_rate);
	 
     #ifdef BYLE_AUDIO_DEC
     err =byle_dec_open(gbyle_ai_voice->codefmt.coding_type,gbyle_ai_voice->codefmt.sample_rate);
     #endif

	 if (err) {
		 goto __exit1;
	 }
	 printf("byle_audio_mic_open   ok %d \n",gbyle_ai_voice->codefmt.sample_rate);
	 user_unmute(1);
	 gbyle_ai_voice->start=1;
	 ai_tx_audio_int(&gbyle_ai_voice->codefmt);
	 ai_rx_audio_int(&gbyle_ai_voice->codefmt);

    return 0;

 __exit1:
	printf("byle_audio_mic_open __exit1 err=%x \n",err);

	 free(gbyle_ai_voice);
	 
	 gbyle_ai_voice = NULL;

	 	}
	 return err;
 }

void byle_ai_voice_close(void)
{
	printf("byle_audio_mic_close \n");

	 if (gbyle_ai_voice) 
	 	{
	 	
        free(gbyle_ai_voice);
        gbyle_ai_voice = NULL;
		 byle_dec_close();
		 ai_rx_audio_unint();
		 ai_tx_audio_unint();
	 	}

}

bool  is_byle_ai_voice_run(void)
{
	if (gbyle_ai_voice&&gbyle_ai_voice->start==1) 
		{
         return 1;
		}
	return 0;

}

int get_byle_ai_packet_type(void)
{
	return 1;
}

int byle_ai_suspend_resume(int flag)
{


}
void byle_ai_set_rx_notify(u8 *addr, void *priv, void (*notify)(void *))
{

}


void ai_voice_rsp_status(void)
{
  u8 cmd_rsp_buffer[20];
  u8 len=0;

	cmd_rsp_buffer[len++]=is_byle_ai_voice_run();
	cmd_rsp_buffer[len++]=is_ai_rx_audio_en();
	cmd_rsp_buffer[len++]=is_ai_tx_audio_en();
	cmd_rsp_buffer[len++]=is_ai_tx2_audio_en();
	 ResponseCommand(SLAVE_GET_AI_AUDIO_STATUS, cmd_rsp_buffer,len);

}

u16 ai_voice_Process(u16  Cmd,u8* CmdData,u8 datalen)
{
	 u8   cmd_rsp_buffer[30];
	u8 ret = BLE_PARSE_SUCCESS;


	switch (Cmd)
	{
	 case  SLAVE_SET_AI_AUDIO_START:// 	   0x2400
	 byle_ai_voice_open(CmdData);
		break;
	 case  SLAVE_SET_AI_AUDIO_STOP://		   0x2401
	     byle_ai_voice_close();
	      break;
	 case  SLAVE_GET_AI_AUDIO_FRAME:// 		0x2402
	     ai_audio_tx_frame(CmdData[0]);
	     break;
	 case  SLAVE_SET_AI_AUDIO_ENC_FMT:// 				   0x2403
	 
	 if (gbyle_ai_voice) 
	 	{
	     memset(&gbyle_ai_voice->codefmt, CmdData,datalen);
	      ai_fmt_dump(&gbyle_ai_voice->codefmt);
	 	}
	      break;
	 case  SLAVE_GET_AI_AUDIO_ENC_FMT ://				   0x2404
	 	 if (gbyle_ai_voice) 
	 	 	{
			 ResponseCommand(SLAVE_GET_AI_AUDIO_ENC_FMT, &gbyle_ai_voice->codefmt,sizeof(struct ai_fmt));
			 ai_fmt_dump(&gbyle_ai_voice->codefmt);
	 	 	}
	 break;
	 case  SLAVE_GET_AI_AUDIO_STATUS ://	0x0C05
          ai_voice_rsp_status();
		  break;
	  case SLAVE_SET_AI_AUDIO_RX_OPEN:
		  ai_rx_audio_int(CmdData); 
	      ai_rx_audio_rsp_status();
	  break;
	  case SLAVE_SET_AI_AUDIO_RX_CLOSE:
		  ai_rx_audio_int(CmdData); 
	      ai_rx_audio_rsp_status();
	  break;
      case SLAVE_SET_AI_AUDIO_RX_EN :
	  	ai_rx_audio_enable(CmdData[0]);
	    ai_rx_audio_rsp_status();
	  	break;
	  case SLAVE_GET_AI_AUDIO_RX_STATUS:
		  ai_rx_audio_rsp_status();
		  break;
	 case SLAVE_SET_AI_AUDIO_TX_OPEN:
		  ai_tx_audio_int(CmdData); 
	      ai_tx_audio_rsp_status();
	  break;
	  case SLAVE_SET_AI_AUDIO_TX_CLOSE:
		  ai_tx_audio_int(CmdData); 
	      ai_tx_audio_rsp_status();
	  break;	
      case SLAVE_SET_AI_AUDIO_TX_EN :
	  	ai_tx_audio_enable(CmdData[0]);		
	    ai_tx_audio_rsp_status();
	  	break;
		case SLAVE_GET_AI_AUDIO_TX_STATUS:
			ai_tx_audio_rsp_status();
			break;

	  case SLAVE_SET_AI_AUDIO_TX2_OPEN:
		  ai_tx2_audio_int(CmdData); 
	      ai_tx2_audio_rsp_status();
	  break;
	  case SLAVE_SET_AI_AUDIO_TX2_CLOSE:
		  ai_tx2_audio_int(CmdData); 
	      ai_tx2_audio_rsp_status();
	  break;			
      case SLAVE_SET_AI_AUDIO_TX2_EN :
	  	ai_tx2_audio_enable(CmdData[0]);		
	    ai_tx2_audio_rsp_status();
	  	break;
		case SLAVE_GET_AI_AUDIO_TX2_STATUS:
			ai_tx2_audio_rsp_status();
	break;

		
	}

	return ret;
}


int byle_ai_voice_msg(int msg)
	{
	
	
	
	  switch (msg) {
	
	  case MSG_AI_ES_ON_OFF:
	  	
		break;
	

		default:
		  break;
	  }
	  return 0;
	}




#endif


