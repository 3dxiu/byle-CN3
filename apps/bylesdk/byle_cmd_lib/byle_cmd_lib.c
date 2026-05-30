

#include "system/includes.h"

#include "app_config.h"
#include "le_trans_data.h"
#include "le/ble_api.h"

#include "ble_user.h"
#include "byle_include.h"


 OS_SEM byle_cmd_rx_sem;

extern  u8 *ble_cmd_r_buf;
extern  cbuffer_t	ble_rx_cbuffer;
u8   is_cmd_form_uart=0;
 u8  is_cmd_form_tws=0;

 int byle_cmd_tx_data(u8 *tx_buf, u16 len)
{
#ifdef BYLE_LIB_CMD_UART_EN
 if(is_cmd_form_uart)
  {
             #ifdef AEC_UATR_ENABLE
           	aec_uart_cmd_tx(tx_buf,len);
             #endif
       #if BYLE_UATR_ENABLE
		byle_uart_tx(tx_buf,len);
		#endif
		 is_cmd_form_uart=0;
	  return APP_BLE_NO_ERROR;
  }
#endif
#if TCFG_USER_TWS_ENABLE
if(is_cmd_form_tws)
 {
        byle_cmd_tws_tx(tx_buf,len);
        is_cmd_form_tws=0;
	 return APP_BLE_NO_ERROR;
 }

#endif

#if BYLE_APP_ENABLE&&(BYLE_APP_TYPE<BYLE_MAX_APP)

    u32 vaild_len = 0;
   u8 res;
   int  ble_tx_res;
       if(!user_get_ble_connect_state())
   
	   return APP_BLE_OPERATION_ERROR;
    res=ble_user_cmd_prepare(BLE_CMD_ATT_VAILD_LEN, 1, &vaild_len);
       if(res!=BLE_CMD_RET_SUCESS)
     printf("ble error=%d\n",res);
    if (len <= vaild_len) {
		
	  return user_ble_tx_data(tx_buf, len);
	
    }
	
    return APP_BLE_OPERATION_ERROR;

//#else
//  return  rcsp_user_cmd_send(tx_buf, len);
#endif

return APP_BLE_OPERATION_ERROR;

}
  void  byle_cmd_rx_data(u8 *rx_buf, u16 len)
 {
 
    os_sem_post(&byle_cmd_rx_sem);
      byle_cmd_buf_rx_data(rx_buf,len) ;
 }

 
 
#define BLE_QUEUE_SIZE  (128)
 
 
 u8 ble_data_len = 0;
 static u8 ble_rdata[BLE_QUEUE_SIZE];
 typedef struct
 {
	 u8 *buf;
	 u16 size;
	 u16 valid_len;
 } ble_rdata_t;
 
 ble_rdata_t ble_data =
 {
	 .buf = ble_rdata,
	 .size = BLE_QUEUE_SIZE,
	 .valid_len = 0,
 };
 
 /******************************************************************************/
 
 /**
  *  \brief    user_ble_app_read_cbk
  *  \note	  ble client 读回??读取本地缓存的ble数据
  *
  ******************************************************************************/
 int user_ble_app_read_cbk(uint8_t *buf)
 {
	 u16 return_ten;
	 if ( 0 == ble_data.valid_len&&buf)
		 {
		 //printf(" ble_data.valid_len=0\n");
		 return 0;
		 }
	 //printf("user_ble_app_read_cbk444444444444=\n");
	 memcpy(buf,ble_data.buf,ble_data.valid_len);
	  //   printf_buf(buf, ble_data.valid_len);
		 return_ten=ble_data.valid_len;
	  ble_data.valid_len=0;
	 return return_ten;
	 //return user_queue_pop(ble_rsp_queue, buf, 0xffff);// 所有数据全部pop到buf
 }
 
 u8 get_read_cbk_data_len(void)
 {
 
 return ble_data.valid_len;
 }

  #if TCFG_USER_TWS_ENABLE
  
void  byle_cmd_tws_tx(u8* Data,u16 len)
{
  if (tws_get_connect_state()) {
  		ble_tws_sync_data(Data, len);  
  }
}
void  byle_cmd_tws_rx(u16  Cmd,u8* CmdData,u8 datalen)
{
is_cmd_form_tws=1;
ResponseCommand(Cmd,CmdData,datalen);

}

#endif

#ifdef BYLE_LIB_CMD_UART_EN
void  byle_lib_cmd_uart_rx(u8 *rx_buf, u16 len)
{
is_cmd_form_uart=1;
byle_cmd_rx_data(rx_buf,len);

}


void set_uart_cmd_flag(void)
{
	is_cmd_form_uart=1;

}

void uartResponseCommand(u16  Cmd,u8* CmdData,u8 datalen)
{
 is_cmd_form_uart=1;
 ResponseCommand(Cmd, CmdData,datalen);

}
#endif

u16 __attribute__((weak)) user_fan_motor_data_handle(u16  Cmd,u8* CmdData,u8 datalen){return 0;}
u16 __attribute__((weak)) AudioDecodeCmdProcess(u16  Cmd,u8* CmdData,u8 datalen){return 0;}
u16 __attribute__((weak)) user_ble_fm_data_handle(u16 command, u8 *data, u8 datalen){return 0;}
u16 __attribute__((weak)) user_helloah_data_handle(u16  Cmd,u8* CmdData,u8 datalen){return 0;}
u16 __attribute__((weak))  user_projector_data_handle(u16 command, u8 *CmdData,u8 len){return 0;}
u16 __attribute__((weak))  thermalCmdProcess(u16  Cmd,u8* CmdData,u8 datalen){return 0;}
 u16 __attribute__((weak))  byle_dev_data_handle(u16  Cmd,u8* CmdData,u8 datalen){return 0;}
