#define private public
#define protected public
#include "nw4r/snd/snd_BasicSound.h"
#include "nw4r/snd/snd_SoundHandle.h"
#include "nw4r/snd/snd_WaveSound.h"
#include "nw4r/snd/snd_WaveSoundHandle.h"
#include "nw4r/ut/ut_RuntimeTypeInfo.h"
#undef private
#undef protected

namespace {
struct BasicSoundRTIProxy {
    virtual const nw4r::ut::detail::RuntimeTypeInfo* GetRuntimeTypeInfo() const;
};
}

extern "C" {

static inline nw4r::snd::detail::WaveSound* DynamicCastWaveSound(
    nw4r::snd::detail::BasicSound* ptr) {
    const nw4r::ut::detail::RuntimeTypeInfo* pDerivedTypeInfo = &nw4r::snd::detail::WaveSound::typeInfo;
    if (ptr != NULL &&
        reinterpret_cast<const BasicSoundRTIProxy*>(ptr)
            ->GetRuntimeTypeInfo()
            ->IsDerivedFrom(pDerivedTypeInfo)) {
        return static_cast<nw4r::snd::detail::WaveSound*>(ptr);
    }
    return NULL;
}

void* WaveSoundHandle_construct(nw4r::snd::WaveSoundHandle* self,
                                nw4r::snd::SoundHandle* handle) {
    self->mSound = NULL;
    if (handle == NULL) {
        return self;
    }

    nw4r::snd::detail::BasicSound* basicSound = handle->detail_GetAttachedSound();
    if (basicSound == NULL) {
        return self;
    }

    nw4r::snd::detail::WaveSound* sound = DynamicCastWaveSound(basicSound);
    if (sound != NULL) {
        self->mSound = sound;

        if (sound->IsAttachedTempGeneralHandle()) {
            self->mSound->DetachTempGeneralHandle();
        }
        if (self->mSound->IsAttachedTempSpecialHandle()) {
            self->mSound->DetachTempSpecialHandle();
        }

        self->mSound->mTempSpecialHandle = self;
    }

    return self;
}

void WaveSoundHandle_DetachSound(nw4r::snd::WaveSoundHandle* self) {
    if (self->IsAttachedSound()) {
        if (self->mSound->mTempSpecialHandle == self) {
            self->mSound->mTempSpecialHandle = NULL;
        }
    }

    if (self->mSound != NULL) {
        self->mSound = NULL;
    }
}

}
