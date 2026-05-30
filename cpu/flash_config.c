
#include "board_config.h"
#include "byle_cfg.h"


#define _CAT2(a,b) a ## _ ## b
#define CAT2(a,b) _CAT2(a,b)

#define _CAT3(a,b,c) a ## _ ## b ##  _  ## c
#define CAT3(a,b,c) _CAT3(a,b,c)

#define _CAT4(a,b,c,d) a ## _ ## b ##  _  ## c ## _ ## d
#define CAT4(a,b,c,d) _CAT4(a,b,c,d)

#define _NAME(a,b,c) a##C##b##9##c##X
#define NAME(a,b,c) _NAME(a,b,c)

#ifndef CONFIG_APP_OTA_ENABLE
#define CONFIG_APP_OTA_ENABLE 0
#endif
#define CONFIG_RESET_PIN                        PB01 //io pin
#define CONFIG_RESET_TIME                       0   //unit:second
#define CONFIG_RESET_LEVEL                      0	 //tigger level(0/1)

#define GENERATE_CONFIG_ITEM(key, value)	key = value
#ifndef CONFIG_DOWNLOAD_MODEL
#define CONFIG_DOWNLOAD_MODEL                   USB                   //下载模式选择，可选配置USB\SERIAL
#endif
#ifndef CONFIG_UPDATE_JUMP_TO_MASK
#define  CONFIG_UPDATE_JUMP_TO_MASK  1
#endif

#ifndef CONFIG_DEVICE_NAME
#define CONFIG_DEVICE_NAME                      JlVirtualJtagSerial   //串口通讯的设备名(配置串口通讯时使用)
#endif

#ifndef CONFIG_SERIAL_BAUD_RATE
#define CONFIG_SERIAL_BAUD_RATE                 1000000               //串口通讯的波特率(配置串口通讯时使用)
#endif

#ifndef CONFIG_SERIAL_CMD_OPT
#define CONFIG_SERIAL_CMD_OPT                   10                    //串口通讯公共配置参数(配置串口通讯时使用)
#endif

#ifndef CONFIG_SERIAL_CMD_RATE
#define CONFIG_SERIAL_CMD_RATE                  100                   //串口通讯时公共配置参数(配置串口通讯时使用)[n*10000]
#endif

#ifndef CONFIG_SERIAL_CMD_RES
#define CONFIG_SERIAL_CMD_RES                   0                     //串口通讯时公共配置参数(配置串口通讯时使用)
#endif

#ifndef CONFIG_SERIAL_INIT_BAUD_RATE
#define CONFIG_SERIAL_INIT_BAUD_RATE            9600                  //串口通信初始化时通讯的波特率(配置串口通讯时使用)
#endif

#ifndef CONFIG_LOADER_BAUD_RATE
#define CONFIG_LOADER_BAUD_RATE                 1000000               //写入loader文件时通讯的波特率(配置串口通讯时使用)
#endif

#ifndef CONFIG_LOADER_ASK_BAUD_RATE
#define CONFIG_LOADER_ASK_BAUD_RATE             1000000
#endif
#ifndef CONFIG_SERIAL_SEND_KEY
#define CONFIG_SERIAL_SEND_KEY                  YES                   //SERIAL_SEND_KEY：串口交互时数据是否需要进行加密(配置串口通讯时使用，有效值：YES)
#endif

#ifndef CONFIG_BREFORE_LOADER_WAIT_TIME
#define CONFIG_BREFORE_LOADER_WAIT_TIME         150                   //写入loader前延时时间(配置串口通讯时使用)
#endif

#ifndef CONFIG_ENTRY_ADDRESS
#define CONFIG_ENTRY_ADDRESS                    0x1e00120             //程序入口地址，一般不需要修改(跟张恺讨论过把RESERVED_OPT=0合并到一个配置项)
#endif


#ifndef CONFIG_SDK_TYPE
#define CONFIG_SDK_TYPE                         SOUNDBOX              // SOUNDBOX:音箱方案 OTHER:其他方案（比如:耳机,BLE）  SDK类型：当前仅支持音箱和非音箱两种类型
#endif

#ifndef CONFIG_SPI_DATA_WIDTH
#define CONFIG_SPI_DATA_WIDTH                   2                     //data_width[0 1 2 3 4] 3的时候uboot自动识别2或者4线
#endif

#ifndef CONFIG_SPI_CLK_DIV
#define CONFIG_SPI_CLK_DIV                      3                     //clk [0-255]
#endif

#ifndef CONFIG_USERIF_LEN
#define CONFIG_USERIF_LEN                      0
#endif
//mode:
//	  0 RD_OUTPUT,		 1 cmd 		 1 addr
//    1 RD_I/O,   		 1 cmd 		 x addr
//	  2 RD_I/O_CONTINUE] no_send_cmd x add
#ifndef CONFIG_SPI_MODE
#define CONFIG_SPI_MODE                         0
#endif
//port:
//	  0  优先选A端口  CS:PD3  CLK:PD0  D0:PD1  D1:PD2  D2:PB7  D3:PD5
//	  1  优先选B端口  CS:PA13 CLK:PD0  D0:PD1  D1:PA14 D2:PA15 D3:PD5
#ifndef CONFIG_SPI_PORT
#define CONFIG_SPI_PORT                         0
#endif

