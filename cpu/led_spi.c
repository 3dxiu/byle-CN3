#include "system/includes.h"
#include "app_config.h"
#include "asm/spi.h"
#include "app_msg.h"
#include "app_task.h"
#include "byle_include.h"



static const u8 SPI1_DO[2] = {
    IO_PORTB_01,//'A'
    IO_PORTC_05 //'B'
};
static const u8 SPI2_DO[2] = {
    IO_PORTB_07,//'A'
    IO_PORT_DM  //'B'
};
#if(LED_SPI_CTL_PORT==IO_PORTB_01)
#define LED_SPI                 BL_SPI1
#define LED_SPI_PORT            'A'
#elif(LED_SPI_CTL_PORT==IO_PORTC_05)
#define LED_SPI                 BL_SPI1
#define LED_SPI_PORT            'B'
#elif(LED_SPI_CTL_PORT==IO_PORTB_07)
#define LED_SPI                 BL_SPI2
#define LED_SPI_PORT            'A'

#elif(LED_SPI_CTL_PORT==IO_PORT_DM)
#define LED_SPI                 BL_SPI2
#define LED_SPI_PORT            'B'
#endif




#ifndef LED_SPI
#define LED_SPI                 BL_SPI1
#define LED_SPI_PORT            'B'
#endif
#define LED_SPI_DAT_BAUD        6//2    //分頻 系数   2 分频=100ns  ，4分频=200ns
#define LED_SPI_REST_BAUD       15
#define LED_NUM_MAX             80
#define LED_SPI_CLOCK_BASE		(clk_get("lsb") / 24000000)

static OS_SEM led_spi_sem;
static u32 spi_do = 0;
static u8 led_spi_busy = 0;
static u8 led_spi_sus = 0;
extern volatile u8 spi_dma_is_ok ;

___interrupt
void led_spi_isr()
{
    LED_SPI->CON &= ~BIT(13);   //关闭中断
    LED_SPI->CON |=  BIT(14);   //清pnding
    os_sem_post(&led_spi_sem);
    led_spi_busy = 0;
	spi_dma_is_ok =1;
}

void led_spi_init(void)
{
    if ((u32)LED_SPI == (u32)BL_SPI1) {
        spi_do = SPI1_DO[LED_SPI_PORT - 'A'];
        SFR(BL_IOMAP->CON1, 4, 1, LED_SPI_PORT - 'A');
        request_irq(IRQ_SPI1_IDX, 0, led_spi_isr, 0);
    } else {
        spi_do = SPI2_DO[LED_SPI_PORT - 'A'];
        SFR(BL_IOMAP->CON1, 16, 1, LED_SPI_PORT - 'A');
        request_irq(IRQ_SPI2_IDX, 0, led_spi_isr, 0);
    }
    gpio_set_die(spi_do, 1);
    gpio_set_direction(spi_do, 0);
    gpio_set_pull_up(spi_do, 0);
    gpio_set_pull_down(spi_do, 0);
    gpio_write(spi_do, 0);

    os_sem_create(&led_spi_sem, 1);

    LED_SPI->CON = 0x4021;
}

void led_rgb_to_12byte(u8 r, u8 g, u8 b, u8 *buf)
{
	static u8 oddnum_temp=0;
	static u8 evennum_temp=0;
	s8 i = 0;
	s8 j = 0;
	u8 data_one =0x7f ^(0x7f>>3);
	u8 data_zero =0x7f ^(0x7f>>1);

	{
        for(i=3;i>=0;i--)
		{
			j=i*2;

            //R
            if(r&BIT(j+1))
			{
               oddnum_temp = data_one;//0xE0
            }else{
			   oddnum_temp = data_zero;//0x80
            }

			if(r&BIT(j))
			{
               evennum_temp = data_one;
            }else{
			   evennum_temp = data_zero;
            }
			*(buf + (3-i)+4) =oddnum_temp|(evennum_temp>>4);

            //G
			if(g&BIT(j+1))
			{
               oddnum_temp = data_one;
            }else{
			   oddnum_temp = data_zero;
            }

			if(g&BIT(j))
			{
               evennum_temp = data_one;
            }else{
			   evennum_temp = data_zero;
            }

			*(buf + (3-i)) =oddnum_temp|(evennum_temp>>4);



            //B
			if(b&BIT(j+1))
			{
			   oddnum_temp = data_one;
			}else{
			   oddnum_temp = data_zero;
			}

			if(b&BIT(j))
			{
			   evennum_temp = data_one;
			}else{
			   evennum_temp = data_zero;
			}
			
			*(buf + (3-i)+8) =oddnum_temp|(evennum_temp>>4);

        }

      }
}
	
