#include "clock_cfg.h"
#include "system/includes.h"
#include "app_config.h"
#include "app_task.h"
#include "system/event.h"
#include "update.h"
#include "asm/includes.h"
#include "media/includes.h"
#include "asm/audio_src.h"
#include "audio_enc.h"
#include "audio_dec.h"
#include "app_main.h"
#include "audio_config.h"
#include "aec_user.h"
#include "avctp_user.h"
#include "debug.h"

#include "byle_kws_app.h"
#include "byle_include.h"

/*******************************************************************************
 * yk :
 ******************************************************************************/
// #include "uni_iot.h"

#define KWS_TAG "kws_main"

#define LOG_TAG "[bylekws]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
/* #define LOG_DUMP_ENABLE */
#define LOG_CLI_ENABLE
#define Q_KWS_MSG_SIZE 6 /// 理论Queue受任务声明struct task_info.qsize限制,但不宜过大,建议<=6

#ifndef BYLE_MIC_FRAME_LEN
#define BYLE_MIC_FRAME_LEN 512
#endif

#define LADC_MIC_BUF_NUM 2
#define LADC_MIC_CH_NUM 1

#define ADC_IRQ_POINTS BYLE_MIC_FRAME_LEN / 2      // 64
#define LADC_MIC_IRQ_POINTS BYLE_MIC_FRAME_LEN / 2 // 256
#define AUDIO_ONE_BUF_LEN (ADC_IRQ_POINTS / 2)
#define LADC_MIC_BUFS_SIZE (LADC_MIC_CH_NUM * LADC_MIC_BUF_NUM * LADC_MIC_IRQ_POINTS)

#ifndef MIC_GAIN
#define MIC_GAIN 8
#endif

//------------------------------------------------------------------------------
struct byle_ladc_mic_demo {
    struct audio_adc_output_hdl adc_output;
    struct adc_mic_ch mic_ch;
    s16 adc_buf[LADC_MIC_BUFS_SIZE]; // align 4Bytes
    int cut_timer;
    OS_MUTEX mutex;
};
struct byle_ladc_mic_demo *byle_ladc_mic = NULL;

extern struct audio_adc_hdl adc_hdl;

static void adc_mic_demo_output(void *priv, s16 *data, int len)
{
    struct audio_adc_hdl *hdl = priv;

	#ifdef BYLE_KWS_ASR
    byle_kws_audio_rx_cb(data, len);
	#else
    #ifdef ENABLE_GET_MIC_ENERGY
    mic_enercy_rx_cb(data, len);
    #endif
	#endif

	#ifdef MIC_AUDIO_SPECTRUM
    spectrum_sample_write(data, len);
	#endif
}

/*******************************************************************************
 * yk : 降噪
 ******************************************************************************/
#if MIC_ANS_TYPE == MIC_ANS_A

#ifndef ANS_BUF_LEN
#define ANS_BUF_LEN 1024*2+512
#endif
cbuffer_t ans_rx_cbuffer;
u8 *ans_r_buf = NULL;

void ansA_in_buf(s16 *data, int len)
{
    int wlen = cbuf_write(&(ans_rx_cbuffer), data, len);
    if (wlen != len) {
        printf("ans :%d-%d", wlen, len);
    }
}
void auido_ansA_run(void)
{
    s16 input_buf[BYLE_MIC_FRAME_LEN / 2];
    // s16 ansOutput[256];
    u16 len = cbuf_read(&ans_rx_cbuffer, input_buf, BYLE_MIC_FRAME_LEN);

    if (BYLE_MIC_FRAME_LEN == len) {
        ansA_run(input_buf, NULL);
    }
    if (cbuf_get_data_len(&ans_rx_cbuffer) >= BYLE_MIC_FRAME_LEN) {
        os_sem_post(&gByle_kws_ctl.mic_adc_sem);
    }
}
void *kwsA_ans_heap = NULL;
void auido_ansA_int(void)
{
    if (ans_r_buf == NULL) {
        ans_r_buf = malloc(ANS_BUF_LEN);
        cbuf_init(&(ans_rx_cbuffer), ans_r_buf, ANS_BUF_LEN);
    }
    int ret = ansA_open(mic_ans_out, ANS_WORK_MODE, kwsA_ans_heap);
    printf("ansA_open ret=%d\n", ret);
}

void auido_ansA_close(void)
{
    gByle_kws_ctl.state = KWS_WORK_IDLE;
    ansA_close();
    // if(ans_r_buf)
    //{
    // free(ans_r_buf);
    // }
    // ans_r_buf=NULL;
}

#endif

#if MIC_ANS_TYPE == MIC_ANS_C

#define AEC_MODE BIT(0) // 回音消除
#define NLP_MODE BIT(1) // 回音压制
#define ANS_MODE BIT(2) // 语音降噪

void ansC_int(void)
{
    struct ans_cfg ansctl;
    ansctl.sample_rate = 16000;
    ansctl.ansmode = ANS_MODE;
    ansctl.aec_SimplexTail = 15;    //  /*单工连续清0的帧数*/
    ansctl.aec_tail_length = 5;     /*range:2~10,default:5   AEC复杂等级，等级越高，ram和mips越大，适应性越好*/
    ansctl.aec_SimplexThr = 260000; //	/*default:260000*/   // *越小，回音限制得越好，同时也就越容易卡*/
    ansctl.aec_RefEngThr = -70.f;
    ansctl.aec_DT_AggressiveFactor = 1.f; /*范围：1~5，越大追踪越好，但会不稳定,如破音*/
    ansctl.ES_AggressFactor = -3.0f;
    ansctl.ES_MinSuppress = 4.f;
    ansctl.ANS_AggressFactor = 1.25f; /*1~2,动态调整,越大越强(1.25f)*/
    ansctl.ANS_MinSuppress = 0.04f;   /*0~1,静态定死最小调整,越小越强(0.09f)*/
    ansctl.ANS_NoiseLevel = 2.2e4f;
    ansctl.wn_en = 0;
    ansctl.wn_gain = 331;
    ansctl.wn_en = 0;
    ansctl.agc_en = 1;
    ansctl.max_gain = 8.0f;     // 8.f(0 ~ 24 dB)
    ansctl.min_gain = 0.0f;     // 0.f(-20 ~ 24 dB)
    ansctl.speech_thr = -50.0f; // 放大阈值,default: -50.f(-70 ~ -40 dB)

    ansC_open(ansctl, mic_ans_out);
    // sys_hi_timer_add(NULL, ace_on_off, 8000); // 测试降噪效果 开关
}

#endif

#if MIC_ANS_TYPE

void audio_ans_int(void)
{
	#if MIC_ANS_TYPE == MIC_ANS_A
    auido_ansA_int();
	#endif

	#if MIC_ANS_TYPE == MIC_ANS_C
    ansC_int();
	#endif
    gByle_kws_ctl.is_ans_on = 1;
}

void audio_ans_close(void)
{
    gByle_kws_ctl.is_ans_on = 0;
	#if MIC_ANS_TYPE == MIC_ANS_A
    auido_ansA_close();
	#endif

	#if MIC_ANS_TYPE == MIC_ANS_C
    ansC_close();
	#endif
}

