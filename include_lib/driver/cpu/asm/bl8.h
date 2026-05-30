
#ifndef __YL22U8__
#define __YL22U8__

//===============================================================================//
//
//      sfr define
//
//===============================================================================//

#define hs_base            0x1f0000
#define ls_base            0x1e0000

#define __RW               volatile       // read write
#define __RO               volatile const // only read
#define __WO               volatile       // only write

#define __u8               unsigned int   // u8  to u32 special for struct
#define __u16              unsigned int   // u16 to u32 special for struct
#define __u32              unsigned int
#define __s16              short

// #define __s8(x)            char(x); char(reserved_1_##x); char(reserved_2_##x); char(reserved_3_##x)
// #define __s16(x)           short(x); short(reserved_1_##x)
// #define __s32(x)           int(x)

#define map_adr(grp, adr)  ((64 * grp + adr) * 4)     // grp(0x0-0xff), adr(0x0-0x3f)

//===============================================================================//
//
//      high speed sfr address define
//
//===============================================================================//

//............. 0x0200 - 0x02ff............ for sfc
typedef struct {
    __RW __u32 CON;
    __WO __u32 BAUD;
    __WO __u32 CODE;
    __WO __u32 BASE_ADR;
    __WO __u32 QUCNT;
} BL_SFC_TypeDef;

#define BL_SFC_BASE                     (hs_base + map_adr(0x02, 0x00))
#define BL_SFC                          ((BL_SFC_TypeDef    *)BL_SFC_BASE)

//............. 0x0300 - 0x03ff............ for sfc encrypt
typedef struct {
    __RW __u8  CON;
    __RW __u16 KEY;
    __WO __u32 UNENC_ADRH;
    __WO __u32 UNENC_ADRL;
    __WO __u32 LENC_ADRH;
    __WO __u32 LENC_ADRL;
} BL_SFCENC_TypeDef;

#define BL_SFCENC_BASE                  (hs_base + map_adr(0x03, 0x00))
#define BL_SFCENC                       ((BL_SFCENC_TypeDef *)BL_SFCENC_BASE)

//............. 0x0500 - 0x05ff............ for psram
//typedef struct {
//    __RW __u32 CON;
//    __WO __u32 BAUD;
//    __WO __u32 QUCNT;
//} BL_PSRAM_TypeDef;
//
//#define BL_PSRAM_BASE                   (hs_base + map_adr(0x05, 0x00))
//#define BL_PSRAM                        ((BL_PSRAM_TypeDef  *)BL_PSRAM_BASE)

//............. 0x1300 - 0x13ff............ for dcp
typedef struct {
    __RW __u32 CON;
    __RW __u32 ADR;
} BL_DCP_TypeDef;

#define BL_DCP_BASE                     (hs_base + map_adr(0x13, 0x00))
#define BL_DCP                          ((BL_DCP_TypeDef  *)BL_DCP_BASE)


//............. 0x1500 - 0x15ff............ for eq
typedef struct {
    __RW __u32 CON0;
    __RW __u32 CON1;
    __RW __u32 DATAI_ADR;
    __RW __u32 DATAO_ADR;
    __RW __u32 DATA_LEN;
    __RW __u32 FLT_ADR;

} BL_EQ_TypeDef;

#define BL_EQ_BASE                      (hs_base + map_adr(0x15, 0x00))
#define BL_EQ                           ((BL_EQ_TypeDef			*)BL_EQ_BASE)

//............. 0x1600 - 0x16ff............ for src
typedef struct {
    __RW __u32 CON0;
    __RW __u32 CON1;
    __RW __u32 CON2;
    __RW __u32 CON3;
    __RW __u32 IDAT_ADR;
    __RW __u32 IDAT_LEN;
    __RW __u32 ODAT_ADR;
    __RW __u32 ODAT_LEN;
    __RW __u32 FLTB_ADR;
} BL_SRC_TypeDef;

#define BL_SRC_BASE                     (hs_base + map_adr(0x16, 0x00))
#define BL_SRC                          ((BL_SRC_TypeDef			*)BL_SRC_BASE)

