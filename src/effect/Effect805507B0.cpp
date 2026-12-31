typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;

typedef void* OSMessage;
typedef void* (*OSThreadFunc)(void*);

extern "C" {
s32 OSCreateThread(void* thread, OSThreadFunc func, void* param, void* stack, u32 stackSize, s32 priority, u16 attr);
void OSInitMessageQueue(void* queue, OSMessage* msgs, s32 msgCount);
s32 OSReceiveMessage(void* queue, OSMessage* msg, s32 flags);
s32 OSSendMessage(void* queue, OSMessage msg, s32 flags);
s32 OSResumeThread(void* thread);
void OSCancelThread(void* thread);
void OSSuspendThread(void* thread);
s32 THPAudioDecode(s16* audioBuffer, u8* audioFrame, s32 flag);

void* THP_audioDecoder(void* param);
void* THP_audioDecoderForOnMemory(void* param);
void THP_audioDecode(void* readBuffer);
void* THP_popReadedBuffer(void);
void THP_pushReadedBuffer2(void* buffer);
}

struct _OSThread {
    u64 align[0x318 / 8];
};

struct _OSMessageQueue {
    u64 align[0x20 / 8];
};

struct THPReadBuffer {
    u8* ptr;
    s32 frameNumber;
    s32 isValid;
};

struct THPAudioBuffer {
    s16* buffer;
    s16* curPtr;
    s32 validSample;
};

struct THPPlayer {
    u8 pad00[0x50];
    u32 numFrames;
    u8 pad54[0x6C - 0x54];
    u32 numComponents;
    u8 frameComp[16];
    u8 pad80[0xA6 - 0x80];
    u8 playFlag;
    u8 padA7[0xB4 - 0xA7];
    u8* movieData;
    u8 padB8[0xBC - 0xB8];
    s32 initReadSize;
    s32 initReadFrame;
    u8 padC4[0xEC - 0xC4];
    s32 curAudioTrack;
};

extern "C" {
extern THPPlayer sTHPPlayer;

s32 lbl_1_bss_78;
_OSThread lbl_1_bss_80;
u8 AudioDecodeThreadStack[0x1000];
_OSMessageQueue lbl_1_bss_1398;
_OSMessageQueue lbl_1_bss_13B8;
OSMessage FreeAudioBufferMessage[6];
OSMessage DecodedAudioBufferMessage[6];

s32 THP_createAudioDecodeThread(s32 priority, void* param)
{
    if (param) {
        if (OSCreateThread(&lbl_1_bss_80, THP_audioDecoderForOnMemory, param, AudioDecodeThreadStack + 0x1000, 0x1000, priority, 1) == 0) {
            return 0;
        }
    } else {
        if (OSCreateThread(&lbl_1_bss_80, THP_audioDecoder, 0, AudioDecodeThreadStack + 0x1000, 0x1000, priority, 1) == 0) {
            return 0;
        }
    }

    OSInitMessageQueue(&lbl_1_bss_1398, FreeAudioBufferMessage, 6);
    OSInitMessageQueue(&lbl_1_bss_13B8, DecodedAudioBufferMessage, 6);
    lbl_1_bss_78 = 1;
    return 1;
}

void fn_1_404CC(void)
{
    if (lbl_1_bss_78 == 0) {
        return;
    }
    OSResumeThread(&lbl_1_bss_80);
}

void THP_audioDecodeThreadCancel(void)
{
    if (lbl_1_bss_78 != 0) {
        OSCancelThread(&lbl_1_bss_80);
        lbl_1_bss_78 = 0;
    }
}

void* THP_audioDecoder(void* param)
{
    THPReadBuffer* readBuffer;

    while (1) {
        readBuffer = (THPReadBuffer*)THP_popReadedBuffer();
        THP_audioDecode(readBuffer);
        THP_pushReadedBuffer2(readBuffer);
    }
}

void* THP_audioDecoderForOnMemory(void* param)
{
    THPReadBuffer readBuffer;
    u32 audioSize;
    u32 curFrame;
    u32& frame = curFrame;
    u32 frameIndex;

    audioSize = sTHPPlayer.initReadSize;
    readBuffer.ptr = (u8*)param;
    curFrame = 0;

    while (1) {
        readBuffer.frameNumber = frame;
        THP_audioDecode(&readBuffer);

        frameIndex = (frame + (u32)sTHPPlayer.initReadFrame) % sTHPPlayer.numFrames;
        if (frameIndex == sTHPPlayer.numFrames - 1) {
            if (sTHPPlayer.playFlag & 1) {
                audioSize = *(u32*)readBuffer.ptr;
                readBuffer.ptr = sTHPPlayer.movieData;
            } else {
                OSSuspendThread(&lbl_1_bss_80);
            }
        } else {
            u8* ptr = readBuffer.ptr;
            u32 nextSize = *(u32*)ptr;
            readBuffer.ptr = ptr + audioSize;
            audioSize = nextSize;
        }

        frame++;
    }
}

void THP_audioDecode(void* readBufferArg)
{
    THPReadBuffer* readBuffer = (THPReadBuffer*)readBufferArg;
    THPPlayer* player;
    THPAudioBuffer* audioBuf;
    u32* compSizePtr;
    u8* audioData;
    OSMessage msg;
    u8* ptr;
    u32 i;

    player = &sTHPPlayer;
    ptr = readBuffer->ptr;
    audioData = ptr + player->numComponents * 4;
    compSizePtr = (u32*)(ptr + 8);
    audioData += 8;

    OSReceiveMessage(&lbl_1_bss_1398, &msg, 1);
    audioBuf = (THPAudioBuffer*)msg;

    for (i = 0; i < sTHPPlayer.numComponents; i++) {
        u32 size;

        if ((s32)player->frameComp[0] == 1) {
            audioBuf->validSample = THPAudioDecode(audioBuf->buffer,
                audioData + *compSizePtr * sTHPPlayer.curAudioTrack, 0);
            audioBuf->curPtr = audioBuf->buffer;
            OSSendMessage(&lbl_1_bss_13B8, audioBuf, 1);
            break;
        }
        size = *compSizePtr;
        compSizePtr++;
        player = (THPPlayer*)((u8*)player + 1);
        audioData += size;
    }
}

void* THP_popFreeAudioBuffer() {
    OSMessage msg;
    OSReceiveMessage(&lbl_1_bss_1398, &msg, 1);
    return msg;
}

void THP_pushFreeAudioBuffer(void* msg) {
    OSSendMessage(&lbl_1_bss_1398, msg, 0);
}

void* THP_popDecodedAudioBuffer(s32 flags) {
    OSMessage msg;
    if (OSReceiveMessage(&lbl_1_bss_13B8, &msg, flags) == 1) {
        return msg;
    }
    return 0;
}

void THP_pushDecodedAudioBuffer(void* msg) {
    OSSendMessage(&lbl_1_bss_13B8, msg, 1);
}
}
