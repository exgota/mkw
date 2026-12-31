// Adapted from xenoblade (CC0-1.0) - libs/PowerPC_EABI_Support/src/MetroTRK/nubinit.c
#include "PowerPC_EABI_Support/MetroTRK/nubinit.h"
#include "PowerPC_EABI_Support/MetroTRK/serpoll.h"
#include "PowerPC_EABI_Support/MetroTRK/targimpl.h"


bool gTRKBigEndian;

DSError TRKInitializeNub(void)
{
    DSError result;
    DSError resultTemp;

    result = TRKInitializeEndian();

    if (result == kNoError) {
        result = TRKInitializeEventQueue();
    }
    if (result == kNoError) {
        result = TRKInitializeMessageBuffers();
    }
    InitializeProgramEndTrap();
    if (result == kNoError) {
        result = TRKInitializeSerialHandler();
    }
    if (result == kNoError) {
        result = TRKInitializeTarget();
    }
    if (result == kNoError) {

        resultTemp = TRKInitializeIntDrivenUART(1, 0, &gTRKInputPendingPtr);
        TRKTargetSetInputPendingPtr(gTRKInputPendingPtr);
        if (resultTemp != kNoError) {
            result = resultTemp;
        }
    }
    return result;
}

DSError TRKTerminateNub(void)
{
    TRKTerminateSerialHandler();
    return kNoError;
}

void TRKNubWelcome(void)
{
    TRK_board_display("MetroTRK for Revolution v0.4");
    return;
}

bool TRKInitializeEndian(void)
{
    ui8 bendian[4];
    bool result = false;
    gTRKBigEndian = true;

    bendian[0] = 0x12;
    bendian[1] = 0x34;
    bendian[2] = 0x56;
    bendian[3] = 0x78;

    if (*(ui32*)bendian == 0x12345678) {
        gTRKBigEndian = true;
    } else if (*(ui32*)bendian == 0x78563412) {
        gTRKBigEndian = false;
    } else {
        result = true;
    }
    return result;
}
