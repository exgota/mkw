// Adapted from Petari (CC0-1.0) - src/RVL_SDK/axfx/AXFXReverbHiExp.c
#include "revolution/axfx.h"
#include <cmath>
#include <mem.h>

static u32 AXFXReverbHiExpDpl2__EarlySizeTable[8][3] = {
    {157, 479, 829},   {317, 809, 1117},  {479, 941, 1487},   {641, 1259, 1949},
    {797, 1667, 2579}, {967, 1901, 2903}, {1123, 2179, 3413}, {1279, 2477, 3889},
};

static f32 AXFXReverbHiExpDpl2__EarlyCoefTable[8][3] = {
    {0.4f, -1.0f, 0.3f},   {0.5f, -0.95f, 0.3f}, {0.6f, -0.9f, 0.3f}, {0.75f, -0.85f, 0.3f},
    {-0.9f, 0.8f, 0.3f},   {-1.0f, 0.7f, 0.3f},  {-1.0f, 0.7f, 0.3f}, {-1.0f, 0.7f, 0.3f},
};

static u32 AXFXReverbHiExpDpl2__FilterSizeTable[7][9] = {
    {1789, 1999, 2333, 433, 149, 47, 73, 67, 71},
    {149, 293, 449, 251, 103, 47, 73, 67, 71},
    {947, 1361, 1531, 433, 137, 47, 73, 67, 71},
    {1279, 1531, 1973, 509, 149, 47, 73, 67, 71},
    {1531, 1847, 2297, 563, 179, 47, 73, 67, 71},
    {1823, 2357, 2693, 571, 137, 47, 73, 67, 71},
    {1823, 2357, 2693, 571, 179, 47, 73, 67, 71},
};

static BOOL AXFXReverbHiExpDpl2__AllocDelayLine(AXFX_REVERBHI_EXP_DPL2* reverb);
static void AXFXReverbHiExpDpl2__FreeDelayLine(AXFX_REVERBHI_EXP_DPL2* reverb);
static void AXFXReverbHiExpDpl2__BzeroDelayLines(AXFX_REVERBHI_EXP_DPL2* reverb);
static BOOL AXFXReverbHiExpDpl2__InitParams(AXFX_REVERBHI_EXP_DPL2* reverb);

u32 AXFXReverbHiExpGetMemSizeDpl2(AXFX_REVERBHI_EXP_DPL2* reverb) {
    u32 ch, i;
    u32 size = 0;

    size += AXFXReverbHiExpDpl2__EarlySizeTable[7][2];
    size += (s32)(reverb->preDelayTimeMax * 32000.0f);

    for (i = 0; i < 5; i++) {
        size += AXFXReverbHiExpDpl2__FilterSizeTable[6][i];
    }

    size *= 4;

    for (ch = 0; ch < 4; ch++) {
        size += AXFXReverbHiExpDpl2__FilterSizeTable[6][5 + ch];
    }

    return size * sizeof(f32);
}

static inline void __ShutdownInline(AXFX_REVERBHI_EXP_DPL2* reverb) {
    BOOL mask = OSDisableInterrupts();
    reverb->active |= 1;
    AXFXReverbHiExpDpl2__FreeDelayLine(reverb);
    OSRestoreInterrupts(mask);
}

