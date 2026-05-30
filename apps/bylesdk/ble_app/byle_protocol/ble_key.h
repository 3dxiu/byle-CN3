#ifndef _BLE_KEY_H
#define _BLE_KEY_H

#include "typedef.h"
void set_ble_key_filter_time(u8 long_time, u8 hold_time);

typedef struct _ADV_BLE_CODE {
    u16 Data;     //<键值
    u16 UserCode; //<用户码
    u8 State;     //<接收状态
} ADV_BLE_CODE;

typedef struct
{
    u8 ble_ir_type;
    u16 remote_user_code;
    u8 data_check;

    //yk:
	u32 address;
} ble_key_info;

void adv_ble_key(u8 *data, u8 len);

int adv_ble_key_init(void);

#endif
