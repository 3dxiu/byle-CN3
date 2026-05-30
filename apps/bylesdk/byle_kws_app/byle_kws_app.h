#ifndef _BYLE_KWS_APP_H_
#define _BYLE_KWS_APP_H_
#include "os/os_api.h"
#include "key_event_deal.h"
#include "circular_buf.h"
#include "byle_uart_api.h"

#include "byle_msg.h"

//------------------------------------------------------------------------------
enum {
    KEY_BYLE_KWS_POST_EVENT = 0,
    KEY_BYLE_PLAY_EVENT,
    KEY_BYLE_PCM_WELCOME_EVENT,
    KEY_BYLE_ASR_TIMEOUT_EVENT,
    KEY_BYLE_KWS_KEY_EVENT,

    KEY_YK_PLAY_EVENT, // yk:
};

enum {
    YK_PLAY_RANDOM,
    YK_PLAY_ORDER,
};

enum {
	YK_MSG_IO,
	YK_MSG_IO_KEY,
	YK_MSG_ADC_KEY,
	YK_MSG_SYNC,
	YK_MSG_BLE_APP,
	YK_MSG_BLE_24G,
	YK_MSG_ASR,
};

enum {
	BLE_MSG_CONN,
	BLE_MSG_HAND_SHAKE,
	BLE_MSG_UPDATE,
};

//------------------------------------------------------------------------------
typedef enum {
    KWS_WORK_INIT = 0,
    KWS_WORK_IDLE,
    KWS_WORK_RUNNING
} kws_work_state;

typedef enum {
    ENGINE_MODE_WAKEUP = 0,
    ENGINE_MODE_CMD,
    ENGINE_MODE_INVALID
} engine_kws_mode;

typedef struct {
    cbuffer_t audio_rx_cbuffer;
    u8 *audio_r_buf;
    u8 *g_decoder_pool;
    u32 g_decoder_size;
    u8 set_kws_stop_flag;
    u8 set_kws_start_flag;
    u8 user_play_tone_after_word_mode;
    u8 chenk_audio_cnt;
    u8 exit_flag;
    u8 is_audio_on;
    u8 vioce_off;
    u16 kws_asr_time_out_cnt;
    u8 is_adc_audio_irq_handler_int;
    u8 is_app_audio_output_init;
    u8 is_mic_analog_init;
    u8 is_ans_on;
    u8 Authorization_type;
    kws_work_state state;
    engine_kws_mode engine_mode;
    char *use_id;
#ifdef kwsB_lib
    void *g_ivw_inst;
    int wakeup_state;
    const void *mlp_res;
    const void *filler_keywords_res;
    int wakeup_success;
    int iResID;
    int score;
#endif
    OS_SEM mic_adc_sem;
    OS_SEM stop_sem;

} byle_kws_ctl;

extern byle_kws_ctl gByle_kws_ctl;

typedef struct {
    unsigned int key_word_hash_code;     /* 存放识别词汇对应的hashcode */
    unsigned char nlu_content_str_index; /* 存放nlu映射表中的索引，实现多个识别词汇可对应同一个nlu，暂支持256条，如果不够换u16 */
    char *hash_collision_orginal_str;    /* 类似Java String equal，当hash发生碰撞时，赋值为识别词汇，否则设置为NULL */
} byle_nlu_content_mapping_t;

typedef struct kws_context {
    void *kws;
    kws_work_state state;
    engine_kws_mode engine_mode;
    int am_id;
    char cmd[32];
} kws_context_t;

#ifdef kwsB_lib
const void *get_keywords_addr(void);

const void *get_mlp_output_addr(void);
typedef struct kws_result_msg {
    int event_id;
    int command_index;
} kws_result_msg_t;

#elif (KWS_TYPE==kwsE)

#define KWS_DECODER_BUF_SIZE   (50*1024)
typedef struct kws_result_msg {
	char command[64];
	int command_index;
} kws_result_msg_t;

#else

typedef struct kws_result_msg {
    float score;
    int event_id;
    char command[256];
    int command_index;
} kws_result_msg_t;

#endif

