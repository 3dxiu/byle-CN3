
#include "app_config.h"
#include "system/includes.h"
#include "app_task.h"
#include "system/event.h"
#include "avctp_user.h"
#include "cpu.h"
#include "byle_aec.h"
#include "clock_cfg.h"
#include "byleauidocoder.h"
#include "tone_player.h"
#include "byle_include.h"


#ifdef BYLE_CMD_KWS

 byle_cmd_kws_ctl  gByle_cmd_kws_ctl;


#if TCFG_APP_BT_EN
u16 resume_a2dp_unmute_id=0;
extern u16 switch_task_auto_muteid;

void resume_a2dp_unmute(void)
{
    if(gVar.is_audio_on==1&&switch_task_auto_muteid==0)
     user_unmute(1);	
	resume_a2dp_unmute_id=0;

}


static void ai_mic_stop()
{
   gByle_cmd_kws_ctl.a2dp_stop=0;
    a2dp_tws_dec_resume();
        printf("a2dp_tws_dec_resume ok =%d \n",gVar.is_audio_on);
   switch_task_mute_set(800);
	
}


static int kws_a2dp_suspend(void)
{
  int err = -1;
  if(gByle_cmd_kws_ctl.a2dp_stop==0)
  	{
   user_send_cmd_prepare(USER_CTRL_ALL_SNIFF_EXIT, 0, NULL);
    err=a2dp_tws_dec_suspend(NULL);
   if (err == 0) {
	 printf("a2dp_tws_dec_suspend ok \n");
	 gByle_cmd_kws_ctl.a2dp_stop=1;
	   }
  	}

}


static int kws_resume_a2dp(void)
{
    int err = 0;
    int msg[8];

	printf("kws_resume_a2dp=%d \n",gByle_cmd_kws_ctl.a2dp_stop);
	if(gByle_cmd_kws_ctl.a2dp_stop==1)
		{
		
                  msg[0] = (int)ai_mic_stop;
                  msg[1] = 1;
                  msg[2] = 0;
              
                  while (1) {
                      err = os_taskq_post_type("app_core", Q_CALLBACK, 3, msg);
                      if (err != OS_Q_FULL) {
                          break;
                      }
                      os_time_dly(2);
                  }
		}
	else
		{
		resume_a2dp_unmute();

		}
    return err;
}

#endif
void music_off(void)
{
if(gByle_cmd_kws_ctl.music_pp_flag!=0x55)
{
#if TCFG_APP_BT_EN

 if (music_is_play()&&app_get_curr_task() == APP_BT_TASK)
       {
          gByle_cmd_kws_ctl.music_pp_flag=0x55;
  	 printf( "music_off=%x",gByle_cmd_kws_ctl.music_pp_flag);
	 kws_a2dp_suspend();

       }
 #endif

else  if (music_is_play() == true)
		  {
			  
			  gByle_cmd_kws_ctl.music_pp_flag=0x55;
			 user_send_key_vaule_msg(KEY_MUSIC_PP, 0);
		 }
	

}

}


bool  music_resume(u8 play)
{
	printf( "music_resume=%x",get_bt_connect_status());

#if TCFG_APP_BT_EN

if(APP_BT_TASK==app_get_curr_task())
  {
  
     kws_resume_a2dp();
  }
else
#endif
  if(gByle_cmd_kws_ctl.music_pp_flag==0x55)
{

    if (music_is_pause() == true)
    {
    
    user_send_key_vaule_msg(KEY_MUSIC_PP, 0);
    }
 

  return 1;
}
gByle_cmd_kws_ctl.music_pp_flag=0;

return 0;

}




void byle_cmd_kws_send_event(int event_id,int command_index)
{

	int error =0;
	printf("byle_kws_send_event event_id %d =command_index:%d  ",event_id,command_index);
      //error= os_taskq_post_event("byle_tone", 2, event_id, command_index);
	 user_send_key_vaule_msg(event_id, command_index);

}

void kws_play_tone( u8 index )
   {

    printf( "kws_play_tone=%d",index);
//os_taskq_post_event("byle_tone", 2, MSG_BYLE_PLAY_EVENT, index);
 user_send_key_vaule_msg(MSG_BYLE_PLAY_EVENT, index);



   }
