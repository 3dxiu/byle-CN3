#ifndef _LYRIC_QIANMIN_APP_H
#define _LYRIC_QIANMIN_APP_H

#include <stdint.h>
#include "app_config.h"



#define EX_BLUETOOTH_MEDIA_PROTOCOL 0x00000001
#define LYRIC_USE_AVRCP_ANDROID    0x1
#define LYRIC_USE_BLE_ANDROID    0x2
#define LYRIC_USE_BLE_IOS        0x4

#define LYRIC_MODE_ONELINE        1
#define LYRIC_MODE_TWOLINE        2

#define MAX_REMOTE_DEVICE_NAME_LEN 16
#define MAX_ADV_PACKET_SIZE 31
#define MANUFACTURE_STR_MAX_SIZE  (MAX_ADV_PACKET_SIZE - 2)

#define  HARDWARE_SOFT_ID        0x10000001
#define  HARDWARE_SOFT_VERSION   EX_BLUETOOTH_MEDIA_PROTOCOL
#define  LYRIC_SUPPORT_TYPE      LYRIC_USE_AVRCP_ANDROID | LYRIC_USE_BLE_IOS
#define  LYRIC_WORD_MODE      LYRIC_MODE_ONELINE//   LYRIC_MODE_TWOLINE
#define  SUPPORT_PICTURE         0
#define  SUPPORT_TIME            0
#define  AUDIO_DELAY_TIME        0
#define  CFG_BXLD_TOKEN_STR      48             //token保存位置
#define  BLXD_LIC_PAGE_OFFSET         80        //三元组读取位置

#define BLE_COMPANY_ID 0x013A
#define BLE_DEVICE_NAME "TENCENT_BLE"
#define SYS_BT_EVENT_UPDATE_LYRIC          (('L' << 24) | ('Y' << 16) | ('R' << 8) | '\0')

enum {
    LANGUAGE_CHINESE_SIMPLIFIED=0,
    LANGUAGE_CHINESE_TRADITIONAL=1,
};

enum {
    BLE_READ_AUTHINFO = 0x1,
};

enum {
    READ_DEVICE_VOLTAGE = 0x3,       //获取电量
    READ_DEVICE_EFFECT = 0x4,        //获取当前灯效，音效
    READ_LIGHT_EFFECT_NAMES = 0x5,        //获取灯效，音效
    READ_SOUND_EFFECT_NAMES = 0x6,        //获取灯效，音效
};

enum {
    COMMAND_UPDATE_LYRIC = 0x2,         //更新歌词
    COMMAND_SEND_INDICATION = 0x3,     //发送indicator

    COMMAND_CHANGE_SOUND_EFFECT = 0x5, //切换光效
    COMMAND_CHANGE_LIGHT_EFFECT = 0x6, //切换灯效
    COMMAND_KARA_STATE_CHANGE = 0x7,   //原唱/伴唱状态变化

    COMMAND_UPDATE_SONGNAME = 0x8,
    COMMAND_UPDATE_ARTIST = 0x9,
    COMMAND_UPDATE_ALBUM = 0xA,
    COMMAND_UPDATE_SONG_DURATION = 0xB,
    COMMAND_SONGINFO_BEGIN = 0xC,
    COMMAND_SONGINFO_END = 0xD,

    COMMAND_UPDATE_PLAY_POSITION = 0xE,
};

typedef int (*read_func)(u8 type, u8* outbuf, u16 outbuf_len);
typedef void (*command_func)(u8 cmd, u8* data, u16 data_len);

typedef struct _bx_device_info{
    u32 protocol_version;
    u32 hardware_soft_id;
    u32 hardware_soft_version;
    command_func exec_command;
    read_func read_info;
    char device_name[32];
    int lyric_support_type;
    int lyric_word_mode;
    int support_picture;
    int require_systime;
    int audio_delay;
}  bx_device_info;


typedef struct draw_info{
     u16 draw_width; //歌词绘制区域宽度
     u8 font_width;  //汉字字体宽度
     u8 line_height; //行高
     u8 scroll_offset; //歌词过长时，在显示到多少比例的时候开始滚动
     //绘图函数
     void (*draw_text)(u8* text, u16 text_len, int text_width, int x, int y, int mask_offset);
} draw_info;

extern u8 remote_name[16];
extern u8 remote_name_len;
void draw_info_int(draw_info *info);
bool  quanmin_on_draw_event(u8 time_interval);
bool   quanmin_get_bt_music_info(u8 type, u32 time, u8 *info, u16 len);
void Font_Image_draw_mask_offset(u8 *image,int width, int height,u8 center_offset);
void font_draw_mask_offset(int x, int y,int draw_mask_offset);

/**
* 库初始化
*/

void   quanmin_api_init(const bx_device_info* info);

/**
 * 设置MTU大小
 */

extern void bxld_ble_set_mtu(int mtu_size);

/**
 * ADV manufacture 字段内容
 */

extern u8 bxld_adv_manufacture_str(u8* buf, u8 buffer_size, u16 company_id, u8 edr_connected, u8* edr_mac_addr, u8* remote_name, u8 remote_name_len);

extern bool bxld_get_bt_music_info(u8 type, u32 time, u8 *info, u16 len);
void send_bt_event_update_lyric(u8 time_interval);
u32 send_response_indicator(u8 source, u8 * buffer, u16 buffer_size);
void command_operate(u8 cmd, u8* data, u16 data_len);




/**
 * @brief 处理BLE Read请求
 *
 * @param type 读取的数据类型
 * @param buffer 缓存地址
 * @param offset 读取数据的偏移量
 * @param buffer_size 读取数据的长度
 * @param device_read 认证信息的读取函数
 * @param token_read  确认码的读取函数
 * @param verbose  传1打印详细信息
 * @return int  返回实际写入缓存的长度
 */

extern int bxld_ble_read_data(int type, u8* buffer, u16 offset, u16 buffer_len, int verbose);


/**
 * @brief 处理BLE Write请求
 *
 * @param buffer 缓存地址
 * @param offset 写入数据的偏移量
 * @param buffer_size 写入数据的长度
 * @param device_read 认证信息的读取函数
 * @param command_operate  命令处理函数
 * @param verbose  传1打印详细信息
 * @return int  返回实际写入缓存的长度
 */
extern int bxld_ble_write_data(u8* buffer, u16 offset, u16 buffer_size, int verbose);

/**
 * @brief 切换原唱/伴唱
 *
 * @param source 1 为 原唱  2 为 伴唱
 */
extern int bxld_switch_play_source(u8 source);


/**
 * @brief 切换AI助唱
 *
 * @param source 1 为 enable
 */
extern int bxld_switch_ai_sing(u8 enable, u8 sing_volume);



/**
 * @brief 更新灯效
 *
 * @param source 1 为 enable
 */
extern int bxld_device_effect_notify(u8 sounceEffect, u8 lightEffect);


/**
 * @brief 选择歌单
 *
 * @param playlist_id 歌单编码
 */
extern int bxld_set_playlist(u8 playlist_id);



/**
 * 判断是否需要滚动文本
 */

extern int bxld_title_need_scroll();

#endif

