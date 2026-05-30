#include "system/includes.h"
#include "app_config.h"
#include "cpu.h"
#include "common/app_common.h"
#include "asm/uart_dev.h"
#include "gpio.h"
#include "event.h"
#include "byle_include.h"
#if TOOL_KWS_CMD_ACTION_EN

#include "tool_kws_define.h"

#ifdef kws_wakeup_table
static const byle_kws_wakeup_mapping_t tool_wakeup_table[]=kws_wakeup_table;
#else
static const byle_kws_wakeup_mapping_t tool_wakeup_table[]=
{{"你好，小艾",FUNC_GPIO1_FLASH,{50,3}},
{"你好，小艾",FUNC_GPIO1_FLASH,{50,3}}
};
#endif



#ifdef kws_cmd_table
static const byle_kws_cmd_mapping_t tool_cmd_table[]=kws_cmd_table;
#else
static const byle_kws_cmd_mapping_t tool_cmd_table[]=
{
{"开灯 ", "灯已打开",FUNC_AUTO_MATCH,{0}},
{"关灯", "灯已关闭",FUNC_UART_TX,{0x55,0xaa,0x88}},
{"变颜色", "已变颜色",FUNC_GPIO1_FLASH,{50,2}},
};
#endif


#if TOOL_KWS_UART_EN





#if TOOL_KWS_UART_RX_PIN>0
cbuffer_t  kws_cmd_rx_cbuffer;
u8 *kws_cmd_r_buf;
OS_SEM kws_uart_rx_sem;

void kws_uart_rx_task(void)
{
	u8 cmd_buf[TOOL_KWS_UART_FRAME_LEN];
    u16 i=0;
    u16 arraySize =0;
       while(1)        
       {
	   os_sem_pend(&kws_uart_rx_sem, TOOL_KWS_UART_TIME_OUT/2);
	   memset(cmd_buf, 0x00, TOOL_KWS_UART_FRAME_LEN);
	  u16 rxlen= cbuf_read(&(kws_cmd_rx_cbuffer),cmd_buf,TOOL_KWS_UART_FRAME_LEN); 
        if(rxlen)
        	{
            put_buf(cmd_buf,rxlen);
              arraySize = sizeof(tool_wakeup_table) / sizeof(tool_wakeup_table[0]);
			  for(u8 i=0;i<arraySize;i++)
			  	{
			  	
			  	if(tool_wakeup_table[i].rx_cmd_table[0]>0)
			  		{
				 if (0 == memcmp(cmd_buf, tool_wakeup_table[i].rx_cmd_table+1,rxlen))
                    {
                    
					printf("tone_str=%s\n",tool_wakeup_table[i].wakeup_str);
					
					user_handle_action(0); 	 
                   break;
                    }
			  		}
			  	}

			   arraySize = sizeof(tool_cmd_table) / sizeof(tool_cmd_table[0]);
			  for(u8 i=0;i<arraySize;i++)
			  	{
			  	if(tool_cmd_table[i].rx_cmd_table[0]>0)
			  		{
       				 if (0 == memcmp(cmd_buf, tool_cmd_table[i].rx_cmd_table+1,rxlen))
                           {
       					 user_handle_action(1+i);   
       					printf("tone_str=%s\n",tool_cmd_table[i].tone_str);
                          break;
                           }
			  		}
			  	}
        	}

       }

}
void kws_uart_rx_data_save(u8 *data, u16 len)
{

u16 w_len=cbuf_write(&(kws_cmd_rx_cbuffer), data, len);
 if(len!=w_len)
	{
 printf("over=%d %d :\n",len,w_len);
	}
os_sem_post(&kws_uart_rx_sem); 	


}

static void tool_kws_uart_isr_hook(void *arg, u32 status)
	{
		const uart_bus_t *ubus = arg;
		u8 uart_rxbuf[TOOL_KWS_UART_DATA_LEN];
		u32 uart_rxcnt = 0;
	
		
		if (status == UT_RX||status == UT_RX_OT) {
			uart_rxcnt = ubus->read(uart_rxbuf, TOOL_KWS_UART_DATA_LEN, 0);
			if(uart_rxcnt)
				{
                kws_uart_rx_data_save(uart_rxbuf,uart_rxcnt);
				}
			}
	

	}
static u8 tool_kws_uart_cbuf[32] __attribute__((aligned(4)));