static void process_volume_change(const char *cmd) {
  if (0 == strcmp(cmd, "volumeUp")||0 == strcmp(cmd, "volumeUp1")) {
    user_player_set_volume_up();
  } else if (0 == strcmp(cmd, "volumeDown")||0 == strcmp(cmd, "volumeDown1")) {
    user_player_set_volume_down();
  } else if (0 == strcmp(cmd, "volumeMin")) {
    user_player_set_volume_min();
  } else if (0 == strcmp(cmd, "volumeMax")) {
    user_player_set_volume_max();
  } else if (0 == strcmp(cmd, "volumeMid")) {
    user_player_set_volume_mid();
  }
}


static  void  cmd_tone_play_end(void )
{

	printf( "aec_tone_play_end.=%d.",gByle_cmd_kws_ctl.kws_cmd_index);

	  
    if(gByle_cmd_kws_ctl.kws_cmd_index)
	  	{
          const char **nlu = g_nlu_content_str_byle[gByle_cmd_kws_ctl.kws_cmd_index-1];
          const char *cmd = nlu[0];
          
          
          if (0 == strcmp(cmd, "music_next"))
          {
          

          music_resume(0);
          user_send_key_vaule_msg(KEY_MUSIC_NEXT, 0);
	 switch_task_mute_set(1200);
          printf( "KEY_MUSIC_NEXT=%d",music_is_play());
          gByle_cmd_kws_ctl.need_resume = 1;
          }
          else if (0 == strcmp(cmd, "music_pre"))
          {
          
          printf( "KEY_MUSIC_PREV=%d",music_is_play());
		  
          music_resume(0);
          user_send_key_vaule_msg(KEY_MUSIC_PREV, 0);
	  switch_task_mute_set(1200);
          gByle_cmd_kws_ctl.need_resume = 1;
          
          }
          
          else if (0 == strcmp(cmd, "music_play"))
          {
          
          music_resume(0);
          printf( "KEY_MUSIC_Play=%d",music_is_play());
          if (!music_is_play())
          {
          user_send_key_vaule_msg(KEY_MUSIC_PP, 0);
          }
          gByle_cmd_kws_ctl.need_resume = 1;

          }
          else if (0 == strcmp(cmd, "music_pause"))
          {
          
             music_resume(0);
               if (music_is_play())
              {
                printf( "KEY_MUSIC_PAUSE");
                user_send_key_vaule_msg(KEY_MUSIC_PP, 0);
                }
              //  delay_set_aec_run(AEC_STOP,200);
                gByle_cmd_kws_ctl.need_resume=0;
          }
          
          
		  printf("aec_tone_play_end cmd=%s gByle_cmd_kws_ctl.need_resume=%d\n",cmd,gByle_cmd_kws_ctl.need_resume);
          
          if(gByle_cmd_kws_ctl.need_resume==1)
          {
          printf( "music_resume ing......");
          music_resume(0);
        #ifdef KWS_AEC_EN		  
        //  if (music_is_play())
          delay_set_aec_run(AEC_RUN,100);
      //    else
          //delay_set_aec_run(AEC_STOP,200);
          #endif
          
          }
          
          else    if(gByle_cmd_kws_ctl.need_resume==0)
          {
          printf( "kws asr ing......");
 
          #ifdef KWS_AEC_EN
  	 #ifdef IR_EMITTER_PORT
  	      if(is_ir_busy())
  		delay_set_aec_run(AEC_STOP,100);
  		  else	
  	  #endif
          delay_set_aec_run(AEC_RUN,100);
         // delay_set_aec_run(AEC_STOP,200);
         #endif

		  
          }
     }
	gByle_cmd_kws_ctl.kws_cmd_index=0;
	gByle_cmd_kws_ctl.need_resume = 0;

}



     
 void cancel_music_resume(void)
 {
 
        printf( "cancel_music_resume......");
        gByle_cmd_kws_ctl.need_resume = 2;
        delay_set_aec_run(AEC_STOP,100);
 }


