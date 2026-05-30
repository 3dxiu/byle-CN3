#ifndef _USER_INFO_DEMO_H_
#define _USER_INFO_DEMO_H_

#include "includes.h"
#include "boot.h"


#define G_NLU_CONTENT_MAPPING_LEN NLU_CONTENT_MAP_SIZE

typedef struct
{
  u8  upfata_flag;
  u32 grammar_addr;
  u32 grammar_size;

}kws_global_info_t;


extern kws_global_info_t kws_user_info;




typedef struct {
  u8 pingpong_in_use; // 切换标记 0：前
  u8 disconn;
  u8 reset;
  void *grammar_addr;  // 起始地址
} GrammarInfo;
extern GrammarInfo grammar_info;
typedef struct {
  u16 count;
 u16  packageNum;
  u8 kws_onoff_flag;
  u8 store_flag;
  u32 size;
} file_translate_operator;

typedef struct __HASHDATA
{
    unsigned char num;
    unsigned char index[G_NLU_CONTENT_MAPPING_LEN];
    unsigned int hash_code[G_NLU_CONTENT_MAPPING_LEN];
} HASHDATA;
int updata_map_command_index(unsigned int hashCode);
void  kws_updata_init(void);
void kws_updata_read_info(void);
extern FILE *user_info_zone_init(struct vfs_attr *attr);
extern void user_init_earse(FILE *fp, struct vfs_attr *attr);
extern void user_info_zone_earse(FILE *fp, struct vfs_attr *attr);
unsigned int *get_grammar_addr1(void);
unsigned int *get_grammar_addr2(void);
u16 byuni_updata_data_handle(u16 command, u8 *data, u16 datalen);

#endif /* #ifndef _USER_INFO_DEMO_H_ */
