#include "audio_dec.h"
#include "audio_splicing.h"
#include "audio_enc.h"
#include "app_config.h"
#include "system/includes.h"
#include "media/pcm_decoder.h"
#include "system/includes.h"
#include "effectrs_sync.h"
#include "application/audio_eq_drc_apply.h"
#include "app_config.h"
#include "audio_config.h"
#include "audio_dec.h"
#include "app_config.h"
#include "app_main.h"
#include "audio_enc.h"
#include "clock_cfg.h"
#include "asm/dac.h"
#include "byle_include.h"


#ifdef EN_MIX_AUDIO_SEND


static u32 tx_data_count;
static u32 enc_data_count;

#ifdef BYLE_AUDIO_ENC



   extern struct audio_encoder_task *encode_task;
   //static struct audio_encoder_task *encode_task = NULL;
   
#define ENC_ADC_BUF_NUM        (2)
#define ENC_ADC_IRQ_POINTS   (320)
//#define ENC_ADC_IRQ_POINTS     ((MIX_AUDIO_SAMPLERATE/1000)*4)

#define ENC_ADC_BUFS_SIZE      (ENC_ADC_BUF_NUM * ENC_ADC_IRQ_POINTS)
  
#define MIC_ENC_IN_SIZE		(ENC_ADC_IRQ_POINTS * 2)
#define MIC_ENC_OUT_SIZE    (ENC_ADC_IRQ_POINTS)
   
   struct byle_audio_enc_hdl {
	   struct audio_encoder encoder;
	   OS_SEM pcm_frame_sem;
	   u8 output_frame[MIC_ENC_OUT_SIZE];
	   u8  pcm_frame[MIC_ENC_IN_SIZE];
	   u8 frame_size;
	   u8 in_cbuf_buf[MIC_ENC_IN_SIZE * 8];
	   cbuffer_t pcm_in_cbuf;
	   
	   volatile u8 need_resume;
   };
   
   static struct byle_audio_enc_hdl *byle_audio_enc = NULL;
   

   
   void byle_audio_enc_resume(void)
   {
	   if (byle_audio_enc) {
		   os_sem_post(&byle_audio_enc->pcm_frame_sem);
	   }
   }
   
   static int byle_audio_enc_pcm_get(struct audio_encoder *encoder, s16 **frame, u16 frame_len)
   {
	   int pcm_len = 0;
	   if (byle_audio_enc == NULL) {
		   r_printf("byle_audio_enc NULL\n");
		   return 0;
	   }
   
   
	   /* putchar('!'); */
	   if ((&byle_audio_enc->pcm_in_cbuf)->data_len < frame_len) {
		//  putchar('#'); 
		   os_sem_set(&byle_audio_enc->pcm_frame_sem, 0);
		   os_sem_pend(&byle_audio_enc->pcm_frame_sem, 10);
		   if (byle_audio_enc == NULL) {
			   printf("byle_audio_enc is NULL\n");
			   return 0;
		   }
	   }
   
	   pcm_len = cbuf_read(&byle_audio_enc->pcm_in_cbuf, byle_audio_enc->pcm_frame, frame_len);
	   if (pcm_len != frame_len) {
		  printf("L:%d %d\n",pcm_len,frame_len); 
	   }
	   /* putchar('D'); */
   
	   *frame = byle_audio_enc->pcm_frame;
	   return pcm_len;
   }
   
   static void byle_audio_enc_pcm_put(struct audio_encoder *encoder, s16 *frame)
   {
   }
   
   static const struct audio_enc_input byle_audio_enc_input = {
	   .fget = byle_audio_enc_pcm_get,
	   .fput = byle_audio_enc_pcm_put,
   };
   
   static int byle_audio_enc_probe_handler(struct audio_encoder *encoder)
   {
	   return 0;
   }
   
   
   
   
   static int byle_audio_enc_output_handler(struct audio_encoder *encoder, u8 *frame, int len)
   {
   
      static u16 cnt1=0;
	   if (encoder == NULL) {
		   r_printf("encoder NULL");
	   }
	   wdt_clear();

	   cnt1++;
	
	 enc_data_count+=len;

	 
	 if ((&byle_audio_enc->pcm_in_cbuf)->data_len>=MIC_ENC_IN_SIZE)
          	{
//	putchar('F'); 
	byle_audio_enc->need_resume=0;
	  audio_encoder_resume(&byle_audio_enc->encoder);
	  byle_audio_enc_resume();
          	}
         else
         	{
			// putchar('H'); 
			 byle_audio_enc->need_resume=1;
         	}
	 
          #ifdef ENABLE_A7169_AUDIO_TX
        // 	a7169_send_audio_data(frame,len);
          #endif   
	   return len;
   }
   
   const static struct audio_enc_handler byle_audio_enc_handler = {
	   .enc_probe = byle_audio_enc_probe_handler,
	   .enc_output = byle_audio_enc_output_handler,
   };
   
   static void byle_audio_enc_event_handler(struct audio_decoder *decoder, int argc, int *argv)
   {
	   printf("byle_audio_enc_event_handler:0x%x,%d\n", argv[0], argv[0]);
	   switch (argv[0]) {
	   case AUDIO_ENC_EVENT_END:
		   puts("AUDIO_ENC_EVENT_END\n");
		   break;
	   }
   }
   
   
   
   static void byle_audio_enc_in_put(s16 *data, int len)
   {
   
   static u16 cnt1=0;
	   if (byle_audio_enc) {

	
	
		tx_data_count+=len;
		   u16 wlen = cbuf_write(&byle_audio_enc->pcm_in_cbuf, data, len);
		   if (wlen != len) {
			   printf("@:%d \n",len); 
		   }
		 if(byle_audio_enc->need_resume&&((&byle_audio_enc->pcm_in_cbuf)->data_len>=MIC_ENC_IN_SIZE))
		 	{
			 byle_audio_enc->need_resume=0;
		//	 putchar('A'); 
               	        audio_encoder_resume(&byle_audio_enc->encoder);
			byle_audio_enc_resume();
		 	}
	

		 
	   }
   }
   
   
   
