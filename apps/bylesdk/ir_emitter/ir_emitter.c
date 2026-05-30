#include "cpu.h"
#include "gpio.h"
#include "common/app_common.h"
#include "app_config.h"
#include "timer.h"
#include "os/os_api.h"
#include "ble_app.h"
#include "app_action.h"
#include "asm/clock.h"
#include "audio_dec.h"
#include "byle_include.h"

#if BYLE_IR_EMITTER_ENABLE

#if (IR_LIB_TYPE == lib_irB)
#include "lib_irB.h"
#endif

#if (IR_LIB_TYPE == lib_irA || IR_LIB_TYPE == lib_irC)
#include "lib_irA.h"
#endif

#include "byle_kws_app.h"

/*******************************************************************************
 * yk :
*******************************************************************************/
#ifndef IR_EMITTER_PWM_TIMER
#define IR_EMITTER_PWM_TIMER 				BL_TIMER4
#endif

#ifndef IR_EMITTER_PWM_OUTPUT_CHANNEL
#define IR_EMITTER_PWM_OUTPUT_CHANNEL 		USE_OUTPUT_CHANNEL_0
#endif

#ifndef IR_EMITTER_PWM_FRE
#define IR_EMITTER_PWM_FRE 					38000 //
#endif

#ifndef IR_EMITTER_IRQ_IDX
#define IR_EMITTER_TIMER 					BL_TIMER0
#define IR_EMITTER_IRQ_IDX 					IRQ_TIME0_IDX
#endif

#if (IR_EMITTER_IRQ_IDX == IRQ_TIME4_IDX)
#define IR_EMITTER_TIMER 					TIMER4
#define IR_EMITTER_TIME_REG 				BL_TIMER4
#define TMR_CAP_IOS 						20
#elif (IR_EMITTER_IRQ_IDX == IRQ_TIME1_IDX)
#define IR_EMITTER_TIMER 					TIMER1
#define IR_EMITTER_TIME_REG 				BL_TIMER1
#define TMR_CAP_IOS 						17
#elif (IR_EMITTER_IRQ_IDX == IRQ_TIME0_IDX)
#define IR_EMITTER_TIMER 					TIMER0
#define IR_EMITTER_TIME_REG 				BL_TIMER0
#define TMR_CAP_IOS 						16
#elif (IR_EMITTER_IRQ_IDX == IRQ_TIME2_IDX)
#define IR_EMITTER_TIMER 					TIMER2
#define IR_EMITTER_TIME_REG 				BL_TIMER2
#define TMR_CAP_IOS 						18
#elif (IR_EMITTER_IRQ_IDX == IRQ_TIME3_IDX)
#define IR_EMITTER_TIMER 					TIMER3
#define IR_EMITTER_TIME_REG 				BL_TIMER3
#define TMR_EMITTER_CAP_IOS 				19
#elif (IR_EMITTER_IRQ_IDX == IRQ_TIME5_IDX)
#define IR_EMITTER_TIMER 					TIMER5
#define IR_EMITTER_TIME_REG 				BL_TIMER5
#define TMR_EMITTER_CAP_IOS 				21
#endif

/*******************************************************************************
 * yk :
*******************************************************************************/
#if KWS_TONE_EN
#define WAIT_IR_SEND_TO_TONE
#endif

s_ir_send_arrays g_ir_arrays;
IR_EMITTER_INFO ir_emtter_info;
IR_LEARN_INFO ir_learn_info;
static AcInputParamType airInfo = {0};
#ifdef WAIT_IR_SEND_TO_TONE
OS_SEM ir_send_sem;
#endif
OS_SEM ir_task_sem;
u16 ir_status = IR_IDLE;
static u16 ir_emitter_check_timer = 0;
static u8 send_cnt = 0;
static u8 IrLib_ok = 0;

#if (IR_LIB_TYPE == lib_irC)

#define MAX_BRAND_NUM 37
static const uint16_t PPCODE_TAB[36][5] = {
    {79, 62, 36, 22, 169},     // 格力,美的,海尔,奥克斯，三星
    {79, 77, 326, 340, 342},   // 格力
    {49, 284, 44, 46},         // 美的
    {310, 49},                 // 小天鹅
    {410, 113, 134, 111, 130}, // 海信
    {410, 113, 134, 111, 130}, // 科龙，
    {3},                       // TCL
    {40, 30, 37, 29, 38},      // 海尔
    {72, 99},                  // 月兔
    {236, 241, 717, 718},      // 日立
    {23},                      // 奥克斯，
    {6, 10, 154, 14},          // 志高
    {195, 208, 193, 88},       // 松下
    {229, 317, 691, 227, 226}, // 大金
    {177, 302, 647},           // 小米
    {169, 161},                // 三星
    {702, 249, 251, 112, 247}, // 长虹，
    {154, 103, 331, 151, 649}, // 三菱重工
    {101, 321, 99, 96},        // 华凌
    {101, 13, 349, 650},       // 康佳
    {154, 103, 331, 151, 649}, // 三菱电机
    {69, 353, 354},            // 格兰仕空调
    {309, 292},                // 扬子空调
    {338, 729},                // 创维空调
    {97, 284},                 // 东芝空调
    {322, 188, 175, 232, 387}, // 三洋空调
    {90, 95, 86, 88},          // LG 空调
    {296, 297, 735, 736},      // 约克空调
    {177, 255, 175, 256},      // 樱花空调
    {354, 621},                // 内田空调
    {81, 84, 85},              // 新科空调
    {114},                     // 华宝空调
    {657, 239, 266, 690},      // 长岭空调
    {267},                     // 乐华空调
    {68, 667, 665, 886},       // 麦克维尔空调
    {801},                     // 飞利浦空调
};

#define MAX_search_BRAND_NUM 142
const uint16_t search_tab[MAX_search_BRAND_NUM][5] = {
    {79, 77, 49, 942, 943},
    {79, 49, 32, 22, 253},
    {74, 65, 42, 19, 249},
    {341, 55, 39, 16, 188},
    {76, 57, 36, 23, 702},
    {78, 54, 37, 20, 857},
    {635, 344, 259, 400, 112},
    {340, 97, 31, 24, 254},
    {73, 53, 314, 351, 250},
    {637, 51, 325, 18, 838},
    {636, 50, 33, 25, 252},
    {77, 56, 347, 350, 859},
    {75, 52, 30, 26, 177},
    {342, 47, 43, 27, 884},
    {326, 328, 260, 404, 251},
    {343, 63, 258, 15, 246},
    {333, 345, 327, 17, 732},
    {384, 64, 41, 863, 134},
    {638, 346, 40, 46, 45},
    {650, 60, 348, 257, 248},
    {750, 58, 29, 265, 349},
    {275, 59, 304, 247, 38},
    {715, 61, 673, 62, 865},
    {44, 48, 28, 852, 854},
    {93, 629, 166, 737, 724},
    {92, 628, 168, 126, 359},
    {90, 315, 169, 127, 358},
    {89, 12, 167, 128, 319},
    {91, 71, 170, 129, 691},
    {94, 5, 171, 410, 794},
    {95, 382, 165, 123, 225},
    {264, 383, 163, 124, 317},
    {642, 332, 164, 119, 792},
    {88, 379, 657, 125, 795},
    {802, 3, 391, 120, 793},
    {86, 1, 162, 121, 796},
    {87, 4, 161, 122, 361},
    {810, 2, 403, 411, 227},
    {116, 0, 834, 114, 229},
    {118, 871, 80, 142, 318},
    {135, 727, 848, 113, 228},
    {803, 746, 111, 136, 726},
    {130, 764, 723, 137, 226},
    {117, 211, 243, 138, 799},
    {722, 133, 826, 132, 797},
    {115, 736, 360, 131, 798},
    {357, 240, 354, 395, 179},
    {334, 241, 355, 296, 182},
    {106, 239, 356, 297, 851},
    {694, 819, 353, 706, 180},
    {693, 236, 72, 733, 181},
    {107, 235, 69, 734, 853},
    {698, 242, 70, 735, 855},
    {696, 782, 67, 667, 172},
    {697, 781, 68, 238, 141},
    {701, 245, 66, 886, 173},
    {700, 244, 295, 833, 174},
    {699, 717, 175, 237, 178},
    {695, 718, 183, 847, 176},
    {150, 195, 218, 287, 99},
    {7, 196, 222, 394, 147},
    {8, 197, 269, 286, 386},
    {6, 198, 363, 81, 385},
    {154, 199, 362, 836, 821},
    {153, 200, 364, 741, 820},
    {308, 201, 219, 668, 822},
    {13, 202, 270, 100, 148},
    {10, 203, 271, 649, 331},
    {329, 204, 221, 151, 377},
    {11, 205, 220, 152, 378},
    {9, 206, 775, 825, 372},
    {14, 193, 772, 745, 376},
    {293, 208, 773, 159, 155},
    {284, 209, 774, 160, 103},
    {890, 210, 223, 309, 156},
    {827, 212, 224, 824, 157},
    {682, 213, 268, 823, 158},
    {832, 352, 373, 330, 380},
    {816, 194, 374, 149, 891},
    {817, 207, 381, 719, 850},
    {291, 815, 375, 869, 769},
    {831, 263, 279, 316, 405},
    {830, 856, 758, 214, 101},
    {882, 689, 277, 215, 102},
    {783, 305, 365, 789, 105},
    {785, 744, 759, 791, 104},
    {788, 230, 760, 790, 98},
    {787, 231, 280, 407, 109},
    {786, 778, 366, 216, 321},
    {784, 776, 639, 626, 841},
    {390, 777, 756, 625, 839},
    {829, 779, 282, 217, 623},
    {828, 844, 96, 714, 888},
    {880, 843, 860, 771, 742},
    {234, 278, 281, 707, 665},
    {322, 388, 845, 858, 273},
    {392, 389, 846, 684, 870},
    {387, 842, 730, 232, 770},
    {233, 840, 110, 768, 283},
    {393, 276, 143, 108, 272},
    {21, 301, 633, 680, 755},
    {34, 302, 634, 681, 757},
    {35, 303, 640, 683, 761},
    {82, 306, 641, 685, 762},
    {83, 307, 643, 686, 763},
    {84, 310, 644, 687, 765},
    {85, 311, 645, 688, 766},
    {139, 312, 646, 690, 767},
    {140, 313, 647, 692, 780},
    {144, 320, 648, 703, 800},
    {145, 323, 651, 704, 801},
    {146, 324, 652, 705, 804},
    {184, 335, 653, 708, 805},
    {185, 336, 654, 709, 806},
    {186, 337, 655, 710, 807},
    {187, 338, 656, 711, 808},
    {189, 339, 658, 712, 809},
    {190, 367, 659, 713, 811},
    {191, 368, 660, 716, 812},
    {192, 369, 661, 720, 813},
    {255, 370, 662, 721, 814},
    {256, 371, 663, 725, 818},
    {261, 396, 664, 728, 835},
    {262, 397, 665, 729, 837},
    {266, 398, 666, 731, 849},
    {267, 399, 669, 738, 861},
    {274, 401, 670, 739, 862},
    {285, 402, 671, 740, 864},
    {288, 406, 672, 743, 866},
    {289, 408, 673, 747, 867},
    {290, 409, 674, 748, 868},
    {292, 624, 675, 749, 872},
    {294, 627, 676, 751, 873},
    {298, 630, 677, 752, 874},
    {877, 631, 678, 753, 875},
    {299, 632, 679, 754, 876},
    {300, 879, 883, 887, 620},
    {878, 881, 885, 889, 619},
    {892, 895, 909, 899, 905},
    {902, 903, 900, 896, 893},
    {897, 906, 904, 908, 909},
    {916},
};

#else

#define MAX_search_BRAND_NUM 124
const uint16_t search_tab[MAX_search_BRAND_NUM][5] = {
    {79, 62, 36, 22, 177},
    {768, 50, 33, 23, 252},
    {78, 65, 37, 24, 253},
    {77, 64, 39, 25, 254},
    {76, 63, 260, 26, 250},
    {73, 54, 325, 27, 249},
    {74, 61, 40, 404, 251},
    {75, 63, 31, 19, 112},
    {635, 97, 32, 20, 188},
    {636, 246, 30, 350, 247},
    {326, 321, 258, 351, 344},
    {340, 49, 327, 16, 345},
    {341, 56, 29, 18, 346},
    {342, 60, 38, 15, 284},
    {343, 51, 259, 349, 44},
    {28, 52, 347, 348, 45},
    {89, 0, 6, 163, 410},
    {90, 1, 7, 164, 411},
    {91, 2, 8, 165, 119},
    {92, 3, 13, 166, 121},
    {93, 4, 14, 167, 122},
    {94, 5, 134, 168, 123},
    {95, 628, 135, 169, 124},
    {86, 629, 9, 170, 125},
    {87, 131, 10, 171, 126},
    {642, 114, 11, 161, 128},
    {136, 133, 12, 162, 117},
    {137, 111, 329, 684, 113},
    {195, 153, 218, 225, 67},
    {196, 154, 219, 226, 68},
    {197, 155, 220, 227, 69},
    {198, 156, 221, 228, 70},
    {199, 332, 222, 229, 72},
    {200, 333, 223, 319, 66},
    {201, 377, 224, 318, 353},
    {202, 378, 268, 317, 354},
    {203, 379, 269, 358, 355},
    {204, 380, 270, 359, 356},
    {205, 381, 271, 360, 103},
    {206, 382, 362, 361, 157},
    {208, 383, 363, 151, 158},
    {209, 148, 364, 152, 375},
    {210, 331, 147, 149, 160},
    {211, 372, 150, 193, 384},
    {212, 373, 330, 386, 649},
    {194, 374, 385, 159, 88},
    {106, 235, 287, 295, 179},
    {334, 236, 286, 296, 180},
    {357, 237, 394, 297, 181},
    {107, 238, 699, 395, 182},
    {693, 239, 700, 245, 178},
    {694, 240, 701, 244, 175},
    {695, 241, 698, 173, 176},
    {696, 242, 172, 174, 183},
    {697, 243, 71, 190, 338},
    {214, 216, 335, 709, 717},
    {400, 100, 300, 401, 301},
    {101, 702, 402, 102, 302},
    {303, 403, 703, 304, 704},
    {104, 705, 305, 105, 405},
    {406, 306, 706, 207, 707},
    {407, 307, 308, 708, 408},
    {108, 409, 109, 309, 110},
    {710, 310, 711, 311, 312},
    {712, 613, 213, 313, 713},
    {714, 314, 614, 615, 115},
    {715, 215, 315, 616, 116},
    {316, 716, 217, 617, 17},
    {618, 118, 718, 619, 719},
    {320, 120, 720, 620, 621},
    {321, 21, 721, 622, 322},
    {623, 323, 624, 324, 625},
    {626, 627, 127, 129, 130},
    {230, 630, 231, 631, 132},
    {232, 632, 233, 633, 634},
    {234, 34, 35, 336, 337},
    {638, 138, 339, 639, 139},
    {140, 640, 141, 41, 641},
    {42, 142, 143, 43, 643},
    {144, 644, 645, 145, 646},
    {146, 46, 246, 647, 48},
    {248, 648, 650, 651, 352},
    {652, 653, 654, 655, 255},
    {256, 656, 657, 257, 58},
    {658, 659, 660, 261, 61},
    {661, 62, 662, 262, 263},
    {663, 64, 664, 264, 365},
    {665, 265, 266, 366, 666},
    {367, 267, 667, 368, 668},
    {369, 669, 670, 370, 371},
    {671, 672, 272, 273, 673},
    {674, 274, 275, 675, 276},
    {676, 376, 277, 677, 678},
    {278, 279, 679, 280, 680},
    {80, 281, 681, 81, 82},
    {682, 282, 283, 683, 83},
    {84, 184, 85, 685, 285},
    {185, 686, 186, 387, 187},
    {687, 288, 388, 688, 389},
    {189, 289, 689, 690, 390},
    {290, 191, 291, 391, 691},
    {192, 292, 692, 392, 293},
    {393, 294, 96, 396, 97},
    {397, 298, 398, 299, 399},
    {99, 541, 555, 632, 645},
    {722, 735, 724, 725, 731},
    {727, 728, 729, 730, 726},
    {732, 733, 734, 723, 737},
    {736, 738, 739, 740, 796},
    {741, 742, 747, 751, 797},
    {743, 750, 748, 753, 749},
    {744, 754, 756, 757, 758},
    {745, 755, 759, 761, 760},
    {746, 762, 763, 765, 767},
    {768, 769, 770, 771, 764},
    {772, 774, 777, 780, 781},
    {773, 775, 778, 782, 783},
    {776, 779, 784, 786, 787},
    {785, 788, 790, 791, 794},
    {789, 792, 795, 798, 752},
    {800, 811, 802, 803, 806},
    {804, 805, 807, 808, 809},
    {810, 801, 812, 813, 814},
    {815, 801, 812, 808, 809},
};

