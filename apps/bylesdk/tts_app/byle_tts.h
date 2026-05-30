/*--------------------------------------------------------------+
 |																|
 |	ivTTS.h - AiSound 4 Kernel API	            				|
 |																|
 |		Copyright (c) 1999-2008, ANHUI USTC iFLYTEK CO.,LTD.	|
 |		All rights reserved.									|
 |																|
 +--------------------------------------------------------------*/

#ifndef _BYLE_TTS__H
#define _BYLE_TTS__H
#include "os/os_type.h"

#ifndef DEFAULT_TTS_ROLE
#define DEFAULT_TTS_ROLE TTS_ROLE_XIAOYAN // 播报角色
#endif
#ifndef DEFAULT_TTS_AUTO
#define DEFAULT_TTS_AUTO TTS_LANGUAGE_AUTO // 语种
#endif
#ifndef DEFAULT_TTS_SPEED
#define DEFAULT_TTS_SPEED TTS_SPEED_NORMAL// 语速
#endif

#ifndef DEFAULT_TTS_CODEPAGE
#define DEFAULT_TTS_CODEPAGE TTS_CODEPAGE_UTF8// 语速
#endif

#define TTS_STRING_SIZE 1024
int byle_tts_play(char *text);
int tts_app(void);
void bye_tts_int(void);
bool tts_get_status(void);
void tts_stop(void);
void byle_tts_resume(void);
void byle_tts_sleep(int ms);
void byle_tts_sleep_check(void);
u16 bylettsCmdProcess(u16  Cmd,u8* CmdData,u8 datalen);

int ttsA_language(u8 language);
int ttsA_voice_speed(int voice_speed);
int ttsA_text_code(u32 tts_code);
int ttsA_role(u32 role);
int ttsA_pcm_out(u8 * pcData,	int nSize );
void *ttsA_app_int(char *pHeap,int heap_size);
void  ttsA_close(void);
int ttsA_play(char *text);
typedef enum {
  TTS_WORK_INIT = 0,
  TTS_WORK_IDLE,
  TTS_WORK_RUNNING,
  TTS_WORK_PAUSE,
} tts_work_state;

typedef struct
{
  u8  role;
  u32 codepage;
  u8 language;
  int voice_speed;

}tts_global_info_t;


extern tts_global_info_t tts_user_info;

typedef struct {
  void *					hTTS;
  unsigned char 		        *pHeap;
  tts_work_state			state;
  OS_SEM tts_sem;
  OS_SEM wati_sem;
  u16 sleep_ms;
  char   ttr_str[TTS_STRING_SIZE];
} byle_tts_ctl;
/* constants for values of parameter ivTTS_PARAM_SPEAKER */
#define TTS_ROLE_TIANCHANG			1			/* Tianchang (female, Chinese) */
#define TTS_ROLE_WENJING				2			/* Wenjing (female, Chinese) */
#define TTS_ROLE_XIAOYAN				3			/* Xiaoyan (female, Chinese) */
#define TTS_ROLE_YANPING				3			/* Xiaoyan (female, Chinese) */
#define TTS_ROLE_XIAOFENG				4			/* Xiaofeng (male, Chinese) */
#define TTS_ROLE_YUFENG				4			/* Xiaofeng (male, Chinese) */
#define TTS_ROLE_SHERRI				5			/* Sherri (female, US English) */
#define TTS_ROLE_XIAOJIN				6			/* Xiaojin (female, Chinese) */
#define TTS_ROLE_NANNAN				7			/* Nannan (child, Chinese) */
#define TTS_ROLE_JINGER				8			/* Jinger (female, Chinese) */
#define TTS_ROLE_JIAJIA				9			/* Jiajia (girl, Chinese) */
#define TTS_ROLE_YUER					10			/* Yuer (female, Chinese) */
#define TTS_ROLE_XIAOQIAN				11			/* Xiaoqian (female, Chinese Northeast) */
#define TTS_ROLE_LAOMA				12			/* Laoma (male, Chinese) */
#define TTS_ROLE_BUSH					13			/* Bush (male, US English) */
#define TTS_ROLE_XIAORONG				14			/* Xiaorong (female, Chinese Szechwan) */
#define TTS_ROLE_XIAOMEI				15			/* Xiaomei (female, Cantonese) */
#define TTS_ROLE_ANNI					16			/* Anni (female, Chinese) */
#define TTS_ROLE_JOHN					17			/* John (male, US English) */
#define TTS_ROLE_ANITA				18			/* Anita (female, British English) */
#define TTS_ROLE_TERRY				19			/* Terry (female, US English) */
#define TTS_ROLE_CATHERINE			20			/* Catherine (female, US English) */
#define TTS_ROLE_TERRYW				21			/* Terry (female, US English Word) */
#define TTS_ROLE_XIAOLIN				22			/* Xiaolin (female, Chinese) */
#define TTS_ROLE_XIAOMENG				23			/* Xiaomeng (female, Chinese) */
#define TTS_ROLE_XIAOQIANG			24			/* Xiaoqiang (male, Chinese) */
#define TTS_ROLE_XIAOKUN				25			/* XiaoKun (male, Chinese) */
#define TTS_ROLE_JIUXU				51			/* Jiu Xu (male, Chinese) */
#define TTS_ROLE_DUOXU				52			/* Duo Xu (male, Chinese) */
#define TTS_ROLE_XIAOPING				53			/* Xiaoping (female, Chinese) */
#define TTS_ROLE_DONALDDUCK			54			/* Donald Duck (male, Chinese) */
#define TTS_ROLE_BABYXU				55			/* Baby Xu (child, Chinese) */
#define TTS_ROLE_DALONG				56			/* Dalong (male, Cantonese) */
#define TTS_ROLE_TOM					57			/* Tom (male, US English) */
#define TTS_ROLE_USER					99			/* user defined */


#define TTS_LANGUAGE_AUTO             0           /* Detect language automatically */
#define TTS_LANGUAGE_CHINESE			1			/* Chinese (with English) */
#define TTS_LANGUAGE_ENGLISH			2			/* English */



#define TTS_SPEED_MIN					-32768		/* slowest voice speed */
#define TTS_SPEED_NORMAL				0			/* normal voice speed (default) */
#define TTS_SPEED_MAX					+32767		/* fastest voice speed */

/* constants for values of parameter TTS_PARAM_INPUT_CODEPAGE */
#define TTS_CODEPAGE_ASCII			437			/* ASCII */
#define TTS_CODEPAGE_GBK				936			/* GBK (default) */
#define TTS_CODEPAGE_BIG5				950			/* Big5 */
#define TTS_CODEPAGE_UTF16LE			1200		/* UTF-16 little-endian */
#define TTS_CODEPAGE_UTF16BE			1201		/* UTF-16 big-endian */
#define TTS_CODEPAGE_UTF8				65001		/* UTF-8 */


#define TTS_ERR_OK					0x0000					/* success */
#define TTS_ERR_FAILED				0xFFFF					/* failed */

#define TTS_ERR_END_OF_INPUT			0x0001					/* end of input stream */
#define TTS_ERR_EXIT					0x0002					/* exit TTS */
#define TTS_STATE_BASE				0x0100					/* state base */
#define TTS_STATE_INVALID_DATA		TTS_STATE_BASE + 2	/* invalid data */
#define TTS_STATE_TTS_STOP			TTS_STATE_BASE + 3	/* TTS stop */

extern byle_tts_ctl  gByle_tts_ctl;

#endif /* !IFLYTEK_VOICE__TTS__H */