//............. 0x1700 - 0x17ff............ for fm
typedef struct {
    __RW __u32 CON;
    __RW __u32 BASE;
    __RW __u32 ADC_CON;
    __RW __u32 ADC_CON1;
    __RW __u32 HF_CON0;
    __RW __u32 HF_CON1;
    __RW __u32 HF_CRAM;
    __RW __u32 HF_CRAM2;
    __RW __u32 HF_DRAM;
    __RW __u32 LF_CON;
    __RW __u32 LF_RES;
    __RW __u32 FMRX_CON4;
    __RW __u32 FMRX_CON5;

    __RW __u32 TX_CON0;
    __RW __u32 TX_CON1;
    __RW __u32 TX_PILOT;
    __RW __u32 TX_SYN_GAIN;
    __RW __u32 TX_MUL;
    __RW __u32 TX_ADR;
    __RW __u32 TX_LEN;
    __RW __u32 TX_FREQ;
    __RW __u32 TX_BASE_ADR;
} BL_FM_TypeDef;

#define BL_FM_BASE                      (hs_base + map_adr(0x17, 0x00))
#define BL_FM                           ((BL_FM_TypeDef			*)BL_FM_BASE)


//............. 0x1800 - 0x18ff............ for wireless
typedef struct {
    __RW __u32 CON0;
    __RW __u32 CON3;
    __RW __u32 LOFC_CON;
    __RW __u32 LOFC_RES;
} BL_WL_TypeDef;

#define BL_WL_BASE                      (hs_base + map_adr(0x18, 0x00))
#define BL_WL                           ((BL_WL_TypeDef     *)BL_WL_BASE)

//===============================================================================//
//
//      low speed sfr address define
//
//===============================================================================//

//............. 0x0000 - 0x00ff............ for syscfg
typedef struct {
    __RW __u32 PWR_CON;
    __RW __u32 HTC_CON;
    __RW __u32 SYS_DIV;
    __RW __u32 CLK_CON0;
    __RW __u32 CLK_CON1;
    __RW __u32 CLK_CON2;
    __RW __u32 CLK_CON3;
    __RW __u32 RESERVED0[0x10 - 0x6 - 1];
    __RW __u32 PLL_CON;
    __RW __u32 PLL_CON1;
    __RW __u32 PLL_INTF;
    __RW __u32 PLL_DMAX;
    __RW __u32 PLL_DMIN;
    __RW __u32 PLL_DSTP;
    __RW __u32 PLL_CON2;
} BL_CLOCK_TypeDef;

#define BL_CLOCK_BASE                   (ls_base + map_adr(0x00, 0x00))
#define BL_CLOCK                        ((BL_CLOCK_TypeDef      *)BL_CLOCK_BASE)

typedef struct {
    __RW __u32 SRC;
} BL_RST_TypeDef;

#define BL_RST_BASE                  (ls_base + map_adr(0x00, 0x30))
#define BL_RST                       ((BL_RST_TypeDef     *)BL_RST_BASE)

//............. 0x0100 - 0x01ff............
typedef struct {
    __RW __u32 MODE_CON;
} BL_MODE_TypeDef;

#define BL_MODE_BASE                  (ls_base + map_adr(0x01, 0x00))
#define BL_MODE                       ((BL_MODE_TypeDef     *)BL_MODE_BASE)

//............. 0x0200 - 0x02ff............
typedef struct {
    __WO __u32 CHIP_ID;
    __RW __u32 MBIST_CON;
} BL_SYSTEM_TypeDef;

#define BL_SYSTEM_BASE                  (ls_base + map_adr(0x02, 0x00))
#define BL_SYSTEM                       ((BL_SYSTEM_TypeDef     *)BL_SYSTEM_BASE)

//............. 0x0400 - 0x07ff............
typedef struct {
    __RW __u32 CON;
    __RW __u32 CNT;
    __RW __u32 PRD;
    __RW __u32 PWM;
} BL_TIMER_TypeDef;

#define BL_TIMER0_BASE                  (ls_base + map_adr(0x04, 0x00))
#define BL_TIMER0                       ((BL_TIMER_TypeDef     *)BL_TIMER0_BASE)

#define BL_TIMER1_BASE                  (ls_base + map_adr(0x05, 0x00))
#define BL_TIMER1                       ((BL_TIMER_TypeDef     *)BL_TIMER1_BASE)

#define BL_TIMER2_BASE                  (ls_base + map_adr(0x06, 0x00))
#define BL_TIMER2                       ((BL_TIMER_TypeDef     *)BL_TIMER2_BASE)

#define BL_TIMER3_BASE                  (ls_base + map_adr(0x07, 0x00))
#define BL_TIMER3                       ((BL_TIMER_TypeDef     *)BL_TIMER3_BASE)

