#include <rk_types.h>
#include <egg/math/eggVector.hpp>
#include <kart/KartObjectManager.hpp>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>

struct SoundPlayer42 {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void _p6() = 0;
    virtual void _p7() = 0;
    virtual void _p8() = 0;
    virtual void _p9() = 0;
    virtual void _p10() = 0;
    virtual void _p11() = 0;
    virtual void _p12() = 0;
    virtual void _p13() = 0;
    virtual void _p14() = 0;
    virtual void _p15() = 0;
    virtual void _p16() = 0;
    virtual void _p17() = 0;
    virtual void _p18() = 0;
    virtual void _p19() = 0;
    virtual void _p20() = 0;
    virtual void _p21() = 0;
    virtual void _p22() = 0;
    virtual void _p23() = 0;
    virtual void _p24() = 0;
    virtual void _p25() = 0;
    virtual void _p26() = 0;
    virtual void _p27() = 0;
    virtual void _p28() = 0;
    virtual void _p29() = 0;
    virtual void _p30() = 0;
    virtual void _p31() = 0;
    virtual void _p32() = 0;
    virtual void _p33() = 0;
    virtual void _p34() = 0;
    virtual void _p35() = 0;
    virtual void _p36() = 0;
    virtual void _p37() = 0;
    virtual void _p38() = 0;
    virtual void _p39() = 0;
    virtual void _p40() = 0;
    virtual void _p41() = 0;
    virtual u32 play(void* handle, u32 id) = 0;
    u8 pad04[0x8A0];
    u8 disabled0;
    u8 disabled1;
};

struct AudioTrack {
    u32 _0;
    u32 _4;
    virtual ~AudioTrack();
    virtual void update();
    u32 _c;
    u32 _10;
    f32 value;
    u32 _18;
};

struct AmbienceSource {
    u8 pad00[0x24];
    f32 volume;
    u8 pad28[0x14];
    f32 getVolume() const { return volume; }
};

