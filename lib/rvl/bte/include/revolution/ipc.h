#ifndef BTE_LOCAL_IPC_H
#define BTE_LOCAL_IPC_H
#include "revolution/types.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef s32 IOSError;
typedef s32 IOSFd;
typedef s32 IPCResult;
#define IPC_RESULT_OK 0
IOSError IPCCltInit(void);
#ifdef __cplusplus
}
#endif
#endif