void audio_ans_pause(u8 pasuse)
{
    u8 static last_state = KWS_WORK_IDLE;

    if (pasuse && gByle_kws_ctl.is_ans_on == 1) {
        last_state = gByle_kws_ctl.state;
        printf("audio_ans_pause :%d-%d",last_state,gByle_kws_ctl.state);
        gByle_kws_ctl.state = KWS_WORK_IDLE;
        tone_play_stop();
   		os_time_dly(1);
        audio_ans_close();
    } else if (gByle_kws_ctl.is_ans_on == 0 && pasuse == 0) {
        tone_play_stop();
        audio_ans_int();
        printf("audio_ans_play :%d-%d",last_state,gByle_kws_ctl.state);
        gByle_kws_ctl.state = last_state;
    }
}

void mic_ans_run(void)
{
    if (gByle_kws_ctl.is_ans_on && gByle_kws_ctl.state == KWS_WORK_RUNNING) {
        #if MIC_ANS_TYPE == MIC_ANS_A
        auido_ansA_run();
        #endif
    }
}

void mic_ans_in(void *priv, s16 *data, int len)
{
    if (gByle_kws_ctl.state == KWS_WORK_RUNNING) {
        if (gByle_kws_ctl.is_audio_on == 0) {
            if (gByle_kws_ctl.is_ans_on) {
                #if MIC_ANS_TYPE == MIC_ANS_A
                ansA_in_buf(data, len);
                #endif
                #if MIC_ANS_TYPE == MIC_ANS_C
                ansC_in_buf(data, len);
                #endif
                os_sem_post(&gByle_kws_ctl.mic_adc_sem);
            } else {
                adc_mic_demo_output(NULL, data, len);
            }
        }
    }
}

int mic_ans_out(s16 *data, u16 len)
{
    adc_mic_demo_output(NULL, data, len);
    return len;
}

#endif

/*******************************************************************************
 * yk :
 ******************************************************************************/
extern struct adc_platform_data adc_data;
extern void _audio_adc_irq_hook(void);

___interrupt static void adc_audio_irq_handler()
{
    if (BL_AUDIO->ADC_CON & BIT(7)) {
        BL_AUDIO->ADC_CON |= BIT(6);
        if ((BL_AUDIO->ADC_CON & BIT(5)) && (BL_AUDIO->ADC_CON & BIT(4))) {
            // audio_adc_irq_handler(&adc_hdl);
            _audio_adc_irq_hook();
        }
    }
}
void byle_audio_adc_mic_demo(u16 sr)
{
    printf("audio_adc_mic_open:%d\n", sr);
    if (byle_ladc_mic == NULL) {

        byle_ladc_mic = zalloc(sizeof(struct byle_ladc_mic_demo));

        if (byle_ladc_mic) {
			#ifdef EN_MIC_BIAS_IO_PORT
            MIC_BIAS_POWER(1);
			#endif

            byle_mic_analog_init(adc_data.mic_ldo_vsel, adc_data.mic_bias_res);
            audio_adc_mic_open(&byle_ladc_mic->mic_ch, AUDIO_ADC_MIC_CH, &adc_hdl);
            audio_adc_mic_set_sample_rate(&byle_ladc_mic->mic_ch, sr);
            audio_adc_mic_set_gain(&byle_ladc_mic->mic_ch, MIC_GAIN);
            audio_adc_mic_set_buffs(&byle_ladc_mic->mic_ch, byle_ladc_mic->adc_buf, LADC_MIC_IRQ_POINTS * 2, LADC_MIC_BUF_NUM);
            byle_ladc_mic->adc_output.handler = adc_mic_demo_output;
			#if MIC_ANS_TYPE
            audio_ans_int();
            byle_ladc_mic->adc_output.handler = mic_ans_in;
			#endif
            byle_ladc_mic->adc_output.priv = &adc_hdl;
            audio_adc_add_output_handler(&adc_hdl, &byle_ladc_mic->adc_output);
            audio_adc_mic_start(&byle_ladc_mic->mic_ch);
            byle_audio_irq_init(adc_audio_irq_handler);
            printf("audio_adc_mic_start OK:%d\n", sr);
			#ifdef ENABLE_GET_MIC_ENERGY
            get_mic_energy_lib_int(MIC_NO_AUDIO_VAULE);
			#endif
        }
    }
}

void byle_is_audio_init_set(u8 audio_init)
{
    gByle_kws_ctl.is_app_audio_output_init = audio_init;
}

void byle_audio_adc_mic_close(void)
{
    if (byle_ladc_mic) {
        mic_analog_close(&adc_data);
        audio_adc_mic_close(&byle_ladc_mic->mic_ch);
        audio_adc_del_output_handler(&adc_hdl, &byle_ladc_mic->adc_output);
        free(byle_ladc_mic);
        byle_ladc_mic = NULL;
    }
}

/*******************************************************************************
 * yk :
 ******************************************************************************/
#ifdef BYLE_KWS_ASR

#ifdef RESET_DAC_BUF_LEN
extern s16 dac_buff[RESET_DAC_BUF_LEN];
#endif

void byle_kws_audio_init(u8 mic_gain)
{
    u16 ladc_sr = 16000;
    if (!gByle_kws_ctl.audio_r_buf) {
        printf("app_audio_alloc_use_buff  :%d\n", RESET_DAC_BUF_LEN * 2);
        gByle_kws_ctl.audio_r_buf = dac_buff; // app_audio_alloc_use_buff(SLAVE_REV_BUF_LEN);//malloc(SLAVE_REV_BUF_LEN);
        cbuf_init(&(gByle_kws_ctl.audio_rx_cbuffer), gByle_kws_ctl.audio_r_buf, RESET_DAC_BUF_LEN * 2);
		#ifdef RX_UART_MIC_DATA
		#else
        byle_audio_adc_mic_demo(ladc_sr);
		#endif
    }
}

void clear_mic_buf(void)
{
    cbuf_clear(&gByle_kws_ctl.audio_rx_cbuffer);
}

void byle_kws_audio_release(void)
{
    if (byle_ladc_mic) {
        if (gByle_kws_ctl.is_mic_analog_init)
            mic_analog_close(&adc_data);
        gByle_kws_ctl.is_mic_analog_init = 0;
        audio_adc_mic_close(&byle_ladc_mic->mic_ch);
        #if MIC_ANS_TYPE
        audio_ans_close();
        #endif
        audio_adc_del_output_handler(&adc_hdl, &byle_ladc_mic->adc_output);
        if (gByle_kws_ctl.is_adc_audio_irq_handler_int)
            unrequest_irq(IRQ_AUDIO_IDX);
        gByle_kws_ctl.is_adc_audio_irq_handler_int = 0;
        free(byle_ladc_mic);
        byle_ladc_mic = NULL;
    }
    set_mic_onoff(0);

	#ifdef EN_MIC_BIAS_IO_PORT
    MIC_BIAS_POWER(0);
	#endif
    gByle_kws_ctl.audio_r_buf = NULL;
    printf("byle_kws_audio_release OK:%d\n");
}

/*******************************************************************************
 * yk :
 ******************************************************************************/
