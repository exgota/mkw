#pragma legacy_struct_alignment off

#include <float.h>
#include <math.h>
#include <rk_types.h>

#include <egg/math/eggMath.hpp>
#include <egg/math/eggQuat.hpp>
#include <egg/math/eggVector.hpp>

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
#include "field/CollisionEntries.hpp"
#include "field/CourseModel.hpp"
#include "field/VectorUtil.hpp"
#include "kart/KartCollide.hpp"
#include "kart/KartDynamics.hpp"
#include "kart/KartInput.hpp"
#include "kart/KartMove.hpp"
#include "kart/KartObjectProxy.hpp"
#include "kart/KartPhysics.hpp"
#include "kart/KartPhysicsEngine.hpp"
#include "kart/KartState.hpp"
#include "kart/RKGeom.hpp"
#include "net/MiscPacketHandler.hpp"
#include "system/KPadController.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

extern EGG::Vector3f lbl_802A4100;
extern EGG::Vector3f RKSystem_ey;
extern EGG::Vector3f VEC_INFINITY;

namespace System {
f32 rawStickToFloat(u8);
}

extern "C" {
extern const f32 lbl_1_rodata_590;
extern const f32 lbl_1_rodata_594;
extern u8 lbl_1_bss_5178[];
extern u8* lbl_1_bss_7068;
extern u8* spInstance__Q26Battle11CoinManager;

struct HandlerEffectsMgr {
  u8 _00[0x68];
  u8** mPlayers;
};
extern HandlerEffectsMgr* sInstance__Q27Effects3Mgr;

struct HandlerItemPlayer {
  u8 _00[0x248];
};
struct HandlerItemManager {
  u8 _00[0x14];
  HandlerItemPlayer* mPlayers;
};
extern HandlerItemManager* spInstance__Q24Item11ItemManager;

void __dl__FPv(void*);
u32 MiscPacketHandler_isPlayerConnected(Net::MiscPacketHandler*, u32);
u32 MiscPacketHandler_getPlayerRH1Timer(Net::MiscPacketHandler*, u32);
const void* MiscPacketHandler_getRacedata(Net::MiscPacketHandler*, u32);
void clearBoost__Q24Kart8KartMoveFv(Kart::KartMove*, s32);
void KartObjectProxy_toggleVisible(Kart::KartObjectProxy*, bool, s32, s32, s32);
void KartObjectProxy_setCamera(Kart::KartObjectProxy*);
void KartObjectProxy_stopCameraMovAndRotation(Kart::KartObjectProxy*);
void fn_1_1F25B8(void*);
f32 Sound3DActor_SetVelocity(void*, void*);
void fn_1_74294(Kart::KartMove*, const EGG::Vector3f*);
void fn_1_80A74(Kart::KartObjectProxy*);
void startUseTimer__Q24Item10ItemPlayerFv(void*);
void fn_1_27799C(Kart::KartAccessor_50*);
void tire0_set_initial_physics_values(Kart::KartSus*);
void fn_1_7D1BC(void* netEvent);
}

namespace Kart {

class KartSnd {
public:
  virtual void vf08();
  virtual void vf0c();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void vf1c();
  virtual void vf20();
  virtual void vf24();
  virtual void vf28();
  virtual void vf2c();
  virtual void vf30();
  virtual void vf34();
  virtual void vf38();
  virtual void vf3c();
  virtual void vf40();
  virtual void vf44();
  virtual void vf48();
  virtual void vf4c();
  virtual void vf50();
  virtual void vf54();
  virtual void vf58();
  virtual void vf5c();
  virtual void vf60();
  virtual void vf64();
  virtual void vf68();
  virtual void vf6c();
  virtual void vf70();
  virtual void vf74();
  virtual void vf78();
  virtual void vf7c();
  virtual void vf80();
  virtual void vf84();
  virtual void vf88();
  virtual void vf8c();
  virtual void vf90();
  virtual void vf94();
  virtual void vf98();
  virtual void vf9c();
  virtual void vfa0();
  virtual void vfa4();
  virtual void vfa8();
  virtual void vfac();
  virtual void vfb0();
  virtual void vfb4();
  virtual void vfb8();
  virtual void vfbc();
  virtual void vfc0();
  virtual void vfc4();
  virtual void vfc8();
  virtual void vfcc();
  virtual void vfd0();
  virtual void vfd4();
  virtual void vfd8();
  virtual void vfdc();
  virtual void vfe0();
  virtual void vfe4();
  virtual void vfe8();
  virtual void vfec();
  virtual void vff0();
  virtual void vff4();
  virtual void vff8();
  virtual void vffc();
  virtual void reset();
};

struct KartNetEventView {
  u8 _00[0x10];
  u32 mFlags0;
  u32 mPrevFlags0;
  u32 mFlags1;
  u32 mPrevFlags1;
  u32 mObjFlags;
  u32 mPrevObjFlags;
};

struct RacedataPacket {
  EGG::Vector3f mPos;  // +0x00 (0x68)
  EGG::Vector3f mDir;  // +0x0c (0x74)
  f32 mSpeed;          // +0x18 (0x80)
  f32 mSoftSpeedLimit; // +0x1c (0x84)
  f32 mAngle;          // +0x20 (0x88)
  EGG::Quatf mQuat;    // +0x24 (0x8c)
  u8 mStickX;          // +0x34 (0x9c)
  u8 mStickY;          // +0x35 (0x9d)
  s8 mUnk9E;           // +0x36 (0x9e)
  s8 mUnk9F;           // +0x37 (0x9f)
  s8 mUnkA0;           // +0x38 (0xa0)
  s8 mUnkA1;           // +0x39 (0xa1)
  s8 mDriftState;      // +0x3a (0xa2)
  s8 mUnkA3;           // +0x3b (0xa3)
  u8 mPlace;           // +0x3c (0xa4)
  u8 mSyncPoint;       // +0x3d (0xa5)
  u16 mFlags;          // +0x3e (0xa6)
  u32 mEventFlags0;    // +0x40 (0xa8)
  u32 mEventFlags1;    // +0x44 (0xac)
  u32 mObjEventFlags;  // +0x48 (0xb0)
};

class RacedataHandler : public KartObjectProxy {
public:
  RacedataHandler(void* netEvent);
  virtual ~RacedataHandler();

