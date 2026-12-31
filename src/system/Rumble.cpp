#include <system/KPadController.hpp>
#include <system/Rumble.hpp>

extern "C" void Panic(const char* file, int line, const char* format, ...);

namespace System {

using namespace nw4r;

//! @brief Header of vibration.krm.
struct RumbleFile {
  u8 _00[0x8];
  u16 mEntryCount;
  u16 mDataOffset;
  u32 mEntryOffsets[1];
};

struct RumbleFileEntry {
  u16 mMinFrames;
  u16 mMaxFrames;
  u8 _04[0x6 - 0x4];
  u8 mType;
  char mPattern[1];
};

void RumbleSettings::load(void* krm) {
  if (krm != nullptr) {
    mRaw = static_cast<RumbleFile*>(krm);
    mWiiEntries = new Entry[mRaw->mEntryCount >> 1];
    mGCEntries = new Entry[mRaw->mEntryCount >> 1];

    // Wii and GameCube entries alternate.
    const u8* data = static_cast<u8*>(krm) + mRaw->mDataOffset;
    for (int i = 0; i < mRaw->mEntryCount; i++) {
      Entry* entry;
      if ((i & 1) == 0) {
        entry = &mWiiEntries[i >> 1];
      } else {
        entry = &mGCEntries[i >> 1];
      }
      const RumbleFileEntry* source = reinterpret_cast<const RumbleFileEntry*>(
          data + mRaw->mEntryOffsets[i]);

      entry->mType = source->mType;
      switch (entry->mType) {
      case ENTRY_TYPE_PATTERN: {
        const char* pattern = source->mPattern;
        entry->mPattern = pattern;
        entry->mIsLooping = false;
        while (*pattern != '\0') {
          if (*pattern == '1') {
            entry->mIsLooping = true;
            break;
          }
          pattern++;
        }
        break;
      }
      case ENTRY_TYPE_DURATION:
        entry->mDuration.mMinFrames = source->mMinFrames;
        entry->mDuration.mMaxFrames = source->mMaxFrames;
        break;
      }
    }
  } else {
    mRaw = nullptr;
  }
}

RumbleSettings::~RumbleSettings() {
  mRaw = nullptr;
  delete[] mWiiEntries;
  delete[] mGCEntries;
}

static inline bool hasFlag(const u8& flags, u8 flag) {
  return (flags & flag) != 0;
}

void Rumble::reset() {
  mPattern = nullptr;
  mPosition = nullptr;
  mLoopStart = nullptr;
  mFrames = 0;
  mStrength = 0.0f;
  mPower = 0.0f;
  mFlags = 0;
}

void Rumble::start(const char* pattern, int frames) {
  mPattern = pattern;
  mPosition = pattern;
  mFlags &= ~(FLAG_REPEAT | FLAG_TIMED);
  if (frames >= 1) {
    mFlags |= FLAG_TIMED;
  }
  mFlags |= FLAG_PATTERN;
  mFlags &= ~FLAG_STRENGTH;
  mFlags |= FLAG_ACTIVE;
  mFrames = frames;
}

void Rumble::start(int frames, f32 strength) {
  mStrength = strength;
  mFrames = frames;
  mPower = 0.0f;
  mFlags |= FLAG_STRENGTH;
  mFlags &= ~FLAG_PATTERN;
  mFlags |= FLAG_ACTIVE;
  if (frames < 0) {
    mFlags |= FLAG_ENDLESS;
  }
}

void Rumble::stop() { mFlags &= ~FLAG_ACTIVE; }

int Rumble::calc() {
  int result = RESULT_OFF;

  if (hasFlag(mFlags, FLAG_ACTIVE)) {
    if (hasFlag(mFlags, FLAG_PATTERN)) {
      if (*mPosition == '\0') {
        if (hasFlag(mFlags, FLAG_REPEAT)) {
          mPosition = mPattern;
        } else {
          mFlags &= ~FLAG_ACTIVE;
        }
      } else {
        bool isDone;
        do {
          isDone = true;
          switch (*mPosition) {
          case '*':
            result = RESULT_ON;
            break;
          case '/':
            result = RESULT_HARD_STOP;
            break;
          case '0':
            mLoopStart = mPosition++;
            isDone = false;
            break;
          case '1':
            if (mLoopStart != nullptr) {
              mPosition = mLoopStart;
            }
            isDone = false;
            break;
          }
        } while (!isDone);
      }

      if (hasFlag(mFlags, FLAG_TIMED)) {
        if (--mFrames <= 0) {
          mFlags &= ~FLAG_ACTIVE;
        }
      }
      mPosition++;
    } else {
      mPower += mStrength;
      if (mPower >= 1.0f) {
        result = RESULT_ON;
        mPower = 0.0f;
      }

      if (!hasFlag(mFlags, FLAG_ENDLESS)) {
        if (--mFrames <= 0) {
          mFlags &= ~FLAG_ACTIVE;
        }
      }
    }
  } else {
    result = RESULT_FINISHED;
  }

  return result;
}

const u32 RumbleManager::MIN_OFF_FRAMES = 30;
const u32 RumbleManager::MAX_ON_FRAMES = 1800;
const u32 RumbleManager::MAX_LOCKED_FRAMES = 600;

} // namespace System

