#include <rk_types.h>

namespace nw4r {
namespace snd {

class SoundHandle {
public:
    void DetachSound();
    void* mSound;
};

namespace detail {

class AnimEventPlayer {
public:
    ~AnimEventPlayer();
    u8 _00[0xc];
};

class AnimSoundImpl {
public:
    ~AnimSoundImpl();
    u8 _00[0x28];
};

struct AnimSoundWrapper {
    AnimSoundImpl mBase;
    AnimEventPlayer mEventPlayers[2]; // 0x28
    u8 _40[0x44 - 0x40];
};

} // namespace detail
} // namespace snd
} // namespace nw4r

struct ObjectActorAnimLayout {
    u8 _00[0x80];
    nw4r::snd::SoundHandle mHandles[4];       // 0x80
    s32 mHandleCount;                         // 0x90
    u8 mLinkedRaceActor[0x20];                // 0x94
    nw4r::snd::detail::AnimSoundWrapper mAnim; // 0xb4
    nw4r::snd::SoundHandle mAnimHandle;       // 0xf8
};

extern "C" {
void __destroy_arr(void*, void (*)(), int, int);
void AudioLinkedRaceActor_destroy(void*, int);
void fn_1_1E73CC();
void Audio3DActor_destroy_80210530(void*, int);
void __dl__FPv(void*);

__declspec(noinline) ObjectActorAnimLayout* AudioObjectActorAnim_destroy(ObjectActorAnimLayout* self, int freeMemory) {
    if (self) {
        if (self) {
            nw4r::snd::SoundHandle* handle = &self->mAnimHandle;
            if (handle) handle->DetachSound();
            if (self) {
                self->mAnim.~AnimSoundWrapper();
                if (self) {
                    AudioLinkedRaceActor_destroy(self->mLinkedRaceActor, 0);
                    if (self) {
                        __destroy_arr(self->mHandles, fn_1_1E73CC, 4, 4);
                        Audio3DActor_destroy_80210530(self, 0);
                    }
                }
            }
        }
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

void AudioObjectActorAnim_startSound(u8*, u32);
void* AudioObjectActorAnim_startNewSoundLimited(u8*, u32, f32);
void* AudioObjectActorAnim_holdSoundLimited(u8*, u32, f32);
void* AudioObjectActorAnim_startSoundLimited(u8*, u32, f32);
void AudioObjectActorAnim_updateUserParam3(u8*);
void AudioObjectActorAnim_disableConditional(u8*);
void AudioObjectActorAnim_update(u8*);
void* AudioObjectActorAnim_unlink(u8*);
void AudioObjectActorAnim_link(u8*, void*, u32);

// 0x8070408c (0x8B) | Audio::ObjectActorAnim::__dt(thunk)
// vtable: lbl_1_data_154B8+0x24
ObjectActorAnimLayout* AudioObjectActorAnim_destroy_thunk(u8* self, int arg1) {
    return AudioObjectActorAnim_destroy(reinterpret_cast<ObjectActorAnimLayout*>(self - 0x54), arg1);
}

// 0x80704094 (0x8B) | Audio::ObjectActorAnim::StartSound(thunk)
// vtable: lbl_1_data_154B8+0xBC
void AudioObjectActorAnim_startSound_thunk(u8* self, u32 arg1) {
    AudioObjectActorAnim_startSound(self - 0x94, arg1);
}

// 0x8070409c (0x8B) | Audio::ObjectActorAnim::StartNewSoundLimited(thunk)
// vtable: lbl_1_data_154B8+0xB8
void* AudioObjectActorAnim_startNewSoundLimited_thunk(u8* self, u32 arg1, f32 farg0) {
    return AudioObjectActorAnim_startNewSoundLimited(self - 0x94, arg1, farg0);
}

// 0x807040a4 (0x8B) | Audio::ObjectActorAnim::HoldSoundLimited(thunk)
// vtable: lbl_1_data_154B8+0xB0
void* AudioObjectActorAnim_holdSoundLimited_thunk(u8* self, u32 arg1, f32 farg0) {
    return AudioObjectActorAnim_holdSoundLimited(self - 0x94, arg1, farg0);
}

// 0x807040ac (0x8B) | Audio::ObjectActorAnim::StartSoundLimited(thunk)
// vtable: lbl_1_data_154B8+0xAC
void* AudioObjectActorAnim_startSoundLimited_thunk(u8* self, u32 arg1, f32 farg0) {
    return AudioObjectActorAnim_startSoundLimited(self - 0x94, arg1, farg0);
}

// 0x807040b4 (0x8B) | Audio::ObjectActorAnim::UpdateUserParam3(thunk)
// vtable: lbl_1_data_154B8+0xA4
void AudioObjectActorAnim_updateUserParam3_thunk(u8* self) {
    AudioObjectActorAnim_updateUserParam3(self - 0x94);
}

// 0x807040bc (0x8B) | Audio::ObjectActorAnim::DisableConditional(thunk)
// vtable: lbl_1_data_154B8+0xA0
void AudioObjectActorAnim_disableConditional_thunk(u8* self) {
    AudioObjectActorAnim_disableConditional(self - 0x94);
}

// 0x807040c4 (0x8B) | Audio::ObjectActorAnim::Update(thunk)
// vtable: lbl_1_data_154B8+0x8C
void AudioObjectActorAnim_update_thunk(u8* self) {
    AudioObjectActorAnim_update(self - 0x94);
}

// 0x807040cc (0x8B) | Audio::ObjectActorAnim::Unlink(thunk)
// vtable: lbl_1_data_154B8+0x88
void* AudioObjectActorAnim_unlink_thunk(u8* self) {
    return AudioObjectActorAnim_unlink(self - 0x94);
}

// 0x807040d4 (0x8B) | Audio::ObjectActorAnim::Link(thunk)
// vtable: lbl_1_data_154B8+0x84
void AudioObjectActorAnim_link_thunk(u8* self, void* arg1, u32 arg2) {
    AudioObjectActorAnim_link(self - 0x94, arg1, arg2);
}

}