  u32 _10;                 // 0x10
  u32 _14;                 // 0x14
  s32 _18;                 // 0x18
  u32 _1C;                 // 0x1c
  EGG::Vector3f _20;       // 0x20
  EGG::Quatf _2C;          // 0x2c
  EGG::Vector3f _3C;       // 0x3c
  f32 _48;                 // 0x48
  f32 _4C;                 // 0x4c
  f32 _50;                 // 0x50
  u8 _54;                  // 0x54
  bool _55;                // 0x55
  s16 _56;                 // 0x56
  u8 _58;                  // 0x58
  u8 _59[3];               // 0x59
  u32 _5C;                 // 0x5c
  u16 _60;                 // 0x60
  u16 _62;                 // 0x62
  KartNetEventView* mEvent;// 0x64
  RacedataPacket mData;    // 0x68
};

// 0x8058985c
RacedataHandler::RacedataHandler(void* netEvent) {
  _58 = 0;
  _60 = 0;
  mEvent = reinterpret_cast<KartNetEventView*>(netEvent);
  mData.mFlags = 0;
  mData.mEventFlags0 = 0;
  mData.mEventFlags1 = 0;
  mData.mObjEventFlags = 0;
  _14 = 0;
  _54 = 0;
  _55 = false;
  _56 = 0;
  _50 = 0.0f;
  _1C = 0;
}

} // namespace Kart

extern "C" {
// 0x805898e4 (unreferenced empty deleting destructor)
void* fn_1_79530(void* self, s32 flag) {
  if (self != 0 && flag > 0) {
    __dl__FPv(self);
  }
  return self;
}
}

namespace Kart {
// 0x80589924
RacedataHandler::~RacedataHandler() {}
} // namespace Kart

#define RACEDATA_FIELDS_DEFER_DEFS
#include "sound/RacedataFields.hpp"

struct RacedataDefaults {
  static u8 d34E0;
  static f32 d34E4, d34E8, d34EC, d34F0, d34F4, d34F8, d34FC, d3500, d3504, d3508, d350C, d3510;
  static u8 d3514;
  static u16 d3516;
  static u32 d3518;
  static s8 d351C, d351D, d351E, d351F;
  static u8 d3520;
};