extern "C" {

extern u8 lbl_1_bss_4C4C[];
extern u8 lbl_1_bss_5118[];
extern AmbienceSource* lbl_1_bss_51C0;
extern u8 sInstance__Q25Audio7Manager[];
extern u8* sInstance__Q25Audio14RaceRSARPlayer;
extern u8 lbl_1_data_16610[];
extern u32 sStateFlags__Q26System9GameScene;
extern u8 spInstance__13MapObjManager[];

extern void __construct_array(u32, u32, u32, u32, u32);
extern void __destroy_arr(void*, void*, u32, u32);
extern u32 __ct__Q23EGG8DisposerFv(u32);
extern void __dt__Q23EGG8DisposerFv(void*, s32);
extern void __dl__FPv(u32);
extern u32 __nw__FUl(u32);
extern void DetachSound__Q34nw4r3snd11SoundHandleFv(void*);
extern u32 Stop__Q44nw4r3snd6detail10BasicSoundFi(u32, u32);
extern void BasicSound_SetVolume(void* sound, f32 volume, s32 frames);
extern void BasicSound_FadeIn(void* sound, s32 frames);
extern void BasicSound_SetPan(void* sound, f32 pan);
extern void AudioEchoMgr_setEcho(void* mgr, u32 idx, u32 frames, f32 vol);
extern void fn_1_1E9AC4(u32, u32, f32, u32);
extern void __ct__Q23EGG10AudioTrackFv(void* track);
extern f32 applyValueChange__Q23EGG10AudioTrackFUlf(u32 self, u32 stepCount, f32 vol);
extern void clampValue__Q23EGG10AudioTrackFff(void* track, f32 minVal, f32 maxVal);
extern f32 getWaterHeight__13MapObjManagerFv(void* mgr);
extern f32 getHeightAboveWater__13MapObjManagerFf(f32 y);

extern void* lbl_1_data_14E14[3];
u8* spInstance__12RaceAmbience;
extern u8 lbl_1_bss_4C69;

void* AudioRaceAmbienceMgr_disposer__dt(void* selfv, s32 flag);
struct RaceAmbienceCtor* AudioRaceAmbienceMgr_createInstance();
void AudioRaceAmbienceMgr_destroyInstance();
u32 AudioRaceAmbienceMgr_construct(struct RaceAmbienceCtor* self);
void* fn_1_1EB77C(u8* self, s32 flag);
__declspec(noinline) void* AudioRaceAmbienceMgr_destroy(void* self, s32 flag);
void AudioRaceAmbienceMgr_init(u8* self, u32 arg1);
void fn_1_1EB910(struct RaceAmbience* self);
void AudioRaceAmbienceMgr_update(u8* self);
void fn_1_1EBA60(struct RaceAmbience* self);
void AudioRaceAmbienceMgr_playIntroAmbience(struct RaceAmbience* self);
u32 playSound__12RaceAmbienceFUl(struct RaceAmbience* self, u32 id);
void fn_1_1EC9C0(struct RaceAmbience* self, u32 soundId, s32 frames);
void AudioRaceAmbienceMgr_playAmbience(struct RaceAmbience* self, u32 soundId, s32 playerIndex);
void AudioRaceAmbienceMgr_setAmbienceVolume(struct RaceAmbience* self, u32 soundId, u32 stepCount, s32 playerIndex, f32 volume);
void AudioRaceAmbienceMgr_setAllAmbiencesVolume(struct RaceAmbience* self, s32 playerIndex, u32 stepCount);
void AudioRaceAmbienceMgr_updateAmbiences(struct RaceAmbience* self);
void AudioRaceAmbienceMgr_updateVeniceAndRingMissionAmbiences(u8* self);
void fn_1_1ED1A8(u8* self);
struct AudioAmbience* AudioAmbience_construct(struct AudioAmbience* self);
struct AudioAmbience* AudioAmbience_destroy(struct AudioAmbience* self, s32 flag);
bool AudioAmbience_isPlayingSoundId(void* self, u32 soundId);
void AudioAmbience_playAmbience(struct AudioAmbience* self, s32 index, u32 soundId);
void AudioAmbience_resetVolume(struct AudioAmbience* self, s32 index);
f32 AudioAmbience_setVolume(struct AudioAmbience* self, s32 index, u32 stepCount, f32 volume);
void AudioAmbience_update(struct AudioAmbience* self);
void* fn_1_1ED62C(u8* self, u32 soundId, s32 player);

struct SoundHandle {
    void* sound;
    ~SoundHandle() { DetachSound__Q34nw4r3snd11SoundHandleFv(this); }
};

struct AmbienceSound {
    u8 pad00[0x90];
    u32 id;
};

struct AmbienceHandle {
    AmbienceSound* sound;
    bool IsAttachedSound() const { return sound != 0; }
    u32 GetId() const { return sound ? sound->id : (u32)-1; }
    void Stop(s32 frames) {
        if (sound) Stop__Q44nw4r3snd6detail10BasicSoundFi((u32)sound, frames);
    }
    void SetVolume(f32 vol, s32 frames) {
        if (sound) BasicSound_SetVolume(sound, vol, frames);
    }
    void FadeIn(s32 frames) {
        if (sound) BasicSound_FadeIn(sound, frames);
    }
};

struct AmbienceParam {
    u8 pad00[0x14];
    f32 volume;
    u8 pad18[4];
};

struct AmbienceSlot {
    AmbienceHandle handle;
    AmbienceParam params[4];
    bool IsPlayingSoundId(u32 soundId) {
        if (handle.IsAttachedSound() && soundId == handle.GetId()) {
            return true;
        }
        return false;
    }
    void SetVolume(u32 idx, u32 stepCount, f32 vol) {
        applyValueChange__Q23EGG10AudioTrackFUlf((u32)&params[idx], stepCount, vol);
    }
};
static_assert(sizeof(AmbienceSlot) == 0x74);

struct RaceAmbience {
    u8 pad00[0x10];
    u32 courseId;
    u8 introStep;
    u8 pad15[3];
    AmbienceHandle handle;
    AmbienceSlot slots[3];
    AmbienceHandle handle178;
    f32 waterHeight;
    u32 unk180;
    s32 waterDir;
    u8 unk188;
    u8 unk189;
    u8 pad18A[2];
    AmbienceHandle specialHandle;

    void stopAmbience(u32 soundId, u8 idx, u32 stepCount) {
        u8* p = *(u8**)lbl_1_bss_5118;
        if (p ? p[0x70] : 0) return;
        for (s32 j = 0; j < 3; j++) {
            if (slots[j].IsPlayingSoundId(soundId)) {
                slots[j].SetVolume(idx, stepCount, 0.0f);
                return;
            }
        }
    }
    void setAmbienceVol(u32 soundId, u8 idx, u32 stepCount, f32 vol) {
        u8* p = *(u8**)lbl_1_bss_5118;
        if (p ? p[0x70] : 0) return;
        for (s32 j = 0; j < 3; j++) {
            if (slots[j].IsPlayingSoundId(soundId)) {
                slots[j].SetVolume(idx, stepCount, vol);
                return;
            }
        }
    }
};

struct RaceAmbienceCtor {
    void* vtbl;
    u32 dispPad[4];
    u8 unk14;
    u8 pad15[3];
    u32 handle18;
    u8 arr[3 * 0x74];
    u32 handle178;
    u8 pad17C[0xC];
    u8 unk188;
    u8 unk189;
    u8 pad18A[2];
    u32 handle18C;
};

struct AudioAmbience {
    AmbienceHandle handle;
    AudioTrack tracks[4];
};

static inline void destroyHandle(SoundHandle* h) {
    h->~SoundHandle();
}

static inline void destroyAmbienceMembers(u8* self) {
    destroyHandle((SoundHandle*)(self + 0x18C));
    destroyHandle((SoundHandle*)(self + 0x178));
    __destroy_arr(self + 0x1C, (void*)AudioAmbience_destroy, 0x74, 3);
    destroyHandle((SoundHandle*)(self + 0x18));
}

static inline void destroyRaceAmbience(u8* self) {
    if (self == 0) {
        return;
    }
    *(void**)self = lbl_1_data_14E14;
    u8* inst = spInstance__12RaceAmbience;
    if (inst != 0) {
        spInstance__12RaceAmbience = 0;
        if (inst != 0) {
            destroyAmbienceMembers(inst);
            AudioRaceAmbienceMgr_disposer__dt(inst, -1);
            __dl__FPv((u32)inst);
        }
    }
    __dt__Q23EGG8DisposerFv(self, 0);
}

static inline void* destroyRaceAmbienceMgr(u8* self, s32 flag) {
    if (self != 0) {
        destroyAmbienceMembers(self);
        destroyRaceAmbience(self);
        if (flag > 0) {
            __dl__FPv((u32)self);
        }
    }
    return self;
}

static inline void destroyAmbienceLevel2(u8* inst2) {
    if (inst2 == 0) {
        return;
    }
    *(void**)inst2 = lbl_1_data_14E14;
    u8* inst3 = spInstance__12RaceAmbience;
    if (inst3 != 0) {
        spInstance__12RaceAmbience = 0;
        AudioRaceAmbienceMgr_destroy(inst3, 1);
    }
    __dt__Q23EGG8DisposerFv(inst2, 0);
}

static inline bool isSlotPlaying(const AmbienceHandle* h, u32 id) {
    if (h->IsAttachedSound() && h->GetId() == id) {
        return true;
    }
    return false;
}

static inline u8 isPaused() {
    u8* p = *(u8**)lbl_1_bss_5118;
    return p != 0 ? p[0x70] : 0;
}

// 1. 0x806fb720 | Audio::RaceAmbienceMgr::Disposer__dt
void* AudioRaceAmbienceMgr_disposer__dt(void* selfv, s32 flag) {
    u8* self = (u8*)selfv;
    if (self != 0) {
        *(void**)self = lbl_1_data_14E14;
        u8* inst = spInstance__12RaceAmbience;
        if (inst != 0) {
            spInstance__12RaceAmbience = 0;
            if (inst != 0) {
                destroyAmbienceMembers(inst);
                if (inst != 0) {
                    *(void**)inst = lbl_1_data_14E14;
                    u8* inst2 = spInstance__12RaceAmbience;
                    if (inst2 != 0) {
                        spInstance__12RaceAmbience = 0;
                        if (inst2 != 0) {
                            destroyAmbienceMembers(inst2);
                            destroyAmbienceLevel2(inst2);
                            __dl__FPv((u32)inst2);
                        }
                    }
                    __dt__Q23EGG8DisposerFv(inst, 0);
                }
                __dl__FPv((u32)inst);
            }
        }
        __dt__Q23EGG8DisposerFv(self, 0);
        if (flag > 0) {
            __dl__FPv((u32)self);
        }
    }
    return selfv;
}

// 2. 0x806fb8b8 | Audio::RaceAmbienceMgr::CreateInstance
RaceAmbienceCtor* AudioRaceAmbienceMgr_createInstance() {
    if (spInstance__12RaceAmbience == 0) {
        RaceAmbienceCtor* inst = (RaceAmbienceCtor*)__nw__FUl(0x190);
        if (inst != 0) {
            __ct__Q23EGG8DisposerFv((u32)inst);
            inst->vtbl = lbl_1_data_14E14;
            inst->unk14 = 0;
            inst->handle18 = 0;
            __construct_array((u32)inst->arr, (u32)AudioAmbience_construct, (u32)AudioAmbience_destroy, 0x74, 3);
            inst->handle178 = 0;
            inst->unk188 = 0;
            inst->unk189 = 0;
            inst->handle18C = 0;
        }
        spInstance__12RaceAmbience = (u8*)inst;
    }
    return (RaceAmbienceCtor*)spInstance__12RaceAmbience;
}

// 3. 0x806fb964 | Audio::RaceAmbienceMgr::DestroyInstance
void AudioRaceAmbienceMgr_destroyInstance() {
    u8* inst = spInstance__12RaceAmbience;
    if (inst != 0) {
        spInstance__12RaceAmbience = 0;
        if (inst != 0) {
            destroyAmbienceMembers(inst);
            if (inst != 0) {
                *(void**)inst = lbl_1_data_14E14;
                u8* inst2 = spInstance__12RaceAmbience;
                if (inst2 != 0) {
                    spInstance__12RaceAmbience = 0;
                    if (inst2 != 0) {
                        destroyAmbienceMembers(inst2);
                        destroyAmbienceLevel2(inst2);
                        __dl__FPv((u32)inst2);
                    }
                }
                __dt__Q23EGG8DisposerFv(inst, 0);
            }
            __dl__FPv((u32)inst);
        }
    }
}

// 4. 0x806fbab0 | Audio::RaceAmbienceMgr::__ct
u32 AudioRaceAmbienceMgr_construct(RaceAmbienceCtor* self) {
    __ct__Q23EGG8DisposerFv((u32)self);
    self->vtbl = lbl_1_data_14E14;
    self->unk14 = 0;
    self->handle18 = 0;
    __construct_array((u32)self->arr, (u32)AudioAmbience_construct, (u32)AudioAmbience_destroy, 0x74, 3);
    self->handle178 = 0;
    self->unk188 = 0;
    self->unk189 = 0;
    self->handle18C = 0;
    return (u32)self;
}

// 5. 0x806fbb30
void* fn_1_1EB77C(u8* self, s32 flag) {
    if (self != 0 && flag > 0) {
        __dl__FPv((u32)self);
    }
    return self;
}

// 6. 0x806fbb70 | Audio::RaceAmbienceMgr::__dt
__declspec(noinline) void* AudioRaceAmbienceMgr_destroy(void* self, s32 flag) {
    return destroyRaceAmbienceMgr((u8*)self, flag);
}

// 7. 0x806fbc90 | Audio::RaceAmbienceMgr::Init
void AudioRaceAmbienceMgr_init(u8* self, u32 arg1) {
    *(u32*)(self + 0x10) = arg1;
    lbl_1_bss_4C69 = *(u8*)((u8*)*(u32*)(lbl_1_bss_5118) + 0x4C);
    *(f32*)(self + 0x17C) = 0.0f;
    *(u32*)(self + 0x180) = 0;
    *(u32*)(self + 0x184) = 0;
}

// 8. 0x806fbcc4
void fn_1_1EB910(RaceAmbience* self) {
    self->handle.Stop(0);
}

// 9. 0x806fbcdc | Audio::RaceAmbienceMgr::Update
void AudioRaceAmbienceMgr_update(u8* self) {
    u8* race = *(u8**)lbl_1_bss_5118;
    u8 paused;
    u8 playing;
    if (race != 0) {
        paused = race[0x70];
    } else {
        paused = 0;
    }
    if (paused == 0) {
        s32 i = 0;
        u8* slot = self + 0x1C;
        do {
            AudioAmbience_update((AudioAmbience*)slot);
            i++;
            slot += 0x74;
        } while (i < 3);
    }
    s32 mode = *(s32*)(self + 0x10);
    switch (mode) {
    case 0x20:
        AudioRaceAmbienceMgr_updateVeniceAndRingMissionAmbiences((u8*)self);
        break;
    case 0x36: {
        playing = self[0x189];
        void* handle = *(void**)(self + 0x18C);
        if (handle != 0) {
            u32 sid;
            if (handle != 0) {
                sid = *(u32*)((u8*)handle + 0x90);
            } else {
                sid = (u32)-1;
            }
            if (sid == 0x281) {
                playing = 1;
            }
        }
        u8 prev = self[0x188];
        if (prev == 0 && playing == 1) {
            fn_1_1E9AC4(*(u32*)lbl_1_bss_4C4C, 0, 0.6f, 0x14);
        } else if (prev == 1 && playing == 0) {
            fn_1_1E9AC4(*(u32*)lbl_1_bss_4C4C, 0, 1.0f, 0x3C);
        }
        self[0x188] = playing;
        self[0x189] = 0;
        break;
    }
    }
}

// 10. 0x806fbe14
void fn_1_1EBA60(RaceAmbience* self) {
    if (self->handle.IsAttachedSound()) {
        self->handle.Stop(0x14);
    }
}

// 11. 0x806fbe30 | Audio::RaceAmbienceMgr::PlayIntroAmbience
void AudioRaceAmbienceMgr_playIntroAmbience(RaceAmbience* self) {
    self->introStep++;
    u8 step = self->introStep;
    if (step > 3) {
        AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x14, 0.0f);
        return;
    }
    bool isMirror = false;
    if ((sStateFlags__Q26System9GameScene & 4) != 0) {
        isMirror = true;
    }
    switch (self->courseId) {
    case 1:
        switch (step) {
        case 1:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, 0x28B);
            self->handle.SetVolume(0.3f, 0);
            self->handle.FadeIn(0x1E);
            break;
        case 2:
            self->handle.SetVolume(1.0f, 0x28);
            break;
        case 3:
            self->handle.SetVolume(0.01f, 0x78);
            break;
        }
        break;
    case 2:
        self->handle.Stop(0);
        playSound__12RaceAmbienceFUl(self, self->introStep + 0x294);
        break;
    case 3:
        switch (step) {
        case 1:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, 0x2D0);
            self->handle.SetVolume(0.4f, 0);
            self->handle.FadeIn(0x3C);
            AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x1E, 0.2f);
            break;
        case 2:
            self->handle.SetVolume(0.7f, 0x1E);
            AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x1E, 0.0f);
            break;
        case 3:
            self->handle.SetVolume(0.3f, 0x78);
            break;
        }
        break;
    case 4:
        switch (step) {
        case 1:
            playSound__12RaceAmbienceFUl(self, 0x2A3);
            self->handle.SetVolume(0.6f, 0);
            self->handle.FadeIn(0x1E);
            AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x1E, 0.15f);
            break;
        case 2:
            self->handle.Stop(0x2D);
            AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x1E, 0.0f);
            break;
        case 3:
            playSound__12RaceAmbienceFUl(self, 0x224);
            self->handle.SetVolume(0.7f, 0);
            self->handle.FadeIn(0x64);
            break;
        }
        break;
    case 5:
        switch (step) {
        case 1:
            playSound__12RaceAmbienceFUl(self, 0x2A8);
            self->handle.SetVolume(0.2f, 0);
            self->handle.FadeIn(0x1E);
            AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x1E, 0.2f);
            break;
        case 2:
            self->handle.SetVolume(0.5f, 0);
            AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x1E, 0.0f);
            break;
        case 3:
            self->handle.Stop(0x14);
            break;
        }
        break;
    case 6:
        switch (step) {
        case 1:
            playSound__12RaceAmbienceFUl(self, 0x224);
            self->handle.SetVolume(0.1f, 0);
            break;
        case 2:
            self->handle.SetVolume(0.3f, 0x14);
            break;
        case 3:
            self->handle.SetVolume(0.7f, 0x3C);
            break;
        }
        break;
    case 7:
        switch (step) {
        case 1:
            AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x1E, 0.23f);
            break;
        case 3:
            AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x1E, 0.0f);
            break;
        }
        break;
    case 8:
    case 58:
        self->handle.Stop(0);
        playSound__12RaceAmbienceFUl(self, self->introStep + 0x285);
        break;
    case 10:
        switch (step) {
        case 1:
            playSound__12RaceAmbienceFUl(self, 0x2DB);
            self->handle.SetVolume(0.1f, 0);
            break;
        case 2:
            self->handle.SetVolume(0.7f, 0x2D);
            break;
        case 3:
            self->handle.SetVolume(0.3f, 0x1E);
            break;
        }
        break;
    case 11: {
        u32 baseId = isMirror ? 0x2E2 : 0x2DF;
        switch (step) {
        case 1:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, baseId);
            break;
        case 2:
            playSound__12RaceAmbienceFUl(self, baseId + step - 1);
            break;
        case 3:
            playSound__12RaceAmbienceFUl(self, 0x2E1);
            break;
        }
        break;
    }
    case 12:
        switch (step) {
        case 1:
            AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x1E, 0.4f);
            break;
        case 2:
            AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x1E, 0.3f);
            break;
        case 3:
            AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x1E, 0.0f);
            break;
        }
        break;
    case 13:
        switch (step) {
        case 2:
            playSound__12RaceAmbienceFUl(self, 0x2F5 + (isMirror != false));
            self->handle.SetVolume(0.4f, 0);
            break;
        case 3:
            self->handle.Stop(0x3C);
            playSound__12RaceAmbienceFUl(self, 0x2FA);
            self->handle.SetVolume(0.3f, 0);
            break;
        }
        break;
    case 14:
        switch (step) {
        case 2:
            AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x1E, 0.3f);
            break;
        case 3:
            AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x1E, 0.0f);
            break;
        }
        break;
    case 15:
        switch (step) {
        case 2:
            playSound__12RaceAmbienceFUl(self, 0x2C5);
            self->handle.SetVolume(0.7f, 0);
            AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x1E, 0.15f);
            break;
        case 3:
            self->handle.Stop(0x1E);
            AudioEchoMgr_setEcho(lbl_1_bss_51C0, 0, 0x1E, 0.23f);
            break;
        }
        break;
    case 16:
        switch (step) {
        case 1:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, isMirror ? 0x361 : 0x35F);
            break;
        case 2:
            self->handle.Stop(0x1E);
            playSound__12RaceAmbienceFUl(self, 0x360);
            break;
        case 3:
            self->handle.Stop(0x1E);
            break;
        }
        break;
    case 17:
        switch (step) {
        case 1:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, 0x364 + (isMirror != false));
            break;
        }
        break;
    case 18:
        switch (step) {
        case 1:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, 0x367);
            self->handle.SetVolume(0.6f, 0);
            self->handle.FadeIn(0xA);
            break;
        case 2:
            self->handle.SetVolume(0.7f, 0);
            break;
        case 3:
            self->handle.SetVolume(1.0f, 0);
            break;
        }
        break;
    case 19:
        switch (step) {
        case 1:
            self->handle.Stop(0x1E);
            playSound__12RaceAmbienceFUl(self, 0x36F);
            break;
        case 2:
            self->handle.Stop(0x1E);
            playSound__12RaceAmbienceFUl(self, 0x370);
            self->handle.SetVolume(1.0f, 0);
            self->handle.FadeIn(0x3C);
            break;
        case 3:
            self->handle.SetVolume(0.5f, 0x78);
            playSound__12RaceAmbienceFUl(self, 0x371);
            break;
        }
        break;
    case 20:
        switch (step) {
        case 1:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, 0x379);
            self->handle.SetVolume(0.7f, 0);
            self->handle.FadeIn(0x1E);
            break;
        case 2:
            self->handle.SetVolume(0.6f, 0x1E);
            break;
        case 3:
            self->handle.SetVolume(1.0f, 0x1E);
            break;
        }
        break;
    case 22:
        switch (step) {
        case 1:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, isMirror ? 0x38A : 0x387);
            break;
        case 2:
        case 3:
            self->handle.Stop(0x1E);
            playSound__12RaceAmbienceFUl(self, self->introStep + 0x386);
            break;
        }
        break;
    case 23:
        switch (step) {
        case 1:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, 0x37D);
            break;
        case 2:
            self->handle.Stop(0x1E);
            playSound__12RaceAmbienceFUl(self, isMirror ? 0x380 : 0x37E);
            break;
        case 3:
            self->handle.Stop(0x1E);
            playSound__12RaceAmbienceFUl(self, 0x37F);
            break;
        }
        break;
    case 25:
        switch (step) {
        case 2:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, 0x33D);
            break;
        case 3:
            self->handle.Stop(0x1E);
            break;
        }
        break;
    case 26:
        switch (step) {
        case 3:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, 0x352);
            break;
        }
        break;
    case 27:
        switch (step) {
        case 2:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, 0x341);
            break;
        case 3:
            self->handle.Stop(0x1E);
            break;
        }
        break;
    case 28:
        switch (step) {
        case 1:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, 0x358);
            break;
        case 2:
        case 3:
            self->handle.Stop(0x1E);
            playSound__12RaceAmbienceFUl(self, self->introStep + 0x357);
            break;
        }
        break;
    case 29:
        switch (step) {
        case 1:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, 0x1EE);
            self->handle.SetVolume(0.8f, 0);
            self->handle.FadeIn(0x1E);
            break;
        case 2:
            self->handle.SetVolume(0.1f, 0x1E);
            break;
        case 3:
            self->handle.SetVolume(1.0f, 0x1E);
            break;
        }
        break;
    case 30:
        switch (step) {
        case 1:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, 0x338);
            break;
        }
        break;
    case 31:
        switch (step) {
        case 1:
            self->handle.Stop(0);
            playSound__12RaceAmbienceFUl(self, 0x326);
            break;
        }
        break;
    }
}

