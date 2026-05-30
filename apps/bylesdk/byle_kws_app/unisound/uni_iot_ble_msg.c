#include "system/includes.h"
#include "user_iot.h"
#include "le_smartbox_module.h"
#include "uni_iot_ble_msg.h"
#include "uni_iot_ble_trans_data.h"
#include "bt_preproc.h"

struct iot_msg {
  struct list_head link;
  uint16_t size;
  uint8_t *data;
};

#define MAX_IOT_MSG_NUM 3
static struct iot_msg_q {
  struct   list_head list;
  int      msg_num;
  OS_MUTEX mutex;
} _iot_msgs;

static struct iot_msg* _iot_msg_create(uint8_t *data, uint16_t size) {
  if (data == NULL || size >= 1024) {
    printf("wrong data or size of iot msg\n");
    return NULL;
  }
  struct iot_msg* msg = (struct iot_msg*)malloc(sizeof(struct iot_msg));
  if (msg == NULL) {
    printf("malloc for iot msg failed\n");
    return NULL;
  }
  msg->data = (uint8_t *)malloc(size + 1);
  if (msg->data == NULL) {
    printf("malloc for iot msg data failed\n");
    free(msg);
    return NULL;
  }
  memcpy(msg->data, data, size);
  msg->data[size] = '\0';
  msg->size = size + 1;
  return msg;
}

static void _iot_msg_destroy(struct iot_msg *msg) {
  if (msg != NULL) {
    if (msg->data != NULL) {
      free(msg->data);
    }
    free(msg);
  } 
}

static int _iot_msg_push(struct iot_msg *msg) {
  if (_iot_msgs.msg_num >= MAX_IOT_MSG_NUM) {
    printf("buffered iot msg num reached max value: %d\n", MAX_IOT_MSG_NUM);
    return -1;
  }
  os_mutex_pend(&_iot_msgs.mutex, 0);
  list_add(&msg->link, &_iot_msgs.list);
  _iot_msgs.msg_num++;
  os_mutex_post(&_iot_msgs.mutex);
  return 0;
}

static struct iot_msg* _iot_msg_get() {
  struct iot_msg *msg = NULL;
  if (list_empty(&_iot_msgs.list)) {
    return NULL;
  }
  os_mutex_pend(&_iot_msgs.mutex, 0);
  msg = list_first_entry(&_iot_msgs.list, struct iot_msg, link);
  list_del(&msg->link);
  _iot_msgs.msg_num--;
  os_mutex_post(&_iot_msgs.mutex);
  return msg;
}

static void _on_iot_ble_msg_top_half(uint8_t *data, uint16_t size) {
  struct iot_msg* msg = _iot_msg_create(data, size);
  if (msg != NULL) {
    _iot_msg_push(msg);
  }
}

static void _on_iot_ble_msg_bottom_half(uint8_t *data, uint16_t size) {
  IotMsg *msg;
  if (!size) {
    return;
  }
  msg = uni_bt_preproc_unpack((char *)data);
  if (msg) {
    int ret = -1;
    printf("get a iot cmd:%s size:%d\n", uni_bt_msg_name(msg->msg_type), size);
    if (msg->msg_type == MSG_TYPE_PROPERTIES_CONTROL) {
      char cmd[64];
      uint8_t need_reply = 1;
      uint8_t need_post = 1;
      snprintf(cmd, sizeof(cmd), "%s#val#%s", 
               ((IotMsgPropertiesControl *)msg)->property_id,
               ((IotMsgPropertiesControl *)msg)->property_value);
      //action
      if (0 != user_gpio_handle_action_event(cmd, &need_reply, &need_post)) {
        printf("do action for iot msg failed\n");
      }
      //iot
      ret = user_iot_reply_device_property_control((IotMsgPropertiesControl *)msg);
    } else if (msg->msg_type == MSG_TYPE_PROPERTIES_QUERY) {
      //iot
      ret = user_iot_reply_device_property_query((IotMsgPropertiesQuery *)msg);
    } else if (msg->msg_type == MSG_TYPE_PROPERTIES_QUERY_ALL) {
      //iot
      ret = user_iot_reply_device_property_query_all((IotMsgPropertiesQueryAll *)msg);
    } else if (msg->msg_type == MSG_TYPE_DEVICE_DISCOVERY) {
      //iot
      ret = user_iot_reply_device_discovery((IotMsgDeviceDiscovery *)msg);
    } else {
      printf("unknown iot cmd type\n");
    }
    if (ret != 0) {
      printf("process iot msg failed\n");
    }
    free(msg);
  } else {
    printf("parse iot cmd failed\n");
  }
}

static void _iot_ble_msg_task(void *p) {
  struct iot_msg *msg;
  while (1) {
    while ((msg = _iot_msg_get()) == NULL) {
      os_time_dly(1);
    }
    _on_iot_ble_msg_bottom_half(msg->data, msg->size);
    _iot_msg_destroy(msg);
  }
}

static void _fixed_ble_name(void)
{
#if 1
    unsigned char adv_name[32];
    adv_name[0] = 0;
    syscfg_read(CFG_BT_NAME, adv_name, 32);
    if (NULL == strstr(adv_name, "uniIot"))
    {
        sprintf(adv_name, "%s", "uniIot");
        syscfg_write(CFG_BT_NAME, adv_name, 32);
    }
#endif
    
}

void uni_iot_ble_msg_init(void) {
  INIT_LIST_HEAD(&_iot_msgs.list);
  _iot_msgs.msg_num = 0;
  os_mutex_create(&_iot_msgs.mutex);
  task_create(_iot_ble_msg_task, NULL, "iot_msg");
  iot_ble_trans_data_register_msg_cb(_on_iot_ble_msg_top_half);
  _fixed_ble_name();
}