void led_rgb_to_24byte(u8 r, u8 g, u8 b, u8 *buf)
{
#if 1
	u8 data_one =0x7f ^(0x7f>>3);
	u8 data_zero =0x7f ^(0x7f>>1);
#else
	u8 data_one =0x7c;
	u8 data_zero =0x60;
#endif
    u32 dat = ((g << 16) | (r << 8) | b);
    for (u8 i = 0; i < 24; i ++) {
        if (dat & BIT(23 - i)) {
            *(buf + i) = 0x7c;
        } else {
            *(buf + i) = 0x60;
        }
    }
}

void led_rest()
{
    u8 tmp_buf[16] = {0};
    LED_SPI->BAUD = (LED_SPI_REST_BAUD + 1) * LED_SPI_CLOCK_BASE - 1;
    LED_SPI->CON |= BIT(14);
    LED_SPI->ADR = (u32)tmp_buf;
    LED_SPI->CNT = 16;
    while (!(LED_SPI->CON & BIT(15)));
    LED_SPI->CON |= BIT(14);
}

void led_spi_send_rgbbuf(u8 *rgb_buf, u16 led_num) //rgb_buf的大小 至少要等于 led_num * 24
{
    if (!led_num) {
        return;
    }
    if (led_num > LED_NUM_MAX) {
        led_num = LED_NUM_MAX;
    }
    while (led_spi_sus) {
        os_time_dly(1);
    }
    led_spi_busy = 1;
    led_rest();
    LED_SPI->BAUD = (LED_SPI_DAT_BAUD + 1) * LED_SPI_CLOCK_BASE - 1;
    LED_SPI->CON |= BIT(14);
    LED_SPI->ADR = (u32)rgb_buf;
    LED_SPI->CNT = led_num * 12;
    while (!(LED_SPI->CON & BIT(15)));
    LED_SPI->CON |= BIT(14);
    led_spi_busy = 0;
}

void led_spi_send_rgbbuf_isr(u8 *rgb_buf, u16 led_num) //rgb_buf的大小 至少要等于 led_num * 24
{
    if (!led_num) {
        return;
    }
    if (led_num > LED_NUM_MAX) {
        led_num = LED_NUM_MAX;
    }
    while (led_spi_sus) {
        os_time_dly(1);
    }
    led_spi_busy = 1;
    os_sem_pend(&led_spi_sem, 0);
    led_rest();
    LED_SPI->BAUD = (LED_SPI_DAT_BAUD + 1) * LED_SPI_CLOCK_BASE - 1;
    LED_SPI->CON |= BIT(14);
    LED_SPI->ADR = (u32)rgb_buf;
    LED_SPI->CNT = led_num * 12;
    LED_SPI->CON |= BIT(13);//打开中断
}

void user_led_spi_send_rgbbuf_isr(u8 *rgb_buf, u16 rgb_buf_size) //rgb_buf的大小
{
#ifdef DOUBLE_ROW_RGBLED
static u8 double_rgb_buf[256];
#endif



    if (!rgb_buf_size) {
        return;
    }
#ifdef DOUBLE_ROW_RGBLED
memcpy(double_rgb_buf,rgb_buf,rgb_buf_size);
memcpy(double_rgb_buf+rgb_buf_size,rgb_buf,rgb_buf_size);
memcpy(double_rgb_buf+rgb_buf_size*2,rgb_buf,rgb_buf_size);
memcpy(double_rgb_buf+rgb_buf_size*3,rgb_buf,rgb_buf_size);

#endif
	
#if defined(USE_LOW_DATA_SPI_TRANSFER)
    while (led_spi_sus) {
        os_time_dly(1);
    }
    led_spi_busy = 1;
	spi_dma_is_ok =0;

    led_rest();
    LED_SPI->BAUD = (LED_SPI_DAT_BAUD+1)*clk_get("lsb")/24000000-1;
    LED_SPI->CON |= BIT(14);

#ifdef DOUBLE_ROW_RGBLED
    LED_SPI->ADR = (u32)double_rgb_buf;
    LED_SPI->CNT = rgb_buf_size*4;
#else
LED_SPI->ADR = (u32)rgb_buf;
LED_SPI->CNT = rgb_buf_size;

#endif
    while (!(LED_SPI->CON & BIT(15)));
    LED_SPI->CON |= BIT(14);
    led_spi_busy = 0;
	spi_dma_is_ok =1;
#else
    while (led_spi_sus) {
        os_time_dly(1);
    }
    led_spi_busy = 1;
	spi_dma_is_ok =0;

    os_sem_pend(&led_spi_sem, 0);
    led_rest();
    LED_SPI->BAUD = (LED_SPI_DAT_BAUD+1)*clk_get("lsb")/24000000-1;
    LED_SPI->CON |= BIT(14);
#ifdef DOUBLE_ROW_RGBLED
    LED_SPI->ADR = (u32)double_rgb_buf;
    LED_SPI->CNT = rgb_buf_size*4;
#else	
    LED_SPI->ADR = (u32)rgb_buf;
    LED_SPI->CNT = rgb_buf_size;
#endif
    LED_SPI->CON |= BIT(13);//打开中断
#endif
}