// 12. 0x806fcba0 | Audio::RaceAmbienceMgr::PlayGlobalSound
u32 playSound__12RaceAmbienceFUl(RaceAmbience* self, u32 id) {
    SoundPlayer42* player = *(SoundPlayer42**)sInstance__Q25Audio7Manager;
    if (player->disabled0 == 1) return 0;
    if (player->disabled1 == 1) return 0;
    if ((*(u8**)lbl_1_bss_5118)[0x70]) return 0;
    s32 state = *(s32*)(sInstance__Q25Audio14RaceRSARPlayer + 8);
    if (3 <= state && state <= 4) return 0;
    AmbienceHandle* handle;
    if (id == 0x281) handle = &self->specialHandle;
    else handle = &self->handle;
    u32 result = player->play(handle, id);
    u8 count = lbl_1_bss_4C69;
    f32 volume = 0.0f;
    for (u8 i = 0; i < count; i++) {
        volume += lbl_1_bss_51C0[i].getVolume();
    }
    volume /= (f32)count;
    if (handle->sound) BasicSound_SetVolume(handle->sound, volume, 0);
    return result;
}

// 13. 0x806fcd74
void fn_1_1EC9C0(RaceAmbience* self, u32 soundId, s32 frames) {
    if (soundId != self->handle.GetId()) return;
    self->handle.Stop(frames);
}