namespace System {
static inline bool isEmpty(const ut::List* list) {
  return ut::List_GetSize(list) == 0;
}

static inline Rumble* getFirst(const ut::List* list) {
  return static_cast<Rumble*>(ut::List_GetFirst(list));
}

static inline void move(ut::List* from, ut::List* to, Rumble* rumble) {
  ut::List_Remove(from, rumble);
  ut::List_Append(to, rumble);
}

RumbleManager::RumbleManager() : mPad(nullptr) {
  ut::List_Init(&mActiveRumbles, offsetof(Rumble, mNode));
  ut::List_Init(&mFreeRumbles, offsetof(Rumble, mNode));
  mIsLocked = false;
  mOnFrames = 0;
  mOffFrames = 0;
  mLockedFrames = 0;
}

void RumbleManager::init(u32 count, KPad* pad) {
  for (u8 i = 0; i < count; i++) {
    ut::List_Append(&mFreeRumbles, new Rumble());
  }
  mPad = pad;
}

void RumbleManager::stop() {
  mPad->stopMotor();
  while (!isEmpty(&mActiveRumbles)) {
    move(&mActiveRumbles, &mFreeRumbles, getFirst(&mActiveRumbles));
  }
}

void RumbleManager::deactivate(Rumble* rumble) {
  if (!isEmpty(&mActiveRumbles)) {
    rumble->stop();
    move(&mActiveRumbles, &mFreeRumbles, rumble);
  }
  if (isEmpty(&mActiveRumbles)) {
    mPad->stopMotor();
  }
}

void RumbleManager::calc() {
  bool isOn = false;

  if (mIsLocked) {
    mLockedFrames++;
    if (mLockedFrames > MAX_LOCKED_FRAMES) {
      mOnFrames = 0;
      mOffFrames = 0;
      mIsLocked = false;
    }
  } else if (!isEmpty(&mActiveRumbles)) {
    Rumble* rumble = getFirst(&mActiveRumbles);
    f32 power = 0.0f;
    bool isHardStop = false;
    while (rumble != nullptr && !isHardStop) {
      int result = rumble->calc();
      Rumble* next =
          static_cast<Rumble*>(ut::List_GetNext(&mActiveRumbles, rumble));
      if (result == Rumble::RESULT_FINISHED) {
        move(&mActiveRumbles, &mFreeRumbles, rumble);
      } else if (result == Rumble::RESULT_HARD_STOP) {
        power = 0.0f;
        isHardStop = true;
      } else {
        power += result == Rumble::RESULT_ON ? 1.0f : 0.0f;
      }
      rumble = next;
    }

    if (isHardStop) {
      mPad->stopMotorHard();
    } else if (power >= 1.0f) {
      mPad->startMotor();
      isOn = true;
    } else {
      mPad->stopMotor();
    }
  }

  if (isOn) {
    mOffFrames = 0;
    mOnFrames++;
  } else if (mOffFrames <= MIN_OFF_FRAMES) {
    mOffFrames++;
    mOnFrames++;
    if (mOffFrames > MIN_OFF_FRAMES) {
      mOnFrames = 0;
    }
  }

  // Protect the motor from running for too long.
  if (mOnFrames > MAX_ON_FRAMES) {
    mPad->stopMotorHard();
    stop();
    mLockedFrames = 0;
    mIsLocked = true;
  }
}

Rumble* RumbleManager::request(const char* pattern, int frames, bool replace) {
  if (mIsLocked) {
    return nullptr;
  }

  Rumble* rumble = activate(replace);
  if (rumble != nullptr) {
    rumble->start(pattern, frames);
  }
  return rumble;
}

void RumbleManager::request(u32 frames, bool replace, f32 strength) {
  if (mIsLocked) {
    return;
  }

  Rumble* rumble = activate(replace);
  if (rumble != nullptr) {
    rumble->start(frames, strength);
  }
}

Rumble* RumbleManager::activate(bool replace) {
  Rumble* rumble = getFirst(&mFreeRumbles);
  if (rumble != nullptr) {
    move(&mFreeRumbles, &mActiveRumbles, rumble);
  } else if (replace) {
    rumble = getFirst(&mActiveRumbles);
    if (rumble != nullptr) {
      move(&mActiveRumbles, &mActiveRumbles, rumble);
    }
  }
  return rumble;
}

} // namespace System