namespace {

struct Vec3Words {
  u32 x, y, z;
};

struct Vec3Copy : EGG::Vector3f {
  inline Vec3Copy(const EGG::Vector3f& rhs) {
    *reinterpret_cast<Vec3Words*>(this) = *reinterpret_cast<const Vec3Words*>(&rhs);
  }
};

static inline void quatMul(EGG::Quatf& dst, const EGG::Quatf& q1, const EGG::Quatf& q2) {
  dst.set(q1.w * q2.w - q1.x * q2.x - q1.y * q2.y - q1.z * q2.z,
          q1.x * q2.w + q1.w * q2.x + q1.y * q2.z - q1.z * q2.y,
          q1.y * q2.w + q1.w * q2.y + q1.z * q2.x - q1.x * q2.z,
          q1.z * q2.w + q1.w * q2.z + q1.x * q2.y - q1.y * q2.x);
}

static inline EGG::Vector3f scaled(f32 x, f32 y, f32 z, f32 s) {
  return EGG::Vector3f(x * s, y * s, z * s);
}

static inline void approach(EGG::Vector3f& vec, const EGG::Vector3f& target, f32 ratio) {
  f32 targetX = target.x;
  f32 vecX = vec.x;
  f32 dx = targetX - vecX;
  f32 targetY = target.y;
  f32 vecY = vec.y;
  f32 dy = targetY - vecY;
  f32 targetZ = target.z;
  f32 vecZ = vec.z;
  f32 dz = targetZ - vecZ;
  vec += scaled(dx, dy, dz, ratio);
}

static inline void setKartStateFlag(Kart::KartObjectProxy* self, size_t idx, u32 mask, bool on) {
  Kart::KartState* st = self->kartState();
  if (on) {
    st->field(idx) |= mask;
  } else {
    st->field(idx) &= ~mask;
  }
}

static inline bool stepSlerpTimer(f32& timer, f32 step, f32 maxVal) {
  timer += step;
  if (maxVal < timer) {
    timer = maxVal;
    return true;
  }
  return false;
}

static inline u8 clampPlace(u8 v) {
  if (v < 1) {
    v = 1;
  } else if (v > 12) {
    v = 12;
  }
  return v;
}

static inline bool isBattleMode(s32 mode) {
  return mode == 3 || mode == 9 || mode == 10;
}

static inline bool isBattleModeMask(s32 mode) {
  return static_cast<u32>(mode - 3) <= 7u && ((1 << (mode - 3)) & 0xC1);
}

static inline u32 isConnected(Kart::RacedataHandler* self) {
  Net::MiscPacketHandler* h = Net::MiscPacketHandler::spInstance;
  return MiscPacketHandler_isPlayerConnected(h, self->getPlayerIdx());
}

static inline u32 getTimer(Kart::RacedataHandler* self) {
  Net::MiscPacketHandler* h = Net::MiscPacketHandler::spInstance;
  return MiscPacketHandler_getPlayerRH1Timer(h, self->getPlayerIdx());
}

static inline void updateHiddenTimer(Kart::RacedataHandler* self) {
  if ((self->_60 & 2u) != 0) {
    if (isBattleMode(System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) &&
        System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType == 0) {
      Kart::KartAccessor* acc = self->accessor();
      if ((acc->mKartState->field(4) & 0x4000u) == 0) {
        if (++self->_5C > 500) {
          Kart::KartState* state = acc->mKartState;
          u32 bit14 = state->field(4) & 0x1000u;
          if (bit14 == 0 && (state->field(2) & 0x80000u) != 0) {
            KartObjectProxy_toggleVisible(self, (state->field(4) & 0x1000u) == 0, 0, 1, 0);
            self->_5C = 0;
            self->_60 &= ~2u;
            self->kartState()->field(2) &= ~0x80000u;
            *reinterpret_cast<f32*>(reinterpret_cast<u8*>(self->kartMove()) + 0x160) = 1.0f;
          }
        }
      }
    }
  }
}

struct ColInfoLocal {
  inline ColInfoLocal() {
    mBboxLow.x = 0.0f;
    mBboxLow.y = 0.0f;
    mBboxLow.z = 0.0f;
    mBboxHigh.x = 0.0f;
    mBboxHigh.y = 0.0f;
    mBboxHigh.z = 0.0f;
    mDrivableColInfo = 0;
  }

  EGG::Vector3f mBboxLow;
  EGG::Vector3f mBboxHigh;
  EGG::Vector3f mTangentOff;
  EGG::Vector3f mFloorNrm;
  EGG::Vector3f mWallNrm;
  EGG::Vector3f _3C;
  f32 mFloorDist;
  f32 mWallDist;
  f32 _50;
  f32 mPerpendicularity;
  void* mDrivableColInfo;
};

} // namespace

extern "C" {

void fn_1_79BB0(Kart::RacedataHandler* self);
void RacedataHandler_processInputs(Kart::RacedataHandler* self);
void fn_1_7B0E0(Kart::RacedataHandler* self, s32 delay);
void fn_1_7B644(Kart::RacedataHandler* self);
void fn_1_7BA6C(Kart::RacedataHandler* self);
f32 fn_1_7BCD8(Kart::RacedataHandler* self);
void fn_1_7BD28(Kart::RacedataHandler* self, const Kart::RacedataPacket* data);
void fn_1_7C0DC(Kart::RacedataHandler* self);

// 0x80589964
void fn_1_795B0(Kart::RacedataHandler* self) {
  self->_14 = 0;
  self->_54 = 0;
  self->_55 = false;
  self->_56 = 0;
  self->_50 = 0.0f;
  self->_1C = 0;
}

// 0x8058998c
void fn_1_795D8(Kart::RacedataHandler* self) {
  if (System::RaceManager::spInstance->isAtLeastStage(System::RACE) &&
      (self->kartState()->field(4) & 0x1000u) == 0 && isConnected(self) != 0) {
    bool isOut = false;
    {
      Kart::KartNetEventView* ev = self->mEvent;
      ev->mFlags0 = ev->mPrevFlags0;
      ev->mFlags1 = ev->mPrevFlags1;
      ev->mObjFlags = ev->mPrevObjFlags;
    }
    if (isBattleModeMask(System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode)) {
      System::RaceManagerPlayer* player =
          System::RaceManager::spInstance->getPlayer(self->getPlayerIdx());
      if ((player->flags & System::FINISHED) != 0 || (self->_60 & 4u) != 0) {
        isOut = true;
      }
    }
    if (!isOut && getTimer(self) > self->_10) {
      self->_10 = getTimer(self);
      self->_1C = 0;
      fn_1_79BB0(self);
      if ((self->mData.mFlags & 0x80u) != 0) {
        self->mEvent->mPrevFlags0 = self->mData.mEventFlags0;
        self->mEvent->mPrevFlags1 = self->mData.mEventFlags1;
        self->mEvent->mPrevObjFlags = self->mData.mObjEventFlags;
        if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
                System::RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW &&
            self->_54 == 0) {
          Kart::KartNetEventView* ev = self->mEvent;
          ev->mFlags0 = ev->mPrevFlags0;
          ev->mFlags1 = ev->mPrevFlags1;
          ev->mObjFlags = ev->mPrevObjFlags;
        }
        self->_54 = 1;
        self->_18 = static_cast<s32>(self->_10 - self->_14);
        self->_14 = self->_10;
        s32 dt = self->_18;
        if (dt >= 0) {
          fn_1_7BA6C(self);
          RacedataHandler_processInputs(self);
          fn_1_7D1BC(self->mEvent);
          fn_1_7B0E0(self, dt);
        }
        self->_48 = 0.0f;
      }
    } else if (++self->_1C > 0x78u) {
      System::KPadRaceInputState input;
      input.mButtons = 0;
      input.setStickXMirrored(static_cast<u8>(lbl_1_rodata_594));
      input.setStickY(static_cast<u8>(lbl_1_rodata_594));
      input.mIsValid = true;
      reinterpret_cast<System::KPad*>(&self->getInput())->setInputState(&input);
    }
    if (self->_54 != 0 && !isOut) {
      fn_1_7C0DC(self);
      updateHiddenTimer(self);
      if ((self->mData.mFlags & 0x400u) != 0) {
        EGG::Vector3f pos = self->getPos();
        EGG::Quatf rot;
        {
          EGG::Vector3f d;
          d.x = self->mData.mPos.x - pos.x;
          d.y = self->mData.mPos.y - pos.y;
          d.z = self->mData.mPos.z - pos.z;
          d.x *= 0.1f;
          d.y *= 0.1f;
          d.z *= 0.1f;
          pos += d;
        }
        self->kartMove()->setSpeed(0.0f);
        self->kartDynamics()->externalVel = lbl_802A4100;
        self->kartDynamics()->mainRot.slerpTo(self->mData.mQuat, 0.1f, rot);
        self->kartDynamics()->mainRot = rot;
        self->_2C = rot;
        u32 idx = self->getPlayerIdx();
        sInstance__Q27Effects3Mgr->mPlayers[idx][0x69] = 1;
      } else {
        fn_1_7B644(self);
      }
      if ((self->mData.mFlags & 0x800u) != 0) {
        u32 idx = self->getPlayerIdx();
        sInstance__Q27Effects3Mgr->mPlayers[idx][0x6A] = 1;
      }
      self->kartPhysicsEngine()->initPhysicsValues();
    }
  } else {
    const EGG::Vector3f& pos = self->getPos();
    self->_3C.x = pos.x;
    self->_3C.y = pos.y;
    self->_3C.z = pos.z;
    self->_2C = self->kartDynamics()->mainRot;
  }
}

