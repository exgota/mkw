// Name from Pulsar (MIT, Copyright (c) 2023 MelgMKW), MarioKartWii/Audio/AudioManager.hpp
#pragma once

#include <egg/audio/eggAudioMgr.hpp>

namespace nw4r {
namespace snd {
struct SoundHeap;
} // namespace snd
} // namespace nw4r

namespace Audio {

/// Loads the sound archive and plays its sounds.
class Manager : public EGG::SimpleAudioMgr {
public:
  static Manager* sInstance;

  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void vf1c();
  virtual void vf20();
  virtual void vf24();
  virtual void vf28();
  virtual void vf2c();
  virtual void vf30();
  virtual void vf34();
  virtual void vf38();
  virtual void vf3c();
  virtual void vf40();
  virtual void vf44();
  virtual void vf48();
  virtual void vf4c();
  virtual void vf50();
  virtual void vf54();
  virtual void vf58();
  virtual void vf5c();
  virtual void vf60();
  virtual void vf64();
  virtual void vf68();
  virtual void vf6c();
  virtual void vf70();
  virtual void vf74();
  virtual void vf78();
  virtual void vf7c();
  virtual void vf80();
  virtual void vf84();
  virtual void vf88();
  virtual void vf8c();
  virtual void vf90();
  virtual void vf94();
  virtual void vf98();
  virtual u32 loadGroup(u32 groupId, nw4r::snd::SoundHeap* heap, u32 blockSize); // [vt+0x9c]
  virtual void vfA0();
  virtual void vfA4();
  virtual void vfA8();
  virtual void loadState(u32 level); // [vt+0xac]

  //! No more sounds are started from then on.
  void lock(); // 807178ec

  nw4r::snd::SoundHeap* getSoundHeap() {
    return reinterpret_cast<nw4r::snd::SoundHeap*>(reinterpret_cast<u8*>(this) + 0x0C);
  }
};

} // namespace Audio
