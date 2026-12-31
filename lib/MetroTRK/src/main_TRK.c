// Adapted from xenoblade (CC0-1.0) - libs/PowerPC_EABI_Support/src/MetroTRK/main_TRK.c
#include "PowerPC_EABI_Support/MetroTRK/main_TRK.h"
#include "PowerPC_EABI_Support/MetroTRK/mainloop.h"

static int TRK_mainError;

int TRK_main(void){
    TRK_mainError = TRKInitializeNub();

    if (!TRK_mainError) {
        TRKNubWelcome();
        TRKNubMainLoop();
    }

    TRK_mainError = TRKTerminateNub();

    return TRK_mainError;
}