extern byle_kws_ctl gByle_kws_ctl;
static u16 kws_asr_time_out_id = 0;

#if 0 //yk：
static int byle_pcm_play(const char *pcm, const char *cmd)
{
    return user_player_by_name(pcm);
}
static int byle_pcm_play_order(const char *pcm, const char *cmd)
{
    return user_player_by_name(pcm);
}
static int byle_pcm_play_ramdom(const char *pcm, const char *cmd)
{
    return user_player_by_name(pcm);
}
static void process_volume_change(const char *cmd)
{
    if (0 == strcmp(cmd, "volumeUp") || 0 == strcmp(cmd, "volumeUp1")) {
        user_player_set_volume_up();
    } else if (0 == strcmp(cmd, "volumeDown") || 0 == strcmp(cmd, "volumeDown1")) {
        user_player_set_volume_down();
    } else if (0 == strcmp(cmd, "volumeMin")) {
        user_player_set_volume_min();
    } else if (0 == strcmp(cmd, "volumeMax")) {
        user_player_set_volume_max();
    } else if (0 == strcmp(cmd, "volumeMid")) {
        user_player_set_volume_mid();
    }
}
#endif

void byle_kws_app_pause(u8 pause)
{
    u8 static last_state = 0xff;
    if (pause == 0 && last_state != 0xff) {
        gByle_kws_ctl.state = last_state;
        printf(" re p=%d", gByle_kws_ctl.state);
    } else {
        last_state = gByle_kws_ctl.state;
        gByle_kws_ctl.state = KWS_WORK_IDLE;
        cbuf_clear(&gByle_kws_ctl.audio_rx_cbuffer);
        printf(" pause gByle_kws_ctl.state=%d", gByle_kws_ctl.state);
    }
}

void kws_byle_lib_send_cmd(int index)
{
    u8 cmd_rsp_buffer[2];
    cmd_rsp_buffer[0] = index;

    #if defined(BYLE_LIB_CMD_UART_EN)
    uartResponseCommand(SLAVE_USER_KWS_INDEX_CMD, cmd_rsp_buffer, 1);
    #endif

    #if BYLE_APP_ENABLE
    ResponseCommand(SLAVE_USER_KWS_INDEX_CMD, cmd_rsp_buffer, 1);
    #endif
}

void kws_send_msg(u8 msg)
{
    struct sys_event e;
    e.type = SYS_KEY_EVENT;
    e.u.key.type = KEY_DRIVER_TYPE_USER;
    e.u.key.event = msg;
    e.u.key.value = 0;

    kws_send_sys_event(&e);
}

#ifdef KWS_SDK_UATR_ENABLE
bool kws_sdk_uart_cmd(int index)
{
    for (u8 i = 0; i < KWS_UART_TABLE_LEN; i++) {
        if (kws_sdk_uart_cmd_table[i][0] == index) {
            byle_uart_tx(&kws_sdk_uart_cmd_table[i][1], KWS_UART_CMD_LEN);
            printf("kws_sdk_uart_cmd:\n");
            printf_buf(&kws_sdk_uart_cmd_table[i][1], KWS_UART_CMD_LEN);
            return 1;
        }
    }
    return 0;
}
#endif

int kws_auto_match_sys_cmd_action(int index,unsigned int key_word_hash_code)
{
    switch (key_word_hash_code) {
    case 642591547U:  // 增大音量volumeUp
    case 548623739U:  // 音量增大volumeUp
    case 526518817U:  // 音量加大volumeUp
    case 426724193U:  // 加大音量volumeUp
    case 4219248074U: // 大点音量volumeUp
    case 550739786U:  // 音量大点volumeUp
    case 646636129U:  // 音量调大volumeUp
    case 2653221793U: // 调大音量volumeUp
        printf("volumeUp_cmd:\n");
        user_player_set_volume_up();
        break;

    case 268918386U: // 最大音量volumeMax
        printf("volumeMax_cmd:\n");
        user_player_set_volume_max();
        break;

    case 182008939U:  // 减小音量volumeDown
    case 523242155U:  // 音量减小volumeDown
    case 2266857469U: // 调小音量volumeDown
    case 646636477U:  // 音量调小volumeDown
    case 561107054U:  // 音量小点volumeDown
    case 257057774U:  // 小点音量volumeDown
        printf("volumeDown:\n");
        user_player_set_volume_down();
        break;

    case 4177521358U: // 最小音量volumeMin
        printf("volumeMin:\n");
        user_player_set_volume_min();
        break;

    case 4282170920U: // 下一曲music_next
    case 96106073U:   // 播放下一曲music_next
    case 4282174116U: // 下一首music_next
    case 96109269U:   // 播放下一首music_next
        printf("music_next:\n");
        app_task_put_key_msg(KEY_MUSIC_NEXT, 0);
        break;

    case 3394667239U: // 上一曲music_pre
    case 3503569688U: // 播放上一曲music_pre
    case 3503572884U: // 播放上一首music_pre
    case 3394670435U: // 上一首music_pre
        printf("music_pre:\n");
        app_task_put_key_msg(KEY_MUSIC_PREV, 0);
        break;

    case 1330294209U: // 暂停播放music_pause
    case 957782410U:  // 停止播放music_pause
    case 1055853561U: // 停止音乐music_pause
        printf("music_pause:\n");
        if (music_is_play() == true) {
            app_task_put_key_msg(KEY_MUSIC_PP, 0);
        }
        break;

    case 115485837U: // 播放音乐music_play
    case 199995221U: // 继续播放music_play
    case 140144878U: // 来点音乐music_play
        printf("music_play:\n");
        if (music_is_pause() == true) {
            app_task_put_key_msg(KEY_MUSIC_PP, 0);
        }
        break;

    default:
        return index;
    }
    return -1;
}

#if KWS_CMD_AUTO_MATCH_ACTION_EN
int kws_cmd_auto_match_action(int cmd_index, unsigned int hashCode)
{
#if MUSIC_LED
    cmd_index = kws_auto_match_music_led_action(cmd_index, hashCode);
#endif
#if BYLE_IR_EMITTER_ENABLE
    cmd_index = kws_auto_match_ir_action(cmd_index, hashCode);
#endif

#if BYLE_COLORFUL_RGB_LED_EN
    cmd_index = kws_auto_match_spi_led_action(cmd_index, hashCode);
#endif
#if WY_LED
    cmd_index = kws_auto_match_wy_led_action(cmd_index, hashCode);
#endif

#ifdef FAN_MOTOR
    cmd_index = kws_auto_match_fan_action(cmd_index, hashCode);
#endif

#if BYLE_KWS_SWITCH_EN
    cmd_index = kws_auto_match_switch_action(cmd_index, hashCode);
#endif
    return cmd_index;
}
#endif

int kws_cmd_led_handle_action(int cmd_index)
{
#if MUSIC_LED
    return music_led_handle_action(cmd_index);
#endif
#if BYLE_COLORFUL_RGB_LED_EN
    return spi_led_handle_action(cmd_index);
#endif
#if WY_LED
    return wy_led_handle_action(cmd_index);
#endif
    return cmd_index;
}