#define BL_TIMER4_BASE                  (ls_base + map_adr(0x08, 0x00))
#define BL_TIMER4                       ((BL_TIMER_TypeDef     *)BL_TIMER4_BASE)

#define BL_TIMER5_BASE                  (ls_base + map_adr(0x09, 0x00))
#define BL_TIMER5                       ((BL_TIMER_TypeDef     *)BL_TIMER5_BASE)



//............. 0x1000 - 0x10ff............
typedef struct {
    __RW __u32 CON;
    __RW __u32 VAL;
} BL_PCNT_TypeDef;

#define BL_PCNT_BASE                    (ls_base + map_adr(0x10, 0x00))
#define BL_PCNT                         ((BL_PCNT_TypeDef       *)BL_PCNT_BASE)

//............. 0x1100 - 0x11ff............
typedef struct {
    __RW __u32 CON;
    __RO __u32 NUM;
} BL_GPCNT_TypeDef;

#define BL_GPCNT_BASE                   (ls_base + map_adr(0x11, 0x00))
#define BL_GPCNT                        ((BL_GPCNT_TypeDef     *)BL_GPCNT_BASE)


//............. 0x1400 - 0x17ff............
typedef struct {
    __RW __u32 CON0;
    __RW __u32 CON1;
    __RW __u32 CON2;
    __WO __u32 CPTR;
    __WO __u32 DPTR;
    __RW __u32 CTU_CON;
    __WO __u32 CTU_CNT;
} BL_SD_TypeDef;

#define BL_SD0_BASE                     (ls_base + map_adr(0x14, 0x00))
#define BL_SD0                          ((BL_SD_TypeDef        *)BL_SD0_BASE)

#define BL_SD1_BASE                     (ls_base + map_adr(0x15, 0x00))
#define BL_SD1                          ((BL_SD_TypeDef        *)BL_SD1_BASE)

//............. 0x1800 - 0x18ff............
typedef struct {
    __RW __u32 CON0;
    __RW __u32 CON1;
    __WO __u32 EP0_CNT;
    __WO __u32 EP1_CNT;
    __WO __u32 EP2_CNT;
    __WO __u32 EP3_CNT;
    __WO __u32 EP4_CNT;
    __WO __u32 EP0_ADR;
    __WO __u32 EP1_TADR;
    __WO __u32 EP1_RADR;
    __WO __u32 EP2_TADR;
    __WO __u32 EP2_RADR;
    __WO __u32 EP3_TADR;
    __WO __u32 EP3_RADR;
    __WO __u32 EP4_TADR;
    __WO __u32 EP4_RADR;
} BL_USB_TypeDef;

#define BL_USB_BASE                     (ls_base + map_adr(0x18, 0x00))
#define BL_USB                          ((BL_USB_TypeDef       *)BL_USB_BASE)

//............. 0x1900 - 0x19ff............
typedef struct {
    __RW __u32 WLA_CON0 ;
    __RW __u32 WLA_CON1 ;
    __RW __u32 WLA_CON2 ;
    __RW __u32 WLA_CON3 ;
    __RW __u32 WLA_CON4 ;
    __RW __u32 WLA_CON5 ;
    __RW __u32 WLA_CON6 ;
    __RW __u32 WLA_CON7 ;
    __RW __u32 WLA_CON8 ;
    __RW __u32 WLA_CON9 ;
    __RW __u32 WLA_CON10;
    __RW __u32 WLA_CON11;
    __RW __u32 WLA_CON12;
    __RW __u32 WLA_CON13;
    __RW __u32 WLA_CON14;
    __RW __u32 WLA_CON15;
    __RW __u32 WLA_CON16;
    __RW __u32 WLA_CON17;
    __RW __u32 WLA_CON18;
    __RW __u32 WLA_CON19;
    __RW __u32 WLA_CON20;
    __RW __u32 WLA_CON21;
    __RW __u32 WLA_CON22;
    __RW __u32 WLA_CON23;
    __RW __u32 WLA_CON24;
    __RW __u32 WLA_CON25;
    __RW __u32 WLA_CON26;
    __RW __u32 WLA_CON27;
    __RW __u32 WLA_CON28;
    __RW __u32 WLA_CON29;
    __RO __u32 WLA_CON30;
    __RO __u32 WLA_CON31;
    __RO __u32 WLA_CON32;
    __RO __u32 WLA_CON33;
    __RO __u32 WLA_CON34;
    __RO __u32 WLA_CON35;
    __RO __u32 WLA_CON36;
    __RO __u32 WLA_CON37;
    __RO __u32 WLA_CON38;
    __RO __u32 WLA_CON39;
    __RO __u32 RESERVED0[0x30 - 0x27 - 1];
    __RW __u32 DAA_CON0;
    __RW __u32 DAA_CON1;
    __RW __u32 DAA_CON2;
    __RW __u32 DAA_CON3;
    __RW __u32 DAA_CON4;
    __RO __u32 RESERVED1[0x37 - 0x34 - 1];
    __RW __u32 DAA_CON7;
    __RW __u32 ADA_CON0;
    __RW __u32 ADA_CON1;
    __RW __u32 ADA_CON2;
    __RW __u32 ADA_CON3;
    __RW __u32 ADA_CON4;
} BL_ANA_TypeDef;

