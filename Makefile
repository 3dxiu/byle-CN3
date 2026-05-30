
# make 编译并下载
# make VERBOSE=1 显示编译详细过程
# make clean 清除编译临时文件
#
# 注意： Linux 下编译方式：
#     1. 从 http://192.168.31.240/byle/byletool 处找到下载链接
#     2. 下载后，解压到 /opt/byle 目录下，保证
#       /opt/byle/common/bin/clang 存在（注意目录层次）
#     3. 确认 ulimit -n 的结果足够大（建议大于8096），否则链接可能会因为打开文件太多而失败
#       可以通过 ulimit -n 8096 来设置一个较大的值
#

# 工具路径设置
ifeq ($(OS), Windows_NT)
# Windows 下工具链位置
TOOL_DIR := C:/byle/ByleStudio/pi32/bin
CC    := clang.exe
CXX   := clang.exe
LD    := pi32v2-lto-wrapper.exe
AR    := pi32v2-lto-ar.exe
MKDIR := mkdir_win -p
RM    := rm -rf

SYS_LIB_DIR :=C:/byle/ByleStudio/pi32/pi32v2-lib/r3
SYS_INC_DIR :=C:/byle/ByleStudio/pi32/pi32v2-include
EXT_CFLAGS  := # Windows 下不需要 -D__SHELL__
export PATH:=$(TOOL_DIR);$(PATH)

## 后处理脚本
FIXBAT          := byletools\compiler_tools\fixbat.exe # 用于处理 utf8->gbk 编码问题
POST_SCRIPT     := byletools\download_byle.bat
RUN_POST_SCRIPT := $(POST_SCRIPT)
else
# Linux 下工具链位置
TOOL_DIR := /opt/byle/ByleStudio/pi32v2/bin
CC    := clang
CXX   := clang++
LD    := lto-wrapper
AR    := lto-ar
MKDIR := mkdir -p
RM    := rm -rf
export OBJDUMP := $(TOOL_DIR)/objdump
export OBJCOPY := $(TOOL_DIR)/objcopy
export OBJSIZEDUMP := $(TOOL_DIR)/objsizedump

SYS_LIB_DIR := $(TOOL_DIR)/../lib/r3
SYS_INC_DIR := $(TOOL_DIR)/../include
EXT_CFLAGS  := -D__SHELL__ # Linux 下需要这个保证正确处理 download.c
export PATH:=$(TOOL_DIR):$(PATH)

## 后处理脚本
FIXBAT          := touch # Linux下不需要处理 bat 编码问题
POST_SCRIPT     := byletools/download_byle.sh
RUN_POST_SCRIPT := bash $(POST_SCRIPT)
endif

CC  := $(TOOL_DIR)/$(CC)
CXX := $(TOOL_DIR)/$(CXX)
LD  := $(TOOL_DIR)/$(LD)
AR  := $(TOOL_DIR)/$(AR)
# 输出文件设置
OUT_ELF   := byletools/out.bin
OBJ_FILE  := $(OUT_ELF).objs.txt
# 编译路径设置
BUILD_DIR := objs

# 编译参数设置
CFLAGS := \
	-target pi32v2 \
	-mcpu=r3 \
	-integrated-as \
	-flto \
	-flto \
	-Wundef \
	-w \
	-g \
	-Wuninitialized \
	-Wno-invalid-noreturn \
	-fno-common \
	-integrated-as \
	-Oz \
	-fallow-pointer-null \
	-fprefer-gnu-section \
	-Wno-shift-negative-value \
	-fms-extensions \


# C++额外的编译参数
CXXFLAGS :=


# 宏定义
DEFINES := \
	-DSUPPORT_MS_EXTENSIONS \
	-DCONFIG_CPU_BL8 \
	-DCONFIG_PRINT_IN_MASK \
	-DCONFIG_RELEASE_ENABLE \
	-DCONFIG_EQ_SUPPORT_ASYNC \
	-DCONFIG_FREE_RTOS_ENABLE \
	-DSUPPORT_BLUETOOTH_PROFILE_RELEASE \
	-DCONFIG_SOUNDBOX \
	-DEVENT_HANDLER_NUM_CONFIG=2 \
	-DEVENT_TOUCH_ENABLE_CONFIG=0 \
	-DEVENT_POOL_SIZE_CONFIG=256 \
	-DCONFIG_EVENT_KEY_MAP_ENABLE=0 \
	-DTIMER_POOL_NUM_CONFIG=15 \
	-DAPP_ASYNC_POOL_NUM_CONFIG=0 \
	-DVFS_ENABLE=1 \
	-DUSE_SDFILE_NEW=1 \
	-DSDFILE_STORAGE=1 \
	-DVFS_FILE_POOL_NUM_CONFIG=1 \
	-DFS_VERSION=0x020001 \
	-DFATFS_VERSION=0x020101 \
	-DSDFILE_VERSION=0x020000 \
	-DVM_MAX_SIZE_CONFIG=64*1024 \
	-DVM_ITEM_MAX_NUM=256 \
	-DCONFIG_TWS_ENABLE \
	-DCONFIG_SOUNDBOX_CASE_ENABLE \
	-DCONFIG_LITE_AEC_ENABLE=0 \
	-DAUDIO_REC_POOL_NUM=1 \
	-DAUDIO_DEC_POOL_NUM=3 \
	-DAUDIO_LOCAL_DEC_USE_MALLOC \
	-DCONFIG_TONE_LOCK_BY_BT_TIME \
	-DCONFIG_LMP_CONN_SUSPEND_ENABLE \
	-DCONFIG_BTCTRLER_TASK_DEL_ENABLE \
	-DCONFIG_LINK_DISTURB_SCAN_ENABLE=0 \
	-DCONFIG_UPDATA_ENABLE \
	-DCONFIG_OTA_UPDATA_ENABLE \
	-DCONFIG_ITEM_FORMAT_VM \
	-DCONFIG_MMU_ENABLE \
	-DCONFIG_AEC_M=256 \
	-DCONFIG_AUDIO_ONCHIP \
	-DCONFIG_MEDIA_DEVELOP_ENABLE \
	-DCONFIG_MIXER_CYCLIC \
	-D__GCC_PI32V2__ \
	-DCONFIG_NEW_ECC_ENABLE \