/******************************************************************************/
//yk：命令处理(唤醒词，命令词)
int yk_handle_action(int index, const char *words)
{
	//yk:唤醒词和命令词暂时分开，方便处理
	if(index==eCMD_wakeup_uni) {
		yk_asr_wakeup(index, g_nlu_content_str_byle[index][0], words, g_nlu_content_str_byle[index][1]);
	} else if(0==strncmp(g_nlu_content_str_byle[index][0],"volume", strlen("volume"))) {
		yk_asr_volume(index, g_nlu_content_str_byle[index][0], words, g_nlu_content_str_byle[index][1]);
	} else {
		yk_asr_cmds(index, g_nlu_content_str_byle[index][0], words, g_nlu_content_str_byle[index][1]);
	}

	return index;
}
/******************************************************************************/

int user_handle_action(int index, unsigned int hashCode)
{
    u16 msg = KEY_NULL;

    if (index > NLU_CONTENT_SIZE) {
        return -1;
    }

    #ifdef EN_DISABLE_CMD_TABLE
    for (u8 i = 0; i < sizeof(no_fun_table); i++) {
        if (index == no_fun_table[i])
            return -1;
    }
    #endif

//  kws_auto_match_sys_cmd_action(index,hashCode);//yk：使用自定义的音量调整

    #if KWS_CMD_AUTO_MATCH_ACTION_EN && TOOL_CMD_AUTO_MATCH_ACTION_EN == 0
    kws_cmd_auto_match_action(index, hashCode);
    #endif

	#ifdef VOICE_ON_OFF_CMD
	if(eCMD_TurnOnvoice==index && gByle_kws_ctl.vioce_off==1) {
		printf("vioce_off999999999999999\n");
		gByle_kws_ctl.vioce_off=0;
		MyContrl.vioce_off=gByle_kws_ctl.vioce_off;
		my_user_save_info();
	}
	#endif

    #ifdef BYLE_kws_music_led
    msg = kws_cmd_led_handle_action(index);
    #elif defined(BYLE_KWS_CMD_MSG_TABLE)
    if (Byle_kws_msg_table[index] != KEY_NULL) {
        printf("app_task_put_key_msg=%d\n", index);
        kws_send_msg(Byle_kws_msg_table[index]);
        msg = Byle_kws_msg_table[index];
    }
    #endif

    #ifdef BYLE_KWS_SWITCH
    index = byle_switch_handle_action(index);
    #endif

//    kws_byle_lib_send_cmd(index);//yk：不用原来的app发送，后续自定义

    #if BYLE_UATR_ENABLE
    #ifdef UART_TX_AS_RX_CMD
    if (is_uart_cmd) {
        #if KWS_TONE_EN
        byle_kws_send_event(KEY_BYLE_KWS_POST_EVENT, index);
        #endif
    } else // uart cmd  donot send again
    #endif
    {
        #ifdef KWS_SDK_UATR_ENABLE // 使用web 串口控制数据
        if (kws_sdk_uart_cmd(index) == 0)
        #endif
        #if defined(BYLE_UART_SEND_USER_CMD_TABLE) && BYLE_UATR_ENABLE
        {
            byle_uart_tx(&cmd_table[index][0], BYLE_UART_SEND_USER_CMD_TABLE);
            printf_buf(&cmd_table[index][0], BYLE_UART_SEND_USER_CMD_TABLE);
        }
        #else
        printf(" define none  cmd\n");
        #endif
    }
    #endif

    #if BYLE_IR_EMITTER_ENABLE && KWS_CMD_AUTO_MATCH_ACTION_EN == 0
    index = ir_emitter_handle_action(index);
    #endif

    return index;
}

//------------------------------------------------------------------------------
#if (KWS_TYPE== kwsB1 || KWS_TYPE== kwsB2 || KWS_TYPE== kwsE)
static int user_map_command(int index)
{
    printf("map_command_index=%d\n", index);

    /**************************************************************************/
	//yk：过滤垃圾词
	#ifdef YK_CMD_RUBBISH
	if (YK_CMD_RUBBISH == index) {
        return -1;
    } else
	/**************************************************************************/
    #endif
        index = user_handle_action(index, 0);

    return index;
}
#else
static unsigned int byle_bkdr_hash(const char *key)
{
    unsigned int seed = 31; // 31 131 1313 13131 131313 etc..
    unsigned int hash = 0;
    unsigned char *cp = (unsigned char *)key;
    if (NULL == cp) {
        return 0;
    }
    while (*cp) {
        hash = (hash * seed + (*cp++)) & 0xFFFFFFFF;
    }
    return hash;
}
byle_nlu_content_mapping_t *get_g_nlu_content_mapping(void)
{
    return (byle_nlu_content_mapping_t *)(&g_nlu_content_mapping[0]);
}
static int user_map_command(const char *command)
{
    u8 cmd_data = 0;
    unsigned int hashCode = byle_bkdr_hash(command);
    int hashTableSize = sizeof(g_nlu_content_mapping) / sizeof(g_nlu_content_mapping[0]);
    int index = -1;
    int i;

    #ifdef APP_CHANGE_WAKEUP_CMD_EN
    index = updata_map_command_index(hashCode);
    if (index != -1) {
        return index;
    }
    #endif

	printf("\n-----hashCode: %u-----\n", hashCode);

    for (i = 0; i < hashTableSize; i++) {
        if (hashCode == g_nlu_content_mapping[i].key_word_hash_code
            #ifdef RE_DEFINE_MAPPING
            || hashCode == RE_DEFINE_MAPPING
        #endif
        ) {
            index = g_nlu_content_mapping[i].nlu_content_str_index;
            #ifdef RE_DEFINE_MAPPING
            if (hashCode == RE_DEFINE_MAPPING)
                index = RE_DEFINE_MAPPING_index;
            #endif

            printf("map_command_index=%d\n", index);

            /******************************************************************/
			//yk：过滤垃圾词
			#ifdef YK_CMD_RUBBISH
			if (YK_CMD_RUBBISH == index) {
                return -1;
            } else
			/******************************************************************/
            #endif
            {
                #if TOOL_KWS_CMD_ACTION_EN
                index = tool_kws_cmd_action(hashCode, index, command);
                #endif
                index = user_handle_action(index, hashCode);
                /**************************************************************/
				//yk:无播报时，此处直接处理。有播报时，在任务tone_handle中处理
				#if KWS_TONE_EN==0
				index = yk_handle_action(index, command);
				#endif
				/**************************************************************/
            }

            #if KWS_TONE_PASSIVE_EN && defined(KWS_TONE_PASSIVE_TABLE)
            for (i = 0; i < sizeof(need_tone_cmd_table); i++) {
                if (need_tone_cmd_table[i] == index) {
                    return index;
                }
            }
            return -1;
            #endif

            return index;
        }
    }
    return -1;
}
#endif

void kws_uart_data_handle(void)
{
    #if BYLE_UATR_ENABLE
    byle_uart_data_handle();
    #endif
}

