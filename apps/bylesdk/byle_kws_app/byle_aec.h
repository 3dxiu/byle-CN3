

#ifndef _byle_aec_h_
#define _byle_aec_h_
#include "circular_buf.h"
#include "os/os_type.h"
typedef struct {
      cbuffer_t input_cbuffer;
      u8 *input_buf;
      OS_SEM aec_sem;
      u8 aec_state;
} byle_aec_ctl;

#define  EC_ES_SUPPORT_SEPERATE_MEM


#ifdef  EC_ES_SUPPORT_SEPERATE_MEM
#define AEC_ES_ENGINE_MEM_SIZE          (32 * 1024)
#define AEC_ES_ENGINE_SEPERATE_MEM_SIZE (4 * 1024)
#else
#define AEC_ES_ENGINE_MEM_SIZE          (35 * 1024)
#endif

void aec_rx_cb(s16 *data, int len);
int byle_aec_run(void);
int kwsinitAec(void);
void set_aec_state(u8 state);
 u8  get_aec_state(void);
 void delay_set_aec_run(u8 state,u16 ms);
 void	aecCmdProcess(u16  Cmd,u8* CmdData,u8 datalen);
 int byle_aec_msg(int msg,int value);
 bool  audio_rx_data_handle(u8 data);
 void aec_uart_cmd_tx(u8 *data, u16 len);
 void aec_uart_dev_tx(u8 *data, u16 len);
 void aec_uart_init(void);
 int byle_aec_msg(int msg,int value);
 
#ifdef  EC_ES_SUPPORT_SEPERATE_MEM
int kwsBinitAec(int ramSize,void *pBuffer,int ramSize1,void *pBuffer1);
#else
int kwsBinitAec(int ramSize,void *pBuffer);
#endif
u16 kwsB_aec_run(s16 *input_buf, s16 *aecOutput, u16 points);
void  aec_audio_tx(s16 *aecOutput, int AECOut_len);
extern byle_aec_ctl  gbyle_aec_ctl;
typedef enum {
   AEC_INT=0,
   AEC_RUN,
   AEC_STOP,
   AEC_KWS_STOP,
} aec_mode;

#define    AUDIO_FRAME_HEAD1       0xFA 
#define    AUDIO_FRAME_HEAD2         0xA5 

#define   KWS_SET_AEC_EN   0x90
#define   KWS_GET_AEC_EN   0x91

#define   KWS_SET_MUSIC_EN   0x92
#define   KWS_GET_MUSIC_EN   0x93





#endif 
