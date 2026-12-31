// Adapted from the CC0 Petari decompilation (MetroTRK targimpl.c).
// Shared declarations for the C fragments of targimpl.c; the assembly
// routines between them are not split out.
#ifndef TRK_TARGIMPL_LOCAL_H
#define TRK_TARGIMPL_LOCAL_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef unsigned long size_t;
typedef int BOOL;
typedef int DSError;
typedef struct MessageBuffer MessageBuffer;

#define INSTR_NOP 0x60000000
#define INSTR_BLR 0x4E800020

typedef struct StopInfo_PPC {
    u32 PC;
    u32 PCInstruction;
    u16 exceptionID;
} StopInfo_PPC;

typedef struct TRKExceptionStatus {
    StopInfo_PPC exceptionInfo;
    u8 inTRK;
    u8 exceptionDetected;
} TRKExceptionStatus;

typedef struct TRKStepStatus {
    BOOL active;
    int type;
    u32 count;
    u32 rangeStart;
    u32 rangeEnd;
} TRKStepStatus;

enum { DSSTEP_IntoCount = 0x00, DSSTEP_IntoRange = 0x01, DSSTEP_OverCount = 0x10 };

typedef struct TRKEvent {
    int eventType;
    u32 eventID;
    int msgBufID;
} TRKEvent;

typedef struct Default_PPC {
    u32 GPR[32];
    u32 PC;
    u32 LR;
    u32 CR;
    u32 CTR;
    u32 XER;
} Default_PPC;

typedef struct Extended1_PPC {
    u32 SR[16];
    u32 TBL;
    u32 TBU;
    u32 unk48[34];
    u32 DEC;
} Extended1_PPC;

typedef struct ProcessorState_PPC {
    Default_PPC Default;          /* 0x000 */
    u32 Float[0x108 / 4];         /* 0x094 */
    u8 pad19C[0x1A8 - 0x19C];     /* 0x19C */
    Extended1_PPC Extended1;      /* 0x1A8 */
    u8 pad27C[0x2F8 - 0x27C];     /* 0x27C */
    u32 exceptionID;              /* 0x2F8 */
} ProcessorState_PPC;

typedef struct TRKState {
    u32 gpr[32];
    u32 lr;
    u32 ctr;
    u32 xer;
    u32 msr;
    u32 dar;
    u32 dsisr;
    BOOL isStopped;       /* 0x98 */
    BOOL inputActivated;  /* 0x9C */
    void* inputPendingPtr; /* 0xA0 */
} TRKState;

typedef struct RestoreFlags_PPC {
    u8 TBR;
    u8 DEC;
} RestoreFlags_PPC;

extern ProcessorState_PPC gTRKCPUState;
extern TRKState gTRKState;
extern TRKExceptionStatus gTRKExceptionStatus;
extern TRKStepStatus lbl_802A63D4;
extern u8 gTRKRestoreFlags[9];
extern u8 lbl_802A6480[];

DSError TRKTargetAccessMemory(void* data, u32 start, size_t* length, int accessOptions, BOOL read);
DSError TRKAppendBuffer_ui32(MessageBuffer* buffer, const u32* data, int count);
DSError TRKReadBuffer_ui32(MessageBuffer* buffer, u32* data, int count);
DSError TRKAppendBuffer1_ui32(MessageBuffer* buffer, const u32 data);
DSError TRKAppendBuffer_ui8(MessageBuffer* buffer, const u8* data, int count);
void TRKConstructEvent(TRKEvent* event, int eventType);
DSError TRKPostEvent(TRKEvent* event);

static inline DSError TRKTargetReadInstruction(void* data, u32 start) {
    size_t length = 4;

    return TRKTargetAccessMemory(data, start, &length, 0, 1);
}

#endif
