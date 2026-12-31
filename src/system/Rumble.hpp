#pragma once

#include <rk_types.h>

#include <decomp.h>

#include <nw4r/ut/utList.hpp>

namespace System {

class KPad;

struct RumbleFile;

//! @brief One running rumble, either a pattern string or a constant strength.
//!
//! Patterns play one character per frame: '*' turns the motor on, '/' brakes
//! it, '0' marks the start of a loop and '1' jumps back to it.
class Rumble {
public:
  enum eFlag {
    FLAG_PATTERN  = 1 << 0,
    FLAG_STRENGTH = 1 << 1,
    FLAG_ENDLESS  = 1 << 2,
    FLAG_ACTIVE   = 1 << 3,
    FLAG_REPEAT   = 1 << 4,
    FLAG_TIMED    = 1 << 5,
  };

  enum eResult {
    RESULT_OFF       = 0,
    RESULT_ON        = 1,
    RESULT_HARD_STOP = 2,
    RESULT_FINISHED  = 3,
  };

  Rumble() { reset(); }
  virtual ~Rumble() {}                            // [vt+0x08]

  void reset();
  void start(const char* pattern, int frames);
  void start(int frames, f32 strength);
  void stop();
  int calc();

public:
  const char* mPattern;                           // [this+0x04]
  const char* mPosition;                          // [this+0x08]
  const char* mLoopStart;                         // [this+0x0c]
  int mFrames;                                    // [this+0x10]
  f32 mStrength;                                  // [this+0x14]
  f32 mPower;                                     // [this+0x18]
  u8 mFlags;                                      // [this+0x1c]
  nw4r::ut::Node mNode;                           // [this+0x20]
  unk32 _28;
};

static_assert(sizeof(Rumble) == 0x2c);

//! @brief Contents of vibration.krm.
class RumbleSettings {
public:
  enum eEntryType {
    ENTRY_TYPE_PATTERN  = 0,
    ENTRY_TYPE_DURATION = 1,
  };

  struct Entry {
    u8 mType;
    u8 mIsLooping;
    union {
      const char* mPattern;
      struct {
        u16 mMinFrames;
        u16 mMaxFrames;
      } mDuration;
    };
  };

  RumbleSettings() { load(nullptr); }
  virtual ~RumbleSettings();                      // [vt+0x08]

  void load(void* krm = nullptr);

  const Entry* getEntry(int device, int id) const {
    if (mRaw == nullptr) {
      return nullptr;
    }
    switch (device) {
    case 0:
      return &mWiiEntries[id];
    case 1:
      return &mGCEntries[id];
    }
    return nullptr;
  }

public:
  RumbleFile* mRaw;                                  // [this+0x04]
  Entry* mWiiEntries;                             // [this+0x08]
  Entry* mGCEntries;                              // [this+0x0c]
};

static_assert(sizeof(RumbleSettings) == 0x10);

class RumbleManager {
public:
  RumbleManager();
  virtual ~RumbleManager() {}                     // [vt+0x08]

  void init(u32 count, KPad* pad);
  void stop();
  void deactivate(Rumble* rumble);
  void calc();
  Rumble* request(const char* pattern, int frames, bool replace);
  void request(u32 frames, bool replace, f32 strength);

  //! @brief Take a free rumble, or the oldest active one if `replace` is set.
  Rumble* activate(bool replace);

public:
  static const u32 MIN_OFF_FRAMES;
  static const u32 MAX_ON_FRAMES;
  static const u32 MAX_LOCKED_FRAMES;

  nw4r::ut::List mActiveRumbles;                  // [this+0x04]
  nw4r::ut::List mFreeRumbles;                    // [this+0x10]
  KPad* mPad;                                     // [this+0x1c]
  bool mIsLocked;                                 // [this+0x20]
  u32 mOnFrames;                                  // [this+0x24]
  u32 mOffFrames;                                 // [this+0x28]
  u32 mLockedFrames;                              // [this+0x2c]
};

static_assert(sizeof(RumbleManager) == 0x30);

} // namespace System
