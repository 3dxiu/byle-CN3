#include "app_config.h"
#include "system/includes.h"
#include "cpu.h"
#include "common/app_common.h"
#include "asm/uart_dev.h"
#include "gpio.h"
#include "event.h"
#include "audio_config.h"
#include "ui/ui_api.h"
#include "user_cfg.h"
#include "tone_player.h"
#include "btstack/avctp_user.h"
#include "app_main.h"
#include "ui_manage.h"
#include "bt_ble.h"
#include "bt_profile_cfg.h"
#include "key_event_deal.h"
#include "asm/rtc.h"
#include "music/music_ui.h"
#include "app_action.h"
#include "app_task.h"
#include "byle_include.h"




u8 amplifier_to_change_mode=Class_off;

u8 amplifier_status=0;
static void udelay(u32 usec)
{
    BL_TIMER0->CON = BIT(14);
    BL_TIMER0->CNT = 0;
    BL_TIMER0->PRD = clk_get("lsb") / 1000000L  * usec; //1us
    BL_TIMER0->CON = BIT(0); //sys clk
    while ((BL_TIMER0->CON & BIT(15)) == 0);
    BL_TIMER0->CON = BIT(14);
}

static void delay_us(u32 usec)
{
   udelay(usec);//1us


}

#if(MUTE_TYPE==LTK53XX_CTL)
#define PWM_CTL_AMP
void ctrl_port(u8 onoff)
{
if(onoff)
	{
	LTK5302_CTL_HIGH();
	}
else
	{
	LTK5302_CTL_LOW();
	}

}
void  amplifierSetHighlow(u8 cnt)
{
      for(int i = 0;i < cnt; i++){
                   ctrl_port(1);
		    delay_us(10);
		    ctrl_port(0);
		   delay_us(10);
            }
	  ctrl_port(1);
}

void  amplifier_step1(void)
{
    int tmp = 0;
    if(amplifier_status==AP_STATUS_STEP2)
    	{
            switch(amplifier_to_change_mode){

                 case Class_off:
        	ctrl_port(0);
                break;
                case ClassD_antibreak_sound_mode1:
        		   ctrl_port(1);
                break;
                case ClassD_antibreak_sound_mode2:
                     amplifierSetHighlow(1);
                break;
                case ClassD_antibreak_sound_mode3:
        		amplifierSetHighlow(2);

                break;
                case ClassD_antibreak_sound_mode4:
        	   amplifierSetHighlow(2);

                break;
        	  case ClassAB_antibreak_sound_mode:
        	  amplifierSetHighlow(3);
                break;
                default:
                break;

             }
    	}


}

void  amplifier_step2(void)
{
    if(amplifier_status==AP_STATUS_STEP1)
    	{
       amplifier_status=AP_STATUS_STEP2;
	   ctrl_port(0);
 	usr_timeout_add(NULL, amplifier_step1,30, 0);
      printf("STEP2 %d",amplifier_to_change_mode);
    	}
}
void  amplifier_change_mode(u8 mode)
{
    int tmp = 0;
  if(mode==Class_off)
  	{

	 ctrl_port(0);
  	}
  else
  	{

  	if(amplifier_to_change_mode!=mode)
  		{
		amplifier_status=AP_STATUS_STEP1;
		ctrl_port(1);
           	usr_timeout_add(NULL, amplifier_step2,2, 0);
  		}

	}
     amplifier_to_change_mode=mode;
    printf("amplifier_status %d",amplifier_to_change_mode);



}



#endif

#if(MUTE_TYPE==HH98XX_CTL)

#define  HH9802_CTL_PORT   MUTE_PORT