#if 1
/*
空调
Acsom	296
Akira（爱家乐）	650	073
Alpin	134	366
Amico	652	073
Az（5in1）	184	639	640	641	141
Blue Star（蓝星）	307	097	024	725
Carrier（开利）	365	366	097	078	108	109	110	277	276	284	282	280	275	279	283
    281	285	278	272	274	273	062	086	064	730
Colrolla	651
Consul	036	407
Crown(王冠)	651
Delonghi（德龙）	651
Elco	264
Electer	264	652	653	654
Fedders（菲达士）	274	068
Ferrolit	655
First	656
For.m.mg	073
Funiki	312
Glbal	086
Glee	275
Grneral	224
Helton	396
Hemilton	162
Honeywell	630
Huawei	029
Ifb	004
Inverter	291
Johnso	264
Kelcinator	709
Kingshan	645
Klimatair	402	650	657	660	073
Kris	623
Kt02_d001	653
Kt02_d002	068
Kty001	090
Kty002	069
Kty003	013
Kty004	222
Kty005	332
Lg	086	087	088	089	090	091	092	093	094	095	642
Loren-sebo	660
Maquay	631
Mitsuka	658
Nikko	215
Niso	265
Norca	659
Nuni-air	660
Onida	280	643	185	006	074
Opal	661
Pereg	366
Philco	303	304
Pilot	662
Rhoss	663
Saijo Denk	664	280	149	398	070
Sansui	645
Saowa(首华)	396
Saporo(沙普罗)	651
Sensor	391
Sogo	070
Sova（索华）	687	688
Speed	653
Staright-aircon	113
Sunburg（森宝）	178
Tadiair	068	135	134	056	073	281	366	657
Tadiran	135	134	056	264
Tcl	000	002	001	004	003	005	315	628	629	727
Teco	674	068
"Toyo（东洋）、东洋汇丰(toyohuifeng)、汇丰(huifeng)"	068	154	650	004	349	069	333
Trane（特灵）	280	366	665
Uni-air	660
Videocon	305	185	000
Vitron	308
Voltas	024	071	048	229	301	298	300	299	074	006	252
Ynovik	289
York	296	295	297	395	706	064	027	114	733	047	667	076	734	735	048
    736
艾、爱德龙(aidelong)	651	405	650	177	357	326	069	010	154
艾普顿	396
爱特(aite)	004	239	349	666	154
奥克斯	015	016	018	017	350	351	019	020	404	021	022	023	024	025	026
    027
奥力(oli)	284	062
奥林巴斯(olympus)	667
澳柯玛	024	316	214	215	216	217	103	714
澳科(aoke)	405	112	668	349	154
白雪(baixue)	349	135	154
阪神（banshen）	671
坂田	000	399
北京京电(jdc)	650	068
波尔卡	288
波乐(bole)	337	056	167	069
波士高(boshigao)	068	154	121	182	650	349
博士（boshi)	135	068
博世	398	069
彩星	154	349
长风(changfeng)	174
长府（长谷）	304	029
长虹	253	254	702	732	246	247	112	188	248	249	250	251	177	252
长岭(changling)	657	239	266	349	690	069	401	402	403	400
诚远/维修版（chengyuan)	669
川岩(chuanyan)	651
创华(chuanghua)	322	670	650	028	349	069	154	265	405
创维	338	339	335	337	336	627	729
春兰	106	334	357	107	693	694	695	696	697	698	699	700	701
达可(dake)	651
大金	211	225	226	227	228	229	319	318	317	358	359	360	361	691	707
    724	726
大金星(dajinxing)	154	349	069
大拇指(damuzhi)	316
大宇(daewoo)	671	672	349	069	015
稻田(inada)	306	330	650	349	069	154
东宝(tobo)	673	674	675	018	068	154	405	188	178	406	350
东新宝(dongxinbao)	650
东芝	097	284	320	703	048
冬夏(donxia)	056	304	107	069	154
盾安(dunan)	676	226	286	069
飞歌(phigco)	286	304
飞鹿(feilu)	351	349	069	407
富士通	218	219	220	221	222	223	224	268	270	269	271	362	363	364
高路华(conrowa)	650	392	028	349	250	069	010	333	154	405
高士达	090
歌林(kolin)	287	068
格尔(geer)	407	134	650	200	069	154
格兰仕	066	067	068	069	070	071	072	353	354	355	356
格力	073	074	075	635	636	076	077	637	078	079	638	333	326	340	341
    342	343	715	650	740
古桥	210	408
冠远	306
光大(guangda)	171	677	028	204	069	154	333
国美	004	001	628	629	388	627
海尔	028	029	030	258	259	260	036	033	037	038	039	327	040	041	042
    043	314	257	347	348	349	325	031	032	673
海信科龙	111	112	113	114	115	116	117	118	119	120	121	122	123	124	125
    411	410	126	127	128	129	130	131	132	133	134	135	136	137	138
    722	723	142	737
韩电空调	645
和而泰	704
鸿怡(hongyi)	405
华宝	114
华高	069	159
华科(huake)	678
华凌	096	060	097	098	321	099	100	101	102	103	104	105
华美(huamei)	386	409
黄河	210
回力(huili)	135	068
汇丰	101	184	185	013	332	333	265	154
惠而浦	139	140	141	025	142	143	075	007	145	010	146	177	085	323	144
    324	716	121	128	201
佳乐	613
江南空调(jiangnan)	679
将军（ogeneral）	224
杰士达(justice)	650	184	185
金北京	614
金松(jinsong)	650	288	350
金正	010
锦尚	705
卡萨帝空调	040
康拜恩	069	114
康佳(konka)	349	650	101	184	013
康丽(kangli)	348	279
蓝波	186	367	615	368	616	369	371	370
乐华rowa	266	267
利凯尔(likaier)	085	141	330	184	185	154
凉宇	264
龙禾(longhe)	651
罗兰斯宝（luolansibao)	657
麦克维(mcquay)	068	296	387	667	680	665
美博（mbo）	256	006	290	150	027	177	008
美的	044	045	046	047	048	049	050	051	052	053	054	055	056	057	058
    059	060	061	062	063	064	065	328	344	345	346	097
美菱(meiling)	665	366	280
名亿	154	265
明星/波音(mingxing,boyin)	397
内田	354	355	356	621	619	617	618	620	317
宁波惠康(ningbohuikang)	366	332
普奕(puyi)	396
七星(sevenstars)	292
青林	187
穹胜(qiongsheng)	264	151
日彩(ricai)	650	056	101	184
日江(rijiang)	154	405	252	271	668	650	297	101	069	185
日立	235	236	237	238	239	240	241	242	243	244	245	717	718	728
日索(risuo)	265	257
荣事达	705
赛久电机（saijiudianji)	664	073
三菱	025	147	148	149	150	004	151	152	153	154	155	156	103	157	158
    159	160	331	330	332	333	385	386	377	378	379	380	381	382	383
    372	373	375	376	374	384	649	719	309	099
三星	161	162	163	164	165	166	167	168	169	170	171
三洋	230	231	232	233	188	234	322	175	387	388	389	390	391	392	393
三叶(sanye)	396
三钻(sanzuan)	255
沙美(shamei)	357	229
山星(shanxing)	294
上菱(s-lin)	681	004	348	682
绅宝(shenbao)	405	650	185	154
胜风(shengfeng)	407	350	250
盛风飞鹿(shengfengfeilu)	350	068
帅康(shuaikang)	650	239	101	069	185
双菱(shining)	650	184	185
双鹿	184	185
松林夏(songlinxia)	396
松下	088	193	194	195	196	197	198	199	200	201	202	203	204	205	206
    207	208	209	210	211	212	213	352
松星(piezstar)	068	083
苏宁极物	632
索伊(soyea)	687	068
太亚(taiya)	396
天津空调(tianjin)	683
天元(tianyuan)	684	685	349	216	185	154
万宝(wanbao)	681	650	349	184	185
王子(prince)	651
威力(weili)	279	650	349	114	155	265	333	379	383	381	378	380	377	382	353
    331	373	374	330	348	622	184	185	623
威特力(weiteli)	185
无品牌	013	241	090	000	163	166	073	097	224	268	644	006	101	645	708
    709	710	069	711	712	713	720	721	738
雾峰(wufeng)	137	151	405	203	101	184	154
西格玛	029
西冷(serene)	193	407	357
夏宝	646	078	000	001
夏普	287	286	394
先科	311
现代	010
小米	302	177	647
小天鹅	310	178
小雪人	313
小鸭	265
新飞	188	189	190	191	192	153	121
新科	080	081	082	083	084	085
新乐(xinle)	183	178	351	021	401
新凌(sinro)	154
新世纪好孩子	731
星和(xinghe)	121	650	286	185	154
兄弟	396
熊猫(panda)	650	349	184	185	154	332
扬子	184	292	293	294	309	004
耀马(yaoma)	650	263	350	184	185
伊莱克斯	172	173	174	071	175	176	177	178	179	180	181	155	182	183	141
移动(yidong)	686
樱花	255	256	175	252	177
迎燕（yingyan）	068	154	305	263	028	349	405	004	668	689
优尼爱尔（youniaier)	348
玉兔(tuetu)	376	624	407	185	101	184	625	250	626
月兔	157	072	262	261	099	101
珍宝	271	222	268	218	270	362
郑州金达(zhengzhoujinda)	350
志高	006	007	008	009	010	011	329	012	154	013	014	150
中意（zhongyi)	333	363
佐丹(zuodan)	154	172
纽圣空调机	739
*/
#endif

#define MAX_BRAND_NUM 37
static const uint16_t PPCODE_TAB[36][5] = {
    {79, 62, 36, 22, 177},     // 格力,美的,海尔,奥克斯，小米
    {79, 77, 326, 340, 342},   // 格力
    {49, 284, 44, 56},         // 美的
    {49, 310, 178},            // 小天鹅
    {113, 134, 111, 130},      // 海信
    {113, 134, 111, 130},      // 科龙，
    {3, 315, 628},             // TCL
    {40, 30, 37, 29, 38},      // 海尔
    {72, 99},                  // 月兔
    {236, 241, 717},           // 日立
    {23, 22, 15, 27},          // 奥克斯，
    {6, 10, 154},              // 志高
    {195, 208, 193, 88},       // 松下
    {229, 691, 227, 226},      // 大金
    {177, 302, 647},           // 小米
    {169},                     // 三星
    {702, 249, 251, 112, 247}, // 长虹，
    {154, 103, 331, 151, 649}, // 三菱重工
    {96, 60, 97, 98, 321},     // 华凌空调
    {349, 650, 101, 184, 13},  // 康佳空调
    {154, 103, 331, 151, 649}, // 三菱电机
    {69, 353, 354},            // 格兰仕空调
    {309, 292},                // 扬子空调
    {338, 729},                // 创维空调
    {97, 284},                 // 东芝空调
    {322, 188, 175, 232, 387}, // 三洋空调
    {90, 95, 86, 88},          // LG 空调
    {296, 297, 735, 736},      // 约克空调
    {177, 255, 175, 256},      // 樱花空调
    {354, 621},                // 内田空调
    {81, 84, 85},              // 新科空调
    {114},                     // 华宝空调
    {657, 239, 266, 690},      // 长岭空调
    {267},                     // 乐华空调
    {68, 667, 665, 759},       // 麦克维尔空调
    {801},                     // 飞利浦空调
};
#endif

/*******************************************************************************
 * yk :
*******************************************************************************/
#define VM_IR_EMITTER_INFO 		18
#define VM_LEARN_IR_INFO 		19
#define VM_FAN_IR_INFO 			20

void ir_learn_save_info(void)
{
    printf("ir_learn_save_info=%d\n", ir_learn_info.ac_num);
    airInfo.pp_num = ir_learn_info.ac_brand;
    local_irq_disable();
    syscfg_write(VM_LEARN_IR_INFO, &ir_learn_info, sizeof(IR_LEARN_INFO));
    local_irq_enable();
}

void ir_learn_read_info(void)
{
    int ret = 0;
    ret = syscfg_read(VM_LEARN_IR_INFO, &ir_learn_info, sizeof(IR_LEARN_INFO));
    if (ret != sizeof(IR_LEARN_INFO)) {
        printf("ir_learn_info is null\n");
        ir_learn_info.ac_num = 0;
        ir_learn_info.ac_brand = 0;
    }
    printf("ir_learn_read_info=%d\n", ir_learn_info.ac_num);

    for (u8 i = 0; i < ir_learn_info.ac_num; i++) {
        printf("table=%d\n", ir_learn_info.ac_table[i]);
    }
}

void add_ac_ir_learn_device(u16 device)
{
    u8 i = 0;

    for (i = 0; i < MAX_AC_LEARN_IR_NUM; i++) {
        if (device == ir_learn_info.ac_table[i]) {
            printf("add_device is exist =%d %d\n", device, i);
            return;
        }
    }

    if (ir_learn_info.ac_num < MAX_AC_LEARN_IR_NUM) {
        ir_learn_info.ac_num++;
    }

    for (i = 0; i < MAX_AC_LEARN_IR_NUM; i++) {
        ir_learn_info.ac_table[MAX_AC_LEARN_IR_NUM - i] = ir_learn_info.ac_table[MAX_AC_LEARN_IR_NUM - i - 1];
    }

    ir_learn_info.ac_table[0] = device;

    printf("add_ac_ir_lear num=%d\n", ir_learn_info.ac_num);
    for (i = 0; i < ir_learn_info.ac_num; i++) {
        printf("table=%d\n", ir_learn_info.ac_table[i]);
    }
    ir_learn_save_info();
    ir_learn_info.ac_brand = 0;
}
void add_ac_ir_learn_brand(u8 brand)
{
    printf("add_ac_ir_learn_brand=%d\n", brand);
    if (brand < MAX_BRAND_NUM) {
        ir_learn_info.ac_num = 0;
        ir_learn_info.ac_brand = brand;
        ir_learn_save_info();
    }
}

void ir_emtter_save_info(void)
{
    printf("save_info airInfo.brand=%d\n", airInfo.pp_num);
    syscfg_write(VM_IR_EMITTER_INFO, &airInfo, sizeof(AcInputParamType));
}

void airInfo_reset(void)
{
    memset(&airInfo, 0x00, sizeof(AcInputParamType));
    airInfo.area = 0;
    airInfo.device = 79; // BRAND_GREE
    airInfo.keynum = ACKEY_POWER;
    airInfo.mode = ACMODE_COOL;
    airInfo.fan = ACFAN_AUTO;
    airInfo.swing = (AC_SWING_OFF << AC_SWING_UD) | (AC_SWING_OFF << AC_SWING_LR);
    airInfo.udsf = AC_UDSF_OFF;
    airInfo.lrsf = AC_LRSF_OFF;
    airInfo.temp = 26;
    airInfo.auto_temp = AC_AUTO_TEMP_0;
    airInfo.timer = 0;
    airInfo.flag = AC_FLAG_LIGHT;
    airInfo.pp_num = 0; ////格力,美的,海尔,奥克斯，小米
    airInfo.brand = BRAND_GREE;
}

