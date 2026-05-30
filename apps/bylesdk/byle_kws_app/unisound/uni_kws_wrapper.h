/**************************************************************************
 * Copyright (C) 2017-2017  Unisound
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
 **************************************************************************
 *
 * Description : uni_kws_wrapper.h
 * Author      : yuanshifeng@unisound.com
 * Date        : 2021.06.10
 *
 **************************************************************************/
#ifndef INC_UNI_KWS_WRAPPER_H_
#define INC_UNI_KWS_WRAPPER_H_

#ifdef __cplusplus
extern "C" {
#endif

void uni_kws_init(void);
void uni_kws_close(void);
void uni_kws_audio_proc(void);
void uni_kws_msg_proc(int msg);
void uni_kws_resume_proxy(void *p);
void uni_kws_pause(void);
void uni_kws_resume(void);


#ifdef __cplusplus
}
#endif
#endif
