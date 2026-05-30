#include "app_config.h"
#include "system/includes.h"
#include "cpu.h"
#include "common/app_common.h"
#include "system/event.h"

#include "fs.h"
#include "boot.h"
#include "sdfile.h"
#include "user_cfg_id.h"
#include "ioctl_cmds.h"
#include "byle_include.h"


#if  APP_CHANGE_WAKEUP_CMD_EN
#include "kws_updata.h"

#ifndef WAKE_UP_CMD_NUM
#define WAKE_UP_CMD_NUM 0
#endif

typedef struct _WAKEUP_UP_NAME_DATA
{
    u16 data_size;
    char data_name[WAKE_UP_NUM*20];
	
} WAKE_UP_NAME_DATA;

typedef struct _WAKEUP_UP_CMD_NAME_DATA
{
    u16 data_size;
	
#if WAKE_UP_CMD_NUM>=1
    char data_name[WAKE_UP_CMD_NUM*20];
#else
  char data_name[1];
#endif
} WAKE_UP_CMD_NAME_DATA;

typedef struct CMD_NAME_DATA
{
    u16 data_size;
    char data_name[KWS_CMD_NUM*20];
} CMD_NAME_DATA;


 kws_global_info_t kws_user_info;


//用户区内存操作
struct vfs_attr grammar_attr = {0}; //user_info区域属性, sclust: 区域地址, fsize: 区域大小    
//user_info区域初始化
FILE *grammar_fp; 	//区域读写句柄
file_translate_operator g_fileTransOpr = {0};

/*
 * @brief 打开user_info区域, 并获取区域属性
 * @parm: attr, 用于获取区域属性(地址和大小);
 * @return: 区域操作句柄(使用文件接口操作)
 */
#define USER_FILE_NAME       SDFILE_APP_ROOT_PATH"USERIF"

FILE *user_info_zone_init(struct vfs_attr *attr)
{
    FILE *fp = NULL;
    //打开文件
    fp = fopen(USER_FILE_NAME, "wr"); //字符: mnt/sdfile/app/ 固定; 字符user对应ini文件里配置的名称
    if (fp) {
        printf("open succ");
    } else {
        printf("open fail!");
        return NULL;
    }
    //获取文件属性, fszie: 区域大小, sclust: 区域长度;
    fget_attrs(fp, attr); // malloc
    attr->fsize /= 2; // 擦除大小

    kws_user_info.grammar_addr = attr->sclust; // 空间起始地址
    //地址转换
    attr->sclust = sdfile_cpu_addr2flash_addr(attr->sclust); //将cpu地址转换为flash的物理地址, 用于擦除操作
    printf("attr->sclust %x\n", attr->sclust);
    return fp;
}

u32 erase_addr;
u32 cont_earse;
void user_init_earse(FILE *fp, struct vfs_attr *attr)
{
    cont_earse = 0;
    erase_addr = attr->sclust;
    //擦除完成后把文件指针定位到可写的位置
        fseek(fp, 0, SEEK_SET);
  
}
/*
 * @brief: 擦除user_info区域, 用户根据情况执行擦除操作,
 *			demo默认擦除整块区域,
 * @notice: flash不同支持的最小擦除单位不同(page/sector),
 * @parm: fp: 在user_info_zone_init()中初始化的句柄;
 * @parm: attr: 区域属性句柄;
 * @return: 无
 */
