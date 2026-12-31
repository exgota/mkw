#include <rk_types.h>
#include <sound/LinkedRaceActor.hpp>

namespace nw4r {
namespace snd {

namespace detail {
struct BasicSound {
    void Stop(int fadeFrames);
    u8 _00[0x90];
    u32 mId; // 0x90
};
} // namespace detail

struct SoundHandle {
    detail::BasicSound* mSound;
    inline u32 id() const { return mSound ? mSound->mId : 0xffffffff; }
    inline void stop(int frames) {
        if (mSound) mSound->Stop(frames);
    }
};

class SoundStartable {
public:
    struct StartInfo;
    bool detail_StartSound(SoundHandle* handle, u32 id, const StartInfo* startInfo);
};

} // namespace snd
} // namespace nw4r

struct SoundSubject {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void _p6() = 0;
    virtual u32 getId() = 0; // 0x24
};

struct AudioStateMgr {
    u8 _00[0x10];
    s32 mState10; // 0x10
    u8 _14[0x2c];
    s32 mState40; // 0x40
};

struct ObjectActorAnimHead {
    void* vtable;
    u8 unk04[0x50];
    void* ambientTable;
    u8 unk58[0x28];
    nw4r::snd::SoundHandle handles[4];
    int count;
};

struct ObjectActorAnim : ObjectActorAnimHead, Audio::LinkedRaceActor {
};