// 14. 0x806fcda8 | Audio::RaceAmbienceMgr::PlayAmbience
void AudioRaceAmbienceMgr_playAmbience(RaceAmbience* self, u32 soundId, s32 playerIndex) {
    u8* p = *(u8**)lbl_1_bss_5118;
    if (p ? p[0x70] : 0) return;
    for (s32 i = 0; i < 3; i++) {
        if (isSlotPlaying(&self->slots[i].handle, soundId)) {
            if (self->slots[i].params[playerIndex].volume > 0.0f) return;
            self->slots[i].params[playerIndex].volume = 1.0f;
            return;
        }
    }
    for (s32 i = 0; i < 3; i++) {
        if (!self->slots[i].handle.IsAttachedSound()) {
            ((SoundPlayer42*)*(u32*)sInstance__Q25Audio7Manager)->play(&self->slots[i].handle, soundId);
            self->slots[i].params[playerIndex].volume = 1.0f;
            return;
        }
    }
}

// 15. 0x806fcefc | Audio::RaceAmbienceMgr::SetAmbienceVolume
void AudioRaceAmbienceMgr_setAmbienceVolume(RaceAmbience* self, u32 soundId, u32 stepCount, s32 playerIndex, f32 volume) {
    u8* p = *(u8**)lbl_1_bss_5118;
    if (p ? p[0x70] : 0) return;
    for (s32 i = 0; i < 3; i++) {
        if (isSlotPlaying(&self->slots[i].handle, soundId)) {
            applyValueChange__Q23EGG10AudioTrackFUlf((u32)&self->slots[i].params[playerIndex], stepCount, volume);
            return;
        }
    }
    if (0.0f == volume) return;
}

