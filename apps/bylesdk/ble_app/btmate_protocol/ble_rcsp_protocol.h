#ifndef __BL_PROTOCOL_H__
#define __BL_PROTOCOL_H__

#include "typedef.h"
#include "ble_rcsp_packet.h"

#define ATTR_TYPE_PROTOCOL_VERSION  (0)
#define ATTR_TYPE_SYS_INFO          (1)
#define ATTR_TYPE_EDR_ADDR          (2)
#define ATTR_TYPE_PLATFORM          (3)
#define ATTR_TYPE_FUNCTION_INFO     (4)
#define ATTR_TYPE_DEV_VERSION       (5)
#define ATTR_TYPE_SDK_TYPE          (6)
#define ATTR_TYPE_UBOOT_VERSION     (7)
#define ATTR_TYPE_DOUBLE_PARITION   (8)
#define ATTR_TYPE_UPDATE_STATUS     (9)
#define ATTR_TYPE_DEV_VID_PID       (10)
#define ATTR_TYPE_DEV_AUTHKEY       (11)
#define ATTR_TYPE_DEV_PROCODE       (12)
#define ATTR_TYPE_DEV_MAX_MTU       (13)
#define ATTR_TEYP_BLE_ADDR			(17)
#define ATTR_TYPE_MD5_GAME_SUPPORT  (19)



#define COMMON_INFO_ATTR_BATTERY       (0)
#define COMMON_INFO_ATTR_VOL           (1)
#define COMMON_INFO_ATTR_DEV           (2)
#define COMMON_INFO_ATTR_ERR_REPORT    (3)
#define COMMON_INFO_ATTR_EQ            (4)
#define COMMON_INFO_ATTR_FILE_BROWSE_TYPE      (5)
#define COMMON_INFO_ATTR_FUN_TYPE      (6)
#define COMMON_INFO_ATTR_LIGHT     	   (7)
#define COMMON_INFO_ATTR_FMTX      	   (8)
#define COMMON_INFO_ATTR_HIGH_LOW_SET  (11)
#define COMMON_INFO_ATTR_PRE_FETCH_ALL_EQ_INFO (12)
#define COMMON_INFO_ATTR_ANC_VOICE     (13)
#define COMMON_INFO_ATTR_FETCH_ALL_ANC_VOICE  (14)
#define COMMON_INFO_ATTR_PHONE_SCO_STATE_INFO (15)



#define BT_INFO_ATTR_MUSIC_TITLE      	(0)
#define BT_INFO_ATTR_MUSIC_ARTIST      	(1)
#define BT_INFO_ATTR_MUSIC_ALBUM      	(2)
#define BT_INFO_ATTR_MUSIC_NUMBER      	(3)
#define BT_INFO_ATTR_MUSIC_TOTAL      	(4)
#define BT_INFO_ATTR_MUSIC_GENRE      	(5)
#define BT_INFO_ATTR_MUSIC_TIME      	(6)
#define BT_INFO_ATTR_MUSIC_STATE      	(7)
#define BT_INFO_ATTR_MUSIC_CURR_TIME    (8)

#define BT_INFO_ATTR_01                        (0)

#define MUSIC_INFO_ATTR_STATUS                 (0)
#define MUSIC_INFO_ATTR_FILE_NAME              (1)
#define MUSIC_INFO_ATTR_FILE_PLAY_MODE         (2)

#define RTC_INFO_ATTR_RTC_TIME                 (0)
#define RTC_INFO_ATTR_RTC_ALRAM                (1)

#define LINEIN_INFO_ATTR_STATUS                (0)


/***************************************/
/*     注意：不能在这个枚举里加代码    */
/*     注意：不能在这个枚举里加代码    */
/*     注意：不能在这个枚举里加代码    */
/***************************************/
enum {
    BL_OPCODE_DATA = 0x01,
    BL_OPCODE_GET_TARGET_FEATURE_MAP = 0x02,
    BL_OPCODE_GET_TARGET_FEATURE = 0x03,
    // BL_OPCODE_SWITCH_DEVICE = 0x04,
    BL_OPCODE_DISCONNECT_EDR = 0x06,
    BL_OPCODE_SYS_INFO_GET = 0x07,
    BL_OPCODE_SYS_INFO_SET = 0x08,
    BL_OPCODE_SYS_INFO_AUTO_UPDATE = 0x09,
    BL_OPCODE_CALL_REQUEST = 0xa,
    BL_OPCODE_SWITCH_DEVICE = 0x0b,
    BL_OPCODE_FILE_BROWSE_REQUEST_START = 0x0C,
    BL_OPCODE_FILE_BROWSE_REQUEST_STOP = 0x0D,
    BL_OPCODE_FUNCTION_CMD = 0x0E,

    BL_OPCODE_SYS_OPEN_BT_SCAN = 0x12,
    BL_OPCODE_SYS_UPDATE_BT_STATUS = 0X13,
    BL_OPCODE_SYS_STOP_BT_SCAN = 0X14,
    BL_OPCODE_SYS_BT_CONNECT_SPEC = 0X15,
    BL_OPCODE_SYS_EMITTER_BT_CONNECT_STATUS = 0XD3, // 临时调整， 被遗忘的指令
    BL_OPCODE_SYS_FIND_DEVICE = 0X19,