BOOL AXFXReverbHiExpInitDpl2(AXFX_REVERBHI_EXP_DPL2* reverb) {
    u32 ch, i;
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

    reverb->earlyMaxLength = AXFXReverbHiExpDpl2__EarlySizeTable[8 - 1][2];
    reverb->preDelayMaxLength = (u32)(reverb->preDelayTimeMax * (f32)32000);

    for (i = 0; i < 3; i++) {
        reverb->combMaxLength[i] = AXFXReverbHiExpDpl2__FilterSizeTable[6][i];
    }

    for (i = 0; i < 2; i++) {
        reverb->allpassMaxLength[i] = AXFXReverbHiExpDpl2__FilterSizeTable[6][3 + i];
    }

    for (ch = 0; ch < 4; ch++) {
        reverb->lastAllpassMaxLength[ch] = AXFXReverbHiExpDpl2__FilterSizeTable[6][5 + ch];
    }

    result = AXFXReverbHiExpDpl2__AllocDelayLine(reverb);
    if (result == FALSE) {
        __ShutdownInline(reverb);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    AXFXReverbHiExpDpl2__BzeroDelayLines(reverb);
    result = AXFXReverbHiExpDpl2__InitParams(reverb);
    if (result == FALSE) {
        __ShutdownInline(reverb);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    reverb->active &= ~1;
    OSRestoreInterrupts(mask);
    return TRUE;
}

BOOL AXFXReverbHiExpSettingsDpl2(AXFX_REVERBHI_EXP_DPL2* reverb) {
    BOOL mask = OSDisableInterrupts();

    reverb->active |= 1;
    __ShutdownInline(reverb);

    if (!AXFXReverbHiExpInitDpl2(reverb)) {
        __ShutdownInline(reverb);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    reverb->active |= 2;
    reverb->active &= ~1;
    OSRestoreInterrupts(mask);
    return TRUE;
}

BOOL AXFXReverbHiExpSettingsUpdateDpl2(AXFX_REVERBHI_EXP_DPL2* reverb) {
    BOOL mask = OSDisableInterrupts();

    reverb->active |= 1;
    AXFXReverbHiExpDpl2__BzeroDelayLines(reverb);

    if (!AXFXReverbHiExpDpl2__InitParams(reverb)) {
        __ShutdownInline(reverb);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    reverb->active |= 2;
    reverb->active &= ~1;
    OSRestoreInterrupts(mask);
    return TRUE;
}

void AXFXReverbHiExpShutdownDpl2(AXFX_REVERBHI_EXP_DPL2* reverb) {
    BOOL mask = OSDisableInterrupts();
    reverb->active |= 1;
    AXFXReverbHiExpDpl2__FreeDelayLine(reverb);
    OSRestoreInterrupts(mask);
}

void AXFXReverbHiExpCallbackDpl2(AXFX_BUFFERUPDATE_DPL2* bufferUpdate, AXFX_REVERBHI_EXP_DPL2* reverb) {
    u32 ch, i;
    u32 samp;
    s32* input[4];
    f32 data;
    f32 output[4];
    f32* earlyLine;
    f32 earlyOut;
    f32* preDelayLine;
    f32 preDelayOut;
    f32 filterOut;
    f32* combLine;
    f32 combOutOne;
    f32* allpass;
    f32 outTmp;
    f32 allpassIn;
    f32 allpassCoef;
    f32 lpfOut;
    f32 lpfCoef1;
    f32 lpfCoef2;
    f32 fusedOut[4];
    f32 fusedGain;
    f32 crosstalkGain;
    f32 crosstalkL;
    f32 crosstalkR;
    f32 crosstalkLs;
    f32 crosstalkRs;
    s32* inBusData[4];
    s32* outBusData[4];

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
    allpassCoef = reverb->allpassCoef;
    fusedGain = reverb->fusedGain * 0.6f;
    crosstalkGain = reverb->crosstalk * 0.333333f;

    for (samp = 0; samp < 96; samp++) {
        for (ch = 0; ch < 4; ch++) {
            if (reverb->busIn != NULL) {
                data = (f32)(*(input[ch]) + *(inBusData[ch]++));
            } else {
                data = (f32)(*input[ch]);
            }

            earlyLine = reverb->earlyLine[ch];
            earlyOut = earlyLine[reverb->earlyPos[0]] * reverb->earlyCoef[0] +
                       earlyLine[reverb->earlyPos[1]] * reverb->earlyCoef[1] +
                       earlyLine[reverb->earlyPos[2]] * reverb->earlyCoef[2];

            earlyLine[reverb->earlyPos[2]] = data;

            if (reverb->preDelayLength != 0) {
                preDelayLine = reverb->preDelayLine[ch];
                preDelayOut = preDelayLine[reverb->preDelayPos];
                preDelayLine[reverb->preDelayPos] = data;
            } else {
                preDelayOut = data;
            }

            filterOut = 0.0f;
            for (i = 0; i < 3; i++) {
                combLine = reverb->combLine[ch][i];
                combOutOne = combLine[reverb->combPos[i]];
                combLine[reverb->combPos[i]] = preDelayOut + (combOutOne * reverb->combCoef[i]);
                filterOut += combOutOne;
            }

            for (i = 0; i < 2; i++) {
                allpass = reverb->allpassLine[ch][i];
                outTmp = allpass[reverb->allpassPos[i]];
                allpassIn = filterOut + outTmp * allpassCoef;
                allpass[reverb->allpassPos[i]] = allpassIn;
                filterOut = outTmp - allpassIn * allpassCoef;
            }

            lpfOut = lpfCoef1 * filterOut + lpfCoef2 * reverb->lastLpfOut[ch];
            reverb->lastLpfOut[ch] = lpfOut;
            allpass = reverb->lastAllpassLine[ch];
            outTmp = allpass[reverb->lastAllpassPos[ch]];
            allpassIn = lpfOut + outTmp * allpassCoef;
            allpass[reverb->lastAllpassPos[ch]] = allpassIn;
            fusedOut[ch] = outTmp - allpassIn * allpassCoef;
            if (++reverb->lastAllpassPos[ch] >= reverb->lastAllpassLength[ch]) {
                reverb->lastAllpassPos[ch] = 0;
            }

            fusedOut[ch] *= fusedGain;
            fusedOut[ch] += earlyOut;
        }

        crosstalkL = fusedOut[1] + fusedOut[2] + fusedOut[3];
        crosstalkR = fusedOut[0] + fusedOut[2] + fusedOut[3];
        crosstalkLs = fusedOut[0] + fusedOut[1] + fusedOut[3];
        crosstalkRs = fusedOut[0] + fusedOut[1] + fusedOut[2];

        output[0] = fusedOut[0] + crosstalkL * crosstalkGain;
        output[1] = fusedOut[1] + crosstalkR * crosstalkGain;
        output[2] = fusedOut[2] + crosstalkLs * crosstalkGain;
        output[3] = fusedOut[3] + crosstalkRs * crosstalkGain;

        *(input[0]++) = (s32)(output[0] * reverb->outGain);
        *(input[1]++) = (s32)(output[1] * reverb->outGain);
        *(input[2]++) = (s32)(output[2] * reverb->outGain);
        *(input[3]++) = (s32)(output[3] * reverb->outGain);

        if (reverb->busOut != NULL) {
            *(outBusData[0]++) = (s32)(output[0] * reverb->sendGain);
            *(outBusData[1]++) = (s32)(output[1] * reverb->sendGain);
            *(outBusData[2]++) = (s32)(output[2] * reverb->sendGain);
            *(outBusData[3]++) = (s32)(output[3] * reverb->sendGain);
        }

        for (i = 0; i < 3; i++) {
            if (++reverb->earlyPos[i] >= reverb->earlyLength) {
                reverb->earlyPos[i] = 0;
            }
        }

        if (reverb->preDelayLength != 0) {
            if (++reverb->preDelayPos >= reverb->preDelayLength) {
                reverb->preDelayPos = 0;
            }
        }

        for (i = 0; i < 3; i++) {
            if (++reverb->combPos[i] >= reverb->combLength[i]) {
                reverb->combPos[i] = 0;
            }
        }

        for (i = 0; i < 2; i++) {
            if (++reverb->allpassPos[i] >= reverb->allpassLength[i]) {
                reverb->allpassPos[i] = 0;
            }
        }
    }
}

static BOOL AXFXReverbHiExpDpl2__AllocDelayLine(AXFX_REVERBHI_EXP_DPL2* reverb) {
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

        for (i = 0; i < 3; i++) {
            reverb->combLine[ch][i] = (f32*)__AXFXAlloc(sizeof(f32) * reverb->combMaxLength[i]);
            if (reverb->combLine[ch][i] == NULL)
                return FALSE;
        }

        for (i = 0; i < 2; i++) {
            reverb->allpassLine[ch][i] = (f32*)__AXFXAlloc(sizeof(f32) * reverb->allpassMaxLength[i]);
            if (reverb->allpassLine[ch][i] == NULL)
                return FALSE;
        }

        reverb->lastAllpassLine[ch] = (f32*)__AXFXAlloc(sizeof(f32) * reverb->lastAllpassMaxLength[ch]);
        if (reverb->lastAllpassLine[ch] == NULL)
            return FALSE;
    }

    return TRUE;
}

static void AXFXReverbHiExpDpl2__BzeroDelayLines(AXFX_REVERBHI_EXP_DPL2* reverb) {
    u32 ch, i;

    for (ch = 0; ch < 4; ch++) {
        if (reverb->earlyLine[ch] != NULL) {
            memset(reverb->earlyLine[ch], 0, sizeof(f32) * reverb->earlyMaxLength);
        }

        if (reverb->preDelayLine[ch] != NULL) {
            memset(reverb->preDelayLine[ch], 0, sizeof(f32) * reverb->preDelayMaxLength);
        }

        for (i = 0; i < 3; i++) {
            if (reverb->combLine[ch][i] != NULL) {
                memset(reverb->combLine[ch][i], 0, sizeof(f32) * reverb->combMaxLength[i]);
            }
        }

        for (i = 0; i < 2; i++) {
            if (reverb->allpassLine[ch][i] != NULL) {
                memset(reverb->allpassLine[ch][i], 0, sizeof(f32) * reverb->allpassMaxLength[i]);
            }
        }

        if (reverb->lastAllpassLine[ch] != NULL) {
            memset(reverb->lastAllpassLine[ch], 0, sizeof(f32) * reverb->lastAllpassMaxLength[ch]);
        }
    }
}

static void AXFXReverbHiExpDpl2__FreeDelayLine(AXFX_REVERBHI_EXP_DPL2* reverb) {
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

        for (i = 0; i < 3; i++) {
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

        if (reverb->lastAllpassLine[ch] != NULL) {
            __AXFXFree(reverb->lastAllpassLine[ch]);
            reverb->lastAllpassLine[ch] = NULL;
        }
    }
}

static BOOL AXFXReverbHiExpDpl2__InitParams(AXFX_REVERBHI_EXP_DPL2* reverb) {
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

    if (reverb->crosstalk < 0.0f || reverb->crosstalk > 1.0f)
        return FALSE;

    if (reverb->earlyGain < 0.0f || reverb->earlyGain > 1.0f)
        return FALSE;

    if (reverb->fusedGain < 0.0f || reverb->fusedGain > 1.0f)
        return FALSE;

    if (reverb->outGain < 0.0f || reverb->outGain > 1.0f)
        return FALSE;

    if (reverb->sendGain < 0.0f || reverb->sendGain > 1.0f)
        return FALSE;

    reverb->earlyLength = AXFXReverbHiExpDpl2__EarlySizeTable[reverb->earlyMode][2];
    for (i = 0; i < 3; i++) {
        reverb->earlyPos[i] = reverb->earlyLength - AXFXReverbHiExpDpl2__EarlySizeTable[reverb->earlyMode][i];
        reverb->earlyCoef[i] = AXFXReverbHiExpDpl2__EarlyCoefTable[reverb->earlyMode][i] * reverb->earlyGain * 0.6f;
    }

    reverb->preDelayPos = 0;
    reverb->preDelayLength = (u32)(reverb->preDelayTime * (f32)32000);

    for (i = 0; i < 3; i++) {
        reverb->combPos[i] = 0;
        reverb->combLength[i] = AXFXReverbHiExpDpl2__FilterSizeTable[reverb->fusedMode][i];
        {
            f32 tmp = -3.0f * (f32)(reverb->combLength[i]) / (f32)(reverb->fusedTime * 32000);
            reverb->combCoef[i] = pow(10.0, tmp);
        }
    }

    for (i = 0; i < 2; i++) {
        reverb->allpassPos[i] = 0;
        reverb->allpassLength[i] = AXFXReverbHiExpDpl2__FilterSizeTable[reverb->fusedMode][3 + i];
    }

    for (ch = 0; ch < 4; ch++) {
        reverb->lastAllpassPos[ch] = 0;
        reverb->lastAllpassLength[ch] = AXFXReverbHiExpDpl2__FilterSizeTable[reverb->fusedMode][5 + ch];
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
