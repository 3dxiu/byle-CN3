

#ifndef _DEMODEC_FRAME_PLAY_H
#define _DEMODEC_FRAME_PLAY_H
void demo_frame_rx_sbc(void *sbc_data, int len);
void local_sba_dec_start(void);
int demo_frame_dec_open(void);
void sbc_dec_delay_set(void);
void demo_frame_test_close(void );

#endif
