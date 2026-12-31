#ifndef RVL_SDK_PUBLIC_BTE_H
#define RVL_SDK_PUBLIC_BTE_H
#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned char UINT8;
typedef unsigned short UINT16;
typedef unsigned long UINT32;
typedef signed char INT8;
typedef signed short INT16;
typedef signed long INT32;
typedef unsigned char BOOLEAN;

#define BD_ADDR_LEN 6
typedef UINT8 BD_ADDR[BD_ADDR_LEN];
typedef UINT8* BD_ADDR_PTR;

#define LINK_KEY_LEN 16
typedef UINT8 LINK_KEY[LINK_KEY_LEN];

#define DEV_CLASS_LEN 3
typedef UINT8 DEV_CLASS[DEV_CLASS_LEN];

#define BD_NAME_LEN 248
typedef UINT8 BD_NAME[BD_NAME_LEN];

typedef UINT16 tBTA_HH_EVT;
typedef UINT16 tBTA_HH_ATTR_MASK;
typedef UINT32 tBTA_SERVICE_MASK;
typedef union tBTA_HH_TAG tBTA_HH;

#ifdef __cplusplus
}
#endif
#endif