DEFINES += $(EXT_CFLAGS) # 额外的一些定义

# 头文件搜索路径
INCLUDES := \
	-Iinclude_lib \
	-Iinclude_lib/driver \
	-Iinclude_lib/driver/device \
	-Iinclude_lib/driver/cpu \
	-Iinclude_lib/system \
	-Iinclude_lib/system/generic \
	-Iinclude_lib/system/device \
	-Iinclude_lib/system/fs \
	-Iinclude_lib/system/ui \
	-Iinclude_lib/btctrler \
	-Iinclude_lib/btctrler/port \
	-Iinclude_lib/update \
	-Iinclude_lib/agreement \
	-Iinclude_lib/btstack/third_party/common \
	-Iinclude_lib/btstack/third_party/rcsp \
	-Iinclude_lib/media/media_develop \
	-Iinclude_lib/media/media_develop/media \
	-Iinclude_lib/media/media_develop/media/cpu \
	-Iinclude_lib/media/media_develop/media/cpu/asm \
	-Icpu/audio_mic \
	-Iapps/soundbox/include \
	-Iapps/soundbox/include/task_manager \
	-Iapps/soundbox/include/task_manager/bt \
	-Iapps/soundbox/include/user_api \
	-Iapps/common \
	-Iapps/common/device \
	-Iapps/common/audio \
	-Iapps/common/audio/stream \
	-Iapps/common/power_manage \
	-Iapps/common/dev_manager \
	-Iapps/common/file_operate \
	-Iapps/common/music \
	-Iapps/common/include \
	-Iapps/common/config/include \
	-Iapps/soundbox/board \
	-Icpu \
	-Icpu/audio_common \
	-Icpu/audio_dec \
	-Icpu/audio_enc \
	-Icpu/audio_effect \
	-Icpu/localtws \
	-Iinclude_lib/btstack \
	-Iapps/common/usb \
	-Iapps/common/usb/device \
	-Iapps/common/usb/host \
	-Iapps/bylesdk/ble_app \
	-Iapps/bylesdk/ble_app/byle_protocol \
	-Iapps/bylesdk/ble_app/multi_demo \
	-Iapps/bylesdk/ble_app/le_client_demo \
	-Iapps/bylesdk/ble_app/trans_data_demo \
	-Iapps/bylesdk/ble_app/tuya_protocol \
	-Iapps/bylesdk/ble_app/tuya_protocol/product_test \
	-Iapps/bylesdk/ble_app/tuya_protocol/uart_common \
	-Iapps/bylesdk/ble_app/tuya_protocol/extern_components/mbedtls \
	-Iapps/bylesdk/ble_app/tuya_protocol/port \
	-Iapps/bylesdk/ble_app/tuya_protocol/sdk/include \
	-Iapps/bylesdk/ble_app/tuya_protocol/sdk/lib \
	-Iapps/bylesdk \
	-Iapps/bylesdk/byle_kws_app \
	-Iapps/bylesdk/music_led_app \
	-Iapps/bylesdk/pwm_app \
	-Iapps/bylesdk/spiled_app \
	-Iapps/bylesdk/masser_hot_app \
	-Iapps/bylesdk/fan_motor_app \
	-Iapps/bylesdk/byle_cmd_lib \
	-Iapps/bylesdk/soundbox_app \
	-Iapps/bylesdk/byle_kws_app/kwsA_source \
	-Iapps/bylesdk/uart_app \
	-Iapps/bylesdk/user_app \
	-Iapps/bylesdk/audio_app \
	-Iapps/bylesdk/swrtc_app \
	-Iapps/bylesdk/tts_app \
	-Iapps/bylesdk/mic_app \
	-Iapps/bylesdk/byle_Interface_app \
	-Iapps/bylesdk/ir_emitter \
	-Iapps/bylesdk/audio_pa_app \
	-Isrc \
	-Iapps/bylesdk/lyrics_app \
	-Iapps/soundbox/ui/led_lyric \
	-Iapps/common/ui/lcd \
	-Iapps/soundbox/ui/lcd \
	-Iapps/bylesdk/ble_app/third_party_profile \
	-Iapps/bylesdk/ble_app/btmate_protocol \
	-Iapps/bylesdk/ble_app/ai_app_protocol \
	-I$(SYS_INC_DIR) \