//uboot and ota.bin串口tx
#ifndef CONFIG_UBOOT_DEBUG_PIN
#define CONFIG_UBOOT_DEBUG_PIN                  PA08
#endif

//uboot and ota.bin串口波特率[EXTRA_CFG_PARAM]
#ifndef CONFIG_UBOOT_DEBUG_BAUD_RATE
#define CONFIG_UBOOT_DEBUG_BAUD_RATE            1000000
#endif


[EXTRA_CFG_PARAM]
NEW_FLASH_FS=YES;
CHIP_NAME=NAME(CHIP,NUBUMER1,NUBUMER1);
ENTRY=CONFIG_ENTRY_ADDRESS;//程序入口地址
PID=SDK_IC_TYPE;//长度16byte,示例：芯片封装_应用方向_方案名称
VID=0.01;	

RESERVED_OPT=0;//入口地址为0x1E00120需要定义该配置项

DOWNLOAD_MODEL=CONFIG_DOWNLOAD_MODEL;//
SERIAL_DEVICE_NAME=CONFIG_DEVICE_NAME;
SERIAL_BARD_RATE=CONFIG_SERIAL_BAUD_RATE;
SERIAL_CMD_OPT=10;
SERIAL_CMD_RATE=100; [n*10000]
SERIAL_CMD_RES=0;
SERIAL_INIT_BAUD_RATE=CONFIG_SERIAL_INIT_BAUD_RATE;
LOADER_BAUD_RATE=CONFIG_LOADER_BAUD_RATE;
LOADER_ASK_BAUD_RATE=CONFIG_LOADER_ASK_BAUD_RATE;
SERIAL_SEND_KEY=CONFIG_SERIAL_SEND_KEY;
BEFORE_LOADER_WAIT_TIME=CONFIG_BREFORE_LOADER_WAIT_TIME;

#ifdef AREA_ALIGN_EN
AREA_ALIGN=0x1;//强制设置为256字节对齐，下载到不支持256对齐的芯片将无法使用
#elif (TCFG_UPDATE_ENABLE==0)
SPECIAL_OPT=0;
FORCE_4K_ALIGN=YES;
#endif

[BURNER_OPTIONS]
SDK_TYPE=SOUNDBOX;   // SOUNDBOX:音箱方案 OTHER:其他方案（比如:耳机,BLE）  SDK类型：当前仅支持音箱和非音箱两种类型

// #####匹配的芯片版本,请勿随意改动 ######
[CHIP_VERSION]
SUPPORTED_LIST=B,C,D,E,F;//匹配的芯片版本



[SYS_CFG_PARAM]
SPI = CAT4(CONFIG_SPI_DATA_WIDTH, CONFIG_SPI_CLK_DIV, CONFIG_SPI_MODE, CONFIG_SPI_PORT);	//width_clk_mode_port;

#if(TCFG_CLOCK_SYS_SRC==SYS_CLOCK_INPUT_PLL_RCL)
PLL_SRC = LRC; //PLL时钟源：屏蔽或！=LRC; 默认选择晶振。 值=LRC,且用no_ota_uboot,则时钟源选LRC
#endif

#ifdef CONFIG_UBOOT_DEBUG_PIN
//UTTX = CONFIG_UBOOT_DEBUG_PIN; //uboot串口tx
//UTBD = CONFIG_UBOOT_DEBUG_BAUD_RATE; //uboot串口波特率
#endif

UTRX=PB05;//串口升级[PB00 PB05 PA05]
RESET=PB01_00_0;	//port口_长按时间_有效电平（长按时间有00、01、02、04、08三个值可选，单位为秒，当长按时间为00时，则关闭长按复位功能。）
#ifdef CONFIG_UPDATE_JUMP_TO_MASK
UPDATE_JUMP = CONFIG_UPDATE_JUMP_TO_MASK;
#endif


VLVD=4;//VDDIO_LVD挡位，0: 1.9V   1: 2.0V   2: 2.1V   3: 2.2V   4: 2.3V   5: 2.4V   6: 2.5V   7: 2.6V
EOFFSET=1; // n * 4k

//是否支持认证码 0：不支持 1：支持
#ifndef APP_AUTH_CODE
#define APP_AUTH_CODE 0
#endif
AUTH_CODE=APP_AUTH_CODE;

#ifdef CONFIG_VDDIO_LVD_LEVEL
VLVD = CONFIG_VDDIO_LVD_LEVEL; //VDDIO_LVD挡位，0: 1.8V   1: 1.9V   2: 2.0V   3: 2.1V   4: 2.2V   5: 2.3V   6: 2.4V   7: 2.5V
#endif



#ifdef CONFIG_CUSTOM_CFG1_TYPE
CONFIG_CUSTOM_CFG1_TYPE = CONFIG_CUSTOM_CFG1_VALUE;
#endif
#ifdef CONFIG_CUSTOM_CFG2_TYPE
CONFIG_CUSTOM_CFG2_TYPE = CONFIG_CUSTOM_CFG2_VALUE;
#endif
#ifdef CONFIG_CUSTOM_CFG3_TYPE
CONFIG_CUSTOM_CFG3_TYPE = CONFIG_CUSTOM_CFG3_VALUE;
#endif


 // ########多方算法授权文件##############################################

