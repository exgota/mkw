#define private public
#include "nw4r/snd/snd_SeqSoundHandle.h"
#include "nw4r/snd/snd_SoundHandle.h"
#undef private

#include "nw4r/ut.h"

using namespace nw4r;
using namespace nw4r::snd;

namespace {

struct RttiObject {
    virtual const ut::detail::RuntimeTypeInfo* GetRuntimeTypeInfo() const = 0;
};

inline detail::SeqSound* DynamicCastSeqSound(detail::BasicSound* pPtr) {
    const ut::detail::RuntimeTypeInfo* pDerivedTypeInfo =
        ut::detail::GetTypeInfoFromPtr_(static_cast<detail::SeqSound*>(NULL));
    if (pPtr) {
        if (reinterpret_cast<const RttiObject*>(pPtr)->GetRuntimeTypeInfo()->IsDerivedFrom(
                pDerivedTypeInfo)) {
            return static_cast<detail::SeqSound*>(pPtr);
        }
    }
    return NULL;
}

} // namespace

extern "C" {

SeqSoundHandle* SeqSoundHandle_construct(SeqSoundHandle* self, SoundHandle* pHandle) {
    self->mSound = NULL;

    if (pHandle == NULL) {
        return self;
    }

    if (!pHandle->IsAttachedSound()) {
        return self;
    }

    detail::SeqSound* pSound = DynamicCastSeqSound(pHandle->detail_GetAttachedSound());

    if (pSound != NULL) {
        self->mSound = pSound;

        if (self->mSound->IsAttachedTempGeneralHandle()) {
            self->mSound->DetachTempGeneralHandle();
        }

        if (self->mSound->IsAttachedTempSpecialHandle()) {
            self->mSound->DetachTempSpecialHandle();
        }

        self->mSound->mTempSpecialHandle = self;
    }

    return self;
}

void SeqSoundHandle_DetachSound(SeqSoundHandle* self) {
    if (self->IsAttachedSound()) {
        if (self->mSound->mTempSpecialHandle == self) {
            self->mSound->mTempSpecialHandle = NULL;
        }
    }

    if (self->mSound != NULL) {
        self->mSound = NULL;
    }
}

} // extern "C"
