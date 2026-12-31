// Adapted from the CC0 Petari/Xenoblade decompilation (MetroTRK targimpl.c).
#include "targimpl_local.h"

typedef unsigned long long u64;

u32 __TRK_get_MSR_8001F5C0(void);
void __TRK_set_MSR_8001F5C8(u32 val);
DSError TRKPPCAccessFPRegister_80020A30(void* srcDestPtr, u32 fpr, BOOL read);
DSError TRKAppendBuffer1_ui64(MessageBuffer* buffer, const u64 data);
DSError TRKReadBuffer1_ui64(MessageBuffer* buffer, u64* data);

DSError TRKTargetAccessFP(u32 firstRegister, u32 lastRegister, MessageBuffer* b,
                          size_t* registersLengthPtr, BOOL read) {
    DSError error;
    u64 temp;
    TRKExceptionStatus tempExceptionStatus;

    if (lastRegister > 0x21) {
        return 0x701;
    }

    tempExceptionStatus = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = 0;

    __TRK_set_MSR_8001F5C8(__TRK_get_MSR_8001F5C0() | 0x2000);
    *registersLengthPtr = 0;
    error = 0;

    while (firstRegister <= lastRegister && error == 0) {
        if (read) {
            TRKPPCAccessFPRegister_80020A30(&temp, firstRegister, read);
            error = TRKAppendBuffer1_ui64(b, temp);
        } else {
            TRKReadBuffer1_ui64(b, &temp);
            error = TRKPPCAccessFPRegister_80020A30(&temp, firstRegister, read);
        }

        firstRegister++;
        *registersLengthPtr += sizeof(u64);
    }

    if (gTRKExceptionStatus.exceptionDetected) {
        *registersLengthPtr = 0;
        error = 0x702;
    }

    gTRKExceptionStatus = tempExceptionStatus;
    return error;
}
