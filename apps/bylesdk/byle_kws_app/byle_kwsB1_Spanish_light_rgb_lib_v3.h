#ifndef __LIBKWS_UTILS_H__
#define __LIBKWS_UTILS_H__

#define BYLE_ASR_TIMEOUT           15    //ASR timeout Xs

#define MIC_ARRY_TYPE_LINER   0
#define MIC_ARRY_TYPE_CIRCLE  1
#define ACOUSTIC_MODEL_FIELD_NEAR 0
#define ACOUSTIC_MODEL_FIELD_FAR  1
#ifndef KWS_WAKEUP_SCORE_THRED
#define KWS_WAKEUP_SCORE_THRED    (1.86)
#endif
#define KWS_SLEEP_SCORE_THRED    (-0.6)
#ifndef KWS_CMD_SCORE_THRED
#define KWS_CMD_SCORE_THRED       (4.75)
#endif
#define KWS_HASHTABLE_SIZE        (52)

/*---MIC config---*/
#define ACOUSTIC_MODEL_FIELD  ACOUSTIC_MODEL_FIELD_FAR
#define MIC_ARRY_NUM          1

#define LOCAL_TONE_MAX_VOLUME      "[101]"
#define LOCAL_TONE_MIN_VOLUME      "[102]"
#define DEFAULT_PCM_WAKEUP        "[103, 104, 105]"
#define DEFAULT_PCM_ASR_TIMEOUT   "[106]"
#define DEFAULT_PCM_SLEEP         "[106]"
#define DEFAULT_PCM_WELCOME       "[1]"


enum {
	         eCMD_wakeup_uni,//sofía//
                eCMD_default_open,//prende la luz  //开灯: open the light 
		eCMD_open1,//regres 	//我回来了: I’m back home
		eCMD_default_close,//apaga la luz	//关灯: close the light
        eCMD_close1,//me voy  //我出去了: I’m leaving
		eCMD_changecolor,//cambia de color//变颜色: change the light
		eCMD_brightthelight,//más brillo//亮一点: brighten the light 
		eCMD_dimthelight,//menos brillo   //暗一点: dim the light 
		eCMD_MaximumBright,//brillo máximo //调到最亮: maximum brightness
		eCMD_MinimumBrightn,//brillo mínimo //调到最亮: maximum brightness 
		eCMD_red,//luz roja    // 红灯: red light
		eCMD_green,//luz verde	//	绿灯: green light
		eCMD_blue,//luz azul  //蓝灯: blue light
		eCMD_cyan,//  luz cian	//	青灯: cyan light
		eCMD_yellow,//luz amarilla //  黄灯: yellow light
		eCMD_purple,//luz morada//紫灯: purple light 
		eCMD_white,//luz blanca //白灯: white light 
		eCMD_pink,//luz rosa	 //粉 红灯: red light
		eCMD_purple1,//luz lila 	  //淡紫色 : red light


	  eCMD_musicmode,
	  eCMD_changemode,
	  eCMD_ColorfulMode,
	  eCMD_Breathingmode,
	  eCMD_setlight,
	  eCMD_coolmode,
	  eCMD_warmmode,
	  eCMD_sunmode,
	  eCMD_nightlight,
	  eCMD_sleep30s,
	  eCMD_sleep10min,
	  eCMD_sleep30min,
	  eCMD_cancelsleepoff,
	eCMD_setcolor,

};


#define NLU_CONTENT_SIZE 20//7				//BZ
#define NLU_CONTENT_MAP_SIZE 8



#define SET_TIME_OUT   15 //s
#define USER_open0  eCMD_open1


//#define  EN_SCORE_THRED_FOR_EVERY_CMD

static const float  g_nlu_score_thred[]= {
               	KWS_CMD_SCORE_THRED,//			   eCMD_default_open,
		KWS_CMD_SCORE_THRED,//			   eCMD_default_close,
		KWS_CMD_SCORE_THRED,//		            eCMD_dimthelight,
		KWS_CMD_SCORE_THRED,//			   eCMD_brightthelight,
		KWS_CMD_SCORE_THRED,//			   eCMD_MaximumBright,
		KWS_CMD_SCORE_THRED,//			   eCMD_MinimumBrightn,
	


};



