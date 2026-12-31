#pragma once

#include <rk_types.h>

namespace nw4r {
namespace snd {
class SoundHandle;
} // namespace snd
} // namespace nw4r

namespace EGG {

/// A value that moves to a target over some frames
class AudioTrack {
public:
  typedef void (*Callback)(void* arg, f32 value);

  AudioTrack();

  void applyValueChange(u32 frames, f32 value);
  /// Returns true if the value was outside of the range.
  bool clampValue(f32 min, f32 max);

protected:
  Callback mCallback; // 0x00, called with each new value
  void* mCallbackArg; // 0x04

public:
  // The vtable pointer is at 0x08.
  virtual void reset();
  /// Moves on by one frame. Returns false if the target was already reached.
  virtual bool calc();

protected:
  u32 mFrames; // 0x0c, left until the target
  f32 mTarget; // 0x10
  f32 mValue;  // 0x14
  f32 mStep;   // 0x18, subtracted each frame
};
static_assert(sizeof(AudioTrack) == 0x1c);

/// Moves one property of a playing sound
class SimpleAudioTrack : public AudioTrack {
public:
  enum Type {
    TYPE_PITCH,
    TYPE_LPF_FREQ,
    TYPE_TRACK_VOLUME,
    TYPE_TRACK_PITCH,
  };

  SimpleAudioTrack(Type type, nw4r::snd::SoundHandle* handle);

  void reset() override;
  bool calc() override;
  virtual void setValueSmooth(u32 trackFlags, u32 frames, f32 value);
  virtual void setValueSmoothAsync(u32 frames, f32 value);

private:
  static void callBack(void* arg, f32 value);

  nw4r::snd::SoundHandle* mHandle; // 0x1c
  Type mType;                      // 0x20
  u32 mTrackFlags;                 // 0x24, the sequence tracks to change
};
static_assert(sizeof(SimpleAudioTrack) == 0x28);

} // namespace EGG
