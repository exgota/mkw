#ifndef AXFX_H
#define AXFX_H

#include <cstdio>
#include "revolution.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct AXFX_BUS {
    s32* left;
    s32* right;
    s32* surround;

} AXFX_BUS;

typedef struct AXFX_BUFFERUPDATE {
    s32* left;
    s32* right;
    s32* surround;

} AXFX_BUFFERUPDATE;

typedef struct AXFX_BUS_DPL2 {
    s32* L;
    s32* R;
    s32* Ls;
    s32* Rs;
} AXFX_BUS_DPL2;

typedef struct AXFX_BUFFERUPDATE_DPL2 {
    s32* L;
    s32* R;
    s32* Ls;
    s32* Rs;
} AXFX_BUFFERUPDATE_DPL2;

typedef struct AXFX_REVERBHI_EXP_DPL2 {
    f32* earlyLine[4];
    u32 earlyPos[3];
    u32 earlyLength;
    u32 earlyMaxLength;
    f32 earlyCoef[3];

    f32* preDelayLine[4];
    u32 preDelayPos;
    u32 preDelayLength;
    u32 preDelayMaxLength;

    f32* combLine[4][3];
    u32 combPos[3];
    u32 combLength[3];
    u32 combMaxLength[3];
    f32 combCoef[3];

    f32* allpassLine[4][2];
    u32 allpassPos[2];
    u32 allpassLength[2];
    u32 allpassMaxLength[2];

    f32* lastAllpassLine[4];
    u32 lastAllpassPos[4];
    u32 lastAllpassLength[4];
    u32 lastAllpassMaxLength[4];

    f32 allpassCoef;
    f32 lastLpfOut[4];
    f32 lpfCoef;
    u32 active;
    u32 earlyMode;
    f32 preDelayTimeMax;
    f32 preDelayTime;
    u32 fusedMode;
    f32 fusedTime;
    f32 coloration;
    f32 damping;
    f32 crosstalk;
    f32 earlyGain;
    f32 fusedGain;
    AXFX_BUS_DPL2* busIn;
    AXFX_BUS_DPL2* busOut;
    f32 outGain;
    f32 sendGain;
} AXFX_REVERBHI_EXP_DPL2;

typedef struct AXFX_REVERBSTD_EXP {
    f32* earlyLine[3];
    u32 earlyPos;
    u32 earlyLength;
    u32 earlyMaxLength;
    f32 earlyCoef;

    f32* preDelayLine[3];
    u32 preDelayPos;
    u32 preDelayLength;
    u32 preDelayMaxLength;

    f32* combLine[3][2];
    u32 combPos[2];
    u32 combLength[2];
    u32 combMaxLength[2];
    f32 combCoef[2];

    f32* allpassLine[3][2];
    u32 allpassPos[2];
    u32 allpassLength[2];
    u32 allpassMaxLength[2];
    f32 allpassCoef;

    f32 lastLpfOut[3];
    f32 lpfCoef;
    u32 active;
    u32 earlyMode;
    f32 preDelayTimeMax;
    f32 preDelayTime;
    u32 fusedMode;
    f32 fusedTime;
    f32 coloration;
    f32 damping;
    f32 earlyGain;
    f32 fusedGain;
    AXFX_BUS* busIn;
    AXFX_BUS* busOut;
    f32 outGain;
    f32 sendGain;
} AXFX_REVERBSTD_EXP;

typedef struct AXFX_REVERBSTD_EXP_DPL2 {
    f32* earlyLine[4];
    u32 earlyPos;
    u32 earlyLength;
    u32 earlyMaxLength;
    f32 earlyCoef;

    f32* preDelayLine[4];
    u32 preDelayPos;
    u32 preDelayLength;
    u32 preDelayMaxLength;

    f32* combLine[4][2];
    u32 combPos[2];
    u32 combLength[2];
    u32 combMaxLength[2];
    f32 combCoef[2];

    f32* allpassLine[4][2];
    u32 allpassPos[2];
    u32 allpassLength[2];
    u32 allpassMaxLength[2];
    f32 allpassCoef;

    f32 lastLpfOut[4];
    f32 lpfCoef;
    u32 active;
    u32 earlyMode;
    f32 preDelayTimeMax;
    f32 preDelayTime;
    u32 fusedMode;
    f32 fusedTime;
    f32 coloration;
    f32 damping;
    f32 earlyGain;
    f32 fusedGain;
    AXFX_BUS_DPL2* busIn;
    AXFX_BUS_DPL2* busOut;
    f32 outGain;
    f32 sendGain;
} AXFX_REVERBSTD_EXP_DPL2;

typedef struct AXFX_DELAY_EXP {
    s32* line[3];
    u32 curPos;
    u32 length;
    u32 maxLength;
    s32 feedbackGain;
    s32 lastLpfOut[3];
    s32 lpfCoef;
    s32 outGainInt;
    s32 sendGainInt;
    u32 active;
    f32 delayMax;
    f32 delay;
    f32 feedback;
    f32 damping;
    AXFX_BUS* busIn;
    AXFX_BUS* busOut;
    f32 outGain;
    f32 sendGain;
} AXFX_DELAY_EXP;

typedef struct AXFX_DELAY_EXP_DPL2 {
    s32* line[4];
    u32 curPos;
    u32 length;
    u32 maxLength;
    s32 feedbackGain;
    s32 lastLpfOut[4];
    s32 lpfCoef;
    s32 outGainInt;
    s32 sendGainInt;
    u32 active;
    f32 delayMax;
    f32 delay;
    f32 feedback;
    f32 damping;
    AXFX_BUS_DPL2* busIn;
    AXFX_BUS_DPL2* busOut;
    f32 outGain;
    f32 sendGain;
} AXFX_DELAY_EXP_DPL2;

