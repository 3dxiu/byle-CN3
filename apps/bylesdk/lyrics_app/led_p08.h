#ifndef _LED_P08_H_
#define _LED_P08_H_


#define RUC7258_A_INIT()    {gpio_set_pull_up(RUC7258_A,0);    gpio_set_pull_down(RUC7258_A,0);    gpio_set_die(RUC7258_A,1);    gpio_set_direction(RUC7258_A,0);}
#define RUC7258_A_H()       {gpio_write(RUC7258_A,1);}
#define RUC7258_A_L()       {gpio_write(RUC7258_A,0);}
#define RUC7258_B_INIT()    {gpio_set_pull_up(RUC7258_B,0);    gpio_set_pull_down(RUC7258_B,0);    gpio_set_die(RUC7258_B,1);    gpio_set_direction(RUC7258_B,0);}
#define RUC7258_B_H()       {gpio_set_pull_up(RUC7258_B,0);    gpio_set_pull_down(RUC7258_B,0);    gpio_set_die(RUC7258_B,1);    gpio_set_direction(RUC7258_B,0);gpio_write(RUC7258_B,1);}
#define RUC7258_B_L()       {gpio_set_pull_up(RUC7258_B,0);    gpio_set_pull_down(RUC7258_B,0);    gpio_set_die(RUC7258_B,1);    gpio_set_direction(RUC7258_B,0);gpio_write(RUC7258_B,0);}
#define RUC7258_C_INIT()    {gpio_set_pull_up(RUC7258_C,0);    gpio_set_pull_down(RUC7258_C,0);    gpio_set_die(RUC7258_C,1);    gpio_set_direction(RUC7258_C,0);}
#define RUC7258_C_H()       {gpio_write(RUC7258_C,1);}
#define RUC7258_C_L()       {gpio_write(RUC7258_C,0);}
#define RUC7258_SEL_INIT()  {gpio_set_pull_up(RUC7258_SEL,0);  gpio_set_pull_down(RUC7258_SEL,0);  gpio_set_die(RUC7258_SEL,1);  gpio_set_direction(RUC7258_SEL,0);}
#define RUC7258_SEL_H()     {gpio_write(RUC7258_SEL,1);}
#define RUC7258_SEL_L()     {gpio_write(RUC7258_SEL,0);}
#define FM6124_OE_INIT()    {gpio_set_pull_up(FM6124_OE,0);    gpio_set_pull_down(FM6124_OE,0);    gpio_set_die(FM6124_OE,1);    gpio_set_direction(FM6124_OE,0);}
#define FM6124_OE_H()       {gpio_write(FM6124_OE,1);}
#define FM6124_OE_L()       {gpio_write(FM6124_OE,0);}
#define FM6124_LATCH_INIT() {gpio_set_pull_up(FM6124_LATCH,0); gpio_set_pull_down(FM6124_LATCH,0); gpio_set_die(FM6124_LATCH,1); gpio_set_direction(FM6124_LATCH,0);}
#define FM6124_LATCH_H()    {gpio_write(FM6124_LATCH,1);}
#define FM6124_LATCH_L()    {gpio_write(FM6124_LATCH,0);}
#define FM6124_DAT_INIT()   {gpio_set_pull_up(FM6124_DAT, 0);  gpio_set_pull_down(FM6124_DAT,0);   gpio_set_die(FM6124_DAT,1);   gpio_set_direction(FM6124_DAT,0);}
#define FM6124_DAT_H()      {gpio_write(FM6124_DAT,1);}
#define FM6124_DAT_L()      {gpio_write(FM6124_DAT,0);}
#define FM6124_CLK_INIT()   {gpio_set_pull_up(FM6124_CLK, 0);  gpio_set_pull_down(FM6124_CLK,0);   gpio_set_die(FM6124_CLK,1);   gpio_set_direction(FM6124_CLK,0);}
#define FM6124_CLK_H()      {gpio_write(FM6124_CLK,1);}
#define FM6124_CLK_L()      {gpio_write(FM6124_CLK,0);}

#define MAX_DISPLAY_X_POINT  P08_LED_WIDTH // 24*8=192=64*3
#define MAX_DISPLAY_Y_POINT   P08_LED_HEIGHT
#define MAX_DISPLAY_X_LEN   P08_LED_WIDTH/P08_LED_HEIGHT//// MAX_DISPLAY_X_POINT/8
void LED_P08_Init(void);
void led_p08_updata_display_buf(u8 *buf, u32 len);
void led_p08_uart_recv_data(u8 *buf, u32 len);

void LED_P08_CmdProcess(u16 command ,u8* CmdData, u8 datalen);

#endif

