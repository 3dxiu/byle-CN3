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
#include "myuserall.h"
#include "asm/dac.h"


#ifdef EN_MIX_AUDIO_SEND
//#define MIX_AUDIO_DEC_DAC_MIN_DELAY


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


//////////////////////////////////////////////////////////////////////////////
#define AUDIO_REV_BUF_LEN           1024*2
extern struct audio_dac_hdl dac_hdl;

struct my_dec_hdl {
struct audio_stream *stream;	// 音频流
//struct audio_decoder	decoder; // 解码器
struct pcm_decoder decoder; 	// pcm解码句柄
struct audio_res_wait wait; 	// 资源等待句柄
struct audio_mixer_ch mix_ch;	// 叠加句柄
struct audio_eq_drc *eq_drc;//eq drc句柄
struct audio_dac_channel *dac;

cbuffer_t audio_rx_cbuffer;
u8 *audio_r_buf;
u32 id; 			// 唯一标识符，随机值
u32 start : 1;		// 正在解码
u32 data_start : 1;		// 正在解码
u16  sample_rate;

volatile u8 need_resume;
};
static int audiodecodestartcnt = 0;
static int noaudiodecodestopcnt = 0;
static u8  user_play=1;

static void my_dec_close(void);

//////////////////////////////////////////////////////////////////////////////

struct my_dec_hdl *my_dec = NULL; // linein解码句柄



//////////////////////////////////////////////////////////////////////////////

/*----------------------------------------------------------------------------*/
/**@brief	 linein解码释放
@param
@return
@note
*/
/*----------------------------------------------------------------------------*/
void my_dec_relaese()
{
if (my_dec) {

printf("my_dec_relaese\n");
audio_decoder_task_del_wait(&decode_task, &my_dec->wait);
clock_remove(AUDIO_CODING_PCM);
local_irq_disable();

free(my_dec);
my_dec = NULL;
local_irq_enable();
}
}

/*----------------------------------------------------------------------------*/
/**@brief	 linein解码事件处理
@param	 *decoder: 解码器句柄
@param	 argc: 参数个数
@param	 *argv: 参数
@return
@note
*/
/*----------------------------------------------------------------------------*/
static void my_dec_event_handler(struct audio_decoder *decoder, int argc, int *argv)
{
switch (argv[0]) {
case AUDIO_DEC_EVENT_END:
if (!my_dec) {
log_i("my_dec handle err ");
break;
}

if (my_dec->id != argv[1]) {
log_w("my_dec id err : 0x%x, 0x%x \n", my_dec->id, argv[1]);
break;
}

my_dec_close();
//audio_decoder_resume_all(&decode_task);
break;
}
}


/*----------------------------------------------------------------------------*/
/**@brief	 linein解码数据输出
@param	 *entry: 音频流句柄
@param	 *in: 输入信息
@param	 *out: 输出信息
@return	 输出长度
@note	 *out未使用
*/
/*----------------------------------------------------------------------------*/
static int my_dec_data_handler(struct audio_stream_entry *entry,
					   struct audio_data_frame *in,
					   struct audio_data_frame *out)
{
struct audio_decoder *decoder = container_of(entry, struct audio_decoder, entry);
struct pcm_decoder *pcm_dec = container_of(decoder, struct pcm_decoder, decoder);
struct my_dec_hdl *dec = container_of(pcm_dec, struct my_dec_hdl, decoder);
if (!dec->start) {
return 0;
}
audio_stream_run(&decoder->entry, in);
return decoder->process_len;
}

/*----------------------------------------------------------------------------*/
/**@brief	 linein解码数据流激活
@param	 *p: 私有句柄
@return
@note
*/
/*----------------------------------------------------------------------------*/
static void my_dec_out_stream_resume(void *p)
{
struct my_dec_hdl *dec = p;
audio_decoder_resume(&dec->decoder.decoder);
}