void restar_music_resume(void)
{
      gByle_cmd_kws_ctl.need_resume = 0;
      music_resume(1);
      delay_set_aec_run(AEC_RUN,500);
}
#define   SET_ASR_TIMEOUT_CMD  0Xa0

void  cmd_kws_timer_out_set(u8 timer_s)
 {
	u8 cmd_data[2];
    cmd_data[0]=timer_s;
    uart_send_cmd(SET_ASR_TIMEOUT_CMD,cmd_data);


}


 u8 kws_tone_state=0;
 int set_tone_play_state(u8 state )
 {
 
 printf("kws_tone_state=%x state=%d\n",kws_tone_state,state);


 if(state==1)
 	{
         #ifdef MUTE_PORT
         PA_UNMUTE();
         #endif
	  cmd_kws_start_tone_callback();
 	}
else
{

  switch_task_mute_set(500);

  cmd_tone_play_end();

}

 kws_tone_state=state;

 
 }
 
u8 get_tone_play_state(void)
{
return kws_tone_state;

}

void cmd_kws_tone_end_callback(void)
{
	printf( "gByle_cmd_kws_ctl.kws_cmd_index.=%d.",gByle_cmd_kws_ctl.kws_cmd_index);

 if(gByle_cmd_kws_ctl.kws_cmd_index==0)
 	{
 	
 	 //  if(music_is_play())
           #ifdef KWS_AEC_EN
		   
             #ifdef IR_EMITTER_PORT
	      if(is_ir_busy())
		delay_set_aec_run(AEC_STOP,1000);
		  else	
	  #endif
           delay_set_aec_run(AEC_RUN,1000);
           #endif
	 //  else
	 //   delay_set_aec_run(AEC_STOP,200);
	   
	   printf( "other tone last_aec state");
 	}
        else
        {
        cmd_tone_play_end();
        }
		



}
void cmd_kws_start_tone_callback(void)
{
    #ifdef KWS_AEC_EN
    	set_aec_state(AEC_KWS_STOP);
    	cbuf_clear(&gbyle_aec_ctl.input_cbuffer);
    #endif

}



static void byle_assign_nlu_type(int cmd_index) {
  const char *cmd = NULL;
  const char *pcm = NULL;
  uint8_t need_reply = 1;
  int is_play = 0;
  int ret;
  u32 to_cnt = 0;
  const char **nlu = g_nlu_content_str_byle[cmd_index];
  cmd = nlu[0];
  pcm = nlu[1];

  if (0 == strcmp(cmd, "cmd_no"))
  	{
	printf( "cmd_no");
         return;
  	}

   printf("cmd=%s, pcm=%s\n",cmd,pcm);

   gByle_cmd_kws_ctl.kws_cmd_index=cmd_index+1;
   gByle_cmd_kws_ctl.need_resume = 0;


   if (0 == strcmp(cmd, "wakeup_uni"))
	 {
	 printf( "kws wakeup_uni  ing......");
	 
            #if KWS_TONE_EN
           #ifdef KWS_AEC_EN
   	   set_aec_state(AEC_KWS_STOP);
   	  #endif
         #endif
	
	 music_off();

	 }

   
     if (0 == strcmp(cmd, "volumeUp")
      || 0 == strcmp(cmd, "volumeUp1")
      || 0 == strcmp(cmd, "volumeDown1")
      || 0 == strcmp(cmd, "volumeDown")
      || 0 == strcmp(cmd, "volumeMin")
      || 0 == strcmp(cmd, "volumeMax")
      || 0 == strcmp(cmd, "volumeMid")) {
        process_volume_change(cmd);

	if(0 == strcmp(cmd, "volumeUp")|| 0 == strcmp(cmd, "volumeUp1"))
		{
                	if(app_audio_get_volume(app_audio_get_state())==app_audio_get_max_volume())
                	  {
                	  pcm=&LOCAL_TONE_MAX_VOLUME;
                	  printf("LOCAL_TONE_MAX_VOLUME=%s\n",cmd);
                	  }
		}

	if(0 == strcmp(cmd, "volumeDown1")||0 == strcmp(cmd, "volumeDown"))
		{
                	if(app_audio_get_volume(app_audio_get_state())<=USER_MIN_VOL)
                	  {
                	  pcm=&LOCAL_TONE_MIN_VOLUME;
                	  printf("LOCAL_TONE_MIN_VOLUME=%s\n",cmd);
                	  }
		}

	
	gByle_cmd_kws_ctl.need_resume = 1;
  }

#if KWS_TONE_EN
    if(user_player_by_name(pcm)==-1)
    	{
        cmd_tone_play_end();

    	}
	
/*
       while (tone_get_dec_status()) {
       os_time_dly(1);
       to_cnt += 10;
       if (to_cnt >= 30000) {
       break;
         }
     }
  aec_tone_play_end();
  */
  
#endif

}