const  struct uart_platform_data_t tool_kws_uart_arg =
{
	.tx_pin = TOOL_KWS_UART_TX_PIN ,//
	.rx_pin = TOOL_KWS_UART_RX_PIN,
	.rx_cbuf = tool_kws_uart_cbuf,
	.rx_cbuf_size = 32,
	.frame_length = TOOL_KWS_UART_FRAME_LEN,
	.rx_timeout =TOOL_KWS_UART_TIME_OUT,
	.isr_cbfun = tool_kws_uart_isr_hook,
	.baud = TOOL_KWS_UART_BAUD,
	.is_9bit = 0,
};

#else
const  struct uart_platform_data_t tool_kws_uart_arg =
{
	.tx_pin = TOOL_KWS_UART_TX_PIN ,//
	.rx_pin = -1 ,
	.rx_cbuf = NULL,
	.rx_cbuf_size = 8,
	.frame_length = 16,
	.rx_timeout =16,
	.isr_cbfun = NULL,
	.baud = TOOL_KWS_UART_BAUD,
	.is_9bit = 0,
};

#endif	

 uart_bus_t *tool_kws_uart_bus=NULL ;   

void tool_kws_uart_dev_tx(u8 *data, u16 len)
{
	static u8 tool_kws_tx[TOOL_KWS_UART_DATA_LEN];
if(tool_kws_uart_bus&&len>0)
	{
			   printf("tool_kws_uart_dev_tx =%d n",len);
                 put_buf(data,len);
	   memcpy(tool_kws_tx,data, len);
	  (tool_kws_uart_bus)->write(tool_kws_tx, len);		//把数据写到DMA	  
	 }
}
#ifdef power_on_uart_cmd
const u8 power_cmd_table[]=power_on_uart_cmd;
void poweron_send_cmd(void)
{
 tool_kws_uart_dev_tx(power_cmd_table+1,power_cmd_table[0]);
}
#endif

void tool_kws_uart_init(void)
{
	int  err=0;


	printf("tool_kws_uart_init..............\n");
      
       tool_kws_uart_bus =uart_dev_open(&tool_kws_uart_arg);

    if (tool_kws_uart_bus != NULL) {
        printf("tool_kws_uart_init() success baud =%d \n",TOOL_KWS_UART_BAUD);
		
          #if TOOL_KWS_UART_RX_PIN>0
		  
		  os_sem_create(&kws_uart_rx_sem, 0);
		 kws_cmd_r_buf= malloc(TOOL_KWS_UART_DATA_LEN);
         ASSERT(kws_cmd_r_buf, "byle_cmd_r_buf malloc err\n");
         cbuf_init(&(kws_cmd_rx_cbuffer), kws_cmd_r_buf, TOOL_KWS_UART_DATA_LEN);
		  int  err=task_create(kws_uart_rx_task, NULL, "uart_rx");
		  if (err != OS_NO_ERR) {
			printf("%s creat fail %x\n", __FUNCTION__,	err);
		  }
          #endif
         #ifdef power_on_uart_cmd
          poweron_send_cmd();
         #endif
    }

	
}
void tool_kws_uart_uninit(void)
{
	uart_dev_close(tool_kws_uart_bus);

}
#endif
#if TOOL_KWS_PWM1_EN
static BL_TIMER_TypeDef * pwm1_chanel=NULL;
void tool_kws_pwm1_init(void)
{
pwm1_chanel=get_pwm_channle_from_io(TOOL_KWS_PWM1_IO);
  printf("pwm1_chanel =%d \n",pwm1_chanel);

  if(pwm1_chanel==NULL)
  {
  	pwm1_chanel=get_idle_timer(NULL,NULL);
	
	printf("pwm1_chanel =%d \n",pwm1_chanel);
      user_pwm_init(TOOL_KWS_PWM1_IO,pwm1_chanel,USE_OUTPUT_CHANNEL_1,TOOL_KWS_PWM1_FRE);
  }
  else
  {
    user_pwm_init(TOOL_KWS_PWM1_IO,pwm1_chanel,0,TOOL_KWS_PWM1_FRE);
  }

}
void tool_kws_pwm1(u8 duty)
{
 user_set_pwm_duty(pwm1_chanel,duty);
}

