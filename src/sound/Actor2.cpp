// TU: sound/Actor2.cpp
// .text: 0x80705468..0x80706f3c (6868 bytes, 46 functions)
// Audio::ItemActor methods + Audio::Actor<1> / Audio::Actor<2> template methods
// Symbol/class names referenced from Pulsar (MIT, read-only)

#include <rk_types.h>

namespace nw4r {
namespace snd {

namespace detail {
class BasicSound {
public:
    void Stop(int fadeFrames);

    u8 _pad00[0x90];
    u32 mId;
};
} // namespace detail

class SoundHandle {
public:
    detail::BasicSound* mSound;

    inline bool IsAttachedSound() const {
        return mSound != 0;
    }

    inline u32 GetId() const {
        return IsAttachedSound() ? mSound->mId : 0xFFFFFFFFu;
    }

    inline void Stop(s32 fadeFrames) {
        if (IsAttachedSound()) {
            mSound->Stop(fadeFrames);
        }
    }
};

class SoundArchive {
public:
    u32 ConvertLabelStringToSoundId(const char* label) const;
};

class SoundArchivePlayer {
public:
    const SoundArchive* GetSoundArchive() const;
};

class SoundStartable {
public:
    struct StartInfo;
    u32 detail_PrepareSound(SoundHandle* handle, u32 soundId, const StartInfo* startInfo);
    u32 detail_StartSound(SoundHandle* handle, u32 soundId, const StartInfo* startInfo);
};

class Sound3DActor : public SoundStartable {
public:
    void at_0x0c(void* arg1, detail::BasicSound* sound);
};

} // namespace snd
} // namespace nw4r

extern "C" {

// External data / bss references
extern u8 lbl_1_bss_5178[];
extern nw4r::snd::SoundArchivePlayer* lbl_80386D98;

// External function declarations
extern u32 AudioLinkedRaceActor_cannotPlaySounds(void*);
extern void fn_1_1F25B8(void*);
extern void Sound3DActor_SetVelocity(void*, const void*);
extern u32 SoundStartable_detail_HoldSound(void*, void*, u32, const void*);

} // extern "C"

struct _VC_2C {
    virtual void _p0() = 0;
    virtual void _p1() = 0;
    virtual void _p2() = 0;
    virtual void _p3() = 0;
    virtual void _p4() = 0;
    virtual void _p5() = 0;
    virtual void _p6() = 0;
    virtual void _p7() = 0;
    virtual void _p8() = 0;
    virtual void call() = 0;
};

template <s32 N>
struct _AudioActor : nw4r::snd::Sound3DActor {
    u8 _pad00[0x60];
    u32 mUserParam; // 0x60
    f32 mPos[3];    // 0x64
    u8 _pad70[0x10];
    nw4r::snd::SoundHandle mHandles[N];
    s32 mCount;

    inline nw4r::snd::SoundHandle* getFreeHandle() {
        for (s32 i = 0; i < mCount; i++) {
            if (!mHandles[i].IsAttachedSound()) {
                return &mHandles[i];
            }
        }
        return 0;
    }

    inline nw4r::snd::SoundHandle* getHandleById(u32 soundId) {
        for (s32 i = 0; i < mCount; i++) {
            if (mHandles[i].GetId() == soundId) {
                return &mHandles[i];
            }
        }
        return 0;
    }

    inline nw4r::snd::SoundHandle* getAndStopHandle(s32 idx) {
        if (idx < N) {
            nw4r::snd::SoundHandle* h = &mHandles[idx];
            if (h->IsAttachedSound()) {
                h->Stop(0);
            }
            return h;
        }
        return 0;
    }

    inline nw4r::snd::SoundHandle* getHandleNoStop(s32 idx) {
        if (idx < N) {
            return &mHandles[idx];
        }
        return 0;
    }
};

struct _ItemActor : _AudioActor<2> {
    u8 mLinkedRaceActor[1]; // 0x8c
};

