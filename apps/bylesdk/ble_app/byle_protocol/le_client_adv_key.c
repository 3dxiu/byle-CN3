/*********************************************************************************************
    *   Filename        : le_server_module.c

    *   Description     :

    *   Author          :

    *   Email           : zh-jieli.com

    *   Last modifiled  : 2017-01-17 11:14

    *   Copyright:(c)JIELI  2011-2016  @ , All Rights Reserved.
*********************************************************************************************/

// *****************************************************************************
/* EXAMPLE_START(le_counter): LE Peripheral - Heartbeat Counter over GATT
 *
 * @text All newer operating systems provide GATT Client functionality.
 * The LE Counter examples demonstrates how to specify a minimal GATT Database
 * with a custom GATT Service and a custom Characteristic that sends periodic
 * notifications.
 */
// *****************************************************************************

#include "system/app_core.h"
#include "system/includes.h"

#include "app_config.h"
#include "app_action.h"

#include "btstack/btstack_task.h"
#include "btstack/bluetooth.h"
#include "user_cfg.h"
#include "vm.h"
#include "btcontroller_modules.h"
#include "bt_common.h"

#include "le_common.h"
#include "ble_user.h"

#include "byle_include.h"

#if ADV_BLE_KEY_ENABLE

#define SUPPORT_TEST_BOX_BLE_MASTER_TEST_EN	1
#define SHOW_RX_DATA_RATE           0
#define EXT_ADV_MODE_EN             0

#if LE_DEBUG_PRINT_EN
/* #define log_info            printf */
#define log_info(x, ...)    printf("[LE_CLIENT_key]" x " ", ## __VA_ARGS__)
#define log_info_hexdump    put_buf
#else
#define log_info(...)
#define log_info_hexdump(...)
#endif


//搜索类型
#define SET_SCAN_TYPE       SCAN_ACTIVE
//搜索 周期大小
#define SET_SCAN_INTERVAL   16 //15 //(unit:0.625ms)         //BZ  FR902_UART_69D   
//搜索 窗口大小
#define SET_SCAN_WINDOW     16 //(unit:0.625ms)


//----------------------------------------------------------------------------
static u8 scan_ctrl_en;
static u8 ble_work_state = 0;



static int bt_ble_scan_enable(void *priv, u32 en);
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
//----------------------------------------------------------------------------


static const struct conn_update_param_t connection_param_table[] = {
    {16, 24, 0, 600},//11
    {12, 28, 0, 600},//3.7
    {8,  20, 0, 600},
    {50, 60, 0, 600},
};

static u8 send_param_index = 3;



//------------------------------------------------------------
static void set_ble_work_state(ble_state_e state)
{
    if (state != ble_work_state) {
        log_info("ble_client_work_st:%x->%x\n", ble_work_state, state);
        ble_work_state = state;
        //if (app_ble_state_callback) {
           // app_ble_state_callback((void *)channel_priv, state);
        //}
    }
}
//------------------------------------------------------------
static ble_state_e get_ble_work_state(void)
{
    return ble_work_state;
}





//扫描数设置
static void scanning_setup_init(void)
{
    ble_op_set_scan_param(SET_SCAN_TYPE, SET_SCAN_INTERVAL, SET_SCAN_WINDOW);
}

static int bt_ble_scan_enable(void *priv, u32 en)
{
    ble_state_e next_state, cur_state;

    if (!scan_ctrl_en) {
        return 	APP_BLE_OPERATION_ERROR;
    }

    if (en) {
        next_state = BLE_ST_SCAN;
    } else {
        next_state = BLE_ST_IDLE;
    }

    cur_state =  get_ble_work_state();
    switch (cur_state) {
    case BLE_ST_SCAN:
    case BLE_ST_IDLE:
    case BLE_ST_INIT_OK:
    case BLE_ST_NULL:
    case BLE_ST_DISCONN:
    case BLE_ST_CONNECT_FAIL:
    case BLE_ST_SEND_CREATE_CONN_CANNEL:
        break;
    default:
        return APP_BLE_OPERATION_ERROR;
        break;
    }

    if (cur_state == next_state) {
        return APP_BLE_NO_ERROR;
    }


    log_info("scan_en:%d\n", en);
    set_ble_work_state(next_state);


    if (en) {
        scanning_setup_init();
    }
    ble_op_scan_enable2(en, 0);

    return APP_BLE_NO_ERROR;
}



//模块开关
void client_ble_module_enable(u8 en)
{
    log_info("mode_en:%d\n", en);
    if (en) {
        scan_ctrl_en = 1;
        bt_ble_scan_enable(0, 1);
    } else {

            bt_ble_scan_enable(0, 0);
            scan_ctrl_en = 0;
    }

}




#if BYLE_APP_ENABLE
void ble_key_en(void)
{
    log_info("ble_key_en\n");
    set_ble_work_state(BLE_ST_INIT_OK);
    client_ble_module_enable(1);

}


void ble_key_init(void)
{
 int ret=-1;



	ret= scan_ble_with_app_lib_init(Byle_Authorization_file,BYLE_SDK_USE_ID);
    if(ret==0)
    	{
		log_info("scan_ble_with_app_lib_init ok \n");

    	}
	else

		{
		log_info("scan_ble_with_app_lib_init error  \n");

		}

}

#else
//协议栈内部调用
void ble_profile_init(void)
{
 int ret=-1;

    log_info("adv key ble profile init\n");


	ret= scan_ble_lib_init(Byle_Authorization_file,BYLE_SDK_USE_ID);
    if(ret==0)
    	{
		log_info("scan_ble_lib_init ok \n");

    	}
	else

		{
		log_info("scan_ble_lib_init error  \n");

		}



}
void bt_ble_init(void)
{
    log_info("*****scan  ble_init******\n");
    set_ble_work_state(BLE_ST_INIT_OK);
    client_ble_module_enable(1);

}
void bt_ble_exit(void)
{
    log_info("***** scan ble_exit******\n");
}

//统一接口，关闭模块
void bt_ble_adv_enable(u8 enable)
{
    client_ble_module_enable(enable);
}

#endif



//----------------------------------------------------------------------------------



#endif


