
#ifndef USER_INC_USER_PLAYER_H_
#define USER_INC_USER_PLAYER_H_

#ifdef __cplusplus
extern "C" {
#endif

//------------------------------------------------------------------------------
#ifndef USER_MIN_VOL
#define USER_MIN_VOL  10
#endif
#ifndef USER_MID_VOL
#define USER_MID_VOL  20
#endif
#ifndef USER_MAX_VOL
#define USER_MAX_VOL  30
#endif
#ifndef USER_STEP_VOL
#define USER_STEP_VOL  5
#endif

//------------------------------------------------------------------------------
int get_user_play_state(void);
int set_tone_play_state(u8 state );
int user_player_play(const char *file);
int user_play_filenum(int play_num);
int user_player_by_name(char *name);

/*******************************************************************************
 * yk :
*******************************************************************************/
/**
*@brief 指定音频名播报(在播报线程里用直接播报，语音识别、唤醒、退出用这个即可)
*@param playType 	播报类型：0-YK_PLAY_RANDOM, 1-YK_PLAY_ORDER
*@param fileName 	音频名，如：“101”，“103,104”
*/
int user_play_direct(int playType, char *name);

/**
*@brief 指定音频名播报(发消息到播报线程播报，可在其他线程使用)
*@param playType 	播报类型：0-YK_PLAY_RANDOM, 1-YK_PLAY_ORDER
*@param fileName 	音频名，如：“101”，“103,104”
*/
int user_play_file(u8 playType, char *fileName);

/**
*@brief 指定音频id播报(发消息到播报线程播报，可在其他线程使用)
*/
int user_play_id(u16 fileId);

/*******************************************************************************
 * yk :
*******************************************************************************/
/**
*@brief 设置音量
*/
int user_player_set_volume(u8 volume);

/**
 *@brief 设置最小音量
 */
int user_player_set_volume_min(void);

/**
 *@brief 设置最大音量
 */
int user_player_set_volume_max(void);

/**
 *@brief 设置中等音量
 */
int user_player_set_volume_mid(void);

/**
 *@brief 增加音量
 */
int user_player_set_volume_up(void);

/**
 *@brief 减小音量
 */
int user_player_set_volume_down(void);

#ifdef __cplusplus
}
#endif
#endif