void tool_kws_pwm1_uninit(void)
{
	PWM_dis_output_channle(TOOL_KWS_PWM1_IO,pwm1_chanel);

}
#endif
#if TOOL_KWS_PWM2_EN
static BL_TIMER_TypeDef * pwm2_chanel=NULL;
void tool_kws_pwm2_init(void)
{
pwm2_chanel=get_pwm_channle_from_io(TOOL_KWS_PWM2_IO);
  printf("pwm2_chanel =%d \n",pwm2_chanel);

  if(pwm2_chanel==NULL)
  {
  	pwm2_chanel=get_idle_timer(NULL,NULL);
	
	printf("pwm2_chanel =%d \n",pwm2_chanel);
      user_pwm_init(TOOL_KWS_PWM2_IO,pwm2_chanel,USE_OUTPUT_CHANNEL_2,TOOL_KWS_PWM2_FRE);
  }
  else
  {
    user_pwm_init(TOOL_KWS_PWM2_IO,pwm2_chanel,0,TOOL_KWS_PWM2_FRE);
  }

}
void tool_kws_pwm2(u8 duty)
{
 user_set_pwm_duty(pwm2_chanel,duty);
}
void tool_kws_pwm2_uninit(void)
{
	PWM_dis_output_channle(TOOL_KWS_PWM2_IO,pwm2_chanel);

}

#endif
#if TOOL_KWS_IO1_EN
static u16 gpio1_flash_timer=0;
static u16 gpio1_flash_cnt=0;

 void gpio1_flash_finish(void)
 {
	 printf("gpio1_flash_finish=%d\n",gpio1_flash_timer);

  if(gpio1_flash_timer)
 sys_hi_timer_del(gpio1_flash_timer);
 gpio1_flash_timer=0;
  gpio_set_output_value(TOOL_KWS_IO1_PIN,TOOL_KWS_IO1_POWER_ON);
 }

 void gpio1_flash_isr(void)
{
 static u8 led_flash=0;
 led_flash=~led_flash;
 if(led_flash)
 	{
	 gpio_set_output_value(TOOL_KWS_IO1_PIN,1);
 	}
else
	{
    gpio_set_output_value(TOOL_KWS_IO1_PIN,0);
 	}


    if(gpio1_flash_cnt)
       {
    		  if(--gpio1_flash_cnt==0)
    		   {
			   gpio1_flash_finish();
			   led_flash=0;
    		   }

       }

}



void gpio1_flash(u8 flash_cnt, u32 timers)
{
	printf("gpio1_flash_start=%d\n",gpio1_flash_timer);
gpio1_flash_cnt=flash_cnt*2;
 if(gpio1_flash_timer)
sys_hi_timer_del(gpio1_flash_timer);
gpio1_flash_timer=sys_hi_timer_add(NULL, gpio1_flash_isr, timers*10);
}


#endif
#if TOOL_KWS_IO2_EN
static u16 gpio2_flash_timer=0;
static u16 gpio2_flash_cnt=0;

 void gpio2_flash_finish(void)
 {
	 printf("gpio2_flash_finish=%d\n",gpio2_flash_timer);

  if(gpio2_flash_timer)
 sys_hi_timer_del(gpio2_flash_timer);
 gpio2_flash_timer=0;
  gpio_set_output_value(TOOL_KWS_IO2_PIN,TOOL_KWS_IO2_POWER_ON);
 }

 void gpio2_flash_isr(void)
{
 static u8 led_flash=0;
 led_flash=~led_flash;
 if(led_flash)
 	{
	 gpio_set_output_value(TOOL_KWS_IO2_PIN,1);
 	}
else
	{
    gpio_set_output_value(TOOL_KWS_IO2_PIN,0);
 	}


    if(gpio2_flash_cnt)
       {
    		  if(--gpio2_flash_cnt==0)
    		   {
			   gpio2_flash_finish();
			   led_flash=0;
    		   }

       }

}



void gpio2_flash(u8 flash_cnt, u32 timers)
{
	printf("gpio2_flash_start=%d\n",gpio2_flash_timer);
gpio2_flash_cnt=flash_cnt*2;
 if(gpio2_flash_timer)
sys_hi_timer_del(gpio2_flash_timer);
gpio2_flash_timer=sys_hi_timer_add(NULL, gpio2_flash_isr, timers*10);
}


#endif





