// Adapted from ogws (CC0-1.0) - src/revolution/AXFX/AXFXDelay.c
#include "revolution/axfx.h"
#include <mem.h>

static BOOL __AllocDelayLine(AXFX_DELAY_EXP* delay);
static void __FreeDelayLine(AXFX_DELAY_EXP* delay);
static BOOL __InitParams(AXFX_DELAY_EXP* delay);

u32 AXFXDelayExpGetMemSize(AXFX_DELAY_EXP* delay) {
    return (s32)(delay->delayMax * 32.0f) * (3 * (s32)sizeof(s32));
}

static inline void __ShutdownInline(AXFX_DELAY_EXP* delay) {
    BOOL mask = OSDisableInterrupts();
    delay->active |= 1;
    __FreeDelayLine(delay);
    OSRestoreInterrupts(mask);
}

BOOL AXFXDelayExpInit(AXFX_DELAY_EXP* delay) {
    BOOL mask = OSDisableInterrupts();

    delay->active = 1;

    if (delay->delayMax <= 0.0f) {
        __ShutdownInline(delay);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    delay->maxLength = (u32)(delay->delayMax * 32.0f);
    if (delay->maxLength == 0) {
        delay->maxLength = 1;
    }

    if (!__AllocDelayLine(delay)) {
        __ShutdownInline(delay);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    if (!__InitParams(delay)) {
        __ShutdownInline(delay);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    delay->active |= 2;
    delay->active &= ~1;
    OSRestoreInterrupts(mask);
    return TRUE;
}

BOOL AXFXDelayExpSettings(AXFX_DELAY_EXP* delay) {
    BOOL mask = OSDisableInterrupts();

    delay->active |= 1;
    __ShutdownInline(delay);

    if (!AXFXDelayExpInit(delay)) {
        __ShutdownInline(delay);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    delay->active |= 2;
    delay->active &= ~1;
    OSRestoreInterrupts(mask);
    return TRUE;
}

BOOL AXFXDelayExpSettingsUpdate(AXFX_DELAY_EXP* delay) {
    BOOL mask = OSDisableInterrupts();

    delay->active |= 1;

    if (!__InitParams(delay)) {
        __ShutdownInline(delay);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    delay->active |= 2;
    delay->active &= ~1;
    OSRestoreInterrupts(mask);
    return TRUE;
}

void AXFXDelayExpShutdown(AXFX_DELAY_EXP* delay) {
    BOOL mask = OSDisableInterrupts();
    delay->active |= 1;
    __FreeDelayLine(delay);
    OSRestoreInterrupts(mask);
}

void AXFXDelayExpCallback(AXFX_BUFFERUPDATE* bufferUpdate, AXFX_DELAY_EXP* delay) {
    u32 samp;
    s32* inBusL;
    s32* inBusR;
    s32* inBusS;
    s32* outBusL;
    s32* outBusR;
    s32* outBusS;
    s32 lpfCoef2;
    s32* lp;
    s32* rp;
    s32* sp;
    s32 lv, rv, sv;
    s32 lpfL, lpfR, lpfS;
    s32 lpfCoef1;

    if (delay->active != 0) {
        delay->active &= ~2;
        return;
    }

    lp = bufferUpdate->left;
    rp = bufferUpdate->right;
    sp = bufferUpdate->surround;

    lpfCoef2 = delay->lpfCoef;
    lpfCoef1 = 128 - lpfCoef2;

    if (delay->busIn != NULL) {
        inBusL = delay->busIn->left;
        inBusR = delay->busIn->right;
        inBusS = delay->busIn->surround;
    }

    if (delay->busOut != NULL) {
        outBusL = delay->busOut->left;
        outBusR = delay->busOut->right;
        outBusS = delay->busOut->surround;
    }

    for (samp = 0; samp < 96; samp++) {
        lv = delay->line[0][delay->curPos];
        rv = delay->line[1][delay->curPos];
        sv = delay->line[2][delay->curPos];

        if (delay->busIn != NULL) {
            lpfL = lpfCoef1 * (*lp + *inBusL++) + lpfCoef2 * delay->lastLpfOut[0];
            lpfR = lpfCoef1 * (*rp + *inBusR++) + lpfCoef2 * delay->lastLpfOut[1];
            lpfS = lpfCoef1 * (*sp + *inBusS++) + lpfCoef2 * delay->lastLpfOut[2];
        } else {
            lpfL = lpfCoef1 * (*lp) + lpfCoef2 * delay->lastLpfOut[0];
            lpfR = lpfCoef1 * (*rp) + lpfCoef2 * delay->lastLpfOut[1];
            lpfS = lpfCoef1 * (*sp) + lpfCoef2 * delay->lastLpfOut[2];
        }

        lpfL >>= 7;
        lpfR >>= 7;
        lpfS >>= 7;

        delay->lastLpfOut[0] = lpfL;
        delay->lastLpfOut[1] = lpfR;
        delay->lastLpfOut[2] = lpfS;

        delay->line[0][delay->curPos] = ((lv * delay->feedbackGain) >> 7) + lpfL;
        delay->line[1][delay->curPos] = ((rv * delay->feedbackGain) >> 7) + lpfR;
        delay->line[2][delay->curPos++] = ((sv * delay->feedbackGain) >> 7) + lpfS;

        if (delay->curPos >= delay->length) {
            delay->curPos = 0;
        }

        *lp++ = (lv * delay->outGainInt) >> 7;
        *rp++ = (rv * delay->outGainInt) >> 7;
        *sp++ = (sv * delay->outGainInt) >> 7;

        if (delay->busOut != NULL) {
            *outBusL++ = (lv * delay->sendGainInt) >> 7;
            *outBusR++ = (rv * delay->sendGainInt) >> 7;
            *outBusS++ = (sv * delay->sendGainInt) >> 7;
        }
    }
}

static BOOL __AllocDelayLine(AXFX_DELAY_EXP* delay) {
    delay->line[0] = (s32*)__AXFXAlloc(sizeof(s32) * delay->maxLength);
    if (delay->line[0] == NULL) {
        return FALSE;
    }

    delay->line[1] = (s32*)__AXFXAlloc(sizeof(s32) * delay->maxLength);
    if (delay->line[1] == NULL) {
        return FALSE;
    }

    delay->line[2] = (s32*)__AXFXAlloc(sizeof(s32) * delay->maxLength);
    if (delay->line[2] == NULL) {
        return FALSE;
    }

    return TRUE;
}

static void __FreeDelayLine(AXFX_DELAY_EXP* delay) {
    if (delay->line[0] != NULL) {
        __AXFXFree(delay->line[0]);
        delay->line[0] = NULL;
    }

    if (delay->line[1] != NULL) {
        __AXFXFree(delay->line[1]);
        delay->line[1] = NULL;
    }

    if (delay->line[2] != NULL) {
        __AXFXFree(delay->line[2]);
        delay->line[2] = NULL;
    }
}

static BOOL __InitParams(AXFX_DELAY_EXP* delay) {
    f32 lpf;

    if (delay->delay > delay->delayMax) {
        return FALSE;
    }

    if (delay->feedback < 0.0f || delay->feedback >= 1.0f) {
        return FALSE;
    }

    if (delay->damping < 0.0f || delay->damping > 1.0f) {
        return FALSE;
    }

    if (delay->outGain < 0.0f || delay->outGain > 1.0f) {
        return FALSE;
    }

    if (delay->sendGain < 0.0f || delay->sendGain > 1.0f) {
        return FALSE;
    }

    if (delay->line[0] == NULL) {
        return FALSE;
    }

    if (delay->line[1] == NULL) {
        return FALSE;
    }

    if (delay->line[2] == NULL) {
        return FALSE;
    }

    memset(delay->line[0], 0, sizeof(s32) * delay->maxLength);
    memset(delay->line[1], 0, sizeof(s32) * delay->maxLength);
    memset(delay->line[2], 0, sizeof(s32) * delay->maxLength);

    delay->length = (u32)(delay->delay * 32.0f);
    if (delay->length == 0) {
        delay->length = 1;
    }

    delay->curPos = 0;
    delay->feedbackGain = (s32)(delay->feedback * 128.0f);

    lpf = 1.0f - delay->damping;
    if (lpf > 0.95f) {
        lpf = 0.95f;
    }

    delay->lpfCoef = (s32)(lpf * 128.0f);
    delay->lastLpfOut[0] = 0;
    delay->lastLpfOut[1] = 0;
    delay->lastLpfOut[2] = 0;

    delay->outGainInt = (s32)(delay->outGain * 128.0f);
    delay->sendGainInt = (s32)(delay->sendGain * 128.0f);

    return TRUE;
}
