#ifndef BTE_LOCAL_USB_H
#define BTE_LOCAL_USB_H
#include "revolution/types.h"
#include "revolution/ipc.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef void (*USBCallbackFunc)(IOSError err, void* cbArg);
#define IUSB_ReadIntrMsgAsync IUSB_WriteIntrMsgAsync
IOSError IUSB_OpenLib(void);
IOSError IUSB_CloseLib(void);
IOSError IUSB_OpenDeviceIds(const char* interface, u16 vid, u16 pid, IOSError* resultOut);
IOSError IUSB_CloseDeviceAsync(IOSFd fd, USBCallbackFunc cb, void* cbArg);
IOSError IUSB_WriteIntrMsgAsync(IOSFd fd, u32 ep, u32 buflen, char* buf, USBCallbackFunc cb, void* cbArg);
IOSError IUSB_WriteCtrlMsgAsync(IOSFd fd, u8 reqType, u8 request, u16 value, u16 index, u16 buflen, char* buf, USBCallbackFunc cb, void* cbArg);
IOSError IUSB_WriteBlkMsgAsync(IOSFd fd, u32 ep, u32 buflen, char* buf, USBCallbackFunc cb, void* cbArg);
IOSError IUSB_ReadBlkMsgAsync(IOSFd fd, u32 ep, u32 buflen, char* buf, USBCallbackFunc cb, void* cbArg);
#ifdef __cplusplus
}
#endif
#endif