u16  __attribute__((weak)) user_ble_led_data_handle(u16  Cmd,u8* CmdData,u8 datalen){return 0;}
u16 __attribute__((weak)) user_ble_playctrl_data_handle(u16  command,u8* data,u8 datalen){return 0;}
u16  __attribute__((weak))   user_ble_soundbox_data_handle(u16  command,u8* data,u8 datalen){return 0;}
u16 __attribute__((weak))   byuni_data_handle(u16  Cmd,u8* CmdData,u8 datalen){return 0;}
u16 __attribute__((weak))   user_ac_data_handle(u16  Cmd,u8* CmdData,u8 datalen){return 0;}
u16 __attribute__((weak))   user_ble_clock_data_handle(u16  Cmd,u8* CmdData,u8 datalen){return 0;}
u16 __attribute__((weak))   spiLedCmdProcess(u16  Cmd,u8* CmdData,u8 datalen) {return 0;}
u16 __attribute__((weak))  user_ble_others_data_handle(u16 command, u8* data, u8 datalen)
{
	u16 ret = BLE_PARSE_SUCCESS;
	byle_new_cmd_handle(command,data,datalen);
	return	ret;
}

 void byle_cmd_lib_key_msg(int key_event, int key_vaule)
{
u8 msg_data[2];
msg_data[0]=key_event;
msg_data[1]=key_vaule;

ResponseCommand(SLAVE_USER_MSG, msg_data,2);

}
u16 byle_user_cmd_handle(u16  Cmd,u8* CmdData,u8 datalen)
{
	u16 ret = BLE_PARSE_SUCCESS;
	#ifdef BYLE_CMD_KWS
         ret=CmdkwsProcess(Cmd,CmdData,datalen);
	#endif
       #ifdef BYLE_KWS_ASR
       	   ret=kwsCmdProcess(Cmd,CmdData,datalen);
       	 #endif
       	 #ifdef KWS_AEC_EN
       	   ret=aecCmdProcess(Cmd,CmdData,datalen);
       	 #endif
	   switch(Cmd)
	   {
	    case SLAVE_USER_MSG:
	            user_send_key_vaule_msg(CmdData[0],CmdData[1]);
                    break;


	   }
          return  ret;
}

 u16 byle_new_cmd_handle(u16  Cmd,u8* CmdData,u8 datalen)
{
    u16 ret = BLE_PARSE_SUCCESS;
        #if TCFG_LRC_LYRICS_ENABLE
       ret = displayCmdProcess(Cmd,CmdData,datalen);
       #endif
#if BYLE_TTS_ENABLE
ret = bylettsCmdProcess(Cmd,CmdData,datalen);
       #endif
	   
return	ret;

}


   #ifndef BL_VER_NUMBER
 #define  BL_VER_NUMBER  2002
   #endif
 u16  set_sdk_version( u8 *buf)
{
       u16 version=BL_VER_NUMBER;
       memcpy(buf, &version, sizeof(BL_VER_NUMBER));
       return sizeof(BL_VER_NUMBER);
}



#define  OTA_HTTP  "https:xxxx/application/mywear/byle/watch/01"

 u16  set_ota_web_http( u8 *buf)
{
	char *http= OTA_HTTP;

	 memcpy(buf, http, sizeof(OTA_HTTP));
	return sizeof(OTA_HTTP);


}

void  byle_rx_circlebuffer_init(u16 len)
{

    
        u8 * ble_cmd_r_buf= malloc(len);
	ASSERT(ble_cmd_r_buf, "ble_rx_circlebuffer_init err\n");
	CmdRxQueueInit(ble_cmd_r_buf,len);






	// ble_cmd_r_buf= malloc(len);
	///ASSERT(ble_cmd_r_buf, "ble_rx_circlebuffer_init err\n");
	//cbuf_init(&(ble_rx_cbuffer), ble_cmd_r_buf, len);
}

void byle_rx_task(void)
{
	printf("ble_rx_task statt..\n");
	
         while(1)
         {
	 os_sem_pend(&byle_cmd_rx_sem, 10);
	 byle_lib_cmd_check();
         }

}
char *  get_sdk_use_id(void)
{
	char * useid=BYLE_SDK_USE_ID;

        return useid;
}

 u8 __attribute__((weak)) app_uuid(void)
{
 return 0;
}

#ifndef BYLE_BLE_PROTOCOL_VERSION
#define BYLE_BLE_PROTOCOL_VERSION 0x02
#endif

void byle_cmd_lib_int(void)
{
	printf("byle_user_int\n");
	if(strlen(BYLE_SDK_USE_ID)<2)
		{
		printf("请先申请 SDK_USE_ID 在配置里面填写，再跑sdk\n");
		}
		else
		{
     byle_cmd_lib_check_int(Byle_Authorization_file,BYLE_SDK_USE_ID);
		}

	 
#if BYLE_APP_ENABLE||defined(BYLE_LIB_CMD_UART_EN)
  set_lib_protocol_ver(BYLE_BLE_PROTOCOL_VERSION);
  os_sem_create(&byle_cmd_rx_sem, 0);
  byle_rx_circlebuffer_init(256);
  os_task_create(byle_rx_task, NULL, 31, 512, 0, "byle_rx_task");
#endif
}