#define PWM_CTL_AMP

 void ctrl_port_init(u8 port)
 {
	 static u8 init = 0;
	 if(init){
		 return;
	 }
	 init = 1;
	 if (port != (u8) - 1) {
		 gpio_set_direction(port,0);
		 gpio_set_pull_up(port, 0);
		 gpio_set_pull_down(port, 0);
	 }
 }
 
 void  amplifier_step4(void)
 {
	   amplifier_status=AP_STATUS_IDLE;
	   printf("STEP end %d",amplifier_to_change_mode);
 }
 
 
 void  amplifierSetHighlow(u8 cnt)
 {
	 int tmp = 0;
 
	   for(int i = 0;i < cnt; i++){
				 gpio_set_output_value(HH9802_CTL_PORT,tmp);
				 delay_us(50);
				 tmp = (~tmp)&BIT(0);
			 }
 }
 
 
 void  amplifier_step3(void)
 {
	 if(amplifier_status=AP_STATUS_STEP3)
		 {
	   amplifier_status=AP_STATUS_STEP4;
	  switch(amplifier_to_change_mode){
 
		  case Class_off:
		 break;
		 case ClassD_antibreak_sound_mode1:
		 amplifierSetHighlow(2);
		 break;
		 case ClassD_antibreak_sound_mode2:
		 amplifierSetHighlow(4);
 
		 break;
		 case ClassD_antibreak_sound_mode3:
		 amplifierSetHighlow(6);
 
		 break;
		 case ClassD_antibreak_sound_mode4:
		 amplifierSetHighlow(8);
 
		 break;
	   case ClassAB_antibreak_sound_mode:
		 amplifierSetHighlow(10);
 
		 break;
		 default:
		 break;
	 }
	 usr_timeout_add(NULL, amplifier_step4,20, 0);
	   printf("STEP4 %d",amplifier_to_change_mode);
 
	 }
 }
 
 
 void  amplifier_step2(void)
 {
	 if(amplifier_status=AP_STATUS_STEP2)
		 {
		gpio_set_output_value(HH9802_CTL_PORT,1);
	   amplifier_status=AP_STATUS_STEP3;
	 usr_timeout_add(NULL, amplifier_step3,15, 0);
	   printf("STEP3 %d",amplifier_to_change_mode);
		 }
 }
 
 void  amplifier_step1(void)
 {
	 if(amplifier_status=AP_STATUS_STEP1)
		 {
		amplifier_status=AP_STATUS_STEP2;
		gpio_set_output_value(HH9802_CTL_PORT,0);
	 usr_timeout_add(NULL, amplifier_step2,5, 0);
	   printf("STEP2 %d",amplifier_to_change_mode);
		 }
 }
 
 void  amplifier_change_mode(u8 mode)
 {
	 int tmp = 0;
 
	 if(mode==Class_off)
	 {
		 amplifier_status=AP_STATUS_IDLE;
		 ctrl_port_init(HH9802_CTL_PORT);
		 gpio_set_output_value(HH9802_CTL_PORT,0);
	 }
	 else
	 {

 
		 if(amplifier_to_change_mode!=mode)
		 {
			 ctrl_port_init(HH9802_CTL_PORT);
			 gpio_set_output_value(HH9802_CTL_PORT,1);
			 usr_timeout_add(NULL, amplifier_step1,2, 0);
			 amplifier_status=AP_STATUS_STEP1;
		 }
	 }
	 amplifier_to_change_mode=mode;
	 printf("amplifier_status %d",amplifier_to_change_mode);
 
 
 
 }
 

 
#endif
#if(MUTE_TYPE==MA12070_PA)
#define  MA12070_PA_PORT   MUTE_PORT

#define DELAY_CNT           5
#include "asm/iic_soft.h"
static soft_iic_dev iic = 0;
#define iic_init()                       	soft_iic_init(iic)
#define iic_uninit()                     	soft_iic_uninit(iic)
#define iic_start()                      	soft_iic_start(iic)
#define iic_stop()                       	soft_iic_stop(iic)
#define iic_sendbyte(byte)              	soft_iic_tx_byte(iic, byte)
#define iic_revbyte(ack)               		soft_iic_rx_byte(iic, ack)


#define IIC_START_BIT		BIT(0)
#define IIC_STOP_BIT		BIT(1)
#define IIC_ACK_BIT			BIT(2)

void PA_EN_ctrl_port(u8 onoff)
{
if(onoff)
	{gpio_set_die(PA_EN_PORT, 0);gpio_set_direction(PA_EN_PORT, 0);gpio_write(PA_EN_PORT,1);}
else
	{gpio_set_die(PA_EN_PORT, 0);gpio_set_direction(PA_EN_PORT, 0);gpio_write(PA_EN_PORT,0);}

}