static const char* g_nlu_content_str_byle[][2] = {
 [eCMD_default_open] = {"default_open", "[]"},
 [eCMD_default_close] = {"default_close", "[]"},
  [eCMD_brightthelight] = {"brightthelight", "[]"},
  [eCMD_dimthelight] = {"dimthelight", "[]"},
  [eCMD_MaximumBright] = {"MaximumBright", "[]"},
  [eCMD_MinimumBrightn] = {"MinimumBrightn", "[]"},

};



/*
//西班牙语：
sofa//唤醒词
luz cian  //  青灯: cyan light
brillo mínimo //调到最亮: maximum brightness 
me voy  //我出去了: I’m leaving
más brillo//亮一点: brighten the light 
luz rosa     //粉 红灯: red light
luz lila       //淡紫色 : red light
luz azul  //蓝灯: blue light
luz roja    // 红灯: red light
luz verde  //  绿灯: green light
brillo máximo //调到最亮: maximum brightness
luz amarilla //  黄灯: yellow light
regres     //我回来了: I’m back home
menos brillo   //暗一点: dim the light 
apaga la luz   //关灯: close the light
prende la luz  //开灯: open the light 
cambia de color//变颜色: change the light
luz blanca //白灯: white light 
luz morada//紫灯: purple light 

RGB  夜灯:
sofa// 唤醒词

开灯: open the light                        prende la luz
关灯: close the light                        apaga la luz
变颜色: change the light              cambia de color
亮一点: brighten the light             más brillo
暗一点: dim the light                     menos brillo 
红灯: red light                                 luz roja
绿灯: green light                             luz verde
蓝灯: blue light                                luz azul
青灯: cyan light                                luz cian
黄灯: yellow light                             luz amarilla
紫灯: purple light                             luz morada
白灯: white light                               luz blanca
调到最亮: maximum brightness    brillo máximo
调到最暗: minimum brightness     brillo minimo
我回来了: I’m back home         regresé
我出去了: I’m leaving              me voy
我睡觉了: I’m going to sleep    Me voy a dormir // me voy a acostar



圈灯WY :
sofa// 唤醒词

开灯: open the light                        prende la luz
关灯: close the light                        apaga la luz
变颜色: change the light              cambia de color
亮一点: brighten the light             más brillo
暗一点: dim the light                     menos brillo 
黄灯: yellow light                             luz amarilla
白灯: white light                               luz blanca
调到最亮: maximum brightness    brillo máximo
调到最暗: minimum brightness     brillo minimo
我回来了: I’m back home         regresé
我出去了: I’m leaving              me voy
我睡觉了: I’m going to sleep    Me voy a dormir // me voy a acostar

*/
	

static const u16 Byle_kws_msg_table[]=
	{


KEY_NULL,//wakeup_uni=sofa//
MSG_LED_USB_NIGHT_ON,// 开灯: open the light                        prende la luz	
MSG_LED_USB_NIGHT_ON,//我回来了: I’m back home         regresé
MSG_LED_OFF,//关灯: close the light                        apaga la luz
MSG_LED_OFF,//我出去了: I’m leaving              me voy
MSG_LED_COLOR_DISP_MODE_SEL_NO_WY,//变颜色: change the light              cambia de color
MSG_LED_VOICE_BRIGHT_UP,//亮一点: brighten the light             más brillo
MSG_LED_VOICE_BRIGHT_DOWM,//暗一点: dim the light                     menos brillo
MSG_LED_MAX_BRIGHT,//调到最亮: maximum brightness    brillo máximo
MSG_LED_MIN_BRIGHT,//调到最暗: minimum brightness     brillo minimo
MSG_LED_REG,//红灯: red light                                 luz roja
MSG_LED_GREEG,//绿灯: green light                             luz verde
MSG_LED_BLUE,//蓝灯: blue light                                luz azul
MSG_LED_cyan,//青灯: cyan light                                luz cian
MSG_LED_YELLOW,//黄灯: yellow light                             luz amarilla
MSG_LED_PURPLE,//紫灯: purple light                             luz morada 
MSG_LED_WHITE,//白灯: white light                               luz blanca
MSG_LED_PINK,////							粉红灯				luz rosa
MSG_LED_BLUE3,////									谈紫色灯   luz lila 
MSG_LED_OFF,//	我睡觉了: I’m going to sleep    Me voy a dormir // me voy a acostar		//BZ 无	
// KEY_NULL,//// poower on  & exit	
// KEY_NULL,///poower on  & exit

	 
	};


