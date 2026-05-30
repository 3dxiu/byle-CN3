#include "jlstream.h"
#include "byle_ai_player.h"
#include "sdk_config.h"
#include "app_config.h"

#if BYLE_AI_VOICE_EN
struct byle_ai_player {
    u8 bt_addr[6];
    struct jlstream *stream;
};

static struct byle_ai_player *g_byle_ai_player = NULL;


static void byle_ai_player_callback(void *private_data, int event)
{
    struct byle_ai_player *player = g_byle_ai_player;
    struct jlstream *stream = (struct jlstream *)private_data;

    switch (event) {
    case STREAM_EVENT_START:
        break;
    }
}

int byle_ai_player_open(void)
{
    int err;
    struct byle_ai_player *player;

    u16 uuid = jlstream_event_notify(STREAM_EVENT_GET_PIPELINE_UUID, (int)"byle_ai_voice");
    if (uuid == 0) {
        return -EFAULT;
    }

    player = malloc(sizeof(*player));
    if (!player) {
        return -ENOMEM;
    }

    player->stream = jlstream_pipeline_parse(uuid, NODE_UUID_BYLE_AI_RX);
    if (!player->stream) {
        err = -ENOMEM;
        goto __exit0;
    }


    jlstream_set_callback(player->stream, player->stream, byle_ai_player_callback);
    jlstream_set_scene(player->stream, STREAM_SCENE_BYLE_AI_VOICE);
    //jlstream_node_ioctl(player->stream, NODE_UUID_SOURCE, NODE_IOC_SET_BTADDR, (int)bt_addr);
    err = jlstream_start(player->stream);
    if (err) {
        goto __exit1;
    }
	printf("byle_ai_player_open  \n");

 //   memcpy(player->bt_addr, bt_addr, 6);
    g_byle_ai_player = player;


    return 0;

__exit1:
    jlstream_release(player->stream);
__exit0:
    free(player);
    return err;
}

bool byle_ai_player_runing()
{
    return g_byle_ai_player != NULL;
}

int byle_ai_player_get_btaddr(u8 *btaddr)
{
    if (g_byle_ai_player) {
        memcpy(btaddr, g_byle_ai_player->bt_addr, 6);
        return 1;
    }
    return 0;
}
int byle_ai_player_suspend(u8 *bt_addr)
{
    if (g_byle_ai_player && (memcmp(g_byle_ai_player->bt_addr, bt_addr, 6) == 0)) {
        jlstream_ioctl(g_byle_ai_player->stream, NODE_IOC_SUSPEND, 0);
    }
    return 0;
}
int byle_ai_player_start(u8 *bt_addr)
{
    if (g_byle_ai_player && (memcmp(g_byle_ai_player->bt_addr, bt_addr, 6) == 0)) {
        jlstream_ioctl(g_byle_ai_player->stream, NODE_IOC_START, 0);
    }
    return 0;
}

/*
	ESCO状态检测，
	param:btaddr 目标蓝牙地址, 传NULL则只检查耳机状态
 */
int byle_ai_player_is_playing(u8 *btaddr)
{
    int cur_addr = 1;
    if (btaddr && g_byle_ai_player) {	//当前蓝牙地址检测
        cur_addr = (!memcmp(btaddr, g_byle_ai_player->bt_addr, 6));
    }
    if (g_byle_ai_player && cur_addr) {
        return true;
    }
    return false;
}

void byle_ai_player_close()
{
    struct byle_ai_player *player = g_byle_ai_player;

    if (!player) {
        return;
    }
    jlstream_stop(player->stream, 0);
    jlstream_release(player->stream);

    free(player);
    g_byle_ai_player = NULL;

    jlstream_event_notify(STREAM_EVENT_CLOSE_PLAYER, (int)"byle_ai_voice");
}

#endif
