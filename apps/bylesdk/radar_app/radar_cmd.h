#ifndef _RADAR_CMD_H_
#define _RADAR_CMD_H_

	typedef struct mpw_version_info_st {
		char *mpw_build_version;
		char *zephyr_build_version;
		char *bsp_build_version;
		char *mpw_build_date;
		char *mpw_build_time;
	}mpw_version_info_t, *mpw_version_info_p;

#define MMW_STATE_POWER_DOWN		0
#define MMW_STATE_ACTIVE			1
#define MMW_STATE_SLEEP				2
#define MMW_STATE_RUNNING			3

#define MMW_LOW_POWER_MODE_DISABLE		0
#define MMW_LOW_POWER_MODE_AUTO			1

#define MMW_ERR_CODE_SUCCESS			0
#define MMW_ERR_CODE_UNSUPPORT			1
#define MMW_ERR_CODE_INVALID_PARAM		2
#define MMW_ERR_CODE_NOT_READY			3
#define MMW_ERR_CODE_RUNNING			4
#define MMW_ERR_CODE_TIMEOUT			5


#define MMW_MIMO_1T1R			0
#define MMW_MIMO_1T3R			1
#define MMW_MIMO_2T3R			2

#define MMW_WORK_MODE_1DFFT		1
#define MMW_WORK_MODE_2DFFT		2


#define  SLAVE_SET_RADAR_RARM         0X2500
#define  SLAVE_GET_RADAR_RARM         0X2501

#define SLAVE_SET_RADAR_RANG 0X2502 // 感应距离：默认5m (m) 参考值2~6m
#define SLAVE_SET_RADAR_MODE 0X2503
#define SLAVE_SET_RADAR_FREQ 0X2504
#define SLAVE_SET_RADAR_VELOCITY_MM 0X2505 // 检测速度
#define SLAVE_SET_RADAR_VELOCITY_RESOL 0X2506

#define SLAVE_GET_RADAR_VERSION 0X2510			 // 版本信息：v1.0.0_20240801
#define SLAVE_SET_RADAR_TRIG_DELAY_TIME 0X2511	 // 触发延迟时间：默认1秒（秒）参考值1~5秒
#define SLAVE_SET_RADAR_NOBODY_DELAY_TIME 0X2512 // 无人延迟时间：默认30分钟 （min）参考值至少30分钟 （建议30~60分钟）
#define SLAVE_SET_RADAR_SENSOR_SNR 0X2513		 // 感应灵敏度：默认中 （低 0 中1 高2）
#define SLAVE_SET_RADAR_VOICE_SWITCH 0X2514		 // 雷达唤醒语音功能开关 ：默认 1 （1 开 0 关）
#define SLAVE_SET_RADAR_VOICE_RANGE 0X2515		 // 雷达唤醒语音距离 ：默认1.5m (参考值 0.8m ~2m)

	typedef struct
	{
		u8 rang;
		u8 tirg_delay_time;
		u8 nobody_delay_time;
		u8 snr;
		u8 radar_voice_switch;
		u8 voice_range;
	    char build_version[20];
}mpw_sensor_info_t;

mpw_sensor_info_t  g_mpw_sensor_info;

u16   radarCmdProcess(u16  Cmd,u8* CmdData,u8 datalen);
#endif 

