// Adapted from ogws (CC0-1.0) - src/revolution/AXFX/AXFXDelay.c
#include "revolution/axfx.h"
#include <mem.h>

static BOOL __AllocDelayLine(AXFX_DELAY_EXP_DPL2* delay);
static void __FreeDelayLine(AXFX_DELAY_EXP_DPL2* delay);
static BOOL __InitParams(AXFX_DELAY_EXP_DPL2* delay);

u32 AXFXDelayExpGetMemSizeDpl2(AXFX_DELAY_EXP_DPL2* delay) {
    return (s32)(delay->delayMax * 32.0f) * 4 * sizeof(s32);
}

static inline void __ShutdownInline(AXFX_DELAY_EXP_DPL2* delay) {
    BOOL mask = OSDisableInterrupts();
    delay->active |= 1;
    __FreeDelayLine(delay);
    OSRestoreInterrupts(mask);
}

BOOL AXFXDelayExpInitDpl2(AXFX_DELAY_EXP_DPL2* delay) {
    BOOL mask = OSDisableInterrupts();

    if (AXGetMode() != 2) {
        OSRestoreInterrupts(mask);
        return FALSE;
    }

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

BOOL AXFXDelayExpSettingsDpl2(AXFX_DELAY_EXP_DPL2* delay) {
    BOOL mask = OSDisableInterrupts();

    delay->active |= 1;
    __ShutdownInline(delay);

    if (!AXFXDelayExpInitDpl2(delay)) {
        __ShutdownInline(delay);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    delay->active |= 2;
    delay->active &= ~1;
    OSRestoreInterrupts(mask);
    return TRUE;
}

BOOL AXFXDelayExpSettingsUpdateDpl2(AXFX_DELAY_EXP_DPL2* delay) {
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

void AXFXDelayExpShutdownDpl2(AXFX_DELAY_EXP_DPL2* delay) {
    BOOL mask = OSDisableInterrupts();
    delay->active |= 1;
    __FreeDelayLine(delay);
    OSRestoreInterrupts(mask);
}

void AXFXDelayExpCallbackDpl2(AXFX_BUFFERUPDATE_DPL2* bufferUpdate, AXFX_DELAY_EXP_DPL2* delay) {
    u32 samp;
    u32 ch;
    s32* input[4];
    s32 val[4];
    s32 lpf[4];
    s32* inBusData[4];
    s32* outBusData[4];
    s32 lpfCoef1;
    s32 lpfCoef2;

    if (delay->active != 0) {
        delay->active &= ~2;
        return;
    }

    input[0] = bufferUpdate->L;
    input[1] = bufferUpdate->R;
    input[2] = bufferUpdate->Ls;
    input[3] = bufferUpdate->Rs;

    lpfCoef1 = 128 - delay->lpfCoef;
    lpfCoef2 = delay->lpfCoef;

    if (delay->busIn != NULL) {
        inBusData[0] = delay->busIn->L;
        inBusData[1] = delay->busIn->R;
        inBusData[2] = delay->busIn->Ls;
        inBusData[3] = delay->busIn->Rs;
    }

    if (delay->busOut != NULL) {
        outBusData[0] = delay->busOut->L;
        outBusData[1] = delay->busOut->R;
        outBusData[2] = delay->busOut->Ls;
        outBusData[3] = delay->busOut->Rs;
    }

    for (samp = 0; samp < 96; samp++) {
        for (ch = 0; ch < 4; ch++) {
            val[ch] = delay->line[ch][delay->curPos];

            if (delay->busIn != NULL) {
                lpf[ch] = lpfCoef1 * (*(input[ch]) + *(inBusData[ch]++)) + lpfCoef2 * delay->lastLpfOut[ch];
            } else {
                lpf[ch] = lpfCoef1 * (*(input[ch])) + lpfCoef2 * delay->lastLpfOut[ch];
            }

            lpf[ch] >>= 7;
            delay->lastLpfOut[ch] = lpf[ch];

            delay->line[ch][delay->curPos] = ((val[ch] * delay->feedbackGain) >> 7) + lpf[ch];

            *(input[ch]++) = (val[ch] * delay->outGainInt) >> 7;

            if (delay->busOut != NULL) {
                *(outBusData[ch]++) = (val[ch] * delay->sendGainInt) >> 7;
            }
        }

        if (++delay->curPos >= delay->length) {
            delay->curPos = 0;
        }
    }
}

static BOOL __AllocDelayLine(AXFX_DELAY_EXP_DPL2* delay) {
    u32 ch;

    for (ch = 0; ch < 4; ch++) {
        delay->line[ch] = (s32*)__AXFXAlloc(sizeof(s32) * delay->maxLength);
        if (delay->line[ch] == NULL) {
            return FALSE;
        }
    }

    return TRUE;
}

static void __FreeDelayLine(AXFX_DELAY_EXP_DPL2* delay) {
    u32 ch;

    for (ch = 0; ch < 4; ch++) {
        if (delay->line[ch] != NULL) {
            __AXFXFree(delay->line[ch]);
            delay->line[ch] = NULL;
        }
    }
}

static BOOL __InitParams(AXFX_DELAY_EXP_DPL2* delay) {
    u32 ch;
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

    for (ch = 0; ch < 4; ch++) {
        memset(delay->line[ch], 0, sizeof(s32) * delay->maxLength);
        delay->lastLpfOut[ch] = 0;
    }

    delay->outGainInt = (s32)(delay->outGain * 128.0f);
    delay->sendGainInt = (s32)(delay->sendGain * 128.0f);

    return TRUE;
}