/*----------------------------------------------------------------------------*/
/**@brief	 linein解码激活
@param
@return
@note
*/
/*----------------------------------------------------------------------------*/
static void my_dec_resume(void)
{
if (my_dec) {
audio_decoder_resume(&my_dec->decoder.decoder);
}
}
int my_audio_rx_data(u8 *data ,u8 len)
{
    int wlen = len;
if(user_play)
{
        if (my_dec&&my_dec->start)
        {
       
      	  if (my_dec->need_resume) {
      		  printf(" need_resume =%d\n",audiodecodestartcnt);

			if(++audiodecodestartcnt>2)
				{
				my_dec->data_start=0;
                   		  my_dec->need_resume = 0;
				  audiodecodestartcnt=0;
                   		  audio_decoder_resume(&my_dec->decoder.decoder);
                   		  printf(" need_resume  OK\n");
				}
      	  } 
	 else
	 	{
	 	
		   audiodecodestartcnt=0;
		   noaudiodecodestopcnt=0;
      	             cbuf_write(&(my_dec->audio_rx_cbuffer), data, len);
		      if(wlen != len)
		 	{
			  printf("my full:%d-%d\n", wlen, len);
		        }
		      if(my_dec->data_start==0)
		   	{
		   	if(cbuf_get_data_size(&my_dec->audio_rx_cbuffer)>AUDIO_REV_BUF_LEN/2)
		   		{
                     	         printf("  my_dec->start\n");
  			          my_dec->data_start=1;
		   		}
		   	}
                
                	
	 	}
        }
        else   if(++audiodecodestartcnt>5)
       {
       
	   audiodecodestartcnt=0;
        my_dec_open(AUDIO_CODING_PCM,MIX_AUDIO_SAMPLERATE);
        if(gVar.bt_is_disable==0)
        	{
		usr_timeout_add(NULL, user_exist_bt,2000, 0);	
         
        	}
      
        }
}

}

void my_dec_suspend(void)
{
	printf(" audio_decoder_suspend \n");
	/*if(gVar.bt_is_disable)
	  {
	user_resume_bt();
	  }*/

	audio_decoder_suspend(&my_dec->decoder.decoder);

}



int my_audio_read(void *priv, void *data, u32 len)
{
int r_len=0;
int err = 0;
//static u8 last_data[512];
      if(my_dec->data_start) 
      {
         r_len = cbuf_get_data_size(&my_dec->audio_rx_cbuffer);
         if (r_len) {
            r_len = r_len > len ? len : r_len;
            r_len = cbuf_read(&my_dec->audio_rx_cbuffer, data, r_len);
            if (!r_len) {
         	   putchar('U');
            }
         }
      }

if (r_len == 0) {
   r_len=len;
   memset(data,0,len);
//memcpy(data,last_data,len);
          if(my_dec->data_start)
          {
          if(++noaudiodecodestopcnt>500)
          {
          	printf(" no data =%d\n",noaudiodecodestopcnt);
          	my_dec->need_resume = 1;
          	usr_timeout_add(NULL, my_dec_suspend,20, 0);	
          	noaudiodecodestopcnt=0;
          }
          if (noaudiodecodestopcnt<3) 
          printf(" m =%d\n",len);
          else
          	{
		  my_dec->data_start=0;
          	}
          }
}



return r_len;
}



void my_eq_drc_close(struct audio_eq_drc *eq_drc)
{
#if TCFG_EQ_ENABLE
#if TCFG_LINEIN_MODE_EQ_ENABLE
if (eq_drc) {
audio_eq_drc_close(eq_drc);
eq_drc = NULL;
clock_remove(EQ_CLK);
#if TCFG_DRC_ENABLE
#if TCFG_LINEIN_MODE_DRC_ENABLE
clock_remove(EQ_DRC_CLK);
#endif
#endif
}
#endif
#endif
return;
}


