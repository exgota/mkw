// Unified THPPlayer.c (merged Effect80550AA8 [THPPlayerInit..], Effect80550CC0,
// Effect80551378, Effect80551C04, Effect80551E24).
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;

typedef int BOOL;
typedef void* OSMessage;

typedef struct OSMessageQueue {
    u8 dummy[0x20];
} OSMessageQueue;

typedef struct DVDFileInfo {
    u8 dummy[0x3C];
} DVDFileInfo;

typedef void (*VIRetraceCallback)(u32);
typedef void (*AIDCallback)(void);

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

typedef struct THPFrameCompInfo {
    u32 numComponents;
    u8 frameComp[16];
} THPFrameCompInfo;

typedef struct THPVideoInfo {
    u32 xSize;
    u32 ySize;
    u32 videoType;
} THPVideoInfo;

typedef struct THPAudioInfo {
    u32 sndChannels;
    u32 sndFrequency;
    u32 sndNumSamples;
    u32 sndNumTracks;
} THPAudioInfo;

typedef struct THPReadBuffer {
    u8* ptr;
    s32 frameNumber;
    s32 isValid;
} THPReadBuffer;

typedef struct THPTextureSet {
    u8* ytexture;
    u8* utexture;
    u8* vtexture;
    s32 frameNumber;
} THPTextureSet;

typedef struct THPAudioBuffer {
    s16* buffer;
    s16* curPtr;
    u32 validSample;
} THPAudioBuffer;

typedef struct THPActivePlayer {
    DVDFileInfo fileInfo;
    THPHeader header;
    THPFrameCompInfo compInfo;
    THPVideoInfo videoInfo;
    THPAudioInfo audioInfo;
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
    u32 padC4;
    s64 retraceCount;
    s32 prevCount;
    s32 curCount;
    s32 videoDecodeCount;
    f32 curVolume;
    f32 targetVolume;
    f32 deltaVolume;
    s32 rampCount;
    s32 curAudioTrack;
    s32 curVideoNumber;
    s32 curAudioNumber;
    THPTextureSet* dispTextureSet;
    THPAudioBuffer* playAudioBuffer;
    THPReadBuffer readBuffer[10];
    THPTextureSet textureSet[3];
    THPAudioBuffer audioBuffer[6];
} THPActivePlayer;

#define ALIGN32(x) (((u32)(x) + 31) & ~31)

