// Sound heap locking adapted from ogws.
#include <egg/core/eggDisposer.hpp>
#include <nw4r/snd/snd_soundHeap.hpp>
#include <rvl/os/osMessage.h>
#include <rk_types.h>

extern "C" {
int GetCurrentLevel__Q44nw4r3snd6detail9FrameHeapCFv(const void*);
void SoundHeapMgr_initialize(void*, void*, u32);
void SoundHeapMgr_destroySoundHeap(void*);
}

namespace EGG {

class SoundHeapMgr {
public:
  struct MessageQueue {
    OSMessageQueue mQueue;
    OSMessage mMessages[4];
  };

  SoundHeapMgr() {
    OSInitMessageQueue(&mLoadRequests.mQueue, mLoadRequests.mMessages, 4);
    OSInitMessageQueue(&mSaveRequests.mQueue, mSaveRequests.mMessages, 4);
    OSInitMessageQueue(&mReplies.mQueue, mReplies.mMessages, 4);
  }

  ~SoundHeapMgr();

  virtual bool loadState(s32 level);
  virtual s32 getCurrentLevel();
  virtual void stateProc();

  nw4r::snd::SoundHeap mSoundHeap; // 0x04
  MessageQueue mLevelRequests;     // 0x30
  MessageQueue mLoadRequests;      // 0x60
  MessageQueue mSaveRequests;      // 0x90
  MessageQueue mReplies;           // 0xC0
};

} // namespace EGG

namespace Audio {

class GameHeap;

} // namespace Audio

extern "C" {
Audio::GameHeap* lbl_1_bss_4C70;
extern const u32 sHeapSizes[3] = {0x800000, 0xA00000, 0x700000}; // by heap type
}

namespace Audio {

class GameHeap : public EGG::SoundHeapMgr {
public:
  GameHeap();
  ~GameHeap();

  static void destroyInstance();

  EGG::TDisposer<GameHeap> mDisposer; // 0xF0
  bool mInitialized;                  // 0x100
  s32 mType;                          // 0x104
};

} // namespace Audio

template class EGG::TDisposer<Audio::GameHeap>;

extern "C" {

Audio::GameHeap* AudioGameHeap_createInstance() {
  if (!lbl_1_bss_4C70) {
    lbl_1_bss_4C70 = new Audio::GameHeap();
  }
  return lbl_1_bss_4C70;
}

} // extern "C"

namespace Audio {

void GameHeap::destroyInstance() {
  if (lbl_1_bss_4C70) {
    GameHeap* instance = lbl_1_bss_4C70;
    lbl_1_bss_4C70 = nullptr;
    delete instance;
  }
}

GameHeap::GameHeap() : mInitialized(false) {}

} // namespace Audio

namespace EGG {

SoundHeapMgr::~SoundHeapMgr() {
  SoundHeapMgr_destroySoundHeap(this);
}

} // namespace EGG

namespace Audio {

GameHeap::~GameHeap() {}

} // namespace Audio

extern "C" {

void SomethingSound_createInstance(Audio::GameHeap* self, void* heap) {
  SoundHeapMgr_initialize(self, heap, sHeapSizes[self->mType]);
  self->mInitialized = true;
}

void AudioGameHeap_destroySoundHeap(Audio::GameHeap* self) {
  if (self->mInitialized) {
    SoundHeapMgr_destroySoundHeap(self);
  }
  self->mInitialized = false;
}

u32 AudioGameHeap_setType(Audio::GameHeap* self, s32 type) {
  self->mType = type;
  return sHeapSizes[type] + 0x100;
}

void* fn_1_1EDCEC(void* self, s32 freeMemory) {
  if (self && freeMemory > 0) {
    operator delete(self);
  }
  return self;
}

} // extern "C"

namespace EGG {

static inline s32 getHeapCurrentLevel(nw4r::snd::SoundHeap& heap) {
  s32 level;
  OSMutex* mutex = &heap.mMutex;
  OSLockMutex(mutex);
  level = GetCurrentLevel__Q44nw4r3snd6detail9FrameHeapCFv(&heap.mFrameHeap);
  OSUnlockMutex(mutex);
  return level;
}

void SoundHeapMgr::stateProc() {
  OSMessage msg;
  if (OSReceiveMessage(&mLoadRequests.mQueue, &msg, OS_MESSAGE_NOBLOCK)) {
    OSSendMessage(&mReplies.mQueue, (OSMessage)loadState((s32)msg), OS_MESSAGE_NOBLOCK);
  }
  if (OSReceiveMessage(&mSaveRequests.mQueue, &msg, OS_MESSAGE_NOBLOCK)) {
    OSSendMessage(&mReplies.mQueue, (OSMessage)mSoundHeap.SaveState(), OS_MESSAGE_NOBLOCK);
  }
  if (OSReceiveMessage(&mLevelRequests.mQueue, &msg, OS_MESSAGE_NOBLOCK)) {
    OSSendMessage(&mReplies.mQueue, (OSMessage)getCurrentLevel(), OS_MESSAGE_NOBLOCK);
  }
}

#pragma push
#pragma opt_dead_assignments off
bool SoundHeapMgr::loadState(s32 level) {
  s32 current = getHeapCurrentLevel(mSoundHeap);
  if (level > 0 && current >= level) {
    mSoundHeap.LoadState(level);
    return true;
  }
  return false;
}
#pragma pop

s32 SoundHeapMgr::getCurrentLevel() {
  return getHeapCurrentLevel(mSoundHeap);
}

} // namespace EGG
