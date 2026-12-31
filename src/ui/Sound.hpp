#pragma once

#include <rk_types.h>

namespace UI {
class Page;
}

namespace Audio {

// Plays sounds from the game's sound archive. A page can be passed to stop its
// sounds when the page goes away.
class RSARPlayer {
public:
  static void playSoundById(u32 soundId, s32 r4, UI::Page* page);
  static void holdSoundById(u32 soundId, s32 r4, UI::Page* page);
  static void stopSoundById(u32 soundId, s32 fadeFrames);
};

class RaceRSARPlayer {
public:
  virtual ~RaceRSARPlayer();
  virtual void vf0C();
  virtual void vf10();
  virtual void vf14();
  virtual void onPageChange(s32 pageId, s32 state);

  void pause();
  void resume();

  static RaceRSARPlayer* sInstance;
};

} // namespace Audio