// 16. 0x806fcfa0 | Audio::RaceAmbienceMgr::SetAllAmbiencesVolume
void AudioRaceAmbienceMgr_setAllAmbiencesVolume(RaceAmbience* self, s32 playerIndex, u32 stepCount) {
    if (isPaused()) return;
    for (s32 i = 0; i < 3; i++) {
        if (self->slots[i].handle.IsAttachedSound()) {
            self->slots[i].SetVolume(playerIndex, stepCount, 0.0f);
        }
    }
}

// 17. 0x806fd03c | Audio::RaceAmbienceMgr::UpdateAmbiences
void AudioRaceAmbienceMgr_updateAmbiences(RaceAmbience* self) {
    if (isPaused()) return;
    for (s32 i = 0; i < 3; i++) {
        AudioAmbience_update((AudioAmbience*)&self->slots[i]);
    }
}

// 18. 0x806fd0ac | Audio::RaceAmbienceMgr::UpdateVeniceAndRingMissionAmbiences
void AudioRaceAmbienceMgr_updateVeniceAndRingMissionAmbiences(u8* self) {
    if (isPaused()) return;
    u8* mapMgr = *(u8**)spInstance__13MapObjManager;
    if (*(u32*)(mapMgr + 0x50) == 0) return;
    f32 waterHeight = getWaterHeight__13MapObjManagerFv(mapMgr);
    f32 diff = waterHeight - *(f32*)(self + 0x17C);
    u32 soundId = 0xFFFFFFFF;
    s32 changed = 0;
    if (diff > 0.0f) {
        if (*(s32*)(self + 0x184) != 1) {
            *(s32*)(self + 0x184) = 1;
            changed = 1;
        }
        soundId = 0x309;
    } else if (diff < 0.0f) {
        if (*(s32*)(self + 0x184) != 2) {
            *(s32*)(self + 0x184) = 2;
            changed = 1;
        }
        soundId = 0x30A;
    } else {
        if (*(s32*)(self + 0x184) != 0) {
            *(s32*)(self + 0x184) = 0;
        }
    }
    *(f32*)(self + 0x17C) = waterHeight;
    if (soundId == 0xFFFFFFFF) return;
    f32 cNeg, cMin, cMax;
    cMax = 700.0f;
    cMin = 150.0f;
    cNeg = -1.0f;
    for (s32 i = 0; i < lbl_1_bss_4C69; i++) {
        s32 playerId = System::RaceConfig::spInstance->getHudPlayerId((u8)i);
        System::RaceManagerPlayer* player = System::RaceManager::spInstance->getPlayer((u8)playerId);
        if (player->hasFinished()) return;
        Kart::KartObject* kartObj = Kart::KartObjectManager::spInstance->getObject(playerId);
        if ((*(u32*)(*(*(u8***)kartObj + 1) + 0xC) & 0x6000) != 0) {
            ((RaceAmbience*)spInstance__12RaceAmbience)->stopAmbience(soundId, (u8)i, 0x1E);
            return;
        }
        if (changed != 0) {
            u32 otherId = (soundId == 0x30A) ? 0x309 : 0x30A;
            ((RaceAmbience*)spInstance__12RaceAmbience)->stopAmbience(otherId, (u8)i, 0x1E);
            AudioRaceAmbienceMgr_playAmbience((RaceAmbience*)spInstance__12RaceAmbience, soundId, (u8)i);
        }
        Kart::KartObject* kartObj2 = Kart::KartObjectManager::spInstance->getObject(playerId);
        EGG::Vector3f pos = kartObj2->getPos();
        f32 h = getHeightAboveWater__13MapObjManagerFf(pos.y);
        static const f32 sSlope = cNeg / (cMax - cMin);
        static const f32 sIntercept = -cMax * sSlope;
        h = sSlope * h;
        h = sIntercept + h;
        if (h < 0.0f) h = 0.0f;
        else if (h > 1.0f) h = 1.0f;
        ((RaceAmbience*)spInstance__12RaceAmbience)->setAmbienceVol(soundId, (u8)i, 0, h);
    }
}