// 0x80589f64
void fn_1_79BB0(Kart::RacedataHandler* self) {
  using namespace Racedata;
  PosVecField pos(RacedataDefaults::d34E4, RacedataDefaults::d34E8, RacedataDefaults::d34EC);
  DirVecField dir(RacedataDefaults::d34F0, RacedataDefaults::d34F4, RacedataDefaults::d34F8);
  SpeedField f80(RacedataDefaults::d34FC);
  SpeedField f84(RacedataDefaults::d34FC);
  AngleField f88(RacedataDefaults::d3500);
  QuatVecField quat(RacedataDefaults::d3504, RacedataDefaults::d3508, RacedataDefaults::d350C);
  UnitField f98(RacedataDefaults::d3510);
  StickField f9C(RacedataDefaults::d3514);
  StickField f9D(RacedataDefaults::d3514);
  Flags16Field fA6(RacedataDefaults::d3516);
  System::FrameField fA8(RacedataDefaults::d3518);
  System::FrameField fAC(RacedataDefaults::d3518);
  Bits3AField f9E(RacedataDefaults::d351C);
  Bits2Field f9F(RacedataDefaults::d351D);
  Bits3AField fA1(RacedataDefaults::d351C);
  Bits3BField fA0(RacedataDefaults::d351E);
  Bits3CField fA2(RacedataDefaults::d351F);
  Bits3CField fA3(RacedataDefaults::d351F);
  System::PlayerIdField fA4(RacedataDefaults::d34E0);
  System::SyncPointField fA5(RacedataDefaults::d3520);
  System::FrameField fB0(RacedataDefaults::d3518);

  Net::MiscPacketHandler* handler = Net::MiscPacketHandler::spInstance;
  const void* packet = MiscPacketHandler_getRacedata(handler, self->getPlayerIdx());
  s32 bit = pos.unpack(packet, 0);
  bit = dir.unpack(packet, bit);
  bit = f80.unpack(packet, bit);
  bit = f84.unpack(packet, bit);
  bit = f88.unpack(packet, bit);
  bit = quat.unpack(packet, bit);
  bit = f98.unpack(packet, bit);
  bit = f9C.unpack(packet, bit);
  bit = f9D.unpack(packet, bit);
  bit = fA6.unpack(packet, bit);
  bit = fA8.unpack(packet, bit);
  bit = fAC.unpack(packet, bit);
  bit = f9E.unpack(packet, bit);
  bit = f9F.unpack(packet, bit);
  bit = fA1.unpack(packet, bit);
  bit = fA0.unpack(packet, bit);
  bit = fA2.unpack(packet, bit);
  bit = fA3.unpack(packet, bit);
  bit = fA4.unpack(packet, bit);
  bit = fA5.unpack(packet, bit);
  fB0.unpack(packet, bit);

  {
    const EGG::Vector3f& v = pos.getValue();
    self->mData.mPos.x = v.x;
    self->mData.mPos.y = v.y;
    self->mData.mPos.z = v.z;
  }
  {
    const EGG::Vector3f& v = dir.getValue();
    self->mData.mDir.x = v.x;
    self->mData.mDir.y = v.y;
    self->mData.mDir.z = v.z;
  }
  self->mData.mSpeed = f80.value;
  self->mData.mSoftSpeedLimit = f84.value;
  self->mData.mAngle = f88.value;
  {
    const EGG::Vector3f& v = quat.getValue();
    self->mData.mQuat.x = v.x;
    self->mData.mQuat.y = v.y;
    self->mData.mQuat.z = v.z;
  }
  self->mData.mQuat.w = f98.value;
  self->mData.mStickX = f9C.value;
  self->mData.mStickY = f9D.value;
  self->mData.mFlags = fA6.value;
  self->mData.mEventFlags0 = fA8.value;
  self->mData.mEventFlags1 = fAC.value;
  self->mData.mUnk9E = f9E.value;
  self->mData.mUnk9F = f9F.value;
  self->mData.mUnkA1 = fA1.value;
  self->mData.mUnkA0 = fA0.value;
  self->mData.mDriftState = fA2.value;
  self->mData.mUnkA3 = fA3.value;
  self->mData.mPlace = fA4.value;
  self->mData.mPlace = clampPlace(self->mData.mPlace);
  self->mData.mSyncPoint = fA5.value;
  self->mData.mObjEventFlags = fB0.value;
}

} // extern "C"