static void my_dec_close(void)
{
if (my_dec&&my_dec->start) {
my_dec->start = 0;
audiodecodestartcnt=0;

pcm_decoder_close(&my_dec->decoder);

my_eq_drc_close(my_dec->eq_drc);
printf("my_eq_drc_close\n");

audio_mixer_ch_close(&my_dec->mix_ch);

#if SYS_DIGVOL_GROUP_EN
sys_digvol_group_ch_close("music_linein");
printf("sys_digvol_group_ch_close\n");

#endif // SYS_DIGVOL_GROUP_EN


// 先关闭各个节点，最后才close数据流
if (my_dec->stream) {
audio_stream_close(my_dec->stream);
my_dec->stream = NULL;
printf("audio_stream_close\n");

}
my_dec_relaese();
clock_set_cur();
printf("my_dec_close ok \n");

}
}


/*----------------------------------------------------------------------------*/
/**@brief	 pc模式 eq drc 打开
@param	 sample_rate:采样率
@param	 ch_num:通道个数
@return	 句柄
@note
*/
/*----------------------------------------------------------------------------*/
void *my_eq_drc_open(u16 sample_rate, u8 ch_num)
{

#if TCFG_EQ_ENABLE
struct audio_eq_drc *eq_drc = NULL;
struct audio_eq_drc_parm effect_parm = {0};

#if TCFG_LINEIN_MODE_EQ_ENABLE
effect_parm.eq_en = 1;

#if TCFG_LINEIN_MODE_DRC_ENABLE
effect_parm.drc_en = 1;
effect_parm.drc_cb = drc_get_filter_info;
#endif


if (effect_parm.eq_en) {
effect_parm.async_en = 1;
effect_parm.out_32bit = 1;
effect_parm.online_en = 1;
effect_parm.mode_en = 1;
}

effect_parm.eq_name = song_eq_mode;
#if TCFG_EQ_DIVIDE_ENABLE
effect_parm.divide_en = 1;
#endif

effect_parm.ch_num = ch_num;
effect_parm.sr = sample_rate;
effect_parm.eq_cb = eq_get_filter_info;
eq_drc = audio_eq_drc_open(&effect_parm);

clock_add(EQ_CLK);
if (effect_parm.drc_en) {
clock_add(EQ_DRC_CLK);
}
#endif
return eq_drc;
#endif
return NULL;
}
extern struct audio_dac_channel default_dac ;

/*----------------------------------------------------------------------------*/
/**@brief	 计算输入采样率
@param
@return	 采样率
@note
*/
/*----------------------------------------------------------------------------*/
static int my_audio_input_sample_rate(void *priv)
{
struct linein_dec_hdl *dec = (struct linein_dec_hdl *)priv;
int sample_rate =my_dec->sample_rate;

return sample_rate;
}
extern const int config_mixer_en ;
extern void *mix_out_automute_entry ;
void mix_out_automute_open();