void factory_reset(void)
{
    led_set_flash(8);

#ifdef ASR_FLASH_LED
    asr_led_flash(3, 800);
#endif

    local_irq_disable();
    memset(&ir_learn_info, 0x00, sizeof(IR_LEARN_INFO));
    ir_learn_save_info();

    airInfo_reset();
    ir_emtter_save_info();

#if IR_LEARN_ENABLE
#if defined(EN_FAN_IR) || defined(EN_TV_IR) || defined(EN_LAMP_IR)//yk:
    clear_ir_learn_data();
#endif
#endif

    local_irq_enable();
    printf("factory_reset5555555555=%d\n", airInfo.pp_num);
}

void ir_emtter_read_info(void)
{
    int ret = 0;
    ret = syscfg_read(VM_IR_EMITTER_INFO, &airInfo, sizeof(AcInputParamType));
    if (ret != sizeof(AcInputParamType)) {
        printf("airInfo is null\n");
        airInfo_reset();
    }
    printf("airInfo.pp_num=%d\n", airInfo.pp_num);
    // airInfo.device = PPCODE_TAB[airInfo.pp_num-1][0];
    printf("airInfo.device=%d\n", airInfo.device);
    ir_learn_read_info();
}

/*******************************************************************************
 * yk : 红外信号发射
*******************************************************************************/
static const u32 timer0_div[] = {
    /*0000*/ 1,
    /*0001*/ 4,
    /*0010*/ 16,
    /*0011*/ 64,
    /*0100*/ 2,
    /*0101*/ 8,
    /*0110*/ 32,
    /*0111*/ 128,
    /*1000*/ 256,
    /*1001*/ 4 * 256,
    /*1010*/ 16 * 256,
    /*1011*/ 64 * 256,
    /*1100*/ 2 * 256,
    /*1101*/ 8 * 256,
    /*1110*/ 32 * 256,
    /*1111*/ 128 * 256,
};
#define MAX_TIME_CNT 0x7fff
#define MIN_TIME_CNT 0x100
#define PWM_TIMER_UNIT_US 10 //  50// 250  //单位us
/*----------------------------------------------------------------------------*/
/**@brief    开启timer2模块
@param    无
@return   无
@note
*/
/*----------------------------------------------------------------------------*/
u16 ir_emtter_timers = 0;
u16 ir_array_num = 0;
u16 ir_carrior_len = 0;
static u8 ir_emtter_on = 0;
static u8 is_flashing = 0;
static u16 set_brand_timer = 0;
u8 is_true_cmd = 0;
static u16 power_set_brand_timer = 0;

static uint16_t code_inc_brk = 0;
static uint16_t save_code_num = 0;

void ir_emitter_pwm_duty(u8 duty)
{
    IR_EMITTER_PWM_TIMER->PWM = (IR_EMITTER_PWM_TIMER->PRD * duty) / PWM_MAX_DUTY_VALUE; /// 0~10000对应0~100%
}

void ir_emitter_stop(void)
{
    ir_emtter_timers = 0;
    ir_array_num = 0;
    ir_carrior_len = 0;
    ir_emitter_pwm_duty(0);

    PWM_dis_output_channle(IR_EMITTER_PORT, IR_EMITTER_PWM_TIMER);

#ifdef IR_EMITTER_PWM_OUTPUT_CHANNEL_REUSE_LED_IO
    user_pwm_init(IR_EMITTER_PWM_OUTPUT_CHANNEL_REUSE_LED_IO, IR_EMITTER_PWM_TIMER_REUSE_LED_TIMER, IR_EMITTER_PWM_OUTPUT_CHANNEL, 5000);
#endif

#ifdef US32E_WYRGB_V11
    user_pwm_init(IO_PORTB_07, BL_TIMER5, 0, 20000);
#endif

#ifdef USE_TIMER_FOR_PWM
    irq_enable(PWM_IRQ_TIME_IDX);
#endif

    led_set_flash(1);

    IR_EMITTER_TIME_REG->CON &= ~(BIT(1) | BIT(0));

    ir_emtter_on = 0;
}

#if (IR_LIB_TYPE == lib_irB)
#define IR_UNIT_US PWM_TIMER_UNIT_US
#else
#define IR_UNIT_US (PWM_TIMER_UNIT_US / 10) //  50// 250  //单位us
#endif

___interrupt static void ir_emitter_isr()
{
    static u8 flag = 0;

    IR_EMITTER_TIME_REG->CON |= BIT(14);
    ir_send_data_handle();
}

#define APP_TIMER_CLK clk_get("lsb")

static void ir_emitter_timer_open(void)
{
    u32 prd_cnt;
    u8 timer_div_index;

    for (timer_div_index = 0; timer_div_index < (sizeof(timer0_div) / sizeof(timer0_div[0])); timer_div_index++) {
        prd_cnt = PWM_TIMER_UNIT_US * (APP_TIMER_CLK / 1000000) / timer0_div[timer_div_index];
        if (prd_cnt > MIN_TIME_CNT && prd_cnt < MAX_TIME_CNT) {
            break;
        }
    }
    IR_EMITTER_TIME_REG->CON = BIT(14); // 清pending
    IR_EMITTER_TIME_REG->CNT = 0;
    IR_EMITTER_TIME_REG->PRD = prd_cnt;

    // unrequest_irq(IR_EMITTER_IRQ_IDX);
    request_irq(IR_EMITTER_IRQ_IDX, 6, ir_emitter_isr, 0);
#if 1                                                           //(TCFG_CLOCK_SYS_SRC == SYS_CLOCK_INPUT_PLL_RCL)
    IR_EMITTER_TIME_REG->CON = (timer_div_index << 4) | BIT(0); // lsb clk
#else
    IR_EMITTER_TIME_REG->CON = (timer_div_index << 4) | BIT(0) | BIT(3); // osc clk
#endif
}

void ir_emitter_start(void)
{
    printf("ir_emitter_start \n");

    led_pwm_on_off(0);

#ifdef US32E_WYRGB_V11
    PWM_dis_output_channle(IO_PORTB_07, BL_TIMER5);
#endif

#ifdef USE_TIMER_FOR_PWM
    irq_disable(PWM_IRQ_TIME_IDX);
#endif
    ir_emtter_timers = 0;
    ir_array_num = 0;
    ir_carrior_len = 0;

    if (ir_emtter_on == 0) {
        user_pwm_init(IR_EMITTER_PORT, IR_EMITTER_PWM_TIMER, IR_EMITTER_PWM_OUTPUT_CHANNEL, IR_EMITTER_PWM_FRE);
        ir_emitter_pwm_duty(0);
        ir_emitter_timer_open();
    }

    ir_emtter_on = 1;
}

/*******************************************************************************
 * yk : 空调功能参数设置
*******************************************************************************/
bool yk_get_ac_pwr_state(void)
{
	return (bool)(airInfo.flag & AC_FLAG_POWER_ON);
}

void housekeeper_irc_set_ac_state(bool is_on)
{
    if (is_on)
        airInfo.flag |= AC_FLAG_POWER_ON;
    else
        airInfo.flag &= (~AC_FLAG_POWER_ON);
    airInfo.keynum = ACKEY_POWER;
}

void housekeeper_irc_set_ac_mode(AC_MODE_TYPE mode)
{
    airInfo.flag |= AC_FLAG_POWER_ON;
    airInfo.mode = mode;
    airInfo.keynum = ACKEY_MODE;

    if ((airInfo.mode == AC_MODE_AUTO) || (airInfo.mode == AC_MODE_DRY)) {
        airInfo.fan = AC_WIND_AUTO;
    }
}

void housekeeper_irc_set_ac_wind(AC_WIND_SPEED speed)
{
    airInfo.flag |= AC_FLAG_POWER_ON;
    airInfo.fan = speed;
    airInfo.keynum = ACKEY_FAN;

    if ((airInfo.mode == AC_MODE_AUTO) || (airInfo.mode == AC_MODE_DRY)) {
        airInfo.fan = AC_WIND_AUTO;
    }
}

void housekeeper_irc_set_ac_tmp(uint8_t dat)
{
    uint8_t tmp = dat;
    airInfo.flag |= AC_FLAG_POWER_ON;
    if (airInfo.temp > tmp)
        airInfo.keynum = ACKEY_DEC;
    else
        airInfo.keynum = ACKEY_INC;
    airInfo.temp = tmp;
}

void housekeeper_irc_set_ac_swept(uint8_t swept)
{
    if (swept == 0) {
        airInfo.udsf = AC_UDSF_AUTO;
        airInfo.lrsf = AC_LRSF_AUTO;
        airInfo.keynum = ACKEY_WIND_UD;
    } else if (swept == 1) {
        airInfo.udsf = AC_UDSF_OFF;
        airInfo.lrsf = AC_LRSF_OFF;
        airInfo.keynum = ACKEY_WIND_UD;
    } else if (swept == 2) {
        airInfo.udsf = AC_UDSF_AUTO;
        airInfo.keynum = ACKEY_WIND_UD;
    } else if (swept == 3) {
        airInfo.lrsf = AC_LRSF_AUTO;
        airInfo.keynum = ACKEY_WIND_LR;
    } else if (swept == 4) {
        airInfo.udsf = AC_UDSF_OFF;
        airInfo.keynum = ACKEY_WIND_UD;
    } else if (swept == 5) {
        airInfo.lrsf = AC_LRSF_OFF;
        airInfo.keynum = ACKEY_WIND_LR;
    }
}

void housekeeper_irc_set_ac_light(bool light)
{
    if (light)
        airInfo.flag |= AC_FLAG_LIGHT;
    else
        airInfo.flag &= (~AC_FLAG_LIGHT);
    airInfo.keynum = ACKEY_LIGHT;
}

/*******************************************************************************
 * yk : 空调定时
*******************************************************************************/
static u16 AC_Timer = 0;
u32 AC_Timer_off_cnt = 0;
u32 AC_Timer_on_cnt = 0;

void ac_timeout_check(void)
{
    if (AC_Timer_off_cnt) {
        if (--AC_Timer_off_cnt == 0) {
            if (AC_Timer_on_cnt == 0) {
                sys_s_hi_timer_del(AC_Timer);
                AC_Timer = 0;
            }
            housekeeper_irc_set_ac_state(0);
            ir_emitter(ACTION_CLOSE);
        }
    }
    if (AC_Timer_on_cnt) {
        if (--AC_Timer_on_cnt == 0) {
            if (AC_Timer_off_cnt == 0) {
                sys_s_hi_timer_del(AC_Timer);
                AC_Timer = 0;
            }
            housekeeper_irc_set_ac_state(1);
            ir_emitter(ACTION_OPEN);
        }
    }
}

void AC_Timer_off_Set(u32 second)
{
    AC_Timer_off_cnt = second;
    if (AC_Timer_off_cnt) {
        if (AC_Timer == 0) {
            AC_Timer = sys_s_hi_timer_add(NULL, ac_timeout_check, 1000);
        }
		#ifdef BEEP_IO
        deep_timer_start(2);
		#endif
        led_set_flash(2 * second / (60 * 60));
    } else {
        led_set_flash(2);
		#ifdef BEEP_IO
        deep_timer_start(1);
		#endif
    }
    printf("AC_Timer_off_cnt=%d\r\n", AC_Timer_off_cnt);
}

void AC_Timer_on_Set(u32 second)
{
    AC_Timer_on_cnt = second;
    if (AC_Timer_on_cnt) {
        if (AC_Timer == 0) {
            AC_Timer = sys_s_hi_timer_add(NULL, ac_timeout_check, 1000);
        }
        led_set_flash(2 * second / (60 * 60));
		#ifdef BEEP_IO
        deep_timer_start(2);
		#endif
    } else {
        led_set_flash(2);
		#ifdef BEEP_IO
        deep_timer_start(1);
		#endif
    }
    printf("AC_Timer_on_cnt=%d\r\n", AC_Timer_on_cnt);
}

/*******************************************************************************
 * yk : 空调搜索
*******************************************************************************/
static u16 chuanfa_cnt = 0;
static uint16_t code_inc_flag = 1999;
void search_handle(void)
{
    static u8 cnt = 0;
    cnt++;
    if (cnt % 10 == 0) { // 1s
        code_inc_flag++;

        if (code_inc_flag >= MAX_search_BRAND_NUM) {
            ir_status = IR_IDLE;
            led_set_flash(1);
			#ifdef ASR_FLASH_LED
            asr_led_flash_finish();
			#endif
        } else {
            led_set_flash(5);
            airInfo.device = search_tab[code_inc_flag][0];
            printf("airInfo.device=%d\n", airInfo.device);
            ir_emitter(ACTION_OPEN);
        }
    }
}

bool is_scaning = false;
void ac_scan_exit()
{
    ir_status = IR_IDLE;
    is_scaning = false;
    code_inc_brk = 0;
    airInfo.pp_num = 0xff;
    ir_emtter_read_info();
}

void housekeeper_irc_ac_scan_start(void)
{
    is_scaning = true;
    save_code_num = airInfo.device;
    code_inc_brk = 0;
    ir_status = IR_AC_SEARCH;

    led_set_flash(5);
#ifdef ASR_FLASH_LED
    asr_led_flash_start();
#endif
    code_inc_flag = 0;

    airInfo.area = 0;
    airInfo.keynum = ACKEY_POWER;
    airInfo.mode = ACMODE_COOL;
    airInfo.fan = ACFAN_AUTO;
    airInfo.swing = (AC_SWING_OFF << AC_SWING_UD) | (AC_SWING_OFF << AC_SWING_LR);
    airInfo.udsf = AC_UDSF_OFF;
    airInfo.lrsf = AC_LRSF_OFF;
    airInfo.temp = 26;
    airInfo.auto_temp = AC_AUTO_TEMP_0;
    airInfo.timer = 0;
    airInfo.flag = AC_FLAG_POWER_ON | AC_FLAG_LIGHT;
    airInfo.device = search_tab[code_inc_flag][0];
    ir_emitter(ACTION_OPEN);
}

/*******************************************************************************
 * yk : 红外学习、匹配控制
*******************************************************************************/
#if IR_LEARN_ENABLE

u32 ir_receive_timers = 0;
uint8_t rc_setp = 0;
static u16 is_matching = 0;
u8 is_receive_ok = 0;
#define RECEIVE_TIMER_UNIT_US 10 //  50// 250  //单位us
u8 timer_unit_us = RECEIVE_TIMER_UNIT_US;

int get_ir_receive_io()
{
    return gpio_read(IR_RECEIVE_IO);
}

___interrupt static void ir_receive_isr()
{
    IR_EMITTER_TIME_REG->CON |= BIT(14);
    if (is_matching) {
        ir_receive_data_handle();
    }
}

void ir_timer_stop(void)
{
    IR_EMITTER_TIME_REG->CON &= ~(BIT(1) | BIT(0));
    rc_setp = 0;
    unrequest_irq(IR_EMITTER_IRQ_IDX);
    // printf("ir_receiver timer_stop \r\n");
}

static void ir_receive_timer_open(void)
{
    u32 prd_cnt;
    u8 timer_div_index;
#ifdef IR_POWER_PORT
    IR_POWER_ON();
#endif

#ifdef IR_RECEIVE_IO
    gpio_direction_input(IR_RECEIVE_IO);
    gpio_set_pull_down(IR_RECEIVE_IO, 0);
    gpio_set_pull_up(IR_RECEIVE_IO, 1);
    gpio_set_die(IR_RECEIVE_IO, 1);
#endif
    printf("ir_receive_timer_open \r\n");
    for (timer_div_index = 0; timer_div_index < (sizeof(timer0_div) / sizeof(timer0_div[0])); timer_div_index++) {
        prd_cnt = RECEIVE_TIMER_UNIT_US * (APP_TIMER_CLK / 1000000) / timer0_div[timer_div_index];
        if (prd_cnt > MIN_TIME_CNT && prd_cnt < MAX_TIME_CNT) {
            break;
        }
    }
    IR_EMITTER_TIME_REG->CON = BIT(14); // 清pending
    IR_EMITTER_TIME_REG->CNT = 0;
    IR_EMITTER_TIME_REG->PRD = prd_cnt;
    request_irq(IR_EMITTER_IRQ_IDX, 6, ir_receive_isr, 0);
    IR_EMITTER_TIME_REG->CON = (timer_div_index << 4) | BIT(0); // lsb clk
    timer_unit_us = RECEIVE_TIMER_UNIT_US;
    rc_setp = 0;
}