#define DEFINE_TRY_FREE(NAME, N, METHOD) \
    nw4r::snd::SoundHandle* NAME(_AudioActor<N>* self, u32 id) { \
        nw4r::snd::SoundHandle* h = self->getFreeHandle(); \
        if (h != 0) { \
            self->METHOD(h, id, 0); \
            return h; \
        } \
        return 0; \
    }

#define DEFINE_TRY_FREE_LABEL(NAME, N, METHOD) \
    nw4r::snd::SoundHandle* NAME(_AudioActor<N>* self, const char* label) { \
        u32 id = lbl_80386D98->GetSoundArchive()->ConvertLabelStringToSoundId(label); \
        if (id != 0xFFFFFFFFu) { \
            nw4r::snd::SoundHandle* h = self->getFreeHandle(); \
            if (h != 0) { \
                self->METHOD(h, id, 0); \
                return h; \
            } \
        } \
        return 0; \
    }

#define DEFINE_TRY_STOP_IDX(NAME, N, METHOD) \
    nw4r::snd::SoundHandle* NAME(_AudioActor<N>* self, u32 id, s32 idx) { \
        nw4r::snd::SoundHandle* h = self->getAndStopHandle(idx); \
        if (h != 0) { \
            self->METHOD(h, id, 0); \
            return h; \
        } \
        return 0; \
    }

#define DEFINE_TRY_STOP_LABEL_IDX(NAME, N, METHOD) \
    nw4r::snd::SoundHandle* NAME(_AudioActor<N>* self, const char* label, s32 idx) { \
        u32 id = lbl_80386D98->GetSoundArchive()->ConvertLabelStringToSoundId(label); \
        if (id != 0xFFFFFFFFu) { \
            nw4r::snd::SoundHandle* h = self->getAndStopHandle(idx); \
            if (h != 0) { \
                self->METHOD(h, id, 0); \
                return h; \
            } \
        } \
        return 0; \
    }

#define DEFINE_TRY_HOLD(NAME, N) \
    nw4r::snd::SoundHandle* NAME(_AudioActor<N>* self, u32 id) { \
        nw4r::snd::SoundHandle* h = self->getHandleById(id); \
        if (h == 0) { \
            h = self->getFreeHandle(); \
        } \
        if (h != 0) { \
            SoundStartable_detail_HoldSound(self, h, id, 0); \
            return h; \
        } \
        return 0; \
    }

#define DEFINE_TRY_HOLD_LABEL(NAME, N) \
    nw4r::snd::SoundHandle* NAME(_AudioActor<N>* self, const char* label) { \
        u32 id = lbl_80386D98->GetSoundArchive()->ConvertLabelStringToSoundId(label); \
        if (id != 0xFFFFFFFFu) { \
            nw4r::snd::SoundHandle* h = self->getHandleById(id); \
            if (h == 0) { \
                h = self->getFreeHandle(); \
            } \
            if (h != 0) { \
                SoundStartable_detail_HoldSound(self, h, id, 0); \
                return h; \
            } \
        } \
        return 0; \
    }

#define DEFINE_TRY_HOLD_IDX(NAME, N) \
    nw4r::snd::SoundHandle* NAME(_AudioActor<N>* self, u32 id, s32 idx) { \
        nw4r::snd::SoundHandle* h = self->getHandleNoStop(idx); \
        if (h != 0) { \
            SoundStartable_detail_HoldSound(self, h, id, 0); \
            return h; \
        } \
        return 0; \
    }

#define DEFINE_TRY_HOLD_LABEL_IDX(NAME, N) \
    nw4r::snd::SoundHandle* NAME(_AudioActor<N>* self, const char* label, s32 idx) { \
        u32 id = lbl_80386D98->GetSoundArchive()->ConvertLabelStringToSoundId(label); \
        if (id != 0xFFFFFFFFu) { \
            nw4r::snd::SoundHandle* h = self->getHandleNoStop(idx); \
            if (h != 0) { \
                SoundStartable_detail_HoldSound(self, h, id, 0); \
                return h; \
            } \
        } \
        return 0; \
    }

