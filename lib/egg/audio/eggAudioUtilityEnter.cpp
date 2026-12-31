// HOME Menu enter handling for EGG audio.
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

extern "C" {
extern MultiArcAudioMgrView* lbl_80386DB8;
extern SimpleAudioMgrView* lbl_80386DBC;
extern void (*lbl_80386DC4)(int, int);
extern u32 lbl_80385F68;

void* SoundArchivePlayer_GetSoundPlayer(SoundPlayerHost*, u32);
void SoundPlayer_PauseAllSound(void* player, bool pause, int frames);
void ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(void*, int,
                                                                   int);
void* GetInstance__Q44nw4r3snd6detail9AxManagerFv();
void fn_80213C48();

static inline SoundPlayerHost* getArcPlayerAt(int offset) {
  return reinterpret_cast<ArcAudioMgrView*>(
             reinterpret_cast<u8*>(lbl_80386DB8) + offset)
      ->mPlayer;
}

void AudioUtility_HBM_enter() {
  int max;
  int offset;
  u32 i;
  if (lbl_80386DC4 != NULL) {
    lbl_80386DC4(0, 0);
  }

  if (lbl_80386DBC != NULL) {
    for (i = 0; i < lbl_80386DBC->getPlayer()->mSoundPlayerCount; i++) {
      SoundPlayer_PauseAllSound(
          SoundArchivePlayer_GetSoundPlayer(lbl_80386DBC->getPlayer(), i),
          true, lbl_80385F68);
    }
  }

  if (lbl_80386DB8 != NULL) {
    max = lbl_80386DB8->mCount;
    int j = 0;
    offset = 0;
    for (; j < max; j++) {
      for (u32 k = 0; k < getArcPlayerAt(offset)->mSoundPlayerCount; k++) {
        SoundPlayer_PauseAllSound(
            SoundArchivePlayer_GetSoundPlayer(getArcPlayerAt(offset), k),
            true, lbl_80385F68);
      }
      offset += 0x4d8;
    }
  }

  ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(
      GetInstance__Q44nw4r3snd6detail9AxManagerFv(), 0, 250);
  ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(
      GetInstance__Q44nw4r3snd6detail9AxManagerFv(), 1, 250);
  ClearEffect__Q44nw4r3snd6detail9AxManagerFQ34nw4r3snd6AuxBusi(
      GetInstance__Q44nw4r3snd6detail9AxManagerFv(), 2, 250);

  fn_80213C48();
}
}
