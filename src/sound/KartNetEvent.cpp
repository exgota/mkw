#pragma legacy_struct_alignment off
#include <rk_types.h>

#include "kart/KartJump.hpp"
// Dropped by mwldeppc against Matching KartJump::reset (0x80575AE8); emits 0.0f, 1.0f at .rodata+0x0,+0x4.
namespace Kart {
__declspec(weak) void KartJump::reset() {
  mRot.x = 0.0f;
  mRot.y = 0.0f;
  mRot.z = 0.0f;
  mRot.w = 1.0f;
  mTrickDelay = 0;
}
}
#include "kart/KartMove.hpp"
#include "kart/KartObjectManager.hpp"
#include "kart/KartObjectProxy.hpp"
#include "kart/KartPhysicsEngine.hpp"
#include "kart/KartState.hpp"
#include "system/RaceConfig.hpp"

extern "C" {
void PlayerSub14_update(void*, u32, u32, u32, u32, u32, u32);
void fn_1_70168(Kart::KartMove*);
void PlayerSub10_activateBullet(Kart::KartMove*, u8);
void PlayerSub10_activateMushroom(Kart::KartMove*);
void PlayerSub10_releaseMt(Kart::KartMove*, s32, s32);
void fn_1_6F7B8(Kart::KartMove*);
void fn_1_715F4(Kart::KartMove*);
void fn_1_1A25B0(void*);
void stopUseTimer__Q24Item10ItemPlayerFv(void*);
void fn_1_2C1614(Kart::KartModel*);
void fn_1_355164(void*, s32);
void KartObjectProxy_setDamageType(Kart::KartObject*, s32);

struct NetEffectsMgr {
  u8 _00[0x68];
  void** mPlayers;
};
extern NetEffectsMgr* sInstance__Q27Effects3Mgr;

struct NetItemPlayer {
  u8 _00[0x248];
};
struct NetItemManager {
  u8 _00[0x14];
  NetItemPlayer* mPlayers;
};
extern NetItemManager* spInstance__Q24Item11ItemManager;
}

namespace Kart {

class KartAction : public KartObjectProxy {
public:
  virtual ~KartAction();
  virtual void vf0c();
  virtual void vf10();
};

class KartModel {
public:
  u8 _00[0x0c];
  void* _0c;
};

class KartNetEvent : public KartObjectProxy {
public:
  typedef void (KartNetEvent::*EventFn)();
  typedef void (KartNetEvent::*ObjEventFn)(KartObject*);

  KartNetEvent();
  virtual ~KartNetEvent();

  void onStar();
  void onMega();
  void onBlooper();
  void onEvent03();
  void onShock2();
  void onShrink();
  void onBullet();
  void onMushroom();
  void onStartBoost();
  void onBurnout();
  void onReleaseMt();
  void onEvent11();
  void onEvent13();
  void onAction10();
  void onObjEvent0(KartObject* obj);
  void onObjDamage(KartObject* obj);
  void onCannon0();
  void onCannon1();
  void onCannon2();
  void onColInvisibility();
  void onStop();

  static EventFn sFlags0Handlers[12];
  static EventFn sFlags1Handlers[7];
  static ObjEventFn sObjHandlers[2];

  u32 mFlags0;       // 0x10
  u32 mPrevFlags0;   // 0x14
  u32 mFlags1;       // 0x18
  u32 mPrevFlags1;   // 0x1c
  u32 mObjFlags;     // 0x20
  u32 mPrevObjFlags; // 0x24
};

// 0x8058d4a0
KartNetEvent::KartNetEvent() {}

// 0x8058d4dc
KartNetEvent::~KartNetEvent() {}

} // namespace Kart

namespace {

static inline bool isFlagChanged(u32 flags, u32 prevFlags, u32 bit) {
  u32 mask = 1u << bit;
  return ((flags & mask) != 0) != ((prevFlags & mask) != 0);
}

static inline void callNetEvent(Kart::KartNetEvent* self,
                                const Kart::KartNetEvent::EventFn* table,
                                s8 idx) {
  const Kart::KartNetEvent::EventFn* fn = &table[idx];
  if (*fn != 0) {
    (self->**fn)();
  }
}

static inline void execObjEvents(Kart::KartNetEvent* self) {
  for (u32 i = 0; static_cast<u8>(i) < Kart::KartObjectManager::spInstance->getCount(); ++i) {
    for (u32 j = 0; j < 2; ++j) {
      u8 bit = static_cast<u8>(static_cast<s32>(j) + (static_cast<u32>(static_cast<u8>(i)) << 1));
      u32 mask = 1u << bit;
      if (((self->mObjFlags & mask) != 0) != ((self->mPrevObjFlags & mask) != 0)) {
        Kart::KartObject* obj =
            Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(i));
        (self->*Kart::KartNetEvent::sObjHandlers[static_cast<u8>(j)])(obj);
      }
    }
  }
}

} // namespace