void user_info_zone_earse(FILE *fp, struct vfs_attr *attr)
{
    printf("########################################################\n");
    u32 erase_total_size = attr->fsize;
    cont_earse++;
    if (cont_earse > 8) {
        printf("cont_earse error!!!\n");
        return;
    }
    printf("erase %d @ 0x%x", erase_total_size, erase_addr);
    u32 erase_size = 4096;
    u32 erase_cmd = IOCTL_ERASE_SECTOR;
    //flash不同支持的最小擦除单位不同(page/sector)
    //boot_info.vm.align == 1: 最小擦除单位page;
    //boot_info.vm.align != 1: 最小擦除单位sector;
    if (boot_info.vm.align == 1) {
        erase_size = 256;
        erase_cmd = IOCTL_ERASE_PAGE;
        printf("align\n");
    }
    // while (erase_total_size) {
        //擦除区域操作
        norflash_ioctl(NULL, erase_cmd, erase_addr);
        erase_addr += erase_size;
        // erase_total_size -= erase_size;
        // os_time_dly(80); // 5 50ms
        printf("erase_total_size %d\n", erase_total_size);
    // }
    printf("user_info_zone_earse end!!!");
    printf("########################################################\n");
}

unsigned int *get_updata_grammar_addr(void)
{
    struct vfs_attr attr;
    FILE *fp = NULL;
	
   if(kws_user_info.upfata_flag==0)
	  return NULL;
    //打开文件
    fp = fopen(USER_FILE_NAME, "r"); //字符: mnt/sdfile/app/ 固定; 字符user对应ini文件里配置的名称
    if (fp) {
        printf("open succ");
    } else {
        printf("open fail!");
        return NULL;
    }
    //获取文件属性, fszie: 区域大小, sclust: 区域长度;
    fget_attrs(fp, &attr); // malloc
    fclose(fp);
    return attr.sclust; // 空间起始地址
}
#define UNI_UPDATA_GRAMMAR_RESULT_WRITE_FLASH_ERROR     0xe1
#define UNI_UPDATA_GRAMMAR_RESULT_DATA_LESS                     0xe2
#define UNI_UPDATA_GRAMMAR_RESULT_NO_START_ERROR                     0xe3
#define UNI_OPCODE_EXIT_UPDATE_MODE                      0xe4
#define UNI_OPCODE_SEND_FW_UPDATE_BLOCK                  0xe5
#define UNI_OPCODE_GET_DEVICE_REFRESH_FW_STATUS          0xe6
#define UNI_OPCODE_SET_DEVICE_REBOOT                     0xe7
#define UNI_OPCODE_NOTIFY_UPDATE_CONENT_SIZE				0xe8
#define UNI_UPDATA_GRAMMAR_RESULT_SUCESS                 0

#define UNI_UPDATA_SUCESS   0
#define UNI_UPDATA_ERROR               -1

u16  static  updata_timer=0;
void updata_timer_out(void)
{
    u8 cmd_rsp_buffer[2]={0};
    u8	offset=0;
	if(grammar_fp)
	{
	  fclose(grammar_fp);
	  grammar_fp=NULL;
	}

byle_kws_app_restart();
cmd_rsp_buffer[offset++]=UNI_UPDATA_ERROR;
user_ble_send_packege(SLAVE_BYUNI_UPDATA_FINISH, cmd_rsp_buffer, offset,SEND_NOW);


}

/*----------------------------------------------------------------------------*/
/**@brief  保存信息到fm_buf
   @param
   @return
   @note  void user_uni_save_info()
*/
/*----------------------------------------------------------------------------*/
void kws_updata_save_info(void)
{
	puts("user_kws_save_info\n");
	syscfg_write(VM_KWS_INFO, &kws_user_info,sizeof(kws_global_info_t));
}