#define BL_ANA_BASE                     (ls_base + map_adr(0x19, 0x00))
#define BL_ANA                          ((BL_ANA_TypeDef       *)BL_ANA_BASE)

//............. 0x1c00 - 0x1eff............
typedef struct {
    __RW __u32 CON;
    __WO __u32 BAUD;
    __RW __u32 BUF;
    __WO __u32 ADR;
    __WO __u32 CNT;
} BL_SPI_TypeDef;

#define BL_SPI0_BASE                    (ls_base + map_adr(0x1c, 0x00))
#define BL_SPI0                         ((BL_SPI_TypeDef      *)BL_SPI0_BASE)

#define BL_SPI1_BASE                    (ls_base + map_adr(0x1d, 0x00))
#define BL_SPI1                         ((BL_SPI_TypeDef      *)BL_SPI1_BASE)

#define BL_SPI2_BASE                    (ls_base + map_adr(0x1e, 0x00))
#define BL_SPI2                         ((BL_SPI_TypeDef      *)BL_SPI2_BASE)

//............. 0x2000 - 0x22ff............
typedef struct {
    __RW __u16 CON0;
    __RW __u16 CON1;
    __WO __u16 BAUD;
    __RW __u8  BUF;
    __RW __u32 OTCNT;
    __RW __u32 TXADR;
    __WO __u16 TXCNT;
    __RW __u32 RXSADR;
    __RW __u32 RXEADR;
    __RW __u32 RXCNT;
    __RO __u16 HRXCNT;
} BL_UART_TypeDef;

#define BL_UART0_BASE                   (ls_base + map_adr(0x20, 0x00))
#define BL_UART0                        ((BL_UART_TypeDef       *)BL_UART0_BASE)

#define BL_UART1_BASE                   (ls_base + map_adr(0x21, 0x00))
#define BL_UART1                        ((BL_UART_TypeDef       *)BL_UART1_BASE)

#define BL_UART2_BASE                   (ls_base + map_adr(0x22, 0x00))
#define BL_UART2                        ((BL_UART_TypeDef      *)BL_UART2_BASE)

//............. 0x2400 - 0x24ff............
typedef struct {
    __RW __u16 CON0;
    __RW __u8  BUF;
    __WO __u8  BAUD;
    __RW __u16 CON1;
} BL_IIC_TypeDef;

#define BL_IIC_BASE                     (ls_base + map_adr(0x24, 0x00))
#define BL_IIC                          ((BL_IIC_TypeDef       *)BL_IIC_BASE)

//............. 0x2800 - 0x28ff............
typedef struct {
    __RW __u32 CON;
    __WO __u32 DAT0;
    __WO __u32 DAT1;
    __RW __u32 BUF;
    __WO __u32 ADR;
    __WO __u32 CNT;
} BL_PAP_TypeDef;

#define BL_PAP_BASE                     (ls_base + map_adr(0x28, 0x00))
#define BL_PAP                          ((BL_PAP_TypeDef       *)BL_PAP_BASE)

//............. 0x2b00 - 0x2bff............
typedef struct {
    __RW __u32 CON;
    __RO __u32 SR_CNT;
    __RW __u32 IO_CON;
    __RW __u32 DMA_CON;
    __RW __u32 DMA_LEN;
    __WO __u32 DAT_ADR;
    __WO __u32 INF_ADR;
    __RO __u32 CSB0;
    __RO __u32 CSB1;
    __RO __u32 CSB2;
    __RO __u32 CSB3;
    __RO __u32 CSB4;
    __RO __u32 CSB5;
} BL_SS_TypeDef;