/*------------------------------------------------------------------------------
 * yk : 空调
------------------------------------------------------------------------------*/
void user_in_ac_match()
{
    printf("user_in_ac_match ing....\r\n");

    is_matching = 20 * 10; // 5s 超时
    is_receive_ok = 0;
    memset(&g_ir_arrays.ir_arrays[0], 0, IR_CARRIOR_MAX);
    g_ir_arrays.ir_arrays[0].ir_carrior_len = 0;
    ir_receive_timer_open();
#ifdef BYLE_KWS_ASR
#if (KWS_CMD_MODE == ENGINE_KWS_MODE_WAKEUP)
    byle_kws_timer_out_set(20);
#endif
#endif

#ifdef BYLE_CMD_KWS
    cmd_kws_timer_out_set(20);
#endif
}
// match start

void housekeeper_irc_ac_match_stop()
{
    is_matching = 0;
    is_receive_ok = 0;
    ir_status = IR_IDLE;
#if IR_LEARN_ENABLE
    ir_timer_stop();
    led_pwm_on_off(2);
#ifdef ASR_FLASH_LED
    asr_led_flash_finish();
#endif
#endif

#ifdef BYLE_CMD_KWS
    restar_music_resume();
#endif
    printf("exit match!\r\n");
}

void handle_receive_data()
{
    uint16_t codenum = 0;

    // printf("handle_receive_data:\r\n");
    //	ir_timer_stop();
    /*for(codenum=0; codenum<wave_num; codenum+=2) {
        data[codenum] -= 1;
    }

    for(codenum=1; codenum<wave_num; codenum+=2) {
        data[codenum] += 2;
    }*/

    //	if(g_ir_arrays.ir_arrays[0].ir_carrior_len>280)
    //	g_ir_arrays.ir_arrays[0].ir_carrior_len=280;
    // g_ir_arrays.ir_arrays[0].ir_carrior_len--;

    printf("handle_receive_len%d:\r\n", g_ir_arrays.ir_arrays[0].ir_carrior_len);
    for (codenum = 0; codenum < g_ir_arrays.ir_arrays[0].ir_carrior_len; codenum++) {
        printf("d[%d]:%d", codenum + 1, g_ir_arrays.ir_arrays[0].ir_carriors[codenum] * RECEIVE_TIMER_UNIT_US);
        g_ir_arrays.ir_arrays[0].ir_carriors[codenum] = g_ir_arrays.ir_arrays[0].ir_carriors[codenum] * RECEIVE_TIMER_UNIT_US / 40;
        if (codenum % 2 == 0)
            g_ir_arrays.ir_arrays[0].ir_carriors[codenum] -= 1;
        else
            g_ir_arrays.ir_arrays[0].ir_carriors[codenum] += 2;
    }

    gByle_kws_ctl.is_audio_on = 1;

    if (0 == matchAirConditionerCode(&g_ir_arrays.ir_arrays[0].ir_carriors[0], g_ir_arrays.ir_arrays[0].ir_carrior_len, &codenum)) {
        is_matching = 0; // 5s 超时
        is_receive_ok = 0;
        housekeeper_irc_ac_match_stop();
        if (codenum == 633 || codenum == 634) { // 测试代码
            user_send_key_msg(MSG_IR_RECEIVE_TEST_OK);
        } else {
            add_ac_ir_learn_device(codenum);
            printf("ac code ok11111111111:%d\r\n", codenum);
            led_set_flash(6);
			#ifdef ASR_FLASH_LED
            asr_led_flash(3, 800);
			#endif
			#ifdef AC_TONE_PAIROK
            kws_play_tone(AC_TONE_PAIROK);
			#endif
        }
    } else {
        printf("match err\r\n");
        is_matching = 0; // 5s 超时
        is_receive_ok = 0;
        gByle_kws_ctl.is_audio_on = 0;

		#ifdef AC_TONE_PAIRERR
        kws_play_tone(AC_TONE_PAIRERR);
		#endif
        housekeeper_irc_ac_match_stop();
		#ifdef ASR_FLASH_LED
        asr_led_flash(1, 800);
		#endif
        led_set_flash(2);
    }
}

void ac_match_handle(void)
{
	#ifdef AC_TONE
    if (tone_get_status()) {
        is_flashing = 1;
        return;
    }
	#endif

    if (is_flashing) {
        is_flashing--;
        printf("is_flashing=%d\r\n", is_flashing);
        if (is_flashing == 3) {
            led_pwm_on_off(0);
		}
        if (is_flashing == 0) {
            led_pwm_on_off(0);
            user_in_ac_match();
        }
    }

    if (is_matching) {
        is_matching--;
        if (is_matching == 0) {
			#ifdef AC_TONE_PAIRERR
            kws_play_tone(AC_TONE_PAIRERR);
			#endif
            housekeeper_irc_ac_match_stop();
            led_set_flash(2);
        }
    }

    if (is_receive_ok >= 4) {
        printf("receive_ir cnt=%d,\r\n", is_receive_ok);
        ir_status = IR_IDLE;
        ir_timer_stop();
        handle_receive_data();
    }
}

void housekeeper_irc_ac_match_start(void)
{

#if IR_LEARN_ENABLE

	#ifdef ASR_FLASH_LED
    asr_led_flash_start();
	#endif
    led_set_flash(20);
    is_flashing = 10;
	#ifdef AC_TONE
    is_flashing = 30;
	#endif
    ir_status = IR_AC_MACH;

	#ifdef BYLE_CMD_KWS
    cancel_music_resume();
	#endif

#endif

    printf("housekeeper_irc_ac_match_start\r\n");
}

/*------------------------------------------------------------------------------
 * yk : 风扇、电视、灯具等按键红外设备
------------------------------------------------------------------------------*/
#if defined(EN_FAN_IR) || defined(EN_TV_IR) || defined(EN_LAMP_IR)

u8 pair_fan_ir_key = 0;
u8 pair_tv_ir_key = 0;
u8 pair_lamp_ir_key = 0;

static void ir_learn_Info_vm_write(learn_ir_array *p, u8 index)
{
    s32 ret = 0;
    ret = syscfg_write(VM_FAN_IR_INFO + index, p, sizeof(learn_ir_array));
    if (ret < 0) {
        return;
    }
    printf("ir_learn_Info_vm_write %d ok:\r\n", index);
}

static void ir_learn_Info_vm_read(learn_ir_array *p, u8 index)
{
    s32 ret = 0;
    ret = syscfg_read(VM_FAN_IR_INFO + index, p, sizeof(learn_ir_array));
    if (ret < 0) {
        p->ir_carrior_len = 0;
        return;
    }
    printf("ir_learn_Info_vm_read %d ok:\r\n", index);
}

void clear_ir_learn_data(void)
{
    u8 i;
    learn_ir_array fanirInfo;
    fanirInfo.ir_carrior_len = 0;
    u8 max_vm_key = 0;

#ifdef EN_FAN_IR
    max_vm_key += MAX_FAN_KEY;
#endif

#ifdef EN_TV_IR
    max_vm_key += MAX_TV_KEY;
#endif

#ifdef EN_LAMP_IR
    max_vm_key += MAX_LAMP_KEY;
#endif

    printf("max_vm_key%d :\r\n", max_vm_key);

    for (i = 0; i < max_vm_key; i++) {
        ir_learn_Info_vm_write(&fanirInfo, i);
	}
}

bool play_key_next_tone(void)
{
    if (pair_fan_ir_key) {
		#ifdef AC_TONE_FAN_IR_KEY
        if (pair_fan_ir_key > 1)
            kws_play_tone(AC_TONE_FAN_IR_KEY + MAX_FAN_KEY - pair_fan_ir_key);
		#endif
        printf("MAX_FAN_KEY-pair_fan_ir_key %d ok:\r\n", MAX_FAN_KEY - pair_fan_ir_key);
        pair_fan_ir_key--;
    }
#ifdef EN_TV_IR
    else if (pair_tv_ir_key) {
		#ifdef AC_TONE_TV_IR_KEY
        if (pair_tv_ir_key > 1)
            kws_play_tone(AC_TONE_TV_IR_KEY + MAX_TV_KEY - pair_tv_ir_key);
		#endif
        printf("MAX_FAN_KEY-pair_fan_ir_key %d ok:\r\n", MAX_TV_KEY - pair_tv_ir_key);
        pair_tv_ir_key--;
    }
#endif

#ifdef EN_LAMP_IR
    else if (pair_lamp_ir_key) {
		#ifdef AC_TONE_LAMP_IR_KEY
        if (pair_lamp_ir_key > 1)
            kws_play_tone(AC_TONE_LAMP_IR_KEY + MAX_LAMP_KEY - pair_lamp_ir_key);
		#endif
        printf("MAX_LAMP_KEY %d ok:\r\n", MAX_LAMP_KEY - pair_lamp_ir_key);

        pair_lamp_ir_key--;
    }
#endif

    if (pair_fan_ir_key == 0
		#ifdef EN_TV_IR
        && pair_tv_ir_key == 0
		#endif
		#ifdef EN_LAMP_IR
        && pair_lamp_ir_key == 0
		#endif
    ) {
        return 1;
    }

    return 0;
}

void handle_learn_receive_data()
{
    u8 max_vm_key = 0;
    learn_ir_array learnirInfo;
    printf("handle_learn_receive_data33=%d:\r\n", g_ir_arrays.ir_arrays[0].ir_carrior_len);
    learnirInfo.ir_carrior_len = 0;
    if (g_ir_arrays.ir_arrays[0].ir_carrior_len > MAX_IR_CARRIOR)
        g_ir_arrays.ir_arrays[0].ir_carrior_len = MAX_IR_CARRIOR;
    for (learnirInfo.ir_carrior_len = 0; learnirInfo.ir_carrior_len < g_ir_arrays.ir_arrays[0].ir_carrior_len; learnirInfo.ir_carrior_len++) {

        learnirInfo.ir_carriors[learnirInfo.ir_carrior_len] = g_ir_arrays.ir_arrays[0].ir_carriors[learnirInfo.ir_carrior_len];
        printf("d[%d]:%d", learnirInfo.ir_carrior_len, learnirInfo.ir_carriors[learnirInfo.ir_carrior_len]);
        if (g_ir_arrays.ir_arrays[0].ir_carriors[learnirInfo.ir_carrior_len] > (10000 / RECEIVE_TIMER_UNIT_US) && learnirInfo.ir_carrior_len > 10) {
            printf(" dele repeat key %d  max=%d:\r\n", g_ir_arrays.ir_arrays[0].ir_carriors[learnirInfo.ir_carrior_len], learnirInfo.ir_carrior_len);
            break;
        }
    }

    local_irq_disable();

#ifdef EN_FAN_IR
    if (pair_fan_ir_key) {
        printf(" fan ir_learn vm id %d :\r\n", MAX_FAN_KEY - pair_fan_ir_key);
        ir_learn_Info_vm_write(&learnirInfo, MAX_FAN_KEY - pair_fan_ir_key);
    }
#endif

#ifdef EN_TV_IR
    if (pair_tv_ir_key) {
		#ifdef EN_FAN_IR
        max_vm_key += MAX_FAN_KEY;
		#endif

        printf(" tv ir_learn vm id %d :\r\n", max_vm_key + MAX_TV_KEY - pair_tv_ir_key);
        ir_learn_Info_vm_write(&learnirInfo, max_vm_key + MAX_TV_KEY - pair_tv_ir_key);
    }
#endif

#ifdef EN_LAMP_IR
    if (pair_lamp_ir_key) {
		#ifdef EN_FAN_IR
        max_vm_key += MAX_FAN_KEY;
		#endif

		#ifdef EN_TV_IR
        max_vm_key += MAX_TV_KEY;
		#endif

        printf(" lamp ir_learn vm id %d :\r\n", max_vm_key + MAX_LAMP_KEY - pair_lamp_ir_key);
        ir_learn_Info_vm_write(&learnirInfo, MAX_LAMP_KEY + max_vm_key - pair_lamp_ir_key);
    }
#endif

    local_irq_enable();
}

void IR_receive_start(void)
{
    printf("IR_receive_start ing....\r\n");
    gpio_direction_input(IR_RECEIVE_IO);
    gpio_set_pull_down(IR_RECEIVE_IO, 0);
    gpio_set_pull_up(IR_RECEIVE_IO, 1);
    gpio_set_die(IR_RECEIVE_IO, 1);

	#ifdef IR_POWER_PORT
    IR_POWER_ON();
	#endif

    is_receive_ok = 0;
    memset(&g_ir_arrays.ir_arrays[0], 0, IR_CARRIOR_MAX);
    g_ir_arrays.ir_arrays[0].ir_carrior_len = 0;
    ir_receive_timer_open();
}

/*------------------------------------------------------------------------------
 * yk : 空调红外发射
------------------------------------------------------------------------------*/
void ir_learn_stop()
{
    is_receive_ok = 0;
    is_matching = 0;
    ir_status = IR_IDLE;
    ir_timer_stop();
    led_pwm_on_off(2);

	#ifdef IR_POWER_PORT
    IR_POWER_OFF();
	#endif

	#ifdef BYLE_CMD_KWS
    restar_music_resume();
	#endif

    printf("exit match!\r\n");
}

void ir_receive_timer_stop()
{
    is_receive_ok = 0;
    ir_timer_stop();

	#ifdef IR_POWER_PORT
    IR_POWER_OFF();
	#endif

	#ifdef BYLE_KWS_ASR
    byle_kws_app_pause(0);
	#endif
}

void ir_learn_handle(void)
{
    static u8 one_timer_ouu_cnt = 0;

	#ifdef AC_TONE
    if (tone_get_status()) {
        is_flashing = 1;
        return;
    }
	#endif
    if (is_flashing) {
        is_flashing--;
        printf("is_flashing=%d\r\n", is_flashing);
        if (is_flashing == 0) {
            led_pwm_on_off(0);
            IR_receive_start();
            one_timer_ouu_cnt = 10 * 10;
            is_matching = 3 * one_timer_ouu_cnt; // 3 个学习按键 超时
			#ifdef BYLE_KWS_ASR
            byle_kws_app_pause(1);
			#endif
        }
    }

    if (is_receive_ok) {
        is_receive_ok = 0;
        one_timer_ouu_cnt = 0;
        ir_receive_timer_stop();
        handle_learn_receive_data();

        if (play_key_next_tone()) {
			#ifdef AC_TONE_PAIROK
            kws_play_tone(AC_TONE_PAIROK);
			#endif
            ir_learn_stop();
            led_set_flash(6);
        } else {
            led_set_flash(6);
            is_flashing = 30;
        }
    }

    if (is_matching) {
        is_matching--;

        if (is_matching == 0) {
            ir_learn_stop();
            led_set_flash(3);
			#ifdef AC_TONE_PAIRERR
            kws_play_tone(AC_TONE_PAIRERR);
			#endif
            one_timer_ouu_cnt = 0;
        } else if (one_timer_ouu_cnt) {

            if (--one_timer_ouu_cnt == 0) {
                ir_receive_timer_stop();
                if (play_key_next_tone()) {
					#ifdef AC_TONE_PAIRERR
                    kws_play_tone(AC_TONE_PAIRERR);
					#endif
                    ir_learn_stop();
                    led_set_flash(3);
                } else {
                    led_set_flash(6);
                    is_flashing = 30;
                }
            }
        }
    }
}

