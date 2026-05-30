
#include "asm/iic_hw.h"
#include "asm/iic_soft.h"
#include "app_config.h"
#include <stdio.h>
#include "ACM6753.h"


#ifdef ACM6753

static soft_iic_dev iic = 0;
#define iic_init()                       	soft_iic_init(iic)
#define iic_uninit()                     	soft_iic_uninit(iic)
#define IIC_Start_Singnal()                      	soft_iic_start(iic)
#define IIC_Stop_Singnal()                         	soft_iic_stop(iic)
#define IIC_Write_Byte(byte)              	soft_iic_tx_byte(iic, byte)
#define iic_revbyte(ack)               		soft_iic_rx_byte(iic, ack)

#define iic_start()                      	soft_iic_start(iic)
#define iic_stop()                       	soft_iic_stop(iic)
#define iic_sendbyte(byte)              	soft_iic_tx_byte(iic, byte)
#define iic_revbyte(ack)               		soft_iic_rx_byte(iic, ack)

#define ACM6753_IIC_ADDR 0xd0

#if(ACM6753_BLDC_TYPE==MOTOR_18V_A_20W)

#define MAX_SPEED 450// 125*5 ???==525?
#define MIN_SPEED 64

const u8 m_reg_tab_initialization[][2] = {
   /* {0x19, 0x04},

    {0xfc, 0x67},

    {0xfd, 0x67},

    {0xfe, 0x53},
    {0x03, 0x80},
    {0x20, 0xbe},
    {0x22, 0x4e},
    {0x2c, 0x9c},
    {0x2d, 0x99},
    {0x2e, 0x83},
    {0x2f, 0xe4},
    {0x30, 0x3b},
    {0x31, 0x9e},
    {0x32, 0x94},
    {0x33, 0x8f},
    {0x35, 0x03},
    {0x37, 0x28},
    {0x82, 0x3c},*/

    {0x01, 0x3f},
   {0x02, 0xe2},

    {0x19, 0x04},

    {0xfc, 0x67},

    {0xfd, 0x67},

    {0xfe, 0x53},
    {0x03, 0x80},
    {0x20, 0xbe},
    {0x22, 0x4e},
    {0x27, 0x04},
    {0x2c, 0x9c},
    {0x2d, 0x95},
    {0x2e, 0xa3},
    {0x2f, 0xe5},
    {0x30, 0x3e},
    {0x31, 0x9e},
    {0x32, 0x86},
    {0x33, 0x8e},
    {0x35, 0x03},
    {0x37, 0x28},
    {0x46, 0x83},
    {0x01, 0x00},
    {0x02, 0xe0},



	
};
#elif(ACM6753_BLDC_TYPE==MOTOR_12V_B_20W)
#define MAX_SPEED 500// 125*5 ???==525?
const u8 m_reg_tab_initialization[][2] = {

    {0x19, 0x04},
    {0xfc, 0x67},
    {0xfd, 0x67},
    {0xfe, 0x53},
    {0x03, 0x80},
    {0x20, 0x7d},
    {0x22, 0x1d},
    {0x2c, 0x9c},
    {0x2d, 0x24},
    {0x2e, 0xa3},
    {0x2f, 0x0c},
    {0x30, 0x3b},
    {0x31, 0x40},
    {0x32, 0x56},
    {0x33, 0x90},
    {0x35, 0x23},
    {0x37, 0x2d},
    {0x3d, 0x80},
    {0x43, 0x04},
    {0x46, 0x83},
    {0x01, 0x00},
    {0x02, 0xe2},
};

#endif
//***********************IIC_Start_Singnal, IIC_Write_Byte, IIC_Get_Ask_Singnal, IIC_Stop_Singnal... refer to your own os driver
//implement***********************/
u8 i2cWriteOneByte(u8 reg, u8 data)
{
    u8 i;
   u8 add=ACM6753_IIC_ADDR;
    IIC_Start_Singnal();
    if (IIC_Write_Byte(add)==0) {
       printf("1 SlaveAddress_err %x\n", add);
        IIC_Stop_Singnal();
        return 0;
    }

    if (IIC_Write_Byte(reg)==0) {
        printf("2 SlaveAddress_err %x\n", reg);
        IIC_Stop_Singnal();
        return 0;
    }

    if (IIC_Write_Byte(data)==0) {
        printf("3 SlaveAddress_err %x\n", data);
        IIC_Stop_Singnal();
        return 0;
    }
    IIC_Stop_Singnal();
    return 1;
}



u8 ACM6753_Write_one_REG(u8 reg,  u8 reg_Data)
{

    if (i2cWriteOneByte(reg, reg_Data))
		return 1;

	return 0;
}

void ACM6753_speed(u16 speed)
{
u16 temp=speed*MAX_SPEED/255;
 u8 low_byte_speed=0xe2|(temp&BIT(0));
 u8 high_byte_speed=temp>>1;
 if((high_byte_speed<MIN_SPEED/2)&&speed)
 	high_byte_speed=MIN_SPEED/2;
ACM6753_Write_one_REG(0x01,high_byte_speed);
ACM6753_Write_one_REG(0x02,low_byte_speed);

printf("ACM6753_speed=%d reg 0x02=%x reg 0x01:%x \n",speed,low_byte_speed,high_byte_speed);

}


//***********************os_delay_ms... refer to your own os driver implement***********************/
void ACM6753_init(void)
{
    int i;

    // TBD.... power up PVDD, DVDD, then pull up PDNz, delay 5ms
	iic_init()	;

	    for (i = 0; i < (sizeof(m_reg_tab_initialization) / 2); i++)
	      {
                       if(ACM6753_Write_one_REG(m_reg_tab_initialization[i][0], m_reg_tab_initialization[i][1]) == FALSE)
                   	{

		   printf("ACM6753_init error   %x\n",m_reg_tab_initialization[i][1]);
                   	}
			else
		printf("ACM6753_init reg%x %x\n",m_reg_tab_initialization[i][0],m_reg_tab_initialization[i][1]);

              }

	//	ACM6753_Write_one_REG(0x01,200);
//    ACM6753_Write_REG(ACM6753_IIC_ADDR, (sizeof(m_reg_tab_initialization) / 2), &m_reg_tab_initialization[0]);  // ACM6753_initialization registers
}
#endif