#if 0 //yk：
static void byle_assign_nlu_type(int cmd_index)
{
    const char *cmd = NULL;
    const char *pcm = NULL;
    uint8_t need_reply = 1;
    uint8_t need_post = 1;
    int is_play = 0;
    int ret;
    const char **nlu = g_nlu_content_str_byle[cmd_index];
    cmd = nlu[0];
    pcm = nlu[1];

    if (0 == strcmp(cmd, "cmd_no")) {
        printf("cmd_no");
        return;
    }

    printf("cmd=%s, pcm=%s\n", cmd, pcm);

    if (need_reply) { // quick replay
        if (byle_pcm_play_ramdom(pcm, cmd) == 0) {
            is_play = 1;
        } else {
    		kws_tone_end_ctrl();
		}
    }
}
#endif

byle_err_t check_kws_timeout(void)
{
    u8 data_rsp_buffer[2];
    u8 cmd_data = 0;
    int ret = 0;

    printf("kws timeout");
    // wake_up_time_out_action();
    gByle_kws_ctl.user_play_tone_after_word_mode = KWS_WORK_RUNNING;

#if BYLE_UATR_ENABLE
    #ifdef SEND_USER_CMD_EXIT
    byle_uart_tx(&cmd_table[SEND_USER_CMD_EXIT][0], BYLE_UART_SEND_USER_CMD_TABLE);
    printf_buf(&cmd_table[SEND_USER_CMD_EXIT][0], BYLE_UART_SEND_USER_CMD_TABLE);
    #endif
#endif

#if KWS_TONE_EN == 0
    #if (KWS_CMD_MODE == ENGINE_KWS_MODE_WAKEUP)
    if (gByle_kws_ctl.is_audio_on == 0) {
        gByle_kws_ctl.engine_mode = ENGINE_KWS_MODE_WAKEUP;
        printf("kws set  ENGINE_KWS_MODE_WAKEUP%d", byle_kws_is_running());
        byle_kws_user_start(ENGINE_KWS_MODE_WAKEUP);
    }

    /**************************************************************************/
    //yk: 无播报情况(唤醒词模式才会处理休眠)
	yk_asr_sleep("sleep", DEFAULT_PCM_ASR_TIMEOUT);
	/**************************************************************************/

    #endif
#else
    byle_kws_send_event(KEY_BYLE_ASR_TIMEOUT_EVENT, 0);
#endif
    return KWS_NO_ERR;
}

extern void put_float(double fv);

#ifdef EN_SCORE_THRED_FOR_EVERY_CMD
static int map_command_index(const char *command, float score)
{
    unsigned int hashCode = byle_bkdr_hash(command);
    int hashTableSize = sizeof(g_nlu_content_mapping) / sizeof(g_nlu_content_mapping[0]);
    unsigned char index;
    int i;

    printf("hashCode  %u: ", hashCode);

    for (i = 0; i < hashTableSize; i++) {
        if (hashCode == g_nlu_content_mapping[i].key_word_hash_code
            #ifdef RE_DEFINE_MAPPING
            || hashCode == RE_DEFINE_MAPPING
            #endif
        ) {
            #ifdef RE_DEFINE_MAPPING
            if (hashCode == RE_DEFINE_MAPPING)
                return RE_DEFINE_MAPPING_index;
            #endif

            printf("map kws result:%s, set scord: ", command);
            put_float(g_nlu_score_thred[g_nlu_content_mapping[i].nlu_content_str_index]);
            printf("\n");
            return g_nlu_content_mapping[i].nlu_content_str_index;
        }
    }
    return 0;
}
#endif

float wakup_score = KWS_WAKEUP_SCORE_THRED;
float cmd_score = KWS_CMD_SCORE_THRED;
void set_kws_score(float wakup, float cmd)
{
    wakup_score = wakup;
    cmd_score = cmd;
}

void set_kws_score_osffset(s8 offset_score)
{
    wakup_score = KWS_WAKEUP_SCORE_THRED + offset_score;
    cmd_score = KWS_CMD_SCORE_THRED + offset_score;
    printf("wakup_score: ");
    put_float(wakup_score);
    printf("cmd_score: ");
    put_float(cmd_score);
}