static const u16 music_led_wy_msg_table[]=
	{


KEY_NULL,//wakeup_uni=sofa//
MSG_LED_USB_NIGHT_ON,// 开灯: open the light                        prende la luz	
MSG_LED_USB_NIGHT_ON,//我回来了: I’m back home         regresé
MSG_LED_OFF,//关灯: close the light                        apaga la luz
MSG_LED_OFF,//我出去了: I’m leaving              me voy
MSG_LED_VOICE_COLOR_TEMP,//MSG_LED_COLOR_DISP_MODE_SEL_NO_WY,//变颜色: change the light              cambia de color
MSG_LED_VOICE_BRIGHT_UP,//亮一点: brighten the light             más brillo
MSG_LED_VOICE_BRIGHT_DOWM,//暗一点: dim the light                     menos brillo
MSG_LED_MAX_BRIGHT,//调到最亮: maximum brightness    brillo máximo
MSG_LED_MIN_BRIGHT,//调到最暗: minimum brightness     brillo minimo
KEY_NULL,//MSG_LED_REG,//红灯: red light                                 luz roja
KEY_NULL,//MSG_LED_GREEG,//绿灯: green light                             luz verde
KEY_NULL,//MSG_LED_BLUE,//蓝灯: blue light                                luz azul
KEY_NULL,//MSG_LED_cyan,//青灯: cyan light                                luz cian
KEY_NULL,//MSG_LED_YELLOW,//黄灯: yellow light                             luz amarilla
KEY_NULL,//MSG_LED_PURPLE,//紫灯: purple light                             luz morada 
KEY_NULL,//MSG_LED_WHITE,//白灯: white light                               luz blanca
KEY_NULL,//MSG_LED_PINK,////							粉红灯				luz rosa
KEY_NULL,//MSG_LED_BLUE3,////									谈紫色灯   luz lila 
MSG_LED_OFF,//	我睡觉了: I’m going to sleep    Me voy a dormir // me voy a acostar		//BZ 无	
// KEY_NULL,//// poower on  & exit	
// KEY_NULL,///poower on  & exit	
	
			
	};



typedef struct tone_map_s {
	uint16_t idx;
	uint16_t name;
} tone_map_t;

enum {
   BYLE_KWS_IDEX_TONE_NUM_101,
  BYLE_KWS_IDEX_TONE_NUM_102,
   BYLE_KWS_IDEX_TONE_NUM_103,
   BYLE_KWS_IDEX_TONE_NUM_104,

	
   BYLE_KWS_IDEX_TONE_NONE ,
};



/*
101.pcm    已是最大音量
102.pcm    已是最小音量
103.pcm    我在
104.pcm    有需要再叫我
105.pcm    欢迎使用



*/
	static const u8 tone_cmd_table[]=
	{
	0x01,// 103: 主人，您好

	
	};

static const char *const Byle_kws_tone_index[] = {

    [BYLE_KWS_IDEX_TONE_NUM_101] = SDFILE_RES_ROOT_PATH"tone/101.*",


	
};

static const tone_map_t tone_mapping[] = {
    {BYLE_KWS_IDEX_TONE_NUM_103, 103},


};


#ifdef BYLE_UATR_ENABLE 
/*
byle 默认的通讯协议
1、通信协议数据格式
[header1][header2][ID][CMD][datal][data2][checksum][BCCcheck][end]
header1:A5
header2:FA
ID:产品ID，可以自定义，暂定为 0
CMD:指令号码,语音模块对外发为0x81，语音模块接收为0x85。
data1，data2:指会内容
checksum: header1+header2+ID+CMD+datal+data2的累和
BCCcheck:header1、header2、ID、CMD、datal、data2 的异或校验
unsigned char calculate_xor_checksum( unsigned char* data, size_t length) 
{  
unsigned char checksum = 0;    
for (size_t i = 0; i < length; i++) 
{     
checksum ^= data[i];   
}    
return checksum;
}
end:结束字符,在此为FB
2、串口UART1通信:波特率9600 数据位8 无奇偶校验 停止位1


帧头(2byte)	 产品ID(1byte)"	"CMD(1byte)"	"命令词ID(2byte)"	"和校验(1byte)"	"BCC和校验(1byte)"	"帧尾(1byte)"
0xA5      0xFA	        0x00	                   0x81	             0x01  0x00  	                 0x21	                       0xDF	                            0xFB
*/
		 