#define BL_SS_BASE                   (ls_base + map_adr(0x2b, 0x00))
#define BL_SS                        ((BL_SS_TypeDef      *)BL_SS_BASE)

//............. 0x2c00 - 0x2cff............
typedef struct {
    __RW __u8  CON;
    __RW __u8  DAT;
    __RW __u8  SMP;
} BL_RDEC_TypeDef;

#define BL_RDEC0_BASE                   (ls_base + map_adr(0x2c, 0x00))
#define BL_RDEC0                        ((BL_RDEC_TypeDef       *)BL_RDEC0_BASE)

#define BL_RDEC1_BASE                   (ls_base + map_adr(0x44, 0x00))
#define BL_RDEC1                        ((BL_RDEC_TypeDef       *)BL_RDEC1_BASE)

#define BL_RDEC2_BASE                   (ls_base + map_adr(0x45, 0x00))
#define BL_RDEC2                        ((BL_RDEC_TypeDef       *)BL_RDEC2_BASE)

//............. 0x2d00 - 0x2dff............
typedef struct {
    __RW __u16 CON;
    __RW __u8  SMR;
    __RW __u32 ADR;
    __RW __u32 LEN;
} BL_PLNK_TypeDef;

#define BL_PLNK_BASE                    (ls_base + map_adr(0x2d, 0x00))
#define BL_PLNK                         ((BL_PLNK_TypeDef     *)BL_PLNK_BASE)


//............. 0x2e00 - 0x2eff............
typedef struct {
    __RW __u16 CON0;
    __RW __u16 CON1;
    __RW __u8  CON2;
    __RW __u8  CON3;
    __WO __u32 ADR0;
    __WO __u32 ADR1;
    __WO __u32 ADR2;
    __WO __u32 ADR3;
    __WO __u16 LEN;
} BL_ALNK_TypeDef;

#define BL_ALNK0_BASE                   (ls_base + map_adr(0x2e, 0x00))
#define BL_ALNK0                        ((BL_ALNK_TypeDef    *)BL_ALNK0_BASE)

#define BL_ALNK1_BASE                   (ls_base + map_adr(0x33, 0x00))
#define BL_ALNK1                        ((BL_ALNK_TypeDef    *)BL_ALNK1_BASE)

//............. 0x2f00 - 0x2fff............
typedef struct {
    __RW __u32(DAC_CON);
    __RW __u32(DAC_ADR);
    __RW __u16(DAC_LEN);
    __RW __u16(DAC_PNS);
    __RW __u16(DAC_HRP);
    __RW __u16(DAC_SWP);
    __RW __u16(DAC_SWN);
    __RO __u32(RESERVED7);
    __RW __u32(DAC_VL0);
    __RW __u32(RESERVED8);
    __RW __u32(DAC_TM0);
    __RW __u32(RESERVED9);
    __RW __u16(RESERVED10);
    __RW __s16(DAC_DTB);
    __RW __s16(RESERVED11);
    __WO __u32(DAC_DPD);
    __WO __u16(DAC_COP);
    __RW __u32(ADC_CON);
    __RW __u32(ADC_ADR);
    __RW __u16(ADC_LEN);
    __RW __u16(ADC_PNS);
    __RW __u16(ADC_HWP);
    __RW __u16(ADC_SRP);
    __RW __u16(ADC_SRN);
} BL_AUDIO_TypeDef;

#define BL_AUDIO_BASE                   (ls_base + map_adr(0x2f, 0x00))
#define BL_AUDIO                        ((BL_AUDIO_TypeDef   *)BL_AUDIO_BASE)