u8 iAP_iic_writen(u8 w_chip_id, u8 register_address, u8 *buf, u32 data_len)
{
    u8 ret = 1;
    iic_start();
    if (0 == iic_sendbyte(w_chip_id)) {
        ret = 0;
        printf("\n  iic wr err 0\n");
        goto __gcend;
    }

    delay(20);

    if (0 == iic_sendbyte(register_address)) {
        ret = 0;
        printf("\n iic wr err 1\n");
        goto __gcend;
    }
    u8 *pbuf = buf;

    while (data_len--) {
		delay(20);

        if (0 == iic_sendbyte( *pbuf++)) {
            ret = 0;
            printf("\n iic wr err 2\n");
            goto __gcend;
        }
    }

__gcend:
    iic_stop();

    return ret;
}

#define MA12070_W_ADDR          (0x20U << 1 | 0x0)
#define MA12070_R_ADDR          (0x20U << 1 | 0x1)
void delay_pa_set(void)
{
    u8 buf[2];

   iAP_iic_writen(MA12070_W_ADDR,0x27,buf,1); //audio_in_mode_ext = 1
    buf[0]=0x30;
 iAP_iic_writen(MA12070_W_ADDR,0x25,buf,1); //audio_in_mode_ext = 1
   iAP_iic_writen(MA12070_W_ADDR,0x27,buf,1); //audio_in_mode_ext = 1
}

void MA12070_PA_int(void)
{
    u8 buf[2];

	iic_init();

#ifdef MUTE_PORT
	  PA_MUTE();
#endif
   PA_EN_ctrl_port(1);
    os_time_dly(100);
   iAP_iic_writen(MA12070_W_ADDR,0x27,buf,1); //audio_in_mode_ext = 1
    buf[0]=0x30;
    iAP_iic_writen(MA12070_W_ADDR,0x25,buf,1); //audio_in_mode_ext = 1
    os_time_dly(100);
   iAP_iic_writen(MA12070_W_ADDR,0x27,buf,1); //audio_in_mode_ext = 1
   // sys_timeout_add(0, delay_pa_set,2000 );


}
void MA12070_PA_mute(u8 mute)
{
    u8 buf[2];

         if(mute)
         {

         }
	// iAP_iic_writen(MA12070_W_ADDR,0x25,buf,1); //audio_in_mode_ext = 1

}




#endif
u16 switch_task_auto_muteid=0;
void user_disable_auto_mute(void)
{
	P_FUNC;

	gVar.auto_mute = 0;

}
void user_enable_auto_mute(void)
{
	P_FUNC;
	gVar.auto_mute = 1;
      // if(gVar.is_audio_on)
     //  user_unmute(1);
	// gVar.is_audio_on=0;
         //   printf("user_enable_auto_mute333333333333333");


}

static bool get_auto_mute(void)
{
	return gVar.auto_mute;
}
#ifdef MUTE_DAC_BEFORE_PA_MUTE
static void pa_set_mute(void)
{
	P_FUNC;
#if(MUTE_TYPE==LOW_MUTE||MUTE_TYPE==HIGH_MUTE)
      	PA_MUTE();
       #ifdef MUTE_PORT1
      	PA_MUTE1();
       #endif
#endif
	   
#if(MUTE_TYPE==AB_D_ONE_PIN_CTL)
      	PA_MUTE();
 #endif
 
#if PA_AD_D_PORT_EN
     PA_AB_ON();
       #ifdef PA_ABD_PORT1
     PA_AB_ON1();
      #endif
#endif

	  
    #ifdef PWM_CTL_AMP
     amplifier_change_mode(Class_off);
     #endif
	gVar.mute = 1;
}

static void pa_mute(void)
{
	P_FUNC;
	sys_timeout_add(NULL, pa_set_mute, 200);//
      app_audio_mute(AUDIO_MUTE_DEFAULT);
	gVar.mute = 1;
}