#if 1 // defined(CONFIG_ARPT_PRINT) && CONFIG_ARPT_PRINT
#define ArptPrint(...) printf(__VA_ARGS__)
#else
#define ArptPrint(...)
#endif
void byle_is_audio_init_set(u8 audio_init);
u16 reset_ram_info(u16 parm_result);
void user_power_on_init(void);
void wati_user_play_end(void);
void kws_tone_end_ctrl(void);
void set_kws_score(float wakup, float cmd);
void set_kws_score_osffset(s8 offset_score);
engine_kws_mode byle_kws_mode_get(void);
void byle_mic_analog_init(u8 mic_ldo_vsel, u8 mic_bias);
void byle_audio_adc_mic_close(void);
void set_mic_onoff(u8 onoff);
void get_mic_energy_lib_int(int mic_off_value);
void mic_enercy_rx_cb(s16 *data, int len);
void byle_kws_send_event(int event_id, int command_index);
void audio_ans_pause(u8 pasuse);
void byle_audio_irq_init(void (*handler)(void));
int byle_kws_user_stop(kws_work_state stop_work_state);
int byle_kws_app_msg(int msg);
void byle_kws_timer_out_set(u8 time_out);
int byle_kws_audio_rx_cb(s16 *data, int len);
int byle_kws_user_start(engine_kws_mode engine_mode);
bool byle_kws_is_running(void);
void kws_play_tone(u16 index);
void set_user_play_tone_after_word_mode(void);
void clear_mic_buf(void);
void byle_kws_app_pause(u8 pause);

void set_kws_start_flag(u8 flag);
int byle_kws_app_exit(void);
int byle_kws_app_restart(void);
void byle_kws_app_task(void *arg);
int byle_kws_process(kws_result_msg_t *kws_msg);
void kws_send_sys_event(struct sys_event *e);
void kws_key_map(struct sys_event *e);
u16 kwsCmdProcess(u16 Cmd, u8 *CmdData, u8 datalen);
bool is_byle_kws_app_exit(void);
int kws_cmd_auto_match_action(int cmd_index, unsigned int hashCode);

struct ans_cfg {
    u16 sample_rate;
    u8 ansmode;
    u8 aec_SimplexTail;
    u8 aec_tail_length; /*AEC复杂等级:2~10,default：5*/
    int aec_SimplexThr;
    float aec_RefEngThr;
    float aec_DT_AggressiveFactor;
    float ES_AggressFactor;
    float ES_MinSuppress;
    float ANS_AggressFactor;
    float ANS_MinSuppress;
    float ANS_NoiseLevel;
    u8 wn_en;
    u16 wn_gain; /*white_noise gain*/
    u8 agc_en;
    float max_gain;   // default: 8.f(0 ~ 24 dB)
    float min_gain;   // default: 0.f(-20 ~ 24 dB)
    float speech_thr; //-50.f(-70 ~ -40 dB)
};

#define ANS_MODE_NONE 0              /* 无 */
#define ANS_MODE_AEC_ONLY 1          /* 仅 AEC */
#define ANS_MODE_ENHANCE_ONLY 2      /* 单麦降噪 */
#define ANS_MODE_AEC_ENHANCE 3       /* 单麦降噪 + AEC */
#define ANS_MODE_FBF 4               /* 定向拾音 */
#define ANS_MODE_OMN 5               /* 全向降噪 */
#define ANS_MODE_DLE 6               /* 通话降噪 */
#define ANS_MODE_BYPASS 7            /* 透传模式 */
#define ANS_MODE_LOWPOWER 8          /* 低功耗模式: AEC + 去混响 + 双麦降噪 */
#define ANS_MODE_LP_NO_AEC 9         /* 低功耗模式: 去混响 + 双麦降噪 */
#define ANS_MODE_FENHANCE 10         /* 单麦降噪，频域输出 */
#define ANS_MODE_FBF_2MIC 11         /* 双麦定向降噪模式，当前适用智能穿戴 */
#define ANS_MODE_AEC_FBF_2MIC 12     /* AEC 模式 + 双麦定向降噪*/
#define ANS_MODE_DLNR 13             /* 单通道 DL 降噪模式 */
#define ANS_MODE_AEC_MCLP_ENHANCE 14 /*全向降噪: AEC + 去混响 + 单通道平稳噪声抑制*/
#define ANS_MODE_AEC_DLNR 15
#define ANS_MODE_MCLP 24
#define ANS_MODE_MCLP_ENHANCE 25     /*全向降噪: 去混响 + 单通道平稳噪声抑制*/
#define ANS_MODE_MCLP_ENHANCE_AGC 26 /*全向降噪: 去混响 + 单通道平稳噪声抑制 + 自动增益*/

int ansA_open(int (*ans_out_hdl)(s16 *data, u16 len), int32_t mode, void *heap_buffer);
int ansA_close(void);
int ansA_run(s16 *input_buf, int16_t *ref);
int get_anAheapsize(int32_t mode);

int ansC_close(void);
void aecC_refbuf(s16 *buf, u16 len);
void ansC_in_buf(s16 *buf, u16 len);
int ansC_open(struct ans_cfg ansctl, int (*ans_out_hdl)(s16 *data, u16 len));
int mic_ans_out(s16 *data, u16 len);

#define CAPTURE_SAMPLE_BYTE 2
#define CAPTURE_SAMPLE_RATE 16000
#define CAPTURE_SAMPLE_LEN_MS (CAPTURE_SAMPLE_RATE / 1000)
#define CAPTURE_FRAME_MS 16
#define CAPTURE_FRAME_LEN_1CH (CAPTURE_FRAME_MS * CAPTURE_SAMPLE_LEN_MS)
#define CAPTURE_FRAME_SIZE_1CH (CAPTURE_FRAME_LEN_1CH * CAPTURE_SAMPLE_BYTE)