u8 lbl_1_bss_4C69;

// 19. 0x806fd55c
void fn_1_1ED1A8(u8* self) {
    AmbienceHandle* handle = (AmbienceHandle*)(self + 0x18C);
    u8 state = self[0x189];
    if (handle->IsAttachedSound()) {
        if (handle->GetId() == 0x281)
            state = 1;
    }
    u8 flag = self[0x188];
    if (flag == 0 && state == 1) {
        fn_1_1E9AC4((u32)*(u8**)lbl_1_bss_4C4C, 0, 0.6f, 0x14);
    } else if (flag == 1 && state == 0) {
        fn_1_1E9AC4((u32)*(u8**)lbl_1_bss_4C4C, 0, 1.0f, 0x3C);
    }
    u8 zero = 0;
    self[0x188] = state;
    self[0x189] = zero;
}

// 20. 0x806fd624 | Audio::Ambience::__ct
AudioAmbience* AudioAmbience_construct(AudioAmbience* self) {
    self->handle.sound = 0;
    AudioTrack* end = self->tracks + 4;
    void* vtbl = lbl_1_data_16610;
    AudioTrack* t = self->tracks;
    do {
        __ct__Q23EGG10AudioTrackFv(t);
        *(void**)((u8*)t + 8) = vtbl;
        t++;
    } while (t < end);
    f32 z = 0.0f;
    self->tracks[0].value = z;
    self->tracks[1].value = z;
    self->tracks[2].value = z;
    self->tracks[3].value = z;
    return self;
}

