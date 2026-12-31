#pragma once

#include <rk_types.h>

namespace Item {

template <typename T>
struct ItemState {
  typedef void (T::*Func)();

  u16 mId;
  Func mEnter; // may be null
  Func mUpdate;
};

// Runs the states of an object. T has this class as a base.
template <typename T>
class ItemStateMachine {
public:
  enum {
    STATE_NONE = -1,
    INVALID_INDEX = 0xffff,
  };

  ItemStateMachine() {
    resetState();
    mStateCount = 0;
    mStates = nullptr;
    mObj = nullptr;
  }
  virtual ~ItemStateMachine() { delete[] mIndices; }

  void initStates(T* obj, const ItemState<T>* states, u16 count) {
    mObj = obj;
    mStates = states;
    mStateCount = count;
    mIndices = new u16[count];
    for (u16 i = 0; i < count; i++) {
      mIndices[i] = INVALID_INDEX;
    }
    for (u16 i = 0; i < count; i++) {
      mIndices[states[i].mId] = i;
    }
  }

  void resetState() {
    mState = 0;
    mNextState = STATE_NONE;
    mStateFrames = 0;
  }

  void updateState() {
    const ItemState<T>* state;
    if (mNextState >= 0) {
      mState = mNextState;
      mNextState = STATE_NONE;
      mStateFrames = 0;
      state = getState();
      if (state->mEnter) {
        (mObj->*state->mEnter)();
      }
    } else {
      mStateFrames++;
      state = getState();
    }
    if (state->mUpdate) {
      (mObj->*state->mUpdate)();
    }
  }

  const ItemState<T>* getState() const { return &mStates[mIndices[mState]]; }

  u16 mState;                  // 0x04
  s32 mNextState;              // 0x08, the change happens in the next update
  u32 mStateFrames;            // 0x0c
  u16 mStateCount;             // 0x10
  u16* mIndices;               // 0x14, position in the table for each state
  const ItemState<T>* mStates; // 0x18
  T* mObj;                     // 0x1c
};

} // namespace Item