//............. 0x3000 - 0x30ff............
typedef struct {
    __RW __u32 TMR0_CON;
    __RW __u32 TMR0_CNT;
    __RW __u32 TMR0_PR;
    __RW __u32 TMR1_CON;
    __RW __u32 TMR1_CNT;
    __RW __u32 TMR1_PR;
    __RW __u32 TMR2_CON;
    __RW __u32 TMR2_CNT;
    __RW __u32 TMR2_PR;
    __RW __u32 TMR3_CON;
    __RW __u32 TMR3_CNT;
    __RW __u32 TMR3_PR;
    __RW __u32 TMR4_CON;
    __RW __u32 TMR4_CNT;
    __RW __u32 TMR4_PR;
    __RW __u32 TMR5_CON;
    __RW __u32 TMR5_CNT;
    __RW __u32 TMR5_PR;
    __RW __u32 TMR6_CON;
    __RW __u32 TMR6_CNT;
    __RW __u32 TMR6_PR;
    __RW __u32 TMR7_CON;
    __RW __u32 TMR7_CNT;
    __RW __u32 TMR7_PR;
    __RW __u32 FPIN_CON;
    __RW __u32 CH0_CON0;
    __RW __u32 CH0_CON1;
    __RW __u32 CH0_CMPH;
    __RW __u32 CH0_CMPL;
    __RW __u32 CH1_CON0;
    __RW __u32 CH1_CON1;
    __RW __u32 CH1_CMPH;
    __RW __u32 CH1_CMPL;
    __RW __u32 CH2_CON0;
    __RW __u32 CH2_CON1;
    __RW __u32 CH2_CMPH;
    __RW __u32 CH2_CMPL;
    __RW __u32 CH3_CON0;
    __RW __u32 CH3_CON1;
    __RW __u32 CH3_CMPH;
    __RW __u32 CH3_CMPL;
    __RW __u32 CH4_CON0;
    __RW __u32 CH4_CON1;
    __RW __u32 CH4_CMPH;
    __RW __u32 CH4_CMPL;
    __RW __u32 CH5_CON0;
    __RW __u32 CH5_CON1;
    __RW __u32 CH5_CMPH;
    __RW __u32 CH5_CMPL;
    __RW __u32 CH6_CON0;
    __RW __u32 CH6_CON1;
    __RW __u32 CH6_CMPH;
    __RW __u32 CH6_CMPL;
    __RW __u32 CH7_CON0;
    __RW __u32 CH7_CON1;
    __RW __u32 CH7_CMPH;
    __RW __u32 CH7_CMPL;
    __RW __u32 MCPWM_CON0;
} BL_MCPWM_TypeDef;

#define BL_MCPWM_BASE                   (ls_base + map_adr(0x30, 0x00))
#define BL_MCPWM                        ((BL_MCPWM_TypeDef  *)BL_MCPWM_BASE)

//............. 0x3100 - 0x31ff............
typedef struct {
    __RW __u32 CON;
    __RO __u32 RES;
} BL_ADC_TypeDef;

#define BL_ADC_BASE                     (ls_base + map_adr(0x31, 0x00))
#define BL_ADC                          ((BL_ADC_TypeDef       *)BL_ADC_BASE)

//............. 0x3200 - 0x32ff............
typedef struct {
    __RW __u32 RFLT_CON;
} BL_IR_TypeDef;

#define BL_IR_BASE                      (ls_base + map_adr(0x32, 0x00))
#define BL_IR                           ((BL_IR_TypeDef         *)BL_IR_BASE)

//............. 0x3300 - 0x33ff............
// Used by ALNK1

//............. 0x3400 - 0x34ff............
typedef struct {
    __RW __u32 CON;
} BL_OSA_TypeDef;

#define BL_OSA_BASE                     (ls_base + map_adr(0x34, 0x00))
#define BL_OSA                          ((BL_OSA_TypeDef          *)BL_OSA_BASE)

//............. 0x3500 - 0x35ff............
typedef struct {
    __WO __u32 FIFO;
    __RW __u32 REG;
} BL_CRC_TypeDef;

#define BL_CRC_BASE                     (ls_base + map_adr(0x35, 0x00))
#define BL_CRC                          ((BL_CRC_TypeDef       *)BL_CRC_BASE)


//............. 0x3600 - 0x36ff............
typedef struct {
    __WO __u32 CON;
    __RW __u32 NUM;
} BL_LRCT_TypeDef;

#define BL_LRCT_BASE                    (ls_base + map_adr(0x36, 0x00))
#define BL_LRCT                         ((BL_LRCT_TypeDef     *)BL_LRCT_BASE)

//............. 0x3700 - 0x37ff............
typedef struct {
    __WO __u32 CON;
    __RO __u32 RESERVED[8 - 0 - 1];
    __WO __u32 ME;
} BL_EFUSE_TypeDef;

#define BL_EFUSE_BASE                   (ls_base + map_adr(0x37, 0x00))
#define BL_EFUSE                        ((BL_EFUSE_TypeDef     *)BL_EFUSE_BASE)

//............. 0x3b00 - 0x3bff............
typedef struct {
    __RO __u32 R64L;
    __RO __u32 R64H;
} BL_RAND_TypeDef;

