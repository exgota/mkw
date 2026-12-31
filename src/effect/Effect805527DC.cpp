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
    u8 padC4[0xD8 - 0xC4];
    s32 decodedFrameCount;
    u8 padDC[0xF0 - 0xDC];
    s32 audioFrameCount;
} THPPlayer;

typedef struct THPReadBuffer {
    u8* ptr;
    u32 frameNumber;
} THPReadBuffer;

typedef struct THPTextureSet {
    u8* y;
    u8* u;
    u8* v;
    u32 frameNumber;
} THPTextureSet;

extern "C" {
extern THPPlayer sTHPPlayer;
extern OSMessageQueue lbl_1_bss_19E0;
extern OSMessageQueue lbl_1_bss_1A20;

BOOL lbl_1_bss_2DD0;
OSThread lbl_1_bss_2DD8;
u8 VideoDecodeThreadStack[0x1000];
OSMessageQueue lbl_1_bss_40F0;
OSMessageQueue lbl_1_bss_4110;
OSMessage FreeTextureSetMessage[3];
OSMessage DecodedTextureSetMessage[3];
BOOL First;

BOOL OSReceiveMessage(OSMessageQueue* mq, OSMessage* msg, s32 flags);
BOOL OSSendMessage(OSMessageQueue* mq, OSMessage msg, s32 flags);
BOOL OSCreateThread(OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize, s32 priority, u16 attr);
void OSInitMessageQueue(OSMessageQueue* mq, OSMessage* msgArray, s32 msgCount);
s32 OSResumeThread(OSThread* thread);
void OSCancelThread(OSThread* thread);
s32 OSSuspendThread(OSThread* thread);
s32 THPVideoDecode(void* file, void* tileY, void* tileU, void* tileV, void* work);
void THP_prepareReady(BOOL);
void* THP_popReadedBuffer(void);
void* THP_videoDecoder(void* arg);
void* THP_videoDecoderOnMemory(void* arg);
s32 THP_videoDecode(THPReadBuffer* readBuffer);

void* THP_popFreeReadBuffer(void) {
    OSMessage msg;
    OSReceiveMessage(&lbl_1_bss_19E0, &msg, 1);
    return msg;
}

#pragma push
#pragma dont_inline on
BOOL THP_pushFreeReadBuffer(OSMessage msg) {
    return OSSendMessage(&lbl_1_bss_19E0, msg, 1);
}

void* THP_popReadedBuffer2_80552824(void) {
    OSMessage msg;
    OSReceiveMessage(&lbl_1_bss_1A20, &msg, 1);
    return msg;
}
#pragma pop

BOOL THP_pushReadedBuffer2(OSMessage msg) {
    return OSSendMessage(&lbl_1_bss_1A20, msg, 1);
}

BOOL THP_createVideoDecodeThread(s32 priority, void* param) {
    if (param) {
        if (!OSCreateThread(&lbl_1_bss_2DD8, THP_videoDecoderOnMemory, param, VideoDecodeThreadStack + 0x1000, 0x1000, priority, 1)) {
            return 0;
        }
    } else {
        if (!OSCreateThread(&lbl_1_bss_2DD8, THP_videoDecoder, 0, VideoDecodeThreadStack + 0x1000, 0x1000, priority, 1)) {
            return 0;
        }
    }

    OSInitMessageQueue(&lbl_1_bss_40F0, FreeTextureSetMessage, 3);
    OSInitMessageQueue(&lbl_1_bss_4110, DecodedTextureSetMessage, 3);
    lbl_1_bss_2DD0 = 1;
    First = 1;
    return 1;
}

void fn_1_4258C(void) {
    if (lbl_1_bss_2DD0) {
        OSResumeThread(&lbl_1_bss_2DD8);
    }
}

void THP_videoDecodeThreadCancel(void) {
    if (lbl_1_bss_2DD0) {
        OSCancelThread(&lbl_1_bss_2DD8);
        lbl_1_bss_2DD0 = 0;
    }
}

void* THP_videoDecoder(void* arg) {
    s32 decodedFrame;
    THPReadBuffer* buf;

    decodedFrame = 0;

    while (1) {
        if (sTHPPlayer.audioExist) {
            while (decodedFrame != 0) {
                buf = (THPReadBuffer*)THP_popReadedBuffer2_80552824();
                u32 frameIndex = (buf->frameNumber + sTHPPlayer.initReadFrame) % sTHPPlayer.header.numFrames;
                if (frameIndex == sTHPPlayer.header.numFrames - 1) {
                    if (!(sTHPPlayer.playFlag & 1)) {
                        THP_videoDecode(buf);
                    }
                }
                THP_pushFreeReadBuffer(buf);
                decodedFrame--;
                sTHPPlayer.decodedFrameCount++;
            }
        }

        if (sTHPPlayer.audioExist) {
            buf = (THPReadBuffer*)THP_popReadedBuffer2_80552824();
        } else {
            buf = (THPReadBuffer*)THP_popReadedBuffer();
        }

        decodedFrame = THP_videoDecode(buf);
        THP_pushFreeReadBuffer(buf);
    }
}

void* THP_videoDecoderOnMemory(void* arg) {
    THPPlayer* player;
    THPReadBuffer readBuffer;
    s32 frameSize;
    s32 decodedFrame;
    s32 skipCount;
    s32 nextSize;

    player = &sTHPPlayer;
    decodedFrame = 0;
    skipCount = 0;
    readBuffer.ptr = (u8*)arg;
    frameSize = player->initReadSize;

    while (1) {
        if (player->audioExist) {
            while (skipCount != 0) {
                skipCount--;
                player->decodedFrameCount++;
                u32 frameIndex = ((u32)decodedFrame + player->initReadFrame) % player->header.numFrames;
                if (frameIndex == player->header.numFrames - 1) {
                    if (!(player->playFlag & 1)) {
                        break;
                    }
                    frameSize = *(s32*)readBuffer.ptr;
                    readBuffer.ptr = player->movieData;
                } else {
                    nextSize = *(s32*)readBuffer.ptr;
                    readBuffer.ptr += frameSize;
                    frameSize = nextSize;
                }
                decodedFrame++;
            }
        }

        readBuffer.frameNumber = decodedFrame;
        skipCount = THP_videoDecode(&readBuffer);

        u32 frameIndex = ((u32)decodedFrame + player->initReadFrame) % player->header.numFrames;
        if (frameIndex == player->header.numFrames - 1) {
            if (player->playFlag & 1) {
                frameSize = *(s32*)readBuffer.ptr;
                readBuffer.ptr = player->movieData;
            } else {
                OSSuspendThread(&lbl_1_bss_2DD8);
            }
        } else {
            nextSize = *(s32*)readBuffer.ptr;
            readBuffer.ptr += frameSize;
            frameSize = nextSize;
        }

        decodedFrame++;
    }
}

s32 THP_videoDecode(THPReadBuffer* readBuffer) {
    s32 skip;
    u8* component;
    THPTextureSet* textureSet;
    u32 i;
    u32* offsets;
    u8* data;
    THPReadBuffer* buffer;
    OSMessage msg;
    s32 error;
    s32 zero;
    s32 count;
    s32 next;

    buffer = readBuffer;
    skip = 0;
    zero = 0;
    data = buffer->ptr + sTHPPlayer.numComponents * 4 + 8;
    offsets = (u32*)(buffer->ptr + 8);

    OSReceiveMessage(&lbl_1_bss_40F0, &msg, 1);
    textureSet = (THPTextureSet*)msg;
    component = (u8*)&sTHPPlayer;
    i = 0;

    while (i < sTHPPlayer.numComponents) {
        if (component[0x70] == 0) {
            error = THPVideoDecode(data, textureSet->y, textureSet->u, textureSet->v, sTHPPlayer.thpWork);
            sTHPPlayer.videoError = error;
            if (error) {
                if (First) {
                    THP_prepareReady(0);
                    First = zero;
                }
                OSSuspendThread(&lbl_1_bss_2DD8);
            }

            textureSet->frameNumber = buffer->frameNumber;
            OSSendMessage(&lbl_1_bss_4110, textureSet, 1);

            count = sTHPPlayer.decodedFrameCount;
            next = sTHPPlayer.audioFrameCount + 1;
            skip = (count < next) ? (next - count) : 0;
            sTHPPlayer.decodedFrameCount = count + 1;
        }

        data += *offsets;
        offsets++;
        component++;
        i++;
    }

    if (First) {
        THP_prepareReady(1);
        First = 0;
    }

    return skip;
}

void* THP_popFreeTextureSet(void) {
    OSMessage msg;
    OSReceiveMessage(&lbl_1_bss_40F0, &msg, 1);
    return msg;
}

void THP_pushFreeTextureSet(OSMessage msg) {
    OSSendMessage(&lbl_1_bss_40F0, msg, 0);
}

void* THP_popDecodedTextureSet(s32 flags) {
    OSMessage msg;
    if (OSReceiveMessage(&lbl_1_bss_4110, &msg, flags) == 1) {
        return msg;
    }
    return 0;
}

void THP_pushDecodedTextureSet(OSMessage msg) {
    OSSendMessage(&lbl_1_bss_4110, msg, 1);
}
}
