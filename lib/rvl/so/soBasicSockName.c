#include "so.h"

#include <rvl/ipc/ipcclt.h>

extern void* NETMemCpy(void* dst, const void* src, s32 len);

int SOGetSockName(int s, void* sockAddr) {
    u32 size;
    int result;
    s32 rmId;

    if ((result = SOiPrepare(0, &rmId)) == SO_SUCCESS) {
        if (sockAddr == NULL || ((SOSockAddr*)sockAddr)->len > 8 || ((SOSockAddr*)sockAddr)->len < 8) {
            result = SO_EINVAL;
        } else {
            size = (((SOSockAddr*)sockAddr)->len + 0x20 + 0x1f) & ~0x1f;
            int* p = (int*)SOiAlloc(0xc, size);
            if (p == NULL) {
                result = SO_ENOMEM;
            } else {
                SOSockAddr* addr;
                *p = s;
                addr = (SOSockAddr*)((u8*)p + 0x20);
                NETMemCpy((void*)((u8*)p + 0x20), sockAddr, ((SOSockAddr*)sockAddr)->len);
                result = (int)IOS_Ioctl(rmId, 7, p, sizeof(int), addr, ((SOSockAddr*)sockAddr)->len);
                if (result >= 0) {
                    NETMemCpy(sockAddr, addr, addr->len);
                }
                SOiFree(0xc, p, size);
            }
        }
        result = SOiConclude(0, result);
    }
    return result;
}
