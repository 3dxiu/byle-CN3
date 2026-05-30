#include "bt_preproc.h"
#include "device_model.h"
#include <string.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "cJSON.h"

static const char* _get_udid() {
  return "abcdef";
}

static int _pack_header(cJSON *jroot, IotMsg *msg) {
  char *method = NULL;
  switch (msg->msg_type) {
    case MSG_TYPE_PROPERTIES_REPORT:
      method = TYPE_PROPERTIES_REPORT_STR;
      break;
    case MSG_TYPE_PROPERTIES_QUERY_ACK:
      method = TYPE_PROPERTIES_QUERY_STR;
      break;
    case MSG_TYPE_PROPERTIES_QUERY_ALL_ACK:
      method = TYPE_PROPERTIES_QUERY_ALL_STR;
      break;
    case MSG_TYPE_PROPERTIES_CONTROL_ACK:
      method = TYPE_PROPERTIES_CONTROL_STR;
      break;
    case MSG_TYPE_DEVICE_DISCOVERY_ACK:
      method = TYPE_DEVICE_DISCOVERY_STR;
      break;
    default:
      return -1;
  }
  cJSON *jheader = cJSON_CreateObject();
  cJSON_AddStringToObject(jheader, "traceId", msg->trace_id);
  cJSON_AddNumberToObject(jheader, "payloadVersion", 1);
  cJSON_AddStringToObject(jheader, "udid", _get_udid());
  cJSON_AddNumberToObject(jheader, "timestamp", 0);
  cJSON_AddStringToObject(jheader, "method", method);
  cJSON_AddItemToObject(jroot, "header", jheader);
  return 0;
}

static int is_digit(char ch)
{   
  if(ch>='0'&&ch<='9')
    return 1;
  else
    return 0;
} 
static int is_space(char ch)
{   
  if(ch==' ')
    return 1;
  else
    return 0;
}
static double _atof(char *s)
{
  double power,value;
  int i,sign;
  for(i=0;is_space(s[i]);i++);//除去字符串前的空格
  sign=(s[i]=='-')?-1:1;
  if(s[i]=='-'||s[i]=='+')//要是有符号位就前进一位
    i++;
  for(value=0.0;is_digit(s[i]);i++)//计算小数点钱的数字
    value=value*10.0+(s[i]-'0');
  if(s[i]=='.')
    i++;
  for(power=1.0;is_digit(s[i]);i++)//计算小数点后的数字
  { 
    value=value*10.0+(s[i]-'0');
    power*=10.0;
  } 
  return sign*value/power;
}   

static char* _pack_properties_report(IotMsgPropertiesReport *msg) {
  char *result;
  cJSON *jroot = cJSON_CreateObject();
  cJSON *jbody, *jproperties, *jproperty;
  _pack_header(jroot, (IotMsg *)msg);
  jbody = cJSON_CreateObject();
  jproperties = cJSON_CreateArray();
  jproperty = cJSON_CreateObject();
  cJSON_AddStringToObject(jproperty, "id", msg->property_id);
  if (msg->property_type == DATA_TYPE_INT) {
    cJSON_AddNumberToObject(jproperty, "value", atoi(msg->property_value));
  } else if (msg->property_type == DATA_TYPE_DOUBLE) {
    cJSON_AddNumberToObject(jproperty, "value", _atof(msg->property_value));
  } else {
    cJSON_AddStringToObject(jproperty, "value", msg->property_value);
  }
  cJSON_AddItemToArray(jproperties, jproperty); 
  cJSON_AddItemToObject(jbody, "properties", jproperties);
  cJSON_AddItemToObject(jroot, "body", jbody);
  result = cJSON_PrintUnformatted(jroot);
  cJSON_Delete(jroot);
  return result;
}