#define         FRAME_DATA_LEN 9
#define         FRAME_HEAD1             0xA5
#define         FRAME_HEAD2         0xFA 
#define         FRAME_ID         0  
#define         FRAME_CMD         0x81
#define         FRAME_DATA1      0x01
#define         FRAME_DATA2       0x00
#define         FRAME_CHECK_SUM    0x21
#define         FRAME_BCCcheck    0xDF
#define         FRAME_END              0XFB


#define         FRAME_ID_OFSET    2 
#define         CMD_OFSET    3 
#define         DATA1_OFSET     4
#define         DATA2_OFSET     5
#define         CHECK_SUM_OFSET     6

#define   KWS_INDEX_CMD         0x81
#define   FAN_APP_UART_CMD 0x84
#define   TONE_UART_CMD 0X85
#define   TONE_ON_OFF_CMD 0X89
#define   VOLUME_UART_CMD 0X86
#define   BYLE_UART_SEND_USER_CMD_TABLE  FRAME_DATA_LEN
#define   UART_TX_AS_RX_CMD
#define   CMD_WAKEUP_DATA 0X81
#define  SEND_USER_CMD_POWER    NLU_CONTENT_SIZE
#define  SEND_USER_CMD_EXIT         NLU_CONTENT_SIZE+1

static const unsigned char cmd_table[][FRAME_DATA_LEN]={
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x1,0x0,0x21,0xdf,0xFB},//wakeup_uni=sofa//
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x2,0x0,0x22,0xdc,0xFB},// 开灯: open the light                        prende la luz	
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x3,0x0,0x23,0xdd,0xFB},//我回来了: I’m back home         regresé
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x4,0x0,0x24,0xda,0xFB},//关灯: close the light                        apaga la luz
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x5,0x0,0x25,0xdb,0xFB},//我出去了: I’m leaving              me voy
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x6,0x0,0x26,0xd8,0xFB},//变颜色: change the light              cambia de color
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x7,0x0,0x27,0xd9,0xFB},//亮一点: brighten the light             más brillo
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x8,0x0,0x28,0xd6,0xFB},//暗一点: dim the light                     menos brillo
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x9,0x0,0x29,0xd7,0xFB},//调到最亮: maximum brightness    brillo máximo
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0xa,0x0,0x2a,0xd4,0xFB},//调到最暗: minimum brightness     brillo minimo
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0xb,0x0,0x2b,0xd5,0xFB},//红灯: red light                                 luz roja
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0xc,0x0,0x2c,0xd2,0xFB},//绿灯: green light                             luz verde
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0xd,0x0,0x2d,0xd3,0xFB},//蓝灯: blue light                                luz azul
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0xe,0x0,0x2e,0xd0,0xFB},//青灯: cyan light                                luz cian
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0xf,0x0,0x2f,0xd1,0xFB},//黄灯: yellow light                             luz amarilla
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x10,0x0,0x30,0xce,0xFB},//紫灯: purple light                             luz morada 
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x11,0x0,0x31,0xcf,0xFB},//白灯: white light                               luz blanca
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x12,0x0,0x32,0xcc,0xFB},////							粉红灯				luz rosa
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x13,0x0,0x33,0xcd,0xFB},////									谈紫色灯   luz lila 
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x14,0x0,0x34,0xca,0xFB},//	我睡觉了: I’m going to sleep    Me voy a dormir // me voy a acostar		//BZ 无	
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x15,0x0,0x35,0xcb,0xFB},//// poower on  & exit	
{FRAME_HEAD1,FRAME_HEAD2,FRAME_ID,KWS_INDEX_CMD,0x16,0x0,0x36,0xc8,0xFB},///poower on  & exit
};
   #ifdef KWS_TONE_PASSIVE_EN
   #define KWS_TONE_PASSIVE_TABLE
   static const unsigned char need_tone_cmd_table[]={
 };
#endif
#endif




#endif

