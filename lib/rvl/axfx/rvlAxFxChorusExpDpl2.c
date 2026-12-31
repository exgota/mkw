// Adapted from ogws (CC0-1.0) - include/revolution/AXFX/AXFXChorusExp.h
#include "revolution/axfx.h"
#include <mem.h>

static BOOL __AllocDelayLine(AXFX_CHORUS_EXP_DPL2* chorus);
static void __FreeDelayLine(AXFX_CHORUS_EXP_DPL2* chorus);
static BOOL __InitDelayLine(AXFX_CHORUS_EXP_DPL2* chorus);
static BOOL __InitLfo(AXFX_CHORUS_EXP_DPL2* chorus);
static void __UpdateLfo(s32* out, AXFX_CHORUS_EXP_LFO* lfo);

u32 AXFXChorusExpGetMemSizeDpl2(AXFX_CHORUS_EXP_DPL2* chorus) {
#pragma unused(chorus)
    return 3200 * 4 * sizeof(f32);
}

static inline void __ShutdownInline(AXFX_CHORUS_EXP_DPL2* chorus) {
    BOOL mask = OSDisableInterrupts();
    chorus->active |= 1;
    __FreeDelayLine(chorus);
    OSRestoreInterrupts(mask);
}

BOOL AXFXChorusExpInitDpl2(AXFX_CHORUS_EXP_DPL2* chorus) {
    BOOL mask = OSDisableInterrupts();

    if (AXGetMode() != 2) {
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    chorus->active |= 1;
    chorus->delay.size = 3200;

    if (!__AllocDelayLine(chorus)) {
        __ShutdownInline(chorus);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    if (!__InitDelayLine(chorus)) {
        __ShutdownInline(chorus);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    if (!__InitLfo(chorus)) {
        __ShutdownInline(chorus);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    chorus->active &= ~1;
    OSRestoreInterrupts(mask);
    return TRUE;
}

BOOL AXFXChorusExpSettingsDpl2(AXFX_CHORUS_EXP_DPL2* chorus) {
    BOOL result;
    BOOL mask = OSDisableInterrupts();

    chorus->active |= 1;

    if (!__InitDelayLine(chorus)) {
        __ShutdownInline(chorus);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    result = __InitLfo(chorus);
    if (!result) {
        __ShutdownInline(chorus);
        OSRestoreInterrupts(mask);
        return FALSE;
    }

    chorus->active |= 2;
    chorus->active &= ~1;
    OSRestoreInterrupts(mask);
    return result;
}

void AXFXChorusExpShutdownDpl2(AXFX_CHORUS_EXP_DPL2* chorus) {
    BOOL mask = OSDisableInterrupts();
    chorus->active |= 1;
    __FreeDelayLine(chorus);
    OSRestoreInterrupts(mask);
}

void AXFXChorusExpCallbackDpl2(AXFX_BUFFERUPDATE_DPL2* bufferUpdate, AXFX_CHORUS_EXP_DPL2* chorus) {
    u32 samp;
    u32 histIndex;
    u32 ch;
    s32* input[4];
    s32* inBusData[4];
    s32* outBusData[4];
    s32 lfoOut[96];
    s32 outPos;
    s32 diff;
    u32 intPart;
    u32 fracPart;
    u32 readIdx;
    f32* coef;
    f32 out;
    f32 data;

    if (chorus->active != 0) {
        chorus->active &= ~2;
        return;
    }

    input[0] = bufferUpdate->L;
    input[1] = bufferUpdate->R;
    input[2] = bufferUpdate->Ls;
    input[3] = bufferUpdate->Rs;

    if (chorus->busIn != NULL) {
        inBusData[0] = chorus->busIn->L;
        inBusData[1] = chorus->busIn->R;
        inBusData[2] = chorus->busIn->Ls;
        inBusData[3] = chorus->busIn->Rs;
    }

    if (chorus->busOut != NULL) {
        outBusData[0] = chorus->busOut->L;
        outBusData[1] = chorus->busOut->R;
        outBusData[2] = chorus->busOut->Ls;
        outBusData[3] = chorus->busOut->Rs;
    }

    __UpdateLfo(lfoOut, &chorus->lfo);

    for (samp = 0; samp < 96; samp++) {
        outPos = (s32)chorus->delay.outPos + lfoOut[samp];
        if (outPos >= (s32)chorus->delay.sizeFP) {
            outPos -= (s32)chorus->delay.sizeFP;
        } else if (outPos < 0) {
            outPos += (s32)chorus->delay.sizeFP;
        }

        diff = outPos - (s32)chorus->delay.lastPos;
        if (diff < 0) {
            diff += (s32)chorus->delay.sizeFP;
        }

        intPart = (u32)diff >> 16;
        fracPart = (u32)diff & 0xFFFF;
        readIdx = chorus->delay.lastPos >> 16;
        histIndex = chorus->histIndex;

        while (intPart != 0) {
            chorus->history[0][histIndex] = chorus->delay.line[0][readIdx];
            chorus->history[1][histIndex] = chorus->delay.line[1][readIdx];
            chorus->history[2][histIndex] = chorus->delay.line[2][readIdx];
            chorus->history[3][histIndex] = chorus->delay.line[3][readIdx];

            intPart--;
            histIndex++;
            histIndex &= 3;
            readIdx++;
            if (readIdx >= chorus->delay.size) {
                readIdx = 0;
            }
        }

        chorus->delay.lastPos = (u32)outPos & 0xFFFF0000;
        coef = __AXFXGetSrcCoef((fracPart >> 9) & 0x7F);

        for (ch = 0; ch < 4; ch++) {
            out = 0.0f;
            out += coef[0] * chorus->history[ch][histIndex];
            histIndex++;
            histIndex &= 3;
            out += coef[1] * chorus->history[ch][histIndex];
            histIndex++;
            histIndex &= 3;
            out += coef[2] * chorus->history[ch][histIndex];
            histIndex++;
            histIndex &= 3;
            out += coef[3] * chorus->history[ch][histIndex];
            histIndex++;
            histIndex &= 3;

            if (chorus->busIn != NULL) {
                data = (f32)(*(input[ch]) + *(inBusData[ch]++));
            } else {
                data = (f32)(*(input[ch]));
            }

            chorus->delay.line[ch][chorus->delay.inPos] = data + out * chorus->feedback;
            *(input[ch]++) = (s32)(out * chorus->outGain);

            if (chorus->busOut != NULL) {
                *(outBusData[ch]++) = (s32)(out * chorus->sendGain);
            }
        }

        chorus->histIndex = histIndex;

        if (++chorus->delay.inPos >= chorus->delay.size) {
            chorus->delay.inPos = 0;
        }

        chorus->delay.outPos += 0x10000;
        if (chorus->delay.outPos >= chorus->delay.sizeFP) {
            chorus->delay.outPos = 0;
        }
    }
}

static BOOL __AllocDelayLine(AXFX_CHORUS_EXP_DPL2* chorus) {
    u32 ch;

    for (ch = 0; ch < 4; ch++) {
        chorus->delay.line[ch] = (f32*)__AXFXAlloc(sizeof(f32) * chorus->delay.size);
        if (chorus->delay.line[ch] == NULL) {
            return FALSE;
        }
    }

    return TRUE;
}

static void __FreeDelayLine(AXFX_CHORUS_EXP_DPL2* chorus) {
    u32 ch;

    for (ch = 0; ch < 4; ch++) {
        if (chorus->delay.line[ch] != NULL) {
            __AXFXFree(chorus->delay.line[ch]);
        }
        chorus->delay.line[ch] = NULL;
    }
}

static BOOL __InitDelayLine(AXFX_CHORUS_EXP_DPL2* chorus) {
    u32 ch;
    u32 out;

    for (ch = 0; ch < 4; ch++) {
        if (chorus->delay.line[ch] == NULL) {
            return FALSE;
        }
        memset(chorus->delay.line[ch], 0, sizeof(f32) * chorus->delay.size);
    }

    chorus->delay.inPos = 0;
    out = (u32)(chorus->delayTime * 32.0f);
    out = chorus->delay.size - out;
    chorus->delay.sizeFP = chorus->delay.size << 16;
    chorus->delay.outPos = out << 16;
    chorus->delay.lastPos = out << 16;

    return TRUE;
}

static BOOL __InitLfo(AXFX_CHORUS_EXP_DPL2* chorus) {
    u32 ch, i;
    f32 delaySamp;
    f32 depthSamp;
    f32 stepSamp;

    if (chorus->delayTime < 0.1f || chorus->delayTime > 50.0f) {
        return FALSE;
    }

    if (chorus->depth < 0.0f || chorus->depth > 1.0f) {
        return FALSE;
    }

    if (chorus->rate < 0.1f || chorus->rate > 2.0f) {
        return FALSE;
    }

    if (chorus->feedback < 0.0f || chorus->feedback >= 1.0f) {
        return FALSE;
    }

    if (chorus->outGain < 0.0f || chorus->outGain > 1.0f) {
        return FALSE;
    }

    if (chorus->sendGain < 0.0f || chorus->sendGain > 1.0f) {
        return FALSE;
    }

    chorus->lfo.table = __AXFXGetLfoSinTable();

    delaySamp = chorus->delayTime * 32.0f;
    depthSamp = delaySamp * chorus->depth;
    if (depthSamp >= delaySamp) {
        depthSamp -= 1.0f;
        if (depthSamp < 0.0f) {
            depthSamp = 0.0f;
        }
    }

    {
        f32 phaseAdd;
        f32 gf;
        chorus->lfo.depthSamp = (s32)(depthSamp * 65536.0f);
        phaseAdd = 256.0f * chorus->rate / 32000.0f;
        stepSamp = (32000.0f / chorus->rate) / 256.0f;
        gf = depthSamp / stepSamp;
        chorus->lfo.phaseAdd = (s32)(phaseAdd * 65536.0f);
        chorus->lfo.stepSamp = (s32)(stepSamp * 65536.0f);
        chorus->lfo.phase = 0;
        chorus->lfo.sign = 0;
        chorus->lfo.lastNum = (u32)-1;
        chorus->lfo.lastValue = 0;
        chorus->lfo.grad = 0;
        chorus->lfo.gradFactor = (s32)(gf * 65536.0f);
    }

    for (ch = 0; ch < 4; ch++) {
        for (i = 0; i < 4; i++) {
            chorus->history[ch][i] = 0.0f;
        }
    }

    chorus->histIndex = 0;
    return TRUE;
}

static void __UpdateLfo(s32* out, AXFX_CHORUS_EXP_LFO* lfo) {
    u32 i;
    u32 num;
    s32 cur;
    s32 next;
    s32 diff;
    s64 val;
    s64 grad;

    for (i = 0; i < 96; i++) {
        num = lfo->phase & 0xFFFF0000;
        if (num != lfo->lastNum) {
            lfo->lastNum = num;
            num >>= 16;
            cur = lfo->table[num];
            next = lfo->table[(num + 1) & 0x7F];
            diff = next - cur;
            grad = (s64)diff;
            grad = (grad * (s64)lfo->gradFactor) >> 24;
            val = ((s64)cur * (s64)lfo->depthSamp) >> 24;
            lfo->grad = (s32)grad;
        } else {
            val = lfo->lastValue + lfo->grad;
        }

        lfo->lastValue = (s32)val;
        if (lfo->sign >= 1) {
            val = -val;
        }

        lfo->phase += lfo->phaseAdd;
        if (lfo->phase & 0xFF800000) {
            lfo->phase &= 0x007FFFFF;
            lfo->sign ^= 1;
        }

        out[i] = (s32)val;
    }
}