extern "C" {

// .data (0x808B4008..0x808B4108)
u16 lbl_1_data_1438[128] = {
    0x0000, 0x0002, 0x0008, 0x0012, 0x0020, 0x0032, 0x0049, 0x0063,
    0x0082, 0x00A4, 0x00CB, 0x00F5, 0x0124, 0x0157, 0x018E, 0x01C9,
    0x0208, 0x024B, 0x0292, 0x02DD, 0x032C, 0x037F, 0x03D7, 0x0432,
    0x0492, 0x04F5, 0x055D, 0x05C9, 0x0638, 0x06AC, 0x0724, 0x07A0,
    0x0820, 0x08A4, 0x092C, 0x09B8, 0x0A48, 0x0ADD, 0x0B75, 0x0C12,
    0x0CB2, 0x0D57, 0x0DFF, 0x0EAC, 0x0F5D, 0x1012, 0x10CA, 0x1187,
    0x1248, 0x130D, 0x13D7, 0x14A4, 0x1575, 0x164A, 0x1724, 0x1801,
    0x18E3, 0x19C8, 0x1AB2, 0x1BA0, 0x1C91, 0x1D87, 0x1E81, 0x1F7F,
    0x2081, 0x2187, 0x2291, 0x239F, 0x24B2, 0x25C8, 0x26E2, 0x2801,
    0x2923, 0x2A4A, 0x2B75, 0x2CA3, 0x2DD6, 0x2F0D, 0x3048, 0x3187,
    0x32CA, 0x3411, 0x355C, 0x36AB, 0x37FF, 0x3956, 0x3AB1, 0x3C11,
    0x3D74, 0x3EDC, 0x4048, 0x41B7, 0x432B, 0x44A3, 0x461F, 0x479F,
    0x4923, 0x4AAB, 0x4C37, 0x4DC7, 0x4F5C, 0x50F4, 0x5290, 0x5431,
    0x55D6, 0x577E, 0x592B, 0x5ADC, 0x5C90, 0x5E49, 0x6006, 0x61C7,
    0x638C, 0x6555, 0x6722, 0x68F4, 0x6AC9, 0x6CA2, 0x6E80, 0x7061,
    0x7247, 0x7430, 0x761E, 0x7810, 0x7A06, 0x7C00, 0x7DFE, 0x8000,
};

// .bss (0x809BEB00..0x809BF0B8)
THPActivePlayer sTHPPlayer;
static BOOL Initialized;
static s32 WorkBuffer[0x10] __attribute__((aligned(32)));
static OSMessageQueue PrepareReadyQueue;
static OSMessageQueue UsedTextureSetQueue;
static OSMessage PrepareReadyMessage;
static OSMessage UsedTextureSetMessage[3];
static VIRetraceCallback OldVIPostCallback;
static s16 SoundBuffer[2][0xC0] __attribute__((aligned(32)));
static s32 SoundBufferIndex;
static AIDCallback OldAIDCallback;
static s16* LastAudioBuffer;
static s16* CurAudioBuffer;
static s32 AudioSystem;

// External functions
void* memset(void* dst, int c, u32 n);
void* memcpy(void* dst, const void* src, u32 n);
int strcmp(const char* a, const char* b);
void LCEnable(void);
void LCDisable(void);
void OSInitMessageQueue(OSMessageQueue* mq, OSMessage* msgArray, s32 msgCount);
BOOL OSReceiveMessage(OSMessageQueue* mq, OSMessage* msg, s32 flags);
BOOL OSSendMessage(OSMessageQueue* mq, OSMessage msg, s32 flags);
BOOL OSDisableInterrupts(void);
BOOL OSEnableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
BOOL THPInit(void);
AIDCallback AIRegisterDMACallback(AIDCallback cb);
void AIInitDMA(u32 startAddr, u32 length);
void AIStartDMA(void);
u32 AIGetDMAStartAddr(void);
u32 AIGetDSPSampleRate(void);
void DCFlushRange(void* addr, u32 nBytes);
void DCInvalidateRange(void* addr, u32 nBytes);
BOOL DVDOpen(const char* fileName, DVDFileInfo* fileInfo);
BOOL DVDClose(DVDFileInfo* fileInfo);
BOOL DVDCancel(DVDFileInfo* fileInfo);
s32 DVDReadPrio(DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, s32 prio);
VIRetraceCallback VISetPostRetraceCallback(VIRetraceCallback callback);
u32 VIGetNextField(void);
u32 VIGetTvFormat(void);
void GXDrawDone(void);
u8 SCGetSoundMode(void);
void THP_readThreadCancel(void);
void THP_videoDecodeThreadCancel(void);
void THP_audioDecodeThreadCancel(void);
BOOL THP_createVideoDecodeThread(s32 prio, u8* ptr);
BOOL THP_createAudioDecodeThread(s32 prio, u8* ptr);
BOOL THP_createReadThread(s32 prio);
void fn_1_4258C(void);
void fn_1_404CC(void);
void fn_1_42288(void);
void THP_pushFreeReadBuffer(THPReadBuffer* buf);
void THP_pushFreeTextureSet(THPTextureSet* tex);
void THP_pushFreeAudioBuffer(THPAudioBuffer* buf);
THPAudioBuffer* THP_popDecodedAudioBuffer(s32 flag);
THPTextureSet* THP_popDecodedTextureSet(s32 flag);

// Intra-TU forward declarations
void THP_initAllMessageQueue(void);
void THP_playControl(u32 retraceCount);
BOOL THP_properTimingForGettingNextFrame(void);
void THP_audioMixCallback(void);
void THP_mixAudio(s16* destination, s16* source, u32 sample);

#define AP sTHPPlayer

// 0x80550b48
BOOL THPPlayerInit(s32 audioSystem) {
    BOOL old;

    memset(&AP, 0, sizeof(THPActivePlayer));
    LCEnable();
    OSInitMessageQueue(&UsedTextureSetQueue, UsedTextureSetMessage, 3);
    if (THPInit() == 0) {
        return 0;
    }

    old = OSDisableInterrupts();
    AudioSystem = audioSystem;
    SoundBufferIndex = 0;
    LastAudioBuffer = 0;
    CurAudioBuffer = 0;
    OldAIDCallback = AIRegisterDMACallback(THP_audioMixCallback);
    if (OldAIDCallback == 0 && AudioSystem != 0) {
        AIRegisterDMACallback(0);
        OSRestoreInterrupts(old);
        return 0;
    }
    OSRestoreInterrupts(old);

    if (AudioSystem == 0) {
        memset(SoundBuffer, 0, sizeof(SoundBuffer));
        DCFlushRange(SoundBuffer, sizeof(SoundBuffer));
        AIInitDMA((u32)SoundBuffer[SoundBufferIndex], 0x180);
        AIStartDMA();
    }

    Initialized = 1;
    return 1;
}

// 0x80550c68
void THPPlayerQuit(void) {
    BOOL old;

    LCDisable();
    old = OSDisableInterrupts();
    if (OldAIDCallback) {
        AIRegisterDMACallback(OldAIDCallback);
    }
    OSRestoreInterrupts(old);
    Initialized = 0;
}

// 0x80550cc0
BOOL THPPlayerOpen(const char* fileName, BOOL onMemory) {
    s32 offset;
    u32 i;

    if (Initialized == 0) {
        return 0;
    }
    if (AP.open) {
        return 0;
    }

    memset(&AP.videoInfo, 0, sizeof(THPVideoInfo));
    memset(&AP.audioInfo, 0, sizeof(THPAudioInfo));

    if (DVDOpen(fileName, &AP.fileInfo) == 0) {
        return 0;
    }
    if (DVDReadPrio(&AP.fileInfo, WorkBuffer, 0x40, 0, 2) < 0) {
        DVDClose(&AP.fileInfo);
        return 0;
    }
    memcpy(&AP.header, WorkBuffer, sizeof(THPHeader));

    if (strcmp(AP.header.magic, "THP") != 0) {
        DVDClose(&AP.fileInfo);
        return 0;
    }
    if (AP.header.version != 0x11000) {
        DVDClose(&AP.fileInfo);
        return 0;
    }

    offset = AP.header.compInfoDataOffsets;
    if (DVDReadPrio(&AP.fileInfo, WorkBuffer, 0x20, offset, 2) < 0) {
        DVDClose(&AP.fileInfo);
        return 0;
    }
    memcpy(&AP.compInfo, WorkBuffer, sizeof(THPFrameCompInfo));

    AP.audioExist = 0;
    offset += sizeof(THPFrameCompInfo);
    for (i = 0; i < AP.compInfo.numComponents; i++) {
        switch (AP.compInfo.frameComp[i]) {
        case 0:
            if (DVDReadPrio(&AP.fileInfo, WorkBuffer, 0x20, offset, 2) < 0) {
                DVDClose(&AP.fileInfo);
                return 0;
            }
            memcpy(&AP.videoInfo, WorkBuffer, sizeof(THPVideoInfo));
            offset += sizeof(THPVideoInfo);
            break;
        case 1:
            if (DVDReadPrio(&AP.fileInfo, WorkBuffer, 0x20, offset, 2) < 0) {
                DVDClose(&AP.fileInfo);
                return 0;
            }
            memcpy(&AP.audioInfo, WorkBuffer, sizeof(THPAudioInfo));
            AP.audioExist = 1;
            offset += sizeof(THPAudioInfo);
            break;
        default:
            return 0;
        }
    }

    AP.internalState = 0;
    AP.state = 0;
    AP.playFlag = 0;
    AP.onMemory = onMemory;
    AP.open = 1;
    AP.curVolume = 127.0f;
    AP.targetVolume = 127.0f;
    AP.rampCount = 0;
    return 1;
}

// 0x80550f48
BOOL THPPlayerClose(void) {
    if (AP.open && AP.state == 0) {
        AP.open = 0;
        DVDClose(&AP.fileInfo);
        return 1;
    }
    return 0;
}

// 0x80550f98
u32 THPPlayerCalcNeedMemory(void) {
    u32 size;

    if (AP.open) {
        if (AP.onMemory) {
            size = ALIGN32(AP.header.movieDataSize);
        } else {
            size = ALIGN32(AP.header.bufSize) * 10;
        }

        {
            u32 ySize = AP.videoInfo.xSize * AP.videoInfo.ySize;
            u32 uvSize = ySize >> 2;
            size += ALIGN32(ySize) * 3;
            size += ALIGN32(uvSize) * 3;
            size += ALIGN32(uvSize) * 3;
        }

        if (AP.audioExist) {
            size += ALIGN32(AP.header.audioMaxSamples * 4) * 6;
        }
        return size + 0x1000;
    }
    return 0;
}

// 0x80551044
BOOL THPPlayerSetBuffer(void* buffer) {
    u32 i;
    u8* ptr;
    u32 ysize;
    u32 uvsize;

    if (AP.open && AP.state == 0) {
        ptr = (u8*)buffer;
        if (AP.onMemory) {
            AP.movieData = ptr;
            ptr += AP.header.movieDataSize;
        } else {
            for (i = 0; i < 10; i++) {
                AP.readBuffer[i].ptr = ptr;
                ptr += ALIGN32(AP.header.bufSize);
            }
        }
        ysize = ALIGN32(AP.videoInfo.xSize * AP.videoInfo.ySize);
        uvsize = ALIGN32(AP.videoInfo.xSize * AP.videoInfo.ySize / 4);
        for (i = 0; i < 3; i++) {
            AP.textureSet[i].ytexture = ptr;
            DCInvalidateRange(ptr, ysize);
            ptr += ysize;
            AP.textureSet[i].utexture = ptr;
            DCInvalidateRange(ptr, uvsize);
            ptr += uvsize;
            AP.textureSet[i].vtexture = ptr;
            DCInvalidateRange(ptr, uvsize);
            ptr += uvsize;
        }
        if (AP.audioExist) {
            for (i = 0; i < 6; i++) {
                AP.audioBuffer[i].buffer = (s16*)ptr;
                AP.audioBuffer[i].curPtr = (s16*)ptr;
                AP.audioBuffer[i].validSample = 0;
                ptr += ALIGN32(AP.header.audioMaxSamples * sizeof(s16) * 2);
            }
        }
        AP.thpWork = ptr;
        return 1;
    }
    return 0;
}

// 0x80551284
void THP_initAllMessageQueue(void) {
    s32 i;

    if (AP.onMemory == 0) {
        for (i = 0; i < 10; i++) {
            THP_pushFreeReadBuffer(&AP.readBuffer[i]);
        }
    }

    for (i = 0; i < 3; i++) {
        THP_pushFreeTextureSet(&AP.textureSet[i]);
    }

    if (AP.audioExist) {
        for (i = 0; i < 6; i++) {
            THP_pushFreeAudioBuffer(&AP.audioBuffer[i]);
        }
    }

    OSInitMessageQueue(&PrepareReadyQueue, &PrepareReadyMessage, 1);
}

// 0x80551354
void THP_prepareReady(OSMessage msg) {
    OSSendMessage(&PrepareReadyQueue, msg, 1);
}

static inline BOOL WaitUntilPrepare(void) {
    OSMessage msg;
    OSReceiveMessage(&PrepareReadyQueue, &msg, 1);
    if (msg) {
        return 1;
    } else {
        return 0;
    }
}

// 0x80551378
BOOL THPPlayerPrepare(s32 frame, s32 playFlag, s32 audioTrack) {
    u8* ptr;

    if (AP.open && AP.state == 0) {
        if (frame > 0) {
            if (AP.header.offsetDataOffsets == 0) {
                return 0;
            }
            if (AP.header.numFrames > frame) {
                s32 offset = AP.header.offsetDataOffsets + (frame - 1) * 4;
                if (DVDReadPrio(&AP.fileInfo, WorkBuffer, 32, offset, 2) < 0) {
                    return 0;
                }
                AP.initOffset = AP.header.movieDataOffsets + WorkBuffer[0];
                AP.initReadFrame = frame;
                AP.initReadSize = WorkBuffer[1] - WorkBuffer[0];
            } else {
                return 0;
            }
        } else {
            AP.initOffset = AP.header.movieDataOffsets;
            AP.initReadSize = AP.header.firstFrameSize;
            AP.initReadFrame = frame;
        }
        if (AP.audioExist) {
            if (audioTrack < 0 || audioTrack >= AP.audioInfo.sndNumTracks) {
                return 0;
            }
            AP.curAudioTrack = audioTrack;
        }
        playFlag &= 1;
        AP.playFlag = (u8)playFlag;
        AP.videoDecodeCount = 0;
        if (AP.onMemory) {
            if (DVDReadPrio(&AP.fileInfo, AP.movieData, AP.header.movieDataSize, AP.header.movieDataOffsets, 2) < 0) {
                return 0;
            }
            ptr = AP.movieData + AP.initOffset - AP.header.movieDataOffsets;
            THP_createVideoDecodeThread(20, ptr);
            if (AP.audioExist) {
                THP_createAudioDecodeThread(12, ptr);
            }
        } else {
            THP_createVideoDecodeThread(20, 0);
            if (AP.audioExist) {
                THP_createAudioDecodeThread(12, 0);
            }
            THP_createReadThread(8);
        }
        AP.curVideoNumber = -1;
        AP.curAudioNumber = 0;
        THP_initAllMessageQueue();
        fn_1_4258C();
        if (AP.audioExist) {
            fn_1_404CC();
        }
        if (!AP.onMemory) {
            fn_1_42288();
        }
        if (WaitUntilPrepare() == 0) {
            return 0;
        }
        AP.state = 1;
        AP.internalState = 0;
        AP.dispTextureSet = 0;
        AP.playAudioBuffer = 0;
        OldVIPostCallback = VISetPostRetraceCallback(THP_playControl);
        return 1;
    }
    return 0;
}

// 0x805515e0
BOOL THPPlayerPlay(void) {
    if (AP.open && (AP.state == 1 || AP.state == 4)) {
        AP.state = 2;
        AP.prevCount = 0;
        AP.curCount = 0;
        AP.retraceCount = -1;
        return 1;
    }
    return 0;
}

static inline THPTextureSet* PopUsedTextureSet(void) {
    OSMessage msg;
    if (OSReceiveMessage(&UsedTextureSetQueue, &msg, 0) == 1) {
        return (THPTextureSet*)msg;
    } else {
        return 0;
    }
}

// 0x80551634
void THPPlayerStop(void) {
    if (AP.open && AP.state != 0) {
        AP.internalState = 0;
        AP.state = 0;
        VISetPostRetraceCallback(OldVIPostCallback);

        if (AP.onMemory == 0) {
            DVDCancel(&AP.fileInfo);
            THP_readThreadCancel();
        }

        THP_videoDecodeThreadCancel();

        if (AP.audioExist) {
            THP_audioDecodeThreadCancel();
        }

        while (PopUsedTextureSet() != 0) {
        }

        AP.curVolume = AP.targetVolume;
        AP.rampCount = 0;
        AP.dvdError = 0;
        AP.videoError = 0;
    }
}

// 0x80551708
BOOL THPPlayerPause(void) {
    if (AP.open && AP.state == 2) {
        AP.internalState = 4;
        AP.state = 4;
        return 1;
    }
    return 0;
}

// 0x8055173c
BOOL THP_playerSkip(void) {
    BOOL audio;
    BOOL video;
    s32 frame;
    THPTextureSet* tex;

    if (AP.open && AP.state == 4) {
        GXDrawDone();
        if (Initialized) {
            for (;;) {
                tex = PopUsedTextureSet();
                if (tex == 0) {
                    break;
                }
                THP_pushFreeTextureSet(tex);
            }
        }
        if (AP.audioExist) {
            s32 audioFrame = AP.curAudioNumber + AP.initReadFrame;
            if ((AP.playFlag & 1) == 0 && audioFrame == AP.header.numFrames) {
                if (AP.playAudioBuffer) {
                    THP_pushFreeAudioBuffer(AP.playAudioBuffer);
                    AP.playAudioBuffer = 0;
                }
                audio = 0;
            } else {
                if (AP.playAudioBuffer) {
                    THP_pushFreeAudioBuffer(AP.playAudioBuffer);
                }
                THPAudioBuffer* buf = THP_popDecodedAudioBuffer(1);
                AP.playAudioBuffer = buf;
                AP.curAudioNumber++;
                audio = 1;
            }
        }
        if (AP.dispTextureSet) {
            frame = AP.dispTextureSet->frameNumber + AP.initReadFrame;
        } else {
            frame = AP.initReadFrame - 1;
        }
        if ((AP.playFlag & 1) == 0 && frame == AP.header.numFrames - 1) {
            video = 0;
        } else {
            if (AP.dispTextureSet) {
                THP_pushFreeTextureSet(AP.dispTextureSet);
            }
            tex = THP_popDecodedTextureSet(1);
            AP.dispTextureSet = tex;
            if (AP.audioExist) {
                AP.curVideoNumber++;
            }
            video = 1;
        }
        if (audio || video) {
            return 1;
        }
        return 0;
    }
    return 0;
}

static inline BOOL ProperTimingForStart(void) {
    if (AP.videoInfo.videoType & 1) {
        if (VIGetNextField() == 0) {
            return 1;
        }
    } else if (AP.videoInfo.videoType & 2) {
        if (VIGetNextField() == 1) {
            return 1;
        }
    } else {
        return 1;
    }
    return 0;
}

// 0x80551958
void THP_playControl(u32 retraceCount) {
    THPTextureSet* diff;

    if (OldVIPostCallback != 0) {
        OldVIPostCallback(retraceCount);
    }
    diff = (THPTextureSet*)0xFFFFFFFF;
    if (AP.open && AP.state == 2) {
        if (AP.dvdError || AP.videoError) {
            AP.internalState = 5;
            AP.state = 5;
            return;
        }
        ++AP.retraceCount;
        if (AP.retraceCount == 0) {
            if (ProperTimingForStart()) {
                if (AP.audioExist) {
                    if (AP.curVideoNumber - AP.curAudioNumber <= 1) {
                        diff = THP_popDecodedTextureSet(0);
                        ++AP.curVideoNumber;
                    } else {
                        AP.internalState = 2;
                    }
                } else {
                    diff = THP_popDecodedTextureSet(0);
                }
            } else {
                AP.retraceCount = -1;
            }
        } else {
            if (AP.retraceCount == 1) {
                AP.internalState = 2;
            }
            if (THP_properTimingForGettingNextFrame()) {
                if (AP.audioExist) {
                    if (AP.curVideoNumber - AP.curAudioNumber <= 1) {
                        diff = THP_popDecodedTextureSet(0);
                        ++AP.curVideoNumber;
                    }
                } else {
                    diff = THP_popDecodedTextureSet(0);
                }
            }
        }
        if (diff != 0 && diff != (THPTextureSet*)0xFFFFFFFF) {
            if (AP.dispTextureSet != 0) {
                OSSendMessage(&UsedTextureSetQueue, AP.dispTextureSet, 0);
            }
            AP.dispTextureSet = diff;
        }
        if ((AP.playFlag & 1) == 0) {
            if (AP.audioExist) {
                s32 audioFrame = AP.curAudioNumber + AP.initReadFrame;
                if (audioFrame == AP.header.numFrames && AP.playAudioBuffer == 0) {
                    AP.internalState = 3;
                    AP.state = 3;
                }
            } else {
                s32 curFrame;
                if (AP.dispTextureSet) {
                    curFrame = AP.dispTextureSet->frameNumber + AP.initReadFrame;
                } else {
                    curFrame = AP.initReadFrame - 1;
                }
                if (curFrame == AP.header.numFrames - 1 && diff == 0) {
                    AP.internalState = 3;
                    AP.state = 3;
                }
            }
        }
    }
}

// 0x80551c04
BOOL THP_properTimingForGettingNextFrame(void) {
    u32 format = AP.videoInfo.videoType;
    s32 rate;

    if (format & 1) {
        if (VIGetNextField() != 0) {
            goto fail;
        }
        return 1;
    }
    if (format & 2) {
        if (VIGetNextField() != 1) {
            goto fail;
        }
        return 1;
    }

    rate = (s32)(100.0f * AP.header.frameRate);
    if (VIGetTvFormat() == 1) {
        AP.curCount = (s32)(AP.retraceCount * rate / 5000);
    } else {
        AP.curCount = (s32)(AP.retraceCount * rate / 5994);
    }

    if (AP.prevCount == AP.curCount) {
        goto fail;
    }
    AP.prevCount = AP.curCount;
    return 1;
fail:
    return 0;
}

// 0x80551d48
s32 THP_playerDrawCurrentFrame(void) {
    return -1;
}

// 0x80551d50
BOOL THPPlayerGetVideoInfo(void* info) {
    if (AP.open) {
        memcpy(info, &AP.videoInfo, sizeof(THPVideoInfo));
        return 1;
    }
    return 0;
}

// 0x80551d98
BOOL THP_playerGetAudioInfo(void* info) {
    if (AP.open) {
        memcpy(info, &AP.audioInfo, sizeof(THPAudioInfo));
        return 1;
    }
    return 0;
}

// 0x80551de0
f32 THP_playerGetFrameRate(void) {
    if (AP.open) {
        return AP.header.frameRate;
    }
    return 0.0f;
}

// 0x80551dfc
u32 THP_playerGetTotalFrame(void) {
    if (AP.open) {
        return AP.header.numFrames;
    }
    return 0;
}

// 0x80551e18
u8 THPPlayerGetState(void) {
    return AP.state;
}

static inline void DrainDecodedTextures(void) {
    while (1) {
        THPTextureSet* tex = PopUsedTextureSet();
        if (tex == 0) {
            break;
        }
        THP_pushFreeTextureSet(tex);
    }
}

// 0x80551e24
void THP_playerDrawDone(void) {
    GXDrawDone();
    if (Initialized) {
        DrainDecodedTextures();
    }
}

// 0x80551e8c
void THPPlayerDrawDone(void) {
    if (Initialized) {
        DrainDecodedTextures();
    }
}

// 0x80551ee8
void THP_audioMixCallback(void) {
    BOOL old;

    if (AudioSystem == 0) {
        SoundBufferIndex ^= 1;
        AIInitDMA((u32)SoundBuffer[SoundBufferIndex], 0x180);
        old = OSEnableInterrupts();
        THP_mixAudio(SoundBuffer[SoundBufferIndex], 0, 0x60);
        DCFlushRange(SoundBuffer[SoundBufferIndex], 0x180);
        OSRestoreInterrupts(old);
    } else {
        if (AudioSystem == 1) {
            if (LastAudioBuffer) {
                CurAudioBuffer = LastAudioBuffer;
            }
            OldAIDCallback();
            LastAudioBuffer = (s16*)(AIGetDMAStartAddr() + 0x80000000);
        } else {
            OldAIDCallback();
            CurAudioBuffer = (s16*)(AIGetDMAStartAddr() + 0x80000000);
        }

        SoundBufferIndex ^= 1;
        AIInitDMA((u32)SoundBuffer[SoundBufferIndex], 0x180);
        old = OSEnableInterrupts();
        if (CurAudioBuffer) {
            DCInvalidateRange(CurAudioBuffer, 0x180);
        }
        THP_mixAudio(SoundBuffer[SoundBufferIndex], CurAudioBuffer, 0x60);
        DCFlushRange(SoundBuffer[SoundBufferIndex], 0x180);
        OSRestoreInterrupts(old);
    }
}

// 0x80552054
void THP_mixAudio(s16* destination, s16* source, u32 sample) {
    u32 requestSample;
    u32 i;
    s16* dst;
    s16* src;
    u32 sampleNum;
    s16* libsrc;
    u16 attenuation;
    s32 leftSample;
    s32 mix;

    if (source) {
        if (AP.open && AP.internalState == 2 && AP.audioExist) {
            requestSample = sample;
            dst = destination;
            src = source;
            while (1) {
                do {
                    if (AP.playAudioBuffer == 0) {
                        AP.playAudioBuffer = THP_popDecodedAudioBuffer(0);
                        if (AP.playAudioBuffer == 0) {
                            memcpy(dst, src, requestSample << 2);
                            return;
                        }
                        AP.curAudioNumber++;
                    }
                    sampleNum = AP.playAudioBuffer->validSample;
                } while (sampleNum == 0);

                if (AP.playAudioBuffer->validSample >= requestSample) {
                    sampleNum = requestSample;
                } else {
                    sampleNum = AP.playAudioBuffer->validSample;
                }

                libsrc = AP.playAudioBuffer->curPtr;
                for (i = 0; i < sampleNum; i++) {
                    if (AP.rampCount != 0) {
                        AP.rampCount--;
                        AP.curVolume += AP.deltaVolume;
                    } else {
                        AP.curVolume = AP.targetVolume;
                    }
                    attenuation = lbl_1_data_1438[(s32)AP.curVolume];

                    mix = src[0] + ((attenuation * libsrc[0]) >> 15);
                    if (mix < -0x8000) {
                        mix = -0x8000;
                    }
                    if (mix > 0x7FFF) {
                        mix = 0x7FFF;
                    }
                    s32 l = mix;

                    mix = src[1] + ((attenuation * libsrc[1]) >> 15);
                    if (mix < -0x8000) {
                        mix = -0x8000;
                    }
                    if (mix > 0x7FFF) {
                        mix = 0x7FFF;
                    }
                    s32 r = mix;

                    if (SCGetSoundMode() == 0) {
                        r = (s16)((r >> 1) + (l >> 1));
                        l = r;
                    }
                    dst[0] = l;
                    dst[1] = r;
                    src += 2;
                    libsrc += 2;
                    dst += 2;
                }

                requestSample -= sampleNum;
                AP.playAudioBuffer->validSample -= sampleNum;
                AP.playAudioBuffer->curPtr = libsrc;
                if (AP.playAudioBuffer->validSample == 0) {
                    THP_pushFreeAudioBuffer(AP.playAudioBuffer);
                    AP.playAudioBuffer = 0;
                }
                if (requestSample == 0) {
                    break;
                }
            }
        } else {
            memcpy(destination, source, sample << 2);
        }
    } else {
        if (AP.open && AP.internalState == 2 && AP.audioExist) {
            requestSample = sample;
            dst = destination;
            while (1) {
                do {
                    if (AP.playAudioBuffer == 0) {
                        AP.playAudioBuffer = THP_popDecodedAudioBuffer(0);
                        if (AP.playAudioBuffer == 0) {
                            memset(dst, 0, requestSample << 2);
                            return;
                        }
                        AP.curAudioNumber++;
                    }
                    sampleNum = AP.playAudioBuffer->validSample;
                } while (sampleNum == 0);

                if (AP.playAudioBuffer->validSample >= requestSample) {
                    sampleNum = requestSample;
                } else {
                    sampleNum = AP.playAudioBuffer->validSample;
                }

                libsrc = AP.playAudioBuffer->curPtr;
                for (i = 0; i < sampleNum; i++) {
                    if (AP.rampCount != 0) {
                        AP.rampCount--;
                        AP.curVolume += AP.deltaVolume;
                    } else {
                        AP.curVolume = AP.targetVolume;
                    }
                    attenuation = lbl_1_data_1438[(s32)AP.curVolume];

                    s32 r;
                    leftSample = (attenuation * libsrc[0]) >> 15;
                    if (leftSample < -0x8000) {
                        leftSample = -0x8000;
                    }
                    if (leftSample > 0x7FFF) {
                        leftSample = 0x7FFF;
                    }

                    r = (attenuation * libsrc[1]) >> 15;
                    if (r < -0x8000) {
                        r = -0x8000;
                    }
                    if (r > 0x7FFF) {
                        r = 0x7FFF;
                    }

                    if (SCGetSoundMode() == 0) {
                        r = (s16)((r >> 1) + (leftSample >> 1));
                        leftSample = r;
                    }
                    dst[0] = leftSample;
                    dst[1] = r;
                    libsrc += 2;
                    dst += 2;
                }

                requestSample -= sampleNum;
                AP.playAudioBuffer->validSample -= sampleNum;
                AP.playAudioBuffer->curPtr = libsrc;
                if (AP.playAudioBuffer->validSample == 0) {
                    THP_pushFreeAudioBuffer(AP.playAudioBuffer);
                    AP.playAudioBuffer = 0;
                }
                if (requestSample == 0) {
                    break;
                }
            }
        } else {
            memset(destination, 0, sample << 2);
        }
    }
}

// 0x80552468
BOOL THPPlayerSetVolume(s32 vol, s32 duration) {
    s32 sampleRate;
    BOOL old;
    f32 curVol;

    if (AP.open && AP.audioExist) {
        if (AIGetDSPSampleRate() == 0) {
            sampleRate = 32;
        } else {
            sampleRate = 48;
        }

        if (vol > 127) {
            vol = 127;
        }
        if (vol < 0) {
            vol = 0;
        }
        if (duration > 60000) {
            duration = 60000;
        }
        if (duration < 0) {
            duration = 0;
        }

        old = OSDisableInterrupts();
        curVol = (f32)vol;
        AP.targetVolume = curVol;

        if (duration) {
            AP.rampCount = sampleRate * duration;
            AP.deltaVolume = (curVol - AP.curVolume) / (f32)AP.rampCount;
        } else {
            AP.rampCount = 0;
            AP.curVolume = curVol;
        }

        OSRestoreInterrupts(old);
        return 1;
    }
    return 0;
}

// 0x80552580
s32 THPPlayerGetVolume(void) {
    if (AP.open) {
        return (s32)AP.curVolume;
    }
    return -1;
}

} // extern "C"
