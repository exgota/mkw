#include "nw4r/snd/snd_Sound3DActor.h"

#include "nw4r/snd/snd_BasicSound.h"
#include "nw4r/snd/snd_ExternalSoundPlayer.h"
#include "nw4r/snd/snd_Sound3DManager.h"
#include "nw4r/snd/snd_SoundArchive.h"
#include "nw4r/snd/snd_SoundArchivePlayer.h"
#include "nw4r/snd/snd_SoundHandle.h"
#include "nw4r/snd/snd_SoundStartable.h"
#include "nw4r/snd/snd_global.h"

namespace nw4r {
namespace snd {

Sound3DActor::Sound3DActor(SoundArchivePlayer &rPlayer, Sound3DManager &rManager)
    : SoundActor(rPlayer),
      m3DManager(rManager),
      mSoundArchivePlayer(&rPlayer),
      mUserParam(0),
      mPosition(0.0f, 0.0f, 0.0f),
      mVelocity(0.0f, 0.0f, 0.0f),
      mSkipVelocityUpdate(true) {}


extern "C" void detail_AttachSoundAsTempHandle__Q34nw4r3snd11SoundHandleFPQ44nw4r3snd6detail10BasicSound(SoundHandle *, detail::BasicSound *);

struct SoundActorPlayerLayout {
    u32 pad[2];
    struct Player {
        detail::BasicSound::ExtSoundPlayerPlayLinkList mSoundList;
        int mPlayableCount;

        template <typename TForEachFunc>
        TForEachFunc ForEachSound(TForEachFunc pFunc) {
            NW4R_RANGE_FOR_NO_AUTO_INC(it, mSoundList) {
                decltype(it) curItr = it++;
                SoundHandle handle;
                detail_AttachSoundAsTempHandle__Q34nw4r3snd11SoundHandleFPQ44nw4r3snd6detail10BasicSound(&handle, &*curItr);
                pFunc(handle);
            }
            return pFunc;
        }
    } mActorPlayer[SoundActor::ACTOR_PLAYER_COUNT];

    template <typename TForEachFunc>
    TForEachFunc ForEachSound(TForEachFunc pFunc) {
        for (int i = 0; i < SoundActor::ACTOR_PLAYER_COUNT; i++) {
            mActorPlayer[i].ForEachSound(pFunc);
        }
        return pFunc;
    }
};

Sound3DActor::~Sound3DActor() {
    reinterpret_cast<SoundActorPlayerLayout *>(this)->ForEachSound(ClearUpdateCallback);
}

SoundStartable::StartResult
Sound3DActor::SetupSound(SoundHandle *pHandle, u32 soundId, const StartInfo *pStartInfo, void *pArg) {
    Sound3DParam param;
    param.position = mPosition;
    param.velocity = mVelocity;
    param.userParam = mUserParam;

    if (mSoundArchivePlayer != NULL) {
        const SoundArchive &archive = mSoundArchivePlayer->GetSoundArchive();
        nw4r::snd::SoundArchive::Sound3DParam arParam;
        if (archive.detail_ReadSound3DParam(soundId, &arParam)) {
            param.field_0x18 = arParam.flags;
            param.decayCurve = arParam.decayCurve;
            param.decayRatio = arParam.decayRatio;
            param.field_0x1E = arParam.field_0x06;
        }
        param.field_0x24 = archive.GetSoundUserParam(soundId);
    }

    detail::BasicSound::AmbientInfo info = {
        &m3DManager, this, &m3DManager, &param, sizeof(Sound3DParam),

    };
    SoundStartable::StartResult result =
        SoundActor::detail_SetupSoundWithAmbientInfo(pHandle, soundId, pStartInfo, &info, pArg);
    if (pHandle->detail_GetAttachedSound() != NULL) {
        pHandle->detail_GetAttachedSound()->SetPanCurve(PAN_CURVE_SINCOS);
    }
    return result;
}

void Sound3DActor::SetPosition(const math::VEC3 &position) {
    if (!mSkipVelocityUpdate) {
        VEC3Sub(&mVelocity, &position, &mPosition);
    }

    mPosition = position;
    mSkipVelocityUpdate = 0;
}

extern "C" void Sound3DActor_SetVelocity(Sound3DActor *self, const math::VEC3 &velocity) {
    self->SetVelocity(velocity);
}

void Sound3DActor::at_0x0c(void *arg, detail::BasicSound *sound) {
    Sound3DParam *p = static_cast<Sound3DParam *>(arg);
    p->position = mPosition;
    p->velocity = mVelocity;
    p->userParam = mUserParam;
}

void Sound3DActor::ClearUpdateCallback(SoundHandle& rHandle) {
    if (rHandle.IsAttachedSound()) {
        rHandle.detail_GetAttachedSound()->ClearAmbientArgUpdateCallback();
    }
}

} // namespace snd
} // namespace nw4r
