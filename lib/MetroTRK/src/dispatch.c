// Adapted from xenoblade (CC0-1.0) - libs/PowerPC_EABI_Support/src/MetroTRK/dispatch.c
#include "PowerPC_EABI_Support/MetroTRK/dispatch.h"

DSError TRKDispatchMessage(MessageBuffer* buffer) {
    DSError result = kDispatchError;
    MessageBuffer* temp = buffer;
    ui8 command;
    
    TRK_SetBufferPosition(buffer, 0);
    
    command = temp->fData[4];
    
    switch(command){
        case kDSConnect:
            result = TRK_DoConnect(temp);
            break;
        case kDSDisconnect:
            result = TRKDoDisconnect(temp);
            break;
        case kDSReset:
            result = TRKDoReset(temp);
            break;
        case kDSOverride:
            result = TRKDoOverride(temp);
            break;
        case kDSReadMemory:
            result = TRKDoReadMemory(temp);
            break;
        case kDSWriteMemory:
            result = TRKDoWriteMemory(temp);
            break;
        case kDSReadRegisters:
            result = TRKDoReadRegisters(temp);
            break;
        case kDSWriteRegisters:
            result = TRKDoWriteRegisters(temp);
            break;
        case kDSContinue:
            result = TRKDoContinue(temp);
            break;
        case kDSStep:
            result = TRKDoStep(temp);
            break;
        case kDSStop:
            result = TRKDoStop(temp);
            break;
        case kDSSetOption:
            result = TRKDoSetOption(temp);
            break;
    }
    return result;
}

#pragma explicit_zero_data on
unsigned int lbl_80271940[16] = {0x00000100, 0x00000200, 0x00000300, 0x00000400, 0x00000500, 0x00000600, 0x00000700, 0x00000800, 0x00000900, 0x00000C00, 0x00000D00, 0x00000F00, 0x00001300, 0x00001400, 0x00001700, 0x00000000};
#pragma explicit_zero_data reset