/*----------------------------------------------------------------------------*/
/**@brief  从vm读取信息
   @param
   @return
   @note  void user_uni_read_info()
*/
/*----------------------------------------------------------------------------*/
void kws_updata_read_info(void)
{
	int ret = 0;
   ret=syscfg_read(VM_KWS_INFO, &kws_user_info,sizeof(kws_global_info_t));
	if (ret !=sizeof(kws_global_info_t))
	{
		puts("user_kws_read_info is null\n");
		memset(&kws_user_info,0x00,sizeof(kws_global_info_t));
                  kws_user_info.upfata_flag=0;
	}


	puts("user_kws_read_info\n");

}

 int updata_map_command_index(unsigned int hashCode)
{
	  HASHDATA hashDataP;
          u16 i=0;
	  int ret;
	  if(kws_user_info.upfata_flag==0)
		return -1;

             ret = syscfg_read(VM_FLASH_HASH_INFO, &hashDataP, sizeof(HASHDATA));
           if (ret <= 0)
  	   {
  		   printf("VM_FLASH_HASH_INFO error\n");
  	   return -1;
  	      }
  	for (i = 0; i < hashDataP.num; i++) {
  	  printf("###########%d %u %u \n", hashDataP.index[i], hashDataP.num,hashDataP.hash_code[i]);
  	   if (hashCode == hashDataP.hash_code[i])
  	   	{
  	   	
		printf("find hashDataP.index[i]=%d\n",hashDataP.index[i]);
  	     return hashDataP.index[i];
  	   	}
  	}
  
  
     return -1;

}



void updata_timer_reset(void)
{
      if(updata_timer)
      {
      
	  sys_timeout_del(updata_timer);
      }
	updata_timer=sys_timeout_add(NULL, updata_timer_out, 5000);

}
void updata_timer_close(void)
{
      if(updata_timer)
      {
      
	  sys_timeout_del(updata_timer);
      }

}


int grammar_write(u8 data, u16 len)
{
    int ret = 0;
      u8 cmd_rsp_buffer[2]={0};
	u8  offset=0;

	if(grammar_fp==NULL)
		{
		cmd_rsp_buffer[offset++]=UNI_UPDATA_GRAMMAR_RESULT_NO_START_ERROR;
			user_ble_send_packege(SLAVE_BYUNI_UPDATA_GRAMMAR_RESULT, cmd_rsp_buffer, offset,SEND_NOW);
		return ret;

		}
      // printf("crc pass!\n");
      int pos = fpos(grammar_fp);
      printf("pos1 =%d\n", pos); // 打印位置
      ret = fwrite(grammar_fp, data,len);
      printf("349>>>write length1 = %d\n", ret);
      if (ret !=len) {
        printf("fwrite err goto again.");
        user_info_zone_earse(grammar_fp, &grammar_attr);
        os_time_dly(100);
        int pos = fpos(grammar_fp);
        printf("pos1 =%d\n", pos); // 打印位置
        ret = fwrite(grammar_fp, data, len);
        printf("393>>>write length3 = %d\n", ret);
        if (ret !=len) {
            user_info_zone_earse(grammar_fp, &grammar_attr);
            os_time_dly(100);
            int pos = fpos(grammar_fp);
            printf("pos1 =%d\n", pos); // 打印位置
            ret = fwrite(grammar_fp, data, len);
            printf("393>>>write length3 = %d\n", ret);
            if (ret !=len) {
                      fclose(grammar_fp);
                      grammar_fp=NULL;
		cmd_rsp_buffer[offset++]=UNI_UPDATA_GRAMMAR_RESULT_WRITE_FLASH_ERROR;
		user_ble_send_packege(SLAVE_BYUNI_UPDATA_GRAMMAR_RESULT, cmd_rsp_buffer, offset,SEND_NOW);
		   return ret;
           
            }
        }
      }



	  
      // 回复成功接收一包数据
     // ret = user_iot_reply_device_send_file_grammar(g_fileTransOpr.count); // number：g_fileTransOpr.count
           g_fileTransOpr.count++;
	  kws_user_info.grammar_size+=len;
	  g_fileTransOpr.size+=len;
	  cmd_rsp_buffer[offset++]=HIBYTE(g_fileTransOpr.count);
	  cmd_rsp_buffer[offset++]=LOBYTE(g_fileTransOpr.count);
	  user_ble_send_packege(SLAVE_BYUNI_UPDATA_GET_GRAMMAR_DATA, cmd_rsp_buffer, offset,SEND_NOW);
	  
	  printf("uni_grammer_updata_start size=%d   count=%d \n",g_fileTransOpr.size,g_fileTransOpr.count);
	  updata_timer_reset();
	  return ret;

}