extern "C" {

// External data / rodata / bss references
extern AudioStateMgr* lbl_1_bss_5118;
extern void* lbl_1_data_154B8[];
extern const f32 lbl_1_rodata_11F88; // 0.0f
extern const f32 lbl_1_rodata_11F8C;

// External function declarations
extern void __dl__FPv(void*);
extern void AudioRaceActor_update_807007CC(ObjectActorAnim*);
extern ObjectActorAnim* AudioRaceAnimActor_construct(ObjectActorAnim*);
extern void AudioLinkedRaceActor_link(Audio::LinkedRaceActor*, SoundSubject*, u16);
extern void* AudioLinkedRaceActor_unlink(Audio::LinkedRaceActor*);
extern s32 fn_1_1F2494(Audio::LinkedRaceActor*, u32, u32*, s32);
extern u32 AudioLinkedRaceActor_cannotPlaySounds(Audio::LinkedRaceActor* link);
extern u32 AudioManager_writeSeqVariable(nw4r::snd::SoundHandle*, s16, u32);
extern f32 BasicSound_SetVolume(nw4r::snd::detail::BasicSound*, u32, f32);

static inline nw4r::snd::SoundHandle* matchingHandle(ObjectActorAnim* self, u32 id) {
    nw4r::snd::SoundHandle* result = 0;
    for (int i = 0; i < 4; ++i) {
        if (self->handles[i].mSound && id == self->handles[i].id()) {
            result = &self->handles[i];
            break;
        }
    }
    return result;
}

static inline nw4r::snd::SoundHandle* chooseHandle(ObjectActorAnim* self, u32 id) {
    u32 ids[4];
    for (int i = 0; i < 4; ++i) {
        if (!self->handles[i].mSound) return &self->handles[i];
        ids[i] = self->handles[i].id();
    }
    int slot = fn_1_1F2494(&static_cast<Audio::LinkedRaceActor&>(*self), id, ids, 4);
    if (slot < 0) return 0;
    nw4r::snd::SoundHandle* handle = &self->handles[slot];
    handle->stop(0);
    return handle;
}

static inline nw4r::snd::SoundHandle* startHandle(ObjectActorAnim* self, u32 id) {
    if (AudioLinkedRaceActor_cannotPlaySounds(&static_cast<Audio::LinkedRaceActor&>(*self))) return 0;
    nw4r::snd::SoundHandle* handle = chooseHandle(self, id);
    if (handle) {
        reinterpret_cast<nw4r::snd::SoundStartable*>(self)->detail_StartSound(handle, id, 0);
        return handle;
    }
    return 0;
}

ObjectActorAnim* __ct__Q25Audio15ObjectActorAnimFv(ObjectActorAnim* self) {
    AudioRaceAnimActor_construct(self);
    self->vtable = lbl_1_data_154B8;
    self->ambientTable = lbl_1_data_154B8 + 7;
    *(void**)&static_cast<Audio::LinkedRaceActor&>(*self) = lbl_1_data_154B8 + 31;
    self->mActorType = 2;
    return self;
}

// 0x80702a44 (0x40B)
void* fn_1_1F2690(void* self, s32 flag) {
    if (self != 0 && flag > 0) {
        __dl__FPv(self);
    }
    return self;
}

// 0x80702a84 (0x70B) | Audio::ObjectActorAnim::Link
// vtable: lbl_1_data_154B8+0x138
void AudioObjectActorAnim_link(ObjectActorAnim* self, SoundSubject* subject, u32 arg2) {
    if ((s32)arg2 == 0) {
        arg2 = subject->getId();
    }
    if (!self->mIsLinked) {
        AudioLinkedRaceActor_link(&static_cast<Audio::LinkedRaceActor&>(*self), subject, (u16)arg2);
    }
}

// 0x80702af4 (0x8B) | Audio::ObjectActorAnim::Unlink
// vtable: lbl_1_data_154B8+0x13C
#pragma dont_inline on
void* AudioObjectActorAnim_unlink(ObjectActorAnim* self) {
    return AudioLinkedRaceActor_unlink(&static_cast<Audio::LinkedRaceActor&>(*self));
}
#pragma dont_inline reset

// 0x80702afc (0x4B) | Audio::ObjectActorAnim::Update
// vtable: lbl_1_data_154B8+0x120
#pragma dont_inline on
void AudioObjectActorAnim_update(ObjectActorAnim* self) {
    AudioRaceActor_update_807007CC(self);
    return;
}
#pragma dont_inline reset

// 0x80702b00 (0x5A4B) | Audio::ObjectActorAnim::StartSoundLimited
// vtable: lbl_1_data_154B8+0xE0
nw4r::snd::SoundHandle* AudioObjectActorAnim_startSoundLimited(ObjectActorAnim* self, u32 soundId, f32 param) {
    if (self->mIsDisabled) return 0;
    switch (self->mObjectId) {
    case 0xCD:
        if (soundId == 0x23C && matchingHandle(self, soundId)) return 0;
        break;
    case 0x193:
        if (soundId == 0x28F && matchingHandle(self, soundId)) return 0;
        break;
    case 0x199:
        switch (soundId) {
        case 0x249:
            if (matchingHandle(self, soundId)) return 0;
            break;
        case 0x24A:
            if (nw4r::snd::SoundHandle* h = matchingHandle(self, 0x249)) h->stop(0);
            break;
        }
        break;
    case 0x196:
        if (soundId == 0x22C) {
            AudioStateMgr* mgr = lbl_1_bss_5118;
            if (mgr->mState10 == 0x11 && mgr->mState40 == 2) return 0;
        }
        break;
    }
    nw4r::snd::SoundHandle* handle = startHandle(self, soundId);
    if (handle) {
        switch (self->mObjectId) {
        case 0x1A3:
            if (soundId == 0x27E) {
                f32 maxV = lbl_1_rodata_11F8C;
                if (param > maxV) param = maxV;
                else {
                    f32 minV = lbl_1_rodata_11F88;
                    if (param < minV) param = minV;
                }
                if (handle->mSound) BasicSound_SetVolume(handle->mSound, 0, param);
            }
            break;
        case 0x1AB:
            if (soundId == 0x24E) {
                AudioManager_writeSeqVariable(handle, (s16)param, 0);
            }
            break;
        }
    }
    return handle;
}

} // extern "C"

