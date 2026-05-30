#ifndef _BYLE_AI_VOICE_H
#define _BYLE_AI_VOICE_H

#define  MIC_FRAME_BUF_NUMBER   255

#define    SEND_ENC_FRAME_LEN_NUMBER 2
#define    AI_CBUF_LEN           1024*2
#define    BLE_FRAME_LEN      182+6
  //ATT????????,	  note: 20 <=need >= MTU
//#define ATT_LOCAL_MTU_SIZE    (182+6)          


  struct ai_fmt {
         u8 ai_type;
	  u8 quality;
	  u8 complexity;
	  u8 channel;
	  u32 bit_rate;
	  u32 sample_rate;
	  u32 coding_type;
	  u16 mic_irq_point_unit;
  };


  struct byle_ai_voice {
	  struct  ai_fmt  codefmt;
	   u8 start;
  
  };


extern  struct byle_ai_voice    *gbyle_ai_voice;
int byle_ai_voice_msg(int msg);
void  ai_audio_rx_data(u8 *data ,u16 len);
void ai_audio_tx(u8 *data ,u16 len);
int  get_ai_rx_audio(u8 *data ,u16 len);
int	get_ai_rx_audio_len(void);
void ai_rx_audio_enable(u8 en);
void ai_rx_audio_disable(void);
bool is_ai_rx_audio_en(void);
void set_ai_rx_audio_codefmt(struct ai_fmt *codefmt);


void ai_tx_audio_enable(u8 en);
void ai_tx_audio_disable(void);
bool is_ai_tx_audio_en(void);
void set_ai_tx_audio_codefmt(struct ai_fmt *codefmt);

void ai_tx2_audio_enable(u8 en);
void ai_tx2_audio_disable(void);
bool is_ai_tx2_audio_en(void);
void set_ai_tx2_audio_codefmt(struct ai_fmt *codefmt);


int byle_ai_voice_open(struct ai_fmt *codefmt);
u16 ai_voice_Process(u16  Cmd,u8* CmdData,u8 datalen);
void byle_ai_voice_close(void);
void ai_tx_audio_int(struct ai_fmt *codefmt);
void ai_rx_audio_int(struct ai_fmt *codefmt);
void ai_rx_audio_unint(void);
void ai_tx_audio_unint(void);
void ai_tx2_audio_int(struct ai_fmt *codefmt);
void ai_tx2_audio_unint(void);

void ai_audio_tx2(u8 *data ,u16 len);
int byle_ai_player_open(void);

int get_byle_ai_packet_type(void);
int byle_ai_suspend_resume(int flag);

#endif