#define HIGHT_COMPLEX		0
#define LOW_COMPLEX			(BIT(4))
   

   int audio_byle_audio_enc_open(u32 code_type)
   {
	   int err;
	   struct audio_fmt fmt;
   
	   switch (code_type) {
	   case AUDIO_CODING_OPUS:
		   //1. quality:bitrate 	0:16kbps	1:32kbps	2:64kbps
		   //	quality: MSB_2:(bit7_bit6)	   format_mode	  //0:百度_无头.				   1:酷狗_eng+range.
		   //	quality:LMSB_2:(bit5_bit4)	   low_complexity //0:高复杂度,高质量.兼容之前库.  1:低复杂度,低质量.
		   //2. sample_rate 		sample_rate=16k 		ignore
		   fmt.quality =BIT(1)/*| LOW_COMPLEX*/;
		   
		   fmt.complexity = 0;
		   fmt.sample_rate = MIX_AUDIO_SAMPLERATE;
		   fmt.coding_type =AUDIO_CODING_OPUS;
		   break;
	   case AUDIO_CODING_SPEEX:
		   fmt.quality = 5;
		   fmt.complexity = 2;
		   fmt.sample_rate = MIX_AUDIO_SAMPLERATE;
		   fmt.coding_type = AUDIO_CODING_SPEEX;
		   break;
	   default:
		   printf("do not support this type !!!\n");
		   return -1;
		   break;
	   }
   
	   audio_encoder_task_open();
	   if (!byle_audio_enc) {
		   byle_audio_enc = zalloc(sizeof(*byle_audio_enc));
		   if (!byle_audio_enc) {
			   printf("byle_audio_enc NULL !!!\n");
		   }
		   memset(byle_audio_enc, 0x00, sizeof(*byle_audio_enc));
	   }
   
	   cbuf_init(&byle_audio_enc->pcm_in_cbuf, byle_audio_enc->in_cbuf_buf, MIC_ENC_IN_SIZE * 8);
	   os_sem_create(&byle_audio_enc->pcm_frame_sem, 0);
	   audio_encoder_open(&byle_audio_enc->encoder, &byle_audio_enc_input, encode_task);
	   audio_encoder_set_handler(&byle_audio_enc->encoder, &byle_audio_enc_handler);
	   audio_encoder_set_fmt(&byle_audio_enc->encoder, &fmt);
	   audio_encoder_set_event_handler(&byle_audio_enc->encoder, byle_audio_enc_event_handler, 0);
	   audio_encoder_set_output_buffs(&byle_audio_enc->encoder, byle_audio_enc->output_frame,
									  sizeof(byle_audio_enc->output_frame), 1);
	   int start_err = audio_encoder_start(&byle_audio_enc->encoder);
   
         byle_audio_enc->need_resume=1;
	   printf("byle_audio_enc_open ok %d\n", start_err);
   
   
	   return 0;
   }
   
   
   int audio_byle_audio_enc_close()
   {
	   if (!byle_audio_enc) {
		   return -1;
	   }
	   printf("audio_byle_audio_enc_close\n");
	   byle_audio_enc_resume();
	   audio_encoder_close(&byle_audio_enc->encoder);
   
	   audio_encoder_task_close();
   
	   free(byle_audio_enc);
	   byle_audio_enc = NULL;
   
	   printf("audio_byle_audio_enc_close end\n");
	   return 0;
   }
   