static char* _pack_properties_query_ack(IotMsgPropertiesQueryAck *msg) {
  char *result;
  cJSON *jroot = cJSON_CreateObject();
  cJSON *jbody, *jproperties, *jproperty;
  _pack_header(jroot, (IotMsg *)msg);
  jbody = cJSON_CreateObject();
  jproperties = cJSON_CreateArray();
  jproperty = cJSON_CreateObject();
  cJSON_AddStringToObject(jproperty, "id", msg->property_id);
  if (msg->property_type == DATA_TYPE_INT) {
    cJSON_AddNumberToObject(jproperty, "value", atoi(msg->property_value));
  } else if (msg->property_type == DATA_TYPE_DOUBLE) {
    cJSON_AddNumberToObject(jproperty, "value", _atof(msg->property_value));
  } else {
    cJSON_AddStringToObject(jproperty, "value", msg->property_value);
  }
  cJSON_AddItemToArray(jproperties, jproperty); 
  cJSON_AddItemToObject(jbody, "properties", jproperties);
  cJSON_AddItemToObject(jroot, "body", jbody);
  result = cJSON_PrintUnformatted(jroot);
  cJSON_Delete(jroot);
  return result;
}

static char* _pack_properties_query_all_ack(IotMsgPropertiesQueryAllAck *msg) {
  char *result;
  int i;
  cJSON *jroot = cJSON_CreateObject();
  cJSON *jbody, *jproperties, *jproperty;
  _pack_header(jroot, (IotMsg *)msg);
  jbody = cJSON_CreateObject();
  jproperties = cJSON_CreateArray();
  for (i = 0; i < PROPERTY_NUM; i++) {
    jproperty = cJSON_CreateObject();
    cJSON_AddStringToObject(jproperty, "id", msg->properties[i].id);
    if (msg->properties[i].type == DATA_TYPE_INT) {
      cJSON_AddNumberToObject(jproperty, "value", atoi(msg->properties[i].value));
    } else if (msg->properties[i].type == DATA_TYPE_DOUBLE) {
      cJSON_AddNumberToObject(jproperty, "value", _atof(msg->properties[i].value));
    } else {
      cJSON_AddStringToObject(jproperty, "value", msg->properties[i].value);
    }
    cJSON_AddItemToArray(jproperties, jproperty); 
  }
  cJSON_AddItemToObject(jbody, "properties", jproperties);
  cJSON_AddItemToObject(jroot, "body", jbody);
  result = cJSON_PrintUnformatted(jroot);
  cJSON_Delete(jroot);
  return result;
}

static char* _pack_properties_control_ack(IotMsgPropertiesControlAck *msg) {
  char *result;
  cJSON *jroot = cJSON_CreateObject();
  cJSON *jbody, *jret_code, *jret_msg;
  _pack_header(jroot, (IotMsg *)msg);
  jbody = cJSON_CreateObject();
  cJSON_AddNumberToObject(jbody, "retcode", msg->ret_code);
  cJSON_AddStringToObject(jbody, "msg", msg->msg);
  cJSON_AddItemToObject(jroot, "body", jbody);
  result = cJSON_PrintUnformatted(jroot);
  cJSON_Delete(jroot);
  return result;
}

static char* _pack_device_discovery_ack(IotMsgDeviceDiscoveryAck *msg) {
  char *result;
  cJSON *jroot = cJSON_CreateObject();
  cJSON *jbody, *jret_code, *jret_msg;
  _pack_header(jroot, (IotMsg *)msg);
  jbody = cJSON_CreateObject();
  cJSON_AddStringToObject(jbody, "deviceType", msg->device_type);
  cJSON_AddStringToObject(jbody, "deviceIdentification", msg->device_id);
  cJSON_AddItemToObject(jroot, "body", jbody);
  result = cJSON_PrintUnformatted(jroot);
  cJSON_Delete(jroot);
  return result;
}

char* uni_bt_preproc_pack(IotMsg *msg) {
  char *result = NULL;
  switch (msg->msg_type) {
    case MSG_TYPE_PROPERTIES_REPORT:
      result = _pack_properties_report((IotMsgPropertiesReport *)msg);
      break;
    case MSG_TYPE_PROPERTIES_QUERY_ACK:
      result = _pack_properties_query_ack((IotMsgPropertiesQueryAck *)msg);
      break;
    case MSG_TYPE_PROPERTIES_QUERY_ALL_ACK:
      result = _pack_properties_query_all_ack((IotMsgPropertiesQueryAllAck *)msg);
      break;
    case MSG_TYPE_PROPERTIES_CONTROL_ACK:
      result = _pack_properties_control_ack((IotMsgPropertiesControlAck *)msg);
      break;
    case MSG_TYPE_DEVICE_DISCOVERY_ACK:
      result = _pack_device_discovery_ack((IotMsgDeviceDiscoveryAck *)msg);
      break;
    default:
      break;
  }
  return result;
}

