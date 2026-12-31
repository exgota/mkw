// Adapted from the CC0 Petari decompilation (MetroTRK dolphin_trk_glue.c).
#include "PowerPC_EABI_Support/MetroTRK/dolphin_trk_glue.h"
#include "PowerPC_EABI_Support/MetroTRK/mem_TRK.h"
#include <revolution/base/PPCArch.h>

extern DBCommTable gDBCommTable;
u8 TRK_Use_BBA;
extern void TRKLoadContext(OSContext* ctx, u32 value);

extern int gdev_cc_initialize(void*, OSInterruptHandler);
extern int gdev_cc_open(void);
extern int gdev_cc_close(void);
extern int gdev_cc_read(u8*, int);
extern int gdev_cc_write(const u8*, int);
extern int gdev_cc_shutdown(void);
extern int gdev_cc_peek(void);
extern int gdev_cc_pre_continue(void);
extern int gdev_cc_post_stop(void);
extern int gdev_cc_initinterrupts(void);

void TRKEXICallBack(s16 interrupt, OSContext* ctx) {
    OSEnableScheduler();
    TRKLoadContext(ctx, 0x500);
}

int InitMetroTRKCommTable(int hwId) {
    OSReport("Devkit set to : %ld\n", hwId);
    OSReport("MetroTRK : Sizeof Reply - %ld bytes\n", 64);
    TRK_Use_BBA = 0;

    if (hwId == HARDWARE_BBA) {
        return 0;
    } else if (hwId == HARDWARE_NDEV) {
        OSReport("MetroTRK : Set to NDEV hardware\n");
        gDBCommTable.initialize_func = (DBCommInitFunc)gdev_cc_initialize;
        gDBCommTable.open_func = (DBCommFunc)gdev_cc_open;
        gDBCommTable.close_func = (DBCommFunc)gdev_cc_close;
        gDBCommTable.read_func = (DBCommReadFunc)gdev_cc_read;
        gDBCommTable.write_func = (DBCommWriteFunc)gdev_cc_write;
        gDBCommTable.shutdown_func = (DBCommFunc)gdev_cc_shutdown;
        gDBCommTable.peek_func = (DBCommFunc)gdev_cc_peek;
        gDBCommTable.pre_continue_func = (DBCommFunc)gdev_cc_pre_continue;
        gDBCommTable.post_stop_func = (DBCommFunc)gdev_cc_post_stop;
        gDBCommTable.initinterrupts_func = (DBCommFunc)gdev_cc_initinterrupts;
        return 0;
    } else {
        OSReport("MetroTRK : Set to UNKNOWN hardware. (%ld)\n", hwId);
        OSReport("MetroTRK : Invalid hardware ID passed from OS\n");
        OSReport("MetroTRK : Defaulting to GDEV Hardware\n");
        return 1;
    }
}

void TRKUARTInterruptHandler(void) {}

UARTError TRKInitializeIntDrivenUART(ui32 param0, ui32 param1, void* param2) {
    gDBCommTable.initialize_func(param2, (OSInterruptHandler)TRKEXICallBack);
    gDBCommTable.open_func();
    return 0;
}

void EnableEXI2Interrupts(void) {
    if (!TRK_Use_BBA) {
        if (gDBCommTable.initinterrupts_func != NULL) {
            gDBCommTable.initinterrupts_func();
        }
    }
}

int TRKPollUART(void) { return gDBCommTable.peek_func(); }

UARTError TRKReadUARTN(void* bytes, ui32 length) {
    int readErr = gDBCommTable.read_func((ui8*)bytes, length);
    return (-readErr | readErr) >> 31;
}

UARTError TRK_WriteUARTN(const void* bytes, ui32 length) {
    int writeErr = gDBCommTable.write_func((const ui8*)bytes, length);
    return (-writeErr | writeErr) >> 31;
}

void ReserveEXI2Port(void) { gDBCommTable.post_stop_func(); }

void UnreserveEXI2Port(void) { gDBCommTable.pre_continue_func(); }

void TRK_board_display(char* str) { OSReport("%s\n", str); }

void InitializeProgramEndTrap(void) {
    static const u32 EndofProgramInstruction = 'END';
    u8* haltPtr = (u8*)PPCHalt;

    TRK_memcpy(haltPtr + 4, &EndofProgramInstruction, 4);
    ICInvalidateRange(haltPtr + 4, 4);
    DCFlushRange(haltPtr + 4, 4);
}
