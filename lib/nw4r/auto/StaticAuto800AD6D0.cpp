#define private public
#define protected public
#include "nw4r/snd/snd_SoundInstanceManager.h"
#include "nw4r/snd/snd_WaveSound.h"
#include "nw4r/ut/ut_RuntimeTypeInfo.h"
#undef private
#undef protected

const nw4r::ut::detail::RuntimeTypeInfo nw4r::snd::detail::WaveSound::typeInfo(
    &nw4r::snd::detail::BasicSound::typeInfo);

extern "C" {

void WaveSoundHandle_DetachSound(nw4r::snd::WaveSoundHandle* handle);

void WaveSound_SetChannelPriority(nw4r::snd::detail::WaveSound* self, int priority) {
    self->mWsdPlayer.SetChannelPriority(priority);
}

void WaveSound_SetReleasePriorityFix(nw4r::snd::detail::WaveSound* self, bool fix) {
    self->mWsdPlayer.SetReleasePriorityFix(fix);
}

void WaveSound_OnUpdatePlayerPriority(nw4r::snd::detail::WaveSound* self) {
    self->mManager->UpdatePriority(self, self->CalcCurrentPlayerPriority());
}

bool WaveSound_IsAttachedTempSpecialHandle(nw4r::snd::detail::WaveSound* self) {
    return self->mTempSpecialHandle != 0;
}

void WaveSound_DetachTempSpecialHandle(nw4r::snd::detail::WaveSound* self) {
    WaveSoundHandle_DetachSound(self->mTempSpecialHandle);
}

nw4r::snd::detail::BasicPlayer* WaveSound_GetBasicPlayer_800AD810(
    nw4r::snd::detail::WaveSound* self) {
    return &self->mWsdPlayer;
}

const nw4r::snd::detail::BasicPlayer* WaveSound_GetBasicPlayer_800AD820(
    const nw4r::snd::detail::WaveSound* self) {
    return &self->mWsdPlayer;
}

bool WaveSound_IsPrepared(const nw4r::snd::detail::WaveSound* self) {
    return self->mPreparedFlag;
}

const nw4r::ut::detail::RuntimeTypeInfo* WaveSound_GetRuntimeTypeInfo() {
    return &nw4r::snd::detail::WaveSound::typeInfo;
}

}