int user_handle_action( int index)
{

	printf("user_handle_action=%d\n",index);

#if  BYLE_IR_EMITTER_ENABLE
              index= ir_emitter_handle_action(index);
	    #endif



	if(index>=NLU_CONTENT_SIZE)
		{

           

		
                     #ifdef SEND_USER_CMD_EXIT
	           if(SEND_USER_CMD_EXIT==index)
	           	{
			 music_resume(1);
			  #ifdef KWS_AEC_EN
                          delay_set_aec_run(AEC_RUN,1000);
                         #endif
			  printf("SEND_USER_CMD_EXIT=%d %d\n",index,SEND_USER_CMD_EXIT);
			  byle_cmd_kws_send_event(MSG_BYLE_ASR_TIMEOUT_EVENT,0);
		

	           	}
                       #endif
		}
	else
		{
	
		 if(index>=0)
		  byle_cmd_kws_send_event(MSG_BYLE_KWS_POST_EVENT,index);
		}



}
int byle_cmd_kws_msg(int msg,int value)
{

  switch (msg) {

	
#if KWS_TONE_EN
  case	MSG_BYLE_AEC_TONE_PLAY:
    
             printf("MSG_KWS_TONE_PLAY%d", value);
             user_play_filenum(value);

	break;
          case MSG_BYLE_ASR_TIMEOUT_EVENT:
	  	
	   printf("KEY_BYLE_ASR_TIMEOUT_EVENT\n");
          #ifdef DEFAULT_PCM_ASR_TIMEOUT
          user_player_by_name(DEFAULT_PCM_ASR_TIMEOUT);
          #endif
          break;
          
          
        
          #ifdef	KWSA_SDK_POWER_ON_TONE
          case MSG_BYLE_PCM_WELCOME_EVENT:
          printf("KWSA_SDK_POWER_ON_TONE%d ", value);
          user_player_by_name(KWSA_SDK_POWER_ON_TONE);
          
          break;
          #endif
          case MSG_BYLE_PLAY_EVENT:
          user_play_filenum(value);
          
          break;
#endif
		  
          case MSG_BYLE_KWS_POST_EVENT:
          printf("recv result:	command_index %d  ",value);
          byle_assign_nlu_type(value);
          break;

    case MSG_BYLE_AEC_RUN:
      break;
    case MSG_BYLE_AEC_STOP:
      break;
    default:
      break;
  }
  return 0;
}


void byle_cmd_kws_app(void)
{
    int err = 0;
	
gByle_cmd_kws_ctl.need_resume = 0;
gByle_cmd_kws_ctl.kws_cmd_index=0;
#if KWS_TONE_EN	
#ifdef KWSA_SDK_POWER_ON_TONE
byle_cmd_kws_send_event(MSG_BYLE_PCM_WELCOME_EVENT,0);
#endif
#endif
}

void   CmdkwsProcess(u16  Cmd,u8* CmdData,u8 datalen)
	{
	
	 switch(Cmd)
	 	{
	            case  SLAVE_USER_KWS_TONE_CMD:
			   #if KWS_TONE_EN
		          kws_play_tone(CmdData[0]);
	                 #endif
		     break;
       		   case SLAVE_USER_KWS_INDEX_CMD :
       		   user_handle_action(CmdData[0]);		
       		   break ;
               		   

	 	}

 	}
#endif