#define RACEDATA_FIELDS_EMIT_UNPACK
#include "sound/RacedataFields.hpp"
#undef RACEDATA_FIELDS_EMIT_UNPACK

extern "C" {

// 0x8058b144
void fn_1_7AD90(Kart::RacedataHandler* self, s32 delay) {
  fn_1_7BA6C(self);
  RacedataHandler_processInputs(self);
  fn_1_7D1BC(self->mEvent);
  fn_1_7B0E0(self, delay);
}

// 0x8058b198
void RacedataHandler_processInputs(Kart::RacedataHandler* self) {
  Vec3Copy pos(self->getPos());
  System::KPadRaceInputState buf;

  u16 pktFlags = self->mData.mFlags;
  u32 btns = 0;
  if (pktFlags & 0x8000u) {
    self->_60 |= 4u;
  } else {
    self->_60 &= ~4u;
  }
  if (pktFlags & 1u) {
    btns |= 1u;
  }
  if (pktFlags & 2u) {
    btns = static_cast<u16>(btns | 2u);
  }
  if (pktFlags & 4u) {
    btns = static_cast<u16>(btns | 8u);
  }
  if (pktFlags & 8u) {
    self->kartState()->field(0) |= 8u;
  }
  setKartStateFlag(self, 2, 0x20000000u, (pktFlags & 0x1000u) != 0);
  setKartStateFlag(self, 0, 0x10u, (pktFlags & 0x10u) != 0);
  buf.mButtons = static_cast<u16>(btns);

  *reinterpret_cast<s32*>(reinterpret_cast<u8*>(self->kartMove()) + 0xCC) = 0;
  if (pktFlags & 0x100u) {
    *reinterpret_cast<s32*>(reinterpret_cast<u8*>(self->kartMove()) + 0xCC) = 1;
  } else if (pktFlags & 0x200u) {
    *reinterpret_cast<s32*>(reinterpret_cast<u8*>(self->kartMove()) + 0xCC) = -1;
  }

  *reinterpret_cast<s16*>(reinterpret_cast<u8*>(self->kartMove()) + 0xFC) = self->mData.mDriftState;

  {
    u8 stickX = self->mData.mStickX;
    if (fabs(static_cast<f32>(stickX)) <= lbl_1_rodata_590) {
      buf.setStickXMirrored(stickX);
    }
  }
  {
    u8 stickY = self->mData.mStickY;
    if (fabs(static_cast<f32>(stickY)) <= lbl_1_rodata_590) {
      buf.setStickY(stickY);
    }
  }

  if (self->getVehicleSpeed() - self->mData.mSpeed > 60.0f ||
      (self->kartState()->field(1) & 0x18u) != 0 ||
      static_cast<f32>(self->_18) > 2500.0f) {
    Kart::KartAccessor* acc = self->accessor();
    self->_60 |= 1u;
    bool hasBoost = true;
    Kart::KartState* st = acc->mKartState;
    if ((st->field(0) & 0x84100000u) == 0 && (st->field(2) & 2u) == 0) {
      hasBoost = false;
    }
    if (hasBoost) {
      clearBoost__Q24Kart8KartMoveFv(self->kartMove(), 0);
    }
  } else {
    self->_60 &= ~1u;
  }

  buf.mIsValid = true;
  reinterpret_cast<System::KPad*>(&self->getInput())->setInputState(&buf);
}

// 0x8058b494
void fn_1_7B0E0(Kart::RacedataHandler* self, s32 delay) {
  EGG::Vector3f dir = self->mData.mDir;
  EGG::Vector3f pos = self->mData.mPos;
  EGG::Vector3f up = self->kartMove()->smoothedUp();
  f32 radius = 100.0f;
  {
    f32 offset = radius - *reinterpret_cast<const f32*>(self->bsp());
    pos.x += offset * up.x;
    pos.y += offset * up.y;
    pos.z += offset * up.z;
  }
  s32 count = delay > 20 ? 20 : delay;
  f32 scale = 1.0f;
  if (count > 3) {
    scale = static_cast<f32>(20 - count) / 17.0f;
  }
  s32 i = 0;
  if (count > 0) {
    for (; i < count; i++) {
      EGG::Vector3f step;
      {
        f32 speed = scale * self->getVehicleSpeed();
        step.x = speed * dir.x;
        step.y = speed * dir.y;
        step.z = speed * dir.z;
      }
      pos += step;
      ColInfoLocal info;
      u32 flags = 0;
      if (Field::CourseModel::spInstance->checkSphereFullPush(
              pos, VEC_INFINITY, 0xEAF8BDFFu, reinterpret_cast<Field::ColInfo*>(&info), &flags,
              radius, 0)) {
        pos += info.mTangentOff;
        bool entry =
            (flags & 0x20E80FFFu) ? Field::findClosestCollisionEntry(&flags, 0x20E80FFFu) : false;
        if (entry) {
          approach(up, info.mFloorNrm, 0.3f);
          up.normalise();
          VEC3_perpInPlane(dir, dir, up, true);
        }
      }
    }
  }
  self->_3C.x = pos.x;
  self->_3C.y = pos.y;
  self->_3C.z = pos.z;
  const EGG::Vector3f& curPos = self->getPos();
  self->_20.x = pos.x - curPos.x;
  self->_20.y = pos.y - curPos.y;
  self->_20.z = pos.z - curPos.z;
  self->_20.y = 0.0f;
  EGG::Quatf inv;
  self->kartDynamics()->mainRot.inverse(inv);
  quatMul(self->_2C, inv, self->mData.mQuat);
  self->_4C = self->mData.mSpeed - self->getVehicleSpeed();
}

// 0x8058b8a8
f32 fn_1_7B4F4(Kart::RacedataHandler* self) {
  f32 turn = *reinterpret_cast<const f32*>(reinterpret_cast<const u8*>(self->kartStats()) + 0x4C);
  f32 stick = -System::rawStickToFloat(self->mData.mStickX);
  f32 c1 = 0.4f;
  f32 c2 = 20.0f;
  f32 c3 = 70.0f;
  turn = stick * turn;
  f32 c4 = 0.5f;
  if (self->getVehicleSpeed() > 0.0f) {
    if (self->getVehicleSpeed() < c2) {
      f32 spd = self->kartMove()->speed();
      f32 ratio = spd / c2;
      turn = turn * c1 + ratio * (turn * (1.0f - c1));
    } else if (self->getVehicleSpeed() < c3) {
      f32 spd = self->kartMove()->speed();
      f32 ratio = 1.0f - (spd - c2) / (c3 - c2);
      turn = turn * c4 + ratio * (turn * (1.0f - c4));
    } else {
      turn = turn * c4;
    }
  }
  return turn;
}

// 0x8058b9f8
void fn_1_7B644(Kart::RacedataHandler* self) {
  if ((self->kartState()->field(1) & 0x400u) != 0) {
    return;
  }
  f32 scale = (self->_60 & 1u) ? 0.8f : 0.1f;
  EGG::Vector3f delta;
  delta.x = scale * self->_20.x;
  delta.y = scale * self->_20.y;
  delta.z = scale * self->_20.z;
  {
    bool isSmall = (delta.squaredLength() <= FLT_EPSILON);
    if (!isSmall) {
      f32 maxStep = (self->_60 & 1u) ? 50.0f : 10.0f;
      f32 len = delta.normalise();
      if (maxStep < len) {
        len = maxStep;
      }
      delta.x *= len;
      delta.y *= len;
      delta.z *= len;
    }
  }
  {
    f32 sq = delta.squaredLength();
    bool isSmall = (sq <= FLT_EPSILON);
    if (!isSmall) {
      if (EGG::Math<f32>::sqrt(sq) > 200.0f) {
        self->kartSnd()->reset();
      }
    }
  }
  {
    f32 ox = self->_20.x;
    f32 oy = self->_20.y;
    f32 oz = self->_20.z;
    self->_20.x = ox - delta.x;
    self->_20.y = oy - delta.y;
    self->_20.z = oz - delta.z;
  }

  RKGeom::rejUnit(delta, delta, self->kartMove()->smoothedUp());

  Kart::KartDynamics* dyn = self->kartDynamics();
  dyn->pos.x += delta.x;
  dyn->pos.y += delta.y;
  dyn->pos.z += delta.z;

  u8* col = reinterpret_cast<u8*>(self->kartCollide());
  *reinterpret_cast<f32*>(col + 0x3C) += delta.x;
  *reinterpret_cast<f32*>(col + 0x40) += delta.y;
  *reinterpret_cast<f32*>(col + 0x44) += delta.z;

  f32 curSpd = self->kartMove()->speed();
  f32 spdScale = (self->_60 & 1u) ? 0.8f : 0.1f;
  f32 spdStep = self->_4C * spdScale;
  self->_4C -= spdStep;
  self->kartMove()->setSpeed(curSpd + spdStep);

  if ((self->kartState()->field(1) & 1u) == 0) {
    f32 tStep = 0.1f;
    if (!stepSlerpTimer(self->_48, tStep, 1.0f)) {
      EGG::Quatf ident;
      ident.set(1.0f, 0.0f, 0.0f, 0.0f);
      EGG::Quatf slerped;
      ident.slerpTo(self->_2C, tStep, slerped);
      const EGG::Quatf& d = self->kartDynamics()->mainRot;
      EGG::Quatf out;
      quatMul(out, d, slerped);
      self->kartDynamics()->mainRot = out;
    }
  }

  fn_1_7BCD8(self);
}

// 0x8058bde0 | Audio::KartActor::Reset
f32 AudioKartActor_reset(u8* self) {
  fn_1_1F25B8(self + 0x94);
  return Sound3DActor_SetVelocity(self, lbl_1_bss_5178);
}

// 0x8058be20
void fn_1_7BA6C(Kart::RacedataHandler* self) {
  EGG::Vector3f diff;
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
          System::RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW &&
      self->_58 == 0) {
    fn_1_7BD28(self, &self->mData);
    fn_1_80A74(self);
    self->_58 = 1;
    return;
  }
  Kart::KartNetEventView* ev = self->mEvent;
  if (((ev->mFlags1 >> 8) & 1u) != ((ev->mPrevFlags1 >> 8) & 1u)) {
    self->kartPhysicsEngine()->resetRespawn();
    fn_1_7BD28(self, &self->mData);
    EGG::Vector3f pos = self->mData.mPos;
    pos.y -= 700.0f;
    fn_1_74294(self->kartMove(), &pos);
    fn_1_80A74(self);
    u32 idx = self->getPlayerIdx();
    startUseTimer__Q24Item10ItemPlayerFv(&spInstance__Q24Item11ItemManager->mPlayers[idx]);
    u16 flags = self->_60;
    self->_5C = 0;
    self->_60 = flags & ~2u;
  } else {
    const EGG::Vector3f& curPos = self->getPos();
    bool shouldWarp = false;
    diff.x = self->mData.mPos.x - curPos.x;
    diff.y = self->mData.mPos.y - curPos.y;
    diff.z = self->mData.mPos.z - curPos.z;
    u32 st1 = self->kartState()->field(1);
    if ((st1 & 0x400u) == 0 && (st1 & 0x18u) == 0) {
      f32 sq = diff.squaredLength();
      bool isSmall = (sq <= FLT_EPSILON);
      if (!isSmall) {
        self->_50 = EGG::Math<f32>::sqrt(sq);
        if (self->_50 > 3500.0f || fabsf(diff.y) > 2500.0f) {
          shouldWarp = true;
        }
      }
    }
    if (self->_55 && self->_56 == 400) {
      shouldWarp = true;
    }
    if (shouldWarp) {
      fn_1_7BD28(self, &self->mData);
      fn_1_80A74(self);
      if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
              System::RaceConfig::Settings::CAMERA_MODE_LIVE_VIEW &&
          (self->kartState()->field(0) & 0x10u) != 0) {
        if ((self->mData.mFlags & 0x2000u) != 0) {
          KartObjectProxy_setCamera(self);
        }
        if ((self->mData.mFlags & 0x4000u) != 0) {
          KartObjectProxy_stopCameraMovAndRotation(self);
        }
      }
    }
  }
}

