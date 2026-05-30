#ifndef _LYRICS_APP_H_
#define _LYRICS_APP_H_
#include <math.h>

#define APP_TEXT_LEN  150

#ifndef LED_WIDTH
#define LED_WIDTH   96 //led width
#endif
#ifndef LED_HEIGHT
#define LED_HEIGHT  12  //led height
#endif
#define LED_DISPLAY_RAM_LEN ((LED_WIDTH * LED_HEIGHT + 7) / 8)//LED_WIDTH*LED_HEIGHT/8

//ceil(x)向上取整
//floor(x)向下取整
//round(x）四舍5入


typedef struct _DISPLAY_INFO_
{
   u8  num;
   u8  dir;
   u8  first_stop_time;
   u8  roll_speed;
   u8  bright;
} DISPLAY_INFO;

typedef struct _APP_DISPLAY_INFO_
{
   u8	disp_mode;
   u8 lyric_len;
   u8 lyric_info[APP_TEXT_LEN];
   u8 ram[LED_DISPLAY_RAM_LEN];
   
} APP_DISPLAY_INFO;


typedef struct {
	
    u8 pixel_width;
    u8 pixel_height;
    u8 font_width;
    u8 font_height;
    u8 text_width;				
    u8 text_height;			


} LED_PANEL_INFO;


typedef enum {

    FONT_NO_FLIP, //不翻转
    FONT_HORIZONTAL_FLIP, //水平翻转
    FONT_VERTICAL_FLIP //竖直翻转
} DIPS_FONT_FLIP;


typedef enum {
    DISP_SPECTUM_H, //频谱    0
    DISP_SPECTUM_FH, //频谱     1
    DISP_SPECTUM_V, //频谱     2
    DISP_SPECTUM_FV, //频谱   3
    DISP_LYRICS, //歌词           4
    DISP_APP_TEXT, //app 文字 5
    DISP_APP_RAM,//app 绘画   6
    DISP_USER_UI,//   7
    DISP_MAX 
} DISP_MODE;


typedef enum {

    UI_DIPS_MODE_0,  //水平显示
    UI_DIPS_MODE_1,  //垂直显示
    UI_DIPS_MODE_2,  //水平反转显示
    UI_DIPS_MODE_3, //垂直反转显示
    UI_DIPS_MODE_4, //频谱
    UI_DIPS_MODE_5, //频谱
    UI_DIPS_MODE_6, //频谱
    UI_DIPS_MODE_7, //频谱
    UI_DIPS_MAX_MODE,  
} UI_DIPS_MODE; //顺时针旋转角度


extern  LED_PANEL_INFO  gled_panel_info;
extern  DISPLAY_INFO  gdisContrl;
extern  APP_DISPLAY_INFO  gAppdisinfo;
typedef struct  _dot_spectrum_parm {
	u8 led_width;
	u8 led_height;
	u8 dot_led_type;
	u8 disp_mode;
	u8 max_db_data;
} dot_spectrum_parm;
void lib_dot_display_spectrum(dot_spectrum_parm *parm,s16 *db_data,u16 db_num,u8 *ram_data);
u8  get_app_display_on(void);
void set_app_display_onoff(u8 flag);
void uart_display_text(u8 *text,u16 len);
u16   displayCmdProcess(u16  Cmd,u8* CmdData,u8 datalen);
 int lyrics_msg(int msg,int value);
 void set_display_spectrum(u8 on);
 void lyrics_app_init(void);
 u8  bt_lyrics_check(u8 type, u32 time, u8 *info, u16 len);
 u8  bt_lyrics_info_updata(u8 *info, u16 len);
 void dot_display_spectrum(void );
 u8  is_spectrum_display(void);
 void set_app_display_mode(u8 mode);
 u8  get_app_display_mode(void);
 void dot_show_spectrum(s16 *db_data ,u16 db_num);
 u8  is_app_disp_mode(void);
 void bt_rx_acrvp_track_state(u8 state);
 #endif

