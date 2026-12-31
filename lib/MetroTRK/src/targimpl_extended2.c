// Adapted from the CC0 Petari / xenoblade decompilation (MetroTRK targimpl.c).
#include "targimpl_local.h"

typedef unsigned long long ui64;

DSError TRKPPCAccessSPR_80020864(void* value, u32 spr, BOOL read);
DSError TRKPPCAccessPairedSingleRegister_80020940(void* value, u32 psr, BOOL read);
DSError TRKAppendBuffer1_ui64(MessageBuffer* buffer, const ui64 data);
DSError TRKReadBuffer1_ui64(MessageBuffer* buffer, ui64* data);

DSError TRKTargetAccessExtended2(u32 firstRegister, u32 lastRegister, MessageBuffer* b,
                                 size_t* registersLengthPtr, BOOL read) {
    DSError error;
    ui64 temp;
    u32 temp2;
    TRKExceptionStatus tempExceptionStatus;

    if (lastRegister > 31) {
        return 0x701;
    }

    tempExceptionStatus = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = 0;

    TRKPPCAccessSPR_80020864(&temp2, 920, 1);
    temp2 |= 0xA0000000;
    TRKPPCAccessSPR_80020864(&temp2, 920, 0);
    temp2 = 0;
    TRKPPCAccessSPR_80020864(&temp2, 912, 0);
    *registersLengthPtr = 0;
    error = 0;

    while (firstRegister <= lastRegister && error == 0) {
        if (read) {
            error = TRKPPCAccessPairedSingleRegister_80020940(&temp, firstRegister, read);
            error = TRKAppendBuffer1_ui64(b, temp);
        } else {
            error = TRKReadBuffer1_ui64(b, &temp);
            error = TRKPPCAccessPairedSingleRegister_80020940(&temp, firstRegister, read);
        }

        firstRegister++;
        *registersLengthPtr += sizeof(ui64);
    }

    if (gTRKExceptionStatus.exceptionDetected) {
        *registersLengthPtr = 0;
        error = 0x702;
    }

    gTRKExceptionStatus = tempExceptionStatus;
    return error;
}
