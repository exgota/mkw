// Adapted from the CC0 Petari/Xenoblade decompilation (MetroTRK targimpl.c).
#include "targimpl_local.h"

u32 __TRK_get_MSR_8001F5C0(void);
u32 TRKTargetTranslate(u32 addr);
DSError TRKValidMemory32(const void* addr, size_t length, int readWriteable);
void TRK_ppc_memcpy(void* dest, const void* src, int n, u32 param_4, u32 param_5);
void TRK_flush_cache(u32 addr, size_t length);

DSError TRKTargetAccessMemory(void* data, u32 start, size_t* length, int accessOptions, BOOL read) {
    DSError error;
    u32 uVar5;
    void* addr;
    u32 param4;
    TRKExceptionStatus tempExceptionStatus;

    tempExceptionStatus = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = 0;

    addr = (void*)TRKTargetTranslate(start);
    error = TRKValidMemory32(addr, *length, read == 0);

    if (error != 0) {
        *length = 0;
    } else {
        uVar5 = __TRK_get_MSR_8001F5C0();
        param4 = uVar5 | (gTRKCPUState.Extended1.unk48[2] & 0x10);

        if (read) {
            TRK_ppc_memcpy(data, addr, *length, uVar5, param4);
        } else {
            TRK_ppc_memcpy(addr, data, *length, param4, uVar5);
            TRK_flush_cache((u32)addr, *length);
            if ((void*)start != addr) {
                TRK_flush_cache(start, *length);
            }
        }
    }

    if (gTRKExceptionStatus.exceptionDetected) {
        *length = 0;
        error = 0x702;
    }

    gTRKExceptionStatus = tempExceptionStatus;
    return error;
}