IotMsg* unpack_header(cJSON *jroot) {
  cJSON *jheader, *jmethod, *jtrace_id;
  jheader = cJSON_GetObjectItem(jroot, "header");
  if (jheader == NULL) {
    printf("parse header failed\n");
    return NULL;
  }
  jmethod = cJSON_GetObjectItem(jheader, "method");
  if (jmethod == NULL) {
    printf("parse method failed\n");
    return NULL;
  }
  jtrace_id = cJSON_GetObjectItem(jheader, "traceId");
  if (jtrace_id == NULL) {
    printf("parse trace id failed\n");
    return NULL;
  }
  if (strcmp(jmethod->valuestring, TYPE_PROPERTIES_CONTROL_STR) == 0) {
    IotMsgPropertiesControl *msg;
    msg = (IotMsgPropertiesControl *)malloc(sizeof(IotMsgPropertiesControl));
    msg->msg_type = MSG_TYPE_PROPERTIES_CONTROL;
    snprintf(msg->trace_id, sizeof(msg->trace_id), "%s", jtrace_id->valuestring);
    return (IotMsg*)msg;
  } else if (strcmp(jmethod->valuestring, TYPE_PROPERTIES_QUERY_STR) == 0) {
    IotMsgPropertiesQuery *msg;
    msg = (IotMsgPropertiesQuery *)malloc(sizeof(IotMsgPropertiesQuery));
    msg->msg_type = MSG_TYPE_PROPERTIES_QUERY;
    snprintf(msg->trace_id, sizeof(msg->trace_id), "%s", jtrace_id->valuestring);
    return (IotMsg*)msg;
  } else if (strcmp(jmethod->valuestring, TYPE_PROPERTIES_QUERY_ALL_STR) == 0) {
    IotMsgPropertiesQueryAll *msg;
    msg = (IotMsgPropertiesQueryAll *)malloc(sizeof(IotMsgPropertiesQueryAll));
    msg->msg_type = MSG_TYPE_PROPERTIES_QUERY_ALL;
    snprintf(msg->trace_id, sizeof(msg->trace_id), "%s", jtrace_id->valuestring);
    return (IotMsg*)msg;
  } else if (strcmp(jmethod->valuestring, TYPE_DEVICE_DISCOVERY_STR) == 0) {
    IotMsgDeviceDiscovery *msg;
    msg = (IotMsgDeviceDiscovery *)malloc(sizeof(IotMsgDeviceDiscovery));
    msg->msg_type = MSG_TYPE_DEVICE_DISCOVERY;
    snprintf(msg->trace_id, sizeof(msg->trace_id), "%s", jtrace_id->valuestring);
    return (IotMsg*)msg;
  }
  return NULL;
}

static int _unpack_properties_query_body(IotMsgPropertiesQuery *msg, cJSON *jroot) {
  cJSON *jbody, *jproperties, *jproperty, *jid;
  jbody = cJSON_GetObjectItem(jroot, "body");
  if (jbody == NULL) {
    printf("parse body failed\n");
    return -1;
  }
  jproperties = cJSON_GetObjectItem(jbody, "properties");
  if (jproperties == NULL || cJSON_GetArraySize(jproperties) < 1) {
    printf("parse properties failed, %p\n", jproperties);
    return -1;
  }
  jproperty = cJSON_GetArrayItem(jproperties, 0);
  jid = cJSON_GetObjectItem(jproperty, "id");
  if (jid == NULL) {
    printf("parse id failed\n");
    return -1;
  }
  snprintf(msg->property_id, sizeof(msg->property_id), "%s", jid->valuestring);
  return 0;
}

