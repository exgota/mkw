// Adapted from the CC0 ogws decompilation (revolution/AI/ai.c).
#include <revolution/AI.h>
#include <revolution/OS.h>

extern s64 bound_32KHz;
extern s64 bound_48KHz;
extern s64 min_wait;
extern s64 max_wait;
extern s64 buffer;

void __AI_SRC_INIT(void) {
    s64 start = 0;
    s64 end = 0;
    BOOL done = FALSE;
    s64 diff = 0;
    s64 wait = 0;
    u32 samples = 0;

    while (!done) {
        AI_HW_REGS[AI_AICR] =
            (AI_HW_REGS[AI_AICR] & ~AI_AICR_SCRESET) | AI_AICR_SCRESET;

        AI_HW_REGS[AI_AICR] &= ~AI_AICR_AFR;

        AI_HW_REGS[AI_AICR] =
            (AI_HW_REGS[AI_AICR] & ~AI_AICR_PSTAT) | AI_AICR_PSTAT;

        samples = AI_HW_REGS[AI_AISCNT] & ~0x80000000;
        while (samples == (AI_HW_REGS[AI_AISCNT] & ~0x80000000)) {
            ;
        }

        start = OSGetTime();

        AI_HW_REGS[AI_AICR] =
            (AI_HW_REGS[AI_AICR] & ~AI_AICR_AFR) | AI_AICR_AFR;

        AI_HW_REGS[AI_AICR] =
            (AI_HW_REGS[AI_AICR] & ~AI_AICR_PSTAT) | AI_AICR_PSTAT;

        samples = AI_HW_REGS[AI_AISCNT] & ~0x80000000;
        while (samples == (AI_HW_REGS[AI_AISCNT] & ~0x80000000)) {
            ;
        }

        end = OSGetTime();
        diff = end - start;

        AI_HW_REGS[AI_AICR] &= ~AI_AICR_AFR;
        AI_HW_REGS[AI_AICR] &= ~AI_AICR_PSTAT;

        if (diff < bound_32KHz - buffer) {
            wait = min_wait;
            done = TRUE;
        } else if (diff >= bound_32KHz + buffer &&
                   diff < bound_48KHz - buffer) {
            wait = max_wait;
            done = TRUE;
        } else {
            done = FALSE;
        }
    }

    while (end + wait > OSGetTime()) {
        ;
    }
}
