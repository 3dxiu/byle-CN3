#include "app_config.h"
#include "system/includes.h"
#include "audio_dec.h"
#include "clock_cfg.h"
#include "app_task.h"
#include "tone_player.h"
#include "byle_include.h"


#if BYLE_TTS_ENABLE 

#define TTS_HEAP_SIZE		60 * 1024 

tts_global_info_t tts_user_info;
 byle_tts_ctl  gByle_tts_ctl;
u16 DoMessage()
{
	if(gByle_tts_ctl.state==TTS_WORK_RUNNING) 
	{
               byle_tts_sleep_check();
		return TTS_ERR_OK;
	}

	
	else if(gByle_tts_ctl.state==TTS_WORK_PAUSE) 
		{
		os_sem_pend(&gByle_tts_ctl.wati_sem, 0);
		}
	else
	{

		printf(" TTS_ERR_EXIT");
		
		return TTS_ERR_EXIT;
	}
	return TTS_ERR_OK;
}

/* output callback */
u16 ttsOutput(u16 nCode,void const  *pcData,long	 nSize )
{


#ifdef AUDIO_TO_USB_MIC
   if(app_get_curr_task()==APP_PC_TASK) // PC USB 监听麦克风
   	{
   	int write_len=nSize;
   	int l_len=nSize;
	while(l_len>0)
		{
   	              if(l_len>512)
   	              	{
   	              	write_len=512;
   	              	}
		  else
		  	{
		  	write_len=l_len;
		  	}

		     audio_to_usb_mic(pcData+nSize-l_len,write_len);
		l_len-=write_len;
				  
		}
		 	
		
		   
	//	printf("tts pcm=%d",nSize);
   	}
#else
       #ifdef BYLE_AUDIO_DEC
       	byle_dec_rx_data(pcData,nSize);
        #endif
		
#endif
	//printf("tts pcm=%d",nSize);
	return TTS_ERR_OK;
}



void tts_save_info(void)
{
	printf("tts_save_info.role=%d\n",tts_user_info.role);

	syscfg_write(VM_TTS_INFO, &tts_user_info,sizeof(tts_global_info_t));
}

void tts_read_info(void)
{
    int ret = 0;

   printf("tts_read_info.role=%d\n",tts_user_info.role);
   ret=syscfg_read(VM_TTS_INFO, &tts_user_info,sizeof(tts_global_info_t));
  if (ret !=sizeof(user_global_info_t))
    {
        puts("tts_read_info is null\n");
        memset(&tts_user_info,0x00,sizeof(tts_global_info_t));
        tts_user_info.role=DEFAULT_TTS_ROLE;
	 tts_user_info.language=DEFAULT_TTS_AUTO;
	 tts_user_info.voice_speed=DEFAULT_TTS_SPEED;
	    tts_user_info.codepage=DEFAULT_TTS_CODEPAGE;
    }
}


void byle_tts_sleep_check(void)
{


  if(byle_audio_dec_buf_full())
 	{
 	gByle_tts_ctl.sleep_ms=10;
         os_sem_pend(&gByle_tts_ctl.wati_sem, gByle_tts_ctl.sleep_ms);
 	}


}



void byle_tts_sleep(int ms)
{

   if(gByle_tts_ctl.state==TTS_WORK_RUNNING&&gByle_tts_ctl.sleep_ms==0) 
	 {
          gByle_tts_ctl.sleep_ms=ms;
	//  printf("to sleep");
	 }

}

void byle_tts_resume(void)
{
    if(gByle_tts_ctl.sleep_ms||gByle_tts_ctl.state==TTS_WORK_PAUSE) 
    {
    gByle_tts_ctl.sleep_ms=0;
    os_sem_post(&gByle_tts_ctl.wati_sem);
    //printf("to tts_resume");
    }

}


