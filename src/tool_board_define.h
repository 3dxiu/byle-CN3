// ./src/tool_board_define.h

#define TCFG_UART0_ENABLE 1 // 调试串口
#define TCFG_UART0_TX_PORT IO_PORT_DM // 输出IO
#define TCFG_UART0_BAUDRATE 1000000 // 波特率
#define TCFG_EXCEPTION_LOG_ENABLE 0 // 打印异常信息
#define TCFG_EXCEPTION_RESET_ENABLE 0 // 异常自动复位

#define TCFG_EFFECT_TOOL_ENABLE 0 // 在线调音
#define TCFG_TOOL_TX_PORT IO_PORTC_04 // 串口引脚TX
#define TCFG_TOOL_RX_PORT IO_PORTC_05 // 串口引脚RX
#define TCFG_COMM_TYPE TCFG_USB_COMM // 通信方式
#define IC_FLASH_SIZE FLASH_1M // flash容量
#define CONFIG_SPI_DATA_WIDTH 2 // 线数设置
#define CONFIG_VM_LEAST_SIZE 8K // VM大小(K)
#define FORMAT_VM_ENABLE 0 // 擦除VM
#define FORMAT_ALL_ENABLE 0 // 擦除flash

#define TCFG_SD0_ENABLE 0 // SD0配置
#define TCFG_SD0_DAT_MODE 1 // 线数设置
#define TCFG_SD0_DET_MODE SD_CLK_DECT // 检测方式
#define TCFG_SD0_CLK 12000000 // SD0时钟频率
#define TCFG_SD0_DET_IO NO_CONFIG_PORT // 检测IO
#define TCFG_SD0_DET_IO_LEVEL 0 // IO检测方式
#define TCFG_SD0_POWER_SEL SD_PWR_NULL // SD0卡电源
#define TCFG_SD0_PORTS 'F' // SD0端口
#define TCFG_UDISK_ENABLE 0 // U盘使能
#define TCFG_USB_SLAVE_MSD_ENABLE 0 // 读卡器使能
#define TCFG_USB_SLAVE_AUDIO_MIC_ENABLE 0 // USB麦克风使能
#define TCFG_USB_SLAVE_HID_ENABLE 0 // HID使能
#define TCFG_USB_SLAVE_AUDIO_SPK_ENABLE 0 // USB扬声器使能
#define TCHFG_SOFT_I2C_ENABLE 1 // 软件I2C使能
#define TCFG_SW_I2C0_CLK_PORT IO_PORTA_09 // 软件iic CLK脚
#define TCFG_SW_I2C0_DAT_PORT IO_PORTA_10 // 软件iic DATA脚
#define TCFG_SW_I2C0_DELAY_CNT 50 // iic 延时
#define TCHFG_HW_I2C_ENABLE 0 // 硬件I2C使能
#define TCFG_HW_I2C0_PORTS 'B' // 硬件I2C端口
#define TCFG_HW_I2C0_CLK 100000 // 硬件iic波特率

#define TCFG_HW_SPI1_ENABLE 1 // 硬件SPI1
#define TCFG_HW_SPI1_PORT 'B' // SPI1端口
#define TCFG_HW_SPI1_MODE SPI_MODE_BIDIR_1BIT // SPI1 模式
#define TCFG_HW_SPI1_ROLE SPI_ROLE_MASTER // SPI1  ROLE
#define TCFG_HW_SPI1_BAUD 24000000 // SPI1  时钟

#define TCFG_HW_SPI2_ENABLE 1 // 硬件SPI2
#define TCFG_HW_SPI2_PORT 'A' // SPI2端口
#define TCFG_HW_SPI2_MODE SPI_MODE_BIDIR_1BIT // SPI2 模式
#define TCFG_HW_SPI2_ROLE SPI_ROLE_MASTER // SPI2  ROLE
#define TCFG_HW_SPI2_BAUD 24000000 // SPI2  时钟

#define TCFG_NORFLASH_DEV_ENABLE 0 // 外挂FLASH 配置
#define TCFG_FLASH_DEV_SPI_HW_NUM 1 // SPI端口
#define TCFG_FLASH_DEV_SPI_CS_PORT IO_PORTA_10 // flash cs片选脚
#define TCFG_FLASH_DEV_SIZE 1024*1024 // flash大小
#define TCFG_VIRFAT_FLASH_ENABLE 0 // 虚拟U盘功能
#define TCFG_NOR_FAT 0 // fat功能
#define TCFG_NOR_FS 0 // fs功能
#define TCFG_NOR_REC 0 // 录音存储功能

#define TCFG_FM_INSIDE_ENABLE 1 // 内置FM配置
#define TCFG_FM_INSIDE_AGC_ENABLE 1 // 内置FM_AGC使能
#define TCFG_FM_INSIDE_AGC_LEVEL 14 // 内置FM_AGC初值
#define TCFG_FM_INSIDE_STEREO_ENABLE 0 // 内置FM立体声使能

#define TCFG_FM_OUTSIDE_ENABLE 0 // 外置FM配置
#define TCFG_FMIN_LR_CH AUDIO_LIN1_LR // FM通道配置

#define TCFG_FM_CLK_OUT_PORT 1 // undefined
#define TCFG_FM_RDA5807_ENABLE 0 // FM_RDA5807
#define TCFG_FM_BK1080_ENABLE 0 // FM_BK1080
#define TCFG_FM_QN8035_ENABLE 0 // FM_QN8035

#define TCFG_HDMI_ARC_ENABLE 0 // HDMI ARC配置
#define HDMI_IN_PORT SPDIF_IN_PORT_B // 源选择-模拟
#define HPD_DET_PORT_EN 1 // HDMI-拔插检测
#define HPD_DET_PORT IO_PORTC_06 // 检测_IO
#define TCFG_HDMI_CEC_PORT IO_PORTC_03 // HDMI-CEC
#define HDMI_IIC_SCL_PORT IO_PORTC_04 // HDMI_IIC_SCL
#define HDMI_IIC_SDA_PORT IO_PORTC_05 // HDMI_IIC_SDA

#define TCFG_OPT_ENABLE 0 // OPTIAL配置
#define OPT_IN_PORT SPDIF_IN_PORT_A // 源选择-模拟

#define TCFG_COA_ENABLE 0 // COALXIAL配置
#define COA_IN_PORT SPDIF_IN_PORT_B // 源选择-模拟
#define TCFG_LINEIN_LR_CH AUDIO_LIN0L_CH // 输入通道
#define TCFG_LINEIN_INPUT_WAY LINEIN_INPUT_WAY_ADC // 模拟/数字
#define TCFG_LINEIN_PRE_GAIN 0 // 前级增益
#define TCFG_LINEIN_DETECT_ENABLE 1 // 检测使能
#define TCFG_LINEIN_CHECK_PORT IO_PORTB_03 // 检测IO选择
#define TCFG_LINEIN_PORT_UP_ENABLE 0 // 检测IO上拉使能
#define TCFG_LINEIN_PORT_DOWN_ENABLE 0 // 检测IO下拉使能
#define TCFG_LINEIN_AD_CHANNEL -1 // 使能AD检测
#define TCFG_LINEIN_VOLTAGE 0 // AD检测时阈值

#define TCFG_IO_CFG_AT_POWER_ON 0 // 开机时IO配置
#define TCFG_POWER_ON_PORT IO_PORTB_11 // IO
#define TCFG_POWER_ON_PORT_DIR 1 // 输入输出
#define TCFG_POWER_ON_PORT_DRIVER 4 // 驱动力

#define TCFG_IO_CFG_AT_POWER_OFF 0 // 关机时IO配置