void ir_learn_start(void)
{
    led_set_flash(20);
    is_flashing = 10;
    ir_status = IR_LEARN;

	#ifdef BYLE_CMD_KWS
    cancel_music_resume();
	#endif

	#ifdef BYLE_KWS_ASR
	#if (KWS_CMD_MODE == ENGINE_KWS_MODE_WAKEUP)
    byle_kws_timer_out_set(20);
	#endif
	#endif
}

void learn_ir_send_handle(void)
{
    if (g_ir_arrays.ir_array_num == 0) {
        ir_emitter_stop();
        unrequest_irq(IR_EMITTER_IRQ_IDX);
        send_cnt = 0;
        printf("ir stop");
        led_pwm_on_off(2);
        if (!is_led_on_off()) {
            led_set_flash(4);
        }
        ir_status = IR_IDLE;
		#ifdef WAIT_IR_SEND_TO_TONE
        os_sem_post(&ir_send_sem);
		#endif
    }
}
void ir_learn_emitter(u8 action)
{
    u16 i = 0, j = 0, cmp_size, to_cnt;
    learn_ir_array irInfo;

    if (ir_status != IR_IDLE) {
        is_true_cmd = 0;
        return;
    }

    ir_learn_Info_vm_read(&irInfo, action);
    g_ir_arrays.ir_array_num = 0;

    printf("fanirInfo.ir_carrior_len %d", irInfo.ir_carrior_len);
    if (irInfo.ir_carrior_len) {
        for (i = 0; i < irInfo.ir_carrior_len; i++) {
            g_ir_arrays.ir_arrays[0].ir_carriors[i] = irInfo.ir_carriors[i] * (RECEIVE_TIMER_UNIT_US / PWM_TIMER_UNIT_US);
        }
        g_ir_arrays.ir_arrays[0].ir_carrior_len = irInfo.ir_carrior_len;
        g_ir_arrays.ir_array_num = 1;
        printf("ir_array_num%d len%d:", i, g_ir_arrays.ir_arrays[0].ir_carrior_len);
        put_buf(&g_ir_arrays.ir_arrays[0], g_ir_arrays.ir_arrays[0].ir_carrior_len);

        ir_status = IR_LEARN_SEND;
        ir_emitter_start();

		#ifdef WAIT_IR_SEND_TO_TONE
        wati_ir_send_end();
		#endif
    } else {
        is_true_cmd = 0;
    }
}

#ifdef EN_TV_IR
void tv_ir_match_start(void)
{
    ir_learn_start();
    printf("TV_ir_match_start\r\n");
    is_true_cmd = 1;
    pair_tv_ir_key = MAX_TV_KEY;
    is_matching = 10 * 10 * MAX_TV_KEY; // 10s 超时
    pair_fan_ir_key = 0;
    pair_lamp_ir_key = 0;
}
void tv_ir_emitter(u8 action)
{
    u8 max_vm_key = 0;
	#ifdef EN_FAN_IR
    max_vm_key += MAX_FAN_KEY;
	#endif
    ir_learn_emitter(max_vm_key + action);
}
#endif

#ifdef EN_LAMP_IR
void lamp_ir_match_start(void)
{
    ir_learn_start();
    printf("lamp_ir_match_start\r\n");
    is_true_cmd = 1;
    pair_lamp_ir_key = MAX_LAMP_KEY;
    is_matching = 10 * 10 * MAX_LAMP_KEY; // 10s 超时
    pair_tv_ir_key = 0;
    pair_fan_ir_key = 0;
}
void lapm_ir_emitter(u8 action)
{
    u8 max_vm_key = 0;

	#ifdef EN_FAN_IR
    max_vm_key += MAX_FAN_KEY;
	#endif

	#ifdef EN_TV_IR
    max_vm_key += MAX_TV_KEY;
	#endif

    ir_learn_emitter(max_vm_key + action);
}
#endif

#ifdef EN_FAN_IR
void fan_ir_match_start(void)
{
    printf("fan_ir_match_start\r\n");
    ir_learn_start();
    is_true_cmd = 1;
    is_matching = 10 * 10 * MAX_FAN_KEY; // 10s 超时
    pair_fan_ir_key = MAX_FAN_KEY;
    pair_tv_ir_key = 0;
    pair_lamp_ir_key = 0;
}
void fan_ir_emitter(u8 action)
{
    ir_learn_emitter(action);
}
#else
void fan_ir_match_start(void)
{
    is_true_cmd = 0;
}
void fan_ir_emitter(u8 action)
{
    is_true_cmd = 0;
}
#endif

#endif

#endif //IR_LEARN_ENABLE

/*******************************************************************************
 * yk :
 ******************************************************************************/
#ifdef WAIT_IR_SEND_TO_TONE
void wati_ir_send_end(void)
{
    printf("wati_ir_send...");

	#ifdef BYLE_KWS_ASR
    byle_kws_app_pause(1);
	#endif

    os_sem_pend(&ir_send_sem, 300);
    printf("wati_ir_send_end");

	#ifdef BYLE_KWS_ASR
    byle_kws_app_pause(0);
	#endif
}
#endif

void ac_ir_send_loop(void)
{
    u16 i = 0, j = 0, device_temp = 0;

#if (IR_LIB_TYPE == lib_irA || IR_LIB_TYPE == lib_irC)
    /* // 搜索空调使用
    if(searchcnt<MAX_search_BRAND_NUM)
    {
	    device_temp=search_tab[searchcnt][send_cnt];
	    airInfo.device=device_temp;
	    searchcnt--;
    } else
    */
    if (ir_learn_info.ac_num) {
        if (send_cnt < ir_learn_info.ac_num) {
            device_temp = ir_learn_info.ac_table[send_cnt];
        }
        airInfo.device = device_temp;
        printf("num%d device=%d", ir_learn_info.ac_num, device_temp);
    } else {
        device_temp = PPCODE_TAB[ir_learn_info.ac_brand][send_cnt];
        airInfo.device = device_temp;
    }
    // airInfo.device=634;
    printf("byle send_cnt%d  device_temp=%d device=%d", send_cnt, device_temp, airInfo.device);
    if (device_temp && send_cnt < 5) {
        if (0 == getAirConditionerDat(&airInfo, &g_ir_arrays.ir_arrays[0].ir_carrior_len, &g_ir_arrays.ir_arrays[0].ir_carriors[0])) {
            // g_ir_arrays.ir_arrays[g_ir_arrays.ir_array_num].ir_carriors[g_ir_arrays.ir_arrays[g_ir_arrays.ir_array_num].ir_carrior_len-1]+=4000;
            // printf("lead =%d\n",g_ir_arrays.ir_arrays[0].ir_carriors[0]);
            // g_ir_arrays.ir_arrays[0].ir_carriors[0]-=15;
            for (j = 0; j < g_ir_arrays.ir_arrays[0].ir_carrior_len; j++) {
                g_ir_arrays.ir_arrays[0].ir_carriors[j] = g_ir_arrays.ir_arrays[0].ir_carriors[j] / IR_UNIT_US;
			}
            printf("irA device=%d,   ir_carrior_len %d\n\r", airInfo.device, g_ir_arrays.ir_arrays[g_ir_arrays.ir_array_num].ir_carrior_len);
            g_ir_arrays.ir_array_num = 1;
            send_cnt++;
            // if(airInfo.device==634)
            // send_cnt=4;
        } else {
            g_ir_arrays.ir_array_num = 0;
            printf("getAirConditionerDat error\n");
        }
    } else
#endif
    {
        ir_status = IR_IDLE;
        ir_emitter_stop();
        unrequest_irq(IR_EMITTER_IRQ_IDX);
        send_cnt = 0;
        printf("ir stop");
        led_pwm_on_off(2);

		#if BYLE_APP_ENABLE
        rsp_ac_status();
		#endif
        if (!is_led_on_off()) {
            led_set_flash(4);
        } else {
            led_set_flash(2);
       	}

		#ifdef WAIT_IR_SEND_TO_TONE
        os_sem_post(&ir_send_sem);
		#endif
    }
}

void ac_ir_send_handle(void)
{
    if (g_ir_arrays.ir_array_num == 0)  {
        ac_ir_send_loop();
	}
}

#if MUSIC_LED
extern u8 MyLed_save_Cnt;
#endif

void ir_emitter(int action)
{
    u16 i = 0, j = 0, cmp_size, to_cnt;
    printf(" ir_emitter  =%d \n", ir_status);

    if (ir_status != IR_IDLE) {
        is_true_cmd = 0;
        return;
    }

	#if (IR_LIB_TYPE == lib_irA || IR_LIB_TYPE == lib_irC)
    if (IrLib_ok == 0) {
        printf(" IrLib_error =%d \n", IrLib_ok);
        return;
    }
	#endif

    // byle_kws_app_pause(1);
    g_ir_arrays.ir_array_num = 0;

	#if (IR_LIB_TYPE == lib_irB)
    printf("ir_emitter action=%d  airInfo.brand=%d\n", action, airInfo.brand);
    create_ir_arrays(&g_ir_arrays, airInfo.brand, action);
    printf("ivw ir_array_num:%d   ir_carrior_len %d", g_ir_arrays.ir_array_num, g_ir_arrays.ir_arrays[0].ir_carrior_len);
    for (i = 0; i < g_ir_arrays.ir_array_num; i++) {
        for (j = 0; j < g_ir_arrays.ir_arrays[i].ir_carrior_len; j++) {
            g_ir_arrays.ir_arrays[i].ir_carriors[j] = g_ir_arrays.ir_arrays[i].ir_carriors[j] / IR_UNIT_US;
        }
        printf("ir_array_num%d len%d:", i, g_ir_arrays.ir_arrays[i].ir_carrior_len);
        put_buf(&g_ir_arrays.ir_arrays[i], g_ir_arrays.ir_arrays[i].ir_carrior_len);
    }
	#endif

    ir_status = IR_AC_SEND;
    ir_emitter_start();
    send_cnt = 0;

	#ifdef BEEP_IO
    deep_timer_start(1);
	#endif

	#if MUSIC_LED
    if (MyLed_save_Cnt) {
        MyLed_save_Cnt = 0;
	}
	#endif

	#ifdef WAIT_IR_SEND_TO_TONE
    wati_ir_send_end();
	#endif
}

/*******************************************************************************
 * yk : 设置空调品牌
*******************************************************************************/
void brand_time_out(void)
{
    ir_status = IR_IDLE;
    if (set_brand_timer) {
        sys_hi_timeout_del(set_brand_timer);
    }
    set_brand_timer = 0;
    led_set_fade(1, 50); //	 led_set_flash(2);

	#ifdef ASR_FLASH_LED
    asr_led_flash_finish();
	#endif

    printf("brand_time_out=%d \n", set_brand_timer);
}

void set_brand_time_out(void)
{
    ir_status = IR_AC_BRAND;
    led_set_fade(100, 50); //

	#ifdef ASR_FLASH_LED
    asr_led_flash_start();
	#endif

    if (set_brand_timer) {
        sys_hi_timeout_del(set_brand_timer);
    }
    set_brand_timer = sys_hi_timeout_add(NULL, brand_time_out, BYLE_ASR_TIMEOUT * 1000);
    printf("set_brand_time_out=%d \n", set_brand_timer);

	#ifdef BEEP_IO
    deep_timer_start(2);
	#endif
}

static u8 cmd_index_repeat = 0;

void air_brand_change(u8 brand)
{
    printf(" ir_status   =%d \n", ir_status);

	#ifdef REPEAT_BRAND_FOR_SET
    if (power_set_brand_timer == 0 && airInfo.pp_num != 0) {
        is_true_cmd = 0;
        return;
    } else
	#endif
        if (ir_status != IR_AC_BRAND && ir_status != IR_AC_MACH) {
	        is_true_cmd = 0;
	        return;
    	}

	#if IR_LEARN_ENABLE
    if (ir_status == IR_AC_MACH || ir_status == IR_AC_BRAND) {
        housekeeper_irc_ac_match_stop();
    }
	#endif
    ir_status = IR_IDLE;

    if (set_brand_timer == 0) {
		#ifdef REPEAT_BRAND_FOR_SET
		#ifdef AC_TONE_ENTER_BRAND
        kws_play_tone(AC_TONE_ENTER_BRAND);
        is_true_cmd = 0;
		#endif
        set_brand_time_out();
        return;
		#endif
        printf(" set_brand_time_out off  =%d \n", is_true_cmd);
    }

    if (set_brand_timer) {
        sys_hi_timeout_del(set_brand_timer);
    }
    set_brand_timer = 0;

    if (brand < MAX_BRAND_NUM) {
        add_ac_ir_learn_brand(brand);
    }

	#ifdef BEEP_IO
    deep_timer_start(3);
	#endif

	#ifdef ASR_FLASH_LED
    asr_led_flash(4, 500);
	#endif

    led_set_flash(6);
    // ir_emitter(ACTION_OPEN);

	#ifdef REPEAT_BRAND_FOR_SET
	#ifdef AC_TONE_BRAND_OK
    kws_play_tone(AC_TONE_BRAND_OK);
    is_true_cmd = 0;
	#endif
	#endif

	#if BYLE_APP_ENABLE
    rsp_ac_status();
	#endif
}

/*******************************************************************************
 * yk : 红外语音Action
*******************************************************************************/
#if KWS_CMD_AUTO_MATCH_ACTION_EN

