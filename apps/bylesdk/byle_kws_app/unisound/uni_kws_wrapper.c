#include "system/includes.h"
#include "user_iot.h"
#include "ofa_consts.h"
#include "ual_ofa.h"
#include "uni_databuf.h"
#include "asm/includes.h"
#include "media/includes.h"
#include "system/includes.h"
#include "asm/audio_src.h"
#include "audio_enc.h"
#include "audio_dec.h"
#include "audio_config.h"
#include "app_task.h"
#include "kws_demo.h"


#define FRAME_LEN     512

typedef struct {
  struct audio_adc_output_hdl output;
  struct audio_adc_ch linein_ch;
  struct adc_mic_ch mic_ch;
  char temp_buf[FRAME_LEN];
  DataBufHandle mic_buf;
} laudio_adc_t;
static laudio_adc_t *ladc_var = NULL;
static uni_sem_t g_mic_sem;

static struct audio_adc_hdl adc_hdl;
static int kws_pause_flag = 0;

static void _audio_adc_cb(void *priv, s16 *data, int len)
{
  if (DataBufferGetFreeSize(ladc_var->mic_buf) < len) {
    printf("mic data overflow!\n");
  } else {
    DataBufferWrite(ladc_var->mic_buf, (char *)data, len);
    if (DataBufferGetDataSize(ladc_var->mic_buf) >= FRAME_LEN) {
      uni_sem_post(g_mic_sem);
    }
  }
}

static void _alg_init(void) {

  alg_unisound_init();

  printf("kwslp start ivm \n");
}

static void _dev_mic_init(void) {
  u16 ladc_sr = 16000;
  u8 mic_gain = 5;
  u8 linein_gain = 3;
  if (audio_mic_open(&ladc_var->mic_ch, ladc_sr, mic_gain) == 0) {
    printf("audio mic start \n");
    audio_mic_add_output(&ladc_var->output);
    audio_mic_start(&ladc_var->mic_ch);
  }
}

static void _dev_mic_deinit(void) {
  audio_mic_close(&ladc_var->mic_ch, &ladc_var->output);
}

static void _audio_init(void) {
  int ret = -1;
  if (ladc_var) {
    printf("ladc already open \n");
    return;
  }
  uni_sem_init(&g_mic_sem, 0);
  ladc_var = zalloc(sizeof(laudio_adc_t));
  if (ladc_var) {
    //printf("audio adc start \n");
    ladc_var->mic_buf = DataBufferCreate(1024 * 4);
    ladc_var->output.handler = _audio_adc_cb;
    ladc_var->output.priv = &adc_hdl;
    _dev_mic_init();
  }
}

static void _audio_release(void) {
  if (ladc_var) {
    _dev_mic_deinit();
    DataBufferDestroy(ladc_var->mic_buf);
    free(ladc_var);
    ladc_var = NULL;
  }
  uni_sem_destroy(g_mic_sem);
}

void uni_kws_init(void)
{
  _alg_init();
  _audio_init();
  kws_init_done();
  kws_pause_flag = 0;
}

void uni_kws_close(void)
{
  alg_unisound_deinit();
  _audio_release();
  kws_pause_flag = 0;
}

void uni_kws_pause(void)
{
  if (0 == kws_pause_flag) {
    alg_unisound_force_stop();
    //_audio_release();
    _dev_mic_deinit();
    kws_engine_deinit();
  }
  kws_pause_flag++;
  //printf("kws_pause_flag %d P\n", kws_pause_flag);
}

void uni_kws_resume(void)
{
  if (1 == kws_pause_flag) {
    kws_engine_init();
    //_audio_init();
    _dev_mic_init();
    alg_unisound_force_start();
    kws_pause_flag--;
  }
  if (kws_pause_flag > 0)
  {
    kws_pause_flag--;
  }
  //printf("kws_pause_flag %d R\n", kws_pause_flag);
}

void uni_kws_resume_proxy(void *p)
{
  app_task_put_usr_msg(APP_MSG_USER, 1, KWS_EVT_RESTART);
}

void uni_kws_msg_proc(int msg)
{
  if (KWS_EVT_RESTART == msg) {
    uni_kws_resume();
  } else {
    alg_unisound_deal_user_msg(msg);
  }
}

void uni_kws_audio_proc(void)
{
  char cmd[64] = {0};
  float score = 0.0;
  int len = 0;
  int ret;
  ret = uni_sem_wait_ms(g_mic_sem, 4);
  if (ret == OS_TIMEOUT) {
    return;
  }
  len = DataBufferRead(ladc_var->temp_buf, FRAME_LEN, ladc_var->mic_buf);
  if (FRAME_LEN == len) {
    alg_unisound_asr_proc(ladc_var->temp_buf);
  }
}