/******************************************************************************/
#define YK_WORDS_MAX_LEN	(64)
char command_words[YK_WORDS_MAX_LEN+1];//yk：暂存命令字符串(一个中文汉字3字节，一个英文字母1字节)
extern bool yk_asr_words_pre_process(char *words);//yk：语音识别结果预处理
/******************************************************************************/
int byle_kws_loop(void)
{
    kws_result_msg_t kws_msg = {0};
    bool need_set_cmd_mode = 0;
    int ret;
    u8 i = 0;

    #if MIC_ANS_TYPE
    mic_ans_run();
    #endif

    #ifdef wakeUp_cmd
    engine_kws_mode temp_engine_mode = 0;
    temp_engine_mode = gByle_kws_ctl.engine_mode;
    gByle_kws_ctl.engine_mode = ENGINE_KWS_MODE_CMD;
    #endif
    ret = byle_kws_process(&kws_msg);
    #ifdef wakeUp_cmd
    gByle_kws_ctl.engine_mode = temp_engine_mode;
    #endif

	#if(KWS_TYPE== kwsA)
	if (ret == 0 && strlen(kws_msg.command)> 0)
	#elif(KWS_TYPE== kwsE)
	if (ret == 1 && strlen(kws_msg.command)> 0)
	#elif defined(kwsB_lib)
	if (ret == 0)
	#endif
	{
        printf("\n--------------------------------------------\n");
//      printf("kws result:%d", kws_msg.command_index);
        #if (KWS_TYPE== kwsE)
     	printf("kws command:%s,  ", kws_msg.command);
        #else
        printf("kws result:%s,\nscord: ", kws_msg.command);
        put_float(kws_msg.score);
//        if (byle_kws_mode_get() == ENGINE_KWS_MODE_WAKEUP) {
//            printf("KWS_WAKEUP_SCORE_THRED : ", KWS_WAKEUP_SCORE_THRED);
//            put_float(KWS_WAKEUP_SCORE_THRED);
//        } else {
//            printf("CMD_SCORE_THRED : ", KWS_CMD_SCORE_THRED);
//            put_float(KWS_CMD_SCORE_THRED);
//        }
//		printf("\n");
        #endif
        printf("\n--------------------------------------------\n");


        /**********************************************************************/
		//yk：语音识别结果预处理
        if(!yk_asr_words_pre_process(kws_msg.command)) {
        	printf("\ninvalid words = %s", kws_msg.command);
			return 0;
        }

       	//----------------------------------------------------------------------
		//yk：深睡眠灵敏度调整
		#if (KWS_CMD_MODE == ENGINE_KWS_MODE_WAKEUP)
		#ifdef YK_WAKEUP_DEEP_SLEEP_EN
		extern u32 timer_get_ms(void);
		static u32 last_asr_time;
		u32 time_span;

		time_span = timer_get_ms() - last_asr_time;
		if(time_span > YK_TIME_TO_DEEP_SLEEP_S*1000) {
			wakup_score = YK_DEEP_SLEEP_WAKEUP_THRED;//深睡眠阈值
			printf("\nDeep-sleep wakeup score = ");
			put_float(wakup_score);
		} else {
			wakup_score = KWS_WAKEUP_SCORE_THRED;//正常阈值
			printf("\nNormal wakeup score = ");
			put_float(wakup_score);
		}
		#endif
		#endif

       	/**********************************************************************/

        #ifdef wakeUp_cmd
        if (gByle_kws_ctl.engine_mode == ENGINE_KWS_MODE_WAKEUP) {
            for (i = 0; i < wakeUp_cmd; i++) {
                if (kws_msg.command_index == wakeUp_cmd_table[i]) {
                    printf(" on wake up cmd %d ", kws_msg.command_index);
                    break;
                }
            }
            if (i >= wakeUp_cmd) {
                printf(" no wake up cmd %d ", kws_msg.command_index);
                return 0;
            }
        }
        #endif

        //----------------------------------------------------------------------
        #if (KWS_TYPE==kwsA)
        #ifdef EN_SCORE_THRED_FOR_EVERY_CMD
        //**********************************************************************
		//yk: 修改为只针对唤醒词深睡眠调整灵敏度(上面已经判断获取了wakup_score)
		//if (kws_msg.score >= g_nlu_score_thred[map_command_index(kws_msg.command, kws_msg.score)])
		//----------------------------------------------------------------------
		int cmd_index = map_command_index(kws_msg.command, kws_msg.score);
		float score = g_nlu_score_thred[cmd_index];
		if(cmd_index==0) {//唤醒词
			score = wakup_score;
		}
        if (kws_msg.score >= score)
        //**********************************************************************
        #else
        if (((byle_kws_mode_get() == ENGINE_KWS_MODE_WAKEUP) && (kws_msg.score >= wakup_score)) ||
            ((byle_kws_mode_get() == ENGINE_KWS_MODE_CMD) && (kws_msg.score >= cmd_score)))
        #endif
        #endif
        {
            //******************************************************************
			//yk：深睡眠记录更新时间
        	#if (KWS_CMD_MODE == ENGINE_KWS_MODE_WAKEUP)
			#ifdef YK_WAKEUP_DEEP_SLEEP_EN
			last_asr_time = timer_get_ms();//记录语音识别时间
			#endif
			#endif
			//******************************************************************

            #if defined(kwsB_lib) || (KWS_TYPE==kwsE)
            kws_msg.command_index = user_map_command(kws_msg.command_index);
            #else
            kws_msg.command_index = user_map_command(kws_msg.command);
            #endif

            #if (KWS_CMD_MODE == ENGINE_KWS_MODE_WAKEUP)
            if (kws_msg.command_index != -1)
                byle_kws_timer_out_set(BYLE_ASR_TIMEOUT);

            if (byle_kws_mode_get() == ENGINE_KWS_MODE_WAKEUP) {
                printf(" ENGINE_KWS_MODE_WAKEUP ok \n");
                ret = byle_kws_stop();
                if (ret != 0) {
                    printf("byle_kws_stop failed\n");
                }

                gByle_kws_ctl.engine_mode = ENGINE_KWS_MODE_CMD;
                #if KWS_TONE_PASSIVE_EN && defined(KWS_TONE_PASSIVE_TABLE)
                if (kws_msg.command_index != -1) {
                    need_set_cmd_mode = 1;
                }
                #endif

                if (gByle_kws_ctl.vioce_off == 1) {
                    need_set_cmd_mode = 1;
                }
                #if KWS_TONE_EN == 0
                need_set_cmd_mode = 1;
                #endif

                if (need_set_cmd_mode == 1) {
                    byle_kws_user_start(ENGINE_KWS_MODE_CMD);
                }
            }
            #endif

            #if KWS_TONE_EN
            if (kws_msg.command_index != -1) {
                #if MIC_ANS_TYPE
                if (gByle_kws_ctl.vioce_off == 0) {
                    byle_kws_stop();
                }
                #endif

                /**************************************************************/
                //byle_kws_send_event(KEY_BYLE_KWS_POST_EVENT, kws_msg.command_index);
				//yk:改为多发一个命令字符串command_words
				memset(command_words, 0, sizeof(command_words));
				int len = strlen(kws_msg.command);
				if(len>YK_WORDS_MAX_LEN) {
					len = YK_WORDS_MAX_LEN;
				}
				memcpy(command_words, kws_msg.command, len);
				os_taskq_post_event("byle_tone", 3, KEY_BYLE_KWS_POST_EVENT, kws_msg.command_index, command_words);
				/**************************************************************/
            }
            #endif
        }
    }

    return 0;
}

void set_kws_start_flag(u8 flag)
{
    printf("set_kws_start_flag\n");
    gByle_kws_ctl.set_kws_start_flag = 1;
}

void wait_kws_stop_flag()
{
    if (byle_kws_is_running()) {
        printf("wait_kws_stop_flag\n");
        gByle_kws_ctl.set_kws_stop_flag = 1;
        os_sem_pend(&gByle_kws_ctl.stop_sem, 10);
    }
}

void set_user_play_tone_befor_word_mode(void)
{
    if (byle_kws_is_running()) {
        gByle_kws_ctl.user_play_tone_after_word_mode = gByle_kws_ctl.state;
        byle_kws_user_stop(KWS_WORK_IDLE); // KWS_WORK_INIT);//
    }
}

void set_user_play_tone_after_word_mode(void)
{
    if (!byle_kws_is_running()) {
        gByle_kws_ctl.state = gByle_kws_ctl.user_play_tone_after_word_mode;
        byle_kws_user_start(gByle_kws_ctl.engine_mode);
    }
}

void byle_kws_timer_out_set(u8 time_out)
{
    #if (KWS_CMD_MODE == ENGINE_KWS_MODE_WAKEUP)
    gByle_kws_ctl.kws_asr_time_out_cnt = time_out * 10;
    #endif
    printf("kws_asr_time_out set :%d", time_out);
}

int byle_kws_app_msg(int msg)
{
    switch (msg) {
    case MSG_BYLE_KWS_ON_OFF:
        if (gByle_kws_ctl.exit_flag == 0x55) {
            byle_kws_app_restart();
        } else {
            byle_kws_app_exit();
        }
        break;

    case MSG_BYLE_KWS_START:
        byle_kws_app_restart();
        break;

    case MSG_BYLE_KWS_STOP:
        byle_kws_app_exit();
        break;

    default:
        break;
    }
    return 0;
}

/*******************************************************************************
 *
 ******************************************************************************/
#if KWS_TONE_EN

void byle_kws_send_event(int event_id, int command_index)
{
    int error = 0;
    printf("byle_kws_send_event event_id %d =command_index:%d  ", event_id, command_index);
    error = os_taskq_post_event("byle_tone", 2, event_id, command_index);
}

void kws_play_tone(u16 index)
{
#if (KWS_CMD_MODE == ENGINE_KWS_MODE_WAKEUP)
    if (gByle_kws_ctl.kws_asr_time_out_cnt) {
        byle_kws_timer_out_set(BYLE_ASR_TIMEOUT);
    }
    gByle_kws_ctl.user_play_tone_after_word_mode = gByle_kws_ctl.state;
#endif
    printf("kws_play_tone=%d", index);
    byle_kws_send_event(KEY_BYLE_PLAY_EVENT, index);
}