int kws_auto_match_ir_action(int cmd_index, unsigned int key_word_hash_code)
{
    is_true_cmd = 1;

	#ifdef REPEAT_BRAND_FOR_SET
    if (set_brand_timer == 0) {
        cmd_index_repeat = cmd_index;
    } else if (cmd_index_repeat != cmd_index) {
        is_true_cmd = 0;
        printf(" cmd_index_repeat=%d \n", cmd_index_repeat);
        return -1;
    }
	#endif

    printf("ir_emitter=%d  key_word_hash_code %d\n", cmd_index, key_word_hash_code);

	#ifdef SEND_USER_CMD_EXIT
    if (SEND_USER_CMD_EXIT == cmd_index) {
        printf("is_ir_busy=%d \n", is_ir_busy());
        if (is_ir_busy()) {
            return -1;
        }
    }
	#endif

    if (cmd_index >= NLU_CONTENT_SIZE) {
        return cmd_index;
	}

    switch (cmd_index) {
    case eCMD_wakeup_uni:
		#ifdef ASR_FLASH_LED
        asr_led_flash(2, 300);
		#endif
        break;
    }

    switch (key_word_hash_code) {
    case 121111656U: // 7恢复出厂设置
        factory_reset();
        break;
    case 3484489468U: // 1	//8 打开空调
        housekeeper_irc_set_ac_state(1);
        ir_emitter(ACTION_OPEN);
        break;
    case 2543416495U: // 2  //9 关闭空调
        housekeeper_irc_set_ac_state(0);
        ir_emitter(ACTION_CLOSE);
        break;
    case 2685685105U: //	 10  //自动模式
        housekeeper_irc_set_ac_mode(AC_MODE_AUTO);
        ir_emitter(ACTION_MODE_AUTO);
        break;
    case 189670108U: //	 11  //制冷模式
        housekeeper_irc_set_ac_mode(AC_MODE_COOL);
        ir_emitter(ACTION_MODE_COOL);
        break;
    case 3446463601U: // 12	//除湿模式//抽湿模式
        housekeeper_irc_set_ac_mode(AC_MODE_DRY);
        ir_emitter(ACTION_MODE_CHUSHI);
        break;
    case 2356087491U: //	13	//通风模式
        housekeeper_irc_set_ac_mode(AC_MODE_FAN);
        ir_emitter(ACTION_MODE_TONGF);
        break;
    case 3946129847U: // 14	 //制热模式
        housekeeper_irc_set_ac_mode(AC_MODE_HEAT);
        ir_emitter(ACTION_MODE_HOT);
        break;
    case 246084029U: // 16度
        housekeeper_irc_set_ac_tmp(ACTION_TEMP_16);
        ir_emitter(ACTION_TEMP_16);
        break;
    case 263303227U: // 17度
        housekeeper_irc_set_ac_tmp(ACTION_TEMP_17);
        ir_emitter(ACTION_TEMP_17);
        break;
    case 246024447U: // 18度
        housekeeper_irc_set_ac_tmp(ACTION_TEMP_18);
        ir_emitter(ACTION_TEMP_18);
        break;
    case 265001314U: // 19度
        housekeeper_irc_set_ac_tmp(ACTION_TEMP_19);
        ir_emitter(ACTION_TEMP_19);
        break;
    case 54308206U: // 20度
        housekeeper_irc_set_ac_tmp(ACTION_TEMP_20);
        ir_emitter(ACTION_TEMP_20);
        break;
    case 2956679400U: // 21度
        housekeeper_irc_set_ac_tmp(ACTION_TEMP_21);
        ir_emitter(ACTION_TEMP_21);
        break;
    case 2958883934U: // 22度
        housekeeper_irc_set_ac_tmp(ACTION_TEMP_22);
        ir_emitter(ACTION_TEMP_22);
        break;
    case 2956947519U: // 23度
        housekeeper_irc_set_ac_tmp(ACTION_TEMP_23);
        ir_emitter(ACTION_TEMP_23);
        break;
    case 2959330799U: // 24度
        housekeeper_irc_set_ac_tmp(ACTION_TEMP_24);
        ir_emitter(ACTION_TEMP_24);
        break;
    case 2959122262U: // 25度
        housekeeper_irc_set_ac_tmp(ACTION_TEMP_25);
        ir_emitter(ACTION_TEMP_25);
        break;
    case 2939549575U: // 26度
        housekeeper_irc_set_ac_tmp(ACTION_TEMP_26);
        ir_emitter(ACTION_TEMP_26);
        break;
    case 2956768773U: // 27度
        housekeeper_irc_set_ac_tmp(ACTION_TEMP_27);
        ir_emitter(ACTION_TEMP_27);
        break;
    case 2939489993U: // 28度
        housekeeper_irc_set_ac_tmp(ACTION_TEMP_28);
        ir_emitter(ACTION_TEMP_28);
        break;
    case 2958466860U: // 29度
        housekeeper_irc_set_ac_tmp(ACTION_TEMP_29);
        ir_emitter(ACTION_TEMP_29);
        break;
    case 2496111085U: // 30度
        housekeeper_irc_set_ac_tmp(ACTION_TEMP_30);
        ir_emitter(ACTION_TEMP_30);
        break;
    case 2766390924U: /*自动风速*/
        housekeeper_irc_set_ac_wind(AC_WIND_AUTO);
        ir_emitter(ACTION_WIND_AUTO);
        break;
    case 4180112974U: /*最小风速*/
        housekeeper_irc_set_ac_wind(AC_WIND_LOW);
        ir_emitter(ACTION_WIND_MIN);
        break;
        // case   eCMD_WIND_MID://32	 //中等风量
        //        housekeeper_irc_set_ac_wind(AC_WIND_MID);
    //	ir_emitter(ACTION_WIND_MID);
    //		 break;
    case 271510002U: /*最大风速*/ // 最大风量
        housekeeper_irc_set_ac_wind(AC_WIND_HIGH);
        ir_emitter(ACTION_WIND_MAX);
        break;
        // case 	eCMD_WIND_UDLR_AUTO://开启扫风
        //  housekeeper_irc_set_ac_swept(0);
        //  ir_emitter(ACTION_WIND_SX);
        //  break;
        //  case	  924924697U:/*关闭上下扫风*/
        //     housekeeper_irc_set_ac_swept(1);
        //  ir_emitter(ACTION_WIND_STOP);
        //  break;

    case 1555509158U: /*打开上下扫风*/
        housekeeper_irc_set_ac_swept(2);
        ir_emitter(ACTION_WIND_SX);
        break;
        //		case   eCMD_WIND_JZ://35	//居中扫风
        //
        //		housekeeper_irc_set_ac_swept(0);
        //					ir_emitter(ACTION_WIND_JZ);
        //				 break;
        //		case   eCMD_WIND_UD_STOP://	 36  //停止扫风
        //
        //		              housekeeper_irc_set_ac_swept(4);
        //					ir_emitter(ACTION_WIND_STOP);
        //				 break;
        //
        //
        //		             housekeeper_irc_set_ac_swept(3);
        //				ir_emitter(ACTION_WIND_UD);
        //				 break;
    case 924924697U: /*关闭上下扫风*/
        housekeeper_irc_set_ac_swept(5);
        ir_emitter(ACTION_WIND_UD_STOP);
        break;

#if IR_LEARN_ENABLE
    case 2029416162U:                     /*匹配空调*/
        housekeeper_irc_ac_match_start(); //	 housekeeper_irc_ac_scan_start();
        break;
    case 4275088110U: /*退出匹配*/
        housekeeper_irc_ac_match_stop(); //  ac_scan_exit();
        break;
#endif

    case 2014785434U: /*设置空调品牌*/
        set_brand_time_out(); // housekeeper_irc_ac_scan_start();
        break;
        // case   eCMD_BRAND_SEARCH://	39	 搜索空调
        // #if IR_LEARN_ENABLE
        // housekeeper_irc_ac_match_start();
        // #else
        // set_brand_time_out();//
        // #endif
        // break;
        // case   eCMD_BRAND_SEARCH_STOP://	  40 停止搜索
        // #if IR_LEARN_ENABLE
        // housekeeper_irc_ac_match_stop();
        // #else
        // brand_time_out();//
        // #endif
        // break;
    case 2217774873U /*定时一小时*/:
        AC_Timer_off_Set(60 * 60);
        break;
    case 3468537827U /*定时二小时*/:
        AC_Timer_off_Set(2 * 60 * 60);
        break;
    case 3896191154U /*定时四小时*/:
        AC_Timer_off_Set(4 * 60 * 60);
        break;
    case 1229259160U /*定时八小时*/:
        AC_Timer_off_Set(8 * 60 * 60);
        break;
    case 3946143584U /*取消定时*/:
        AC_Timer_off_Set(0);
        break;
    case 1625945404U /*奥克斯空调*/: //	 42
        air_brand_change(BRAND_AUX);
        break;
    case 1645623836U /*志高空调*/: // 43
        air_brand_change(BRAND_ZHIGAO);
        break;
    case 2348840851U /*松下空调*/: // 44
        air_brand_change(BRAND_SONGXIA);
        break;
    case 2588786839U /*格力空调*/: //  45
        air_brand_change(BRAND_GREE);
        break;
    case 912290689U /*海信空调*/: // 46
        air_brand_change(BRAND_HAIXIN);
        break;
    case 79839012U /*海尔空调*/: // 47
        air_brand_change(BRAND_HAIER);
        break;
    case 2901191638U /*科龙空调*/: //://48
        air_brand_change(BRAND_KELON);
        break;
    case 361127453U /*美的空调*/: // 49
        air_brand_change(BRAND_MIDEA);
        break;
    case 778384760U /*长虹空调*/: // 50
        air_brand_change(BRAND_CHANGHONG);
        break;
    case 2849390774U /*日立空调*/: // 51
        air_brand_change(BRAND_RILI);
        break;
    case 3835200398U /*大金空调*/: // 52
        air_brand_change(BRAND_DAJIN);
        break;
    case 3781863144U /*小米空调*/: // 53
        air_brand_change(BRAND_XIAOMI);
        break;
    case 3957817083U /*三星空调*/: // 54
        air_brand_change(BRAND_SANSUNG);
        break;
        //		case   eCMD_BRAND_SANLING://55
        //					air_brand_change(BRAND_SANLING);
        //				 break;
        //		case   eCMD_BRAND_HUALING://56
        //					air_brand_change(BRAND_HUALING);
        //				 break;
    case 2169286098U /*小天鹅空调*/: // 57
        air_brand_change(BRAND_XIAOTIANER);
        break;
    case 4287896763U /*康佳空调*/: // 58
        air_brand_change(BRAND_KANGJIA);
        break;
        //		case   eCMD_BRAND_YUETU	 ://59
        //					air_brand_change(BRAND_YUETU);
        //				 break;
        //		case   eCMD_BRAND_SANLINGDIANJI:// 60
        //					air_brand_change(BRAND_SANLINGDIANJI);
        //				 break;
    case 2306078739U /*格兰仕空调*/: //:// 61
        air_brand_change(BRAND_GELANSHI);
        break;
        //		case   eCMD_BRAND_YANGZI://62
        //					air_brand_change(BRAND_YANGZI);
        //				 break;
    case 1423049259U /*创维空调*/: // 63
        air_brand_change(BRAND_CHUANGWEI);
        break;
    case 499570582U /*东芝空调*/: // 64
        air_brand_change(BRAND_DONGZHI);
        break;
        //		case   eCMD_BRAND_SANYANG  ://65
        //					air_brand_change(BRAND_SANYANG);
        //				 break;
        //		case   eCMD_BRAND_YORK://  66
        //					air_brand_change(BRAND_YORK);
        //				 break;
        //		case   eCMD_BRAND_YINGHUA://67
        //					air_brand_change(BRAND_YINGHUA);
        //				 break;
        //		case   eCMD_BRAND_NEITIAN://68
        //					air_brand_change(BRAND_NEITIAN);
        //				 break;
        //		case   eCMD_BRAND_XINKE	 ://://69
        //					air_brand_change(BRAND_XINKE);
        //				 break;
        //		case   eCMD_BRAND_HUABAO://70
        //					air_brand_change(BRAND_HUABAO);
        //				 break;
        //		case   eCMD_BRAND_CHANGLING	 ://71
        //					air_brand_change(BRAND_CHANGLING);
        //				 break;
        //		case   eCMD_BRAND_LESHENG://72
        //					air_brand_change(BRAND_LESHENG);
        //				 break;
        //		case   eCMD_BRAND_MAIKEWEIER://	73
        //					air_brand_change(BRAND_MAIKEWEIER);
        //				 break;
        //		case   eCMD_BRAND_FEILIPU://74
        //					air_brand_change(BRAND_FEILIPU);
        //				 break;
    case 2478773360U /*l g 空调*/: // 75
        air_brand_change(BRAND_LG);
        break;
    case 497369568U /*t c l 空调*/: //	 77

        air_brand_change(BRAND_TCL);
        break;

#ifdef EN_FAN_IR

    case 2079819407U /*匹配风扇*/:
        fan_ir_match_start();
        break;
    case 3534892713U /*打开风扇*/:
        fan_ir_emitter(FAN_OPEN);
        break;
    case 2593819740U /*关闭风扇*/:
        fan_ir_emitter(FAN_CLOSE);
        break;
    case 2452016713U /*风扇摇头*/:
        fan_ir_emitter(FAN_SWING);
        break;
    case 778919095U /*改变风速*/:
        fan_ir_emitter(FAN_SPEED);
        break;
    case 659196238U /*增加风速*/:
        fan_ir_emitter(FAN_SPEED_UP);
        break;
    case 184600555U /*减小风速*/:
        fan_ir_emitter(FAN_SPEED_DM);
        break;
    case 1261150868U /*切换风类*/:
        fan_ir_emitter(FAN_SPEED_MODE);
        break;
    case 2450736260U /*风扇定时*/:
        fan_ir_emitter(FAN_TIMER);
        break;
#endif

#ifdef EN_TV_IR
    case 2009872990U /*匹配电视*/:
        tv_ir_match_start();
        break;
    case 3464946296U /*打开电视*/:
        tv_ir_emitter(TV_OPEN);
        break;
    case 2523873323U /*关闭电视*/:
        tv_ir_emitter(TV_CLOSE);
        break;
    case 658362109U /*增加频道*/:
    case 4282169585U /*下一台*/:
        tv_ir_emitter(TV_CH_UP);
        break;
    case 1958773788U /*减少频道*/:
    case 3394665904U /*上一台*/:
        tv_ir_emitter(TV_CH_DM);
        break;
    case 3949211546U /*增大电视音量*/:
        tv_ir_emitter(TV_VOL_UP);
        break;
    case 1812634826U /*减小电视音量*/:
        tv_ir_emitter(TV_VOL_DOWM);
        break;
    case 644025303U /*电视静音*/:
        tv_ir_emitter(TV_MUTE);
        break;
    case 4044933668U /*取消静音*/:
        tv_ir_emitter(TV_MUTE);
        break;
    case 167140542U /*切换信号源*/:
        tv_ir_emitter(TV_SOURCE);
        break;
#endif

#ifdef EN_LAMP_IR
    case 1992143457U /*匹配灯具*/:
        lamp_ir_match_start();
        break;
    case 3447216717U /*打开灯光*/:
        lapm_ir_emitter(LAMP_OPEN);
        break;
    case 2506143744U /*关闭灯光*/:
        lapm_ir_emitter(LAMP_CLOSE);
        break;
    case 607626880U /*增加色温*/:
        lapm_ir_emitter(LAMP_COLOR_TEMP_UP);
        break;
    case 1908038559U /*减少色温*/:
        lapm_ir_emitter(LAMP_COLOR_TEMP_DM);
        break;
    case 538242739U /*增加亮度*/:
        lapm_ir_emitter(LAMP_LIGHT_UP);
        break;
    case 1838654418U /*减少亮度*/:
        lapm_ir_emitter(LAMP_LIGHT_DM);
        break;
    case 3421717457U /*打开夜灯*/:
        lapm_ir_emitter(LAMP_NIGHT_OPEN);
        break;
    case 2480644484U /*关闭夜灯*/:
        lapm_ir_emitter(LAMP_NIGHT_CLOSE);
        break;
#endif

    }
    return -1;
}

#else