extern "C" {
void detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv(...);
void fn_1_1F0374(...);
void AudioRaceActor_updateBRASDFrame_80700754(...);
void AudioActor_4_setPosition(...);
void AudioRaceActor_startSound_80701154(...);
void fn_1_1F0E14(...);
void AudioRaceActor_startSound_807011E0(...);
void AudioRaceAnimActor_holdSound_80701260(...);
void fn_1_1F0EC0(...);
void fn_1_1F0F34(...);
void AudioRaceActor_holdSound_80701300(...);
void fn_1_1F0FCC(...);
void AudioRaceActor_stopAllSound_807016FC(...);
void AudioRaceActor_getPosition_80701760(...);
void AudioRaceActor_updateUserParam_80701768(...);
void AudioRaceActor_updateUserParam2_8070177C(...);
void AudioRaceActor_detail_UpdateAmbientArg_80701794(...);
void AudioActor_4_tryStartSound_807017F8(...);
void AudioActor_4_tryStartSound_80701884(...);
void AudioActor_4_tryStartSound_80701910(...);
void AudioActor_4_tryStopAndStartSound_807019D0(...);
void AudioActor_4_tryStopAndStartSound_80701A64(...);
void AudioActor_4_tryStopAndStartSound_80701AF8(...);
void AudioActor_4_tryHoldSound_80701BB4(...);
void AudioActor_4_tryHoldSound_u32_handleId_(...);
void AudioActor_4_tryHoldSound_80701C9C(...);
void AudioActor_4_tryHoldSound_u3l_handleId_(...);
void AudioActor_4_tryHoldSound_80701D84(...);
void AudioActor_4_tryHoldSound_str_handleId_(...);
void AudioActor_4_tryPrepareSound_80702014(...);
void AudioActor_4_tryStopAndPrepareSound_807021EC(...);
void AudioActor_4_tryPrepareSound_807020A0(...);
void AudioActor_4_tryStopAndPrepareSound_80702280(...);
void AudioActor_4_tryPrepareSound_8070212C(...);
void AudioActor_4_tryStopAndPrepareSound_80702314(...);
void AudioRaceActor_detail_UpdateAmbientArg_807025C8(...);
void AudioRaceActor_updateBRASDFrame_807025D8(...);
void AudioRaceActor_setupBRASD(...);
void AudioRaceActor_holdSound_807025E8(...);
void AudioRaceActor_holdSound_807025F0(...);
void AudioRaceActor_startSound_807025F8(...);
void AudioRaceActor_startSound_80702600(...);
void AudioRaceAnimActor_stopSound(...);
void AudioRaceAnimActor_holdSound_80702610(...);
void AudioRaceActor_stopAllSound_80702628(...);
void AudioRaceActor_updateUserParam2_80702650(...);
void AudioRaceActor_updateUserParam_80702658(...);
void AudioRaceActor_reset(...);
void AudioRaceActor_getPosition_80702668(...);
void AudioLinkedRaceActor_setSoundParams(...);
void AudioObjectActorAnim_holdSoundLimited(...);
void AudioObjectActorAnim_startNewSoundLimited(...);
void AudioObjectActorAnim_startSound(...);
void AudioObjectActorAnim_setupSound(...);
void AudioObjectActorAnim_disableConditional(...);
void AudioObjectActorAnim_updateUserParam3(...);
void AudioObjectActorAnim_destroy(...);
void AudioObjectActorAnim_destroy_thunk(...);
void AudioObjectActorAnim_startSound_thunk(...);
void AudioObjectActorAnim_startNewSoundLimited_thunk(...);
void AudioObjectActorAnim_holdSoundLimited_thunk(...);
void AudioObjectActorAnim_startSoundLimited_thunk(...);
void AudioObjectActorAnim_updateUserParam3_thunk(...);
void AudioObjectActorAnim_disableConditional_thunk(...);
void AudioObjectActorAnim_update_thunk(...);
void AudioObjectActorAnim_unlink_thunk(...);
void AudioObjectActorAnim_link_thunk(...);
void AudioKartActor_reset(...);
void detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo(...);
void detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc(...);

void* lbl_1_data_154B8[80] = {
    0, 0, (void*)AudioObjectActorAnim_destroy,
    (void*)detail_SetupSound__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlbPCQ44nw4r3snd14SoundStartable9StartInfo, (void*)detail_ConvertLabelStringToSoundId__Q34nw4r3snd10SoundActorFPCc, (void*)AudioObjectActorAnim_setupSound,
    (void*)detail_SetupSoundWithAmbientInfo__Q34nw4r3snd10SoundActorFPQ34nw4r3snd11SoundHandleUlPCQ44nw4r3snd14SoundStartable9StartInfoPQ54nw4r3snd6detail10BasicSound11AmbientInfoPv, 0, 0,
    (void*)AudioObjectActorAnim_destroy_thunk, (void*)AudioRaceActor_detail_UpdateAmbientArg_807025C8, (void*)AudioRaceActor_detail_UpdateAmbientArg_80701794,
    (void*)AudioActor_4_setPosition, (void*)AudioActor_4_tryStartSound_807017F8, (void*)AudioActor_4_tryStopAndStartSound_807019D0,
    (void*)AudioActor_4_tryStartSound_80701884, (void*)AudioActor_4_tryStopAndStartSound_80701A64, (void*)AudioActor_4_tryStartSound_80701910,
    (void*)AudioActor_4_tryStopAndStartSound_80701AF8, (void*)AudioActor_4_tryHoldSound_80701BB4, (void*)AudioActor_4_tryHoldSound_u32_handleId_,
    (void*)AudioActor_4_tryHoldSound_80701C9C, (void*)AudioActor_4_tryHoldSound_u3l_handleId_, (void*)AudioActor_4_tryHoldSound_80701D84,
    (void*)AudioActor_4_tryHoldSound_str_handleId_, (void*)AudioActor_4_tryPrepareSound_80702014, (void*)AudioActor_4_tryStopAndPrepareSound_807021EC,
    (void*)AudioActor_4_tryPrepareSound_807020A0, (void*)AudioActor_4_tryStopAndPrepareSound_80702280, (void*)AudioActor_4_tryPrepareSound_8070212C,
    (void*)AudioActor_4_tryStopAndPrepareSound_80702314, 0, 0,
    (void*)AudioObjectActorAnim_link_thunk, (void*)AudioObjectActorAnim_unlink_thunk, (void*)AudioObjectActorAnim_update_thunk,
    (void*)AudioRaceActor_getPosition_80702668, (void*)AudioRaceActor_reset, (void*)AudioRaceActor_updateUserParam_80702658,
    (void*)AudioRaceActor_updateUserParam2_80702650, (void*)AudioObjectActorAnim_disableConditional_thunk, (void*)AudioObjectActorAnim_updateUserParam3_thunk,
    (void*)AudioLinkedRaceActor_setSoundParams, (void*)AudioObjectActorAnim_startSoundLimited_thunk, (void*)AudioObjectActorAnim_holdSoundLimited_thunk,
    (void*)AudioRaceActor_stopAllSound_80702628, (void*)AudioObjectActorAnim_startNewSoundLimited_thunk, (void*)AudioObjectActorAnim_startSound_thunk,
    (void*)AudioRaceAnimActor_holdSound_80702610, (void*)AudioRaceAnimActor_stopSound, (void*)AudioRaceActor_startSound_807025F8,
    (void*)AudioRaceActor_startSound_80702600, (void*)AudioRaceActor_holdSound_807025E8, (void*)AudioRaceActor_holdSound_807025F0,
    (void*)AudioRaceActor_setupBRASD, (void*)AudioRaceActor_updateBRASDFrame_807025D8, (void*)AudioObjectActorAnim_startSoundLimited,
    (void*)AudioObjectActorAnim_startNewSoundLimited, (void*)AudioObjectActorAnim_holdSoundLimited, (void*)AudioRaceActor_stopAllSound_807016FC,
    (void*)AudioRaceActor_startSound_80701154, (void*)AudioRaceActor_startSound_807011E0, (void*)fn_1_1F0EC0,
    (void*)AudioRaceActor_holdSound_80701300, (void*)AudioKartActor_reset, (void*)AudioRaceActor_getPosition_80701760,
    (void*)AudioRaceActor_updateUserParam_80701768, (void*)AudioRaceActor_updateUserParam2_8070177C, (void*)AudioObjectActorAnim_disableConditional,
    (void*)AudioObjectActorAnim_updateUserParam3, (void*)fn_1_1F0374, (void*)AudioRaceActor_updateBRASDFrame_80700754,
    (void*)AudioObjectActorAnim_update, (void*)AudioObjectActorAnim_startSound, (void*)fn_1_1F0E14,
    (void*)AudioRaceAnimActor_holdSound_80701260, (void*)fn_1_1F0F34, (void*)fn_1_1F0FCC,
    (void*)AudioObjectActorAnim_link, (void*)AudioObjectActorAnim_unlink,
};
}
