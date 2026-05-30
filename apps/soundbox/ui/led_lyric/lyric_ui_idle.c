#include "includes.h"
#include "ui/ui_api.h"
#include "led_lyric.h"

#if (TCFG_UI_ENABLE && (CONFIG_UI_STYLE == STYLE_BL_LED_LYRICS))

static void lrc_show_idle(void)
{
    u8 buf[50] = {"再见！"};
    lyrics_update_font(buf, strlen(buf), NULL);
}

static void lyric_ui_idle_main(void) //主界面显示
{
    lrc_show_idle();
}

const struct lyric_ui_dis lyric_idle_main = {
    .lyric_ui      = LED_LYRICS_IDLE_MENU_MAIN,
    .lyric_open    = NULL,
    .lyric_ui_main = lyric_ui_idle_main,
    .lyric_ui_user = NULL,
    .lyric_close   = NULL,
};

#endif
