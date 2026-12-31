// HOME Menu pause handling for EGG audio.
// Adapted from the CC0 ss EGG eggAudioUtility.cpp.
#include <rk_types.h>

struct SoundPlayerHost {
  u8 _00[0x30];
  u32 mSoundPlayerCount;
};

struct SimpleAudioMgrView {
  u8 _00[0x5bc];
  SoundPlayerHost* mPlayer;

  SoundPlayerHost* getPlayer() const {
    return mPlayer;
  }
};

struct ArcAudioMgrView {
  u8 _00[0x5c4];
  SoundPlayerHost* mPlayer;
  u8 _5C8[0x4d8 - 4];
};

struct MultiArcAudioMgrView {
  u8 _00[0xfc];
  int mCount;
  u8 _100[0x4c4];
};

struct ListData {
  u8 _00[0xc];
};

extern "C" {
void List_Init__Q24nw4r2utFPQ34nw4r2ut4ListUs(ListData*, u16);
}

struct MoveParamMgr {
  ListData mList;

  MoveParamMgr() {
    List_Init__Q24nw4r2utFPQ34nw4r2ut4ListUs(&mList, 0x28);
  }
};

extern "C" {
MoveParamMgr lbl_803834F0; // sMoveParamMgr

MultiArcAudioMgrView* lbl_80386DB8;
SimpleAudioMgrView* lbl_80386DBC;
void (*lbl_80386DC0)();
void (*lbl_80386DC4)(int, int);
u32 lbl_80385F68 = 18;

void* SoundArchivePlayer_GetSoundPlayer(SoundPlayerHost*, u32);
void SoundPlayer_PauseAllSound(void* player, bool pause, int frames);
void ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(void*, int,
                                                                   int);
void* GetInstance__Q44nw4r3snd6detail9AxManagerFv();
void fn_80213C48();
void fn_80213B80();

static inline SoundPlayerHost* getArcPlayer(int i) {
  return reinterpret_cast<ArcAudioMgrView*>(
             reinterpret_cast<u8*>(lbl_80386DB8) + i * 0x4d8)
      ->mPlayer;
}

void AudioUtility_HBM_exit(bool resume) {
  if (lbl_80386DC4 != NULL) {
    lbl_80386DC4(1, resume);
  }

  if (resume) {
    if (lbl_80386DBC != NULL) {
      for (u32 i = 0; i < lbl_80386DBC->getPlayer()->mSoundPlayerCount; i++) {
        SoundPlayer_PauseAllSound(SoundArchivePlayer_GetSoundPlayer(
                        lbl_80386DBC->getPlayer(), i),
                    false, lbl_80385F68);
      }
    }

    if (lbl_80386DB8 != NULL) {
      int max = lbl_80386DB8->mCount;
      for (int j = 0; j < max; j++) {
        for (u32 i = 0; i < getArcPlayer(j)->mSoundPlayerCount; i++) {
          SoundPlayer_PauseAllSound(SoundArchivePlayer_GetSoundPlayer(getArcPlayer(j), i),
                      false, lbl_80385F68);
        }
      }
    }
  }

  if (lbl_80386DC0 != NULL) {
    lbl_80386DC0();
  }

  fn_80213B80();
}
}