// 0x8058c088
void fn_1_7BCD4() {}

// 0x8058c08c
f32 fn_1_7BCD8(Kart::RacedataHandler* self) {
  f32 target = self->mData.mAngle;
  Kart::KartMove* mv = self->kartMove();
  f32 cur = *reinterpret_cast<f32*>(reinterpret_cast<u8*>(mv) + 0x9C);
  f32 diff = target - cur;
  *reinterpret_cast<f32*>(reinterpret_cast<u8*>(mv) + 0x9C) = cur + 0.3f * diff;
  return diff;
}

// 0x8058c0dc
void fn_1_7BD28(Kart::RacedataHandler* self, const Kart::RacedataPacket* arg1) {
  self->kartDynamics()->init();
  self->kartMove()->exitCannon();
  self->_3C.x = arg1->mPos.x;
  self->_3C.y = arg1->mPos.y;
  self->_3C.z = arg1->mPos.z;
  self->_20.z = 0.0f;
  self->_20.y = 0.0f;
  self->_20.x = 0.0f;
  self->_2C.x = arg1->mQuat.x;
  self->_2C.y = arg1->mQuat.y;
  self->_2C.z = arg1->mQuat.z;
  self->_2C.w = arg1->mQuat.w;
  self->_4C = 0.0f;
  self->setPos(arg1->mPos);
  Kart::KartDynamics* dyn0 = self->kartDynamics();
  dyn0->mainRot = dyn0->fullRot = arg1->mQuat;
  *reinterpret_cast<EGG::Vector3f*>(reinterpret_cast<u8*>(self->kartMove()) + 0x80) =
      self->kartMove()->dirMut() =
          *reinterpret_cast<EGG::Vector3f*>(reinterpret_cast<u8*>(self->kartMove()) + 0x50) =
              arg1->mDir;
  *reinterpret_cast<f32*>(reinterpret_cast<u8*>(self->kartMove()) + 0x9C) = arg1->mAngle;
  self->kartMove()->setSpeed(arg1->mSpeed);
  self->kartMove()->smoothedUp() = RKSystem_ey;
  self->kartMove()->up() = RKSystem_ey;
  self->kartMove()->clearColInvisibility();
  self->kartPhysicsEngine()->initPhysicsValues();
  {
    Kart::KartPhysics* phys = self->kartPhysics();
    Kart::KartDynamics* d = phys->mpDynamics;
    phys->pos.x = d->pos.x;
    phys->pos.y = d->pos.y;
    phys->pos.z = d->pos.z;
    d = phys->mpDynamics;
    *reinterpret_cast<f32*>(reinterpret_cast<u8*>(phys) + 0xF0) = d->speed.x;
    *reinterpret_cast<f32*>(reinterpret_cast<u8*>(phys) + 0xF4) = d->speed.y;
    *reinterpret_cast<f32*>(reinterpret_cast<u8*>(phys) + 0xF8) = d->speed.z;
  }
  {
    const EGG::Vector3f& p = self->getPos();
    fn_1_74294(self->kartMove(), &p);
  }
  fn_1_27799C(self->kartAccessor_50());
  for (s32 i = 0; i < self->getSuspCount(); ++i) {
    tire0_set_initial_physics_values(self->kartSus(i));
  }
  if (lbl_1_bss_7068 != 0) {
    u8 idx = self->getPlayerIdx();
    (lbl_1_bss_7068 + idx)[0x4EC] = 1;
  }
  if (spInstance__Q26Battle11CoinManager != 0) {
    u8 idx = self->getPlayerIdx();
    (spInstance__Q26Battle11CoinManager + idx)[0x1F68] = 1;
  }
  self->_55 = false;
  self->_56 = 0;
  self->_50 = 0.0f;
}

