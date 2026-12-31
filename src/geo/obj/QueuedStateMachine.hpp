// Runs the states of an object that also exists on other consoles. A change of state is a request with the frame it
// belongs to. Requests wait in a queue, and an object that is behind runs several frames at once to catch up.
#pragma once

#include <rk_types.h>

template <typename T>
class QueuedStateMachine {
public:
  typedef void (T::*Handler)();

  enum { FRAME_ANY = 0xffffffff };

  QueuedStateMachine(T* owner, u32 stateCount, u32 capacity, f32 catchUpRate) : mOwner(owner), mStateCount(stateCount) {
    if (stateCount) {
      mStates = new State[mStateCount];
      for (u32 i = 0; i < mStateCount; i++) {
        mStates[i].enter = nullptr;
        mStates[i].calc = nullptr;
        mStates[i].name = "?";
      }
      mAllowed = new bool*[mStateCount];
      for (u32 i = 0; i < mStateCount; i++) {
        mAllowed[i] = new bool[mStateCount];
        for (u32 j = 0; j < mStateCount; j++) {
          mAllowed[i][j] = false;
        }
      }
    }
    mCapacity = capacity;
    if (capacity) {
      mRequests = new Request[capacity];
      for (u32 i = 0; i < mCapacity; i++) {
        mRequests[i].id = mStateCount;
        mRequests[i].argument = nullptr;
        mRequests[i].frame = FRAME_ANY;
        mRequests[i].skipTo = mCapacity;
      }
    }
    mCatchUpRate = catchUpRate;
  }
  ~QueuedStateMachine() {
    if (mStateCount) {
      delete[] mStates;
      for (u32 i = 0; i < mStateCount; i++) {
        delete[] mAllowed[i];
      }
      delete[] mAllowed;
    }
    mStateCount = 0;
    if (mCapacity) {
      delete[] mRequests;
    }
    mCapacity = 0;
  }

  void setState(u32 id, Handler enter, Handler calc, const char* name) {
    mStates[id].enter = enter;
    mStates[id].calc = calc;
    mStates[id].name = name;
  }
  /// `to` may follow `from`.
  void allow(u32 from, u32 to) { mAllowed[from][to] = true; }

  void start(u32 id) {
    mBacklog = 0.0f;
    mFrame = 0;
    mLastUpdate = 0;
    mCurrent = 0;
    mLast = 0;
    mRequests[0].id = id;
    mRequests[mLast].argument = nullptr;
    mRequests[mLast].frame = FRAME_ANY;
    mRequests[mLast].skipTo = mCapacity;
    mIsEntered = false;
    mIsReady = false;
    (mOwner->*mStates[id].enter)();
    mIsEntered = true;
  }

  /// Another state follows the last one, if that is allowed.
  void request(u32 id, const void* argument, u32 frame = FRAME_ANY) {
    u32 next = mLast + 1 < mCapacity ? mLast + 1 : 0; // spelled out: getNext() allocates differently here
    if (next != mCurrent && mAllowed[mRequests[mLast].id][id]) {
      mLast = next;
      setRequest(id, argument, frame);
    }
  }
  /// Goes to a state without the ones that still wait.
  void force(u32 id, const void* argument, u32 frame = FRAME_ANY) {
    u32 next = getNext(mLast);
    if (next != mCurrent) {
      mLast = next;
      setRequest(id, argument, frame);
      for (u32 i = mCurrent; i != mLast; advance(i)) {
        mRequests[i].skipTo = mLast;
      }
    }
  }

  void calc() {
    u32 frame = mLastUpdate;
    if (frame < FRAME_ANY) {
      frame++;
    }
    calc(frame);
  }
  void calc(u32 frame) {
    mBacklog -= mCatchUpRate;
    if (mBacklog < 0.0f) {
      mBacklog = 0.0f;
    }
    while (mFrame < frame - (u32)mBacklog) {
      if (((mCurrent != mLast && mIsReady) || mRequests[mCurrent].skipTo < mCapacity)) {
        u32 next = mRequests[mCurrent].skipTo < mCapacity ? mRequests[mCurrent].skipTo
                                                          : (mCurrent + 1 < mCapacity ? mCurrent + 1 : 0);
        if (mRequests[next].frame >= FRAME_ANY || mRequests[next].frame <= frame) {
          mCurrent = next;
          mIsEntered = false;
          mIsReady = false;
          if (mRequests[mCurrent].frame < FRAME_ANY) {
            mFrame = mRequests[mCurrent].frame;
          }
          f64 delay = mFrame < frame ? (f32)(frame - mFrame) : 0.0f;
          mBacklog = (f32)delay - mCatchUpRate;
          if (mBacklog < 0.0f) {
            mBacklog = 0.0f;
          }
          continue;
        }
      }
      if (!mIsEntered) {
        if (mStates[mRequests[mCurrent].id].enter) {
          (mOwner->*mStates[mRequests[mCurrent].id].enter)();
        }
        mIsEntered = true;
      } else {
        if (mStates[mRequests[mCurrent].id].calc) {
          (mOwner->*mStates[mRequests[mCurrent].id].calc)();
        }
        if (mFrame < FRAME_ANY) {
          mFrame++;
        }
      }
    }
    mLastUpdate = frame;
  }

  /// The current state may be left now.
  void setReady() { mIsReady = true; }
  /// The current state is over and nothing waits.
  bool isIdle() const { return mCurrent == mLast && mIsReady; }
  const void* getArgument() const { return mRequests[mCurrent].argument; }
  u32 getState() const { return mRequests[mCurrent].id; }
  u32 getLastState() const { return mRequests[mLast].id; }
  u32 getDelay() const { return mLastUpdate - mFrame; }

private:
  struct State {
    Handler enter;    // 0x00, called once
    Handler calc;     // 0x0c, called every frame after that
    const char* name; // 0x18
  };

  struct Request {
    u32 id;               // 0x00
    const void* argument; // 0x04
    u32 frame;            // 0x08
    u32 skipTo;           // 0x0c, a request that does not wait for this one, or the capacity
  };

  void advance(u32& idx) { idx++; idx = idx < mCapacity ? idx : 0; }
  u32 getNext(u32 idx) const {
    u32 next = idx + 1;
    return next < mCapacity ? next : 0;
  }
  void setRequest(u32 id, const void* argument, u32 frame) {
    mRequests[mLast].id = id;
    mRequests[mLast].argument = argument;
    mRequests[mLast].frame = frame;
    mRequests[mLast].skipTo = mCapacity;
  }

  T* mOwner;          // 0x00
  u32 mStateCount;    // 0x04
  State* mStates;     // 0x08
  u32 mCapacity;      // 0x0c
  Request* mRequests; // 0x10
  u32 mCurrent;       // 0x14, the request that runs
  u32 mLast;          // 0x18
  bool mIsEntered;    // 0x1c
  bool mIsReady;      // 0x1d
  bool** mAllowed;    // 0x20, [from][to]
  f32 mCatchUpRate;   // 0x24
  f32 mBacklog;       // 0x28, frames to catch up with
  u32 mFrame;         // 0x2c
  u32 mLastUpdate;    // 0x30
};