int uni_grammer_updata_start(u8 *data, u16 datalen)
{
	u8 cmd_rsp_buffer[2]={0};
	u8	offset=0;
	
	printf("uni_grammer_updata_start \n");
	byle_kws_app_exit();
	grammar_fp = user_info_zone_init(&grammar_attr);  //语法区域初始化

	if(grammar_fp==NULL)
		{
		
		printf("user_info_zone_init error  \n");
		cmd_rsp_buffer[offset++]=UNI_UPDATA_GRAMMAR_RESULT_NO_START_ERROR;
		user_ble_send_packege(SLAVE_BYUNI_UPDATA_GRAMMAR_START, cmd_rsp_buffer, offset,SEND_NOW);
                  return -1;
		}
	user_init_earse(grammar_fp, &grammar_attr);
	user_info_zone_earse(grammar_fp, &grammar_attr);
	os_time_dly(80);
	g_fileTransOpr.count = 0;
	updata_timer_reset();

	g_fileTransOpr.store_flag = 1;
	cmd_rsp_buffer[offset++]=HIBYTE(g_fileTransOpr.count);
	cmd_rsp_buffer[offset++]=LOBYTE(g_fileTransOpr.count);
	user_ble_send_packege(SLAVE_BYUNI_UPDATA_GET_GRAMMAR_DATA, cmd_rsp_buffer, offset,SEND_NOW);
	printf("user_info_zone_earse ok \n");

}

u16  static  log_timer=0;

void log_grammar_data(void)
{
	static u16	offset=0;

	printf_buf(kws_user_info.grammar_addr+offset,16);

	if(offset>= kws_user_info.grammar_size)
		{
                sys_timer_del(log_timer);
		}
		
	offset+=16;

}
int uni_grammer_updata_end(u8 *data, u16 datalen)
{
	u8 cmd_rsp_buffer[2]={0};
		u8	offset=0;
		u32	size=0;

if(datalen>=2)
g_fileTransOpr.packageNum = (data[3] << 8) + data[4];
if(datalen>=4)
size= (data[5] << 8) + data[6];


printf("uni_grammer_updata_end %d  count%d    size\n",g_fileTransOpr.packageNum,g_fileTransOpr.count,g_fileTransOpr.size);

		
if(g_fileTransOpr.packageNum==g_fileTransOpr.count&&size==g_fileTransOpr.size)
cmd_rsp_buffer[offset++]=UNI_UPDATA_GRAMMAR_RESULT_SUCESS;
else
cmd_rsp_buffer[offset++]=UNI_UPDATA_GRAMMAR_RESULT_DATA_LESS;

user_ble_send_packege(SLAVE_BYUNI_UPDATA_GRAMMAR_END, cmd_rsp_buffer, offset,SEND_NOW);

if(grammar_fp)
{
  fclose(grammar_fp);
  grammar_fp=NULL;
}
printf("grammer:data=%d	\n",g_fileTransOpr.packageNum);


log_timer=sys_timer_add(NULL, log_grammar_data, 2);




}
 int uni_hash_updata(u8 *data, u16 datalen)
{
    int i;
    int ret;
    HASHDATA hashDataP;
    u8 cmd_rsp_buffer[2]={0};
    u8	offset=0,len;
    memset(&hashDataP, 0, sizeof(hashDataP));
   memcpy(&hashDataP,data,datalen);
	printf("uni_hash_updata %d  \n",datalen);
	 
	 ret = syscfg_write(VM_FLASH_HASH_INFO, &hashDataP, sizeof(HASHDATA));
    if (ret <= 0) {
        printf("syscfg_write error\n");
    }
	cmd_rsp_buffer[offset++]=UNI_UPDATA_GRAMMAR_RESULT_SUCESS;

	
	kws_user_info.upfata_flag=1;
	kws_updata_save_info();
	user_ble_send_packege(SLAVE_BYUNI_UPDATA_HASH_DATA, cmd_rsp_buffer, offset,SEND_NOW);
}


