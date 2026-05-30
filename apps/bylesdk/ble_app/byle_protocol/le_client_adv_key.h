// binary representation
// attribute size in bytes (16), flags(16), handle (16), uuid (16/128), value(...)
#ifndef _LE_CLIENT_ADV_KEY_H
#define _LE_CLIENT_ADV_KEY_H
#include "le_client_demo.h"

void ble_key_init(void);
int scan_ble_with_app_lib_init(u8 Authorization_type,char * useid);
int scan_ble_lib_init(u8 Authorization_type,char * useid);
void ble_key_en(void);

#endif