#endif





static u32 my_mix_audio_mixer_check_sr(struct audio_mixer *mixer, u32 sr)
{
    return MIX_AUDIO_SAMPLERATE;
}

static int my_mix_prob_handler(struct audio_stream_entry *entry,  struct audio_data_frame *in)
{
   // pcm_dual_mix_to_dual(in->data, in->data, in->data_len);
    return 0;
}


 struct audio_stream_entry mix_audio_send_entry; // 音频流入口

 static int audio_emitter_data_handler(struct audio_stream_entry *entry,  struct audio_data_frame *in,struct audio_data_frame *out)
 {
	int wlen =in->data_len;
	static u8 cnt1=0;
          cnt1++;
    // 对数据进行处理
 //   put_buf(in->data, 8);
//   printf("au:%d",in->data_len);


       #ifdef ENABLE_A7169_AUDIO_TX

        #ifdef BYLE_AUDIO_ENC
      byle_audio_enc_in_put(in->data,in->data_len);
	#else   
         a7169_send_audio_data(in->data,in->data_len);
	#endif
       #endif	
        #ifdef HELLO_AH
        if(hello_var.hello_audio_role==AH_AUDIO_SEND)
        		{
        		cbuf_write(&(hello_var.audio_sbc_rx_cbuffer), in->data, in->data_len);
        		}
        #endif
            return wlen;
        }

static  void mix100MSTimer(void) 
{
	if (tx_data_count) 
	 {
	   printf(" audio Tx_data: %d.%02d KB/s \n", tx_data_count /1000, tx_data_count % 1000);
		  tx_data_count = 0;
	}
	
		if (enc_data_count) 
		 {
		   printf(" audio enc_data_count: %d.%02d KB/s \n", enc_data_count /1000, enc_data_count % 1000);
			  enc_data_count = 0;
		}

}
#ifndef MIX_AUDIO_SAMPLERATE
#define MIX_AUDIO_SAMPLERATE  MIC_EFFECT_SAMPLERATE
#endif

        void my_mix_init(struct audio_mixer *mix, s16 *mix_buf, u16 buf_size)
        {
            if (mix == NULL) {
                return ;
            }
            audio_mixer_open(mix);
            audio_mixer_set_event_handler(mix, NULL);
            audio_mixer_set_check_sr_handler(mix, my_mix_audio_mixer_check_sr);
            /*初始化mix_buf的长度*/
            audio_mixer_set_output_buf(mix, mix_buf, buf_size);
            u8 ch_num = audio_output_channel_num();
            audio_mixer_set_channel_num(mix, 1);
            // 固定采样率输出
            audio_mixer_set_sample_rate(mix, MIXER_SR_SPEC, MIX_AUDIO_SAMPLERATE);

            #ifdef BYLE_AUDIO_ENC
		  audio_byle_audio_enc_open(AUDIO_CODING_OPUS);
            #endif
		
            mix->entry.prob_handler = my_mix_prob_handler;
           mix_audio_send_entry.data_handler = audio_emitter_data_handler;
            struct audio_stream_entry *entries[8] = {NULL};
            u8 entry_cnt = 0;
            entries[entry_cnt++] = &mix->entry;
			
            entries[entry_cnt++] = &mix_audio_send_entry;
           // audio_stream_add_entry(entries[entry_cnt-1 ], &mix_audio_send_entry);
            mix->stream = audio_stream_open(mix, audio_mixer_stream_resume);
            audio_stream_add_list(mix->stream, entries, entry_cnt);
			sys_s_hi_timer_add(NULL, mix100MSTimer, 1000);
	   printf("my_mix_init444444444444444444444444444444\r\n");
        }

#endif



   

