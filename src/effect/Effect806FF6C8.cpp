#include <egg/core/eggDisposer.hpp>
#include <nw4r/snd/snd_soundHeap.hpp>
#include <nw4r/ut/utList.hpp>
#include <rk_types.h>
#include <rvl/os/osMutex.h>
#include <sound/AudioManager.hpp>
#include <system/RaceConfig.hpp>

struct _ReqEntry {
  u32 id;
  u8 flag;
  u8 pad[11];
};
struct _GroupInfo {
  u32 f0;
  u32 f4;
  u32 f8;
  u32 size1;
  u32 f10;
  u32 size2;
};

namespace Audio {

class GroupBankRequester {
public:
  GroupBankRequester();
  ~GroupBankRequester();

  static void destroyInstance();

  EGG::TDisposer<GroupBankRequester> mDisposer; // 0x00
};

} // namespace Audio

extern "C" {

// BSS definitions
_ReqEntry lbl_1_bss_4CA0[48];
nw4r::ut::List lbl_1_bss_4FA0;
u32 lbl_1_bss_4FAC;
Audio::GroupBankRequester* lbl_1_bss_4FB0[2];

// Data definitions
u8 lbl_1_data_14F20 = 1;

// External data / rodata / bss references
extern u8 sInstance__Q25Audio12SinglePlayer[];
extern u8 spInstance__12RaceAmbience[];
extern u8 lbl_1_bss_4C70[];
extern u8 sInstance__Q25Audio14RaceRSARPlayer[];
extern u8 lbl_1_bss_51C8[];
extern const char sLoadFailedFormats[];

// External function declarations
extern u32 GetFreeSize__Q44nw4r3snd6detail9FrameHeapCFv(const void*);
extern const char* GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(const void*, u32);
extern u32 detail_ReadGroupInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9GroupInfo(
    const void*, u32, _GroupInfo*);
extern u32 func_80632080__Q22UI7SectionFQ22UI9SectionId(u32);
extern u32 SinglePlayer_playBGSound(void*, u32);
extern u32 AudioRaceAmbienceMgr_playIntroAmbience(void*);
extern u32 playSound__12RaceAmbienceFUl(void*, u32);
extern void* AudioFileManager_init(void*, nw4r::snd::SoundHeap*);
extern void AudioSoundTriggerMgr_init(void*);

// Forward declarations for intra-TU calls
u32 AudioFileManager_setRequest(u32 self, u32 arg1);
void* fn_1_1EF4B0(u8* self, s32 flag);
u32 AudioFileManager_loadGroupAsync(u32 groupId);
void fn_1_1EF700(u32 self);
Audio::GroupBankRequester* AudioGroupBankRequester_createInstance();

// 0x806ff6c8 (0x19CB) | Audio::FileManager::SetRequest
u32 AudioFileManager_setRequest(u32 self, u32 arg1) {
  for (s32 i = 0; i < 48; i++) {
    if (lbl_1_bss_4CA0[i].id == self && lbl_1_bss_4CA0[i].flag == arg1) {
      return 0;
    }
  }
  for (s32 i = 0; i < 48; i++) {
    if (lbl_1_bss_4CA0[i].id == (u32)-1) {
      lbl_1_bss_4CA0[i].id = self;
      lbl_1_bss_4CA0[i].flag = (u8)arg1;
      nw4r::ut::List_Append(&lbl_1_bss_4FA0, &lbl_1_bss_4CA0[i]);
      return 1;
    }
  }
  return 0;
}

// 0x806ff864 (0x40B)
void* fn_1_1EF4B0(u8* self, s32 flag) {
  if (self != 0 && flag > 0) {
    operator delete(self);
  }
  return self;
}

// 0x806ff8a4 (0x210B) | Audio::FileManager::LoadGroupAsync
u32 AudioFileManager_loadGroupAsync(u32 groupId) {
  _GroupInfo info;
  char buf[0x80];
  nw4r::snd::SoundHeap* heap = Audio::Manager::sInstance->getSoundHeap();
  u32 isSub = 0;
  if (groupId == 5) {
    u32 p = *(u32*)(*(u8**)sInstance__Q25Audio12SinglePlayer + 0x1C);
    if (p != 0) {
      u32 p2 = *(u32*)p;
      u32 id = (p2 != 0) ? *(u32*)(p2 + 0x90) : (u32)-1;
      if (id == 0x54) {
        return 0;
      }
    }
  }
  if ((groupId - 0x46 <= 0x1A1) || (groupId - 0xF <= 0x29) || groupId == 7 || groupId == 0xC ||
      groupId == 0xA || groupId == 8) {
    isSub = 1;
    u8* sub = *(u8**)lbl_1_bss_4C70;
    heap = reinterpret_cast<nw4r::snd::SoundHeap*>(sub + 4);
    if (*(u32*)(sub + 0x20) == 0) {
      heap = Audio::Manager::sInstance->getSoundHeap();
      isSub = 0;
    }
  }
  u32 res = Audio::Manager::sInstance->loadGroup(groupId, heap, 0);
  OSMutex* mtx = &heap->mMutex;
  OSLockMutex(mtx);
  u32 freeSz = GetFreeSize__Q44nw4r3snd6detail9FrameHeapCFv(&heap->mFrameHeap);
  OSUnlockMutex(mtx);
  if (res == 0) {
    const void* archive = *(const void**)(reinterpret_cast<u8*>(Audio::Manager::sInstance) + 0x100);
    detail_ReadGroupInfo__Q34nw4r3snd12SoundArchiveCFUlPQ44nw4r3snd12SoundArchive9GroupInfo(
        archive, groupId, &info);
    f32 need = (f32)(info.size1 + info.size2);
    f32 avail = (f32)freeSz;
    f32 diff = avail - need;
    const char* label = GetSoundLabelString__Q34nw4r3snd12SoundArchiveCFUl(
        *(const void**)(reinterpret_cast<u8*>(Audio::Manager::sInstance) + 0x100), groupId);
    snprintf(buf, 0x80, sLoadFailedFormats, label, groupId, isSub, diff / 1024.0f);
  }
  fn_1_1EF700(groupId);
  SinglePlayer_playBGSound(*(void**)sInstance__Q25Audio12SinglePlayer, groupId);
  if (groupId == 1) {
    lbl_1_bss_4FAC = Audio::Manager::sInstance->getSoundHeap()->SaveState();
  }
  return res;
}

// 0x806ffab4 (0xF8B)
#pragma dont_inline on
void fn_1_1EF700(u32 self) {
  if (self - 0xF <= 0x29) {
    u32 scene = *(u32*)(*(u8**)sInstance__Q25Audio14RaceRSARPlayer + 0x10);
    switch ((s32)func_80632080__Q22UI7SectionFQ22UI9SectionId(scene)) {
    case 2:
      AudioRaceAmbienceMgr_playIntroAmbience(*(void**)spInstance__12RaceAmbience);
      break;
    case 3:
      AudioSoundTriggerMgr_init(*(void**)lbl_1_bss_51C8);
      break;
    case 1:
      if (scene - 0x32 <= 2) {
        AudioSoundTriggerMgr_init(*(void**)lbl_1_bss_51C8);
      }
      break;
    }
  } else if (self == 0xE) {
    u32 scene = *(u32*)(*(u8**)sInstance__Q25Audio14RaceRSARPlayer + 0x10);
    if ((s32)func_80632080__Q22UI7SectionFQ22UI9SectionId(scene) == 1) {
      if (scene - 0x35 <= 3 || (s32)scene == 0xD) {
        if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
            System::RaceConfig::Settings::CAMERA_MODE_LOSS) {
          playSound__12RaceAmbienceFUl(*(void**)spInstance__12RaceAmbience, 0x21B);
        }
      }
    }
  }
}
#pragma dont_inline reset

} // extern "C"

