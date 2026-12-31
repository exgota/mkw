// Adapted from xenoblade (CC0-1.0) - libs/PowerPC_EABI_Support/src/MetroTRK/custconn/MWCriticalSection_gc.cpp
#include <revolution/OS.h>

extern "C" {

void MWInitializeCriticalSection(unsigned int* section){
}

void MWEnterCriticalSection(unsigned int* section){
    *section = OSDisableInterrupts();
}

void MWExitCriticalSection(unsigned int* section){
    OSRestoreInterrupts(*section);
}

//unused
void MWTerminateCriticalSection(unsigned int* section){
}

}