// 0x8058c3d8
void fn_1_7C024(Kart::RacedataHandler* self) {
  self->kartPhysicsEngine()->resetRespawn();
  fn_1_7BD28(self, &self->mData);
  EGG::Vector3f pos = self->mData.mPos;
  pos.y -= 700.0f;
  fn_1_74294(self->kartMove(), &pos);
  fn_1_80A74(self);
  u32 idx = self->getPlayerIdx();
  startUseTimer__Q24Item10ItemPlayerFv(&spInstance__Q24Item11ItemManager->mPlayers[idx]);
  u16 flags = self->_60;
  self->_5C = 0;
  self->_60 = flags & ~2u;
}

// 0x8058c490
void fn_1_7C0DC(Kart::RacedataHandler* self) {
  if (!self->_55) return;
  s16 v = static_cast<s16>(self->_56 + 1);
  self->_56 = v;
  if (v > 0x190) {
    self->_56 = 0x190;
  }
}

// 0x8058c4c0
void fn_1_7C10C(Kart::RacedataHandler* self) {
  if ((self->_60 & 2u) != 0) {
    System::RaceConfig* rc = System::RaceConfig::spInstance;
    s32 mode = rc->mRaceScenario.mSettings.mGameMode;
    bool isBattle = isBattleMode(mode);
    if (isBattle && rc->mRaceScenario.mSettings.mBattleType == 0) {
      Kart::KartAccessor* acc = self->accessor();
      if ((acc->mKartState->field(4) & 0x4000u) == 0) {
        if (++self->_5C > 500) {
          Kart::KartState* state = acc->mKartState;
          u32 bit14 = state->field(4) & 0x1000u;
          if (bit14 == 0 && (state->field(2) & 0x80000u) != 0) {
            KartObjectProxy_toggleVisible(self, bit14 == 0, 0, 1, 0);
            self->_5C = 0;
            self->_60 &= ~2u;
            self->kartState()->field(2) &= ~0x80000u;
            *reinterpret_cast<f32*>(reinterpret_cast<u8*>(self->kartMove()) + 0x160) = 1.0f;
          }
        }
      }
    }
  }
}

} // extern "C"