extern "C" {

// 0x80705468 (0x64B) | Audio::ItemActor::StopAllSound
void AudioItemActor_stopAllSound(_AudioActor<2>* self, s32 fadeFrames) {
    for (s32 i = 0; i < 2; i++) {
        self->mHandles[i].Stop(fadeFrames);
    }
}

// 0x807054cc (0x74B) | Audio::ItemActor::StartSound
bool AudioItemActor_startSound_807054CC(_ItemActor* self, u32 soundId, nw4r::snd::SoundHandle* handle) {
    if (AudioLinkedRaceActor_cannotPlaySounds(self->mLinkedRaceActor)) {
        return false;
    }
    return self->detail_StartSound(handle, soundId, 0) == 0;
}

// 0x80705540 (0x80B) | Audio::ItemActor::StartSound(StartInfo)
bool AudioItemActor_startSound_80705540(_ItemActor* self, u32 soundId, nw4r::snd::SoundHandle* handle, const nw4r::snd::SoundStartable::StartInfo* startInfo) {
    if (AudioLinkedRaceActor_cannotPlaySounds(self->mLinkedRaceActor)) {
        return false;
    }
    return self->detail_StartSound(handle, soundId, startInfo) == 0;
}

// 0x807055c0 (0x74B) | Audio::ItemActor::HoldSound
bool AudioItemActor_holdSound_807055C0(_ItemActor* self, u32 soundId, nw4r::snd::SoundHandle* handle) {
    if (AudioLinkedRaceActor_cannotPlaySounds(self->mLinkedRaceActor)) {
        return false;
    }
    return SoundStartable_detail_HoldSound(self, handle, soundId, 0) == 0;
}

// 0x80705634 (0x80B) | Audio::ItemActor::HoldSound(StartInfo)
bool AudioItemActor_holdSound_80705634(_ItemActor* self, u32 soundId, nw4r::snd::SoundHandle* handle, const void* startInfo) {
    if (AudioLinkedRaceActor_cannotPlaySounds(self->mLinkedRaceActor)) {
        return false;
    }
    return SoundStartable_detail_HoldSound(self, handle, soundId, startInfo) == 0;
}

// 0x807056b4 (0x40B) | Audio::ItemActor::Reset
void AudioItemActor_reset(_ItemActor* self) {
    fn_1_1F25B8(self->mLinkedRaceActor);
    Sound3DActor_SetVelocity(self, lbl_1_bss_5178);
}

// 0x807056f4 (0x8B) | Audio::ItemActor::GetPosition
void* AudioItemActor_getPosition(_ItemActor* self) {
    return self->mPos;
}

// 0x807056fc (0x14B) | Audio::ItemActor::UpdateUserParam
void AudioItemActor_updateUserParam(_ItemActor* self, u32 arg1) {
    u32 v0 = self->mUserParam;
    v0 = v0 & 0xFFFFFFF0u;
    v0 = v0 | arg1;
    self->mUserParam = v0;
}

// 0x80705710 (0x18B) | Audio::ItemActor::UpdateUserParam2
void AudioItemActor_updateUserParam2(_ItemActor* self, u32 arg1) {
    u32 v1 = self->mUserParam;
    u32 v0 = arg1 << 4;
    v1 = (v1 & 0xFFFFFF0Fu);
    v1 = v1 | v0;
    self->mUserParam = v1;
}

// 0x80705728 (0x64B) | Audio::ItemActor::detail_UpdateAmbientArg
void AudioItemActor_detail_UpdateAmbientArg(_ItemActor* self, void* arg1, nw4r::snd::detail::BasicSound* arg2) {
    reinterpret_cast<_VC_2C*>(self->mLinkedRaceActor)->call();
    self->at_0x0c(arg1, arg2);
}

// Audio::Actor<1>
DEFINE_TRY_FREE(fn_1_1F53D8, 1, detail_StartSound)
DEFINE_TRY_FREE(fn_1_1F5464, 1, detail_StartSound)
DEFINE_TRY_FREE_LABEL(fn_1_1F54F0, 1, detail_StartSound)
DEFINE_TRY_STOP_IDX(fn_1_1F55B0, 1, detail_StartSound)
DEFINE_TRY_STOP_IDX(fn_1_1F5644, 1, detail_StartSound)
DEFINE_TRY_STOP_LABEL_IDX(fn_1_1F56D8, 1, detail_StartSound)

DEFINE_TRY_HOLD(fn_1_1F5794, 1)
DEFINE_TRY_HOLD(fn_1_1F587C, 1)
DEFINE_TRY_HOLD_LABEL(fn_1_1F5964, 1)
DEFINE_TRY_HOLD_IDX(fn_1_1F5A80, 1)
DEFINE_TRY_HOLD_IDX(fn_1_1F5AE8, 1)
DEFINE_TRY_HOLD_LABEL_IDX(fn_1_1F5B50, 1)

DEFINE_TRY_FREE(fn_1_1F5BF4, 1, detail_PrepareSound)
DEFINE_TRY_FREE(fn_1_1F5C80, 1, detail_PrepareSound)
DEFINE_TRY_FREE_LABEL(fn_1_1F5D0C, 1, detail_PrepareSound)
DEFINE_TRY_STOP_IDX(fn_1_1F5DCC, 1, detail_PrepareSound)
DEFINE_TRY_STOP_IDX(fn_1_1F5E60, 1, detail_PrepareSound)
DEFINE_TRY_STOP_LABEL_IDX(fn_1_1F5EF4, 1, detail_PrepareSound)

// Audio::Actor<2>
DEFINE_TRY_FREE(AudioActor_2_tryStartSound_80706364, 2, detail_StartSound)
DEFINE_TRY_FREE(AudioActor_2_tryStartSound_807063F0, 2, detail_StartSound)
DEFINE_TRY_FREE_LABEL(AudioActor_2_tryStartSound_8070647C, 2, detail_StartSound)
DEFINE_TRY_STOP_IDX(AudioActor_2_tryStopAndStartSound_8070653C, 2, detail_StartSound)
DEFINE_TRY_STOP_IDX(AudioActor_2_tryStopAndStartSound_807065D0, 2, detail_StartSound)
DEFINE_TRY_STOP_LABEL_IDX(AudioActor_2_tryStopAndStartSound_80706664, 2, detail_StartSound)

DEFINE_TRY_HOLD(AudioActor_2_tryHoldSound_80706720, 2)
DEFINE_TRY_HOLD(AudioActor_2_tryHoldSound_80706808, 2)
DEFINE_TRY_HOLD_LABEL(AudioActor_2_tryHoldSound_807068F0, 2)
DEFINE_TRY_HOLD_IDX(AudioActor_2_tryHoldSound_u32_handleId_, 2)
DEFINE_TRY_HOLD_IDX(AudioActor_2_tryHoldSound_ul_handleId_, 2)
DEFINE_TRY_HOLD_LABEL_IDX(AudioActor_2_tryHoldSound_str_handleId_, 2)

DEFINE_TRY_FREE(AudioActor_2_tryPrepareSound_80706B80, 2, detail_PrepareSound)
DEFINE_TRY_FREE(AudioActor_2_tryPrepareSound_80706C0C, 2, detail_PrepareSound)
DEFINE_TRY_FREE_LABEL(AudioActor_2_tryPrepareSound_80706C98, 2, detail_PrepareSound)
DEFINE_TRY_STOP_IDX(AudioActor_2_tryStopAndPrepareSound_80706D58, 2, detail_PrepareSound)
DEFINE_TRY_STOP_IDX(AudioActor_2_tryStopAndPrepareSound_80706DEC, 2, detail_PrepareSound)
DEFINE_TRY_STOP_LABEL_IDX(AudioActor_2_tryStopAndPrepareSound_80706E80, 2, detail_PrepareSound)

} // extern "C"