template class EGG::TDisposer<Audio::GroupBankRequester>;

extern "C" {

// 0x806ffcd8 (0x168B) | Audio::GroupBankRequester::CreateInstance
Audio::GroupBankRequester* AudioGroupBankRequester_createInstance() {
  if (!lbl_1_bss_4FB0[0]) {
    lbl_1_bss_4FB0[0] = new Audio::GroupBankRequester();
  }
  return lbl_1_bss_4FB0[0];
}

} // extern "C"

namespace Audio {

// 0x806ffe40 (0xB4B) | Audio::GroupBankRequester::DestroyInstance
void GroupBankRequester::destroyInstance() {
  if (lbl_1_bss_4FB0[0]) {
    GroupBankRequester* instance = lbl_1_bss_4FB0[0];
    lbl_1_bss_4FB0[0] = nullptr;
    delete instance;
  }
}

// 0x806ffef4 (0x13CB) | Audio::GroupBankRequester::__ct
GroupBankRequester::GroupBankRequester() {
  for (s32 i = 0; i < 48; i++) {
    lbl_1_bss_4CA0[i].id = (u32)-1;
  }
  nw4r::ut::List_Init(&lbl_1_bss_4FA0, 8);
  u8* mgr = reinterpret_cast<u8*>(Audio::Manager::sInstance);
  void* h = AudioFileManager_init(*(void**)(mgr + 0x100), Audio::Manager::sInstance->getSoundHeap());
  *(void**)(*(u8**)(reinterpret_cast<u8*>(Audio::Manager::sInstance) + 0x5BC) + 0x18) = h;
}

// 0x80700030 (0xA4B) | Audio::GroupBankRequester::__dt
GroupBankRequester::~GroupBankRequester() {}

} // namespace Audio

// The second format is for the sound heap loader, which is at 0x25 in the same string block.
extern "C" const char sLoadFailedFormats[] =
    "%s(%d) load failed (heap%d) >> %.2fk\0"
    "%s(%d) load failed (\x8e\x63\x82\xe8 %d)";
