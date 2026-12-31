// Adapted from the CC0 Petari decompilation (MetroTRK targimpl.c).
#include "targimpl_local.h"

TRKExceptionStatus gTRKExceptionStatus = {{0, 0, 0}, 1, 0};

DSError TRKTargetAccessDefault(u32 firstRegister, u32 lastRegister, MessageBuffer* b,
                               size_t* registersLengthPtr, BOOL read) {
    DSError error;
    u32 count;
    u32* data;
    TRKExceptionStatus tempExceptionStatus;

    if (lastRegister > 0x24) {
        return 0x701;
    }

    tempExceptionStatus = gTRKExceptionStatus;
    gTRKExceptionStatus.exceptionDetected = 0;

    data = gTRKCPUState.Default.GPR + firstRegister;
    count = (lastRegister - firstRegister) + 1;
    *registersLengthPtr = count * sizeof(u32);

    if (read) {
        error = TRKAppendBuffer_ui32(b, data, count);
    } else {
        error = TRKReadBuffer_ui32(b, data, count);
    }

    if (gTRKExceptionStatus.exceptionDetected) {
        *registersLengthPtr = 0;
        error = 0x702;
    }

    gTRKExceptionStatus = tempExceptionStatus;
    return error;
}