static void byle_tts_task(void )
{

  os_sem_create(&gByle_tts_ctl.tts_sem, 0);
  os_sem_create(&gByle_tts_ctl.wati_sem, 0);
    printf("byle_tts_task start   =%d\n",gByle_tts_ctl.state);
       while(1)
       {
       
	   os_sem_pend(&gByle_tts_ctl.tts_sem, 10);
	   
            if(gByle_tts_ctl.state==TTS_WORK_RUNNING) 
            	{
            	
                #if(BYLE_TTS_APP==TTS_A)
		printf("ttsA_play start..");
		int Return=ttsA_play(gByle_tts_ctl.ttr_str);
		printf("ttsA_play end  return 0x%x\n", Return);
		gByle_tts_ctl.state=TTS_WORK_IDLE;
		#endif
		
            	}
       }


}

#ifndef DEFAULT_TTS_POWER_ON_TEXT
#define DEFAULT_TTS_POWER_ON_TEXT "深圳百里科技有限公司，位于广东省深圳市宝安区，是一家高新技术科技公司"
#endif
void tts_test(void)
{
//byle_tts_play("1 2 3 4 5 6 7 8 9");
	byle_tts_play(DEFAULT_TTS_POWER_ON_TEXT);
	//byle_tts_play("abcdefghigk");

}

void byle_tts_app(void)
{
gByle_tts_ctl.state=TTS_WORK_INIT;
gByle_tts_ctl.hTTS=NULL;
gByle_tts_ctl.sleep_ms=0;
gByle_tts_ctl.pHeap= malloc(TTS_HEAP_SIZE);
printf("tts_app start  ,ram free:%u\n",xPortGetFreeHeapSize());
int err=task_create(byle_tts_task, NULL, "byle_tts");
if (err != OS_NO_ERR) {
printf("%s creat fail %x\n", __FUNCTION__,	err);
}

clock_add_set(ASR_CLK);

#ifdef BYLE_AUDIO_DEC
byle_dec_open(AUDIO_CODING_PCM,16000);
#endif

#if(BYLE_TTS_APP==TTS_A)
gByle_tts_ctl.hTTS=ttsA_app_int(gByle_tts_ctl.pHeap,TTS_HEAP_SIZE);
ttsA_role(tts_user_info.role);
ttsA_text_code(tts_user_info.codepage);
ttsA_language( tts_user_info.language);
ttsA_voice_speed(tts_user_info.voice_speed);

#endif
printf("tts_app start end  ,ram free:%u\n",xPortGetFreeHeapSize());

gByle_tts_ctl.state=TTS_WORK_IDLE;

//byle_tts_play("??????");
#ifdef AUDIO_TO_USB_MIC
sys_hi_timeout_add(NULL, tts_test,5000);
#else
tts_test();
#endif

//byle_tts_play("深圳唯创知音电子有限公司，位于广东省深圳市宝安区，1999年成立于广州");
}


void byle_tts_app_exit(void)
{

gByle_tts_ctl.state=TTS_WORK_INIT;
#if(BYLE_TTS_APP==TTS_A)
ttsA_close();
#endif
byle_dec_close();
if (gByle_tts_ctl.pHeap)
{
free(gByle_tts_ctl.pHeap);
}

clock_remove(ASR_CLK);

}



u16 wait_tts_stop_timer=0;
tts_work_state to_state;

static int wait_tts_stop(void *p)
{
      if(gByle_tts_ctl.state==TTS_WORK_RUNNING)
      {
      	wait_tts_stop_timer = sys_timeout_add(NULL, wait_tts_stop, 50);
      }
      else
        {
                if (wait_tts_stop_timer) {
        	 sys_timeout_del(wait_tts_stop_timer);
        	 wait_tts_stop_timer = 0;
              }
	   if(to_state==TTS_WORK_RUNNING)	
	   	{
	         os_sem_post(&gByle_tts_ctl.tts_sem);
	         gByle_tts_ctl.state=TTS_WORK_RUNNING;
	   	}
	 else  if(to_state==TTS_WORK_INIT)	
	   	{	   
	          byle_tts_app_exit();
	   	}

	   
        }
}