int my_dec_start()
{
int err;
struct my_dec_hdl *dec = my_dec;
struct audio_mixer *p_mixer = &mixer;

if (!my_dec) {
return -EINVAL;
}
printf("my_dec_start:%d\n");

err = pcm_decoder_open(&dec->decoder, &decode_task);
if (err) {
goto __err1;
}

printf("pcm_decoder_open:%d\n");

pcm_decoder_set_event_handler(&dec->decoder, my_dec_event_handler, dec->id);
pcm_decoder_set_read_data(&dec->decoder, my_audio_read, NULL);
pcm_decoder_set_data_handler(&dec->decoder, my_dec_data_handler);



#ifndef MIX_AUDIO_DEC_DAC_MIN_DELAY		
// 设置叠加功能
audio_mixer_ch_open_head(&dec->mix_ch, p_mixer);
audio_mixer_ch_set_no_wait(&dec->mix_ch, 1, 50); // 超时自动丢数
audio_mixer_ch_follow_resample_enable(&dec->mix_ch, dec, my_audio_input_sample_rate);
#endif
dec->eq_drc = my_eq_drc_open(dec->decoder.sample_rate, dec->decoder.output_ch_num);



// 数据流串联
struct audio_stream_entry *entries[8] = {NULL};
u8 entry_cnt = 0;
entries[entry_cnt++] = &dec->decoder.decoder.entry;

#if SYS_DIGVOL_GROUP_EN
    void *dvol_entry = sys_digvol_group_ch_open("music_linein", -1, NULL);
    entries[entry_cnt++] = dvol_entry;
#endif // SYS_DIGVOL_GROUP_EN


#if TCFG_EQ_ENABLE && TCFG_LINEIN_MODE_EQ_ENABLE
if (dec->eq_drc) 
{
entries[entry_cnt++] = &dec->eq_drc->entry;
}
#endif
#ifdef MIX_AUDIO_DEC_DAC_MIN_DELAY		
#if AUDIO_OUTPUT_AUTOMUTE
	mix_out_automute_open();
#endif


my_dec->dac = (struct audio_dac_channel *)zalloc(sizeof(struct audio_dac_channel));
if (my_dec->dac) {
	audio_fade_in_fade_out(15, 15, 1);
	audio_dac_new_channel(&dac_hdl, my_dec->dac);
	struct audio_dac_channel_attr attr;
	audio_dac_channel_get_attr(my_dec->dac, &attr);
	attr.delay_time =10;
	attr.write_mode = WRITE_MODE_BLOCK;
	attr.protect_time = 0;
	audio_dac_channel_set_attr(my_dec->dac, &attr);
	
	//app_audio_output_samplerate_set(my_dec->sample_rate);
	entries[entry_cnt++] = &my_dec->dac->entry;
	//my_dec->dac->entry.prob_handler = effect_to_dac_data_pro_handle;
        #if AUDIO_OUTPUT_AUTOMUTE
        entries[entry_cnt++] = mix_out_automute_entry;
        #endif
}
#else
entries[entry_cnt++] = &dec->mix_ch.entry;
#endif

// 创建数据流，把所有节点连接起来
dec->stream = audio_stream_open(dec, my_dec_out_stream_resume);
audio_stream_add_list(dec->stream, entries, entry_cnt);


// 设置音频输出音量
audio_output_set_start_volume(APP_AUDIO_STATE_MUSIC);

// 开始解码
dec->start = 1;
dec->data_start=0;

err = audio_decoder_start(&dec->decoder.decoder);
if (err) {
goto __err3;
}
clock_set_cur();
return 0;
__err3:
dec->start = 0;
//my_eq_drc_close(dec->eq_drc);

#ifndef MIX_AUDIO_DEC_DAC_MIN_DELAY		
audio_mixer_ch_close(&dec->mix_ch);
#endif
printf("__err3:%d\n");

if (dec->stream) {
audio_stream_close(dec->stream);
dec->stream = NULL;
}

pcm_decoder_close(&dec->decoder);
__err1:
my_dec_relaese();
return err;
}


/*----------------------------------------------------------------------------*/
/**@brief	 linein解码资源等待
@param	 *wait: 句柄
@param	 event: 事件
@return	 0：成功
@note	 用于多解码打断处理
*/
/*----------------------------------------------------------------------------*/
static int my_wait_res_handler(struct audio_res_wait *wait, int event)
{
int err = 0;
printf("my_wait_res_handler, event:%d\n", event);
if (event == AUDIO_RES_GET) {
// 启动解码
err = my_dec_start();
} else if (event == AUDIO_RES_PUT) {
// 被打断
my_dec_close();
}

return err;
}

