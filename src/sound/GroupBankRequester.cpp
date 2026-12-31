// TU: sound/GroupBankRequester.cpp
// .text: 0x807000d4..0x80700230 (348 bytes, 5 functions)
// Disassembly: build/RMCP01/StaticR/asm/sound/GroupBankRequester.s

#include <nw4r/snd/snd_soundHeap.hpp>
#include <rk_types.h>
#include <rvl/os/osMutex.h>
#include <sound/AudioManager.hpp>

struct _ActorEntry {
  u16 actorId;
  u16 pad;
  u32 groupId;
};

namespace Audio {

class GroupBankRequester {
public:
  void requestLoad(u16 actorId);
};

} // namespace Audio

extern "C" {

// External data / rodata / bss references
extern u32 lbl_1_bss_4FAC;
extern u8 sInstance__Q25Audio14RaceRSARPlayer[];
extern _ActorEntry lbl_1_rodata_11D48[0x3A];

// External function declarations
extern int GetCurrentLevel__Q44nw4r3snd6detail9FrameHeapCFv(const void*);
extern void AudioFileManager_setRequest(u32 groupId, u32 flag);

// Forward declarations for intra-TU calls
void AudioGroupBankRequester_requestLoad(Audio::GroupBankRequester* self, u32 groupId, u32 flag);
void fn_1_1EFDD0();
bool AudioManager_loadState(u8* self, s32 arg1);

// 0x807000d4 (0x38B) | Audio::GroupBankRequester::RequestLoad(id)
void AudioGroupBankRequester_requestLoad(Audio::GroupBankRequester* self, u32 groupId, u32 flag) {
  u32 p = *(u32*)(sInstance__Q25Audio14RaceRSARPlayer);
  if ((p == 0 || *(s32*)((u8*)p + 0x10) != 0x44) && groupId != (u32)-1) {
    AudioFileManager_setRequest(groupId, flag);
  }
}

} // extern "C"

namespace Audio {

// 0x8070010c (0x78B) | Audio::GroupBankRequester::RequestLoad(actorId)
void GroupBankRequester::requestLoad(u16 actorId) {
  u32 p;
  for (s32 i = 0; i < 0x3A; i++) {
    if (actorId == lbl_1_rodata_11D48[i].actorId) {
      u32 gid = lbl_1_rodata_11D48[i].groupId;
      p = *(u32*)(sInstance__Q25Audio14RaceRSARPlayer);
      if (p != 0 && *(s32*)((u8*)p + 0x10) == 0x44) {
        return;
      }
      if (gid != (u32)-1) {
        AudioFileManager_setRequest(gid, 1);
      }
      return;
    }
  }
}

} // namespace Audio

extern "C" {

// 0x80700184 (0x20B)
void fn_1_1EFDD0() {
  Audio::Manager::sInstance->loadState(lbl_1_bss_4FAC);
}

static inline int getLevelImpl(nw4r::snd::SoundHeap* heap) {
  int ret = 0;
  OSMutex* mtx = &heap->mMutex;
  OSLockMutex(mtx);
  ret = GetCurrentLevel__Q44nw4r3snd6detail9FrameHeapCFv(&heap->mFrameHeap);
  OSUnlockMutex(mtx);
  return ret;
}

// 0x807001a4 (0x8CB) | Audio::Manager::LoadState
// vtable: lbl_1_data_16548+0xAC
bool AudioManager_loadState(u8* self, s32 arg1) {
  s32 level = getLevelImpl(reinterpret_cast<nw4r::snd::SoundHeap*>(self + 0xC));
  if (arg1 > 0 && level >= arg1) {
    reinterpret_cast<nw4r::snd::SoundHeap*>(self + 0xC)->LoadState(arg1);
    return true;
  }
  return false;
}

} // extern "C"
