/*
*********************************************************************************************************
*                                             BC51
*
*                                             CODE
*
*                          (c) Copyright 2015-2016, ZHUHAI JIELI
*                                           All Rights Reserved
*
* File : *
* By   : jamin.li
* DATE : 11/11/2015 build this file
*********************************************************************************************************
*/

#ifndef _SW_RTC_H_
#define _SW_RTC_H_



#if (SW_RTC_CLK_EN==1)



enum TIME_WEEK {
    SATURDAY, SUNDAY, MONDAY, TUESDAY, WEDNESDAY, THURSDAY, FRIDAY,
};


typedef struct {
    u16 year;
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
    u8 wday;            //week_day
    u8     timer_sync_flag;
} type_t_time;

#define ALARM_NUM 9
#if  BYLE_IR_EMITTER_ENABLE
#undef ALARM_NUM
#define ALARM_NUM 11
#endif

typedef struct {
    u8 hour;
    u8 min;
    u8 aswitch;
    u8 wday;
}type_alarm;

typedef struct{
 type_alarm alarm[ALARM_NUM];
 u8 cur;
 u8 use;

}type_alarm_ctl;
extern type_alarm_ctl alarm_ctl;
extern type_t_time t_time;
extern u8 save_alarm_ctl_cnt;
bool CanselAlarm(void);
bool CanselAllTimer(void);
void alarm_time_check(void *priv);
void init_rtc_time(void);
u16 user_ble_clock_data_handle(u16  Cmd ,u8* CmdData, u8 datalen);
extern  u32 led_off_timer_cnt;
void byle_rtc_update_time(struct sys_time *p);

void led_sleep_off(u32 second);

#endif

#endif//#ifndef _RTC_H_