#else
static void pa_mute(void)
{
	P_FUNC;
#if(MUTE_TYPE==LOW_MUTE||MUTE_TYPE==HIGH_MUTE)
      	PA_MUTE();
      #endif
#ifdef MUTE_PORT1
    PA_MUTE1();
    #endif
#if(MUTE_TYPE==AB_D_ONE_PIN_CTL)
      	PA_MUTE();
      #endif
#if PA_AD_D_PORT_EN
     PA_AB_ON();
     #ifdef PA_ABD_PORT1
	  PA_AB_ON1();
      #endif
#endif


    #ifdef PWM_CTL_AMP
     amplifier_change_mode(Class_off);
     #endif
	gVar.mute = 1;
}
#endif
void user_set_no_audio_automute(void)
{
      user_enable_auto_mute();
       if(gVar.is_audio_on==0)
       {
       pa_mute();
       }

}


void switch_task_end_mute(void *priv)
{
	P_FUNC;
	gVar.auto_mute = 1;
        if(gVar.is_audio_on)
         user_unmute(1);
	switch_task_auto_muteid=0;
	#ifdef AUTO_MUTE_DISABLE_PA_MUTE
        if(app_get_curr_task()==APP_BT_TASK&&get_bt_connect_status()<BT_STATUS_CONNECTING)
        	{
        	if(!tone_get_status())

		      pa_mute();
        	}
       #endif

#if (TCFG_GITA_CHECK_EN)//&&TCFG_MIC_EFFECT_ENABLE)
	   if(is_gita_online())
	   user_unmute(1);
#endif

#if (TCFG_MIC_CHECK_EN)//&&TCFG_MIC_EFFECT_ENABLE)
	if(is_mic_online())
	user_unmute(1);
#endif

}



void switch_task_mute_set(u16 ms_2)
{



	if (ms_2 == 0 ){

	}else if (ms_2 < 0xffff){
		user_disable_auto_mute();
	   	if(switch_task_auto_muteid==0)
		    switch_task_auto_muteid=sys_timeout_add(NULL, switch_task_end_mute, ms_2);//
		else
			{
			sys_timeout_del(switch_task_auto_muteid);
		        switch_task_auto_muteid=sys_timeout_add(NULL, switch_task_end_mute, ms_2);//
			}

	}else if (ms_2 == 0xffff){
		user_disable_auto_mute();
	}

	#ifndef AUTO_MUTE_DISABLE_PA_MUTE
       pa_mute();
	#endif


}

void auto_mute_timer_out(void *priv)
{
	user_enable_auto_mute();
}
/******************************************************************************/

/**
 *  \brief    user_mute_set_time
 *  \note     mute控制
 *  \param    ms_2 释放自动MUTE时间
 *   ms_2    0：mute后自动Mute立马生效，可能自动Mute马上进行解mute
             0xffff :mute自动mute不再生效直到调用user_mute_unlock
             < 0xffff mute后再过 ms_2 *2  ms自动Mute生效
 *
 ******************************************************************************/
void user_mute(u16 ms_2)
{
	 printf("user_mute=%d",ms_2);
	if (ms_2 == 0 ){

	 }
	else if (ms_2 == 1 ){
           user_enable_auto_mute();
	 }
	 else if (ms_2 < 0xffff){
		 user_disable_auto_mute();
		sys_timeout_add(NULL, auto_mute_timer_out, ms_2);//
	}else if (ms_2 == 0xffff){
		user_disable_auto_mute();
	}
	pa_mute();

}
/******************************************************************************/

/**
 *  \brief    user_unmute
 *  \note     mute控制
 *  \param    automute 解mute后释放开启自动mute

 *
 ******************************************************************************/