#define BL_RAND_BASE                    (ls_base + map_adr(0x3b, 0x00))
#define BL_RAND                         ((BL_RAND_TypeDef   *)BL_RAND_BASE)

//............. 0x3c00 - 0x3cff............
typedef struct {
    __RW __u32 CON0;
    __RW __u16 CON1;
    __RW __u32 ADR;
} BL_CTM_TypeDef;

#define BL_CTM_BASE                     (ls_base + map_adr(0x3c, 0x00))
#define BL_CTM                          ((BL_CTM_TypeDef    *)BL_CTM_BASE)


//............. 0x3e00 - 0x3eff............ for p33
typedef struct {
    __RW __u32 PMU_CON;
    __RW __u32 RTC_CON;
    __RW __u32 SPI_CON;
    __RW __u32 SPI_DAT;
} BL_P33_TypeDef;

#define BL_P33_BASE                 (ls_base + map_adr(0x3e, 0x00))
#define BL_P33                      ((BL_P33_TypeDef        *)BL_P33_BASE)

//............. 0x3f00 - 0x3fff............ for dma
typedef struct {
    __RW __u32 PRI0;
    __RW __u32 PRI1;
    __RW __u32 PRI2;
    __RW __u32 PRI3;
    __RW __u32 RESERVED0[0x08 - 0x03 - 1];
    __RW __u32 MSG;
    __RO __u32 MSG_CH;
    __RW __u32 RDL;
    __RW __u32 RDH;
    __RW __u32 WRL;
    __RW __u32 WRH;

} BL_DMA_TypeDef;

#define BL_DMA_BASE                 (ls_base + map_adr(0x3f, 0x00))
#define BL_DMA                      ((BL_DMA_TypeDef        *)BL_DMA_BASE)

//............. 0x4000 - 0x40ff............

//............. 0x4100 - 0x41ff............ for lsb peri(spi0/sd0)
typedef struct {
    __RW __u8  ENCCON ;
    __WO __u16 ENCKEY ;
    __WO __u16 ENCADR ;
} BL_PERIENC_TypeDef;

#define BL_PERIENC_BASE             (ls_base + map_adr(0x41, 0x00))
#define BL_PERIENC                  ((BL_PERIENC_TypeDef *)BL_PERIENC_BASE)

//............. 0x4200 - 0x42ff............ for sbc
typedef struct {
    __RW __u32 CON0;
    __WO __u32 DEC_SRC_ADR;
    __WO __u32 DEC_DST_ADR;
    __WO __u32 DEC_PCM_WCNT;
    __WO __u32 DEC_INBUF_LEN;
    __WO __u32 ENC_SRC_ADR;
    __WO __u32 ENC_DST_ADR;
    __RO __u32 DEC_DST_BASE;
    __WO __u32 RAM_CFG;

} BL_SBC_TypeDef;

#define BL_SBC_BASE                   (ls_base + map_adr(0x42, 0x00))
#define BL_SBC                        ((BL_SBC_TypeDef *)BL_SBC_BASE)

//............. 0x4300 - 0x43ff............ for aes
typedef struct {
    __RW __u32 CON;
    __RW __u32 DATIN;
    __WO __u32 KEY;
    __RW __u32 ENCRES0;
    __RW __u32 ENCRES1;
    __RW __u32 ENCRES2;
    __RW __u32 ENCRES3;
    __WO __u32 NONCE;
    __WO __u8  HEADER;
    __WO __u32 SRCADR;
    __WO __u32 DSTADR;
    __WO __u32 CTCNT;
    __WO __u32 TAGLEN;
    __RO __u32 TAGRES0;
    __RO __u32 TAGRES1;
    __RO __u32 TAGRES2;
    __RO __u32 TAGRES3;
} BL_AES_TypeDef;

#define BL_AES_BASE               (ls_base + map_adr(0x43, 0x00))
#define BL_AES                    ((BL_AES_TypeDef *)BL_AES_BASE)

//............. 0x4400 - 0x44ff............
//Used by rdec1

//............. 0x4500 - 0x45ff............
//Used by rdec2







//............. 0x0100 - 0x01ff............ for port
typedef struct {
    __RW __u32 OUT;
    __RO __u32 IN;
    __RW __u32 DIR;
    __RW __u32 DIE;
    __RW __u32 PU;
    __RW __u32 PD;
    __RW __u32 HD0;
    __RW __u32 HD;
    __RW __u32 DIEH;
} BL_PORT_FLASH_TypeDef;