// 21. 0x806fd6b0 | Audio::Ambience::__dt
AudioAmbience* AudioAmbience_destroy(AudioAmbience* self, s32 flag) {
    if (self != 0) {
        self->handle.Stop(0);
        f32 z = 0.0f;
        self->tracks[0].value = z;
        self->tracks[1].value = z;
        self->tracks[2].value = z;
        self->tracks[3].value = z;
        if (&self->handle != 0)
            DetachSound__Q34nw4r3snd11SoundHandleFv(&self->handle);
        if (flag > 0)
            __dl__FPv((u32)self);
    }
    return self;
}

// 22. 0x806fd73c | Audio::Ambience::IsPlayingSoundId
bool AudioAmbience_isPlayingSoundId(void* self, u32 soundId) {
    AmbienceHandle* h = (AmbienceHandle*)self;
    if (h->IsAttachedSound() && soundId == h->GetId()) {
        return true;
    }
    return false;
}

// 23. 0x806fd770 | Audio::Ambience::PlayAmbience
void AudioAmbience_playAmbience(AudioAmbience* self, s32 index, u32 soundId) {
    ((SoundPlayer42*)*(u8**)sInstance__Q25Audio7Manager)->play(self, soundId);
    self->tracks[index].value = 1.0f;
}

// 24. 0x806fd7d4 | Audio::Ambience::ResetVolume
void AudioAmbience_resetVolume(AudioAmbience* self, s32 index) {
    if (self->tracks[index].value > 0.0f) return;
    self->tracks[index].value = 1.0f;
}