typedef struct AXFX_CHORUS_EXP_DELAY {
    f32* line[3];
    u32 inPos;
    u32 outPos;
    u32 lastPos;
    u32 sizeFP;
    u32 size;
} AXFX_CHORUS_EXP_DELAY;

typedef struct AXFX_CHORUS_EXP_DELAY_DPL2 {
    f32* line[4];
    u32 inPos;
    u32 outPos;
    u32 lastPos;
    u32 sizeFP;
    u32 size;
} AXFX_CHORUS_EXP_DELAY_DPL2;

typedef struct AXFX_CHORUS_EXP_LFO {
    s32* table;
    s32 phaseAdd;
    s32 stepSamp;
    s32 depthSamp;
    u32 phase;
    u32 sign;
    u32 lastNum;
    s32 lastValue;
    s32 grad;
    s32 gradFactor;
} AXFX_CHORUS_EXP_LFO;

typedef struct AXFX_CHORUS_EXP {
    AXFX_CHORUS_EXP_DELAY delay;
    AXFX_CHORUS_EXP_LFO lfo;
    f32 history[3][4];
    u32 histIndex;
    u32 active;
    f32 delayTime;
    f32 depth;
    f32 rate;
    f32 feedback;
    AXFX_BUS* busIn;
    AXFX_BUS* busOut;
    f32 outGain;
    f32 sendGain;
} AXFX_CHORUS_EXP;

typedef struct AXFX_CHORUS_EXP_DPL2 {
    AXFX_CHORUS_EXP_DELAY_DPL2 delay;
    AXFX_CHORUS_EXP_LFO lfo;
    f32 history[4][4];
    u32 histIndex;
    u32 active;
    f32 delayTime;
    f32 depth;
    f32 rate;
    f32 feedback;
    AXFX_BUS_DPL2* busIn;
    AXFX_BUS_DPL2* busOut;
    f32 outGain;
    f32 sendGain;
} AXFX_CHORUS_EXP_DPL2;

u32 AXGetMode(void);
s32* __AXFXGetLfoSinTable(void);
f32* __AXFXGetSrcCoef(u32 i);

typedef struct AXFX_REVERBHI_EXP {
    f32* earlyLine[3];   // at 0x0
    u32 earlyPos[3];     // at 0xC
    u32 earlyLength;     // at 0x18
    u32 earlyMaxLength;  // at 0x1C
    f32 earlyCoef[3];    // at 0x20

    f32* preDelayLine[3];   // at 0x2C
    u32 preDelayPos;        // at 0x38
    u32 preDelayLength;     // at 0x3C
    u32 preDelayMaxLength;  // at 0x40

    f32* combLine[3][3];   // at 0x44
    u32 combPos[3];        // at 0x68
    u32 combLength[3];     // at 0x74
    u32 combMaxLength[3];  // at 0x80
    f32 combCoef[3];       // at 0x8C

    f32* allpassLine[3][2];   // at 0x98
    u32 allpassPos[2];        // at 0xB0
    u32 allpassLength[2];     // at 0xB8
    u32 allpassMaxLength[2];  // at 0xC0

    f32* lastAllpassLine[3];      // at 0xC8
    u32 lastAllpassPos[3];        // at 0xD4
    u32 lastAllpassLength[3];     // at 0xE0
    u32 lastAllpassMaxLength[3];  // at 0xEC

    f32 allpassCoef;      // at 0xF8
    f32 lastLpfOut[3];    // at 0xFC
    f32 lpfCoef;          // at 0x108
    u32 active;           // at 0x10C
    u32 earlyMode;        // at 0x110
    f32 preDelayTimeMax;  // at 0x114
    f32 preDelayTime;     // at 0x118
    u32 fusedMode;        // at 0x11C
    f32 fusedTime;        // at 0x120
    f32 coloration;       // at 0x124
    f32 damping;          // at 0x128
    f32 crosstalk;        // at 0x12C
    f32 earlyGain;        // at 0x130
    f32 fusedGain;        // at 0x134
    AXFX_BUS* busIn;      // at 0x138
    AXFX_BUS* busOut;     // at 0x13C
    f32 outGain;          // at 0x140
    f32 sendGain;         // at 0x144
} AXFX_REVERBHI_EXP;

typedef struct AXFX_REVERBHI {
    AXFX_REVERBHI_EXP exp;  // at 0x0
    f32 coloration;         // at 0x148
    f32 mix;                // at 0x14C
    f32 time;               // at 0x150
    f32 damping;            // at 0x154
    f32 preDelay;           // at 0x158
    f32 crosstalk;          // at 0x15C
} AXFX_REVERBHI;

typedef void* (*AXFXAllocHook)(size_t size);
typedef void (*AXFXFreeHook)(void* block);

extern AXFXAllocHook __AXFXAlloc;
extern AXFXFreeHook __AXFXFree;

void AXFXSetHooks(AXFXAllocHook alloc, AXFXFreeHook free);
void AXFXGetHooks(AXFXAllocHook* alloc, AXFXFreeHook* free);

BOOL AXFXReverbHiExpInit(AXFX_REVERBHI_EXP* fx);
void AXFXReverbHiExpShutdown(AXFX_REVERBHI_EXP* fx);
void AXFXReverbHiExpCallback(AXFX_BUFFERUPDATE* update, AXFX_REVERBHI_EXP* fx);

#ifdef __cplusplus
}
#endif

#endif  // AXFX_H
