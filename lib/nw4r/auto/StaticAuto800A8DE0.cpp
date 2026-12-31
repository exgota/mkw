#define private public
#include "nw4r/snd/snd_StrmSoundHandle.h"
#undef private
#include "nw4r/ut/ut_RuntimeTypeInfo.h"

extern "C" {
void* StrmSoundHandle_construct(nw4r::snd::StrmSoundHandle* self, nw4r::snd::SoundHandle* handle) {
    self->mSound = nullptr;
    if (!handle) return self;
    nw4r::snd::detail::BasicSound* basicSound = handle->detail_GetAttachedSound();
    if (!basicSound) return self;
    if (nw4r::snd::detail::StrmSound* sound = nw4r::ut::DynamicCast<nw4r::snd::detail::StrmSound*>(basicSound)) {
        self->mSound = sound;
        if (sound->IsAttachedTempGeneralHandle()) {
            self->mSound->DetachTempGeneralHandle();
        }
        if (self->mSound->IsAttachedTempSpecialHandle())
            self->mSound->DetachTempSpecialHandle();
        self->mSound->mTempSpecialHandle = self;
    }
    return self;
}
void StrmSoundHandle_DetachSound(nw4r::snd::StrmSoundHandle* self) {
    if (self->IsAttachedSound()) {
        if (self->mSound->mTempSpecialHandle == self)
            self->mSound->mTempSpecialHandle = nullptr;
    }
    if (self->mSound) self->mSound = nullptr;
}
void* __dt__Q44nw4r3snd6detail4TaskFv(void* self, int flags) {
    if (self != 0 && flags > 0) ::operator delete(self);
    return self;
}
}
