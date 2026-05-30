#ifndef KWS_DEMO_H_
#define KWS_DEMO_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "uni_iot.h"

enum {
  KWS_EVT_START = 0,
  KWS_EVT_STOP,
  KWS_EVT_RESTART,
};

int alg_unisound_init(void);
int alg_unisound_deinit();
int alg_unisound_asr_proc(void *mic);
void alg_unisound_force_start(void);
void alg_unisound_force_stop(void);
void enable_asr_timeout(void);
void disable_asr_timeout(void);

#ifdef __cplusplus
}
#endif

#endif
