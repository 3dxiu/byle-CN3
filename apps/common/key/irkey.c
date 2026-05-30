#include "key_driver.h"
#include "irkey.h"
#include "gpio.h"
#include "asm/irflt.h"
#include "app_config.h"

#if TCFG_IRKEY_ENABLE

#define IR_MANU_ID	  0xef00
const u8 IRTab[] =
{
	0x00,0x01,0x02,0x03,
	0x04,0x05,0x06,0x07,
	0x08,0x09,0x0a,0x0b,
	0x0c,0x0d,0x0e,0x0f,
	0x10,0x11,0x12,0x13,
	0x14,0x15,0x16,0x17,
};  
u8 ir_get_key_value(void);
//按键驱动扫描参数列表
struct key_driver_para irkey_scan_para = {
    .scan_time 	  	  = 10,				//按键扫描频率, 单位: ms
    .last_key 		  = NO_KEY,  		//上一次get_value按键值, 初始化为NO_KEY;
    .filter_time  	  = 2,				//按键消抖延时;
    .long_time 		  = 75,  			//按键判定长按数量
    .hold_time 		  = (75 + 15),  	//按键判定HOLD数量
    .click_delay_time = 20,				//按键被抬起后等待连击延时数量
    .key_type		  = KEY_DRIVER_TYPE_IR,
    .get_value 		  = ir_get_key_value,
};



const u8 IRTabFF00[] = {
    NKEY_00, NKEY_01, NKEY_02, NKEY_03, NKEY_04, NKEY_05, NKEY_06, IR_06, IR_15, IR_08, NKEY_0A, NKEY_0B, IR_12, IR_11, NKEY_0E, NKEY_0F,
    NKEY_10, NKEY_11, NKEY_12, NKEY_13, NKEY_14, IR_07, IR_09, NKEY_17, IR_13, IR_10, NKEY_1A, NKEY_1B, IR_16, NKEY_1D, NKEY_1E, NKEY_1F,
    NKEY_20, NKEY_21, NKEY_22, NKEY_23, NKEY_24, NKEY_25, NKEY_26, NKEY_27, NKEY_28, NKEY_29, NKEY_2A, NKEY_2B, NKEY_2C, NKEY_2D, NKEY_2E, NKEY_2F,
    NKEY_30, NKEY_31, NKEY_32, NKEY_33, NKEY_34, NKEY_35, NKEY_36, NKEY_37, NKEY_38, NKEY_39, NKEY_3A, NKEY_3B, NKEY_3C, NKEY_3D, NKEY_3E, NKEY_3F,
    IR_04, NKEY_41, IR_18, IR_05, IR_03, IR_00, IR_01, IR_02, NKEY_48, NKEY_49, IR_20, NKEY_4B, NKEY_4C, NKEY_4D, NKEY_4E, NKEY_4F,
    NKEY_50, NKEY_51, IR_19, NKEY_53, NKEY_54, NKEY_55, NKEY_56, NKEY_57, NKEY_58, NKEY_59, IR_17, NKEY_5B, NKEY_5C, NKEY_5D, IR_14, NKEY_5F,
};


/*----------------------------------------------------------------------------*/
/**@brief   获取ir按键值
   @param   void
   @param   void
   @return  void
   @note    void get_irkey_value(void)
*/
/*----------------------------------------------------------------------------*/
extern IR_CODE  ir_code;
u8 irkey_switch_flag=0;
u8 ir_get_key_value(void)
{
    u8 tkey = 0xff;
    u8 i;
    u8 irdata=0;

    if (ir_code.bState != 32)
    {
        return tkey;
    }
#if 0
    printf("\nir_code.wData= %x\n",ir_code.wData);
    printf("\nir_code.wUserCode= %x\n",ir_code.wUserCode);
#endif
            irdata=(u8)ir_code.wData;

     if ((((u8*)&ir_code.wData)[0] ^ ((u8*)&ir_code.wData)[1]) == 0xff)
    {

        if (ir_code.wUserCode == IR_MANU_ID)
        {
            // tkey = IRTabFF00[(u8)ir_code.wData];
#if(IR_TYPE==IR_SHUJUN_LED||IR_TYPE==IR_SHUJUN_LED_RGB)
				if(irdata==0x52||irdata==0x1C)
				{
					irdata=0x53;
				}
				
#elif(IR_TYPE==IR_RUCH_5_PWM||IR_TYPE==IR_RUCH_ON_OFF)
				if(irdata==0x52||irdata==0x1C||irdata==0xff)
				{
					irdata=0x53;
				}
#elif(IR_TYPE==IR_MSB_05||IR_TYPE==IR_MSB_06)
		if(irdata==0x07||irdata==0x0B)
				{
					irdata=0x03;
				}

#elif(IR_TYPE==IR_SPIRGB_WY_YR)
				if(irdata==0xff)
				{
					irdata=0x53;
				}

				//if(spiLedControl.irkey_switch_flag)
				if(irkey_switch_flag)
				{
					if((irdata==0x00)||(irdata==0x09)||(irdata==0x0A)||(irdata==0x0D)||(irdata==0x15))
						irdata=(irdata|0X80);
				}
#endif

            for(i=0;i<(sizeof(IRTab)/sizeof(IRTab[0]));i++)
            {

                if(IRTab[i] == irdata)
                {
                    tkey = i;
	//	printf("\n  ir key = %x\n",i);
					
                    break;
                }
            }

        }

#ifdef IR_TYPE2
		else if (ir_code.wUserCode == IR_MANU_ID2)
		{
		#if(IR_TYPE2==IR_MSB02)
		if(irdata==0x03||irdata==0x0B)
				{
					irdata=0x07;
				}
                 #endif
			for(i=0;i<(sizeof(IRTab2)/sizeof(IRTab2[0]));i++)
			{
				if(IRTab2[i] == irdata)
				{
					tkey = i;
					break;
				}
			}
		}
#endif


#ifdef IR_TYPE3
		else if (ir_code.wUserCode == IR_MANU_ID3)
		{
			for(i=0;i<(sizeof(IRTab3)/sizeof(IRTab3[0]));i++)
			{
				if(IRTab3[i] == (u8)ir_code.wData)
				{
					tkey = i;
//					printf("tkey= %d \n",tkey);
					break;
				}
			}
		}
#endif
    }
    else
    {
        ir_code.bState = 0;
    }
	// printf("\IR_tkey= %d\n",tkey);
    return tkey;
}


/*----------------------------------------------------------------------------*/
/**@brief   ir按键初始化
   @param   void
   @param   void
   @return  void
   @note    void ir_key_init(void)
*/
/*----------------------------------------------------------------------------*/
int irkey_init(const struct irkey_platform_data *irkey_data)
{
    printf("irkey_init ");

    ir_input_io_sel(irkey_data->port);

    ir_output_timer_sel();

    irflt_config();

    ir_timeout_set();

    return 0;
}

#endif

