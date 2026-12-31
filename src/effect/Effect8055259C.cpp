typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;

typedef int BOOL;
typedef void* OSMessage;

typedef struct OSMessageQueue {
    u64 dummy[0x20 / 8];
} OSMessageQueue;

typedef struct OSThread {
    u64 dummy[0x318 / 8];
} OSThread;

typedef struct DVDFileInfo {
    u8 dummy[0x3C];
} DVDFileInfo;

typedef struct THPHeader {
    char magic[4];
    u32 version;
    u32 bufSize;
    u32 audioMaxSamples;
    f32 frameRate;
    u32 numFrames;
    u32 firstFrameSize;
    u32 movieDataSize;
    u32 compInfoDataOffsets;
    u32 offsetDataOffsets;
    u32 movieDataOffsets;
    u32 finalFrameDataOffsets;
} THPHeader;

typedef struct THPPlayer {
    DVDFileInfo fileInfo;
    THPHeader header;
    u32 numComponents;
    u8 components[16];
    u8 pad80[0x1C];
    void* thpWork;
    BOOL open;
    u8 state;
    u8 internalState;
    u8 playFlag;
    u8 audioExist;
    s32 dvdError;
    s32 videoError;
    BOOL onMemory;
    u8* movieData;
    s32 initOffset;
    s32 initReadSize;
    s32 initReadFrame;
} THPPlayer;

typedef struct THPReadBuffer {
    u8* ptr;
    u32 frameNumber;
} THPReadBuffer;

extern "C" {
extern THPPlayer sTHPPlayer;

BOOL lbl_1_bss_19D8;
OSMessageQueue lbl_1_bss_19E0;
OSMessageQueue lbl_1_bss_1A00;
OSMessageQueue lbl_1_bss_1A20;
OSMessage FreeReadBufferMessage[10];
OSMessage ReadedBufferMessage[10];
OSMessage ReadedBufferMessage2[10];
OSThread lbl_1_bss_1AB8;
u8 ReadThreadStack[0x1000];

BOOL OSCreateThread(OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize, s32 priority, u16 attr);
void OSInitMessageQueue(OSMessageQueue* mq, OSMessage* msgArray, s32 msgCount);
s32 OSResumeThread(OSThread* thread);
void OSCancelThread(OSThread* thread);
BOOL OSReceiveMessage(OSMessageQueue* mq, OSMessage* msg, s32 flags);
BOOL OSSendMessage(OSMessageQueue* mq, OSMessage msg, s32 flags);
s32 OSSuspendThread(OSThread* thread);
s32 DVDReadPrio(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, s32 prio);
void THP_prepareReady(BOOL);
void* THP_reader(void* arg);

BOOL THP_createReadThread(s32 priority) {
    if (!OSCreateThread(&lbl_1_bss_1AB8, THP_reader, 0, ReadThreadStack + 0x1000, 0x1000, priority, 1)) {
        return 0;
    }

    OSInitMessageQueue(&lbl_1_bss_19E0, FreeReadBufferMessage, 10);
    OSInitMessageQueue(&lbl_1_bss_1A00, ReadedBufferMessage, 10);
    OSInitMessageQueue(&lbl_1_bss_1A20, ReadedBufferMessage2, 10);
    lbl_1_bss_19D8 = 1;
    return 1;
}

void fn_1_42288(void) {
    if (lbl_1_bss_19D8) {
        OSResumeThread(&lbl_1_bss_1AB8);
    }
}

void THP_readThreadCancel(void) {
    if (lbl_1_bss_19D8) {
        OSCancelThread(&lbl_1_bss_1AB8);
        lbl_1_bss_19D8 = 0;
    }
}

static inline OSMessage PopFreeReadBufferInline(void) {
    OSMessage msg;
    OSReceiveMessage(&lbl_1_bss_19E0, &msg, 1);
    return msg;
}

static inline void PushReadedBufferInline(OSMessage msg) {
    OSSendMessage(&lbl_1_bss_1A00, msg, 1);
}

void* THP_reader(void* arg) {
    THPReadBuffer* buf;
    s32 offset;
    s32 size;
    s32 status;
    s32 curFrame;
    s32 initReadFrame;

    offset = sTHPPlayer.initOffset;
    size = sTHPPlayer.initReadSize;
    curFrame = 0;

    while (1) {
        buf = (THPReadBuffer*)PopFreeReadBufferInline();
        status = DVDReadPrio(&sTHPPlayer.fileInfo, buf->ptr, size, offset, 2);

        if (status != size) {
            if (status == -1) {
                sTHPPlayer.dvdError = -1;
            }
            if (curFrame == 0) {
                THP_prepareReady(0);
            }
            OSSuspendThread(&lbl_1_bss_1AB8);
        }

        buf->frameNumber = curFrame;
        PushReadedBufferInline(buf);

        offset += size;
        size = *(s32*)buf->ptr;

        initReadFrame = (u32)(curFrame + sTHPPlayer.initReadFrame) % sTHPPlayer.header.numFrames;
        if ((u32)initReadFrame == sTHPPlayer.header.numFrames - 1) {
            if (sTHPPlayer.playFlag & 1) {
                offset = sTHPPlayer.header.movieDataOffsets;
            } else {
                OSSuspendThread(&lbl_1_bss_1AB8);
            }
        }

        curFrame++;
    }
}

void* THP_popReadedBuffer(void) {
    OSMessage msg;
    OSReceiveMessage(&lbl_1_bss_1A00, &msg, 1);
    return msg;
}

BOOL THP_popReadedBuffer2_805527C8(OSMessage msg) {
    return OSSendMessage(&lbl_1_bss_1A00, msg, 1);
}
}
