#ifndef RVL_SDK_RFL_NWC24_MIN_H
#define RVL_SDK_RFL_NWC24_MIN_H

#include <RVLFaceLib/RFL_Types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct NWC24MsgObj NWC24MsgObj;

typedef enum {
    NWC24_OK = 0,
} NWC24Err;

NWC24Err NWC24SetMsgFaceData(NWC24MsgObj* msg, const RFLCharData* data);
NWC24Err NWC24CommitMsg(NWC24MsgObj* msg);

#ifdef __cplusplus
}
#endif

#endif
