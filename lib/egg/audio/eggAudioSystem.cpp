#include <rk_types.h>

namespace nw4r {
namespace snd {
namespace detail {

class AxManager {
public:
  static AxManager& GetInstance();
  void PrepareReset();

  f32 GetMasterVolume() const {
    if (mFrame >= mTotalFrames) {
      return mTargetVolume;
    }
    return mStartVolume +
           (mTargetVolume - mStartVolume) * static_cast<f32>(mFrame) /
               static_cast<f32>(mTotalFrames);
  }

  u8 pad[0x1C];
  f32 mStartVolume;  // 0x1C
  f32 mTargetVolume; // 0x20
  s32 mTotalFrames;  // 0x24
  s32 mFrame;        // 0x28
};

} // namespace detail

class SoundSystem {
public:
  static void ShutdownSoundSystem();
  static void WaitForResetReady();
  static f32 GetMasterVolume() {
    return detail::AxManager::GetInstance().GetMasterVolume();
  }
  static void PrepareReset() {
    detail::AxManager::GetInstance().PrepareReset();
  }
};

} // namespace snd
} // namespace nw4r

struct AudioSystem {
  f32 mSavedMasterVolume; // 0x00
  s32 mResetStatus;       // 0x04
  s32 mShutdownStatus;    // 0x08
};

extern "C" {

AudioSystem* lbl_80386DB0;

void AudioSystem_construct(AudioSystem* self) {
  self->mSavedMasterVolume = 1.0f;
  self->mShutdownStatus = 0;
  self->mResetStatus = 0;
  lbl_80386DB0 = self;
}

AudioSystem* AudioSystem_destroy(AudioSystem* self, s32 shouldDelete) {
  if (self != NULL && shouldDelete > 0) {
    operator delete(self);
  }
  return self;
}

void AudioSystem_calc(AudioSystem* self) {
  f32 masterVolume = nw4r::snd::SoundSystem::GetMasterVolume();

  if (self->mShutdownStatus == 1 && masterVolume == 0.0f) {
    nw4r::snd::SoundSystem::ShutdownSoundSystem();
    nw4r::snd::SoundSystem::PrepareReset();
    nw4r::snd::SoundSystem::WaitForResetReady();
    self->mShutdownStatus = 2;
  }

  if (self->mShutdownStatus != 2 && self->mResetStatus == 1 &&
      masterVolume == 0.0f) {
    self->mResetStatus = 2;
  }
}

} // extern "C"