typedef enum {
    KWS_NO_ERR = 0,
    KWS_INVALID_STATE_ERR,
    KWS_OPEN_ERR,
    KWS_CLOSE_ERR,
    KWS_START_ERR,
    KWS_STOP_ERR,
    KWS_DEST_ERR,
    KWS_SUSP_ERR,
    KWS_THREAD_ERR,
    KWS_INVALID_HANDLE_ERR,
    KWS_INVALID_FILE_ERR,
    KWS_INVALID_SIZE_ERR,
    KWS_INVALID_FORMAT_ERR,
    KWS_INVALID_PARAM_ERR,
    KWS_NO_CMD_ERR,
    KWS_NO_MEM_ERR,
    KWS_NO_SUPPORT_ERR,
    KWS_MODULE_INIT_ERR,
    KWS_MODULE_UNINIT_ERR,
    KWS_MODULE_INIT_ALREADY_ERR,
    KWS_MODULE_BUSY_ERR,
    KWS_MODULE_NONE_ERR,
    KWS_INVALID_USERNAME_ERR,
    KWS_INVALID_PASSWORD_ERR,
    KWS_NO_PERMISION_ERR,
    KWS_GET_STATUS_ERR,
    KWS_SET_STATUS_ERR,
    KWS_ERR_NUM_END
} byle_err_t;

typedef enum {
    COMMON_STOP_EVENT = 0,
    COMMON_RESUME_EVENT,
    AUDIO_PLAY_END_EVENT,
    INVALID_EVENT_ID_EVENT_INVALID,
    SESSION_MGR_REVIEW_EVENT,
    VUI_APP_SETTING_EVENT,
    VUI_APP_SLEEP_EVENT,
    VUI_APP_VOLUME_SETTING_EVENT,
    VUI_APP_WAKEUP_EVENT,
    VUI_APP_MIC_MUTE_EVENT,
    VUI_APP_MIC_UNMUTE_EVENT,
    VUI_LOCAL_ASR_SELF_RESULT_EVENT,
    VUI_LOCAL_ASR_TIMEOUT_EVENT,
    VUI_LOCAL_ASR_FAIL_EVENT,
    WATCH_DOG_FEED_EVENT,
    APP_GOTO_WAKEUP_EVENT,
    APP_SLEEP_MODE_EVENT,
    USER_AUDIO_PLAY_EVENT,
    USER_AUDIO_STOP_EVENT,
    USER_GOTO_SLEEPING_EVENT,
    USER_GOTO_AWAKEND_EVENT,
    USER_MIC_MUTE_EVENT,
    USER_VOLUME_SETTING_EVENT,
} BYLE_EVENT_TYPE;
int byle_kws_stop(void);

unsigned int bkdr_hash(const char *key);

#define LOGD(tag, fmt, ...) // log_debug(fmt, ##__VA_ARGS__)
#define LOGT(tag, fmt, ...) // log_info(fmt, ##__VA_ARGS__)
#define LOGI(tag, fmt, ...) // log_info(fmt, ##__VA_ARGS__)
#define LOGW(tag, fmt, ...) // log_print(__LOG_WARN,NULL,"<Warn>: " STR(tag) fmt "\r\n", ## __VA_ARGS__)
#define LOGE(tag, fmt, ...) // log_error(fmt, ##__VA_ARGS__)
#define LOGR(tag, fmt, ...) // printf("<RAW>: " "["tag"]" fmt, ##__VA_ARGS__)
#define ArptPrint(...)      // printf( __VA_ARGS__ )

/*******************************************************************************
 * yk:
 ******************************************************************************/
void yk_asr_welcome(const char *cmd, const char *pcm);
void yk_asr_sleep(const char *cmd, const char *pcm);
void yk_asr_wakeup(int idx, const char *cmd, const char *words, const char *pcm);
void yk_asr_cmds(int idx, const char *cmd, const char *words, const char *pcm);
void yk_asr_volume(int idx, const char *cmd, const char *words, const char *pcm);

/*******************************************************************************
 *
 ******************************************************************************/
#if defined(byle_KwsA_LIGHT_EN_E1_LIB_H)
    #include "byle_KwsA_LIGHT_EN_E1_LIB.h" // 新生成的库.h，可以按照名字保存下来，方便管理
    #include "byle_KwsA_LIGHT_EN_E1_LIB_grammar.h"
#elif defined(byle_KwsA_LIGHT_EN_E3_LIB_H)
    #include "byle_KwsA_LIGHT_EN_E3_LIB.h"
    #include "byle_KwsA_LIGHT_EN_E3_LIB_grammar.h"
