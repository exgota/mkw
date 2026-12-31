// Adapted from Petari (CC0-1.0) - src/RVL_SDK/axfx/AXFXReverbHiExp.c
#include "revolution/axfx.h"
#include <cmath>
#include <mem.h>

static u32 __EarlySizeTable[8] = {
    163, 317, 479, 641, 797, 967, 1123, 1283,
};

static u32 __FilterSizeTable[7][4] = {
    {1789, 1999, 433, 149}, {149, 293, 251, 103},   {947, 1361, 433, 137},
    {1279, 1531, 509, 149}, {1531, 1847, 563, 179}, {1823, 2357, 571, 137},
    {1823, 2357, 571, 179},
};

static BOOL __AllocDelayLine(AXFX_REVERBSTD_EXP_DPL2* reverb);
static void __FreeDelayLine(AXFX_REVERBSTD_EXP_DPL2* reverb);
static void __BzeroDelayLines(AXFX_REVERBSTD_EXP_DPL2* reverb);
static BOOL __InitParams(AXFX_REVERBSTD_EXP_DPL2* reverb);

u32 AXFXReverbStdExpGetMemSizeDpl2(AXFX_REVERBSTD_EXP_DPL2* reverb) {
    u32 i;
    u32 size = 0;

    size += __EarlySizeTable[7];
    size += (s32)(reverb->preDelayTimeMax * 32000.0f);

    for (i = 0; i < 4; i++) {
        size += __FilterSizeTable[6][i];
    }

    size *= 4;

    return size * sizeof(f32);
}

static inline void __ShutdownInline(AXFX_REVERBSTD_EXP_DPL2* reverb) {
    BOOL mask = OSDisableInterrupts();
    reverb->active |= 1;
    __FreeDelayLine(reverb);
    OSRestoreInterrupts(mask);
}