# 需要编译的 .c 文件
c_SRC_FILES := \
	apps/bylesdk/audio_app/byle_audio_dec.c \
	apps/bylesdk/audio_pa_app/byle_audio_pa.c \
	apps/bylesdk/ble_app/ai_app_protocol/3th_profile_api.c \
	apps/bylesdk/ble_app/ai_app_protocol/app_protocol_api.c \
	apps/bylesdk/ble_app/ai_app_protocol/app_protocol_common.c \
	apps/bylesdk/ble_app/ai_app_protocol/app_protocol_deal.c \
	apps/bylesdk/ble_app/ai_app_protocol/app_protocol_dma.c \
	apps/bylesdk/ble_app/ai_app_protocol/app_protocol_gma.c \
	apps/bylesdk/ble_app/ai_app_protocol/app_protocol_mma.c \
	apps/bylesdk/ble_app/ai_app_protocol/app_protocol_ota.c \
	apps/bylesdk/ble_app/ai_app_protocol/app_protocol_tme.c \
	apps/bylesdk/ble_app/ai_app_protocol/custom_cfg.c \
	apps/bylesdk/ble_app/ai_app_protocol/mic_rec.c \
	apps/bylesdk/ble_app/byle_protocol/ble_app.c \
	apps/bylesdk/ble_app/byle_protocol/ble_key.c \
	apps/bylesdk/ble_app/byle_protocol/le_byle_data.c \
	apps/bylesdk/ble_app/byle_protocol/le_client_adv_key.c \
	apps/bylesdk/ble_app/byle_protocol/le_byle_multi_client.c \
	apps/bylesdk/ble_app/byle_protocol/le_byle_multi_trans.c \
	apps/bylesdk/ble_app/le_client_demo/le_client_demo.c \
	apps/bylesdk/ble_app/multi_demo/le_multi_client.c \
	apps/bylesdk/ble_app/multi_demo/le_multi_common.c \
	apps/bylesdk/ble_app/multi_demo/le_multi_trans.c \
	apps/bylesdk/ble_app/trans_data_demo/le_trans_data.c \
	apps/bylesdk/ble_app/trans_data_demo/spp_trans_data.c \
	apps/bylesdk/ble_app/trans_data_demo/trans_data_demo.c \
	apps/bylesdk/ble_app/tuya_protocol/extern_components/mbedtls/aes.c \
	apps/bylesdk/ble_app/tuya_protocol/extern_components/mbedtls/ccm.c \
	apps/bylesdk/ble_app/tuya_protocol/extern_components/mbedtls/hmac.c \
	apps/bylesdk/ble_app/tuya_protocol/extern_components/mbedtls/md5.c \
	apps/bylesdk/ble_app/tuya_protocol/extern_components/mbedtls/sha1.c \
	apps/bylesdk/ble_app/tuya_protocol/extern_components/mbedtls/sha256.c \
	apps/bylesdk/ble_app/tuya_protocol/port/tuya_ble_port.c \
	apps/bylesdk/ble_app/tuya_protocol/port/tuya_ble_port_AD697x.c \
	apps/bylesdk/ble_app/tuya_protocol/port/tuya_ble_port_peripheral.c \
	apps/bylesdk/ble_app/tuya_protocol/product_test/tuya_ble_app_production_test.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_api.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_bulk_data.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_data_handler.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_event.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_event_handler.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_event_handler_weak.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_feature_weather.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_gatt_send_queue.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_heap.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_main.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_mem.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_mutli_tsf_protocol.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_queue.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_storage.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_unix_time.c \
	apps/bylesdk/ble_app/tuya_protocol/sdk/src/tuya_ble_utils.c \
	apps/bylesdk/ble_app/tuya_protocol/tuya_ble_app_demo.c \
	apps/bylesdk/ble_app/tuya_protocol/tuya_demo.c \
	apps/bylesdk/ble_app/tuya_protocol/tuya_ota.c \
	apps/bylesdk/ble_app/tuya_protocol/tuya_usertask.c \
	apps/bylesdk/ble_app/tuya_protocol/uart_common/tuya_ble_app_uart_common_handler.c \
	apps/bylesdk/masser_hot_app/masser_hot.c \
	apps/bylesdk/byle_Interface_app/byle_Interface.c \
	apps/bylesdk/byle_cmd_lib/byle_cmd_lib.c \
	apps/bylesdk/byle_kws_app/byle_AEC.c \
	apps/bylesdk/byle_kws_app/byle_cmd_kws.c \
	apps/bylesdk/byle_kws_app/byle_kws_app.c \
	apps/bylesdk/byle_kws_app/byle_kws_switch_io.c \
	apps/bylesdk/byle_kws_app/byle_kws_tone_player.c \
	apps/bylesdk/fan_motor_app/ACM6753.c \
	apps/bylesdk/fan_motor_app/fan_motor.c \
	apps/bylesdk/ir_emitter/ir_emitter.c \
	apps/bylesdk/lyrics_app/le_quanmin_data.c \
	apps/bylesdk/lyrics_app/led_p08.c \
	apps/bylesdk/lyrics_app/lyric_quanmin.c \
	apps/bylesdk/lyrics_app/lyrics_app.c \
	apps/bylesdk/lyrics_app/lyrics_uart_dev.c \
	apps/bylesdk/music_led_app/Music_led.c \
	apps/bylesdk/music_led_app/wy_led.c \
	apps/bylesdk/pwm_app/user_pwm.c \
	apps/bylesdk/soundbox_app/browser.c \
	apps/bylesdk/soundbox_app/soundbox_app.c \
	apps/bylesdk/spiled_app/spi_rgbled.c \
	apps/bylesdk/swrtc_app/sw_rtc.c \
	apps/bylesdk/tts_app/byle_tts.c \
	apps/bylesdk/uart_app/byle_uart_api.c \
	apps/bylesdk/uart_app/uart_app.c \
	apps/bylesdk/user_app/beep.c \
	apps/bylesdk/user_app/byle_user_gpio.c \
	apps/bylesdk/user_app/user_app.c \
	apps/common/audio/audio_digital_vol.c \
	apps/common/audio/audio_utils.c \
	apps/common/audio/decode/audio_key_tone.c \
	apps/common/audio/decode/decode.c \
	apps/common/audio/encode/encode_write_file.c \
	apps/common/audio/sine_make.c \
	apps/common/audio/stream/stream_entry.c \
	apps/common/audio/stream/stream_src.c \
	apps/common/audio/stream/stream_sync.c \
	apps/common/audio/uartPcmSender.c \
	apps/common/bt_common/bt_test_api.c \
	apps/common/config/app_config.c \
	apps/common/config/bt_profile_config.c \
	apps/common/config/ci_transport_uart.c \
	apps/common/debug/debug.c \
	apps/common/debug/debug_lite.c \
	apps/common/dev_manager/dev_manager.c \
	apps/common/dev_manager/dev_reg.c \
	apps/common/dev_manager/dev_update.c \
	apps/common/device/bmp280/bmp280.c \
	apps/common/device/detection.c \
	apps/common/device/fm/bk1080/Bk1080.c \
	apps/common/device/fm/fm_inside/fm_inside.c \
	apps/common/device/fm/fm_manage.c \
	apps/common/device/fm/qn8035/QN8035.c \
	apps/common/device/fm/rda5807/RDA5807.c \
	apps/common/device/fm_emitter/ac3433/ac3433.c \
	apps/common/device/fm_emitter/fm_emitter_manage.c \
	apps/common/device/fm_emitter/fm_inside/fm_emitter_inside.c \
	apps/common/device/fm_emitter/qn8007/qn8007.c \
	apps/common/device/fm_emitter/qn8027/qn8027.c \
	apps/common/device/gSensor/SC7A20.c \
	apps/common/device/gSensor/da230.c \
	apps/common/device/gSensor/gSensor_manage.c \
	apps/common/device/gps/atk1218_bd.c \
	apps/common/device/max30102/algorithm.c \
	apps/common/device/max30102/max30102.c \
	apps/common/device/nandflash/nandflash.c \
	apps/common/device/norflash/norflash.c \
	apps/common/fat_nor/cfg_private.c \
	apps/common/fat_nor/nor_fs.c \
	apps/common/fat_nor/phone_rec_fs.c \
	apps/common/fat_nor/virfat_flash.c \
	apps/common/file_operate/file_api.c \
	apps/common/file_operate/file_bs_deal.c \
	apps/common/file_operate/file_manager.c \
	apps/common/hid/hid_user.c \
	apps/common/iap/iAP_des.c \
	apps/common/iap/iAP_device.c \
	apps/common/iap/iAP_iic.c \
	apps/common/key/adkey.c \
	apps/common/key/adkey_rtcvdd.c \
	apps/common/key/iokey.c \
	apps/common/key/irkey.c \
	apps/common/key/key_driver.c \
	apps/common/key/key_table/adkey_table.c \
	apps/common/key/key_table/iokey_table.c \
	apps/common/key/key_table/irkey_table.c \
	apps/common/key/key_table/rdec_key_table.c \
	apps/common/key/rdec_key.c \
	apps/common/key/slidekey.c \
	apps/common/music/breakpoint.c \
	apps/common/music/general_player.c \
	apps/common/music/music_decrypt.c \
	apps/common/music/music_id3.c \
	apps/common/music/music_player.c \
	apps/common/rec_nor/nor_interface.c \
	apps/common/rec_nor/nor_rec_fs.c \
	apps/common/ui/lcd/lcd_ui_api.c \
	apps/common/ui/lcd_simple/lcd_simple_api.c \
	apps/common/ui/lcd_simple/ui.c \
	apps/common/ui/lcd_simple/ui_mainmenu.c \
	apps/common/ui/led7/led7_ui_api.c \
	apps/common/ui/led_lyric/lyric_ui_api.c \
	apps/common/update/norflash_ufw_update.c \
	apps/common/update/norflash_update.c \
	apps/common/update/testbox_update.c \
	apps/common/update/uart_update.c \
	apps/common/update/uart_update_master.c \
	apps/common/update/update.c \
	apps/common/update/update_tws_new.c \
	apps/common/usb/device/cdc.c \
	apps/common/usb/device/descriptor.c \
	apps/common/usb/device/hid.c \
	apps/common/usb/device/msd.c \
	apps/common/usb/device/msd_upgrade.c \
	apps/common/usb/device/task_pc.c \
	apps/common/usb/device/uac1.c \
	apps/common/usb/device/uac_stream.c \
	apps/common/usb/device/usb_device.c \
	apps/common/usb/device/user_setup.c \
	apps/common/usb/host/adb.c \
	apps/common/usb/host/aoa.c \
	apps/common/usb/host/apple_mfi.c \
	apps/common/usb/host/audio.c \
	apps/common/usb/host/audio_demo.c \
	apps/common/usb/host/hid.c \
	apps/common/usb/host/usb_bulk_transfer.c \
	apps/common/usb/host/usb_ctrl_transfer.c \
	apps/common/usb/host/usb_host.c \
	apps/common/usb/host/usb_storage.c \
	apps/common/usb/usb_config.c \
	apps/common/usb/usb_host_config.c \
	apps/soundbox/aec/audio_aec.c \
	apps/soundbox/app_main.c \
	apps/soundbox/board/board_demo.c \
	apps/soundbox/common/dev_status.c \
	apps/soundbox/common/init.c \
	apps/soundbox/common/task_table.c \
	apps/soundbox/common/tone_table.c \
	apps/soundbox/common/user_cfg.c \
	apps/soundbox/font/fontinit.c \
	apps/soundbox/log_config/app_config.c \
	apps/soundbox/log_config/lib_btctrler_config.c \
	apps/soundbox/log_config/lib_btstack_config.c \
	apps/soundbox/log_config/lib_driver_config.c \
	apps/soundbox/log_config/lib_media_config.c \
	apps/soundbox/log_config/lib_system_config.c \
	apps/soundbox/log_config/lib_update_config.c \
	apps/soundbox/power_manage/app_charge.c \
	apps/soundbox/power_manage/app_chargestore.c \
	apps/soundbox/power_manage/app_power_manage.c \
	apps/soundbox/task_manager/app_common.c \
	apps/soundbox/task_manager/app_task_switch.c \
	apps/soundbox/task_manager/bt/bt.c \
	apps/soundbox/task_manager/bt/bt_ble.c \
	apps/soundbox/task_manager/bt/bt_emitter.c \
	apps/soundbox/task_manager/bt/bt_event_fun.c \
	apps/soundbox/task_manager/bt/bt_key_fun.c \
	apps/soundbox/task_manager/bt/bt_product_test.c \
	apps/soundbox/task_manager/bt/bt_switch_fun.c \
	apps/soundbox/task_manager/bt/bt_tws.c \
	apps/soundbox/task_manager/bt/bt_vartual_fast_connect.c \
	apps/soundbox/task_manager/bt/vol_sync.c \
	apps/soundbox/task_manager/fm/fm.c \
	apps/soundbox/task_manager/fm/fm_api.c \
	apps/soundbox/task_manager/fm/fm_rw.c \
	apps/soundbox/task_manager/idle/idle.c \
	apps/soundbox/task_manager/linein/linein.c \
	apps/soundbox/task_manager/linein/linein_api.c \
	apps/soundbox/task_manager/linein/linein_dev.c \
	apps/soundbox/task_manager/music/music.c \
	apps/soundbox/task_manager/pc/pc.c \
	apps/soundbox/task_manager/power_off/power_off.c \
	apps/soundbox/task_manager/power_on/power_on.c \
	apps/soundbox/task_manager/record/record.c \
	apps/soundbox/task_manager/rtc/alarm_api.c \
	apps/soundbox/task_manager/rtc/alarm_user.c \
	apps/soundbox/task_manager/rtc/rtc.c \
	apps/soundbox/task_manager/rtc/virtual_rtc.c \
	apps/soundbox/task_manager/sleep/sleep.c \
	apps/soundbox/task_manager/spdif/hdmi_cec_drv.c \
	apps/soundbox/task_manager/spdif/spdif.c \
	apps/soundbox/task_manager/task_key.c \
	apps/soundbox/ui/lcd/STYLE_02/bt_action.c \
	apps/soundbox/ui/lcd/STYLE_02/clock_action.c \
	apps/soundbox/ui/lcd/STYLE_02/file_brower.c \
	apps/soundbox/ui/lcd/STYLE_02/fm_action.c \
	apps/soundbox/ui/lcd/STYLE_02/linein_action.c \
	apps/soundbox/ui/lcd/STYLE_02/music_action.c \
	apps/soundbox/ui/lcd/STYLE_02/record_action.c \
	apps/soundbox/ui/lcd/STYLE_02/system_action.c \
	apps/soundbox/ui/lcd/lyrics_api.c \
	apps/soundbox/ui/lcd/ui_sys_param_api.c \
	apps/soundbox/ui/lcd_simple/my_demo.c \
	apps/soundbox/ui/led7/ui_bt.c \
	apps/soundbox/ui/led7/ui_common.c \
	apps/soundbox/ui/led7/ui_fm.c \
	apps/soundbox/ui/led7/ui_fm_emitter.c \
	apps/soundbox/ui/led7/ui_idle.c \
	apps/soundbox/ui/led7/ui_linein.c \
	apps/soundbox/ui/led7/ui_music.c \
	apps/soundbox/ui/led7/ui_pc.c \
	apps/soundbox/ui/led7/ui_record.c \
	apps/soundbox/ui/led7/ui_rtc.c \
	apps/soundbox/ui/led/pwm_led_api.c \
	apps/soundbox/ui/led/pwm_led_para_table.c \
	apps/soundbox/ui/led_lyric/led_lyric.c \
	apps/soundbox/ui/led_lyric/lyric_ui_bt.c \
	apps/soundbox/ui/led_lyric/lyric_ui_common.c \
	apps/soundbox/ui/led_lyric/lyric_ui_fm.c \
	apps/soundbox/ui/led_lyric/lyric_ui_idle.c \
	apps/soundbox/ui/led_lyric/lyric_ui_linein.c \
	apps/soundbox/ui/led_lyric/lyric_ui_music.c \
	apps/soundbox/ui/led_lyric/lyric_ui_pc.c \
	apps/soundbox/ui/led_lyric/lyric_ui_power_off.c \
	apps/soundbox/ui/led_lyric/lyric_ui_power_on.c \
	apps/soundbox/ui/led_lyric/lyric_ui_record.c \
	apps/soundbox/ui/led_lyric/lyric_ui_rtc.c \
	apps/soundbox/user_api/app_pwmled_api.c \
	apps/soundbox/user_api/app_record_api.c \
	apps/soundbox/user_api/app_special_play_api.c \
	apps/soundbox/user_api/app_status_api.c \
	apps/soundbox/user_api/dev_multiplex_api.c \
	apps/soundbox/user_api/product_info_api.c \
	apps/soundbox/version.c \
	cpu/adc_api.c \
	cpu/audio_common/app_audio.c \
	cpu/audio_common/audio_iis.c \
	cpu/audio_common/audio_link.c \
	cpu/audio_dec/audio_dec.c \
	cpu/audio_dec/audio_dec_bt.c \
	cpu/audio_dec/audio_dec_file.c \
	cpu/audio_dec/audio_dec_fm.c \
	cpu/audio_dec/audio_dec_linein.c \
	cpu/audio_dec/audio_dec_midi_ctrl.c \
	cpu/audio_dec/audio_dec_midi_file.c \
	cpu/audio_dec/audio_dec_pc.c \
	cpu/audio_dec/audio_dec_record.c \
	cpu/audio_dec/audio_dec_spdif.c \
	cpu/audio_dec/audio_dec_tone.c \
	cpu/audio_dec/audio_spectrum.c \
	cpu/audio_dec/audio_sync.c \
	cpu/audio_dec/audio_usb_mic.c \
	cpu/audio_dec/tone_player.c \
	cpu/audio_effect/eq_config.c \
	cpu/audio_enc/audio_adc_demo.c \
	cpu/audio_enc/audio_dongle_codec.c \
	cpu/audio_enc/audio_enc.c \
	cpu/audio_enc/audio_enc_file.c \
	cpu/audio_enc/audio_enc_recoder.c \
	cpu/audio_enc/audio_mic_codec.c \
	cpu/audio_enc/audio_recorder_mix.c \
	cpu/audio_enc/audio_sbc_codec.c \
	cpu/audio_mic/effect_cfg.c \
	cpu/audio_mic/effect_debug.c \
	cpu/audio_mic/effect_reg.c \
	cpu/audio_mic/effect_reg_echo.c \
	cpu/audio_mic/effect_reg_reverb.c \
	cpu/audio_mic/effect_tool.c \
	cpu/audio_mic/loud_speaker.c \
	cpu/audio_mic/mic_effect.c \
	cpu/audio_mic/mic_stream.c \
	cpu/charge.c \
	cpu/chargebox_hw.c \
	cpu/chargestore.c \
	cpu/clock_manager.c \
	cpu/iic_eeprom_test.c \
	cpu/iic_hw.c \
	cpu/iic_slave_test.c \
	cpu/iic_soft.c \
	cpu/irflt.c \
	cpu/led_spi.c \
	cpu/ledc_test.c \
	cpu/localtws/localtws.c \
	cpu/localtws/localtws_dec.c \
	cpu/mcpwm.c \
	cpu/overlay_code.c \
	cpu/plcnt.c \
	cpu/port_wkup.c \
	cpu/pwm_led.c \
	cpu/setup.c \
	cpu/spi.c \
	cpu/spi_test.c \
	cpu/uart_bt_product.c \
	cpu/uart_dev.c \
	cpu/uart_test.c \
	cpu/ui_driver/LED_1888/LED1888.c \
	cpu/ui_driver/interface/ui_platform.c \
	cpu/ui_driver/lcd_seg/lcd_seg3x9_driver.c \
	cpu/ui_driver/lcd_spi/lcd_drive.c \
	cpu/ui_driver/lcd_spi/spi_oled.c \
	cpu/ui_driver/led7/led7_driver.c \
	cpu/ui_driver/led7_timer.c \
	cpu/ui_driver/ui_common.c \
	src/tool_kws_gpio.c \