#define RACEDATA_FIELDS_EMIT_PACK
#include "sound/RacedataFields.hpp"
#undef RACEDATA_FIELDS_EMIT_PACK

#pragma explicit_zero_data on
u8 RacedataDefaults::d34E0 = 0;
f32 RacedataDefaults::d34E4 = 0.0f;
f32 RacedataDefaults::d34E8 = 0.0f;
f32 RacedataDefaults::d34EC = 0.0f;
f32 RacedataDefaults::d34F0 = 0.0f;
f32 RacedataDefaults::d34F4 = 0.0f;
f32 RacedataDefaults::d34F8 = 0.0f;
f32 RacedataDefaults::d34FC = 0.0f;
f32 RacedataDefaults::d3500 = 0.0f;
f32 RacedataDefaults::d3504 = 0.0f;
f32 RacedataDefaults::d3508 = 0.0f;
f32 RacedataDefaults::d350C = 0.0f;
f32 RacedataDefaults::d3510 = 0.0f;
u8 RacedataDefaults::d3514 = 0;
u16 RacedataDefaults::d3516 = 0;
u32 RacedataDefaults::d3518 = 0;
s8 RacedataDefaults::d351C = 0;
s8 RacedataDefaults::d351D = 0;
s8 RacedataDefaults::d351E = 0;
s8 RacedataDefaults::d351F = 0;
u8 RacedataDefaults::d3520 = 0;
#pragma explicit_zero_data reset
