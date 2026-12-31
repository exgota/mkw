// The player for the music and jingles of which only one can be heard at a time.
// Class layout adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <rk_types.h>

extern "C" {
struct Mgr;
extern Mgr* lbl_1_bss_4C4C;
extern u8 lbl_1_bss_4C50[];
extern void __dl__FPv(void*);
extern u32 Stop__Q44nw4r3snd6detail10BasicSoundFi(u32, u32);
extern void StartPrepared__Q44nw4r3snd6detail10BasicSoundFv(u32);
extern u32 detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(u32, u32, u32, u32);
extern u8 sInstance__Q25Audio12SinglePlayer[];
extern void* lbl_1_data_14D1C[];
extern u8* sInstance__Q25Audio7Manager;
extern u8* sInstance__Q25Audio14RaceRSARPlayer;
extern u8* sInstance__Q25Sound18DriverSoundManager;
extern void __destroy_arr(void* ptr, void* dtor, u32 size, u32 count);
extern u32 __dt__Q23EGG8DisposerFv(u32 self, u32 flag);
extern void fn_1_1E73CC(u8* self, s32 flag);
void* SinglePlayer_disposer__dt(u8* self, s32 flag);
extern s32 BasicSound_IsPause(u32 sound);
extern void BasicSound_Pause(u32 sound, u32 a, u32 b);
extern void AudioSinglePlayerValuesMgr_calc(u8* self);
extern void AudioStreamsMgr_calc(u8* self);
extern void SinglePlayer_calcTitlePageNext(u8* self);
void SinglePlayer_setupActiveHandle(u32 self, u32 arg1);
u32 SinglePlayer_startSound(u32 self, struct SoundHandle* handle, u32 arg2);
extern u32 getAudioStreamIdx__Q22UI7SectionFQ22UI6PageId(s32 pageId);
extern void AudioStreamsMgr_prepareStreams(u8* self, void* handle, const f32* volumes, u8 count);
extern f32 applyValueChange__Q23EGG10AudioTrackFUlf(void* self, u32 stepCount, f32 volume);
extern u8* lbl_1_bss_5118;
extern void StrmSoundHandle_construct(void* handle, void* soundHandle);
extern void StrmSoundHandle_DetachSound(void* handle);
extern u32 StrmPlayer_ReadStrmDataInfo(u32 sound, void* info);
extern u32 fn_1_203438(u8* self);
extern void fn_1_3583CC(u8* self);

struct SoundHandle {
    u32 sound;

    bool IsAttachedSound() const { return sound != 0; }
    u32 GetId() const {
        if (sound != 0)
            return *(u32*)(sound + 0x90);
        return 0xFFFFFFFF;
    }
    void Stop(s32 fadeFrames) {
        if (sound != 0)
            Stop__Q44nw4r3snd6detail10BasicSoundFi(sound, fadeFrames);
    }
    bool IsPause() const {
        bool isPaused = false;
        if (sound != 0 && BasicSound_IsPause(sound))
            isPaused = true;
        return isPaused;
    }
    void Pause(bool flag, s32 fadeFrames) {
        if (sound != 0)
            BasicSound_Pause(sound, flag, fadeFrames);
    }
    void StartPrepared() {
        if (sound != 0)
            StartPrepared__Q44nw4r3snd6detail10BasicSoundFv(sound);
    }
};

struct SinglePlayer {
    u32 vtbl;
    u8 unk04[0xC];
    u8 preventStop;
    u8 pad11[3];
    SoundHandle handles[2];
    SoundHandle* activeHandle;
    SoundHandle* preparedHandle;
    u8 isPreparing;
    u8 pad25;
    s16 delay;
    u8 pad28[4];
    u32 unk2C;
    u32 unk30;
};

struct StartInfo {
    u32 enableFlag;
    s32 startOffset;
    u32 soundId;
    u32 unk0C;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
};

struct SoundStartable {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual u32 PrepareSound(void* handle, u32 soundId);
};

struct SoundArchivePlayer {
    u8 pad[0xf8];
    SoundStartable startable;
};

extern const f32 lbl_1_rodata_11978[2];

struct AudioTrack {
    u32 unk00[2];
    u32 vtbl;
    u32 unk0C;
    u32 unk10;
    f32 volume;
    u32 unk18;
};

struct Mgr {
    u8 pad[0x10];
    AudioTrack tracks[6];
    SoundHandle* handle;
    u32 soundId;
    void SetVolume(s32 idx, u32 frames, f32 volume) {
        if (handle != 0) {
            f32 current = tracks[idx].volume;
            if (current == volume)
                tracks[idx].volume = lbl_1_rodata_11978[0] + current;
            applyValueChange__Q23EGG10AudioTrackFUlf(&tracks[idx], frames, volume);
        }
    }
    void SetHandle(SoundHandle* h) {
        soundId = (handle = h)->GetId();
    }
};

static inline void StopHandleSound(u8* handle) {
    u32 sound = *(u32*)handle;
    if (sound != 0)
        Stop__Q44nw4r3snd6detail10BasicSoundFi(sound, 0);
}

static inline int HandleAttached(u8* handle) {
    return *(u32*)handle != 0;
}

static inline void StopAllHandles(u8* self) {
    for (int i = 0; i < 2; i++) {
        u8* handle = self + i * 4 + 0x14;
        if (HandleAttached(handle))
            StopHandleSound(handle);
    }
}

static inline SoundHandle* GetFreeHandle(SinglePlayer* self) {
    SoundHandle* result = 0;
    for (int i = 0; i < 2; i++) {
        if (!self->handles[i].IsAttachedSound()) {
            result = &self->handles[i];
            break;
        }
    }
    if (result == 0) {
        self->preparedHandle->Stop(0);
        result = self->preparedHandle;
    }
    return result;
}

extern u32 __nw__FUl(u32 size);
extern u32 __ct__Q23EGG8DisposerFv(u32 self);
extern void __construct_array(u32 ptr, u32 ctor, u32 dtor, u32 size, u32 count);
void AudioHandle_construct(u8* self);
void* SinglePlayer_destroy_806F8934(u8* self, s32 flag);

// Samples of the title music where a section starts.
enum { SECTION_1 = 0x711a8, SECTION_2 = 0xda9ef, SECTION_3 = 0x144550, SECTION_4 = 0x1ae000 };

// The title music goes over to another part here.
f32 lbl_1_data_14CA0[] = {0.5f};

// The same marks as a list. No code reads it.
extern const s32 lbl_1_rodata_117B0[];
const s32 lbl_1_rodata_117B0[] = {SECTION_1, SECTION_2, SECTION_3, SECTION_4, 0x34e00000};

// 0x806f8220 (0x288) | Audio::SinglePlayer::CalcWaitTime
s32 SinglePlayer_calcWaitTime(s32 samples, s32* next, s32* loop, s32 isForced) {
    s32 point;
    switch (samples) {
        default: {
            s32 end = SECTION_1;
            point = end * lbl_1_data_14CA0[0];
            if (isForced || samples > end * lbl_1_data_14CA0[0]) {
                if (next) *next = SECTION_2;
                if (loop) *loop = SECTION_1;
            }
            break;
        }
        case SECTION_1 ... SECTION_2 - 1: {
            s32 start = SECTION_1;
            s32 end = SECTION_2;
            point = start + lbl_1_data_14CA0[0] * (end - start);
            if (isForced || samples > point) {
                if (next) *next = SECTION_3;
                if (loop) *loop = SECTION_2;
            }
            break;
        }
        case SECTION_2 ... SECTION_3 - 1: {
            s32 start = SECTION_2;
            s32 end = SECTION_3;
            point = start + lbl_1_data_14CA0[0] * (end - start);
            if (isForced || samples > point) {
                if (next) *next = SECTION_4;
                if (loop) *loop = SECTION_3;
            }
            break;
        }
        case SECTION_3 ... SECTION_4 - 1: {
            s32 start = SECTION_3;
            s32 end = SECTION_4;
            point = start + lbl_1_data_14CA0[0] * (end - start);
            if (isForced || samples > point) {
                if (next) *next = SECTION_1;
                if (loop) *loop = SECTION_4;
            }
            break;
        }
    }
    return point;
}

// 0x806f84a8 (0x1A0) | Audio::SinglePlayer::Disposer::__dt
void* SinglePlayer_disposer__dt(u8* self, s32 flag) {
    if (self != 0) {
        *(u32*)self = (u32)lbl_1_data_14D1C;
        u8* inst = *(u8**)sInstance__Q25Audio12SinglePlayer;
        if (inst != 0) {
            *(u8**)sInstance__Q25Audio12SinglePlayer = 0;
            if (inst != 0) {
                StopAllHandles(inst);
                __destroy_arr(inst + 0x14, (void*)fn_1_1E73CC, 4, 2);
                if (inst != 0) {
                    *(u32*)inst = (u32)lbl_1_data_14D1C;
                    u8* inner = *(u8**)sInstance__Q25Audio12SinglePlayer;
                    if (inner != 0) {
                        *(u8**)sInstance__Q25Audio12SinglePlayer = 0;
                        if (inner != 0) {
                            StopAllHandles(inner);
                            __destroy_arr(inner + 0x14, (void*)fn_1_1E73CC, 4, 2);
                            if (inner != 0) {
                                *(u32*)inner = (u32)lbl_1_data_14D1C;
                                u8* innermost = *(u8**)sInstance__Q25Audio12SinglePlayer;
                                if (innermost != 0) {
                                    *(u8**)sInstance__Q25Audio12SinglePlayer = 0;
                                    SinglePlayer_destroy_806F8934(innermost, 1);
                                }
                                __dt__Q23EGG8DisposerFv((u32)inner, 0);
                            }
                            __dl__FPv(inner);
                        }
                    }
                    __dt__Q23EGG8DisposerFv((u32)inst, 0);
                }
                __dl__FPv(inst);
            }
        }
        __dt__Q23EGG8DisposerFv((u32)self, 0);
        if (flag > 0) __dl__FPv(self);
    }
    return self;
}

// 0x806f8648 (0xA8) | Audio::SinglePlayer::CreateInstance
u32 SinglePlayer_createInstance() {
    if (*(u8**)sInstance__Q25Audio12SinglePlayer == 0) {
        u8* inst = (u8*)__nw__FUl(0x3C);
        if (inst != 0) {
            __ct__Q23EGG8DisposerFv((u32)inst);
            *(u32*)inst = (u32)lbl_1_data_14D1C;
            *(u8*)(inst + 0x10) = 0;
            __construct_array((u32)(inst + 0x14), (u32)AudioHandle_construct, (u32)fn_1_1E73CC, 4, 2);
            *(u8*)(inst + 0x24) = 0;
            *(u8*)(inst + 0x25) = 0;
            *(s16*)(inst + 0x26) = -1;
        }
        *(u8**)sInstance__Q25Audio12SinglePlayer = inst;
    }
    return (u32)*(u8**)sInstance__Q25Audio12SinglePlayer;
}

// 0x806f86f0 (0x17C) | Audio::SinglePlayer::DestroyInstance
void SinglePlayer_destroyInstance() {
    u8* inst = *(u8**)sInstance__Q25Audio12SinglePlayer;
    if (inst != 0) {
        *(u8**)sInstance__Q25Audio12SinglePlayer = 0;
        if (inst != 0) {
            StopAllHandles(inst);
            __destroy_arr(inst + 0x14, (void*)fn_1_1E73CC, 4, 2);
            if (inst != 0) {
                *(u32*)inst = (u32)lbl_1_data_14D1C;
                u8* inner = *(u8**)sInstance__Q25Audio12SinglePlayer;
                if (inner != 0) {
                    *(u8**)sInstance__Q25Audio12SinglePlayer = 0;
                    if (inner != 0) {
                        StopAllHandles(inner);
                        __destroy_arr(inner + 0x14, (void*)fn_1_1E73CC, 4, 2);
                        if (inner != 0) {
                            *(u32*)inner = (u32)lbl_1_data_14D1C;
                            u8* innermost = *(u8**)sInstance__Q25Audio12SinglePlayer;
                            if (innermost != 0) {
                                *(u8**)sInstance__Q25Audio12SinglePlayer = 0;
                                SinglePlayer_destroy_806F8934(innermost, 1);
                            }
                            __dt__Q23EGG8DisposerFv((u32)inner, 0);
                        }
                        __dl__FPv(inner);
                    }
                }
                __dt__Q23EGG8DisposerFv((u32)inst, 0);
            }
            __dl__FPv(inst);
        }
    }
}

// 0x806f886c (0x7C) | Audio::SinglePlayer::__ct
u32 SinglePlayer_construct(u8* self) {
    __ct__Q23EGG8DisposerFv((u32)self);
    *(u32*)self = (u32)lbl_1_data_14D1C;
    *(u8*)(self + 0x10) = 0;
    __construct_array((u32)(self + 0x14), (u32)AudioHandle_construct, (u32)fn_1_1E73CC, 4, 2);
    *(u8*)(self + 0x24) = 0;
    *(u8*)(self + 0x25) = 0;
    *(s16*)(self + 0x26) = -1;
    return (u32)self;
}

// 0x806f88e8 (0x0C) | Audio::Handle::__ct
void AudioHandle_construct(u8* self) {
    *(s32*)self = 0;
}

// 0x806f88f4 (0x40B) | Audio::Handle::__dt
void* AudioHandle_destroy(u8* self, s32 flag) {
    if (self != 0 && flag > 0) {
        __dl__FPv(self);
    }
    return self;
}

// 0x806f8934 (0x130) | Audio::SinglePlayer::__dt
void* SinglePlayer_destroy_806F8934(u8* self, s32 flag) {
    u8* inst;
    int i;
    if (self != 0) {
        for (i = 0; i < 2; i++) {
            u8* handle = self + i * 4 + 0x14;
            if (HandleAttached(handle))
                StopHandleSound(handle);
        }
        __destroy_arr(self + 0x14, (void*)fn_1_1E73CC, 4, 2);
        if (self != 0) {
            *(u32*)self = (u32)lbl_1_data_14D1C;
            inst = *(u8**)sInstance__Q25Audio12SinglePlayer;
            if (inst != 0) {
                *(u8**)sInstance__Q25Audio12SinglePlayer = 0;
                if (inst != 0) {
                    StopAllHandles(inst);
                    __destroy_arr(inst + 0x14, (void*)fn_1_1E73CC, 4, 2);
                    SinglePlayer_disposer__dt(inst, -1);
                    __dl__FPv(inst);
                }
            }
            __dt__Q23EGG8DisposerFv((u32)self, 0);
        }
        if (flag > 0)
            __dl__FPv(self);
    }
    return self;
}

// 0x806f8a64 (0x118) | Audio::SinglePlayer::Calc
void SinglePlayer_calc(SinglePlayer* self) {
    if (sInstance__Q25Audio14RaceRSARPlayer[0x14] == 0) {
        s16 delay = self->delay;
        if (delay > 0) {
            self->delay = delay - 1;
        } else if (delay == 0) {
            SoundHandle* handle = self->activeHandle;
            if (handle != 0) {
                u32 sound = handle->sound;
                int playing = 0;
                if (sound != 0) {
                    if (BasicSound_IsPause(sound) != 0)
                        playing = 1;
                }
                if (playing) {
                    u32 s = self->activeHandle->sound;
                    if (s != 0)
                        BasicSound_Pause(s, 0, 0);
                }
                self->activeHandle->StartPrepared();
                lbl_1_bss_4C4C->SetHandle(self->activeHandle);
            }
            self->delay = -1;
        }
    }
    AudioSinglePlayerValuesMgr_calc((u8*)lbl_1_bss_4C4C);
    AudioStreamsMgr_calc(*(u8**)lbl_1_bss_4C50);
    SinglePlayer_calcTitlePageNext((u8*)self);
}

// 0x806f8b7c (0x21C) | Audio::SinglePlayer::playSound(unsigned long, short)
SoundHandle* playSound__Q25Audio12SinglePlayerFUls(SinglePlayer* self, u32 soundId, s32 delay) {
    if (self->preventStop != 0) {
        self->preventStop = 0;
        return 0;
    }
    if (self->activeHandle != 0) {
        if (self->activeHandle->IsAttachedSound() && self->activeHandle->GetId() == soundId)
            return 0;
    }
    if (soundId == 0xFFFFFFFF)
        return 0;
    if (soundId == 0x54) {
        self->unk2C = 0x711A8;
        self->unk30 = 0x1AE000;
        fn_1_3583CC(sInstance__Q25Sound18DriverSoundManager);
    }
    if (self->preparedHandle != 0 && self->preparedHandle->GetId() == soundId) {
        if (self->isPreparing != 0)
            return 0;
        self->activeHandle = self->preparedHandle;
        self->preparedHandle = 0;
        self->delay = delay;
        SinglePlayer_setupActiveHandle((u32)self, (u32)self->activeHandle);
        if (self->delay <= 0) {
            self->activeHandle->StartPrepared();
            self->delay = -1;
        }
        return self->activeHandle;
    }
    SoundHandle* handle = GetFreeHandle(self);
    self->activeHandle = handle;
    if (handle == self->preparedHandle)
        self->preparedHandle = 0;
    self->delay = delay;
    if (self->delay > 0) {
        SoundArchivePlayer* player = (SoundArchivePlayer*)sInstance__Q25Audio7Manager;
        player->startable.PrepareSound(self->activeHandle, soundId);
    } else {
        SinglePlayer_startSound((u32)self, self->activeHandle, soundId);
        self->delay = -1;
    }
    return self->activeHandle;
}

// 0x806f8d98
bool AudioManager_prepareSound_806F8D98(u8* self, u32 arg1, u32 arg2) {
    u32 startable = *(u32*)(self + 0x4c4) + 0xc;
    return detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(startable, arg1, arg2, 0) == 0;
}

// 0x806f8dcc (0x10C) | Audio::SinglePlayer::PrepareSound
SoundHandle* prepareSound__Q25Audio12SinglePlayerFUlb(SinglePlayer* self, u32 soundId, u8 flag) {
    if (self->isPreparing != 0)
        return 0;
    if (flag != 0) {
        if (self->preparedHandle != 0) {
            self->preparedHandle->Stop(0);
            self->preparedHandle = 0;
        }
    }
    self->isPreparing = flag;
    SoundHandle* handle = GetFreeHandle(self);
    self->preparedHandle = handle;
    SoundArchivePlayer* player = (SoundArchivePlayer*)sInstance__Q25Audio7Manager;
    player->startable.PrepareSound(handle, soundId);
    return self->preparedHandle;
}

// 0x806f8ed8 (0x15C)
SoundHandle* fn_1_1E8B24(SinglePlayer* self, u32 soundId, u8 flag) {
    if (self->isPreparing != 0)
        return 0;
    if (flag != 0) {
        if (self->preparedHandle != 0) {
            self->preparedHandle->Stop(0);
            self->preparedHandle = 0;
        }
    }
    self->isPreparing = flag;
    SoundHandle* handle = GetFreeHandle(self);
    self->preparedHandle = handle;
    u32 extra = 0;
    switch (soundId) {
    case 0x7B:
        extra = 0x37955;
        break;
    case 0x7C:
        extra = 0x2CE6C;
        break;
    }
    StartInfo info;
    info.unk18 = 0;
    info.unk1C = 0;
    info.enableFlag = 1;
    info.startOffset = 2;
    info.soundId = extra;
    u32 startable = *(u32*)(sInstance__Q25Audio7Manager + 0x5BC);
    detail_PrepareSound__Q34nw4r3snd14SoundStartableFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfo(
        startable + 0xC, (u32)self->preparedHandle, soundId, (u32)&info);
    return self->preparedHandle;
}

// 0x806f9034 (0x84B) | Audio::SinglePlayer::PlayPreparedSound
SoundHandle* SinglePlayer_playPreparedSound(SinglePlayer* self, u32 arg1) {
    if (self->isPreparing != 0)
        return 0;
    SoundHandle* prepared = self->preparedHandle;
    self->delay = (s16)arg1;
    self->activeHandle = prepared;
    self->preparedHandle = 0;
    SinglePlayer_setupActiveHandle((u32)self, (u32)prepared);
    if (self->delay <= 0) {
        self->activeHandle->StartPrepared();
        self->delay = -1;
    }
    return self->activeHandle;
}

// 0x806f90b8 (0xCB) | Audio::SinglePlayer::PreventActiveSoundStop
void SinglePlayer_preventActiveSoundStop(SinglePlayer* self) {
    self->preventStop = 1;
}

// 0x806f90c4 (0x78B) | Audio::SinglePlayer::StopSound
void stopSound__Q25Audio12SinglePlayerFl(SinglePlayer* self, s32 fadeFrames) {
    if (self->preventStop == 0) {
        if (self->activeHandle != 0) {
            self->activeHandle->Stop(fadeFrames);
            lbl_1_bss_4C4C->handle = 0;
            *(u32*)(*(u8**)lbl_1_bss_4C50 + 0x1D0) = 0;
        }
        self->activeHandle = 0;
        self->preventStop = 0;
    }
}

// The volumes of the streams of a sound that has more than one: one row for each state.
extern const f32 sMenuVolumes[3][4];
extern const f32 sDemoVolumes[4][14];
extern const f32 sVolumes130[2][2];
extern const f32 sVolumes140[2][2];
extern const f32 sVolumes150[2][4];
extern const f32 sVolumes170[2][2];
extern const f32 sVolumes180[2][2];
extern const f32 sVolumes190[2][2];
extern const f32 sVolumes1A0[3][3];
const f32 sMenuVolumes[3][4] = {
    {1.0f, 0.0f, 0.0f, 0.0f},
    {0.93f, 1.0f, 0.0f, 1.0f},
    {0.93f, 1.0f, 1.0f, 0.0f},
};
const f32 sDemoVolumes[4][14] = {
    {0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
    {1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1.0f},
    {1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f},
};
const f32 sVolumes130[2][2] = {
    {1.0f, 0.0f},
    {0.0f, 1.0f},
};
const f32 sVolumes140[2][2] = {
    {1.0f, 0.0f},
    {0.0f, 1.0f},
};
const f32 sVolumes150[2][4] = {
    {1.0f, 0.0f, 0.0f, 1.0f},
    {0.0f, 0.0f, 1.0f, 0.0f},
};
const f32 sVolumes170[2][2] = {
    {0.0f, 1.0f},
    {0.0f, 1.0f},
};
const f32 sVolumes180[2][2] = {
    {1.0f, 0.0f},
    {0.0f, 1.0f},
};
const f32 sVolumes190[2][2] = {
    {1.0f, 0.0f},
    {0.0f, 1.0f},
};
const f32 sVolumes1A0[3][3] = {
    {1.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f},
    {0.0f, 0.0f, 1.0f},
};
// Volumes and the step that makes a volume differ from the one before.
extern const f32 sHalfVolume[1];
extern const f32 lbl_1_rodata_11978[2];
const f32 sHalfVolume[1] = {0.5f};
const f32 lbl_1_rodata_11978[2] = {0.01f, 0.0f};

struct SoundManager {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6C();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7C();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8C();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9C();
    virtual void vA0();
    virtual void vA4();
    virtual void vA8();
    virtual void vAC();
    virtual u32 startSound(SoundHandle* handle, u32 soundId); // 0xb0
};

// 0x806f913c (0x200) | Audio::SinglePlayer::StartSound
u32 SinglePlayer_startSound(u32 self, SoundHandle* handle, u32 soundId) {
    u32 result = ((SoundManager*)sInstance__Q25Audio7Manager)->startSound(handle, soundId);
    (*(Mgr**)&lbl_1_bss_4C4C)->SetHandle(handle);
    switch (handle->GetId()) {
    case 0x55:
        switch ((s32)getAudioStreamIdx__Q22UI7SectionFQ22UI6PageId(*(s32*)(sInstance__Q25Audio14RaceRSARPlayer + 4))) {
        default:
            AudioStreamsMgr_prepareStreams(*(u8**)lbl_1_bss_4C50, handle, sMenuVolumes[0], 4);
            break;
        case 1:
            AudioStreamsMgr_prepareStreams(*(u8**)lbl_1_bss_4C50, handle, sMenuVolumes[1], 4);
            break;
        case 2:
            AudioStreamsMgr_prepareStreams(*(u8**)lbl_1_bss_4C50, handle, sMenuVolumes[2], 4);
            break;
        }
        break;
    case 1:
        switch (*(s32*)(sInstance__Q25Audio14RaceRSARPlayer + 0x10)) {
        case 0x58:
        case 0x59:
        case 0x5e:
        case 0x5f:
        case 0x60:
        case 0x61:
        case 0x62:
        case 0x63:
        case 0x64:
        case 0x65:
        case 0x66:
        case 0x67:
            AudioStreamsMgr_prepareStreams(*(u8**)lbl_1_bss_4C50, handle, sDemoVolumes[3], 14);
            lbl_1_bss_4C4C->SetVolume(3, 0, sHalfVolume[0]);
            break;
        case 0x56:
        case 0x57:
            AudioStreamsMgr_prepareStreams(*(u8**)lbl_1_bss_4C50, handle, sDemoVolumes[2], 14);
            break;
        default:
            AudioStreamsMgr_prepareStreams(*(u8**)lbl_1_bss_4C50, handle, sDemoVolumes[0], 14);
            break;
        }
        break;
    }
    return result;
}

// 0x806f933c (0x1A4) | Audio::SinglePlayer::SetupActiveHandle
void SinglePlayer_setupActiveHandle(u32 self, u32 arg1) {
    SoundHandle* handle = (SoundHandle*)arg1;
    if (handle == 0)
        return;
    lbl_1_bss_4C4C->SetHandle(handle);
    if (handle->IsPause())
        handle->Pause(false, 0);
    switch (handle->GetId()) {
    case 0x83:
    case 0x84:
    case 0x89:
    case 0x8a:
    case 0x8d:
    case 0x8e: {
        const f32 volumes[2] = {1.0f, 0.0f};
        AudioStreamsMgr_prepareStreams(*(u8**)lbl_1_bss_4C50, handle, volumes, 2);
        break;
    }
    case 0x91:
    case 0x92:
        AudioStreamsMgr_prepareStreams(*(u8**)lbl_1_bss_4C50, handle, sVolumes1A0[0], 3);
        break;
    case 0x85:
    case 0x86: {
        const f32 volumes[4] = {1.0f, 0.0f, 0.0f, 1.0f};
        AudioStreamsMgr_prepareStreams(*(u8**)lbl_1_bss_4C50, handle, volumes, 4);
        break;
    }
    case 0x7b:
    case 0x7c: {
        const f32 volumes[2] = {1.0f, 0.0f};
        AudioStreamsMgr_prepareStreams(*(u8**)lbl_1_bss_4C50, handle, volumes, 2);
        break;
    }
    }
}

struct FanfareInfo {
    u32 unk00;
    s32 unk04;
    u32 unk08;
    u32 unk0C;
};

struct SoundHandleObj {
    u32 sound;
    u32 pad;
};

static inline f32 ToSeconds(u16 frames) {
    return (f32)(frames / 60);
}

struct StrmPlayer {
    u32 unk00;
    u32 ReadStreamInfo(FanfareInfo* info) const { return StrmPlayer_ReadStrmDataInfo((u32)this, info); }
};

struct StrmSound {
    u8 pad[0x100];
    StrmPlayer player;
    u32 ReadStreamInfo(FanfareInfo* info) const { return player.ReadStreamInfo(info); }
};

struct StrmHandle {
    StrmSound* sound;
    u32 pad;

    StrmHandle(void* handle) { StrmSoundHandle_construct(this, handle); }
    ~StrmHandle() { StrmSoundHandle_DetachSound(this); }
    bool IsAttachedSound() const { return sound != 0; }
    u32 ReadStreamInfo(FanfareInfo* info) const {
        if (!IsAttachedSound())
            return 0;
        return sound->ReadStreamInfo(info);
    }
};

struct InactiveHandle {
    void* mSound;
    bool IsAttachedSound() const { return mSound != 0; }
    u32 GetId() const {
        if (IsAttachedSound())
            return *(u32*)((u32)mSound + 0x90);
        return 0xFFFFFFFF;
    }
    void Stop(s32 fade) {
        if (IsAttachedSound())
            Stop__Q44nw4r3snd6detail10BasicSoundFi((u32)mSound, fade);
    }
};

// 0x806f94e0 (0xF8)
void fn_1_1E912C(u8* self) {
    if (sInstance__Q25Audio14RaceRSARPlayer[0x14] == 0) {
        s16 delay = *(s16*)(self + 0x26);
        if (delay > 0) {
            *(s16*)(self + 0x26) = delay - 1;
        } else if (delay == 0) {
            u32 handle = *(u32*)(self + 0x1C);
            if (handle != 0) {
                u32 sound = *(u32*)handle;
                int playing = 0;
                if (sound != 0) {
                    if (BasicSound_IsPause(sound) != 0)
                        playing = 1;
                }
                if (playing) {
                    u32 s = *(u32*)(*(u32*)(self + 0x1C));
                    if (s != 0)
                        BasicSound_Pause(s, 0, 0);
                }
                u32 s = *(u32*)(*(u32*)(self + 0x1C));
                if (s != 0)
                    StartPrepared__Q44nw4r3snd6detail10BasicSoundFv(s);
                lbl_1_bss_4C4C->SetHandle(*(SoundHandle**)(self + 0x1C));
            }
            *(s16*)(self + 0x26) = -1;
        }
    }
}

// 0x806f95d8 (0xC0) | Audio::SinglePlayer::StartActiveSound
void SinglePlayer_startActiveSound(u8* self) {
    u32 handle = *(u32*)(self + 0x1C);
    if (handle == 0) return;
    u32 sound = *(u32*)handle;
    int playing = 0;
    if (sound != 0) {
        if (BasicSound_IsPause(sound) != 0)
            playing = 1;
    }
    if (playing) {
        u32 s = *(u32*)(*(u32*)(self + 0x1C));
        if (s != 0)
            BasicSound_Pause(s, 0, 0);
    }
    u32 s = *(u32*)(*(u32*)(self + 0x1C));
    if (s != 0)
        StartPrepared__Q44nw4r3snd6detail10BasicSoundFv(s);
    lbl_1_bss_4C4C->SetHandle(*(SoundHandle**)(self + 0x1C));
}

// 0x806f9698 (0x8C) | Audio::SinglePlayer::GetFreeHandle
struct SinglePlayerLayout {
    u8 pad[0x14];
    u32 handles[2];
};

u32 SinglePlayer_getFreeHandle(u8* self) {
    u32* p = (u32*)self;
    u32* result = 0;
    int i = 0;
    for (int n = 2; n != 0; n--) {
        if (*(u32*)((u8*)p + 0x14) == 0) {
            result = &((SinglePlayerLayout*)self)->handles[i];
            break;
        }
        p = (u32*)((u8*)p + 4);
        i++;
    }
    if (result == 0) {
        u32 prep = *(u32*)(self + 0x20);
        u32 snd = *(u32*)prep;
        if (snd != 0)
            Stop__Q44nw4r3snd6detail10BasicSoundFi(snd, 0);
        result = (u32*)*(u32*)(self + 0x20);
    }
    return (u32)result;
}

// 0x806f9724 (0x4)
void fn_1_1E9370() {}

// 0x806f9728 (0x184) | Audio::SinglePlayer::GetFanfareLength
f32 SinglePlayer_getFanfareLength(u8* self) {
    InactiveHandle* active = *(InactiveHandle**)(self + 0x1C);
    if (!active->IsAttachedSound())
        return -1.0f;
    u32 id = active->GetId();
    if (id != 0x5D && id != 0x5F && id != 0x61 && id != 0x63 && id != 0x65 && id != 0x67)
        return -1.0f;
    StrmHandle handle(active);
    FanfareInfo info;
    if (!handle.ReadStreamInfo(&info))
        return -1.0f;
    u16 frames = fn_1_203438(lbl_1_bss_5118);
    f32 length = (f32)info.unk0C / (f32)info.unk04 + ToSeconds(frames);
    return 0.1 + length;
}

struct SinglePlayerStop {
    u8 pad[0x14];
    InactiveHandle mHandles[2];
    InactiveHandle* mActive;
    InactiveHandle* mPrep;
};

// 0x806f9900 (0x90) | Audio::SinglePlayer::StopInactiveSounds
void SinglePlayer_stopInactiveSounds(SinglePlayerStop* self) {
    for (int i = 0; i < 2; i++) {
        if (&self->mHandles[i] != self->mActive && &self->mHandles[i] != self->mPrep) {
            if (self->mHandles[i].IsAttachedSound()) {
                self->mHandles[i].Stop(0);
            }
        }
    }
}

} // extern "C"


// --- Merged from sound/SinglePlayerValuesMgr.cpp, effect/Effect806FA208.cpp, effect/Effect806FA604.cpp ---

extern "C" {
extern u8* sInstance__Q22UI10SectionMgr;
extern void* lbl_1_data_14D04[];
extern void* lbl_1_data_14D10[];
extern u8 lbl_1_data_16610[];

extern s32 GetSoundType__Q34nw4r3snd12SoundArchiveCFUl(u32, u32);
extern u8* getTopLayerPage__Q22UI7SectionCFv(void* section);
extern u32 getSoundId__Q22UI7SectionFQ22UI9SectionId(void* self);
extern void AudioTrack_setValue(void*, f32, f32);
extern void fn_1_358284(void*);
extern void BasicSound_SetVolume(void*, s32, f32);
extern void BasicSound_SetPitch(void*, f32);
extern void SeqSound_SetTrackVolume(void*, u32, f32);
extern void SeqSoundHandle_construct(void*, void*);
extern void SeqSoundHandle_DetachSound(void*);
extern void StrmSound_SetTrackVolume(void*, u32, s32, f32);
extern void WaveSoundHandle_construct(void*, u32);
extern void WaveSoundHandle_DetachSound(void*);
extern s32 WsdPlayer_GetPlaySamplePosition(u32);
extern void __ct__Q23EGG10AudioTrackFv(void*);

void* AudioSinglePlayerValuesMgr_disposer__dt(void* self, s32 flag);
void* AudioSinglePlayerValuesMgr_createInstance();
void AudioSinglePlayerValuesMgr_destroyInstance();
__declspec(noinline) void* AudioSinglePlayerValuesMgr_destroy(void* self, s32 flag);
void AudioSinglePlayerValuesMgr_setHandle(u8* self, u8* arg1);
void AudioSinglePlayerValuesMgr_detachHandle(u8* self);
void AudioSinglePlayerValuesMgr_updateTracks(u8* self);
void fn_1_1E9AC4(u8* self, s32 idx, u32 frames, f32 val);
void fn_1_1E9B08(u8* self, u8* arg1);
void* AudioStreamsMgr_disposer_dt(void* self, s32 flag);
void* AudioStreamsMgr_createInstance();
void AudioStreamsMgr_destroyInstance();
__declspec(noinline) u32 AudioStreamsMgr_destroy(u32 self, s32 flag);
f32 fn_1_1EA048(u32 self, u32 streamIdx, u32 stepCount, f32 maxVolume);
void AudioStreamsMgr_resetVolume(u32 self);
void SinglePlayer_playBGSound(u32 self, u32 arg1);
void updateNextMark__Q25Audio12SinglePlayerFv(SinglePlayer* self);
void* fn_1_1EA330(u8* self, s32 flag);
void AudioStreamsMgr_changeMultipleStreamsVolume(u8* self, const f32* volumes, u32 count, u32 stepCount);
void AudioStreamsMgr_changeStream(u8* self, s32 index, u32 stepCount);
} // extern "C"

namespace {

struct _ValueBase {
    u32 m00;
    u32 m04;
};

struct _Value : _ValueBase {
    virtual void reset();
    virtual void calc();
    u32 m0C;
    u32 m10;
    f32 mVal;
    u32 m18;
};

struct _TrackReset : _ValueBase {
    virtual void calc();
};

struct _BasicSoundV {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void _p6() = 0;
    virtual u8* getChannels() = 0;
};

struct _BasicSound {
    u8 _pad[0x90];
    u32 mId;
};

struct _SoundHandle {
    _BasicSound* mSound;

    inline bool IsAttachedSound() const {
        return mSound != 0;
    }

    inline u32 GetId() const {
        if (IsAttachedSound()) {
            return mSound->mId;
        }
        return (u32)-1;
    }
};

struct _SeqSoundHandle {
    void* mSound;
    inline _SeqSoundHandle(void* handle) {
        SeqSoundHandle_construct(this, handle);
    }
    inline void DetachSound() {
        SeqSoundHandle_DetachSound(this);
    }
};

struct _WaveSoundHandle {
    void* mSound;
    inline _WaveSoundHandle(void* handle) {
        StrmSoundHandle_construct(this, handle);
    }
    inline void DetachSound() {
        StrmSoundHandle_DetachSound(this);
    }
};

struct _SPVM {
    u32 mDisposer[4];
    _Value mValues[6];
    _SoundHandle* mHandle;
    u32 mSoundId;
    f32 mC0;
};

struct _StreamsMgr {
    u32 mDisposer[4];
    _Value mValues[16];
    _SoundHandle* mHandle;
    u8 mCount;
};

struct _SinglePlayerEx {
    u8 pad00[0x1C];
    _SoundHandle* handle;
    u8 pad20[0x8];
    s32 prevSample;
    s32 nextSample;
    s32 loopSample;
    s32 prevPage;
    u8 nextFlag;
    u8 loopFlag;

    inline bool isPlaying() const {
        return handle != 0 && handle->IsAttachedSound();
    }
};

struct _SPVMTraits {
    static inline void** slot() { return (void**)&lbl_1_bss_4C4C; }
    static inline void* vtbl() { return lbl_1_data_14D10; }
    static inline void callDestroy() { AudioSinglePlayerValuesMgr_destroyInstance(); }
    static inline void callMgrDt(void* p) { AudioSinglePlayerValuesMgr_destroy(p, 1); }
};

struct _StreamsTraits {
    static inline void** slot() { return (void**)lbl_1_bss_4C50; }
    static inline void* vtbl() { return lbl_1_data_14D04; }
    static inline void callDestroy() { AudioStreamsMgr_destroyInstance(); }
    static inline void callMgrDt(void* p) { AudioStreamsMgr_destroy((u32)p, 1); }
};

#define DELETE_MANAGER(Traits, manager, nested) \
    do { \
        void* manager = *Traits::slot(); \
        if (manager != 0) { \
            *Traits::slot() = 0; \
            if (manager != 0) { \
                if (manager != 0) { \
                    *(void**)manager = Traits::vtbl(); \
                    nested; \
                    __dt__Q23EGG8DisposerFv((u32)manager, 0); \
                } \
                __dl__FPv(manager); \
            } \
        } \
    } while (0)

#define DELETE_DISPOSER_CHAIN(Traits) \
    DELETE_MANAGER(Traits, first, \
        DELETE_MANAGER(Traits, second, \
            DELETE_MANAGER(Traits, third, \
                DELETE_MANAGER(Traits, fourth, Traits::callDestroy()))))

template <typename Traits>
inline void destroyRemaining() {
    void* manager = *Traits::slot();
    if (manager != 0) {
        *Traits::slot() = 0;
        Traits::callMgrDt(manager);
    }
}

struct _ValueInit {
    u32 m00;
    u32 m04;
    void* mVtbl;
    u32 m0C;
    u32 m10;
    f32 mVal;
    u32 m18;

    inline _ValueInit() {
        __ct__Q23EGG10AudioTrackFv(this);
        mVtbl = lbl_1_data_16610;
    }
};

template <typename Traits>
struct _DispInit {
    void* mVtbl;
    u32 mDispPad[3];
    inline _DispInit() {
        __ct__Q23EGG8DisposerFv((u32)this);
        mVtbl = Traits::vtbl();
    }
};

template <typename Traits, int N, int ExtraBytes>
struct _MgrCtor {
    _DispInit<Traits> mDisp;
    _ValueInit mValues[N];
    u8 mExtra[ExtraBytes];
};

struct _StreamsMgrDtor {
    u8* vtable;
    ~_StreamsMgrDtor() {
        vtable = (u8*)lbl_1_data_14D04;
        u8* inst = *(u8**)lbl_1_bss_4C50;
        if (inst != 0) {
            *(u32*)lbl_1_bss_4C50 = 0;
            if (inst != 0) {
                AudioStreamsMgr_disposer_dt(inst, -1);
                __dl__FPv(inst);
            }
        }
        __dt__Q23EGG8DisposerFv((u32)this, 0);
    }
};

static inline void setSPVMVolume(u8* obj, f32 target, s32 frames) {
    if (*(s32*)(obj + 0xB8) != 0) {
        f32 cur = *(f32*)(obj + 0x94);
        if (cur == target) {
            *(f32*)(obj + 0x94) = lbl_1_rodata_11978[0] + cur;
        }
        applyValueChange__Q23EGG10AudioTrackFUlf(obj + 0x80, frames, target);
    }
}

} // namespace

extern "C" {

// 0x806f9990 (0x12CB) | Audio::SinglePlayerValuesMgr::Disposer__dt
void* AudioSinglePlayerValuesMgr_disposer__dt(void* self, s32 flag) {
    if (self != 0) {
        *(void**)self = lbl_1_data_14D10;
        DELETE_DISPOSER_CHAIN(_SPVMTraits);
        __dt__Q23EGG8DisposerFv((u32)self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// 0x806f9abc (0xA8B) | Audio::SinglePlayerValuesMgr::CreateInstance
void* AudioSinglePlayerValuesMgr_createInstance() {
    if (*_SPVMTraits::slot() == 0) {
        *_SPVMTraits::slot() = new _MgrCtor<_SPVMTraits, 6, 0x0C>();
    }
    return *_SPVMTraits::slot();
}

// 0x806f9b64 (0xB4B) | Audio::SinglePlayerValuesMgr::DestroyInstance
void AudioSinglePlayerValuesMgr_destroyInstance() {
    DELETE_MANAGER(_SPVMTraits, first,
        DELETE_MANAGER(_SPVMTraits, second, destroyRemaining<_SPVMTraits>()));
}

// 0x806f9c18 (0xA4B) | Audio::SinglePlayerValuesMgr::__dt
__declspec(noinline) void* AudioSinglePlayerValuesMgr_destroy(void* self, s32 flag) {
    if (self != 0) {
        if (self != 0) {
            *(void**)self = _SPVMTraits::vtbl();
            void* p = *_SPVMTraits::slot();
            if (p != 0) {
                *_SPVMTraits::slot() = 0;
                if (p != 0) {
                    AudioSinglePlayerValuesMgr_disposer__dt(p, -1);
                    __dl__FPv(p);
                }
            }
            __dt__Q23EGG8DisposerFv((u32)self, 0);
        }
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// 0x806f9cbc (0x24B) | Audio::SinglePlayerValuesMgr::SetHandle
void AudioSinglePlayerValuesMgr_setHandle(u8* self, u8* arg1) {
    _SPVM* mgr = (_SPVM*)self;
    _SoundHandle* h = (_SoundHandle*)arg1;
    mgr->mHandle = h;
    mgr->mSoundId = h->GetId();
}

// 0x806f9ce0 (0x134B) | Audio::SinglePlayerValuesMgr::Calc
void AudioSinglePlayerValuesMgr_calc(u8* self) {
    if (((_SPVM*)self)->mHandle == 0) {
        return;
    }
    f32 vol = 1.0f;
    f32 pitch = 1.0f;
    for (s32 i = 0; i < 6; i++) {
        ((_SPVM*)self)->mValues[i].calc();
        if (i == 2) {
            AudioTrack_setValue(&((_SPVM*)self)->mValues[i], 0.0f, 10.0f);
            pitch *= ((_SPVM*)self)->mValues[i].mVal;
        } else {
            AudioTrack_setValue(&((_SPVM*)self)->mValues[i], 0.0f, 1.0f);
            vol *= ((_SPVM*)self)->mValues[i].mVal;
        }
    }
    vol *= (1.0 - 0.5 * ((_SPVM*)self)->mC0);
    if (((_SPVM*)self)->mHandle->IsAttachedSound()) {
        BasicSound_SetVolume(((_SPVM*)self)->mHandle->mSound, 0, vol);
    }
    if (((_SPVM*)self)->mHandle->IsAttachedSound()) {
        BasicSound_SetPitch(((_SPVM*)self)->mHandle->mSound, pitch);
    }
    ((_SPVM*)self)->mC0 = 0.0f;
}

// 0x806f9e14 (0xCB) | Audio::SinglePlayerValuesMgr::DetachHandle
void AudioSinglePlayerValuesMgr_detachHandle(u8* self) {
    *(s32*)(self + 0xB8) = 0;
}

// 0x806f9e20 (0x58B) | Audio::SinglePlayerValuesMgr::UpdateTracks
void AudioSinglePlayerValuesMgr_updateTracks(u8* self) {
    _SPVM* mgr = (_SPVM*)self;
    for (s32 i = 0; i < 6; i++) {
        mgr->mValues[i].reset();
    }
}

// 0x806f9e78 (0x40B) | Audio::SinglePlayerValuesMgr::SetVolume
void fn_1_1E9AC4(u8* self, s32 idx, u32 frames, f32 val) {
    _SPVM* mgr = (_SPVM*)self;
    if (mgr->mHandle != 0) {
        f32 cur = mgr->mValues[idx].mVal;
        if (cur == val) {
            mgr->mValues[idx].mVal = lbl_1_rodata_11978[0] + cur;
        }
        applyValueChange__Q23EGG10AudioTrackFUlf(&mgr->mValues[idx], frames, val);
    }
}

// 0x806f9ebc (0xC4B)
void fn_1_1E9B08(u8* self, u8* arg1) {
    _SPVM* mgr = (_SPVM*)self;
    _SoundHandle* h = (_SoundHandle*)arg1;
    if (h == 0) {
        return;
    }
    if (!h->IsAttachedSound()) {
        return;
    }
    u32 id = h->GetId();
    if (id != 0x10E && id != 0x112) {
        return;
    }
    f32 maxVal = 0.0f;
    u8* ch = ((_BasicSoundV*)h->mSound)->getChannels();
    u8 count = *(lbl_1_bss_5118 + 0x4C);
    for (s32 i = 0; i < (s32)count; i++) {
        f32 v = *(f32*)(ch + 0x6C);
        if (v > maxVal) {
            maxVal = v;
        }
        ch += 0x18;
    }
    if (maxVal > mgr->mC0) {
        mgr->mC0 = maxVal;
    }
}

// 0x806f9f80 (0x12CB) | Audio::StreamsMgr::Disposer_dt
void* AudioStreamsMgr_disposer_dt(void* self, s32 flag) {
    if (self != 0) {
        *(void**)self = lbl_1_data_14D04;
        DELETE_DISPOSER_CHAIN(_StreamsTraits);
        __dt__Q23EGG8DisposerFv((u32)self, 0);
        if (flag > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// 0x806fa0ac (0xA8B) | Audio::StreamsMgr::CreateInstance
void* AudioStreamsMgr_createInstance() {
    if (*_StreamsTraits::slot() == 0) {
        *_StreamsTraits::slot() = new _MgrCtor<_StreamsTraits, 16, 0x08>();
    }
    return *_StreamsTraits::slot();
}

// 0x806fa154 (0xB4B) | Audio::StreamsMgr::DestroyInstance
void AudioStreamsMgr_destroyInstance() {
    DELETE_MANAGER(_StreamsTraits, first,
        DELETE_MANAGER(_StreamsTraits, second, destroyRemaining<_StreamsTraits>()));
}

// 0x806fa208 (0xA4) | Audio::StreamsMgr::__dt
__declspec(noinline) u32 AudioStreamsMgr_destroy(u32 self, s32 flag) {
    if (self != 0) {
        ((_StreamsMgrDtor*)self)->~_StreamsMgrDtor();
        if (flag > 0)
            __dl__FPv((void*)self);
    }
    return self;
}

// 0x806fa2ac (0x150) | Audio::StreamsMgr::PrepareStreams
void AudioStreamsMgr_prepareStreams(u8* self, void* handle, const f32* vols, u8 count) {
    _StreamsMgr* mgr = (_StreamsMgr*)self;
    mgr->mHandle = (_SoundHandle*)handle;
    mgr->mCount = count;
    u32 archive = *(u32*)(sInstance__Q25Audio7Manager + 0x100);
    switch (GetSoundType__Q34nw4r3snd12SoundArchiveCFUl(archive, mgr->mHandle->GetId())) {
        case 1: {
            _SeqSoundHandle seqH(mgr->mHandle);
            for (u8 i = 0; i < mgr->mCount; i++) {
                f32 v = vols[i];
                mgr->mValues[i].mVal = v;
                if (seqH.mSound != 0) {
                    SeqSound_SetTrackVolume(seqH.mSound, 1 << i, v);
                }
            }
            seqH.DetachSound();
            break;
        }
        case 2: {
            _WaveSoundHandle waveH(mgr->mHandle);
            for (u8 i = 0; i < mgr->mCount; i++) {
                f32 v = vols[i];
                mgr->mValues[i].mVal = v;
                if (waveH.mSound != 0) {
                    StrmSound_SetTrackVolume(waveH.mSound, 1 << i, 0, v);
                }
            }
            waveH.DetachSound();
            break;
        }
    }
}

// 0x806fa3fc (0x20) | Audio::StreamsMgr::ChangeStreamVolume
f32 fn_1_1EA048(u32 self, u32 streamIdx, u32 stepCount, f32 maxVolume) {
    if (*(u32*)(self + 0x1D0) == 0)
        return maxVolume;
    u32 offset = (s32)streamIdx * 0x1C;
    return applyValueChange__Q23EGG10AudioTrackFUlf((void*)(self + offset + 0x10), stepCount, maxVolume);
}

// 0x806fa420 (0x18C) | Audio::StreamsMgr::Calc
void AudioStreamsMgr_calc(u8* self) {
    _StreamsMgr* mgr = (_StreamsMgr*)self;
    if (mgr->mHandle == 0) {
        return;
    }
    for (u8 i = 0; i < mgr->mCount; i++) {
        mgr->mValues[i].calc();
        AudioTrack_setValue(&mgr->mValues[i], 0.0f, 1.0f);
    }
    u32 id = mgr->mHandle->GetId();
    u32 archive = *(u32*)(sInstance__Q25Audio7Manager + 0x100);
    switch (GetSoundType__Q34nw4r3snd12SoundArchiveCFUl(archive, id)) {
        case 1: {
            _SeqSoundHandle seqH(mgr->mHandle);
            for (u8 i = 0; i < mgr->mCount; i++) {
                f32 v = mgr->mValues[i].mVal;
                if (seqH.mSound != 0) {
                    SeqSound_SetTrackVolume(seqH.mSound, 1 << i, v);
                }
            }
            seqH.DetachSound();
            break;
        }
        case 2: {
            _WaveSoundHandle waveH(mgr->mHandle);
            for (u8 i = 0; i < mgr->mCount; i++) {
                f32 v = mgr->mValues[i].mVal;
                if (waveH.mSound != 0) {
                    StrmSound_SetTrackVolume(waveH.mSound, 1 << i, 0, v);
                }
            }
            waveH.DetachSound();
            break;
        }
    }
}

// 0x806fa5ac (0x58) | Audio::StreamsMgr::ResetVolume
void AudioStreamsMgr_resetVolume(u32 self) {
    _StreamsMgr* mgr = (_StreamsMgr*)self;
    for (int i = 0; i < 0x10; i++) {
        ((_TrackReset*)&mgr->mValues[i])->calc();
    }
}

// 0x806fa604 (0x74) | Audio::SinglePlayer::PlayBGSound
void SinglePlayer_playBGSound(u32 self, u32 arg1) {
    if ((u32)(arg1 - 2) <= 5 || arg1 == 0xC) {
        u8* section = sInstance__Q25Audio14RaceRSARPlayer;
        u32 soundId = getSoundId__Q22UI7SectionFQ22UI9SectionId(*(u8**)(section + 0x10));
        if (soundId == 2) {
            playSound__Q25Audio12SinglePlayerFUls(*(SinglePlayer**)sInstance__Q25Audio12SinglePlayer, soundId, 0x1E);
        } else {
            playSound__Q25Audio12SinglePlayerFUls(*(SinglePlayer**)sInstance__Q25Audio12SinglePlayer, soundId, 0);
        }
    }
}

// 0x806fa678 (0x6C) | Audio::SinglePlayer::UpdateWaitTime
void updateNextMark__Q25Audio12SinglePlayerFv(SinglePlayer* self) {
    u8 stack[4];
    WaveSoundHandle_construct(stack, (u32)self->activeHandle);
    u32 v0 = *(u32*)stack;
    u32 samples = (v0 == 0) ? 0xFFFFFFFF : WsdPlayer_GetPlaySamplePosition(*(const u32*)stack + 0x100);
    SinglePlayer_calcWaitTime(samples, (s32*)&self->unk2C, (s32*)&self->unk30, 1);
    WaveSoundHandle_DetachSound(stack);
}

// 0x806fa6e4 (0x54)
void* fn_1_1EA330(u8* self, s32 flag) {
    if (self != 0) {
        WaveSoundHandle_DetachSound(self);
        if (flag > 0)
            __dl__FPv(self);
    }
    return self;
}

// 0x806fa738 (0x37C) | Audio::SinglePlayer::CalcTitlePageNext
void SinglePlayer_calcTitlePageNext(u8* selfRaw) {
    _SinglePlayerEx* self = (_SinglePlayerEx*)selfRaw;
    if (self->handle == 0) return;
    if (self->handle->GetId() != 0x54) return;
    fn_1_358284(sInstance__Q25Sound18DriverSoundManager);
    s32 samples;
    s32 page = *(s32*)(getTopLayerPage__Q22UI7SectionCFv(*(void**)sInstance__Q22UI10SectionMgr) + 4);
    if (page == 0x59 && self->prevPage != 0x59) {
        if (self->handle->mSound)
            Stop__Q44nw4r3snd6detail10BasicSoundFi((u32)self->handle->mSound, 0);
    }
    u8 stack[4];
    WaveSoundHandle_construct(stack, (u32)self->handle);
    if (*(s32*)stack == 0)
        samples = -1;
    else
        samples = WsdPlayer_GetPlaySamplePosition(*(const u32*)stack + 0x100);
    if (page != 0x57 && page != 0x5F && self->prevSample < self->nextSample && samples >= self->nextSample) {
        for (s32 i = 0; i < 4; i++) {
            if (self->nextSample == lbl_1_rodata_117B0[i]) {
                switch (i) {
                case 0: self->nextSample = 0xDA9EF; self->loopSample = 0x711A8; break;
                case 1: self->nextSample = 0x144550; self->loopSample = 0xDA9EF; break;
                case 2: self->nextSample = 0x1AE000; self->loopSample = 0x144550; break;
                case 3: self->nextSample = 0x711A8; self->loopSample = 0x1AE000; break;
                }
                break;
            }
        }
    }
    if (self->prevPage != 0x57 && page == 0x57 && self->prevPage != 0x5F) {
        SinglePlayer_calcWaitTime(samples, &self->nextSample, &self->loopSample, 0);
    }
    if (self->prevPage == 0x57) {
        if ((*(u8**)(sInstance__Q22UI10SectionMgr + 0x98))[0x4CC]) {
            s32 t = self->nextSample - 54000;
            if (samples >= t && self->prevSample < t) {
                setSPVMVolume((u8*)lbl_1_bss_4C4C, lbl_1_rodata_11978[0], 100);
            }
            if (samples >= self->nextSample && self->prevSample < self->nextSample)
                self->nextFlag = 1;
            else
                self->nextFlag = 0;
        } else {
            s32 t = self->nextSample - 121536;
            if (samples >= t && self->prevSample < t)
                self->nextFlag = 1;
            else
                self->nextFlag = 0;
        }
    } else if (self->prevPage == 0x5F) {
        s32 t = self->loopSample - 67536;
        if (samples >= t && self->prevSample < t)
            self->loopFlag = 1;
        else
            self->loopFlag = 0;
    } else {
        setSPVMVolume((u8*)lbl_1_bss_4C4C, 1.0f, 20);
    }
    self->prevPage = page;
    self->prevSample = samples;
    WaveSoundHandle_DetachSound(stack);
}

// 0x806faab4 (0x78) | Audio::StreamsMgr::ChangeMultipleStreamsVolume
void AudioStreamsMgr_changeMultipleStreamsVolume(u8* self, const f32* volumes, u32 count, u32 stepCount) {
    _StreamsMgr* mgr = (_StreamsMgr*)self;
    for (u32 i = 0; i < count; i++) {
        f32 vol = volumes[i];
        if (mgr->mHandle != 0)
            applyValueChange__Q23EGG10AudioTrackFUlf(&mgr->mValues[i], stepCount, vol);
    }
}

// 0x806fab2c (0x334) | Audio::StreamsMgr::ChangeStream
void AudioStreamsMgr_changeStream(u8* self, s32 index, u32 stepCount) {
    _SinglePlayerEx* player = *(_SinglePlayerEx**)sInstance__Q25Audio12SinglePlayer;
    if (player->handle == 0 || !player->handle->IsAttachedSound()) return;
    switch ((s32)player->handle->GetId()) {
    case 0x55:
        AudioStreamsMgr_changeMultipleStreamsVolume(self, sMenuVolumes[index], 4, stepCount);
        break;
    case 0x1:
        AudioStreamsMgr_changeMultipleStreamsVolume(self, sDemoVolumes[index], 14, stepCount);
        break;
    case 0x7B: case 0x7C:
        AudioStreamsMgr_changeMultipleStreamsVolume(self, sVolumes130[index], 2, stepCount);
        break;
    case 0x83: case 0x84:
        AudioStreamsMgr_changeMultipleStreamsVolume(self, sVolumes140[index], 2, stepCount);
        break;
    case 0x85: case 0x86:
        AudioStreamsMgr_changeMultipleStreamsVolume(self, sVolumes150[index], 4, stepCount);
        break;
    case 0x89: case 0x8A:
        AudioStreamsMgr_changeMultipleStreamsVolume(self, sVolumes180[index], 2, stepCount);
        break;
    case 0x8D: case 0x8E:
        AudioStreamsMgr_changeMultipleStreamsVolume(self, sVolumes190[index], 2, stepCount);
        break;
    case 0x91: case 0x92:
        AudioStreamsMgr_changeMultipleStreamsVolume(self, sVolumes1A0[index], 3, stepCount);
        break;
    }
}

} // extern "C"

extern "C" {
void* lbl_1_data_14D04[] = {
    0,
    0,
    (void*)AudioStreamsMgr_disposer_dt,
};

void* lbl_1_data_14D10[] = {
    0,
    0,
    (void*)AudioSinglePlayerValuesMgr_disposer__dt,
};

void* lbl_1_data_14D1C[] = {
    0,
    0,
    (void*)SinglePlayer_disposer__dt,
};
}