# 需要编译的 .S 文件
S_SRC_FILES := \
	apps/soundbox/sdk_version.z.S \


# 需要编译的 .s 文件
s_SRC_FILES :=


# 需要编译的 .cpp 文件
cpp_SRC_FILES :=


# 需要编译的 .cc 文件
cc_SRC_FILES :=


# 需要编译的 .cxx 文件
cxx_SRC_FILES :=


# 链接参数
LFLAGS := \
	-flto \
	--plugin-opt=-pi32v2-always-use-itblock=false \
	--plugin-opt=-enable-ipra=true \
	--plugin-opt=-pi32v2-merge-max-offset=4096 \
	--plugin-opt=-pi32v2-enable-simd=true \
	--plugin-opt=mcpu=r3 \
	--plugin-opt=-enable-movable-region=true \
	--plugin-opt=-movable-region-section-prefix=movable.slot. \
	--plugin-opt=-global-merge-on-const \
	--plugin-opt=-inline-threshold=10 \
	--plugin-opt=-inline-normal-into-special-section=true \
	--plugin-opt=-dont-used-symbol-list=malloc,free,sprintf,printf,puts,putchar \
	--plugin-opt=save-temps \
	--plugin-opt=-pi32v2-enable-rep-memop \
	--sort-common \
	--dont-complain-call-overflow \
	--plugin-opt=-used-symbol-file=cpu/sdk_used_list.used \
	--gc-sections \
	--start-group \
	include_lib/liba/system.a \
	include_lib/liba/cpu.a \
	include_lib/liba/ui.a \
	include_lib/liba/math.a \
	include_lib/liba/media_lib.a \
	include_lib/liba/media.a \
	include_lib/liba/ai_app.a \
	include_lib/liba/auido_enc.a \
	include_lib/liba/auido_dec.a \
	include_lib/liba/bt.a \
	include_lib/liba/auidoeffect.a \
	include_lib/liba/mic_effect.a \
	apps/bylesdk/ble_app/tuya_protocol/sdk/lib/libtuya_lib.a \
	apps/bylesdk/byle_kws_app/lib_kwsA.a \
	apps/bylesdk/byle_kws_app/lib_kwsB.a \
	apps/bylesdk/byle_kws_app/lib_byle_aec.a \
	apps/bylesdk/byle_kws_app/byle_kws_api.a \
	apps/bylesdk/lyrics_app/lib_quanmin.a \
	apps/bylesdk/lyrics_app/byle_uidot_lib.a \
	apps/bylesdk/byle_kws_app/lib_ansA.a \
	apps/bylesdk/byle_kws_app/lib_ansC.a \
	apps/bylesdk/ir_emitter/byle_ir_lib.a \
	apps/bylesdk/ir_emitter/lib_irB.a \
	apps/bylesdk/ir_emitter/lib_irA.a \
	apps/bylesdk/audio_app/bylecodeclib.a \
	apps/bylesdk/tts_app/bylettsapi.a \
	apps/bylesdk/tts_app/lib_tts.a \
	--end-group \
	-Tcpu/sdk.ld \
	-M=byletools/sdk.map \
	--plugin-opt=mcpu=r3 \
	--plugin-opt=-mattr=+fprev1 \


