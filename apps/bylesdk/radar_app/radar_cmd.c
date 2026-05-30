#include "app_config.h"
#include "system/includes.h"
#include "cpu.h"
#include "common/app_common.h"
#include "asm/uart_dev.h"
#include "gpio.h"
#include "event.h"
#include "mmw_ctrl.h"
#include "motion_sensor_api.h"
#include "motion_sensor_manage.h"
#include "debug.h"
#include "byle_include.h"

/*雷达参数：

基础参数
感应距离：默认5m (m) 参考值2~6m
触发延迟时间：默认1秒（秒）参考值1~5秒
无人延迟时间：默认30分钟 （min）参考值至少30分钟 （建议30~60分钟）
感应灵敏度：默认中 （低 0 中1 高2）
版本信息：v1.0.0_20240801

雷达唤醒语音功能开关 ：默认 1 （1 开 0 关）
雷达唤醒语音距离 ：默认1.5m (参考值 0.8m ~2m)

说明：
距离数据精度0.1m,数据放大10倍传输（例4 m,0x28）

高级功能
分区划分 （后续考虑）
环境学习 （后续考虑增加）

*/


u16   radarCmdProcess(u16  Cmd,u8* CmdData,u8 datalen)
	{
		u16 result = BLE_PARSE_SUCCESS;
          #ifdef BYLE_LIB_CMD_UART_EN
             uartResponseCommand(Cmd,CmdData,datalen);
          #endif

		  printf("radarCmdProcess buf: %x\n",Cmd);
		printf_buf(CmdData,datalen);
	 switch(Cmd)
	 	{


		 case SLAVE_GET_RADAR_RARM:
			// ResponseCommand(SLAVE_GET_RADAR_RARM, &g_mpw_sensor_info,sizeof(mpw_sensor_info_t));
			 break;

		 case SLAVE_GET_RADAR_VERSION:

			//ResponseCommand(SLAVE_GET_RADAR_VERSION, g_mpw_sensor_info.build_version,20);
		 	break;

		 case SLAVE_SET_RADAR_RANG:

		 	break;
		 case SLAVE_SET_RADAR_FREQ:

		 	break;

		case SLAVE_SET_RADAR_VELOCITY_MM:

		   break;
		case SLAVE_SET_RADAR_VELOCITY_RESOL:

		   break;
		   case SLAVE_SET_RADAR_TRIG_DELAY_TIME:

			  break;
		   case SLAVE_SET_RADAR_NOBODY_DELAY_TIME:

			  break;

		   case SLAVE_SET_RADAR_SENSOR_SNR:

			  break;



	 	}
	return result;

	}