int ir_emitter_handle_action(int cmd_index)
{
    is_true_cmd = 1;

	#ifdef REPEAT_BRAND_FOR_SET
    if (set_brand_timer == 0) {
        cmd_index_repeat = cmd_index;
    } else if (cmd_index_repeat != cmd_index) {
        is_true_cmd = 0;
        printf(" cmd_index_repeat=%d \n", cmd_index_repeat);
        return -1;
    }
	#endif

    printf("ir_emitter=%d \n", cmd_index);

	#ifdef SEND_USER_CMD_EXIT
    if (SEND_USER_CMD_EXIT == cmd_index) {
        printf("is_ir_busy=%d \n", is_ir_busy());
        if (is_ir_busy()) {
            return -1;
        }
    }
	#endif

    if (cmd_index >= NLU_CONTENT_SIZE) {
        return cmd_index;
    }

    switch (cmd_index) {
	#ifdef user_wakeup_uni1
    case user_wakeup_uni1:
	#endif
    case eCMD_wakeup_uni:
		#ifdef ASR_FLASH_LED
        asr_led_flash(2, 300);
		#endif
        break;

	//*************************************
	//	红外清除
	//*************************************
    case eCMD_BRAND_DEFAULT: // 7恢复出厂设置
        factory_reset();
        break;

	//*************************************
	//	空调控制
	//*************************************
    case eCMD_ACTION_OPEN: // 1	//8 打开空调
        housekeeper_irc_set_ac_state(1);
        ir_emitter(ACTION_OPEN);
        break;
    case eCMD_ACTION_CLOSE: // 2  //9 关闭空调
        housekeeper_irc_set_ac_state(0);
        ir_emitter(ACTION_CLOSE);
        break;
    case eCMD_MODE_AUTO: //	 10  //自动模式
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_mode(AC_MODE_AUTO);
        ir_emitter(ACTION_MODE_AUTO);
        break;
    case eCMD_MODE_COOL: //	 11  //制冷模式
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_mode(AC_MODE_COOL);
        ir_emitter(ACTION_MODE_COOL);
        break;
    case eCMD_MODE_CHUSHI: // 12	//除湿模式//抽湿模式
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_mode(AC_MODE_DRY);
        ir_emitter(ACTION_MODE_CHUSHI);
        break;
    case eCMD_MODE_TONGF: //	13	//通风模式
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_mode(AC_MODE_FAN);
        ir_emitter(ACTION_MODE_TONGF);
        break;
    case eCMD_MODE_HOT: // 14	 //制热模式
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_mode(AC_MODE_HEAT);
        ir_emitter(ACTION_MODE_HOT);
        break;
    case eCMD_ACTION_TEMP_16: // 15  //16度
    case eCMD_ACTION_TEMP_17: // 16  //17度
    case eCMD_ACTION_TEMP_18: // 17	 //18度
    case eCMD_ACTION_TEMP_19: // 18	 //19度
    case eCMD_ACTION_TEMP_20: // 19	 //20度
    case eCMD_ACTION_TEMP_21: // 20	 //21度
    case eCMD_ACTION_TEMP_22: // 21	 //22度
    case eCMD_ACTION_TEMP_23: // 22	 //23度
    case eCMD_ACTION_TEMP_24: // 23	 //24度
    case eCMD_ACTION_TEMP_25: // 24	 //25度
    case eCMD_ACTION_TEMP_26: // 25	 //26度
    case eCMD_ACTION_TEMP_27: // 26	 //27度
    case eCMD_ACTION_TEMP_28: // 27	 //28度
    case eCMD_ACTION_TEMP_29: // 28	 //29度
    case eCMD_ACTION_TEMP_30: // 29	 //30度
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_tmp(cmd_index - eCMD_ACTION_TEMP_16 + 16);
        ir_emitter(cmd_index - eCMD_ACTION_TEMP_16 + ACTION_TEMP_16);
        break;
    case eCMD_WIND_AUTO: //	 30:// //自动风量
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_wind(AC_WIND_AUTO);
        ir_emitter(ACTION_WIND_AUTO);
        break;
    case eCMD_WIND_MIN: // 31	 //最小风量
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_wind(AC_WIND_LOW);
        ir_emitter(ACTION_WIND_MIN);
        break;
    case eCMD_WIND_MID: // 32	 //中等风量
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_wind(AC_WIND_MID);
        ir_emitter(ACTION_WIND_MID);
        break;
    case eCMD_WIND_MAX: // 33	//最大风量
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_wind(AC_WIND_HIGH);
        ir_emitter(ACTION_WIND_MAX);
        break;
    case eCMD_WIND_UDLR_AUTO: // 开启扫风
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_swept(0);
        ir_emitter(ACTION_WIND_SX);
        break;
    case eCMD_WIND_UDLR_STOP: //   36  //停止扫风
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_swept(1);
        ir_emitter(ACTION_WIND_STOP);
        break;
    case eCMD_WIND_UD_AUTO: // 34	 //上下扫风
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_swept(2);
        ir_emitter(ACTION_WIND_SX);
        break;
    case eCMD_WIND_JZ: // 35	//居中扫风
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_swept(0);
        ir_emitter(ACTION_WIND_JZ);
        break;
    case eCMD_WIND_UD_STOP: //	 36  //停止扫风
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_swept(4);
        ir_emitter(ACTION_WIND_STOP);
        break;
    case eCMD_WIND_LR_AUTO: // 37	 //左右摆风
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_swept(3);
        ir_emitter(ACTION_WIND_UD);
        break;
    case eCMD_WIND_LR_STOP: // 38	停止摆风
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        housekeeper_irc_set_ac_swept(5);
        ir_emitter(ACTION_WIND_UD_STOP);
        break;

	//*************************************
	//	空调匹配、搜索
	//*************************************
	#if IR_LEARN_ENABLE
    case eCMD_BRAND_MATCH:
        housekeeper_irc_ac_match_start(); //	 housekeeper_irc_ac_scan_start();
        break;
    case eCMD_BRAND_MATCH_ST:
        housekeeper_irc_ac_match_stop(); //  ac_scan_exit();
        break;
	#endif



    case eCMD_BRAND_SEARCH: //	39	 搜索空调
		#if IR_LEARN_ENABLE
        housekeeper_irc_ac_match_start();
		#else
        set_brand_time_out(); //
		#endif
        break;

    case eCMD_BRAND_SEARCH_STOP: //	  40 停止搜索
		#if IR_LEARN_ENABLE
        housekeeper_irc_ac_match_stop();
		#else
        brand_time_out(); //
		#endif
        break;

	//*************************************
	//	空调定时
	//*************************************
    case eCMD_TIME_1H:
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        AC_Timer_off_Set(60 * 60);
        break;
    case eCMD_TIME_2H:
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        AC_Timer_off_Set(2 * 60 * 60);
        break;
    case eCMD_TIME_4H:
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        AC_Timer_off_Set(4 * 60 * 60);
        break;
    case eCMD_TIME_8H:
    	if(!yk_get_ac_pwr_state()) {
    		is_true_cmd = 0;
			break;
    	}
        AC_Timer_off_Set(8 * 60 * 60);
        break;
    case eCMD_TIME_CANCEL:
        AC_Timer_off_Set(0);
        break;

	//*************************************
	//	空调品牌设置
	//*************************************
	case eCMD_BRAND_SET:
        set_brand_time_out(); // housekeeper_irc_ac_scan_start();
        break;

    case eCMD_BRAND_AUX: //	 42
        air_brand_change(BRAND_AUX);
        break;
    case eCMD_BRAND_ZHIGAO: // 43
        air_brand_change(BRAND_ZHIGAO);
        break;
    case eCMD_BRAND_SONGXIA: // 44
        air_brand_change(BRAND_SONGXIA);
        break;
    case eCMD_BRAND_GREE: //  45
        air_brand_change(BRAND_GREE);
        break;
    case eCMD_BRAND_HAIXIN: // 46
        air_brand_change(BRAND_HAIXIN);
        break;
    case eCMD_BRAND_HAIER: // 47
        air_brand_change(BRAND_HAIER);
        break;
    case eCMD_BRAND_KELON: //://48
        air_brand_change(BRAND_KELON);
        break;
    case eCMD_BRAND_MIDEA: // 49
        air_brand_change(BRAND_MIDEA);
        break;
    case eCMD_BRAND_CHANGHONG: // 50
        air_brand_change(BRAND_CHANGHONG);
        break;
    case eCMD_BRAND_RILI: // 51
        air_brand_change(BRAND_RILI);
        break;
    case eCMD_BRAND_DAJIN: // 52
        air_brand_change(BRAND_DAJIN);
        break;
    case eCMD_BRAND_XIAOMI: // 53
        air_brand_change(BRAND_XIAOMI);
        break;
    case eCMD_BRAND_SANSUNG: // 54
        air_brand_change(BRAND_SANSUNG);
        break;
    case eCMD_BRAND_SANLING: // 55
        air_brand_change(BRAND_SANLING);
        break;
    case eCMD_BRAND_HUALING: // 56
        air_brand_change(BRAND_HUALING);
        break;
    case eCMD_BRAND_XTE: // 57
        air_brand_change(BRAND_XIAOTIANER);
        break;
    case eCMD_BRAND_KANGJIA: // 58
        air_brand_change(BRAND_KANGJIA);
        break;
    case eCMD_BRAND_YUETU: // 59
        air_brand_change(BRAND_YUETU);
        break;
    case eCMD_BRAND_SANLINGDIANJI: // 60
        air_brand_change(BRAND_SANLINGDIANJI);
        break;
    case eCMD_BRAND_GELANSHI: //:// 61
        air_brand_change(BRAND_GELANSHI);
        break;
    case eCMD_BRAND_YANGZI: // 62
        air_brand_change(BRAND_YANGZI);
        break;
    case eCMD_BRAND_CHUANGWEI: // 63
        air_brand_change(BRAND_CHUANGWEI);
        break;
    case eCMD_BRAND_DONGZHI: // 64
        air_brand_change(BRAND_DONGZHI);
        break;
    case eCMD_BRAND_SANYANG: // 65
        air_brand_change(BRAND_SANYANG);
        break;
    case eCMD_BRAND_YORK: //  66
        air_brand_change(BRAND_YORK);
        break;
    case eCMD_BRAND_YINGHUA: // 67
        air_brand_change(BRAND_YINGHUA);
        break;
    case eCMD_BRAND_NEITIAN: // 68
        air_brand_change(BRAND_NEITIAN);
        break;
    case eCMD_BRAND_XINKE: //://69
        air_brand_change(BRAND_XINKE);
        break;
    case eCMD_BRAND_HUABAO: // 70
        air_brand_change(BRAND_HUABAO);
        break;
    case eCMD_BRAND_CHANGLING: // 71
        air_brand_change(BRAND_CHANGLING);
        break;
    case eCMD_BRAND_LESHENG: // 72
        air_brand_change(BRAND_LESHENG);
        break;
    case eCMD_BRAND_MAIKEWEIER: //	73
        air_brand_change(BRAND_MAIKEWEIER);
        break;
    case eCMD_BRAND_FEILIPU: // 74
        air_brand_change(BRAND_FEILIPU);
        break;
    case eCMD_BRAND_LG:  // 75
    case eCMD_BRAND_LG1: // 76
        air_brand_change(BRAND_LG);
        break;
    case eCMD_BRAND_TCL:  //	 77
    case eCMD_BRAND_TCL1: // 78
    case eCMD_BRAND_TCL2: // 79
    case eCMD_BRAND_TCL3: //	 80
    case eCMD_BRAND_TCL4: // 81
        air_brand_change(BRAND_TCL);
        break;

	//*************************************
	//	红外单键匹配、控制
	//*************************************
#ifdef EN_FAN_IR
    case eCMD_SET_FAN_PAIR:
        fan_ir_match_start();
        break;
    case eCMD_FAN_OPEN:
        fan_ir_emitter(FAN_OPEN);
        break;
    case eCMD_FAN_CLOSE:
        fan_ir_emitter(FAN_CLOSE);
        break;
    case eCMD_FAN_SWING:
        fan_ir_emitter(FAN_SWING);
        break;
    case eCMD_FAN_SPEED:
        fan_ir_emitter(FAN_SPEED);
        break;
    case eCMD_FAN_SPEED_UP:
        fan_ir_emitter(FAN_SPEED_UP);
        break;
    case eCMD_FAN_SPEED_DM:
        fan_ir_emitter(FAN_SPEED_DM);
        break;
    case eCMD_FAN_SPEED_MODE:
        fan_ir_emitter(FAN_SPEED_MODE);
        break;
    case eCMD_FAN_TIMER:
        fan_ir_emitter(FAN_TIMER);
        break;
#endif

#ifdef EN_TV_IR
    case eCMD_SET_TV_PAIR:
        tv_ir_match_start();
        break;
    case eCMD_TV_OPEN:
        tv_ir_emitter(TV_OPEN);
        break;
    case eCMD_TV_CLOSE:
        tv_ir_emitter(TV_CLOSE);
        break;
    case eCMD_TV_CH_UP:
        tv_ir_emitter(TV_CH_UP);
        break;
    case eCMD_TV_CH_DM:
        tv_ir_emitter(TV_CH_DM);
        break;
    case eCMD_TV_VOL_UP:
        tv_ir_emitter(TV_VOL_UP);
        break;
    case eCMD_TV_VOL_DOWM:
        tv_ir_emitter(TV_VOL_DOWM);
        break;
    case eCMD_TV_MUTE:
        tv_ir_emitter(TV_MUTE);
        break;
    case eCMD_TV_UNMUTE:
        tv_ir_emitter(TV_MUTE);
        break;
    case eCMD_TV_SOURCE:
        tv_ir_emitter(TV_SOURCE);
        break;
#endif

#ifdef EN_LAMP_IR
    case eCMD_SET_LAMP_PAIR:
        lamp_ir_match_start();
        break;
    case eCMD_LAMP_OPEN:
        lapm_ir_emitter(LAMP_OPEN);
        break;
    case eCMD_LAMP_CLOSE:
        lapm_ir_emitter(LAMP_CLOSE);
        break;
    case eCMD_LAMP_COLOR_TEMP_UP:
        lapm_ir_emitter(LAMP_COLOR_TEMP_UP);
        break;
    case eCMD_LAMP_COLOR_TEMP_DM:
        lapm_ir_emitter(LAMP_COLOR_TEMP_DM);
        break;
    case eCMD_LAMP_LIGHT_UP:
        lapm_ir_emitter(LAMP_LIGHT_UP);
        break;
    case eCMD_LAMP_LIGHT_DM:
        lapm_ir_emitter(LAMP_LIGHT_DM);
        break;
    case eCMD_LAMP_NIGHT_OPEN:
        lapm_ir_emitter(LAMP_NIGHT_OPEN);
        break;
    case eCMD_LAMP_NIGHT_CLOSE:
        lapm_ir_emitter(LAMP_NIGHT_CLOSE);
        break;
#endif

	//*************************************
	//	yk：其他非红外指令(匹配搜索时，指令无效)
	//*************************************
	default:
		if (is_matching || set_brand_timer) {
			is_true_cmd = 0;
		}
		break;
    }

	//*************************************
	// 过滤红外操作进行时不需要响应的指令
	//*************************************
    if (is_true_cmd == 0) {
        return -1;
    }
    return cmd_index;
}
#endif

/*******************************************************************************
 * yk :
*******************************************************************************/
#ifdef REPEAT_BRAND_FOR_SET
void power_set_timer_out(void)
{
    power_set_brand_timer = 0;
}
#endif

bool is_ir_busy(void)
{
    if (ir_emtter_on || ir_status == IR_AC_MACH) {
        return 1;
    }
    return 0;
}

void ms10_timer_out(void *priv)
{
    if (ir_status != IR_IDLE) {
        os_sem_post(&ir_task_sem);
    }
}

#ifdef IR_EMTTER_TEST_MODE

u8 test_ir_satus = IR_LEARN;
u16 test_timer_out = 0;
void test_end(void)
{
    printf("test_end9999999999999999\n");
}
void test_mode(void)
{
    printf("test_mode\n");
    ir_status = IR_TEST_MODE;
    test_ir_satus = IR_IDLE;
    gByle_kws_ctl.is_audio_on = 1;
}
void send_test_data_633(void)
{
    airInfo.device = 633;
    housekeeper_irc_set_ac_state(1);
    if (0 == getAirConditionerDat(&airInfo, &g_ir_arrays.ir_arrays[0].ir_carrior_len, &g_ir_arrays.ir_arrays[0].ir_carriors[0])) {
        for (int j = 0; j < g_ir_arrays.ir_arrays[0].ir_carrior_len; j++) {
            g_ir_arrays.ir_arrays[0].ir_carriors[j] = g_ir_arrays.ir_arrays[0].ir_carriors[j] / IR_UNIT_US;
        }
        printf("irA test device=%d,	ir_carrior_len %d\n\r", airInfo.device, g_ir_arrays.ir_arrays[g_ir_arrays.ir_array_num].ir_carrior_len);
        g_ir_arrays.ir_array_num = 1;
        send_cnt = 5;
    }
    ir_emitter_start();
}

void test_receive_data()
{
    uint16_t codenum = 0;

    printf("test_receive_data%d:\r\n", g_ir_arrays.ir_arrays[0].ir_carrior_len);
    for (codenum = 0; codenum < g_ir_arrays.ir_arrays[0].ir_carrior_len; codenum++) {
        printf("d[%d]:%d", codenum + 1, g_ir_arrays.ir_arrays[0].ir_carriors[codenum] * RECEIVE_TIMER_UNIT_US);
        g_ir_arrays.ir_arrays[0].ir_carriors[codenum] = g_ir_arrays.ir_arrays[0].ir_carriors[codenum] * RECEIVE_TIMER_UNIT_US / 40;
        if (codenum % 2 == 0)
            g_ir_arrays.ir_arrays[0].ir_carriors[codenum] -= 1;
        else
            g_ir_arrays.ir_arrays[0].ir_carriors[codenum] += 2;
    }
    if (0 == matchAirConditionerCode(&g_ir_arrays.ir_arrays[0].ir_carriors[0], g_ir_arrays.ir_arrays[0].ir_carrior_len, &codenum)) {
        is_receive_ok = 0;
        if (codenum == 633 || codenum == 634) {// 测试代码
            kws_play_tone(BYLE_KWS_IDEX_TONE_PAIROK); // 测试成功
            user_send_key_msg(MSG_LED_GREEG);
        }
    }
}