LIBPATHS := \
	-L$(SYS_LIB_DIR) \


LIBS := \
	$(SYS_LIB_DIR)/libm.a \
	$(SYS_LIB_DIR)/libc.a \
	$(SYS_LIB_DIR)/libm.a \
	$(SYS_LIB_DIR)/libcompiler-rt.a \



c_OBJS    := $(c_SRC_FILES:%.c=%.c.o)
S_OBJS    := $(S_SRC_FILES:%.S=%.S.o)
s_OBJS    := $(s_SRC_FILES:%.s=%.s.o)
cpp_OBJS  := $(cpp_SRC_FILES:%.cpp=%.cpp.o)
cxx_OBJS  := $(cxx_SRC_FILES:%.cxx=%.cxx.o)
cc_OBJS   := $(cc_SRC_FILES:%.cc=%.cc.o)

OBJS      := $(c_OBJS) $(S_OBJS) $(s_OBJS) $(cpp_OBJS) $(cxx_OBJS) $(cc_OBJS)
DEP_FILES := $(OBJS:%.o=%.d)


OBJS      := $(addprefix $(BUILD_DIR)/, $(OBJS))
DEP_FILES := $(addprefix $(BUILD_DIR)/, $(DEP_FILES))


VERBOSE ?= 0
ifeq ($(VERBOSE), 1)
QUITE :=
else
QUITE := @
endif

