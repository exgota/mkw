#include <egg/core/eggDisposer.hpp>
#include <kart/KartObjectManager.hpp>
#include <kart/KartObjectProxy.hpp>
#include <rk_types.h>
#include <system/RaceConfig.hpp>

extern "C" {
void AudioItemWarningMgr_destroyInstance();
}

namespace nw4r {
namespace snd {
class SoundHandle {
public:
  SoundHandle() : mSound(nullptr) {}
  void DetachSound();

  void* mSound;
};
} // namespace snd
} // namespace nw4r

namespace EGG {
template <typename T>
class SingletonDisposer : public Disposer {
public:
  virtual ~SingletonDisposer();
};

template <typename T>
SingletonDisposer<T>::~SingletonDisposer() {
  AudioItemWarningMgr_destroyInstance();
}
} // namespace EGG

namespace Audio {

class ItemWarning {
public:
  ItemWarning();
  ~ItemWarning();

  s8 unk_00;                          // 0x00
  Kart::KartSnd* unk_04;              // 0x04
  nw4r::snd::SoundHandle soundHandle; // 0x08
};
static_assert(sizeof(ItemWarning) == 0xC);

class ItemWarningMgr {
public:
  ItemWarningMgr() {}
  ~ItemWarningMgr();

  EGG::SingletonDisposer<ItemWarningMgr> mDisposer; // 0x00
  u8 count;                                         // 0x10
  ItemWarning warnings[4];                          // 0x14
};
static_assert(sizeof(ItemWarningMgr) == 0x44);

} // namespace Audio

extern "C" {
Audio::ItemWarningMgr* lbl_1_bss_4C40;
}

// 0x806f7d58 (0x190) | Audio::ItemWarningMgr::Disposer__dt
template class EGG::SingletonDisposer<Audio::ItemWarningMgr>;

// 0x806f7ee8 (0x88) | Audio::ItemWarningMgr::CreateInstance
extern "C" Audio::ItemWarningMgr* AudioItemWarningMgr_createInstance() {
  if (!lbl_1_bss_4C40) {
    lbl_1_bss_4C40 = new Audio::ItemWarningMgr();
  }
  return lbl_1_bss_4C40;
}

// 0x806f7f70 (0x5C) | Audio::ItemWarning::__dt
Audio::ItemWarning::~ItemWarning() {
  nw4r::snd::SoundHandle* handle = &soundHandle;
  if (handle != nullptr) {
    handle->DetachSound();
  }
}

// 0x806f7fcc (0xE0) | Audio::ItemWarningMgr::DestroyInstance
extern "C" void AudioItemWarningMgr_destroyInstance() {
  if (lbl_1_bss_4C40) {
    Audio::ItemWarningMgr* inst = lbl_1_bss_4C40;
    lbl_1_bss_4C40 = 0;
    delete inst;
  }
}

// 0x806f80ac (0xDC) | Audio::ItemWarningMgr::__dt
Audio::ItemWarningMgr::~ItemWarningMgr() {}

// 0x806f8188 (0x7C) | Audio::ItemWarningMgr::Init
extern "C" void AudioItemWarningMgr_init(Audio::ItemWarningMgr* self, u32 count) {
  self->count = static_cast<u8>(count);
  for (int i = 0; i < self->count; i++) {
    self->warnings[i].unk_00 = static_cast<s8>(i);
    s8 hudId = System::RaceConfig::spInstance->getHudPlayerId(static_cast<u8>(i));
    Kart::KartObject* obj = Kart::KartObjectManager::spInstance->getObject(hudId);
    self->warnings[i].unk_04 = reinterpret_cast<Kart::KartObjectProxy*>(obj)->kartSnd();
  }
}

// 0x806f8204 (0x0C) | Audio::ItemWarningMgr::Shutdown
extern "C" void AudioItemWarningMgr_Shutdown(Audio::ItemWarningMgr* self) {
  self->count = 0;
}

// 0x806f8210 (0x10) | Audio::ItemWarningMgr::GetItemWarning
extern "C" Audio::ItemWarning* AudioItemWarningMgr_getItemWarning(Audio::ItemWarningMgr* self,
                                                                  s32 index) {
  return &self->warnings[index];
}
