/**
 * Copyright 2020, unisound.com. All rights reserved.
 */

#include "user_iot.h"
#include "uni_iot.h"
#include "uni_iot_ble_trans_data.h"

#define LOG_TAG_CONST       USER_IOT
#define LOG_TAG             "[USER_IOT]"
#define LOG_ERROR_ENABLE
#define LOG_DEBUG_ENABLE
#define LOG_INFO_ENABLE
/* #define LOG_DUMP_ENABLE */
#define LOG_CLI_ENABLE
#include "debug.h"

uni_mutex_t user_iot_voice_lock;

int user_iot_init(void) {
  uni_pthread_mutex_init(&user_iot_voice_lock);
  return 0;
}

int user_iot_voice_set(IotMsgPropertiesControl *msg) {
  int ret = -1;
  IotMsgPropertiesReport report;
  char *post_pack = NULL;
  report.msg_type = MSG_TYPE_PROPERTIES_REPORT;
  uni_bt_get_trace_id(report.trace_id);
  strcpy(report.property_id, msg->property_id);
  report.property_type = msg->property_type;
  strcpy(report.property_value, msg->property_value);
  SetPropertyValue(msg->property_id, msg->property_value);
  uni_pthread_mutex_lock(&user_iot_voice_lock);
  post_pack = uni_bt_preproc_pack((IotMsg *)&report);
  if (post_pack != NULL) {
    iot_ble_trans_data_send(post_pack, strlen(post_pack));
    free(post_pack);
    ret = 0;
  }
  uni_pthread_mutex_unlock(&user_iot_voice_lock);
  return ret;
}

int user_iot_reply_device_property_control(IotMsgPropertiesControl *msg)
{
  int ret = -1;
  IotMsgPropertiesControlAck ack;
  char *post_pack = NULL;
  ack.msg_type = MSG_TYPE_PROPERTIES_CONTROL_ACK;
  strcpy(ack.trace_id, msg->trace_id);
  ack.ret_code = 0;
  strcpy(ack.msg, "OK");
  uni_pthread_mutex_lock(&user_iot_voice_lock);
  post_pack = uni_bt_preproc_pack((IotMsg *)&ack);
  if (post_pack != NULL) {
    iot_ble_trans_data_send(post_pack, strlen(post_pack));
    free(post_pack);
    ret = 0;
  }
  uni_pthread_mutex_unlock(&user_iot_voice_lock);
  if (ret == 0) {
    return user_iot_voice_set(msg);
  }
  return ret;
}

int user_iot_reply_device_property_query(IotMsgPropertiesQuery *msg)
{
  int ret = -1;
  IotMsgPropertiesQueryAck ack;
  char *post_pack = NULL;
  char *value;
  ack.msg_type = MSG_TYPE_PROPERTIES_QUERY_ACK;
  strcpy(ack.trace_id, msg->trace_id);
  strcpy(ack.property_id, msg->property_id);
  ack.property_type = GetPropertyDataType(msg->property_id);
  value = GetPropertyValue(msg->property_id);
  if (value == NULL) {
    return ret;
  }
  strcpy(ack.property_value, value);
  uni_pthread_mutex_lock(&user_iot_voice_lock);
  post_pack = uni_bt_preproc_pack((IotMsg *)&ack);
  if (post_pack != NULL) {
    iot_ble_trans_data_send(post_pack, strlen(post_pack));
    free(post_pack);
    ret = 0;
  }
  uni_pthread_mutex_unlock(&user_iot_voice_lock);
  return ret;
}

int user_iot_reply_device_property_query_all(IotMsgPropertiesQueryAll *msg)
{
  int ret = -1;
  IotMsgPropertiesQueryAllAck ack;
  char *post_pack = NULL;
  char *id;
  char *value;
  int i;
  ack.msg_type = MSG_TYPE_PROPERTIES_QUERY_ALL_ACK;
  strcpy(ack.trace_id, msg->trace_id);
  for (i = 0; i < PROPERTY_NUM; i++) {
    id = GetPropertyId(i);
    if (id != NULL) {
      strcpy(ack.properties[i].id, id);
      ack.properties[i].type = GetPropertyDataType(id);
      strcpy(ack.properties[i].value, GetPropertyValue(id));
    }
  }
  uni_pthread_mutex_lock(&user_iot_voice_lock);
  post_pack = uni_bt_preproc_pack((IotMsg *)&ack);
  if (post_pack != NULL) {
    iot_ble_trans_data_send(post_pack, strlen(post_pack));
    free(post_pack);
    ret = 0;
  }
  uni_pthread_mutex_unlock(&user_iot_voice_lock);
  return ret;
}

int user_iot_reply_device_discovery(IotMsgDeviceDiscovery *msg)
{
  int ret = -1;
  IotMsgDeviceDiscoveryAck ack;
  char *post_pack = NULL;
  ack.msg_type = MSG_TYPE_DEVICE_DISCOVERY_ACK;
  strcpy(ack.trace_id, msg->trace_id);
  snprintf(ack.device_type, sizeof(ack.device_type), "%s", GetDeviceType());
  snprintf(ack.device_id, sizeof(ack.device_id), "%s", GetDeviceId());
  uni_pthread_mutex_lock(&user_iot_voice_lock);
  post_pack = uni_bt_preproc_pack((IotMsg *)&ack);
  if (post_pack != NULL) {
    iot_ble_trans_data_send(post_pack, strlen(post_pack));
    free(post_pack);
    ret = 0;
  }
  uni_pthread_mutex_unlock(&user_iot_voice_lock);
  return ret;
}