# 一些旧的 make 不支持 file 函数，需要 make 的时候指定 LINK_AT=0 make
LINK_AT ?= 1

# 表示下面的不是一个文件的名字，无论是否存在 all, clean, pre_build 这样的文件
# 还是要执行命令
# see: https://www.gnu.org/software/make/manual/html_node/Phony-Targets.html
.PHONY: all clean pre_build

# 不要使用 make 预设置的规则
# see: https://www.gnu.org/software/make/manual/html_node/Suffix-Rules.html
.SUFFIXES:

all: $(OUT_ELF)
	$(info +POST-BUILD)
	$(QUITE) $(RUN_POST_SCRIPT) out.bin

pre_build:
	$(info +PRE-BUILD)
	$(QUITE) apps\bylesdk\byle_kws_app\Byle_build_pre.bat
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -D__LD__ -E -P cpu/sdk_used_list.c -o cpu/sdk_used_list.used
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -D__LD__ -E -P cpu/sdk_ld.c -o cpu/sdk.ld
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -E -P cpu/flash_config.c -o byletools/isd_config.ini
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -D__LD__ -E -P cpu/download_byle.c -o $(POST_SCRIPT)
	$(QUITE) $(FIXBAT) $(POST_SCRIPT)

clean:
	$(QUITE) $(RM) $(OUT_ELF)
	$(QUITE) $(RM) $(BUILD_DIR)