    BL_OPCODE_EXTRA_FLASH_OPT = 0X1A,

    //文件传输相关命令
    BL_OPCODE_FILE_TRANSFER_START = 0X1B,
    BL_OPCODE_FILE_TRANSFER_END = 0X1C,
    BL_OPCODE_FILE_TRANSFER = 0X1D,
    BL_OPCODE_FILE_TRANSFER_CANCEL = 0X1E,
    BL_OPCODE_FILE_DELETE = 0X1F,
    BL_OPCODE_FILE_RENAME = 0X20,

    BL_OPCODE_ACTION_PREPARE = 0X21,//APP操作预处理
    BL_OPCODE_DEVICE_FORMAT = 0X22,//设备格式化
    BL_OPCODE_ONE_FILE_DELETE = 0x23,//删除一个文件
    BL_OPCODE_ONE_FILE_TRANS_BACK = 0x24,//回传一个文件
    BL_OPCODE_ALARM_EXTRA = 0x25,

    BL_OPCODE_GET_MD5 = 0xD4,
    BL_OPCODE_LOW_LATENCY_PARAM = 0xD5,
    BL_OPTCODE_EXTRA_FLASH_INFO = 0XD6,

    BL_OPCODE_CUSTOMER_USER = 0xFF,
};
/***************************************/
/***************************************/

enum {
    BL_NOT_NEED_RESPOND = 0,
    BL_NEED_RESPOND,
};

enum {
    BL_AUTH_NOTPASS = 0,
    BL_AUTH_PASS,
};

typedef enum __BL_ERR {
    BL_ERR_NONE = 0x0,
    BL_ERR_SEND_DATA_OVER_LIMIT,
    BL_ERR_SEND_BUSY,
    BL_ERR_SEND_NOT_READY,
    BL_ERR_EXIT,
} BL_ERR;

typedef enum __BL_PRO_STATUS {
    BL_PRO_STATUS_SUCCESS = 0x0,
    BL_PRO_STATUS_FAIL,
    BL_PRO_STATUS_UNKOWN_CMD,
    BL_PRO_STATUS_BUSY,
    BL_PRO_STATUS_NO_RESPONSE,
    BL_PRO_STATUS_CRC_ERR,
    BL_PRO_STATUS_ALL_DATA_CRC_ERR,
    BL_PRO_STATUS_PARAM_ERR,
    BL_PRO_STATUS_RESP_DATA_OVER_LIMIT,

} BL_PRO_STATUS;

///*< BL_CMD、BL_CMD_response、BL_DATA、BL_DATA_response packet send functions>*/
BL_ERR BL_CMD_send(u8 OpCode, u8 *data, u16 len, u8 request_rsp);
BL_ERR BL_CMD_response_send(u8 OpCode, u8 status, u8 sn, u8 *data, u16 len);
BL_ERR BL_DATA_send(u8 OpCode, u8 CMD_OpCode, u8 *data, u16 len, u8 request_rsp);
BL_ERR BL_DATA_response_send(u8 OpCode, u8 status, u8 sn, u8 CMD_OpCode, u8 *data, u16 len);

///*<BL_CMD、BL_CMD_response、BL_DATA、BL_DATA_response recieve>*/
typedef struct __BL_PRO_CB {
    /*send function callback, SPP or ble*/
    void *priv;
    bool (*fw_ready)(void *priv);
    s32(*fw_send)(void *priv, void *buf, u16 len);
    /*BL_CMD、BL_CMD_response、BL_DATA、BL_DATA_response packet recieve callback*/
    void (*CMD_resp)(void *priv, u8 OpCode, u8 OpCode_SN, u8 *data, u16 len);
    void (*DATA_resp)(void *priv, u8 OpCode_SN, u8 CMD_OpCode, u8 *data, u16 len);
    void (*CMD_no_resp)(void *priv, u8 OpCode, u8 *data, u16 len);
    void (*DATA_no_resp)(void *priv, u8 CMD_OpCode, u8 *data, u16 len);
    void (*CMD_recieve_resp)(void *priv, u8 OpCode, u8 status, u8 *data, u16 len);
    void (*DATA_recieve_resp)(void *priv, u8 status, u8 CMD_OpCode, u8 *data, u16 len);
    u8(*wait_resp_timeout)(void *priv, u8 OpCode, u8 counter);
    void (*auth_pass_callback)(void *priv);
} BL_PRO_CB;


extern u32 rcsp_fw_ready(void);
extern u32 rcsp_protocol_need_buf_size(void);

extern void BL_protocol_init(u8 *buf, u32 len);
extern void BL_protocol_exit(void);

extern void BL_protocol_dev_switch(const BL_PRO_CB *cb);

extern void BL_protocol_data_recieve(void *priv, void *buf, u16 len);
extern void BL_protocol_resume(void);

extern void BL_protocol_process(void);

extern void set_auth_pass(u8 auth_pass);

extern void BL_set_cur_tick(u16 tick);

extern bool rcsp_send_list_is_empty(void);


extern void BL_send_packet_process(void);
extern void BL_recieve_packet_parse_process(void);


#endif//__BL_PROTOCOL_H__


