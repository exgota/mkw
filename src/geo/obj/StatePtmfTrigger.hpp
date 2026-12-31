#pragma once

#include <rk_types.h>

/// Runs one pointer-to-member "enter" and "update" function per state.
/// Object classes use it as a second base at 0xb0 or 0xb4.
template <typename T>
class StatePtmfTrigger {
public:
  struct Entry {
    u16 id;
    void (T::*onEnter)();
    void (T::*onUpdate)();
  };

  StatePtmfTrigger()
      : mCurrentState(0), mNextState(-1), mStateFrames(0), mStateCount(0), mEntries(nullptr), mSubject(nullptr) {}
  virtual ~StatePtmfTrigger() { delete[] mIds; }

  template <u32 N>
  void initStates(T* subject, Entry (&entries)[N]) {
    mSubject = subject;
    mEntries = entries;
    mStateCount = N;
    mIds = new u16[N];
    for (int i = 0; i < N; i++) {
      mIds[i] = 0xffff;
    }
    for (int i = 0; i < N; i++) {
      mIds[entries[i].id] = i;
    }
  }

  Entry* getEntry() { return &mEntries[mIds[mCurrentState]]; }

  void calcState() {
    Entry* entry;
    if (mNextState >= 0) {
      mCurrentState = mNextState;
      mNextState = -1;
      mStateFrames = 0;
      entry = getEntry();
      if (entry->onEnter) {
        (mSubject->*entry->onEnter)();
      }
    } else {
      mStateFrames++;
      entry = getEntry();
    }
    if (entry->onUpdate) {
      (mSubject->*entry->onUpdate)();
    }
  }

  u16 mCurrentState;     // 0x04
  s32 mNextState;        // 0x08
  u32 mStateFrames;      // 0x0c
  u16 mStateCount;       // 0x10
  u16* mIds;             // 0x14
  Entry* mEntries; // 0x18
  T* mSubject;           // 0x1c
};