#ifdef byle_tnk_file
#define  byle_tnk (file=byle_tnk_file:type=0xec),
#else
#define  byle_tnk 
#endif

#ifdef kwsA_tnk_file
#define  kwsA_tnk (file=kwsA_tnk_file:type=0xec),
#else
#define  kwsA_tnk 
#endif


#ifdef kwsB_tnk_file
#define  kwsB_tnk (file=kwsA_tnk_file:type=0xec),
#else
#define  kwsB_tnk 
#endif


#ifdef irA_tnk_file
#define  irA_tnk (file=irA_tnk_file:type=0xec),
#else
#define  irA_tnk 
#endif

#ifdef AEC_tnk_file
#define  AEC_tnk (file=AEC_tnk_file:type=0xec),
#else
#define  AEC_tnk 
#endif

#if TCFG_UPDATE_ENABLE
#define  updata_tnk (file=ota.bin:type=100)
#else
#define  updata_tnk 
#endif


[FW_ADDITIONAL] 
FILE_LIST=byle_tnk kwsB_tnk kwsA_tnk irA_tnk AEC_tnk updata_tnk

//[BURNER_PASSTHROUGH_CFG]
//DOWNLOAD_ONLY_AUTHRUN=YES;



//#############################################################################################################################################

#ifndef CONFIG_VM_ADDR
#define CONFIG_VM_ADDR		0
#endif

#ifndef CONFIG_VM_LEAST_SIZE
#define CONFIG_VM_LEAST_SIZE	8K
#endif

#ifndef CONFIG_VM_OPT
#define CONFIG_VM_OPT			0
#endif

#ifndef CONFIG_BTIF_ADDR
#define CONFIG_BTIF_ADDR	AUTO
#endif

#ifndef CONFIG_BTIF_LEN
#define CONFIG_BTIF_LEN		0x1000
#endif

#ifndef CONFIG_BTIF_OPT
#define CONFIG_BTIF_OPT		1
#endif

#ifndef CONFIG_PRCT_ADDR
#define CONFIG_PRCT_ADDR	0
#endif

#ifndef CONFIG_PRCT_LEN
#define CONFIG_PRCT_LEN		CODE_LEN
#endif

#ifndef CONFIG_PRCT_OPT
#define CONFIG_PRCT_OPT		2
#endif

#ifndef CONFIG_EXIF_ADDR
#define CONFIG_EXIF_ADDR	AUTO
#endif

#ifndef CONFIG_EXIF_LEN
#define CONFIG_EXIF_LEN		0x1000
#endif

#ifndef CONFIG_EXIF_OPT
#define CONFIG_EXIF_OPT		1
#endif

#ifndef CONIFG_BURNER_INFO_SIZE
#define CONFIG_BURNER_INFO_SIZE		32
#endif


// ########flash空间使用配置区域###############################################
// #PDCTNAME:    产品名，对应此代码，用于标识产品，升级时可以选择匹配产品名
// #BOOT_FIRST:  1=代码更新后，提示APP是第一次启动；0=代码更新后，不提示
// #UPVR_CTL：   0：不允许高版本升级低版本   1：允许高版本升级低版本
// #XXXX_ADR:    区域起始地址	AUTO：由工具自动分配起始地址
// #XXXX_LEN:    区域长度		CODE_LEN：代码长度
// #XXXX_OPT:    区域操作属性
// #
// #
// #
// #操作符说明  OPT:
// #	0:  下载代码时擦除指定区域
// #	1:  下载代码时不操作指定区域
// #	2:  下载代码时给指定区域加上保护
// ############################################################################
[RESERVED_CONFIG]
BTIF_ADR=AUTO;
BTIF_LEN=CONFIG_BTIF_LEN;
BTIF_OPT=1;
//EXIF_ADR=AUTO;
//EXIF_LEN=0x1000;
//EXIF_OPT=1;

//#歌词显示使用的区域
#if(TCFG_LRC_LYRICS_ENABLE && LRC_ENABLE_SAVE_LABEL_TO_FLASH)
LRIF_ADR=AUTO;
LRIF_LEN=0x1000;
LRIF_OPT=1;
#endif


PRCT_ADR=0;
PRCT_LEN=CODE_LEN;
PRCT_OPT=2;

VM_ADR=0;
VM_LEN=CONFIG_VM_LEAST_SIZE;
VM_OPT=1;

#if  CONFIG_KWS_IF_LEN
KWSIF_ADR=KWSIF_FLASH_ADR;
KWSIF_LEN=CONFIG_KWS_IF_LEN;
KWSIF_OPT=0;
KWSIF_FILE=kws.bin;
#endif
[BURNER_CONFIG]
SIZE=32;//烧写器预留区域大小
[TOOL_CONFIG]
1TO2_MIN_VER=2.25.8;
1TO8_MIN_VER=3.1.7;