void tts_pause(void)
{
if(gByle_tts_ctl.state==TTS_WORK_RUNNING)
{
byle_tts_resume();
gByle_tts_ctl.state=TTS_WORK_PAUSE;

}

}

void tts_pp(void)
{
 if(gByle_tts_ctl.state==TTS_WORK_PAUSE)
 {
     os_sem_post(&gByle_tts_ctl.wati_sem);
     gByle_tts_ctl.state=TTS_WORK_RUNNING;
 }

}

void tts_stop(void)
{
if(gByle_tts_ctl.state==TTS_WORK_RUNNING||gByle_tts_ctl.state==TTS_WORK_PAUSE)
{
gByle_tts_ctl.state=TTS_WORK_INIT;
wait_tts_stop_timer = sys_timeout_add(NULL, wait_tts_stop, 50);
byle_tts_resume();
  to_state=TTS_WORK_INIT;
  return ;
}

byle_tts_app_exit();

}

char *my_strstr(char *str, char *strSearch)
{
	char *strTemp;
	char *strSearchTemp;

	while(*str!='\0')
	{
		strTemp=str;
		strSearchTemp=strSearch;

		while((*strTemp==*strSearchTemp)&&(*strTemp!='\0')&&(*strSearchTemp!='\0'))
		{
			strTemp++;
			strSearchTemp++;
		}

		if(*strSearchTemp=='\0') return str;

		unsigned char code0 = *(str+0);
		unsigned char code1 = *(str+1);
		/* 判断是否为中文，是则地址加2，否则加1
		   GB18030的单字节编码范围是0x00-0x7F，完全等同与ASCII；
		   双字节编码的范围和GBK相同，高字节是0x81-0xFE，低字节的编码范围是0x40-0x7E和0x80-FE；
		   四字节编码中第一、三字节的编码范围是0x81-0xFE，二、四字节是0x30-0x39。
		*/
		if( code0>=0x81 && code0<=0xFE && (
		   (code1>=0x80 && code1<=0xFE)||(code1>=0x40 && code1<=0x7E)||(code1>=0x30 && code1<=0x39)
	 	)) str += 2;
		else str++;
	}

	return NULL;
}

/************************************
// Qualifier: 字符串替换函数,能替换所有的要替换的字符串,被替换的字符串和替换的字符串不一定一样长
// Parameter: char * pSrcIn, 输入字符串
// Parameter: char * pSrcRpl,被替换的字符串
// Parameter: char * pDstRpl,替换后的字符串
// Parameter: char * pDstOut,输出字符串,要保证足够的空间可以存储替换后的字符串
************************************/

void my_strrpl(char* pSrcIn, char* pSrcRpl, char* pDstRpl, char* pDstOut)
{
	char* pi = pSrcIn;
	char* po = pDstOut;

	int nSrcRplLen = strlen(pSrcRpl);
	int nDstRplLen = strlen(pDstRpl);

	char *p = NULL;
	int nLen = 0;

	do
	{
		/* 找到下一个替换点 */
		p = my_strstr(pi, pSrcRpl);

		if(p != NULL)
		{
			/* 拷贝上一个替换点和下一个替换点中间的字符串 */
			nLen = p - pi;
			memcpy(po, pi, nLen);

			/* 拷贝需要替换的字符串 */
			memcpy(po + nLen, pDstRpl, nDstRplLen);
		}
		else
		{
			strcpy(po, pi);

			/* 如果没有需要拷贝的字符串,说明循环应该结束 */
			break;
		}

		pi = p + nSrcRplLen;
		po = po + nLen + nDstRplLen;

	} while (p != NULL);
}

#define oldstr1 "km/h"
#define newstr1 "公里每小时"


