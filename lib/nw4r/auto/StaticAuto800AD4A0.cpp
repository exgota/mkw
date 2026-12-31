#define private public
#define protected public
#include "nw4r/snd/snd_SoundInstanceManager.h"
#include "nw4r/snd/snd_WaveSound.h"
#undef private
#undef protected

extern "C" {
extern void* lbl_80274B80[];
void __ct__Q44nw4r3snd6detail10BasicSoundFii(
    nw4r::snd::detail::BasicSound* self, int priority, int ambientPriority);
void __ct__Q44nw4r3snd6detail9WsdPlayerFv(nw4r::snd::detail::WsdPlayer* self);

void* WaveSound_construct(nw4r::snd::detail::WaveSound* self,
                  nw4r::snd::detail::SoundInstanceManager<nw4r::snd::detail::WaveSound>* manager,
                  int priority, int ambientPriority) {
    __ct__Q44nw4r3snd6detail10BasicSoundFii(self, priority, ambientPriority);
    *(void**)self = lbl_80274B80;
    __ct__Q44nw4r3snd6detail9WsdPlayerFv(&self->mWsdPlayer);
    self->mTempSpecialHandle = 0;
    self->mManager = manager;
    self->mPreparedFlag = false;
    return self;
}

void* __dt__Q44nw4r3snd6detail9WsdPlayerFv(void* self, int flags) {
    if (self != 0 && flags > 0) {
        ::operator delete(self);
    }
    return self;
}

bool WaveSound_Prepare(nw4r::snd::detail::WaveSound* self, const void* waveSoundBase,
                 int waveSoundOffset,
                 nw4r::snd::detail::WsdPlayer::StartOffsetType startOffsetType,
                 int offset,
                 const nw4r::snd::detail::WsdPlayer::WsdCallback* callback,
                 unsigned int callbackData) {
    self->InitParam();
    if (!self->mWsdPlayer.Prepare(waveSoundBase, waveSoundOffset,
                                  startOffsetType, offset,
                                  self->GetVoiceOutCount(), callback,
                                  callbackData)) {
        return false;
    }
    self->mPreparedFlag = true;
    return true;
}

void WaveSound_Shutdown(nw4r::snd::detail::WaveSound* self) {
    self->BasicSound::Shutdown();
    OSMutex* mutex;
    nw4r::snd::detail::SoundInstanceManager<nw4r::snd::detail::WaveSound>* manager;
    manager = self->mManager;
    mutex = &manager->mMutex;
    OSLockMutex(mutex);
    if (manager->mPriorityList.IsEmpty()) {
        OSUnlockMutex(mutex);
        return;
    }
    manager->mPriorityList.Erase(self);
    self->~WaveSound();
    manager->mPool.Free(self);
    OSUnlockMutex(mutex);
}

void* WaveSound_destroy(nw4r::snd::detail::WaveSound* self, int flags) {
    if (self != 0 && flags > 0) {
        ::operator delete(self);
    }
    return self;
}

}

extern "C" {
void WaveSound_GetRuntimeTypeInfo();
void WaveSound_IsPrepared();
void WaveSound_IsAttachedTempSpecialHandle();
void WaveSound_DetachTempSpecialHandle();
void InitParam__Q44nw4r3snd6detail10BasicSoundFv();
void WaveSound_GetBasicPlayer_800AD810();
void WaveSound_GetBasicPlayer_800AD820();
void WaveSound_OnUpdatePlayerPriority();
void UpdateMoveValue__Q44nw4r3snd6detail10BasicSoundFv();
void UpdateParam__Q44nw4r3snd6detail10BasicSoundFv();

void* lbl_80274B80[] = {
    0,
    0,
    (void*)WaveSound_GetRuntimeTypeInfo,
    (void*)WaveSound_destroy,
    (void*)WaveSound_Shutdown,
    (void*)WaveSound_IsPrepared,
    (void*)WaveSound_IsAttachedTempSpecialHandle,
    (void*)WaveSound_DetachTempSpecialHandle,
    (void*)InitParam__Q44nw4r3snd6detail10BasicSoundFv,
    (void*)WaveSound_GetBasicPlayer_800AD810,
    (void*)WaveSound_GetBasicPlayer_800AD820,
    (void*)WaveSound_OnUpdatePlayerPriority,
    (void*)UpdateMoveValue__Q44nw4r3snd6detail10BasicSoundFv,
    (void*)UpdateParam__Q44nw4r3snd6detail10BasicSoundFv,
};
}
