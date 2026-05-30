#ifndef __SMARTBOX_H__
#define __SMARTBOX_H__

#include "typedef.h"
#include "app_config.h"

#if SMART_BOX_EN
#include "smartbox/config.h"
#include "smartbox/function.h"
#include "browser.h"
#include "smartbox/cmd_user.h"
#include "smartbox/smartbox_task.h"
#endif

void smartbox_init(void);

#endif//__SMARTBOX_H__
