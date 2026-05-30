#ifndef BT_PREPROC_H_
#define BT_PREPROC_H_

#include "device_model.h"

#define TYPE_PROPERTIES_REPORT_STR    "device-properties-report"
#define TYPE_PROPERTIES_QUERY_STR     "device-properties-query"
#define TYPE_PROPERTIES_QUERY_ALL_STR "device-properties-query-all"
#define TYPE_PROPERTIES_CONTROL_STR   "device-properties-control"
#define TYPE_DEVICE_DISCOVERY_STR     "device-discovery"

typedef enum {
  MSG_TYPE_PROPERTIES_REPORT,
  MSG_TYPE_PROPERTIES_QUERY,
  MSG_TYPE_PROPERTIES_QUERY_ACK,
  MSG_TYPE_PROPERTIES_QUERY_ALL,
  MSG_TYPE_PROPERTIES_QUERY_ALL_ACK,
  MSG_TYPE_PROPERTIES_CONTROL,
  MSG_TYPE_PROPERTIES_CONTROL_ACK,
  MSG_TYPE_DEVICE_DISCOVERY,
  MSG_TYPE_DEVICE_DISCOVERY_ACK
} IotMsgType;

typedef struct {
  IotMsgType msg_type;
  char trace_id[32];
} IotMsg;

typedef struct {
  IotMsgType msg_type;
  char trace_id[32];
  char property_id[32];
  PropertyDataType property_type;
  char property_value[16];
} IotMsgPropertiesReport;

typedef struct {
  IotMsgType msg_type;
  char trace_id[32];
  char property_id[32];
} IotMsgPropertiesQuery;

typedef struct {
  IotMsgType msg_type;
  char trace_id[32];
  char property_id[32];
  PropertyDataType property_type;
  char property_value[16];
} IotMsgPropertiesQueryAck;

typedef struct {
  IotMsgType msg_type;
  char trace_id[32];
} IotMsgPropertiesQueryAll;

typedef struct {
  IotMsgType msg_type;
  char trace_id[32];
  struct {
    char id[32];
    PropertyDataType type;
    char value[16];
  } properties[PROPERTY_NUM];
} IotMsgPropertiesQueryAllAck;

typedef struct {
  IotMsgType msg_type;
  char trace_id[32];
  char property_id[32];
  PropertyDataType property_type;
  char property_value[16];
} IotMsgPropertiesControl;

typedef struct {
  IotMsgType msg_type;
  char trace_id[32];
  int ret_code;
  char msg[64];
} IotMsgPropertiesControlAck;

typedef struct {
  IotMsgType msg_type;
  char trace_id[32];
} IotMsgDeviceDiscovery;

typedef struct {
  IotMsgType msg_type;
  char trace_id[32];
  char device_type[32];
  char device_id[64];
} IotMsgDeviceDiscoveryAck;

/*
 * pack to send
 * input:iot msg to be sent
 * return:bt_data(json), NULL if pack failed
 */
char* uni_bt_preproc_pack(IotMsg *msg);

/*
 * unpack from receive
 * input:bt_data(json)
 * return:iot msg received, NULL if unpack failed
 */
IotMsg* uni_bt_preproc_unpack(const char *bt_data);
const char* uni_bt_msg_name(IotMsgType type);
void uni_bt_get_trace_id(char *trace_id);

#endif