void uni_set_wakeup_name(u8 *data, u16 datalen)
	{
    int i;
    int ret;
    WAKE_UP_NAME_DATA name_data;
    u8 cmd_rsp_buffer[2]={0};
    u8	offset=0,len;
	printf("uni_set_wakeup_name %d  \n",datalen);
	memset(&name_data, 0, sizeof(name_data));
	name_data.data_size=datalen;
	memcpy(name_data.data_name, data, datalen);
	
	 ret = syscfg_write(VM_UNI_WAUP_NAME_INFO, &name_data, sizeof(WAKE_UP_NAME_DATA));
         if (ret <= 0) {
             printf("syscfg_write error\n");
         }
		 
		 for(i=0;i<name_data.data_size;)
		 {
		 len=name_data.data_name[i++];
		 printf("name=%s \n",name_data.data_name+i);
		 i+=len;
		 }

		 
	user_ble_send_packege(SLAVE_BYUNI_SET_WAKEUP_NAME, cmd_rsp_buffer, offset,SEND_NOW);
}


void uni_set_wakeup_cmd_name(u8 *data, u16 datalen)
	{
    int i;
    int ret;
    WAKE_UP_CMD_NAME_DATA name_data;
    u8 cmd_rsp_buffer[2]={0};
    u8	offset=0,len;
	printf("uni_set_wakeup_cmd_name %d  \n",datalen);
        memset(&name_data, 0, sizeof(name_data));
	name_data.data_size=datalen;
	memcpy(name_data.data_name, data, datalen);

	 ret = syscfg_write(VM_UNI_WAUP_CMD_NAME_INFO, &name_data, sizeof(WAKE_UP_CMD_NAME_DATA));
         if (ret <= 0) {
             printf("syscfg_write error\n");
         }

	
	for(i=0;i<name_data.data_size;)
	{
	len=name_data.data_name[i++];
	printf("name=%s \n",name_data.data_name+i);
	i+=len;
	}

		 
	user_ble_send_packege(SLAVE_BYUNI_SET_WAKEUP_CMD_NAME, cmd_rsp_buffer, offset,SEND_NOW);
}
void uni_set_cmd_name(u8 *data, u16 datalen)
	{
    int i;
    int ret;
   CMD_NAME_DATA name_data;
    u8 cmd_rsp_buffer[2]={0};
    u8	offset=0,len;
	printf("uni_set_cmd_name %d  \n",datalen);
	memset(&name_data, 0, sizeof(name_data));
	name_data.data_size=datalen;
	memcpy(name_data.data_name, data, datalen);
	
	 ret = syscfg_write(VM_UNI_CMD_NAME_INFO, &name_data, sizeof(CMD_NAME_DATA));
         if (ret <= 0) {
             printf("syscfg_write error\n");
         }
		 for(i=0;i<name_data.data_size;)
			 {
			 len=name_data.data_name[i++];
			 printf("name=%s \n",name_data.data_name[i]);
			 i+=len;
			 }

		 
	user_ble_send_packege(SLAVE_BYUNI_SET_CMD_NAME, cmd_rsp_buffer, offset,SEND_NOW);
}