extern "C" {

void fn_1_7D290(Kart::KartNetEvent* self);

// 0x8058d51c
void fn_1_7D168() {}

// 0x8058d520
bool fn_1_7D16C(Kart::KartNetEvent* self, u8 playerIdx, u32 slot) {
  u32 a = self->mObjFlags;
  u32 b = self->mPrevObjFlags;
  u8 bit = static_cast<u8>(slot + (static_cast<u32>(playerIdx) << 1));
  u32 mask = 1u << bit;
  return ((a & mask) != 0) != ((b & mask) != 0);
}

// 0x8058d570
void fn_1_7D1BC(Kart::KartNetEvent* self) {
  fn_1_7D290(self);
  execObjEvents(self);
}

// 0x8058d644
void fn_1_7D290(Kart::KartNetEvent* self) {
  for (u32 i = 0; i < 0x12; ++i) {
    if (isFlagChanged(self->mFlags0, self->mPrevFlags0, i)) {
      Kart::KartPhysicsEngine* pe = self->kartPhysicsEngine();
      PlayerSub14_update(*reinterpret_cast<void**>(reinterpret_cast<u8*>(pe) + 0x14),
                         i, 0, 0, 0, 0xC, 0);
    }
  }
  for (u32 i = 0x13; i < 0x1F; ++i) {
    s8 idx = static_cast<s8>(i - 0x13);
    if (isFlagChanged(self->mFlags0, self->mPrevFlags0, i)) {
      callNetEvent(self, Kart::KartNetEvent::sFlags0Handlers, idx);
    }
  }
  for (u32 i = 0; i < 7; ++i) {
    s8 idx = static_cast<s8>(i);
    if (isFlagChanged(self->mFlags1, self->mPrevFlags1, i)) {
      callNetEvent(self, Kart::KartNetEvent::sFlags1Handlers, idx);
    }
  }
}

// 0x8058d7d8
void fn_1_7D424(Kart::KartNetEvent* self) {
  for (u32 i = 0; static_cast<u8>(i) < Kart::KartObjectManager::spInstance->getCount(); ++i) {
    for (u32 j = 0; j < 2; ++j) {
      u8 bit = static_cast<u8>(static_cast<s32>(j) + (static_cast<u32>(static_cast<u8>(i)) << 1));
      u32 mask = 1u << bit;
      if (((self->mObjFlags & mask) != 0) != ((self->mPrevObjFlags & mask) != 0)) {
        Kart::KartObject* obj =
            Kart::KartObjectManager::spInstance->getObject(static_cast<u8>(i));
        (self->*Kart::KartNetEvent::sObjHandlers[static_cast<u8>(j)])(obj);
      }
    }
  }
}

} // extern "C"

