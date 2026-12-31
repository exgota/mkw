#include <rk_types.h>

struct OSMutex {
  u8 data[0x18];
};

extern "C" {
void OSLockMutex(OSMutex* mutex);
void OSUnlockMutex(OSMutex* mutex);
int GetCurrentLevel__Q44nw4r3snd6detail9FrameHeapCFv(const void* heap);
void LoadState__Q34nw4r3snd9SoundHeapFi(void* heap, int level);
}

namespace nw4r {
namespace ut {
namespace detail {
template <typename T> class AutoLock {
public:
  explicit AutoLock(T& rLockObj) : mLockObj(rLockObj) {
    OSLockMutex(&mLockObj);
  }
  ~AutoLock() { OSUnlockMutex(&mLockObj); }

private:
  T& mLockObj;
};
} // namespace detail
} // namespace ut
} // namespace nw4r

struct SoundHeap {
  void* vt;
  mutable OSMutex mMutex;
  u8 mFrameHeap[0x10];

  int GetCurrentLevel() const {
    nw4r::ut::detail::AutoLock<OSMutex> lock(mMutex);
    return GetCurrentLevel__Q44nw4r3snd6detail9FrameHeapCFv(mFrameHeap);
  }

  void LoadState(int level) {
    LoadState__Q34nw4r3snd9SoundHeapFi(this, level);
  }
};

struct SoundHeapMgr {
  void* vt;
  SoundHeap mHeap;

  inline bool loadStateImpl(s32 id) {
    s32 level = mHeap.GetCurrentLevel();
    if (id > 0 && level >= id) {
      mHeap.LoadState(id);
      return true;
    }
    return false;
  }
};

extern "C" {
bool SoundHeapMgr_loadState_80211874(SoundHeapMgr* self, s32 id) {
  return self->loadStateImpl(id);
}

bool ExpAudioMgr_loadState(u8* self, s32 id) {
  SoundHeapMgr* mgr = reinterpret_cast<SoundHeapMgr*>(self + 0x8);
  return mgr->loadStateImpl(id);
}
}