#define BL_PORTA_BASE                   (ls_base + map_adr(0x50, 0x00))
#define BL_PORTA                        ((BL_PORT_FLASH_TypeDef *)BL_PORTA_BASE)

#define BL_PORTB_BASE                   (ls_base + map_adr(0x50, 0x10))
#define BL_PORTB                        ((BL_PORT_FLASH_TypeDef *)BL_PORTB_BASE)

#define BL_PORTC_BASE                   (ls_base + map_adr(0x50, 0x20))
#define BL_PORTC                        ((BL_PORT_FLASH_TypeDef *)BL_PORTC_BASE)

#define BL_PORTD_BASE                   (ls_base + map_adr(0x50, 0x30))
#define BL_PORTD                        ((BL_PORT_FLASH_TypeDef *)BL_PORTD_BASE)

typedef struct {
    __RW __u32 CON0;
    __RW __u32 CON1;
} BL_USB_IO_TypeDef;

#define BL_USB_IO_BASE                  (ls_base + map_adr(0x51, 0x00))
#define BL_USB_IO                       ((BL_USB_IO_TypeDef    *)BL_USB_IO_BASE)


typedef struct {
    __RW __u32 CON0;
    __RW __u32 CON1;
    __RW __u32 CON2;
    __RW __u32 CON3;
} BL_WAKEUP_TypeDef;

#define BL_WAKEUP_BASE               (ls_base + map_adr(0x51, 0x02))
#define BL_WAKEUP                    ((BL_WAKEUP_TypeDef			*)BL_WAKEUP_BASE)

typedef struct {
    __RW __u32 CON0;
    __RW __u32 CON1;
    __RW __u32 CON2;
    __RW __u32 CON3;
    __RW __u32 CON4;
    __RW __u32 CON5;
} BL_IOMAP_TypeDef;

#define BL_IOMAP_BASE                   (ls_base + map_adr(0x51, 0x06))
#define BL_IOMAP                        ((BL_IOMAP_TypeDef      *)BL_IOMAP_BASE)

typedef struct {
    __RW __u32 CON0;
    __RW __u32 CON1;
    __RW __u32 CON2;
    __RW __u32 CON3;
    __RW __u32 BRI_PRDL;
    __RW __u32 BRI_PRDH;
    __RW __u32 BRI_DUTY0L;
    __RW __u32 BRI_DUTY0H;
    __RW __u32 BRI_DUTY1L;
    __RW __u32 BRI_DUTY1H;
    __RW __u32 PRD_DIVL;
    __RW __u32 DUTY0;
    __RW __u32 DUTY1;
    __RW __u32 DUTY2;
    __RW __u32 DUTY3;
    __RO __u32 CNT_RD;
} BL_PLED_TypeDef;

#define BL_PLED_BASE                   (ls_base + map_adr(0x52, 0x00))
#define BL_PLED                        ((BL_PLED_TypeDef      *)BL_PLED_BASE)

typedef struct {
    __RW __u32 CON0;
    __RW __u32 SEG_IOEN0;
    __RW __u32 SEG_IOEN1;
} BL_LCD_TypeDef;

#define BL_LCD_BASE                   (ls_base + map_adr(0x53, 0x00))
#define BL_LCD                        ((BL_LCD_TypeDef      *)BL_LCD_BASE)
//.............  Full Speed USB ...................
#define FADDR                   0x00
#define POWER                   0x01
#define INTRTX1                 0x02
#define INTRTX2                 0x03
#define INTRRX1                 0x04
#define INTRRX2                 0x05
#define INTRUSB                 0x06
#define INTRTX1E                0x07
#define INTRTX2E                0x08
#define INTRRX1E                0x09
#define INTRRX2E                0x0a
#define INTRUSBE                0x0b
#define FRAME1                  0x0c
#define FRAME2                  0x0d
#define INDEX                   0x0e
#define DEVCTL                  0x0f
#define TXMAXP                  0x10
#define CSR0                    0x11
#define TXCSR1                  0x11
#define TXCSR2                  0x12
#define RXMAXP                  0x13
#define RXCSR1                  0x14
#define RXCSR2                  0x15
#define COUNT0                  0x16
#define RXCOUNT1                0x16
#define RXCOUNT2                0x17
#define TXTYPE                  0x18
#define TXINTERVAL              0x19
#define RXTYPE                  0x1a
#define RXINTERVAL              0x1b

#endif /* #ifndef __YL22U8__ */



