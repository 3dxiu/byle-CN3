
#ifndef _BYLE_AUIDO_DEC_H
#define _BYLE_AUIDO_DEC_H
int byle_audio_dec_msg(int msg,int vaule);
int byle_dec_open(u32 media_type,u16 sample_rate);
int byle_audio_dec_rx_data(u8 *data ,int len);
int byle_dec_rx_data(u8 *data ,int len);
int byle_get_dec_status(void);
bool byle_audio_dec_buf_full(void);
int byle_audio_dec_buf_len(void);

void byle_dec_close(void);

#endif
