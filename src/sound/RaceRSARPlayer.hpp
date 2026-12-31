// Names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), MarioKartWii/Audio/RSARPlayer.hpp
#pragma once

#include <rk_types.h>

namespace Audio {

/// Plays the sounds of a race that belong to neither an item, a character nor a kart.
class RaceRSARPlayer {
public:
  static RaceRSARPlayer* sInstance;

  static void createInstance(u32 sceneId);
  void destroyInstance();

  virtual void close();                                // 0x08
  virtual void deactivate();                           // 0x0c
  virtual void stop();                                 // 0x10
  virtual void calc();                                 // 0x14
  virtual void onNewPageLayer(s32 pageId, s32 state);  // 0x18
  virtual bool prepare();                              // 0x1c
  virtual bool playSound(u32 soundId, u32 screenIdx);  // 0x20
  virtual bool holdSound(u32 soundId, u32 screenIdx);  // 0x24

  u8 _04[0x0c - 0x04];
  bool _0c; // set when the title screen goes on to a demo race and back
};

} // namespace Audio
