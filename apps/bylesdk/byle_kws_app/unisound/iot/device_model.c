#include "device_model.h"
#include "uni_iot.h"

typedef struct PropertyModel_ {
  char id[32];
  PropertyAccessMode access_mode;
  PropertyDataType data_type;
  char data[32];
} PropertyModel;

// auto_code.py edit start. DONOT EDIT THIS LINE!
typedef struct DeviceModel_ {
  const char *device_type;
  const char *device_id;
  //STUB: array length
  int property_number;
  PropertyModel property_models[PROPERTY_NUM];
} DeviceModel;

//STUB: model init
static DeviceModel g_device_model = {
  "Massager",
  "d7jg3fa3rte7mgyxcghydk7kklsdghix2gflobit_1.0.11",
  PROPERTY_NUM,
  {
    {"volume", ACCESS_MODE_RW, DATA_TYPE_INT, "0"},
    {"mesageGear", ACCESS_MODE_RW, DATA_TYPE_INT, "0"},
    {"heatGear", ACCESS_MODE_RW, DATA_TYPE_INT, "0"},
    {"ac_power_off", ACCESS_MODE_RW, DATA_TYPE_INT, "0"},
    {"messageMode", ACCESS_MODE_RW, DATA_TYPE_INT, "0"},
    {"speed", ACCESS_MODE_RW, DATA_TYPE_INT, "0"},
    {"heatSwitch", ACCESS_MODE_RW, DATA_TYPE_INT, "0"},
    {"powerSwitch", ACCESS_MODE_RW, DATA_TYPE_INT, "0"},
  }
};
// auto_code.py edit end. DONOT EDIT THIS LINE!

const char *GetDeviceType() {
  return g_device_model.device_type;
}

const char *GetDeviceId() {
  return g_device_model.device_id;
}

PropertyModel *_get_property(const char *id) {
  int i;
  for (i = 0; i < g_device_model.property_number; i++) {
    if (strcmp(id, g_device_model.property_models[i].id) == 0) {
      return &g_device_model.property_models[i];
    }
  }
  printf("get property id %s failed\n", id);
  return NULL;
}

PropertyAccessMode GetPropertyAccessMode(const char *id) {
  PropertyModel *p = _get_property(id);
  if (NULL != p) {
    return p->access_mode;
  }
  return ACCESS_MODE_UNKNOWN;
}

char *GetPropertyId(int index) {
  if (index < 0 || index > PROPERTY_NUM) {
    return NULL;
  }
  return g_device_model.property_models[index].id;
}

PropertyDataType GetPropertyDataType(const char *id) {
  PropertyModel *p = _get_property(id);
  if (NULL != p) {
    return p->data_type;
  }
  return DATA_TYPE_UNKNOWN;
}

char *GetPropertyValue(const char *id) {
  PropertyModel *p = _get_property(id);
  if (NULL != p) {
    return p->data;
  }
  return NULL;
}

void SetPropertyValue(const char *id, const char *value) {
  PropertyModel *p = _get_property(id);
  if (NULL != p) {
    snprintf(p->data, sizeof(p->data), "%s", value);
  }
}

#if 0
void main() {
  printf("%s %d %d\n", GetDeviceType(), GetPropertyAccessMode("id_stub2"), GetPropertyDataType("id_stub2"));
}
#endif