void uni_set_next_cmd_name(u8 *data, u16 datalen)
	{
    int i;
    int ret;
   CMD_NAME_DATA name_data;
    u8 cmd_rsp_buffer[2]={0};
    u8	offset=0,len;
	printf("uni_set_cmd_name %d  \n",datalen);
	memset(&name_data, 0, sizeof(name_data));
	
	 ret = syscfg_read(VM_UNI_CMD_NAME_INFO, &name_data, sizeof(CMD_NAME_DATA));
         if (ret <= 0) {
             printf("syscfg_read error\n");
         }
     
                memcpy(name_data.data_name+name_data.data_size, data, datalen);
                name_data.data_size+=datalen;
                
                ret = syscfg_write(VM_UNI_CMD_NAME_INFO, &name_data, sizeof(CMD_NAME_DATA));
                
                if (ret <= 0) {
                printf("syscfg_write error\n");
                }

		 
		 for(i=0;i<name_data.data_size;)
			 {
			 len=name_data.data_name[i++];
			 printf("name=%s \n",name_data.data_name+i);
			 i+=len;
			 }

		 
	user_ble_send_packege(SLAVE_BYUNI_SET_NEXT_CMD_NAME, cmd_rsp_buffer, offset,SEND_NOW);
}

void uni_get_wakeup_name(void)
	{
		u8	 cmd_rsp_buffer[WAKE_UP_NUM*20];
		u16 offset=0, i,len;
		int ret;
		WAKE_UP_NAME_DATA name_data;
	   	u8 *pdata;
	  if(kws_user_info.upfata_flag==0)
	  	{
           	     for(i=0;i<WAKE_UP_NUM;i++)
           		{
           		  // cmd_rsp_buffer[offset++]=strlen(updata_wakeup_name[i]);
           		  memcpy(cmd_rsp_buffer+offset, updata_wakeup_name[i], strlen(updata_wakeup_name[i]));
           		  printf("updata_wakeup_name=%s \n",updata_wakeup_name[i]);
           		  offset+=strlen(updata_wakeup_name[i]);
           		}
	  	}
	else
		{
		  ret = syscfg_read(VM_UNI_WAUP_NAME_INFO, &name_data, sizeof(WAKE_UP_NAME_DATA));
                     memcpy(cmd_rsp_buffer, name_data.data_name, name_data.data_size);
					 for(i=0;i<name_data.data_size;)
						 {
						 len=name_data.data_name[i++];
						 printf("name=%s \n",name_data.data_name+i);
						 i+=len;
						 }

		}
	
		printf("offset=%dn",offset);
		user_ble_send_packege(SLAVE_BYUNI_GET_WAKEUP_NAME, cmd_rsp_buffer, offset,SEND_NOW);

		
	}


void uni_get_wakeup_cmd_name(void)
	{
	
               #if WAKE_UP_CMD_NUM>=1
               u8	 cmd_rsp_buffer[WAKE_UP_CMD_NUM*20];
               #else
			   
               u8	 cmd_rsp_buffer[20];
               #endif
		u16 offset=0, i,len,strlentemp=0;
		int ret;
		
		WAKE_UP_CMD_NAME_DATA name_data;
		  if(kws_user_info.upfata_flag==0)
	  	{
	  	
                 #if WAKE_UP_CMD_NUM>=1
		for(i=0;i<WAKE_UP_CMD_NUM;i++)
			{
			// cmd_rsp_buffer[offset++]=strlen(updata_wakeup_cmd_name[i]);
			memcpy(cmd_rsp_buffer+offset, updata_wakeup_cmd_name[i], strlen(updata_wakeup_cmd_name[i]));
			printf("updata_wakeup_cmd_name=%s \n",updata_wakeup_cmd_name[i]);
			offset+=strlen(updata_wakeup_cmd_name[i]);
			}
		  #endif
		}
		else
			{
			  ret = syscfg_read(VM_UNI_WAUP_CMD_NAME_INFO, &name_data, sizeof(WAKE_UP_CMD_NAME_DATA));
			 memcpy(cmd_rsp_buffer, name_data.data_name, name_data.data_size);
				 for(i=0;i<name_data.data_size;)
						 {
						 len=name_data.data_name[i++];
						 printf("name=%s \n",name_data.data_name+i);
						 i+=len;
						 }
			}

	
		printf("offset=%d\n",offset);
		user_ble_send_packege(SLAVE_BYUNI_GET_WAKEUP_CMD_NAME, cmd_rsp_buffer, offset,SEND_NOW);

		
	}