static int _unpack_properties_control_body(IotMsgPropertiesControl *msg, cJSON *jroot) {
  cJSON *jbody, *jproperties, *jproperty, *jid, *jvalue;
  jbody = cJSON_GetObjectItem(jroot, "body");
  if (jbody == NULL) {
    printf("parse body failed\n");
    return -1;
  }
  jproperties = cJSON_GetObjectItem(jbody, "properties");
  if (jproperties == NULL || cJSON_GetArraySize(jproperties) < 1) {
    printf("parse properties failed, %p\n", jproperties);
    return -1;
  }
  jproperty = cJSON_GetArrayItem(jproperties, 0);
  jid = cJSON_GetObjectItem(jproperty, "id");
  if (jid == NULL) {
    printf("parse id failed\n");
    return -1;
  }
  snprintf(msg->property_id, sizeof(msg->property_id), "%s", jid->valuestring);
  jvalue = cJSON_GetObjectItem(jproperty, "value");
  if (jvalue == NULL) {
    printf("parse value failed\n");
    return -1;
  }
  msg->property_type = GetPropertyDataType(jid->valuestring);
  if (msg->property_type == DATA_TYPE_INT) {
    snprintf(msg->property_value, sizeof(msg->property_value), "%d", jvalue->valueint);
  } else if (msg->property_type == DATA_TYPE_DOUBLE) {
    snprintf(msg->property_value, sizeof(msg->property_value), "%f", jvalue->valuedouble);
  } else if (msg->property_type == DATA_TYPE_STRING) {
    snprintf(msg->property_value, sizeof(msg->property_value), "%s", jvalue->valuestring);
  } else {
    printf("property \"%s\" not found in device model\n", jid->valuestring);
    return -1;
  }
  return 0;
}

IotMsg* uni_bt_preproc_unpack(const char *bt_data) {
  cJSON *jroot, *jheader, *jbody;
  IotMsg *msg;
  int ret = -1;
  if (bt_data == NULL) {
    printf("invalid input\n");
    return NULL;
  }

  jroot = cJSON_Parse(bt_data);
  if (jroot == NULL) {
    printf("parse data failed\n");
    return NULL;
  }
  
  msg = unpack_header(jroot);
  if (msg == NULL) {
    cJSON_Delete(jroot);
    printf("parse header failed\n");
    return NULL;
  }
  switch (msg->msg_type) {
    case MSG_TYPE_PROPERTIES_QUERY:
      ret = _unpack_properties_query_body((IotMsgPropertiesQuery *)msg, jroot);
      break;
    case MSG_TYPE_PROPERTIES_QUERY_ALL:
      ret = 0;
      break;
    case MSG_TYPE_PROPERTIES_CONTROL:
      ret = _unpack_properties_control_body((IotMsgPropertiesControl *)msg, jroot);
      break;
    case MSG_TYPE_DEVICE_DISCOVERY:
      ret = 0;
      break;
    default:
      break;
  }
  if (ret != 0) {
    free(msg);
    msg = NULL;
    printf("parse body failed\n");
  }
  cJSON_Delete(jroot);
  return msg;
}

const char* uni_bt_msg_name(IotMsgType type) {
  switch (type) {
    case MSG_TYPE_PROPERTIES_REPORT:
      return "MSG_TYPE_PROPERTIES_REPORT";
    case MSG_TYPE_PROPERTIES_QUERY:
      return "MSG_TYPE_PROPERTIES_QUERY";
    case MSG_TYPE_PROPERTIES_QUERY_ACK:
      return "MSG_TYPE_PROPERTIES_QUERY_ACK";
    case MSG_TYPE_PROPERTIES_CONTROL:
      return "MSG_TYPE_PROPERTIES_CONTROL";
    case MSG_TYPE_PROPERTIES_CONTROL_ACK:
      return "MSG_TYPE_PROPERTIES_CONTROL_ACK";
    case MSG_TYPE_DEVICE_DISCOVERY:
      return "MSG_TYPE_DEVICE_DISCOVERY";
    case MSG_TYPE_DEVICE_DISCOVERY_ACK:
      return "MSG_TYPE_DEVICE_DISCOVERY_ACK";
    default:
      return "MSG_TYPE_UNKNOWN";
  }
}

void uni_bt_get_trace_id(char *trace_id) {
  static unsigned int id = 0;
  sprintf(trace_id, "%010u", id++);
}