void kws_tone_end_ctrl(void)
{
    printf("kws_tone_end_ctrl\n");

    gByle_kws_ctl.is_audio_on = 0;
    gByle_kws_ctl.chenk_audio_cnt = 0;
    if (!byle_kws_is_running()) {
        printf("byle_kws_is_stop %d\n", byle_kws_mode_get());
        #if USER_SUPPORT_PROFILE_A2DP && TCFG_APP_BT_EN
        if (a2dp_get_status() == BT_MUSIC_STATUS_STARTING && app_get_curr_task() == APP_BT_TASK) {
            gByle_kws_ctl.is_audio_on = 1;
        } else if (app_get_curr_task() == APP_BT_TASK)
        #endif
        {
            set_kws_start_flag(1);
            os_sem_post(&gByle_kws_ctl.mic_adc_sem);
        }
    }
}

static void tone_handle(void)
{
    int msg[Q_KWS_MSG_SIZE + 1] = {0, 0, 0, 0, 0, 0, 0};
    int command_index = -1;
    int ret = 0;

    while (1) {
        ret = os_task_pend("taskq", msg, ARRAY_SIZE(msg));
        if (ret != OS_TASKQ) {
            continue;
        }
        if (msg[0] == Q_EVENT) {
            switch (msg[1]) {
            case KEY_BYLE_ASR_TIMEOUT_EVENT:
                /*
                #ifdef DEFAULT_PCM_ASR_TIMEOUT
                #if KWS_TONE_PASSIVE_EN == 0
                if (gByle_kws_ctl.vioce_off == 0) {
                    if (0 != byle_pcm_play(DEFAULT_PCM_ASR_TIMEOUT, "exitUni")) {
                        printf("byle_kws_mode_set   ENGINE_KWS_MODE_WAKEUP");
                    }
                }
                #endif
                #endif
                */
                gByle_kws_ctl.engine_mode = ENGINE_KWS_MODE_WAKEUP;
                printf("KEY_BYLE_ASR_TIMEOUT_EVENT\n");
                /**************************************************************/
				//yk:
				#if (KWS_CMD_MODE == ENGINE_KWS_MODE_WAKEUP)
				yk_asr_sleep("sleep", DEFAULT_PCM_ASR_TIMEOUT);
				#endif
				/**************************************************************/
                if (!get_user_play_state()) {
                    kws_tone_end_ctrl();
                }
                break;

            case KEY_BYLE_KWS_POST_EVENT:
                command_index = msg[2];
                printf("recv result:  command_index %d  ", command_index);
                #if (KWS_CMD_MODE == ENGINE_KWS_MODE_WAKEUP)
                #ifdef UART_TX_AS_RX_CMD
                if (is_uart_cmd == 0) // uart cmd
                #endif
                {
                    gByle_kws_ctl.engine_mode = ENGINE_KWS_MODE_CMD;
                    byle_kws_timer_out_set(BYLE_ASR_TIMEOUT);
                }
                #endif
                /**************************************************************/
                //yk:
				//byle_assign_nlu_type(command_index);
                #ifdef VOICE_ON_OFF_CMD
                if (eCMD_TurnOffvoice == command_index && gByle_kws_ctl.vioce_off == 0) {
                    printf("vioce_off888888888888888888888888\n");
                    gByle_kws_ctl.vioce_off = 1;
                    MyContrl.vioce_off = gByle_kws_ctl.vioce_off;
                    my_user_save_info();
                }
                #endif
                yk_handle_action(msg[2], msg[3]);
                //yk: 修正无播报不识别bug
                if (!get_user_play_state()) {
                	kws_tone_end_ctrl();
                }
                /**************************************************************/
                break;

            #ifdef KWSA_SDK_POWER_ON_TONE
            case KEY_BYLE_PCM_WELCOME_EVENT:
                LOGE(KWS_TAG, "KWSA_SDK_POWER_ON_TONE%d %s", msg[1]);
                user_player_by_name(KWSA_SDK_POWER_ON_TONE);
                break;
            #endif

            case KEY_BYLE_PLAY_EVENT:
				#if MIC_ANS_TYPE
				wait_kws_stop_flag();
				#endif
                user_play_filenum(msg[2]);
                break;

            /******************************************************************/
			//yk: 自定义播报
			case KEY_YK_PLAY_EVENT:
				#if MIC_ANS_TYPE
				wait_kws_stop_flag();
				#endif
                user_play_direct(msg[2], (char *)msg[3]);
                break;
            /******************************************************************/

            default:
                LOGE(KWS_TAG, "unknown event %d", msg[1]);
                break;
            }

        } else {
            LOGE(KWS_TAG, "msg not Q_EVENT");
        }
    }
}

#endif

/*******************************************************************************
 *
 ******************************************************************************/
void kws_100ms_timer(void)
{
    if (gByle_kws_ctl.kws_asr_time_out_cnt > 1) {
        gByle_kws_ctl.kws_asr_time_out_cnt--;
        if (gByle_kws_ctl.kws_asr_time_out_cnt % 10 == 0)
            printf("gByle_kws_ctl.kws_asr_time_out_cnt=%d\n", gByle_kws_ctl.kws_asr_time_out_cnt / 10);
            /*	 if(--gByle_kws_ctl.kws_asr_time_out_cnt==0)
                {
                 check_kws_timeout();
                // gByle_kws_ctl.kws_asr_time_out_cnt=50;

            }*/
    }
    if (gByle_kws_ctl.is_audio_on == 0) {
        if (gByle_kws_ctl.chenk_audio_cnt) {
            if (--gByle_kws_ctl.chenk_audio_cnt == 0) {
                printf("byle_kws_start888 %d \n", byle_kws_is_running());
                if (!byle_kws_is_running()) {
                    byle_kws_user_start(gByle_kws_ctl.engine_mode);
                }
            }
        }
    } else {
        if (gByle_kws_ctl.chenk_audio_cnt < 40) {
            if (++gByle_kws_ctl.chenk_audio_cnt == 40) {
                printf("byle_kws_stop 88 \n");
                //  if(byle_kws_is_running())
                //  byle_kws_user_stop(KWS_WORK_INIT);
            }
        }
    }
}

bool is_cpu_reset_in_asr(void)
{
    static u8 is_user_cpu_reset = 0;
    UPDATA_PARM *p = UPDATA_FLAG_ADDR;

    log_info("is_cpu_reset_in_asr : %x", p->parm_result);
    if (p->parm_result == 0x55aa) {
        is_user_cpu_reset = 1;
    }
    return is_user_cpu_reset;
}

u16 reset_ram_info(u16 parm_result)
{
    UPDATA_PARM *p = UPDATA_FLAG_ADDR;

    p->parm_result = parm_result;
    log_info("reset_ram_info : %x", p->parm_result);

    return p->parm_result;
}

#if defined(Byle_Kws_Lib_Type) && (Byle_Kws_Lib_Type > KwsA_Grammar_max) && !defined(FIX_KWS_LIB_NAME)
const char *get_grammar_addr(void)
{
    #if APP_CHANGE_WAKEUP_CMD_EN
    unsigned int *grammar_addr = NULL;
    grammar_addr = get_updata_grammar_addr();
    if (grammar_addr != NULL) {
        return grammar_addr;
    }
    #endif

	#ifndef  KWS_KEYWORD_RES
	return global_kws_lp_grammar;
	#endif

	return NULL;
}
#endif