void uni_get_cmd_name(void)
	{
		u8	 cmd_rsp_buffer[512];
		u16 offset=0, i,len,strlentemp=0,next_list=0;
		int ret;
		CMD_NAME_DATA name_data;
		
		  if(kws_user_info.upfata_flag==0)
	  	{	
				   
		for(i=0;i<KWS_CMD_NUM;i++)
			{
			strlentemp=strlen(updata_cmd_name[i]);

			if(offset+strlentemp>=255)
					{
					next_list=1;				 
					 user_ble_send_packege(SLAVE_BYUNI_GET_CMD_NAME, cmd_rsp_buffer, offset,SEND_NOW);
					 
					 printf("strlentemp >255=%d\n",offset);
					 offset=0;
							 
					}
			memcpy(cmd_rsp_buffer+offset, updata_cmd_name[i], strlen(updata_cmd_name[i]));
			printf("updata_cmd_name=%s \n",updata_cmd_name[i]);
			offset+=strlen(updata_cmd_name[i]);



			
			}
		}
		  else
			  {
			  ret = syscfg_read(VM_UNI_WAUP_NAME_INFO, &name_data, sizeof(WAKE_UP_NAME_DATA));
			   memcpy(cmd_rsp_buffer, name_data.data_name, name_data.data_size);
		  
		                    if(name_data.data_size>255)
		                    	{
					user_ble_send_packege(SLAVE_BYUNI_GET_CMD_NAME, cmd_rsp_buffer, 255,SEND_NOW);
                                        next_list=1;
		                    	}

			                    for(i=0;i<name_data.data_size;)
							  {
							  len=name_data.data_name[i++];
							  printf("name=%s \n",name_data.data_name+i);
							  i+=len;
							  }

							
			  }


		  
		printf("offset=%d\n",offset);
		
		if(next_list==0)
		user_ble_send_packege(SLAVE_BYUNI_GET_CMD_NAME, cmd_rsp_buffer, offset,SEND_NOW);
            else
		user_ble_send_packege(SLAVE_BYUNI_GET_NEXT_CMD_NAME, cmd_rsp_buffer, offset,SEND_NOW);
				
		
	}



int uni_restart(void)
{
    u8 cmd_rsp_buffer[2]={0};
    u8	offset=0;
updata_timer_close();
cmd_rsp_buffer[offset++]=UNI_UPDATA_SUCESS;

user_ble_send_packege(SLAVE_BYUNI_UPDATA_FINISH, cmd_rsp_buffer, offset,SEND_NOW);
byle_kws_app_restart();

}


void return_hash_data(void)
{
    HASHDATA hashDataP;
    int ret;

 if(kws_user_info.upfata_flag)
 	{
	 ret = syscfg_read(VM_FLASH_HASH_INFO, &hashDataP, sizeof(HASHDATA));
	     if (ret <= 0) {
                printf("syscfg_write error\n");
             }
 	}
        else
        {
          int hashTableSize = sizeof(g_nlu_content_mapping) / sizeof(g_nlu_content_mapping[0]);
		hashDataP.num=hashTableSize;
            for (u8 i = 0; i < hashDataP.num; i++) {
              
                     hashDataP.index[i]=g_nlu_content_mapping[i].nlu_content_str_index ; // hash替换
                     hashDataP.hash_code[i]=g_nlu_content_mapping[i].key_word_hash_code;
		    printf("########################## %d %u %u \n", hashDataP.index[i], hashDataP.num, hashDataP.hash_code[i]);
                  }
        }
user_ble_send_packege(SLAVE_BYUNI_GET_HASH_DATA, &hashDataP, sizeof(HASHDATA),SEND_NOW);

}



