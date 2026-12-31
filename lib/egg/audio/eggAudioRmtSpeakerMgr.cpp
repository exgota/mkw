#include <rk_types.h>

extern "C" {
typedef void (*WPADCallback)(s32 chan, s32 result);
s32 WPADProbe(s32 chan, u32* type);
u8 WPADGetSpeakerVolume(void);
s32 OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 level);
}

namespace nw4r {
namespace snd {

class RemoteSpeaker {
public:
  bool Setup(WPADCallback callback);
  void Shutdown(WPADCallback callback);
  bool IsEnabledOutput() const;
  bool IsAvailable() const { return mState == 4; }

  u8 pad[0x8];
  s32 mState; // 0x08
};

namespace detail {
class RemoteSpeakerManager {
public:
  static RemoteSpeakerManager& GetInstance();
  RemoteSpeaker& GetRemoteSpeaker(int idx);
};
} // namespace detail

class SoundSystem {
public:
  static RemoteSpeaker& GetRemoteSpeaker(int idx) {
    return detail::RemoteSpeakerManager::GetInstance().GetRemoteSpeaker(idx);
  }
};

} // namespace snd
} // namespace nw4r

struct AudioRmtSpeakerTask {
  bool mEnable;            // 0x00
  bool mDone;              // 0x01
  u8 pad[2];               // 0x02
  s32 mChannel;            // 0x04
  WPADCallback mpCallback; // 0x08
};

extern "C" {
bool lbl_80386DA0;
u32 lbl_80386DA4;
u32 lbl_80386DA8;
bool lbl_80386DAC;
u8 lbl_80385F60 = 0x58;
AudioRmtSpeakerTask lbl_80383400[0x14];

void fn_802136AC(s32 arg1, s32 arg2);
void fn_8021373C(s32 arg1, s32 arg2);
void fn_802137C8(void);
void fn_80213920(s32 arg1, s32 arg2);
void fn_802139EC(s32 arg1, s32 arg2);
void alf_8b7ad3f5(s32 i, WPADCallback pCallback);
void alf_239d82da(s32 i, WPADCallback pCallback);
void fn_80213B80(void);
void fn_80213C48(void);
}

static inline void add_task(s32 i, WPADCallback pCallback, bool enable) {
  s32 intr = OSDisableInterrupts();

  u32 index = lbl_80386DA8;
  lbl_80383400[index].mChannel = i;
  lbl_80383400[index].mEnable = enable;
  lbl_80383400[index].mpCallback = pCallback;
  lbl_80383400[index].mDone = false;
  if (++lbl_80386DA8 >= 0x14) {
    lbl_80386DA8 = 0;
  }

  OSRestoreInterrupts(intr);
}

static inline void doSetup(s32 i, WPADCallback pCallback) {
  if (!nw4r::snd::SoundSystem::GetRemoteSpeaker(i).Setup(pCallback)) {
    add_task(i, pCallback, true);
    lbl_80383400[lbl_80386DA8].mDone = true;
  }
}

static inline void doShutdown(s32 i, WPADCallback pCallback) {
  nw4r::snd::SoundSystem::GetRemoteSpeaker(i).Shutdown(pCallback);
}

extern "C" {

void fn_802136AC(s32 arg1, s32 arg2) {
  if (arg2 == 0) {
    if (lbl_80383400[lbl_80386DA4].mpCallback != NULL) {
      lbl_80383400[lbl_80386DA4].mpCallback(arg1, arg2);
    }
    lbl_80385F60 = WPADGetSpeakerVolume();
  } else {
    alf_8b7ad3f5(arg1, lbl_80383400[lbl_80386DA4].mpCallback);
  }
  lbl_80383400[lbl_80386DA4].mDone = true;
}

void fn_8021373C(s32 arg1, s32 arg2) {
  if (static_cast<u32>(arg2) + 1 <= 1) {
    if (lbl_80383400[lbl_80386DA4].mpCallback != NULL) {
      lbl_80383400[lbl_80386DA4].mpCallback(arg1, arg2);
    }
  } else {
    alf_239d82da(arg1, lbl_80383400[lbl_80386DA4].mpCallback);
  }
  lbl_80383400[lbl_80386DA4].mDone = true;
}

void fn_802137C8(void) {
  if (!lbl_80386DAC) {
    if (lbl_80386DA8 != lbl_80386DA4) {
      if (lbl_80383400[lbl_80386DA4].mEnable) {
        doSetup(lbl_80383400[lbl_80386DA4].mChannel, fn_802136AC);
      } else {
        doShutdown(lbl_80383400[lbl_80386DA4].mChannel, fn_8021373C);
      }
      lbl_80386DAC = true;
    }
  } else if (lbl_80383400[lbl_80386DA4].mDone) {
    lbl_80386DAC = false;
    lbl_80386DA4++;
    if (lbl_80386DA4 >= 0x14) {
      lbl_80386DA4 = 0;
    }
  }
}

void fn_80213920(s32 arg1, s32 arg2) {
  if (arg2 == 0) {
    lbl_80385F60 = WPADGetSpeakerVolume();
  } else {
    doSetup(arg1, fn_80213920);
  }
}

void fn_802139EC(s32 arg1, s32 arg2) {
  if (arg2 == -1) {
    return;
  }
  if (arg2 == 0) {
    return;
  }
  doShutdown(arg1, fn_802139EC);
}

void alf_8b7ad3f5(s32 i, WPADCallback pCallback) {
  u32 ty;
  if (!lbl_80386DA0 && WPADProbe(i, &ty) != -1) {
    add_task(i, pCallback, true);
  }
}

void alf_239d82da(s32 i, WPADCallback pCallback) {
  u32 ty;
  if (!lbl_80386DA0) {
    if (WPADProbe(i, &ty) == -1) {
      if (!nw4r::snd::SoundSystem::GetRemoteSpeaker(i).IsEnabledOutput()) {
        return;
      }
    }
    add_task(i, pCallback, false);
  }
}

void fn_80213B80(void) {
  u32 ty;
  lbl_80386DA0 = false;
  for (int i = 0; i < 4; i++) {
    if (WPADProbe(i, &ty) != -1) {
      doSetup(i, fn_80213920);
    }
  }
}

void fn_80213C48(void) {
  u32 ty;
  for (int i = 0; i < 4; i++) {
    WPADProbe(i, &ty);
    if (nw4r::snd::SoundSystem::GetRemoteSpeaker(i).IsAvailable()) {
      doShutdown(i, fn_802139EC);
    }
  }
  lbl_80386DA0 = true;
}

} // extern "C"