// 25. 0x806fd800 | Audio::Ambience::SetVolume
f32 AudioAmbience_setVolume(AudioAmbience* self, s32 index, u32 stepCount, f32 volume) {
    return applyValueChange__Q23EGG10AudioTrackFUlf((u32)&self->tracks[index], stepCount, volume);
}

// 26. 0x806fd818 | Audio::Ambience::Update
void AudioAmbience_update(AudioAmbience* self) {
    if (sInstance__Q25Audio14RaceRSARPlayer[0x14] != 0) {
        return;
    }
    if (!self->handle.IsAttachedSound()) {
        return;
    }
    f32 totalVol = 0.0f;
    f32 vols[4];
    for (s32 i = 0; i < lbl_1_bss_4C69; i++) {
        self->tracks[i].update();
        clampValue__Q23EGG10AudioTrackFff(&self->tracks[i], 0.0f, 1.0f);
        vols[i] = self->tracks[i].value;
        totalVol += vols[i];
    }
    f32 avgVol = totalVol / lbl_1_bss_4C69;
    if (0.0f == avgVol) {
        if (self->handle.IsAttachedSound()) {
            Stop__Q44nw4r3snd6detail10BasicSoundFi((u32)self->handle.sound, 0);
        }
    }
    if (avgVol > 0.0f) {
        if (self->handle.IsAttachedSound()) {
            BasicSound_SetVolume(self->handle.sound, avgVol, 0);
        }
        f32 left = 0.0f;
        f32 right = left;
        switch (lbl_1_bss_4C69) {
            case 2:
                left = vols[0];
                right = vols[1];
                break;
            case 3:
                left = vols[0] + vols[2];
                right = 2.0f * vols[1];
                break;
            case 4:
                left = vols[0] + vols[2];
                right = vols[1] + vols[3];
                break;
        }
        f32 lNorm = left / totalVol;
        f32 rNorm = right / totalVol;
        f32 pan = rNorm - lNorm;
        if (self->handle.IsAttachedSound()) {
            BasicSound_SetPan(self->handle.sound, pan);
        }
    }
}

// 27. 0x806fd9e0
void* fn_1_1ED62C(u8* self, u32 soundId, s32 player) {
    if (soundId == 0x2E9 || soundId == 0x35B) {
        AmbienceHandle* h = (AmbienceHandle*)(self + 0x178);
        if (h->IsAttachedSound() && soundId == h->GetId()) {
            return 0;
        }
    }
    u32 ok = ((SoundPlayer42*)(*(void**)sInstance__Q25Audio7Manager))->play(self + 0x178, soundId);
    f32 pan = 0.0f;
    u8 count = lbl_1_bss_4C69;
    if ((u32)(count - 2) <= 2) {
        switch (player) {
            case 0:
            case 2:
                pan = -1.0f;
                break;
            case 1:
            case 3:
                pan = 1.0f;
                break;
        }
    }
    if (ok != 0 && ((AmbienceHandle*)(self + 0x178))->IsAttachedSound()) {
        BasicSound_SetPan(((AmbienceHandle*)(self + 0x178))->sound, pan);
    }
    return self + 0x178;
}

void* lbl_1_data_14E14[3] = { 0, 0, (void*)AudioRaceAmbienceMgr_disposer__dt };

} // extern "C"