#elif defined(byle_kws_light_libC2_h)
    #include "byle_kws_light_libC2.h"
    #include "byle_kws_light_libC2_grammar.h"
#elif defined(byle_kws_light_lib_155_h)
    #include "byle_kws_light_lib_155.h"
    #include "byle_kws_light_lib_155_grammar.h"
#elif defined(byle_kws_light_lib_156_h)
    #include "byle_kws_light_lib_156.h"
    #include "byle_kws_light_lib_156_grammar.h"
#elif defined(byle_KwsA_switch_S1_lib_H)
    #include "byle_KwsA_switch_S1_lib.h"
    #include "byle_KwsA_LIGHT_EN_E1_LIB_grammar.h"
#elif defined(byle_kws_FAN_LIGHT_D1_LIB_H)
    #include "byle_kws_FAN_LIGHT_D1_LIB.h" //
    #include "byle_kws_FAN_LIGHT_D1_LIB_grammar.h"
#elif defined(byle_kwsA_Air_Conditioner_K1_size_SS_lib_H)
    #include "byle_kwsA_Air_Conditioner_K1_lib.h"
    #include "byle_kwsA_Air_Conditioner_K1_ss_grammar.h"
#elif defined(byle_kwsA_Air_Conditioner_K1_lib_H)
    #include "byle_kwsA_Air_Conditioner_K1_lib.h"
    #include "byle_kwsA_Air_Conditioner_K1_grammar.h"
#elif defined(FIX_KWS_LIB_NAME)
    #if (FIX_KWS_LIB_NAME == kwsB2_Air2_Conditioner_lib)
    #include "byle_kwsB2_Air2_Conditioner_lib.h"
    #endif
    #if (FIX_KWS_LIB_NAME == kwsB1_Spanish_light_rgb_lib_v3)
    #include "byle_kwsB1_Spanish_light_rgb_lib_v3.h"
    #endif
    #if (FIX_KWS_LIB_NAME == KwsA_LIGHT_EN_E3_LIB)
    #include "byle_KwsA_LIGHT_EN_E3_LIB.h"
    #endif
#elif defined(byle_kwsA_Air_Conditioner_K1_lib_h)
    #include "byle_kwsA_Air_Conditioner_K1_lib.h"
#elif defined(byle_kwsA_Air_Conditioner_K2_lib_h)
    #include "byle_kwsA_Air_Conditioner_K2_lib.h"
#elif defined(byle_kwsA_MUSIC_BOX_M2_lib_H)
    #include "byle_kws_MUSIC_BOX_M2_lib.h"
#elif defined(byle_kwsA_music_M1_lib_H)
    #include "byle_kwsA_music_M1_lib.h"
#elif defined(kwsB_lib)
    #if defined(byle_Spanish_light_rgb_lib_h)
    #include "byle_Spanish_light_rgb_lib.h"
    #elif defined(byle_kws_english_light_libB2)
    #include "byle_kws_english_light_libB2.h"
    #elif defined(byle_kws_english_light_libB2_lite)
    #include "byle_kws_english_light_libB2_lite.h"
    #elif defined(KWS_FAN_LIGHT_C1_LIB)
    #include "byle_kws_ch_light_C1_lib.h"
    #elif defined(byle_Air_Conditioner_K1_lib)
    #include "byle_kws_Air_Conditioner_K1_lib.h"
    #else
    #include "byle_kws_other_light_lib.h"
    #endif
#else // if defined(Byle_Kws_Lib_Type)
	#define KWS_KEYWORD_RES SDFILE_RES_ROOT_PATH"keyword.dat"
    #include "byle_kws_nor_sdk.h"
#endif


#ifndef KWS_DECODER_BUF_SIZE
    #if MIC_ANS_TYPE
        #if (BYLE_KWS_TONE_MP3_EN && Fix_Lib_size == SIZE_L)
            #if NLU_CONTENT_MAP_SIZE > 20
                #define KWS_DECODER_BUF_SIZE (15 * 1024 + 512)
            #else
                #define KWS_DECODER_BUF_SIZE (12 * 1024)
            #endif
        #elif Fix_Lib_size == SIZE_XL
            #if NLU_CONTENT_MAP_SIZE > 30
                #undef MIC_ANS_TYPE
                #define MIC_ANS_TYPE 0
                #undef SLAVE_REV_BUF_LEN
                #define SLAVE_REV_BUF_LEN 1024 * 4
            #else
                #define KWS_DECODER_BUF_SIZE (10 * 1024)
            #endif
        #else
            #define KWS_DECODER_BUF_SIZE (16 * 1024 + 512)
        #endif
    #endif

    #ifndef KWS_DECODER_BUF_SIZE
        #define KWS_DECODER_BUF_SIZE (20 * 1024)
    #endif
#endif

#endif
