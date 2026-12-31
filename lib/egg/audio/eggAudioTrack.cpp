#include "egg/audio/eggAudioTrack.hpp"

#include <nw4r/ut/utList.hpp>

namespace nw4r {
namespace snd {

namespace detail {
class BasicSound;
class SeqSound;
} // namespace detail

class SoundHandle {
public:
  bool IsAttachedSound() const { return mSound != nullptr; }

  detail::BasicSound* mSound;
};

} // namespace snd
} // namespace nw4r

using nw4r::snd::detail::BasicSound;
using nw4r::snd::detail::SeqSound;

struct SeqSoundHandle;

extern "C" {
void SeqSoundHandle_construct(SeqSoundHandle* self, nw4r::snd::SoundHandle* handle);
void SeqSoundHandle_DetachSound(SeqSoundHandle* self);
void BasicSound_SetPitch(BasicSound* sound, f32 pitch);
void SetLpfFreq__Q44nw4r3snd6detail10BasicSoundFf(BasicSound* sound, f32 freq);
void SeqSound_SetTrackVolume(SeqSound* sound, u32 trackFlags, f32 volume);
void SetTrackPitch__Q44nw4r3snd6detail8SeqSoundFUlf(SeqSound* sound, u32 trackFlags, f32 pitch);

extern nw4r::ut::List lbl_803834F0; // tracks that AudioUtility moves
}

struct SeqSoundHandle {
  void setTrackVolume(u32 trackFlags, f32 volume) {
    if (mSound != nullptr) {
      SeqSound_SetTrackVolume(mSound, trackFlags, volume);
    }
  }
  void setTrackPitch(u32 trackFlags, f32 pitch) {
    if (mSound != nullptr) {
      SetTrackPitch__Q44nw4r3snd6detail8SeqSoundFUlf(mSound, trackFlags, pitch);
    }
  }

  SeqSound* mSound;
  u32 _4;
};

namespace EGG {

AudioTrack::AudioTrack() : mFrames(0), mTarget(1.0f), mValue(1.0f), mStep(1.0f) { mCallback = nullptr; }

void AudioTrack::reset() {
  mValue = 1.0f;
  mFrames = 0;
}

void AudioTrack::applyValueChange(u32 frames, f32 value) {
  if (mValue == value) {
    return;
  }
  mTarget = value;
  mFrames = frames;
  if (frames == 0) {
    mValue = value;
    if (mCallback != nullptr) {
      mCallback(mCallbackArg, mValue);
    }
  } else {
    mStep = (mValue - value) / (f32)frames;
  }
}

bool AudioTrack::calc() {
  if (mFrames != 0) {
    if (--mFrames != 0) {
      mValue -= mStep;
    } else {
      mValue = mTarget;
    }
    if (mCallback != nullptr) {
      f32 value = mValue;
      mCallback(mCallbackArg, value);
    }
    return true;
  }
  return false;
}

bool AudioTrack::clampValue(f32 min, f32 max) {
  bool isClamped = false;
  if (mValue > max) {
    mValue = max;
    isClamped = true;
  } else if (mValue < min) {
    mValue = min;
    isClamped = true;
  }
  return isClamped;
}

SimpleAudioTrack::SimpleAudioTrack(Type type, nw4r::snd::SoundHandle* handle) : mHandle(handle), mType(type) {
  mCallback = callBack;
  mCallbackArg = this;
  reset();
}

void SimpleAudioTrack::reset() {
  AudioTrack::reset();
  switch (mType) {
  case TYPE_PITCH:
    mValue = 1.0f;
    break;
  case TYPE_LPF_FREQ:
    mValue = 0.0f;
    break;
  case TYPE_TRACK_VOLUME:
    mValue = 1.0f;
    break;
  case TYPE_TRACK_PITCH:
    mValue = 1.0f;
    break;
  }
}

void SimpleAudioTrack::setValueSmooth(u32 trackFlags, u32 frames, f32 value) {
  mTrackFlags = trackFlags;
  applyValueChange(frames, value);
  if (frames != 0) {
    nw4r::ut::List_Append(&lbl_803834F0, this);
  }
}

void SimpleAudioTrack::setValueSmoothAsync(u32 frames, f32 value) {
  applyValueChange(frames, value);
  if (frames == 0) {
    calc();
  }
}

bool SimpleAudioTrack::calc() {
  if (mHandle->IsAttachedSound()) {
    return AudioTrack::calc();
  }
  if (mFrames != 0) {
    mFrames = 0;
  }
  return false;
}

void SimpleAudioTrack::callBack(void* arg, f32 value) {
  SimpleAudioTrack* self = static_cast<SimpleAudioTrack*>(arg);
  SeqSoundHandle handle;
  SeqSoundHandle_construct(&handle, self->mHandle);
  switch (self->mType) {
  case TYPE_PITCH:
    if (self->mHandle->IsAttachedSound()) {
      BasicSound_SetPitch(self->mHandle->mSound, value);
    }
    break;
  case TYPE_LPF_FREQ:
    if (self->mHandle->IsAttachedSound()) {
      SetLpfFreq__Q44nw4r3snd6detail10BasicSoundFf(self->mHandle->mSound, value);
    }
    break;
  case TYPE_TRACK_VOLUME:
    handle.setTrackVolume(self->mTrackFlags, value);
    break;
  case TYPE_TRACK_PITCH:
    handle.setTrackPitch(self->mTrackFlags, value);
    break;
  }
  SeqSoundHandle_DetachSound(&handle);
}

} // namespace EGG