namespace Kart {

// 0x8058d8a8
void KartNetEvent::onStar() {
  kartMove()->activateStar();
}

// 0x8058d8d8
void KartNetEvent::onMega() {
  kartMove()->activateMega();
}

// 0x8058d908
void KartNetEvent::onBlooper() {
  kartMove()->activateGesso(false);
}

// 0x8058d93c
void KartNetEvent::onEvent03() {
  fn_1_70168(kartMove());
}

// 0x8058d960
void KartNetEvent::onShock2() {
  kartMove()->applyShock2();
}

// 0x8058d984
void KartNetEvent::onShrink() {
  kartMove()->activateShrink();
}

// 0x8058d9a8
void KartNetEvent::onBullet() {
  u32 mode = System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode;
  bool isBattle = false;
  if (static_cast<u32>(mode - 3) <= 7u && ((1u << (mode - 3)) & 0xC1)) {
    isBattle = true;
  }
  if (!isBattle) {
    u8* rcv = reinterpret_cast<u8*>(kartNetReceiver());
    PlayerSub10_activateBullet(kartMove(), rcv[0xA5]);
  }
}

// 0x8058da2c
void KartNetEvent::onMushroom() {
  PlayerSub10_activateMushroom(kartMove());
}

// 0x8058da50
void KartNetEvent::onStartBoost() {
  if ((kartState()->field(0) & 0x100000u) == 0) {
    u8* rcv = reinterpret_cast<u8*>(kartNetReceiver());
    kartState()->applyStartBoost(*reinterpret_cast<s8*>(rcv + 0xA0));
  }
}

// 0x8058daa4
void KartNetEvent::onBurnout() {
  if ((kartState()->field(1) & 0x40000u) == 0) {
    reinterpret_cast<KartBurnoutBase*>(reinterpret_cast<u8*>(kartMove()) + 0x264)->start();
  }
}

// 0x8058dae0
void KartNetEvent::onReleaseMt() {
  u8* rcv = reinterpret_cast<u8*>(kartNetReceiver());
  PlayerSub10_releaseMt(kartMove(), 1, *reinterpret_cast<s8*>(rcv + 0xA3));
}

// 0x8058db30
void KartNetEvent::onEvent11() {
  fn_1_6F7B8(kartMove());
}

// 0x8058db54
void KartNetEvent::onEvent13() {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 0) {
    fn_1_715F4(kartMove());
  }
  u32 idx = getPlayerIdx();
  fn_1_1A25B0(sInstance__Q27Effects3Mgr->mPlayers[idx]);
  idx = getPlayerIdx();
  stopUseTimer__Q24Item10ItemPlayerFv(&spInstance__Q24Item11ItemManager->mPlayers[idx]);
}

// 0x8058dbdc
void KartNetEvent::onAction10() {
  kartAction()->vf10();
}

// 0x8058dc0c
void KartNetEvent::onObjEvent0(KartObject* obj) {
  KartModel* model = obj->kartModel();
  fn_1_2C1614(model);
  fn_1_355164(model->_0c, 0xC);
}

// 0x8058dc4c
void KartNetEvent::onObjDamage(KartObject* obj) {
  KartObjectProxy_setDamageType(obj, 0xC);
}

// 0x8058dc58
void KartNetEvent::onCannon0() {
  if ((accessor()->mKartState->field(1) & 0x10u) == 0) {
    kartStateReload()->setCannonPointId(0);
    kartMove()->enterCannon();
  }
}

// 0x8058dc9c
void KartNetEvent::onCannon1() {
  if ((accessor()->mKartState->field(1) & 0x10u) == 0) {
    kartStateReload()->setCannonPointId(1);
    kartMove()->enterCannon();
  }
}

// 0x8058dce0
void KartNetEvent::onCannon2() {
  if ((accessor()->mKartState->field(1) & 0x10u) == 0) {
    kartStateReload()->setCannonPointId(2);
    kartMove()->enterCannon();
  }
}

// 0x8058dd24
void KartNetEvent::onColInvisibility() {
  if ((kartState()->field(2) & 0x2000000u) == 0) {
    kartMove()->setColInvisibility(true);
  }
}

// 0x8058dd60
void KartNetEvent::onStop() {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 0) {
    kartMove()->setStoppedFlags(false);
    u8* rcv = reinterpret_cast<u8*>(kartNetReceiver());
    *reinterpret_cast<u16*>(rcv + 0x60) |= 2;
  }
}

KartNetEvent::EventFn KartNetEvent::sFlags0Handlers[12] = {
  &KartNetEvent::onStar,
  &KartNetEvent::onMega,
  &KartNetEvent::onBlooper,
  &KartNetEvent::onEvent03,
  &KartNetEvent::onShock2,
  &KartNetEvent::onShrink,
  &KartNetEvent::onBullet,
  &KartNetEvent::onMushroom,
  &KartNetEvent::onStartBoost,
  &KartNetEvent::onBurnout,
  &KartNetEvent::onReleaseMt,
  &KartNetEvent::onEvent11,
};

KartNetEvent::EventFn KartNetEvent::sFlags1Handlers[7] = {
  &KartNetEvent::onAction10,
  &KartNetEvent::onEvent13,
  &KartNetEvent::onCannon0,
  &KartNetEvent::onCannon1,
  &KartNetEvent::onCannon2,
  &KartNetEvent::onColInvisibility,
  &KartNetEvent::onStop,
};

KartNetEvent::ObjEventFn KartNetEvent::sObjHandlers[2] = {
  &KartNetEvent::onObjEvent0,
  &KartNetEvent::onObjDamage,
};

} // namespace Kart