/*----------------------------------------------------------------------------*/
/**@brief	 打开linein解码
@param	 source: 音频源
@param	 sample_rate: 采样率
@return	 0：成功
@return	 非0：失败
@note
*/
/*----------------------------------------------------------------------------*/
int my_dec_open(u32 media_type,u16 sample_rate)
{
int err;
struct my_dec_hdl *dec;

if (my_dec) {
printf("my_dec_open running%d\n", sample_rate);
return -EINVAL;
}
printf("my_dec_open .sample_rate= %d\n\n ",dec->decoder.sample_rate);


dec = zalloc(sizeof(*dec));
if (!dec) {
return -ENOMEM;
}
my_dec = dec;
dec->id = rand32();
/*
switch (media_type) {
case AUDIO_CODING_SBC:
	log_i("my_media_type:SBC");
	dec->dec.coding_type = AUDIO_CODING_SBC;
	clock_add(DEC_SBC_CLK);
	break;
case AUDIO_CODING_MP3:
	log_i("my_media_type:MP3");
	dec->dec.coding_type = AUDIO_CODING_MP3;
	clock_add(DEC_MP3_CLK);
	break;
case AUDIO_CODING_PCM:
	log_i("my_media_type:PCM");
	dec->dec.coding_type = AUDIO_CODING_PCM;
	dec->decoder.fmt.sample_rate = sample_rate;
	clock_add(DEC_PCM_CLK);
        break;

case AUDIO_CODING_OPUS:
	log_i("my_media_type:PCM");
	dec->dec.coding_type = AUDIO_CODING_OPUS;
	clock_add(DEC_MP3_CLK);
        break;

	
default:
	log_i("my_media_type unsupoport:%d", media_type);
	free(dec);
	return -EINVAL;
}
*/
dec->wait.priority = 2;
dec->wait.protect = 1;

dec->wait.preemption = 1;
dec->wait.snatch_same_prio = 1;
dec->wait.handler = my_wait_res_handler;
clock_add(AUDIO_CODING_PCM);

//dec->source = source;
dec->decoder.ch_num = 1;

dec->decoder.output_ch_num = audio_output_channel_num();
dec->decoder.output_ch_type = audio_output_channel_type();
dec->decoder.sample_rate = sample_rate;

my_dec->sample_rate= sample_rate;

my_dec->audio_r_buf = malloc(AUDIO_REV_BUF_LEN);
ASSERT(my_dec->audio_r_buf, "slave_r_buf malloc err\n");
cbuf_init(&(my_dec->audio_rx_cbuffer), my_dec->audio_r_buf, AUDIO_REV_BUF_LEN);

err = audio_decoder_task_add_wait(&decode_task, &dec->wait);


printf("err=%d	my dec->pcm_dec.sample_rate= %d\n\n ",err,dec->decoder.sample_rate);

return err;
}



   u8  AudioDecodeCmdProcess(u16  Cmd,u8* CmdData,u8 datalen)
   {
	   u8  cmd_rsp_buffer[32];
	   u8 ret = BLE_PARSE_SUCCESS;

	   printf("AudioDecode:%x\n",Cmd);
   
	   switch (Cmd)
	   {
		  case	SLAVE_SET_AUDIO_PCM_START:
			   printf("SLAVE_SET_AUDIO_PCM_START\r\n");
			   u16  sample_rate = (CmdData[0]<<8)+CmdData[1];
			    my_dec_open(AUDIO_CODING_PCM,sample_rate);
				my_dec->sample_rate= sample_rate;
			//   ResponseCommand(SLAVE_SET_AUDIO_PCM_START, cmd_rsp_buffer,0);
			   break;
		  case  SLAVE_SET_AUDIO_PCM_STOP:
			  printf("SLAVE_SET_AUDIO_PCM_STOP\r\n");
			  my_dec_close();
	            break;
		    case   SLAVE_SET_USER_START:
			user_play=1;
			printf("SLAVE_SET_USER_START\r\n");
			break;
		    case   SLAVE_SET_USER_STOP:
			if(user_play)
			my_dec_close();
			user_play=0;
			printf("SLAVE_SET_USER_STOP\r\n");
			break;

			
	   }
	   return ret;

   }





   
   #endif

