// Source: Petari (CC0-1.0) - src/RVL_SDK/os/OSNet.c
#include "revolution/os.h"

extern BOOL __OSInIPL;

typedef enum NWC24Err {
    NWC24_OK                    = 0,
} NWC24Err;

NWC24Err NWC24iPrepareShutdown(void);
NWC24Err NWC24iSynchronizeRtcCounter(BOOL);
s32 NWC24SuspendScheduler(void);

void __OSInitNet(void) {
    NWC24Err cur_err;
    s32 res;
    OSIOSRev iosRev;

    __OSGetIOSRev(&iosRev);

    if (iosRev.major <= 4 || iosRev.major == 9) {
        return;
    }

    cur_err = NWC24iPrepareShutdown();

    if (cur_err != NWC24_OK) {
        if (cur_err < NWC24_OK) {
            OSReport("Failed to register network shutdown function. %d\n", cur_err);
        }

        res = NWC24SuspendScheduler();
        if (res < NWC24_OK) {
            OSReport("Failed to suspend the WiiConnect24 scheduler. %d\n", res);
        }
    }

    if (!__OSInIPL) {
        cur_err = NWC24iSynchronizeRtcCounter(0);
        
        if (cur_err != NWC24_OK) {
            OSReport("Failed to synchronize time with network resource managers. %d\n", cur_err);
        }
    }
}
#pragma explicit_zero_data on
unsigned int lbl_8029C970[48] = {0x4E574332, 0x34695072, 0x65706172, 0x65536875, 0x74646F77, 0x6E000000, 0x2F646576, 0x2F6E6574, 0x2F6B642F, 0x72657175, 0x65737400, 0x4E574332, 0x34537573, 0x70656E64, 0x53636865, 0x64756C65, 0x72000000, 0x4E574332, 0x34526573, 0x756D6553, 0x63686564, 0x756C6572, 0x00000000, 0x4E574332, 0x34695265, 0x71756573, 0x74536875, 0x74646F77, 0x6E000000, 0x4E574332, 0x34536875, 0x74646F77, 0x6E5F3A20, 0x47697665, 0x20757021, 0x0A000000, 0x4E574332, 0x34695365, 0x74527463, 0x436F756E, 0x7465725F, 0x00000000, 0x2F646576, 0x2F6E6574, 0x2F6B642F, 0x74696D65, 0x00000000, 0x00000000};
#pragma explicit_zero_data reset