//yk: 自定义
#ifndef YK_INIT_MODE
#define YK_INIT_MODE ENGINE_KWS_MODE_WAKEUP
#endif

void byle_kws_app(void)
{
    int err = 0;

    printf("byle_kws_app  ....  \n");
    if (gByle_kws_ctl.state == KWS_WORK_RUNNING) {
        printf("byle_app running  \n");
        return;
    }
    printf(" byle_app  task_start  \n");

    gByle_kws_ctl.vioce_off = MyContrl.vioce_off;
    gByle_kws_ctl.state = KWS_WORK_INIT;
    gByle_kws_ctl.engine_mode = YK_INIT_MODE;//ENGINE_KWS_MODE_WAKEUP;
    gByle_kws_ctl.user_play_tone_after_word_mode = KWS_WORK_RUNNING;
    gByle_kws_ctl.is_audio_on = 0;
    gByle_kws_ctl.is_ans_on = 0;
    os_sem_create(&gByle_kws_ctl.stop_sem, 0);
    os_sem_create(&gByle_kws_ctl.mic_adc_sem, 0);
    byle_kws_audio_init(MIC_GAIN);
    gByle_kws_ctl.Authorization_type = Byle_Authorization_file;
    gByle_kws_ctl.g_decoder_size = KWS_DECODER_BUF_SIZE;
    gByle_kws_ctl.use_id = BYLE_SDK_USE_ID;

#ifndef  KWS_KEYWORD_RES
	set_user_grammar_buffer(get_grammar_addr());
#endif

#ifdef APP_CHANGE_WAKEUP_CMD_EN
    kws_updata_init();
#endif

    clock_add_set(ASR_CLK);
    err = task_create(byle_kws_app_task, NULL, "byle_asr");
    if (err != OS_NO_ERR) {
        printf("%s creat fail %x\n", __FUNCTION__, err);
    }

#if (KWS_CMD_MODE == ENGINE_KWS_MODE_WAKEUP)
    if (gByle_kws_ctl.engine_mode == ENGINE_KWS_MODE_CMD)
        byle_kws_timer_out_set(BYLE_ASR_TIMEOUT);
#endif

#if BYLE_UATR_ENABLE
    #ifdef SEND_USER_CMD_POWER
    byle_uart_tx(&cmd_table[SEND_USER_CMD_POWER][0], BYLE_UART_SEND_USER_CMD_TABLE);
    printf_buf(&cmd_table[SEND_USER_CMD_POWER][0], BYLE_UART_SEND_USER_CMD_TABLE);
    #endif
#endif

#if KWS_TONE_EN
    err = task_create(tone_handle, NULL, "byle_tone");
    if (err != OS_NO_ERR) {
        printf("%s creat fail %x\n", __FUNCTION__, err);
    }
    os_time_dly(1);// delay for kws intok,to tone
    #ifdef KWSA_SDK_POWER_ON_TONE11 //
    #if KWS_TONE_PASSIVE_EN == 0
    if (gByle_kws_ctl.vioce_off == 0)
        byle_kws_send_event(KEY_BYLE_PCM_WELCOME_EVENT, 0);
    #endif
    #endif
#endif

    kws_asr_time_out_id = sys_hi_timer_add(NULL, kws_100ms_timer, 100);
    gByle_kws_ctl.exit_flag = 0;

	/**************************************************************************/
    //yk:需要放在播报任务创建之后
    //yk:只有上电第一次才执行(此函数byle_kws_app()在挂断电话等情况会多次调用)
    static int flag = 0;
    if(!flag) {
    	flag = 1;
		yk_asr_welcome("welcome", DEFAULT_PCM_WELCOME);
	}
	/**************************************************************************/

    printf("byle_kws_app tast start  OK55555555555555\n");
}

int byle_kws_app_exit(void)
{
    int err = -1;

    if (gByle_kws_ctl.exit_flag != 0x55 && gByle_kws_ctl.state != KWS_WORK_INIT) {
        log_info("byle_kws_app_exit\n");
        gByle_kws_ctl.state = KWS_WORK_IDLE;
        os_time_dly(2); //  加了os延时 byle_kws_app_exit ,需要在任务线程里调用，或者发消息 MSG_BYLE_KWS_STOP

        byle_kws_user_stop(KWS_WORK_INIT);
        gByle_kws_ctl.state = KWS_WORK_INIT;

        byle_kws_audio_release();
        log_info("byle_kws_audio_release\n");

        if (kws_asr_time_out_id) {
            sys_hi_timer_del(kws_asr_time_out_id);
        }
        kws_asr_time_out_id = 0;

        os_sem_del(&gByle_kws_ctl.mic_adc_sem, 0);
        os_sem_del(&gByle_kws_ctl.stop_sem, 0);
        log_info("task_kill byle_asr\n");

        task_kill("byle_asr");
        #if KWS_TONE_EN
        task_kill("byle_tone");
        #endif

        clock_remove_set(ASR_CLK);
        gByle_kws_ctl.kws_asr_time_out_cnt = 0;

        log_info("byle_kws_app_exit ok free:%u\n", xPortGetFreeHeapSize());
        gByle_kws_ctl.exit_flag = 0x55;
    }

    return err;
}

bool is_byle_kws_app_exit(void)
{
    if (gByle_kws_ctl.exit_flag == 0x55) {
        return 1;
    }
    return 0;
}

int byle_kws_app_restart(void)
{
    int err = -1;

    #ifdef KWS_300K_lib
    #if TCFG_USER_BT_CLASSIC_ENABLE
    if (app_get_curr_task() == APP_BT_TASK) {
        return err;
    }
    #endif
    #endif

    if (gByle_kws_ctl.exit_flag != 0x55) {
        byle_kws_user_start(gByle_kws_ctl.engine_mode);
    } else {
        gByle_kws_ctl.exit_flag = 0;
        printf("byle_kws_app_restar \n");
        byle_kws_app();
        err = 0;
    }
    return err;
}

/*----------------------------------------------------------------------------*/
u16 kwsCmdProcess(u16 Cmd, u8 *CmdData, u8 datalen)
{
    switch (Cmd) {
    case SLAVE_USER_KWS_TONE_CMD:
        #if KWS_TONE_EN
        kws_play_tone(CmdData[0]);
        #endif
        break;

    case SLAVE_USER_KWS_INDEX_CMD:
        is_uart_cmd = 1;
        user_handle_action(CmdData[0], 0);
        is_uart_cmd = 0;
        break;

    case SLAVE_USER_KWS_SET_ASR_TIMEOUT_CMD:
        byle_kws_timer_out_set(CmdData[0]);
        break;
    }
    return 0;
}
/*******************************************************************************
 *
 ******************************************************************************/
#else
byle_nlu_content_mapping_t __attribute__((weak)) * get_g_nlu_content_mapping(void)
{
    return NULL;
}

#endif
