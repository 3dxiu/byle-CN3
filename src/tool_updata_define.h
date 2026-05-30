// ./src/tool_updata_define.h

#define TCFG_UPDATE_ENABLE 0 // 升级选择
#define TCFG_TEST_BOX_ENABLE 0 // 测试盒串口升级
#define TCFG_UPDATE_UART_IO_EN 0 // 普通io串口升级
#define TCFG_UPDATE_UART_ROLE 0 // 串口升级主从机选择
#define TCFG_UART_UPDATE_TX_PIN IO_PORTA_00 // TX_IO选择
#define TCFG_UART_UPDTAE_RX_PIN IO_PORTA_01 // RX_IO选择
#define CONFIG_UPDATE_JUMP_TO_MASK 0 // 升级维持io使能
#define CONFIG_SD_LATCH_IO "PB02_PB08_PA01" // SD卡升级需要维持的IO