ifeq ($(LINK_AT), 1)
$(OUT_ELF): $(OBJS)
	$(info +LINK $@)
	$(shell $(MKDIR) $(@D))
	$(file >$(OBJ_FILE), $(OBJS))
	$(QUITE) $(LD) -o $(OUT_ELF) @$(OBJ_FILE) $(LFLAGS) $(LIBPATHS) $(LIBS)
else
$(OUT_ELF): $(OBJS)
	$(info +LINK $@)
	$(shell $(MKDIR) $(@D))
	$(QUITE) $(LD) -o $(OUT_ELF) $(OBJS) $(LFLAGS) $(LIBPATHS) $(LIBS)
endif


$(BUILD_DIR)/%.c.o : %.c
	$(info +CC $<)
	@$(MKDIR) $(@D)
	@$(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -MM -MT $@ $< -o $(@:.o=.d)
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/%.S.o : %.S
	$(info +AS $<)
	@$(MKDIR) $(@D)
	@$(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -MM -MT $@ $< -o $(@:.o=.d)
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/%.s.o : %.s
	$(info +AS $<)
	@$(MKDIR) $(@D)
	@$(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -MM -MT $@ $< -o $(@:.o=.d)
	$(QUITE) $(CC) $(CFLAGS) $(DEFINES) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/%.cpp.o : %.cpp
	$(info +CXX $<)
	@$(MKDIR) $(@D)
	@$(CXX) $(CFLAGS) $(CXXFLAGS) $(DEFINES) $(INCLUDES) -MM -MT $@ $< -o $(@:.o=.d)
	$(QUITE) $(CXX) $(CXXFLAGS) $(CFLAGS) $(DEFINES) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/%.cxx.o : %.cxx
	$(info +CXX $<)
	@$(MKDIR) $(@D)
	@$(CXX) $(CFLAGS) $(CXXFLAGS) $(DEFINES) $(INCLUDES) -MM -MT $@ $< -o $(@:.o=.d)
	$(QUITE) $(CXX) $(CXXFLAGS) $(CFLAGS) $(DEFINES) $(INCLUDES) -c $< -o $@

$(BUILD_DIR)/%.cc.o : %.cc
	$(info +CXX $<)
	@$(MKDIR) $(@D)
	@$(CXX) $(CFLAGS) $(CXXFLAGS) $(DEFINES) $(INCLUDES) -MM -MT $@ $< -o $(@:.o=.d)
	$(QUITE) $(CXX) $(CXXFLAGS) $(CFLAGS) $(DEFINES) $(INCLUDES) -c $< -o $@

-include $(DEP_FILES)
