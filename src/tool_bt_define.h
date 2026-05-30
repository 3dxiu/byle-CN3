// ./src/tool_bt_define.h

#define TCFG_USER_BT_CLASSIC_ENABLE 1 // 经典蓝牙
#define BT_DEV_NAME "byle_music" // 蓝牙名
#define TCFG_BT_PAGE_TIMEOUT 8 // 单次回连时间(s)
#define TCFG_BT_POWERON_PAGE_TIME 30 // 开机回连超时(s)
#define TCFG_BT_TIMEOUT_PAGE_TIME 120 // 超距断开回连超时(s)
#define TCFG_DUAL_CONN_INQUIRY_SCAN_TIME 120 // 开机可被发现时间 (s)
#define TCFG_DUAL_CONN_PAGE_SCAN_TIME 0 // 等待第二台连接时间(s)
#define TCFG_AUTO_SHUT_DOWN_TIME 0 // 无连接关机时间(s)
#define BT_SUPPORT_MUSIC_VOL_SYNC 1 // 音量同步
#define BT_SUPPORT_DISPLAY_BAT 1 // 电量显示
#define USER_SUPPORT_DUAL_A2DP_SOURCE 0 // 一拖二
#define TCFG_BT_INBAND_RING 1 // 手机铃声
#define BT_PHONE_NUMBER 0 // 来电报号
#define TCFG_BT_MUSIC_INFO_ENABLE 0 // 歌曲信息显示
#define TCFG_A2DP_PREEMPTED_ENABLE 0 // 音频抢播
#define TCFG_BT_MSBC_EN 1 // MSBC
#define TCFG_BT_SBC_BITPOOL 53 // sbcBitPool
#define TCFG_BT_SUPPORT_HFP 0 // HFP通话
#define TCFG_BT_SUPPORT_AVCTP 1 // AVRCP
#define TCFG_BT_SUPPORT_A2DP 1 // A2DP音乐
#define TCFG_BT_SUPPORT_HID 0 // HID
#define TCFG_BT_SUPPORT_SPP 1 // SPP
#define TCFG_BT_SUPPORT_PNP 1 // PNP
#define TCFG_BT_SUPPORT_PBAP 0 // PBAP
#define TCFG_BT_SUPPORT_IAP 0 // IAP
#define TCFG_BLUETOOTH_BACK_MODE 0 // 蓝牙后台
#define TCFG_BT_BACKGROUND_GOBACK 0 // 蓝牙后台连接断开返回
#define TCFG_BT_BACKGROUND_DETECT_TIME 1940 // 音乐检测时间
#define CONFIG_BT_MODE 1 // 模式选择
#define TCFG_NORMAL_SET_DUT_MODE 0 // NORMAL模式下使能DUT测试

#define TCFG_USER_TWS_ENABLE 0 // TWS
#define CONFIG_TWS_USE_COMMMON_ADDR 1 // MAC地址
#define CONFIG_TWS_USE_COMMMON_KEY_CODE 0xFFFF // 配对码
#define TCFG_BT_TWS_PAIR_MODE CONFIG_TWS_PAIR_BY_AUTO // 配对方式
#define TCFG_BT_TWS_CHANNEL_SELECT CONFIG_TWS_MASTER_AS_LEFT // 声道选择
#define TCFG_TWS_PAIR_TIMEOUT 6 // 开机配对超时(s)
#define TCFG_TWS_CONN_TIMEOUT 6 // 单次连接超时(s)
#define TCFG_TWS_PAIR_ALWAYS 0 // 单台连手机也能进行配对
#define CONFIG_TWS_POWEROFF_SAME_TIME 1 // 同步关机
#define CONFIG_TWS_AUTO_PAIR_WITHOUT_UNPAIR 1 // TWS连接超时自动配对新音箱
#define TCFG_TWS_PAIR_BY_BOTH_SIDES 0 // 两边同时按配对键进入配对
#define TCFG_TWS_AUTO_ROLE_SWITCH_ENABLE 0 // 自动主从切换
#define TCFG_TWS_POWER_BALANCE_ENABLE 0 // 主从电量平衡
#define CONFIG_LOCAL_TWS_ENABLE 0 // TWS本地音乐转发
#define TCFG_LOCAL_TWS_SYNC_VOL 1 // TWS本地音乐音量同步
#define TCFG_BACKGROUND_WITHOUT_EDR_CONNECT 0 // 后台关闭经典蓝牙连接

#define TCFG_BT_SNIFF_ENABLE 0 // sniff
#define TCFG_SNIFF_CHECK_TIME 2 // 检测时间
#define CONFIG_LRC_WIN_SIZE 400 // LRC窗口初值
#define CONFIG_LRC_WIN_STEP 400 // LRC窗口步进
#define CONFIG_OSC_WIN_SIZE 400 // OSC窗口初值
#define CONFIG_OSC_WIN_STEP 400 // OSC窗口步进