BOOL AXFXReverbStdExpInitDpl2(AXFX_REVERBSTD_EXP_DPL2* reverb) {
    u32 i;
    BOOL result = TRUE;
    BOOL mask = OSDisableInterrupts();

    if (AXGetMode() != 2) {
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    reverb->active = 1;

    if (reverb->preDelayTimeMax < 0.0f) {
        __ShutdownInline(reverb);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    reverb->earlyMaxLength = __EarlySizeTable[7];
    reverb->preDelayMaxLength = (u32)(reverb->preDelayTimeMax * (f32)32000);

    for (i = 0; i < 2; i++) {
        reverb->combMaxLength[i] = __FilterSizeTable[6][i];
    }

    for (i = 0; i < 2; i++) {
        reverb->allpassMaxLength[i] = __FilterSizeTable[6][2 + i];
    }

    result = __AllocDelayLine(reverb);
    if (result == FALSE) {
        __ShutdownInline(reverb);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    __BzeroDelayLines(reverb);
    result = __InitParams(reverb);
    if (result == FALSE) {
        __ShutdownInline(reverb);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    reverb->active &= ~1;
    OSRestoreInterrupts(mask);
    return TRUE;
}

BOOL AXFXReverbStdExpSettingsDpl2(AXFX_REVERBSTD_EXP_DPL2* reverb) {
    BOOL mask = OSDisableInterrupts();

    reverb->active |= 1;
    __ShutdownInline(reverb);

    if (!AXFXReverbStdExpInitDpl2(reverb)) {
        __ShutdownInline(reverb);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    reverb->active |= 2;
    reverb->active &= ~1;
    OSRestoreInterrupts(mask);
    return TRUE;
}

BOOL AXFXReverbStdExpSettingsUpdateDpl2(AXFX_REVERBSTD_EXP_DPL2* reverb) {
    BOOL mask = OSDisableInterrupts();

    reverb->active |= 1;
    __BzeroDelayLines(reverb);

    if (!__InitParams(reverb)) {
        __ShutdownInline(reverb);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    reverb->active |= 2;
    reverb->active &= ~1;
    OSRestoreInterrupts(mask);
    return TRUE;
}

void AXFXReverbStdExpShutdownDpl2(AXFX_REVERBSTD_EXP_DPL2* reverb) {
    BOOL mask = OSDisableInterrupts();
    reverb->active |= 1;
    __FreeDelayLine(reverb);
    OSRestoreInterrupts(mask);
}

void AXFXReverbStdExpCallbackDpl2(AXFX_BUFFERUPDATE_DPL2* bufferUpdate, AXFX_REVERBSTD_EXP_DPL2* reverb) {
    u32 ch;
    u32 samp;
    s32* input[4];
    s32* inBusData[4];
    s32* outBusData[4];
    f32 data;
    f32* earlyLine;
    u32 earlyPos;
    f32 earlyCoef;
    f32 earlyOut;
    f32* preDelayLine;
    u32 preDelayPos;
    f32 preDelayOut;
    f32* combLine0;
    f32* combLine1;
    u32 combPos0;
    u32 combPos1;
    f32 combCoef0;
    f32 combCoef1;
    f32 combOut0;
    f32 combOut1;
    f32 filterOut;
    f32* allpass;
    u32 allpassPos0;
    u32 allpassPos1;
    f32 allpassCoef;
    f32 outTmp;
    f32 allpassIn;
    f32 lpfOut;
    f32 lpfCoef1;
    f32 lpfCoef2;
    f32 fusedOut;
    f32 earlyGain;
    f32 fusedGain;
    f32 out;

    if (reverb->active != 0) {
        reverb->active &= ~2;
        return;
    }

    input[0] = bufferUpdate->L;
    input[1] = bufferUpdate->R;
    input[2] = bufferUpdate->Ls;
    input[3] = bufferUpdate->Rs;

    if (reverb->busIn != NULL) {
        inBusData[0] = reverb->busIn->L;
        inBusData[1] = reverb->busIn->R;
        inBusData[2] = reverb->busIn->Ls;
        inBusData[3] = reverb->busIn->Rs;
    }

    if (reverb->busOut != NULL) {
        outBusData[0] = reverb->busOut->L;
        outBusData[1] = reverb->busOut->R;
        outBusData[2] = reverb->busOut->Ls;
        outBusData[3] = reverb->busOut->Rs;
    }

    lpfCoef1 = 1.0f - reverb->lpfCoef;
    lpfCoef2 = reverb->lpfCoef;
    earlyGain = reverb->earlyGain * 0.6f;
    fusedGain = reverb->fusedGain * 0.6f;
    earlyCoef = reverb->earlyCoef;
    combCoef0 = reverb->combCoef[0];
    combCoef1 = reverb->combCoef[1];
    allpassCoef = reverb->allpassCoef;

    for (samp = 0; samp < 96; samp++) {
        earlyPos = reverb->earlyPos;
        preDelayPos = reverb->preDelayPos;
        combPos0 = reverb->combPos[0];
        combPos1 = reverb->combPos[1];
        allpassPos0 = reverb->allpassPos[0];
        allpassPos1 = reverb->allpassPos[1];

        for (ch = 0; ch < 4; ch++) {
            if (reverb->busIn != NULL) {
                data = (f32)(*(input[ch]) + *(inBusData[ch]++));
            } else {
                data = (f32)(*input[ch]);
            }

            earlyLine = reverb->earlyLine[ch];
            earlyOut = earlyLine[earlyPos];
            earlyLine[earlyPos] = data + earlyOut * earlyCoef;

            if (reverb->preDelayLength != 0) {
                preDelayLine = reverb->preDelayLine[ch];
                preDelayOut = preDelayLine[preDelayPos];
                preDelayLine[preDelayPos] = data;
            } else {
                preDelayOut = data;
            }

            combLine0 = reverb->combLine[ch][0];
            combOut0 = combLine0[combPos0];
            combLine0[combPos0] = preDelayOut + combOut0 * combCoef0;
            combLine1 = reverb->combLine[ch][1];
            combOut1 = combLine1[combPos1];
            combLine1[combPos1] = preDelayOut + combOut1 * combCoef1;
            filterOut = combOut0 + combOut1;

            allpass = reverb->allpassLine[ch][0];
            outTmp = allpass[allpassPos0];
            allpassIn = filterOut + outTmp * allpassCoef;
            allpass[allpassPos0] = allpassIn;
            filterOut = outTmp - allpassIn * allpassCoef;

            lpfOut = lpfCoef1 * filterOut + lpfCoef2 * reverb->lastLpfOut[ch];
            reverb->lastLpfOut[ch] = lpfOut;

            allpass = reverb->allpassLine[ch][1];
            outTmp = allpass[allpassPos1];
            allpassIn = lpfOut + outTmp * allpassCoef;
            allpass[allpassPos1] = allpassIn;
            fusedOut = outTmp - allpassIn * allpassCoef;

            out = earlyOut * earlyGain + fusedOut * fusedGain;
            *(input[ch]++) = (s32)(out * reverb->outGain);

            if (reverb->busOut != NULL) {
                *(outBusData[ch]++) = (s32)(out * reverb->sendGain);
            }
        }

        if (++reverb->earlyPos >= reverb->earlyLength) {
            reverb->earlyPos = 0;
        }

        if (reverb->preDelayLength != 0) {
            if (++reverb->preDelayPos >= reverb->preDelayLength) {
                reverb->preDelayPos = 0;
            }
        }

        if (++reverb->combPos[0] >= reverb->combLength[0]) {
            reverb->combPos[0] = 0;
        }
        if (++reverb->combPos[1] >= reverb->combLength[1]) {
            reverb->combPos[1] = 0;
        }

        if (++reverb->allpassPos[0] >= reverb->allpassLength[0]) {
            reverb->allpassPos[0] = 0;
        }
        if (++reverb->allpassPos[1] >= reverb->allpassLength[1]) {
            reverb->allpassPos[1] = 0;
        }
    }
}

static BOOL __AllocDelayLine(AXFX_REVERBSTD_EXP_DPL2* reverb) {
    u32 ch, i;

    for (ch = 0; ch < 4; ch++) {
        reverb->earlyLine[ch] = (f32*)__AXFXAlloc(sizeof(f32) * reverb->earlyMaxLength);
        if (reverb->earlyLine[ch] == NULL)
            return FALSE;

        if (reverb->preDelayMaxLength != 0) {
            reverb->preDelayLine[ch] = (f32*)__AXFXAlloc(sizeof(f32) * reverb->preDelayMaxLength);
            if (reverb->preDelayLine[ch] == NULL)
                return FALSE;
        } else {
            reverb->preDelayLine[ch] = NULL;
        }

        for (i = 0; i < 2; i++) {
            reverb->combLine[ch][i] = (f32*)__AXFXAlloc(sizeof(f32) * reverb->combMaxLength[i]);
            if (reverb->combLine[ch][i] == NULL)
                return FALSE;
        }

        for (i = 0; i < 2; i++) {
            reverb->allpassLine[ch][i] = (f32*)__AXFXAlloc(sizeof(f32) * reverb->allpassMaxLength[i]);
            if (reverb->allpassLine[ch][i] == NULL)
                return FALSE;
        }
    }

    return TRUE;
}

static void __BzeroDelayLines(AXFX_REVERBSTD_EXP_DPL2* reverb) {
    u32 ch, i;

    for (ch = 0; ch < 4; ch++) {
        if (reverb->earlyLine[ch] != NULL) {
            memset(reverb->earlyLine[ch], 0, sizeof(f32) * reverb->earlyMaxLength);
        }

        if (reverb->preDelayLine[ch] != NULL) {
            memset(reverb->preDelayLine[ch], 0, sizeof(f32) * reverb->preDelayMaxLength);
        }

        for (i = 0; i < 2; i++) {
            if (reverb->combLine[ch][i] != NULL) {
                memset(reverb->combLine[ch][i], 0, sizeof(f32) * reverb->combMaxLength[i]);
            }
        }

        for (i = 0; i < 2; i++) {
            if (reverb->allpassLine[ch][i] != NULL) {
                memset(reverb->allpassLine[ch][i], 0, sizeof(f32) * reverb->allpassMaxLength[i]);
            }
        }
    }
}

static void __FreeDelayLine(AXFX_REVERBSTD_EXP_DPL2* reverb) {
    u32 ch, i;

    for (ch = 0; ch < 4; ch++) {
        if (reverb->earlyLine[ch] != NULL) {
            __AXFXFree(reverb->earlyLine[ch]);
            reverb->earlyLine[ch] = NULL;
        }

        if (reverb->preDelayLine[ch] != NULL) {
            __AXFXFree(reverb->preDelayLine[ch]);
            reverb->preDelayLine[ch] = NULL;
        }

        for (i = 0; i < 2; i++) {
            if (reverb->combLine[ch][i] != NULL) {
                __AXFXFree(reverb->combLine[ch][i]);
                reverb->combLine[ch][i] = NULL;
            }
        }

        for (i = 0; i < 2; i++) {
            if (reverb->allpassLine[ch][i] != NULL) {
                __AXFXFree(reverb->allpassLine[ch][i]);
                reverb->allpassLine[ch][i] = NULL;
            }
        }
    }
}

static BOOL __InitParams(AXFX_REVERBSTD_EXP_DPL2* reverb) {
    u32 ch, i;

    if (reverb->earlyMode >= 8)
        return FALSE;

    if (reverb->preDelayTime < 0.0f || reverb->preDelayTime > reverb->preDelayTimeMax)
        return FALSE;

    if (reverb->fusedMode >= 6)
        return FALSE;

    if (reverb->fusedTime < 0.0f)
        return FALSE;

    if (reverb->coloration < 0.0f || reverb->coloration > 1.0f)
        return FALSE;

    if (reverb->damping < 0.0f || reverb->damping > 1.0f)
        return FALSE;

    if (reverb->earlyGain < 0.0f || reverb->earlyGain > 1.0f)
        return FALSE;

    if (reverb->fusedGain < 0.0f || reverb->fusedGain > 1.0f)
        return FALSE;

    if (reverb->outGain < 0.0f || reverb->outGain > 1.0f)
        return FALSE;

    if (reverb->sendGain < 0.0f || reverb->sendGain > 1.0f)
        return FALSE;

    reverb->earlyPos = 0;
    reverb->earlyLength = __EarlySizeTable[reverb->earlyMode];
    if (reverb->earlyMode <= 3) {
        reverb->earlyCoef = -0.33f;
    } else {
        reverb->earlyCoef = 0.33f;
    }

    reverb->preDelayPos = 0;
    reverb->preDelayLength = (u32)(reverb->preDelayTime * (f32)32000);

    for (i = 0; i < 2; i++) {
        reverb->combPos[i] = 0;
        reverb->combLength[i] = __FilterSizeTable[reverb->fusedMode][i];
        {
            f32 tmp = -3.0f * (f32)(reverb->combLength[i]) / (f32)(reverb->fusedTime * 32000);
            reverb->combCoef[i] = pow(10.0, tmp);
        }
    }

    for (i = 0; i < 2; i++) {
        reverb->allpassPos[i] = 0;
        reverb->allpassLength[i] = __FilterSizeTable[reverb->fusedMode][2 + i];
    }

    reverb->allpassCoef = reverb->coloration;
    reverb->lpfCoef = 1.0f - reverb->damping;
    if (reverb->lpfCoef > 0.95f)
        reverb->lpfCoef = 0.95f;

    for (ch = 0; ch < 4; ch++) {
        reverb->lastLpfOut[ch] = 0.0f;
    }

    return TRUE;
}
