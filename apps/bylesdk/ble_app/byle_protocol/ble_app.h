
#ifndef BLE_APPLICATION_H
#define BLE_APPLICATION_H

typedef enum
{
  SEND_NOW,   //立即???
  SEND_CALLBACK,//读回调读??
} send_type_e;

typedef enum
{

  BLE_PARSE_SUCCESS 	 = 0x0000,
  BLE_PARSE_ERROR		 = 0x0001,
  BLE_PARSE_SWITCH_MODE  = 0x0002,//转换模式
  BLE_PARSE_TWS_NO_SYNC 	= 0x0004,//不许发送到sbling
} ble_parse_result_e;


void user_ble_send_packege(u16 command, u8 *data, u16 len, send_type_e send_type);
void ble_rx_data_save(u8 *addr, u16 len);

#endif