#ifndef CLASS_D_MODE
#define  CLASS_D_MODE ClassD_antibreak_sound_mode4
#endif
#ifdef POWER_ON_FIRST_UNMUTE_DELAY
u8 first_unmute_flag=1;
u16 first_unmute_timer=0;
void pa_delay_unmute(void)
{
#ifdef PA_UNMUTE
		PA_UNMUTE();
#endif
first_unmute_timer=0;

}
#endif
 void user_unmute(bool automute)
 {
    printf("user_unmute %d",automute);



#ifdef POWER_ON_FIRST_UNMUTE_DELAY
if(first_unmute_flag)
{
#ifdef EN_PA_EN_PORT
	PA_EN_ON() ;
#endif
first_unmute_flag=0;

first_unmute_timer=sys_timeout_add(NULL, pa_delay_unmute, POWER_ON_FIRST_UNMUTE_DELAY);//


}
else if(first_unmute_timer==0)
#endif
{
#if(MUTE_TYPE==LOW_MUTE||MUTE_TYPE==HIGH_MUTE)
	PA_UNMUTE();
#endif
#ifdef MUTE_PORT1
	   PA_UNMUTE1();
#endif
}
   #ifdef MUTE_DAC_BEFORE_PA_MUTE
   if(gVar.mute)
         app_audio_mute(AUDIO_UNMUTE_DEFAULT);
   #endif

	gVar.auto_mute = automute;
	gVar.mute = 0;
	gVar.key_mute = 0;



#if(MUTE_TYPE==AB_D_ONE_PIN_CTL)
  if (app_get_curr_task() == APP_FM_TASK)
   {
	PA_D();
	delay_us(10);
   PA_AB();
    printf("PA_AB AB AB................");
  }
  else
  	{
	PA_D();
    printf("PA_D D D...........");
  	}
#endif

#if PA_AD_D_PORT_EN
    #ifndef DISABLE_FM_AB_PA
  if (app_get_curr_task() == APP_FM_TASK)
    {
     #ifdef PA_ABD_PORT1
     PA_AB_ON1();
     #endif
     PA_AB_ON();
    printf("PA_AB AB AB................");
  }
  else
  #endif
  	{
     #ifdef PA_ABD_PORT1
     PA_D_ON1();
     #endif
PA_D_ON();
    printf("PA_D D D...........");
  	}
    #endif

   #ifdef POWER__MUTE_PORT_REUSE
     #ifdef POWER_ON_PORT
	 POWER_ON();
     #endif
     #endif

#ifdef PWM_CTL_AMP
  if (app_get_curr_task() == APP_FM_TASK)
     amplifier_change_mode(ClassAB_antibreak_sound_mode);
  else
     amplifier_change_mode(CLASS_D_MODE);

     #endif



}



void audio_pa_io_init(void)
{
#if(MUTE_TYPE==LOW_MUTE||MUTE_TYPE==HIGH_MUTE)
		PA_MUTE();
#endif
#ifdef MUTE_PORT1
		PA_MUTE1();
#endif
	
#ifdef EN_PA_EN_PORT
	PA_EN_OFF() ;
#endif
	
	
#if PA_AD_D_PORT_EN
	 PA_D_ON();
 #ifdef PA_ABD_PORT1
	PA_D_ON1();
 #endif
#endif

#if(MUTE_TYPE==LTK53XX_CTL)
	LTK5302_CTL_LOW();
#endif
#if(MUTE_TYPE==AB_D_ONE_PIN_CTL)
PA_MUTE();
#endif

#ifdef PWM_CTL_AMP
amplifier_change_mode(Class_off);
#endif

#if(MUTE_TYPE==MA12070_PA)
MA12070_PA_int();
#endif


}

 
 void auto_mute_check_set(u8 mute)
 {

if(mute)
{
     	gVar.is_audio_on=0;
 
}
else
{
	gVar.is_audio_on=1;
          #ifdef BYLE_KWS_ASR
       if(mute)
       gByle_kws_ctl.is_audio_on=0;
       else
          gByle_kws_ctl.is_audio_on=1;
          #endif

}
	
         #if  KWS_TONE_EN&&defined(BYLE_KWS_ASR)
          if(get_user_play_state())
           return;
         #endif


 if(!get_auto_mute())
 return ;
 
     if(mute)
               {
               
              #ifdef BYLE_KWS_ASR
                 #if TCFG_APP_BT_EN&&TCFG_USER_BT_CLASSIC_ENABLE
                  	printf("get_a2dp_start_flag=%d",get_a2dp_start_flag());
                  	if(!get_a2dp_start_flag())
                  #endif
               gByle_kws_ctl.is_audio_on=0;
               #endif
               #ifndef AUTO_MUTE_DISABLE_PA_MUTE
                  user_mute(0) ;
              #endif
           
                  }
            else
            {
            
           #ifndef AUTO_MUTE_DISABLE_PA_MUTE
            user_unmute(1) ;
            #endif
       
            }
 }
 bool get_dac_audio_on_off(void)
 {
 
  return gVar.is_audio_on;
 }

