#ifndef _BYLE_INTERFACE_APP_H
#define _BYLE_INTERFACE_APP_H

u8 is_bt_connet(void);
bool music_is_play(void);
bool music_is_pause(void);
void user_send_msg(int msg, u8 *data, u8 len);
u8 *get_user_msg_data(void);
void user_send_key_msg(u16 key_event);
void user_exist_bt(void);
void user_resume_bt(void);
u16 check_adkey_detect(u16 ad_data);
void user_send_key_vaule_msg(u16 key_event,int vaule);
u16 check_adkey_detect(u16 ad_data);
void ble_tws_sync_data(u8 *data, u16 len);

void ble_connet_complete(void);
void a2dp_connet_complete(void);
void  a2dp_dis_connet(void);
void  ble_dis_connet(void);

const char *get_file_addr(const char *path);
void led_pwm_on_off(u8 onoff_flag);
void led_set_flash(u8 cnt);
void led_set_fade(u8 cnt,u8 bright);
bool  is_led_on_off(void);
void  led_on_off(u8 flag);

#endif

