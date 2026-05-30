#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

/*
 *  板级配置选择
 */

#define BYLE_STUDIO_UI_EN 0 //  使用百里UI工具配置，打开这个宏


#if  BYLE_STUDIO_UI_EN
#include "board_bylestudio_cfg.h"
#else
#define CONFIG_BOARD_YL22U8_DEMO
#include "board_demo_cfg.h"
#endif

#endif