u8 led_spi_suspend(void)
{
    if (led_spi_sus) {
        return 1;
    }
    if (led_spi_busy) {
        return 1;
    }
    LED_SPI->CON |=  BIT(14);
    LED_SPI->CON &= ~BIT(0);
    led_spi_sus = 1;
    return 0;
}

u8 led_spi_resume(void)
{
    if (!led_spi_sus) {
        return 0;
    }
    gpio_set_die(spi_do, 1);
    gpio_set_direction(spi_do, 0);
    gpio_set_pull_up(spi_do, 0);
    gpio_set_pull_down(spi_do, 0);
    gpio_write(spi_do, 0);
    LED_SPI->CON = 0x4021;
    led_spi_sus = 0;
    return 0;
}

static u8 spi_dat_buf[12 * LED_NUM_MAX] __attribute__((aligned(4)));
extern void wdt_clear();
void deal_rgb_data()
{
    static u8 cnt = 0;
    u8 *p_rgb = spi_dat_buf;
    struct sys_event *event = NULL;
    cnt ++;
    if(cnt == 255){cnt = 0;}


#if 1
for(u8 i=0;i <LED_NUM_MAX;i++)
{
	led_rgb_to_12byte(cnt, 255 - cnt, 0, (u8 *)(&spi_dat_buf[i*12]));
}
#else
    led_rgb_to_24byte(cnt, 255 - cnt, 0, (u8 *)(&spi_dat_buf[0]));
    led_rgb_to_24byte(0, 0, cnt, (u8 *)(&spi_dat_buf[24]));
#endif

	//led_spi_send_rgbbuf_isr(spi_dat_buf, LED_NUM_MAX);    //中断的方式，建议用在发的数据量大的场合

	//led_spi_send_rgbbuf(spi_dat_buf, LED_NUM_MAX);
	//user_led_spi_send_rgbbuf_isr(spi_dat_buf, LED_NUM_MAX);

    os_taskq_post("rgb_data",1,p_rgb);
}

void send_rgb_data(void *p)
{
	static u8 switch_cnt=0;
    int msg[8];

#if 0//def USE_SPI_DRIVE_RGBLED
	spileds_init();
#else

    led_spi_init();	

    sys_timer_add(NULL,deal_rgb_data,5);
#endif
    while(1)
	{
		os_taskq_pend(NULL,msg,ARRAY_SIZE(msg));
		switch(msg[0])
		{
			case Q_USER:
			//		printf("-------------send_rgb_data \n");
			//user_led_spi_send_rgbbuf_isr(spi_dat_buf, LED_NUM_MAX);
			
			//led_spi_send_rgbbuf_isr(spi_dat_buf, LED_NUM_MAX);    //中断的方式，建议用在发的数据量大的场合
#if 1
			//  led_spi_send_rgbbuf((u8 *)msg[1], 2);        //等待的方式，建议用在发的数据量小的场合
#else
			led_spi_send_rgbbuf_isr(spi_dat_buf, 2);    //中断的方式，建议用在发的数据量大的场合
#endif
			break;
			default:
			break;
		}
	}
}
void led_spi_test(void)
{
    printf("******************  led spi test  *******************\n");
    led_spi_init();
    u8 cnt = 0;
    u8 pulse = 0;
    while (1) {
        cnt ++;
        led_rgb_to_24byte(cnt, 255 - cnt, 0, (u8 *)(&spi_dat_buf[0]));
        led_rgb_to_24byte(0, 0, cnt, (u8 *)(&spi_dat_buf[24]));
#if 1
        led_spi_send_rgbbuf(spi_dat_buf, 2);        //等待的方式，建议用在发的数据量小的场合
#else
        led_spi_send_rgbbuf_isr(spi_dat_buf, 2);    //中断的方式，建议用在发的数据量大的场合
#endif
        os_time_dly(2);
        wdt_clear();
    }
}
