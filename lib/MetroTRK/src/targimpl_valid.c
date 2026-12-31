// Adapted from the CC0 Petari decompilation (MetroTRK targimpl.c).
#include "targimpl_local.h"

typedef struct memRange {
    const u8* start;
    const u8* end;
    BOOL readable;
    BOOL writeable;
} memRange;

const memRange gTRKMemMap[1] = {{(const u8*)0, (const u8*)-1, 1, 1}};

// Assembly in the original too: C can't read or write the machine state register.
asm u32 __TRK_get_MSR_8001F5C0(void) {
    nofralloc
    mfmsr r3
    blr
}

asm void __TRK_set_MSR_8001F5C8(register u32 value) {
    nofralloc
    mtmsr value
    blr
}

DSError TRKValidMemory32(const void* addr, size_t length, int readWriteable) {
    DSError err = 0x700;
    const u8* start;
    const u8* end;
    int i;

    start = (const u8*)addr;
    end = (const u8*)addr + (length - 1);

    if (end < start) {
        return 0x700;
    }

    for (i = 0; i < (int)(sizeof(gTRKMemMap) / sizeof(memRange)); i++) {
        if (start <= gTRKMemMap[i].end && end >= gTRKMemMap[i].start) {
            if ((readWriteable == 0 && !gTRKMemMap[i].readable) ||
                (readWriteable == 1 && !gTRKMemMap[i].writeable)) {
                err = 0x700;
            } else {
                err = 0;

                if (start < gTRKMemMap[i].start) {
                    err = TRKValidMemory32(start, gTRKMemMap[i].start - start, readWriteable);
                }

                if (err == 0 && end > gTRKMemMap[i].end) {
                    err = TRKValidMemory32(gTRKMemMap[i].end, end - gTRKMemMap[i].end,
                                           readWriteable);
                }
            }
            break;
        }
    }

    return err;
}