u16 byuni_updata_data_handle(u16 command, u8 *data, u16 datalen)
	{
		u16 ret = BLE_PARSE_SUCCESS;
		u8 cmd_rsp_buffer[100]={0};
		u8 len=0;
	if(command>=SLAVE_BYUNI_UPDATA_START)
		{
	
	       printf("cmd =%d\n",command);
		switch (command)
		{
	
   		   case  SLAVE_BYUNI_UPDATA_GRAMMAR_START:
   		     uni_grammer_updata_start(data,datalen);
   		    break;
   				
                      case  SLAVE_BYUNI_UPDATA_GET_GRAMMAR_DATA:
                      grammar_write(data,datalen);
                      break;
				
	              case    SLAVE_BYUNI_UPDATA_GRAMMAR_END:
			 uni_grammer_updata_end(data,datalen);

			break;

		       case  SLAVE_BYUNI_GET_HASH_DATA:
				   return_hash_data();
			   break;
		      case   SLAVE_BYUNI_UPDATA_HASH_DATA:
	          	uni_hash_updata(data,datalen);
		      break;
                      case SLAVE_BYUNI_UPDATA_FINISH:
		       uni_restart();
		        break;

		case  SLAVE_BYUNI_SET_WAKEUP_NAME:
				uni_set_wakeup_name(data,datalen);
				break;

		case  SLAVE_BYUNI_SET_WAKEUP_CMD_NAME:
				uni_set_wakeup_cmd_name(data,datalen);
				break;
		case  SLAVE_BYUNI_SET_CMD_NAME:
				uni_set_cmd_name(data,datalen);
			break;

		case  SLAVE_BYUNI_SET_NEXT_CMD_NAME:
					uni_set_next_cmd_name(data,datalen);
				break;


		case  SLAVE_BYUNI_GET_WAKEUP_NAME:
				uni_get_wakeup_name();
				break;

		case  SLAVE_BYUNI_GET_WAKEUP_CMD_NAME:
				uni_get_wakeup_cmd_name();
				break;
		case  SLAVE_BYUNI_GET_CMD_NAME:
				uni_get_cmd_name();
			break;

		case SLAVE_BYUNI_GET_APP_KEY :

			 strcat(cmd_rsp_buffer, kwsappKey);
                        strcat(cmd_rsp_buffer, "_");
                        strcat(cmd_rsp_buffer, kwsversion);
			user_ble_send_packege(SLAVE_BYUNI_GET_APP_KEY, cmd_rsp_buffer, strlen(cmd_rsp_buffer),SEND_NOW);
			printf("kwsappKey=%s\n",cmd_rsp_buffer);

		break;

				
		}
		}
	
	}


#if BYLE_APP_ENABLE
u16 byuni_data_handle(u16 command, u8 *data, u16 datalen)
{
	u16 ret = BLE_PARSE_SUCCESS;
	u8 cmd_rsp_buffer[50]={0};
	u8 len=0;
	printf("byuni =%d\n",command);


	switch (command)
	{

            //   case  SLAVE_BYUNI_SWITCH_CHANGE_COLOR:
			//break;

                default :
              #if(BYLE_APP_TYPE==UNISOUND_APP)&&defined(BYUNIS_SWITCH)
		byuni_switch_data_handle(command,data,datalen);
		#endif

                #ifdef APP_CHANGE_WAKEUP_CMD_EN
		byuni_updata_data_handle(command,data,datalen);
	        #endif
		break;
	}

}
#endif

void user_info_zone_test(void)
{

grammar_fp = user_info_zone_init(&grammar_attr);  //语法区域初始化

  if(grammar_fp==NULL)
  	{
	  printf("user_info_zone_test error666666666666666666666666666666\n");
  	}
  
}

void  kws_updata_init(void)
{
      u8 data[2];

	kws_updata_read_info();

}

#endif
