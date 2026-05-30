// ./src/tool_power_define.h
#define TCFG_CLOCK_OSC_HZ 24000000 // 晶振频率
#define TCFG_LOWPOWER_POWER_SEL PWR_LDO15 // 电源模式
#define TCFG_LOWPOWER_OSC_TYPE OSC_TYPE_LRC // 低功耗时钟源
#define TCFG_CLOCK_MODE CLOCK_MODE_ADAPTIVE // 时钟模式
#define TCFG_LOWPOWER_VDDIOM_LEVEL VDDIOM_VOL_34V // IOVDD
#define TCFG_LOWPOWER_VDDIOW_LEVEL VDDIOM_VOL_26V // 弱IOVDD
#define CONFIG_LVD_LEVEL 2.7v // LVD档位
#define TCFG_LOWPOWER_LOWPOWER_SEL 0 // 低功耗模式
#define TCFG_POWER_ON_NEED_KEY 0 // 是否需要按按键开机配置

#define TCFG_SYS_LVD_EN 0 // 电池电量检测
#define TCFG_POWER_OFF_VOLTAGE 3320 // 关机电压(mV)
#define TCFG_POWER_WARN_VOLTAGE 3500 // 低电电压(mV)

#define TCFG_CHARGE_ENABLE 0 // 充电配置
#define TCFG_CHARGE_TRICKLE_MA 29 // 涓流电流
#define TCFG_CHARGE_MA 13 // 恒流电流
#define TCFG_CHARGE_FULL_MA 1 // 截止电流
#define TCFG_CHARGE_FULL_V 8 // 截止电压
#define TCFG_CHARGE_POWERON_ENABLE 0 // 开机充电
#define TCFG_CHARGE_OFF_POWERON_EN 0 // 拔出开机
#define TCFG_LDOIN_PULLDOWN_EN 1 // 下拉电阻开关
#define TCFG_LDOIN_PULLDOWN_LEV 3 // 下拉电阻档位
#define TCFG_LDOIN_PULLDOWN_KEEP 0 // 下拉电阻保持开关

#define TCFG_BATTERY_CURVE_ENABLE 0 // 电池曲线配置