int tool_kws_cmd_action(unsigned int hashCode,int cmd_index, const char *command)
{
int cmd_action=-1;
unsigned char *cmdtable=NULL;
u16 i=0;
u16 arraySize = sizeof(tool_wakeup_table) / sizeof(tool_wakeup_table[0]);
   printf("tool_wakeup_table=%d\n",arraySize);
   for(i=0;i<arraySize;i++)
   {
   
   if (NULL!= strstr(tool_wakeup_table[i].wakeup_str,command))
   		{
		cmd_action=tool_wakeup_table[i].cmd_action;
		printf("tool_wakeup_table=%d cmd_action=%d\n",i,cmd_action);
		cmdtable=tool_wakeup_table[i].cmd_table;
		
		break;
   		}
   }
   
   if(cmd_action==-1)
   	{
    arraySize = sizeof(tool_cmd_table) / sizeof(tool_cmd_table[0]);
     printf("tool_cmd_table=%d\n",arraySize);
     for(i=0;i<arraySize;i++)
     {
     	if (NULL!= strstr(tool_cmd_table[i].cmd_str,command))
     		{
  		cmd_action=tool_cmd_table[i].cmd_action;
		cmdtable=tool_cmd_table[i].cmd_table;
		
		printf("tool_cmd_table=%d cmd_action=%d\n",i,cmd_action);
  		break;
     		}
     }
   	}

   printf("command%s cmd_index=%d hashCode=%u cmd_action=%d\n",command,cmd_index,hashCode,cmd_action);
// 用户可以在这里添加自己需要执行对应的动作输出
   
  if(cmd_action==-1)
  return cmd_index;
  
  switch(cmd_action)
  	{
     case FUNC_NONE: // 没有输出
     break;
     case  FUNC_AUTO_MATCH://根据命令去匹配灯、风扇等动作
	 return kws_cmd_auto_match_action(cmd_index,hashCode);
	 break;
     case  FUNC_PWM1://  PWM1输出
      #if TOOL_KWS_PWM1_EN
	  tool_kws_pwm1(cmdtable[0]);
      #endif
     break;
     case FUNC_PWM2:// PWM2输出
     #if TOOL_KWS_PWM2_EN
      tool_kws_pwm2(cmdtable[0]);
     #endif
	 break;
     case  FUNC_GPIO1_HIGH: // 输出高 1
     #if TOOL_KWS_IO1_EN
    gpio_set_output_value(TOOL_KWS_IO1_PIN,1);
    #endif
	 break;
     case  FUNC_GPIO1_LOW: //输出低      0
    #if TOOL_KWS_IO1_EN
    gpio_set_output_value(TOOL_KWS_IO1_PIN,0);
    #endif
	 break;
     case  FUNC_GPIO1_FLASH: // IO闪： 频率、闪的次数
     #if TOOL_KWS_IO1_EN
     gpio1_flash(cmdtable[0],cmdtable[1]);
     #endif
	 break;
	  case  FUNC_GPIO2_HIGH: // 输出高 1
     #if TOOL_KWS_IO2_EN
    gpio_set_output_value(TOOL_KWS_IO1_PIN,1);
    #endif
	 break;
     case  FUNC_GPIO2_LOW: //输出低      0
    #if TOOL_KWS_IO2_EN
    gpio_set_output_value(TOOL_KWS_IO1_PIN,0);
    #endif
	 break;
     case  FUNC_GPIO2_FLASH: // IO闪： 频率、闪的次数
     #if TOOL_KWS_IO2_EN
     gpio2_flash(cmdtable[0],cmdtable[1]);
     #endif
	 break;
     case  FUNC_UART_TX: // 串口输出指令例如：0x55,0xaa,...
     
    #if TOOL_KWS_UART_EN
	tool_kws_uart_dev_tx(cmdtable+1,cmdtable[0]);
	#endif
	 break;

  	}
   return cmd_index;// -1 后面的播提示音等动作不执行了
}

void tool_kws_io_init(void)
{
#if TOOL_KWS_UART_EN
tool_kws_uart_init();
#endif
#if TOOL_KWS_PWM1_EN
tool_kws_pwm1_init();
#endif
#if TOOL_KWS_PWM2_EN
tool_kws_pwm2_init();
#endif
#if TOOL_KWS_IO1_EN
gpio_set_output_value(TOOL_KWS_IO1_PIN,TOOL_KWS_IO1_POWER_ON);
#endif
#if TOOL_KWS_IO2_EN
gpio_set_output_value(TOOL_KWS_IO2_PIN,TOOL_KWS_IO2_POWER_ON);
#endif

}

void tool_kws_io_uninit(void)
{
#if TOOL_KWS_UART_EN
	tool_kws_uart_uninit();
#endif
#if TOOL_KWS_PWM1_EN
	tool_kws_pwm1_uninit();
#endif
#if TOOL_KWS_PWM2_EN
	tool_kws_pwm2_uninit();
#endif
#if TOOL_KWS_IO1_EN
	gpio_set_direction(TOOL_KWS_IO1_PIN,1);
#endif
#if TOOL_KWS_IO2_EN
	gpio_set_direction(TOOL_KWS_IO2_PIN,1);
#endif

}

#endif