int byle_tts_play(char *text)
{
int tts_len=0;
char *text2=gByle_tts_ctl.ttr_str;
printf("byle_tts_play=%s \n",text);


tts_len=strlen(text);
if(tts_len>TTS_STRING_SIZE)
{
	tts_len=TTS_STRING_SIZE;

	printf(" max str=%d \n",TTS_STRING_SIZE);
}


my_strrpl(text, oldstr1, newstr1,gByle_tts_ctl.ttr_str);

//memset(gByle_tts_ctl.ttr_str, 0, TTS_STRING_SIZE);
//memcpy(gByle_tts_ctl.ttr_str, text, tts_len);

if(gByle_tts_ctl.state==TTS_WORK_RUNNING||gByle_tts_ctl.state==TTS_WORK_PAUSE)
{
printf("TTS_WORK_RUNNING  to stop  \n");
gByle_tts_ctl.state=TTS_WORK_IDLE;
wait_tts_stop_timer = sys_timeout_add(NULL, wait_tts_stop, 50);
to_state=TTS_WORK_RUNNING;
byle_tts_resume();

return 1;
}



if(gByle_tts_ctl.state==TTS_WORK_IDLE)
{
printf("byle_tts_play%s\n",gByle_tts_ctl.ttr_str);
os_sem_post(&gByle_tts_ctl.tts_sem);
gByle_tts_ctl.state=TTS_WORK_RUNNING;
return 0;
}




}

bool tts_get_status(void)
{
   if(gByle_tts_ctl.state==TTS_WORK_RUNNING)
   {
   return 1;
   }

   
   return 0;
}


void bye_tts_int(void)
{
    int err = 0;
tts_read_info();
#ifdef BYLE_AUDIO_DEC
 byle_dec_open(AUDIO_CODING_PCM,16000);
#endif

  byle_tts_app();

}

 u16 bylettsCmdProcess(u16  Cmd,u8* CmdData,u8 datalen)
  {

       switch(Cmd)
       	{
         case  SLAVE_BYLE_TTS_CMD:
	  byle_tts_play(CmdData);
	  break;

	case  SLAVE_BYLE_SET_TTS_ROLE_CMD:

		 ttsA_role(CmdData[0]);
		 tts_user_info.role=CmdData[0];
		 
		 printf("SLAVE_BYLE_SET_TTS_ROLE_CMD=%d \n", tts_user_info.role);
		 tts_save_info();
		 break;

    	      case  SLAVE_BYLE_SET_TTS_CODE_CMD:
				  tts_user_info.codepage=(CmdData[0] << 24)|(CmdData[1] << 16)|(CmdData[2] << 8) | CmdData[3];

    	      ttsA_text_code(tts_user_info.codepage);
			  
			  tts_user_info.codepage=CmdData[0];
			  printf("SLAVE_BYLE_SET_TTS_CODE_CMD=%d \n", tts_user_info.codepage);
			  
			  tts_save_info();
    	     break;
    	      case	SLAVE_BYLE_SET_TTS_LANGUAGE_CMD:

    	      ttsA_language(CmdData[0]);
			  
			  tts_user_info.language=CmdData[0];
			  
			  printf("SLAVE_BYLE_SET_TTS_LANGUAGE_CMD=%d \n", tts_user_info.language);
			  tts_save_info();
    	       break;
    	      case  SLAVE_BYLE_SET_TTS_SPEED_CMD:
		tts_user_info.voice_speed=(CmdData[0] << 24)|(CmdData[1] << 16)|(CmdData[2] << 8) | CmdData[3];
		printf("SLAVE_BYLE_SET_TTS_SPEED_CMD=%d \n", tts_user_info.voice_speed);

    		ttsA_voice_speed(tts_user_info.voice_speed);
		
		tts_save_info();
    		break;

		case	SLAVE_BYLE_GET_TTS_SETING:

			ResponseCommand(SLAVE_BYLE_GET_TTS_SETING, &tts_user_info,sizeof(tts_global_info_t));

			break;
       	}

return	0;
}
#endif