void ir_test_handle(void)
{
    gByle_kws_ctl.is_audio_on = 1;
    // printf("test_ir_satus=%d %d\n",test_ir_satus,test_timer_out);

	#if MUSIC_LED
    MyLed_save_Cnt = 0;
	#endif

    if (tone_get_status()) {
        return;
    }
    if (test_timer_out) {
        if (--test_timer_out == 0) {
            test_ir_satus = IR_IDLE;
            led_pwm_on_off(0);
            gByle_kws_ctl.is_audio_on = 1;
        }
    }

    switch (test_ir_satus) {
    case IR_IDLE:
        kws_play_tone(BYLE_KWS_IDEX_TONE_SET_PAIR); // 播放“匹配空调”
        test_ir_satus = IR_TEST_MODE;               // 测试开始
        test_timer_out = 30;
        user_send_key_msg(MSG_LED_REG);
        break;
    case IR_TEST_MODE:
        printf("IR_TEST_MODE=%d,\r\n", test_timer_out);
        if (test_timer_out == 25) // 发送测试数据
        {
            send_test_data_633();
            test_ir_satus = IR_AC_SEND; // 发送测试代码
            test_timer_out = 30;
        }
        break;
    case IR_AC_SEND:
        printf("IR_AC_SEND=%d %d\r\n", test_timer_out, g_ir_arrays.ir_array_num);
        if (test_timer_out == 5 || g_ir_arrays.ir_array_num == 0) {// 匹配超时 || 发送成功
            ir_emitter_stop();
            unrequest_irq(IR_EMITTER_IRQ_IDX);
            test_timer_out = 0;
        }
        if (test_timer_out < 5) {
            test_ir_satus = IR_AC_MACH; // 进入匹配
            led_pwm_on_off(0);
            user_in_ac_match();
            gByle_kws_ctl.is_audio_on = 1;
            test_timer_out = 20; // 5 s 超
        }
        break;
    case IR_AC_MACH:
        printf("IR_AC_MACH=%d %d\r\n", test_timer_out, is_receive_ok);
        if (is_receive_ok >= 4) {// 匹配成功
            ir_timer_stop();
            printf("receive_ir cnt=%d,\r\n", is_receive_ok);
            test_receive_data();
        } else if (test_timer_out == 5) {// 匹配超时
            ir_timer_stop();
        }
        break;
    }
}

#endif

int iremitterMsgProccess(int Msg)
{
    switch (Msg) {
	#if IR_LEARN_ENABLE
    case MSG_IR_EMITTER_TEST:
        printf("MSG_IR_EMITTER_TEST start");
        housekeeper_irc_ac_match_start();
        break;

    case MSG_IR_RECEIVE_TEST_OK:
        sys_hi_timeout_add(NULL, send_test_data, 300);
		#ifdef WAIT_IR_SEND_TO_TONE
        wati_ir_send_end();
		#endif
        break;
	#endif
    }
}

void ir_task(void *arg)
{
    os_sem_create(&ir_task_sem, 0);
    sys_hi_timer_add(NULL, ms10_timer_out, 100);

    while (1) {
        os_sem_pend(&ir_task_sem, 0);

        switch (ir_status) {
		#if IR_LEARN_ENABLE
		#if defined(EN_FAN_IR) || defined(EN_TV_IR) || defined(EN_LAMP_IR)//yk:
        case IR_LEARN:
            ir_learn_handle();
            break;
        case IR_LEARN_SEND:
            learn_ir_send_handle();
            break;
		#endif
        case IR_AC_MACH:
            ac_match_handle();
            break;
		#endif

        case IR_AC_SEND:
            ac_ir_send_handle();
            break;
        case IR_AC_SEARCH:
            search_handle();
            break;

		#ifdef IR_EMTTER_TEST_MODE
        case IR_TEST_MODE:
            ir_test_handle();
            break;
		#endif
        }
    }
}

void ir_emitter_init(void)
{
    u32 timer_clk;
    int err = 1;
    printf("ir_emitter_init\n");

	#ifdef WAIT_IR_SEND_TO_TONE
    os_sem_create(&ir_send_sem, 0);
	#endif

    ir_emtter_read_info();

	#ifdef REPEAT_BRAND_FOR_SET
    power_set_brand_timer = sys_hi_timeout_add(NULL, power_set_timer_out, BYLE_ASR_TIMEOUT * 1000);
	#endif

	#if (IR_LIB_TYPE == lib_irA || IR_LIB_TYPE == lib_irC)
    IrLibVersion soft, lib;
    char *compile_time;
    if (getIrLibVersion(&soft, &lib, &compile_time) == 0) {
        printf("soft V%x.%02x.%02x lib V%x.%02x.%02x @ %s \n", soft.hVer, soft.mVer, soft.sVer, lib.hVer, lib.mVer, lib.sVer, compile_time);
        IrLib_ok = 1;
    } else {
        IrLib_ok = 0;
        printf("get version err!\n");
    }
	#endif
    //   housekeeper_irc_ac_match_start();

    err = task_create(ir_task, NULL, "ir_task");
    if (err != OS_NO_ERR) {
        printf("%s creat fail %x\n", __FUNCTION__, err);
    }

	#ifdef IR_EMTTER_TEST_MODE
    test_mode();
	#endif
    //  sys_hi_timeout_add(NULL, test_end, BYLE_ASR_TIMEOUT*8000);
    // ir_emitter(ACTION_OPEN);
}

const uint16_t test_wav[84] = {750, 997, 56, 53, 56, 115, 56, 115, 56, 53, 56, 115, 56, 53, 56, 115, 56, 53, 56, 53, 56, 53, 56, 53, 56, 115, 56, 115, 56, 115, 56, 115, 56, 53, 56, 53, 56, 115, 56, 53, 56, 115,
                               56, 53, 56, 115, 56, 53, 56, 115, 56, 53, 56, 53, 56, 53, 56, 53, 56, 53, 56, 53, 56, 53, 56, 53, 56, 115, 56, 53, 56, 115, 56, 53, 56, 53, 56, 53, 56, 53, 56, 53, 53, 20000};
u16 send_test_end_timer_out = 0;
void send_test_end(void *priv)
{
    printf(" ir_status=%x\n", ir_status);
    gByle_kws_ctl.is_audio_on = 0;
    if (ir_status == IR_IDLE) {
        user_send_key_msg(MSG_LED_GREEG);
		#ifdef AC_TONE_PAIROK
//        kws_play_tone(BYLE_KWS_IDEX_TONE_PAIROK);//yk:
		#endif
        sys_hi_timer_del(send_test_end_timer_out);
    }
}

void send_test_data(void)
{
    airInfo.device = 634;
    housekeeper_irc_set_ac_state(1);
    /* if(0 == getAirConditionerDat(&airInfo,&g_ir_arrays.ir_arrays[0].ir_carrior_len, &g_ir_arrays.ir_arrays[0].ir_carriors[0]))
     {
           for( int j=0;j<g_ir_arrays.ir_arrays[0].ir_carrior_len;j++)
              g_ir_arrays.ir_arrays[0].ir_carriors[j]= g_ir_arrays.ir_arrays[0].ir_carriors[j]/IR_UNIT_US;
               printf("irA test device=%d,	 ir_carrior_len %d\n\r",airInfo.device,g_ir_arrays.ir_arrays[g_ir_arrays.ir_array_num].ir_carrior_len);
               g_ir_arrays.ir_array_num=1;
               send_cnt=5;
     }*/
    g_ir_arrays.ir_arrays[0].ir_carrior_len = sizeof(test_wav) / sizeof(uint16_t);
    for (int j = 0; j < g_ir_arrays.ir_arrays[0].ir_carrior_len; j++) {
        g_ir_arrays.ir_arrays[0].ir_carriors[j] = test_wav[j];
        printf("irA test %d=%d,  ", j, g_ir_arrays.ir_arrays[0].ir_carriors[j]);
    }

    g_ir_arrays.ir_array_num = 1;
    send_cnt = 5;
    ir_status = IR_AC_SEND;
    ir_emitter_start();

    send_test_end_timer_out = sys_hi_timer_add(NULL, send_test_end, 100);
}

void ac_off_timeout(void)
{
    AC_Timer_off_cnt = 0;
    housekeeper_irc_set_ac_state(0);
    ir_emitter(ACTION_CLOSE);
}

void ac_on_timeout(void)
{
    AC_Timer_on_cnt = 0;
    housekeeper_irc_set_ac_state(1);
    ir_emitter(ACTION_OPEN);
}

/*******************************************************************************
 * yk :
*******************************************************************************/
#if BYLE_APP_ENABLE

void rsp_ac_status(void)
{
    u8 cmd_rsp_buffer[80];
    u8 offset = 0, i;

    // offset=sizeof(airInfo);
    // memcpy(cmd_rsp_buffer,&airInfo,sizeof(airInfo));

    cmd_rsp_buffer[offset++] = airInfo.area;
    cmd_rsp_buffer[offset++] = (airInfo.device >> 8) & 0xff;
    cmd_rsp_buffer[offset++] = airInfo.device & 0xff;
    cmd_rsp_buffer[offset++] = airInfo.keynum;
    cmd_rsp_buffer[offset++] = airInfo.mode;
    cmd_rsp_buffer[offset++] = airInfo.fan;
    cmd_rsp_buffer[offset++] = airInfo.swing;
    cmd_rsp_buffer[offset++] = airInfo.udsf;
    cmd_rsp_buffer[offset++] = airInfo.lrsf;
    cmd_rsp_buffer[offset++] = airInfo.temp;
    cmd_rsp_buffer[offset++] = airInfo.auto_temp;
    cmd_rsp_buffer[offset++] = airInfo.timer;
    cmd_rsp_buffer[offset++] = (airInfo.flag >> 8) & 0xff;
    cmd_rsp_buffer[offset++] = airInfo.flag & 0xff;
    cmd_rsp_buffer[offset++] = (airInfo.device_brk >> 8) & 0xff;
    cmd_rsp_buffer[offset++] = airInfo.device_brk & 0xff;
    cmd_rsp_buffer[offset++] = airInfo.pp_num;
    cmd_rsp_buffer[offset++] = airInfo.brand;

    user_ble_send_packege(SLAVE_AC_GET_STATUS, cmd_rsp_buffer, offset, SEND_NOW);
}

u16 user_ac_data_handle(u16 command, u8 *CmdData, u8 len)
{ // u8 segdata[30] ;
    u8 offset = 0, i;
    u8 cmd_rsp_buffer[30];
    u8 ret = BLE_PARSE_SUCCESS;

    printf("AC command=%x\n", command);
    switch (command) {

    case SLAVE_AC_ON_OFF:
        if (CmdData[0] == 0) {
            // 开关关
            housekeeper_irc_set_ac_state(0);
            ir_emitter(ACTION_CLOSE);
        } else {
            // 开关开
            housekeeper_irc_set_ac_state(1);
            ir_emitter(ACTION_OPEN);
        }
        printf("AC ONOFF=%d\n", CmdData[0]);
        break;
    case SLAVE_AC_TEMP:
        printf("SLAVE_AC_TEMP=%d\n", CmdData[0]);
        housekeeper_irc_set_ac_tmp(CmdData[0]);
        ir_emitter(ACTION_TEMP_16 + CmdData[0] - 16);
        break;
    case SLAVE_AC_MODE:
        printf("SLAVE_AC_MODE=%d\n", CmdData[0]);
        airInfo.flag |= AC_FLAG_POWER_ON;
        airInfo.mode = CmdData[0];
        airInfo.keynum = ACKEY_MODE;
        if ((airInfo.mode == AC_MODE_AUTO) || (airInfo.mode == AC_MODE_DRY)) {
            airInfo.fan = AC_WIND_AUTO;
        }
        switch (airInfo.mode) {
        case AC_MODE_AUTO: //	 10  //自动模式
            ir_emitter(ACTION_MODE_AUTO);
            break;
        case AC_MODE_COOL: //	 11  //制冷模式
            ir_emitter(ACTION_MODE_COOL);
            break;
        case AC_MODE_DRY: // 12	//除湿模式//抽湿模式
            ir_emitter(ACTION_MODE_CHUSHI);
            break;
        case AC_MODE_FAN: //	13	//通风模式
            ir_emitter(ACTION_MODE_TONGF);
            break;
        case AC_MODE_HEAT: // 14	 //制热模式
            ir_emitter(ACTION_MODE_HOT);
            break;
        }
        break;
    case SLAVE_AC_WIND_SPEED:
        printf("wind_speed=%d\n", CmdData[0]);
        airInfo.flag |= AC_FLAG_POWER_ON;
        airInfo.fan = CmdData[0];
        airInfo.keynum = ACKEY_FAN;
        if ((airInfo.mode == AC_MODE_AUTO) || (airInfo.mode == AC_MODE_DRY)) {
            airInfo.fan = AC_WIND_AUTO;
        }
        switch (airInfo.fan) {
        case AC_WIND_AUTO: //	 30:// //自动风量
            ir_emitter(ACTION_WIND_AUTO);
            break;
        case AC_WIND_LOW: // 31	 //最小风量
            ir_emitter(ACTION_WIND_MIN);
            break;
        case AC_WIND_MID: // 32	 //中等风量
            ir_emitter(ACTION_WIND_MID);
            break;
        case AC_WIND_HIGH: // 33	//最大风量
            ir_emitter(ACTION_WIND_MAX);
            break;
        }
        break;
    case SLAVE_AC_WIND_UD_MODE:
        printf("SLAVE_AC_WIND_UD_MODE=%d\n", CmdData[0]);
        airInfo.udsf = CmdData[0];
        airInfo.keynum = ACKEY_WIND_UD;
        if (airInfo.udsf == AC_UDSF_OFF)
            ir_emitter(ACTION_WIND_UD_STOP);
        else
            ir_emitter(ACTION_WIND_UD);
        break;
    case SLAVE_AC_WIND_LR_MODE:
        printf("SLAVE_AC_WIND_LR_MODE=%d\n", CmdData[0]);
        airInfo.lrsf = CmdData[0];
        airInfo.keynum = ACKEY_WIND_LR;
        if (airInfo.lrsf == AC_LRSF_OFF)
            ir_emitter(ACTION_WIND_STOP);
        else
            ir_emitter(ACTION_WIND_SX);
        break;
    case SLAVE_AC_POWER_OFF_TIMER:
        printf("SLAVE_AC_POWER_Off_TIMER=%d\n", CmdData[0]);
        AC_Timer_off_Set(CmdData[0]);
        break;
    case SLAVE_AC_POWER_ON_TIMER:
        printf("SLAVE_AC_POWER_ON_TIMER=%d\n", CmdData[0]);
        AC_Timer_on_Set(CmdData[0]);
        break;
    case SLAVE_AC_GET_STATUS:
        rsp_ac_status();
        break;
    case SLAVE_AC_BRAND_SET:
        printf("SLAVE_AC_BRAND_SET=%d\n", CmdData[0]);
        set_brand_timer = sys_hi_timeout_add(NULL, NULL, 1000); //
        air_brand_change(CmdData[0]);
		#ifdef AC_TONE_BRAND_OK
        kws_play_tone(AC_TONE_BRAND_OK);
		#endif
        break;
    case SLAVE_AC_DEFAULT:
        factory_reset();
		#ifdef AC_TONE_RESET_DEFAULT
        kws_play_tone(AC_TONE_RESET_DEFAULT);
		#endif
        break;

#if IR_LEARN_ENABLE
    case SLAVE_AC_MATCH:
        printf("SLAVE_AC_MATCH\n");
        housekeeper_irc_ac_match_start();
		#ifdef AC_TONE_SET_PAIR
        kws_play_tone(AC_TONE_SET_PAIR);
		#endif
        break;
    case SLAVE_FAN_MATCH:
        printf("SLAVE_FAN_MATCH\n");
        fan_ir_match_start();
		#ifdef AC_TONE_SET_FAN_PAIR
        kws_play_tone(AC_TONE_SET_FAN_PAIR);
		#endif
        break;
#endif
    }
}

#endif

#endif
