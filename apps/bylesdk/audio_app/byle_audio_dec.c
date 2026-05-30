
#include "app_config.h"
#include "system/includes.h"
#include "media/pcm_decoder.h"
#include "effectrs_sync.h"
#include "application/audio_eq_drc_apply.h"
#include "audio_config.h"
#include "audio_dec.h"
#include "app_main.h"
#include "audio_enc.h"
#include "clock_cfg.h"
#include "asm/dac.h"
#include "byle_include.h"



#ifdef BYLE_AUDIO_DEC

//////////////////////////////////////////////////////////////////////////////
#ifndef BYLE_AUDIO_DEC_REV_BUF_LEN
#define BYLE_AUDIO_DEC_REV_BUF_LEN           1024*8
#endif 



extern struct audio_dac_hdl dac_hdl;

struct byle_dec_hdl {
struct audio_stream *stream;	// 音频流
//struct audio_decoder	decoder; // 解码器
struct pcm_decoder decoder; 	// pcm解码句柄
struct audio_res_wait wait; 	// 资源等待句柄
struct audio_mixer_ch mix_ch;	// 叠加句柄
struct audio_eq_drc *eq_drc;//eq drc句柄
struct audio_dac_channel *dac;
//u32 media_type;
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
struct byle_dec_hdl *byle_dec = NULL; // linein解码句柄
extern const int config_mixer_en ;


int byle_get_dec_status(void)
{
if (byle_dec&&byle_dec->start&&byle_dec->data_start)
  	return 1;

return 0;

}




//////////////////////////////////////////////////////////////////////////////

/*----------------------------------------------------------------------------*/
/**@brief	 linein解码释放
@param
@return
@note
*/
/*----------------------------------------------------------------------------*/
void byle_dec_relaese()
{
if (byle_dec) {

printf("byle_dec_relaese\n");
audio_decoder_task_del_wait(&decode_task, &byle_dec->wait);



local_irq_disable();
clock_remove(DEC_MP3_CLK);

free(byle_dec);
byle_dec = NULL;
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
static void byle_dec_event_handler(struct audio_decoder *decoder, int argc, int *argv)
{
switch (argv[0]) {
case AUDIO_DEC_EVENT_END:
if (!byle_dec) {
log_i("byle_dec handle err ");
break;
}

if (byle_dec->id != argv[1]) {
log_w("byle_dec id err : 0x%x, 0x%x \n", byle_dec->id, argv[1]);
break;
}

byle_dec_close();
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
static int byle_dec_data_handler(struct audio_stream_entry *entry,
					   struct audio_data_frame *in,
					   struct audio_data_frame *out)
{
struct audio_decoder *decoder = container_of(entry, struct audio_decoder, entry);
struct pcm_decoder *pcm_dec = container_of(decoder, struct pcm_decoder, decoder);
struct byle_dec_hdl *dec = container_of(pcm_dec, struct byle_dec_hdl, decoder);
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
static void byle_dec_out_stream_resume(void *p)
{
struct byle_dec_hdl *dec = p;
audio_decoder_resume(&dec->decoder.decoder);
}

/*----------------------------------------------------------------------------*/
/**@brief	 linein解码激活
@param
@return
@note
*/
/*----------------------------------------------------------------------------*/
static void byle_dec_resume(void)
{
if (byle_dec) {
audio_decoder_resume(&byle_dec->decoder.decoder);
}
}

void byle_dec_suspend(void)
{
	if (byle_dec) {

	printf(" audio_decoder_suspend \n");
	/*if(gVar.bt_is_disable)
	  {
	user_resume_bt();
	  }*/

	audio_decoder_suspend(&byle_dec->decoder.decoder);
		}

}

int byle_audio_dec_rx_data(u8 *data ,int len)
{
    int wlen = len;
if(user_play)
{
        if (byle_dec&&byle_dec->start)
        {
       
      	  if (byle_dec->need_resume) {
      		  printf(" need_resume =%d\n",audiodecodestartcnt);

			if(++audiodecodestartcnt>2)
				{
				byle_dec->data_start=0;
                   		  byle_dec->need_resume = 0;
				  audiodecodestartcnt=0;
                   		  audio_decoder_resume(&byle_dec->decoder.decoder);
                   		  printf(" need_resume  OK\n");
				}
      	  } 
	 else
	 	{
	 	
		   audiodecodestartcnt=0;
		   noaudiodecodestopcnt=0;
      	             cbuf_write(&(byle_dec->audio_rx_cbuffer), data, len);
		      if(wlen != len)
		 	{
			  printf("my full:%d-%d\n", wlen, len);
		        }
		      if(byle_dec->data_start==0)
		   	{
		   	if(cbuf_get_data_size(&byle_dec->audio_rx_cbuffer)>=2048)
		   		{
                     	         printf("  byle_dec->start\n");
  			          byle_dec->data_start=1;
		   		}
		   	}
                
                	
	 	}
        }
        else   if(++audiodecodestartcnt>5)
       {
       
	   audiodecodestartcnt=0;
        byle_dec_open(AUDIO_CODING_PCM,byle_dec->sample_rate);
      //  if(gVar.bt_is_disable==0)
        	//{
		//usr_timeout_add(NULL, user_exist_bt,2000, 0);	
         
        	//}
      
        }
}

}


int byle_dec_rx_data(u8 *data ,int len)
	{
		int wlen = len;
	  if (byle_dec&&byle_dec->start)
		{
		

	  
                    cbuf_write(&(byle_dec->audio_rx_cbuffer), data, len);
                    if(wlen != len)
                         {
                         printf("dec:%d-%d\n", wlen, len);
                         }
			  
                      if(byle_dec->data_start==0)
                      {
                      //    if(cbuf_get_data_size(&byle_dec->audio_rx_cbuffer)>=2048)
                         //   {
                            printf("  byle_dec->start\n");
			  start_tone_check();
                            byle_dec->data_start=1;
                            //}
                      }
  
	
                      if (byle_dec->need_resume) {
                      printf(" need_resume =%d\n",audiodecodestartcnt);
                      
                      if(++audiodecodestartcnt>2)
                      {
                      byle_dec->need_resume = 0;
                      audiodecodestartcnt=0;
                      audio_decoder_resume(&byle_dec->decoder.decoder);
                      printf(" need_resume	OK\n");
                      }
                      } 
                      else
                      {
                      
                      audiodecodestartcnt=0;
                      noaudiodecodestopcnt=0;
                      
                      }
		
	}
}



bool byle_audio_dec_buf_full(void)
{
int r_len=0;
r_len = cbuf_get_data_size(&byle_dec->audio_rx_cbuffer);
          if(r_len>=BYLE_AUDIO_DEC_REV_BUF_LEN-2*1024)
          {
             return true;
          }
  return false;
		  
}

int byle_audio_dec_buf_len(void)
{

  return cbuf_get_data_size(&byle_dec->audio_rx_cbuffer);
		  
}



int byle_audio_read(void *priv, void *data, u32 len)
{
int r_len=0;
int err = 0;
//static u8 last_data[512];
      if(byle_dec->data_start) 
      {
      
         r_len = cbuf_get_data_size(&byle_dec->audio_rx_cbuffer);
  #if BYLE_TTS_ENABLE
	 if(tts_get_status())
	 	{
	     if(r_len<=2*1024)
	  	{
                 byle_tts_resume();
	  	}
	// else if(r_len>=(BYLE_AUDIO_DEC_REV_BUF_LEN-2*1024))
	 //byle_tts_sleep(100);
	 	}
         #endif

		 
         if (r_len) {
            r_len = r_len > len ? len : r_len;
            r_len = cbuf_read(&byle_dec->audio_rx_cbuffer, data, r_len);
            if (!r_len) {
         	   putchar('U');
            }
         }
      }

if (r_len == 0) {
   r_len=len;
   memset(data,0,len);
   
   //putchar('U');
//memcpy(data,last_data,len);


          if(byle_dec->data_start)
          {
          
          if(++noaudiodecodestopcnt>500)
          {
          	printf(" no data =%d\n",noaudiodecodestopcnt);
          	byle_dec->need_resume = 1;
          	usr_timeout_add(NULL, byle_dec_suspend,20, 0);	
          	noaudiodecodestopcnt=0;
          	byle_dec->data_start = 0;
			
          }
          if (noaudiodecodestopcnt<3) 
          printf(" m =%d\n",len);
         // else
          	//{
		//  byle_dec->data_start=0;
          	//}
          }
}



return r_len;
}



void byle_eq_drc_close(struct audio_eq_drc *eq_drc)
{
#if 0// TCFG_EQ_ENABLE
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


 void byle_dec_close(void)
{
if (byle_dec&&byle_dec->start) {
byle_dec->start = 0;
audiodecodestartcnt=0;

pcm_decoder_close(&byle_dec->decoder);
#if TCFG_EQ_ENABLE
byle_eq_drc_close(byle_dec->eq_drc);
printf("byle_eq_drc_close\n");
#endif
audio_mixer_ch_close(&byle_dec->mix_ch);

#if SYS_DIGVOL_GROUP_EN
sys_digvol_group_ch_close("music_linein");
printf("sys_digvol_group_ch_close\n");

#endif // SYS_DIGVOL_GROUP_EN


// 先关闭各个节点，最后才close数据流
if (byle_dec->stream) {
audio_stream_close(byle_dec->stream);
byle_dec->stream = NULL;
printf("audio_stream_close\n");

}
byle_dec_relaese();
clock_remove(DEC_MP3_CLK);
clock_set_cur();
printf("byle_dec_close ok \n");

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
void *byle_eq_drc_open(u16 sample_rate, u8 ch_num)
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
static int byle_audio_input_sample_rate(void *priv)
{
struct linein_dec_hdl *dec = (struct linein_dec_hdl *)priv;
int sample_rate =byle_dec->sample_rate;

return sample_rate;
}
extern const int config_mixer_en ;
extern void *mix_out_automute_entry ;
void mix_out_automute_open();


int byle_dec_start()
{
int err;
struct byle_dec_hdl *dec = byle_dec;
struct audio_mixer *p_mixer = &mixer;

if (!byle_dec) {
return -EINVAL;
}
printf("byle_dec_start:%d\n");

err = pcm_decoder_open(&dec->decoder, &decode_task);
if (err) {
goto __err1;
}

printf("pcm_decoder_open:%d\n",byle_dec->sample_rate);

pcm_decoder_set_event_handler(&dec->decoder, byle_dec_event_handler, dec->id);
pcm_decoder_set_read_data(&dec->decoder, byle_audio_read, NULL);
pcm_decoder_set_data_handler(&dec->decoder, byle_dec_data_handler);


#if AUDIO_OUTPUT_AUTOMUTE
mix_out_automute_open();
#endif

#ifndef DISABLE_AUDIO_MIX		
// 设置叠加功能
audio_mixer_ch_open_head(&dec->mix_ch, p_mixer);
audio_mixer_ch_set_no_wait(&dec->mix_ch, 1, 50); // 超时自动丢数
audio_mixer_ch_follow_resample_enable(&dec->mix_ch, dec, byle_audio_input_sample_rate);
#endif
#if TCFG_EQ_ENABLE
dec->eq_drc = byle_eq_drc_open(dec->decoder.sample_rate, dec->decoder.output_ch_num);
#endif


// 数据流串联
struct audio_stream_entry *entries[8] = {NULL};
u8 entry_cnt = 0;
entries[entry_cnt++] = &dec->decoder.decoder.entry;

#if SYS_DIGVOL_GROUP_EN
    void *dvol_entry = sys_digvol_group_ch_open("music_linein", -1, NULL);
    entries[entry_cnt++] = dvol_entry;
#endif // SYS_DIGVOL_GROUP_EN


#if 0//TCFG_EQ_ENABLE && TCFG_LINEIN_MODE_EQ_ENABLE
if (dec->eq_drc) 
{
entries[entry_cnt++] = &dec->eq_drc->entry;
}
#endif
#ifdef DISABLE_AUDIO_MIX		


byle_dec->dac = (struct audio_dac_channel *)zalloc(sizeof(struct audio_dac_channel));
if (byle_dec->dac) {
	audio_fade_in_fade_out(15, 15, 1);
	audio_dac_new_channel(&dac_hdl, byle_dec->dac);
	struct audio_dac_channel_attr attr;
	audio_dac_channel_get_attr(byle_dec->dac, &attr);
	attr.delay_time =10;
	attr.write_mode = WRITE_MODE_BLOCK;
	attr.protect_time = 0;
	audio_dac_channel_set_attr(byle_dec->dac, &attr);
	
	//app_audio_output_samplerate_set(byle_dec->sample_rate);
	entries[entry_cnt++] = &byle_dec->dac->entry;
	//byle_dec->dac->entry.prob_handler = effect_to_dac_data_pro_handle;
        #if AUDIO_OUTPUT_AUTOMUTE
        entries[entry_cnt++] = mix_out_automute_entry;
        #endif
}
#else






entries[entry_cnt++] = &dec->mix_ch.entry;
#endif

// 创建数据流，把所有节点连接起来
dec->stream = audio_stream_open(dec, byle_dec_out_stream_resume);
audio_stream_add_list(dec->stream, entries, entry_cnt);

printf("byle_dec_start OK \n");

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
//byle_eq_drc_close(dec->eq_drc);

#ifndef DISABLE_AUDIO_MIX		
audio_mixer_ch_close(&dec->mix_ch);
#endif
printf("__err3:%d\n");

if (dec->stream) {
audio_stream_close(dec->stream);
dec->stream = NULL;
}

pcm_decoder_close(&dec->decoder);
__err1:
byle_dec_relaese();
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
static int byle_wait_res_handler(struct audio_res_wait *wait, int event)
{
int err = 0;
printf("byle_wait_res_handler, event:%d\n", event);
if (event == AUDIO_RES_GET) {
// 启动解码
err = byle_dec_start();
} else if (event == AUDIO_RES_PUT) {
// 被打断
byle_dec_close();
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
int byle_dec_open(u32 media_type,u16 sample_rate)
{
int err;
struct byle_dec_hdl *dec;

if (byle_dec) {
printf("byle_dec_open running%d\n", sample_rate);
return -EINVAL;
}
printf("byle_dec_open .sample_rate= %d\n\n ",dec->decoder.sample_rate);


dec = zalloc(sizeof(*dec));
if (!dec) {
return -ENOMEM;
}
byle_dec = dec;
dec->id = rand32();
/*byle_dec.media_type=media_type;

switch (byle_dec.media_type) {
case AUDIO_CODING_SBC:
	log_i("byle_media_type:SBC");
	dec->dec.coding_type = AUDIO_CODING_SBC;
	clock_add(DEC_SBC_CLK);
	break;
case AUDIO_CODING_MP3:
	log_i("byle_media_type:MP3");
	dec->dec.coding_type = AUDIO_CODING_MP3;
	clock_add(DEC_MP3_CLK);
	break;
case AUDIO_CODING_PCM:
	log_i("byle_media_type:PCM");
	dec->dec.coding_type = AUDIO_CODING_PCM;
	dec->decoder.fmt.sample_rate = sample_rate;
	clock_add(DEC_PCM_CLK);
        break;

case AUDIO_CODING_OPUS:
	log_i("byle_media_type:PCM");
	dec->dec.coding_type = AUDIO_CODING_OPUS;
	clock_add(DEC_MP3_CLK);
        break;

	
default:
	log_i("byle_media_type unsupoport:%d", media_type);
	free(dec);
	return -EINVAL;
}
*/


dec->wait.priority =3;
dec->wait.protect = 1;

dec->wait.preemption = 1;
dec->wait.snatch_same_prio = 1;
dec->wait.handler = byle_wait_res_handler;

//dec->source = source;
dec->decoder.ch_num = 1;

dec->decoder.output_ch_num = audio_output_channel_num();
dec->decoder.output_ch_type = audio_output_channel_type();
dec->decoder.sample_rate = sample_rate;

byle_dec->sample_rate= sample_rate;
byle_dec->data_start=0;
user_play=1;
byle_dec->audio_r_buf = malloc(BYLE_AUDIO_DEC_REV_BUF_LEN);
ASSERT(byle_dec->audio_r_buf, "slave_r_buf malloc err\n");
cbuf_init(&(byle_dec->audio_rx_cbuffer), byle_dec->audio_r_buf, BYLE_AUDIO_DEC_REV_BUF_LEN);
clock_add(DEC_MP3_CLK);

err = audio_decoder_task_add_wait(&decode_task, &dec->wait);

printf("	my dec->pcm_dec.sample_rate= %d\n\n ",err,dec->decoder.sample_rate);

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
			    byle_dec_open(AUDIO_CODING_PCM,sample_rate);
				byle_dec->sample_rate= sample_rate;
			//   ResponseCommand(SLAVE_SET_AUDIO_PCM_START, cmd_rsp_buffer,0);
			   break;
		  case  SLAVE_SET_AUDIO_PCM_STOP:
			  printf("SLAVE_SET_AUDIO_PCM_STOP\r\n");
			  byle_dec_close();
	            break;
		    case   SLAVE_SET_USER_START:
			user_play=1;
			printf("SLAVE_SET_USER_START\r\n");
			break;
		    case   SLAVE_SET_USER_STOP:
	
			user_play=0;
			printf("SLAVE_SET_USER_STOP\r\n");
			break;

			
	   }
	   return ret;

   }

int byle_audio_dec_msg(int msg,int vaule)
{



  switch (msg) {

  case MSG_BYLE_DEC_START:
	  byle_dec_open(AUDIO_CODING_PCM,vaule);
	break;
 case MSG_BYLE_DEC_STOP:
	 byle_dec_close();
	break;

    case MSG_BYLE_DEC_PAUSE:
		user_play=0;
      break;
    case MSG_BYLE_DEC_PLAY:
		user_play=1;
      break;
    default:
      break;
  }
  return 0;
}

#endif


   

