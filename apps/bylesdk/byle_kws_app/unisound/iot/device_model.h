#ifndef DEVICD_MODEL_H_
#define DEVICD_MODEL_H_


// auto_code.py edit start. DONOT EDIT THIS LINE!
#define PROPERTY_NUM 8
// auto_code.py edit end. DONOT EDIT THIS LINE!

typedef enum {
  ACCESS_MODE_RO,
  ACCESS_MODE_WO,
  ACCESS_MODE_RW,
  ACCESS_MODE_UNKNOWN
} PropertyAccessMode;

typedef enum {
  DATA_TYPE_INT,
  DATA_TYPE_DOUBLE,
  DATA_TYPE_STRING,
  DATA_TYPE_UNKNOWN
} PropertyDataType;

const char *GetDeviceType();
const char *GetDeviceId();
PropertyAccessMode GetPropertyAccessMode(const char *id);
PropertyDataType GetPropertyDataType(const char *id);
char *GetPropertyId(int index);
char *GetPropertyValue(const char *id);
void SetPropertyValue(const char *id, const char *value);
#endif

