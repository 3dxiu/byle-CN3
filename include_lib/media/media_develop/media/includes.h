/*****************************************************************
>file name : include_lib/media/includes.h
>author : lichao
>create time : Mon 26 Nov 2018 07:47:14 PM CST
*****************************************************************/
#ifndef __MEDIA_INCLUDES_H__
#define __MEDIA_INCLUDES_H__

#ifdef CONFIG_AUDIO_ONCHIP

#include "media/audio_decoder.h"
#include "media/audio_encoder.h"
#include "media/mixer.h"
#include "media/automute.h"
#include "effectrs_sync.h"
#include "audio_resample.h"

#include "asm/cpu_includes.h"

#include "asm/audio_spdif.h"

#endif/*CONFIG_AUDIO_ONCHIP*/
#endif
