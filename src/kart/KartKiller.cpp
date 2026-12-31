// Names and layout informed by Pulsar (MIT License): Kart/KartKiller.hpp, Kart/KartLink.hpp

#define EGG_VECTOR3F_DESTRUCTOR

#include <egg/math/eggMath.hpp>
#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggQuat.hpp>
#include <egg/math/eggVector.hpp>
#include <effect/Items.hpp>
#include <field/CourseModel.hpp>
#include <field/CollisionInfo.hpp>
#include <item/ItemManager.hpp>
#include <kart/BSP.hpp>
#include <kart/KartCollide.hpp>
#include <kart/KartDynamics.hpp>
#include <kart/KartHitbox.hpp>
#include <kart/KartMove.hpp>
#include <kart/KartObjectManager.hpp>
#include <kart/KartObjectProxy.hpp>
#include <kart/KartParam.hpp>
#include <kart/KartPhysicsEngine.hpp>
#include <kart/KartState.hpp>
#include <model/AnmDirector.hpp>
#include <model/ModelCalc.hpp>
#include <model/ModelDirector.hpp>
#include <model/ShadowModelDirector.hpp>
#include <sound/ObjectActor.hpp>
#include <system/CourseMap.hpp>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>

namespace Effects {
class Player {
public:
  u8 _000[0x99c];
  s16 mBulletTimer; // 0x99c
};
} // namespace Effects

extern EGG::Vector3f lbl_802A4148;
extern void VEC3_fromQuaternionRotated(EGG::Vector3f& out, const EGG::Quatf& q,
                                       const EGG::Vector3f& v);

extern "C" {
extern EGG::Vector3f RKSystem_ex;
extern EGG::Vector3f RKSystem_ey;
extern EGG::Vector3f VEC_INFINITY;
extern ClipInfo* lbl_1_bss_4274;
extern const f32 lbl_1_rodata_300;
extern u32* lbl_1_rodata_16FAC;

EGG::Vector3f VEC3_fromCross(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f Vec3_fromScale(const EGG::Vector3f& v, f32 s);
EGG::Vector3f Vec3_scale(const EGG::Vector3f& v, f32 s);
EGG::Vector3f Vec3_add(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f VEC3_sub(const EGG::Vector3f& a, const EGG::Vector3f& b);
EGG::Vector3f fn_1_23ACF8(const EGG::Vector3f& v, const EGG::Vector3f& onto);
void EffectPlayer_createRKKiller(Effects::Player* eff, const EGG::Matrix34f* mtx);
void fn_1_1FC3A4(Kart::KartSnd* snd, f32 ratio);
void fn_1_63B10(Kart::KartCollide* col, s32 a, s32 b, bool c);
void KartBRRESHandle_loadKillerModels(const void* handle, ModelDirector* model, ShadowModelDirector* shadow);
void fn_1_80068(Kart::KartObjectProxy* proxy, u32 idx, bool replace, f32 param);
void KartObjectProxy_toggleVisible(Kart::KartObjectProxy* proxy, bool kartVis, bool billVis, bool evenIfVanished,
                bool driverVis);
void fn_1_8140C(Kart::KartObjectProxy* proxy, u32 eventId);
f32 fn_1_82A30(u32 idx);
bool checkSphereFull__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlfUl(
    Field::CourseModel*, const EGG::Vector3f&, const EGG::Vector3f&, f32, u32, Field::ColInfo*,
    u32*, u32);
const EGG::Vector3f& PlayerPointers_getMalCol2(const Kart::KartObjectProxy* proxy);
}

// Local views for KartNetSender / KartMove / Kart::BRRESHandle
namespace Kart {

struct BRRESHandle {
  u8 _00[0x13];
  u8 mPlayerIdx; // 0x13
};

class KartNetSender {
public:
  u8 _00[0x5a];
  u8 mBulletPoint; // 0x5a
};

struct KartMoveAccess : public KartMove {
  inline void setHitboxScale(f32 s) { mHitboxScale = s; }
  inline void setUnk180(f32 s) { _180 = s; }
  inline void setUpRate(f32 r) { *(f32*)((u8*)this + 0x198) = r; }
  inline EGG::Vector3f& targetUpMut() { return *(EGG::Vector3f*)((u8*)this + 0x19c); }
};

struct QuatPod {
  QuatPod() {}
  QuatPod(const QuatPod& o) : v(o.v), w(o.w) {}
  QuatPod& operator=(const QuatPod& o) {
    v = o.v;
    w = o.w;
    return *this;
  }
  QuatPod(const EGG::Vector3f& _v, f32 _w) NEVER_INLINE;
  inline const EGG::Quatf& asQuat() const { return *reinterpret_cast<const EGG::Quatf*>(this); }
  inline const EGG::Vector3f& vec() const { return *reinterpret_cast<const EGG::Vector3f*>(&v); }
  union {
    struct {
      nw4r::math::_VEC3 v;
      f32 w;
    };
    f64 _align;
  };
};
static_assert(sizeof(QuatPod) == 0x10);

class Killer : public KartObjectProxy {
public:
  class ModelCalc : public ModelCalcCallback {
  public:
    ModelCalc(ModelDirector* model, u8 playerIdx);
    virtual ~ModelCalc() {}
    virtual void calc(u32 param);

  private:
    u8 mPlayerIdx; // 0x14
  };

  explicit Killer(const BRRESHandle& handle);
  virtual ~Killer() {}

  u8 mNextItemPoint;                  // 0x10
  u8 mPrevItemPoint;                  // 0x11
  s16 mDuration;                      // 0x12
  s16 mTargetPosition;                // 0x14
  s16 mWallTimer;                     // 0x16
  s16 mWallBufferTimer;               // 0x18
  f32 mRotLerp;                       // 0x1c
  EGG::Vector3f mUp;                  // 0x20
  f32 mSpeedMult;                     // 0x2c
  bool mIsEnding;                     // 0x30
  bool mHasEnded;                     // 0x31
  ModelDirector* mModel;              // 0x34
  ShadowModelDirector* mShadowModel;  // 0x38
  bool mHasCheckedGravity;            // 0x3c
  bool mUseNoGravity;                 // 0x3d
  bool mIsCourse13;                   // 0x3e
  s32 mNoGravityCooldown;             // 0x40
  u32 mSettings;                      // 0x44
  EGG::Vector3f mWallNormal;          // 0x48
  s32 mStuckHeightTimer;              // 0x54
  f32 mStuckHeightDelta;              // 0x58
  s32 mStuckTurnTimer;                // 0x5c
  f32 mStuckTurnAngle;                // 0x60
};
static_assert(sizeof(Killer::ModelCalc) == 0x18);
static_assert(sizeof(Killer) == 0x64);

} // namespace Kart

// .data (0x808B6828..0x808B687C)
static s16 sMaxDuration = 480;
static s16 sMinDuration = 180;
static f32 sRotLerpMin = 0.03f;
static f32 sRotLerpSlope = 0.003f;
static f32 sRotLerpSmooth = 0.05f;
static f32 sModelHeightOffset = 150.0f;
static f32 sUpLerpFactor = 0.1f;
static s16 sEndDuration = 70;
static s16 sWallCheckFrame1 = 10;
static s16 sWallCheckFrame2 = 60;
static s16 sWallGravityFrame = 10;
static s16 sStuckHeightFrame = 30;
static s16 sStuckHeightDuration = 60;
static s16 sStuckTurnFrame = 80;
static s16 sStuckTurnDuration = 40;
static s16 sWallGravityDuration = 60;
static f32 sNoGravityYOffset = 100.0f;
static f32 sNoGravityUpRate = 0.2f;
static f32 sMaxPointRadius = 1000.0f;
static f32 sMinPointRadius = 700.0f;
static f32 sSteeringForceY = -0.01f;
static f32 sWallNormalYThreshold = -0.75f;
static f32 sStuckHeightScale = 5.0f;
static f32 sStuckHeightMin = 200.0f;
static f32 sStuckTurnAngle = 0.08f;
static f32 sStuckSpeedThreshold = 50.0f;

// .bss (0x809C1960..0x809C196C)
static f32 sRouteNormalThreshold;
static f32 sCourse13OffsetY;
static f32 sCourse13OffsetZ;

extern const s16 sWallBufferFrames;
extern const s16 sWallCancelFrames;

// Forward declarations for C-linkage functions matching symbols.txt
extern "C" {
void KartKiller_activate(Kart::Killer* self, u8 itemPoint);
void KartKiller_update(Kart::Killer* self);
void KartKiller_init(Kart::Killer* self);
void KartKiller_toggleVisible(Kart::Killer* self, bool visible);
void cancelBullet(Kart::Killer* self);
void fn_1_8BEE8(Kart::Killer* self);
void fn_1_8C098(Kart::Killer* self);
Kart::QuatPod fn_1_8C3E4(const Kart::QuatPod& a, const Kart::QuatPod& b) NEVER_INLINE;
bool fn_1_8C4D4(Kart::Killer* self);
f32 fn_1_8C5A0(Kart::Killer* self, const EGG::Vector3f& forward, const EGG::Vector3f& targetPos);
bool fn_1_8C700(Kart::Killer* self, const EGG::Vector3f& point, f32 radius);
bool fn_1_8C7A0(Kart::Killer* self, const EGG::Vector3f& point, const EGG::Vector3f& dir);
void KartKiller_updateDuration(Kart::Killer* self);
EGG::Vector3f fn_1_8CA70(Kart::Killer* self, bool raiseY, f32* outRadius);
EGG::Vector3f fn_1_8CB50(Kart::Killer* self, bool raiseY, f32* outRadius);
EGG::Vector3f fn_1_8CC10(Kart::Killer* self, bool raiseY, f32* outRadius);
f32 fn_1_8CCD0(Kart::Killer* self, u16 idx);
bool KartKiller_updateUps(Kart::Killer* self);
bool fn_1_8CF04(Kart::Killer* self, const EGG::Vector3f& nrm);
void KartKiller_updateSettings(Kart::Killer* self, u8 itemPoint);
void KartKiller_updateGravity(Kart::Killer* self);
void fn_1_8D1E8(Kart::Killer* self);
void fn_1_8D2A4(Kart::Killer* self);
void fn_1_8D52C(Kart::Killer* self);
bool fn_1_8D5B0(Kart::Killer* self, u32 flag);
EGG::Vector3f fn_1_8D5C8(Kart::Killer* self, const EGG::Vector3f& curPos,
                         const EGG::Vector3f& prevPos);
bool fn_1_8D730(Kart::Killer* self, const EGG::Vector3f& pos, bool checkBelow);
bool fn_1_8D928(Kart::Killer* self);
}

static inline void blendKillerUp(EGG::Vector3f& up, const EGG::Vector3f& smoothUp, f32 factor) {
  EGG::Vector3f delta;
  delta.x = smoothUp.x - up.x;
  delta.y = smoothUp.y - up.y;
  delta.z = smoothUp.z - up.z;
  // Keep the scaled vector on the stack before adding it to the current up direction.
  static_cast<volatile f32&>(delta.x) = delta.x * factor;
  static_cast<volatile f32&>(delta.y) = delta.y * factor;
  static_cast<volatile f32&>(delta.z) = delta.z * factor;
  up.x = up.x + delta.x;
  up.y = up.y + delta.y;
  up.z = up.z + delta.z;
}

static inline void updateModelImpl(Kart::Killer* self) {
  if (!self->mModel->isShown()) {
    return;
  }
  EGG::Vector3f modelPos;
  f32 factor = sUpLerpFactor;
  const EGG::Vector3f& smUp = self->kartMove()->smoothedUp();
  blendKillerUp(self->mUp, smUp, factor);
  if (self->mUp.normalise() < FLT_EPSILON) {
    self->mUp = RKSystem_ey;
  }

  const EGG::Vector3f& pos = self->getPos();
  f32 negInitY = -self->bsp()->initialYpos;
  f32 yOff = sModelHeightOffset + negInitY;
  modelPos.x = pos.x + yOff * self->mUp.x;
  modelPos.y = pos.y + yOff * self->mUp.y;
  modelPos.z = pos.z + yOff * self->mUp.z;
  EGG::Matrix34f mtx;
  mtx.makeQT(self->kartDynamics()->fullRot, modelPos);
  self->mModel->setMtx(mtx);
  self->mModel->setScale(1.0f);
  self->mShadowModel->setMtx(mtx);
  self->mShadowModel->setScale(1.0f);
}

static inline void approachImpl(f32& cur, f32 target, f32 rate) {
  cur += rate * (target - cur);
}

static inline f32 calcYawDiffDegImpl(Kart::Killer* self, const EGG::Vector3f& forward,
                                     const EGG::Vector3f& targetPos) {
  f32 deg = 0.0f;
  EGG::Vector3f toTarget = targetPos - self->getPos();
  toTarget.y = 0.0f;
  EGG::Vector3f fwdFlat = forward;
  fwdFlat.y = 0.0f;
  if (fwdFlat.normalise() && toTarget.normalise()) {
    f32 dot = fwdFlat.x * toTarget.x + fwdFlat.y * toTarget.y + fwdFlat.z * toTarget.z;
    f32 crossLen = EGG::Math<f32>::sqrt(VEC3_fromCross(fwdFlat, toTarget).squaredLength());
    f32 angle = EGG::Math<f32>::atan2(crossLen, dot);
    angle = (angle > 0.0f) ? angle : -angle;
    deg = 57.29578f * angle;
  }
  return deg;
}

static inline bool isWithinXZRadiusImpl(Kart::Killer* self, const EGG::Vector3f& point,
                                        f32 radius) {
  bool within = false;
  const EGG::Vector3f& pos = self->getPos();
  f32 dx = point.x - pos.x;
  f32 dz = point.z - pos.z;
  f32 dy = 0.0f;
  EGG::Vector3f diff(dx, dy, dz);
  if (diff.lenSq() < radius * radius) {
    within = true;
  }
  return within;
}

static inline void clampRadiusImpl(f32& val, f32 minVal, f32 maxVal) {
  if (val > maxVal) {
    val = maxVal;
  } else if (val < minVal) {
    val = minVal;
  }
}

static inline void syncItemPointIfStuckImpl(Kart::Killer* self) {
  if (self->mWallTimer == sWallCheckFrame1 || self->mWallTimer == sWallCheckFrame2) {
    u8 curPt = Item::ItemManager::spInstance->getPlayer(self->getPlayerIdx())->mPoint.mIdx;
    u8 nextPt = System::CourseMap::instance()->getNextItemPoint(curPt, 0);
    if (self->mNextItemPoint != curPt && self->mNextItemPoint != nextPt) {
      self->mPrevItemPoint = 0xff;
      u8 pt = curPt;
      self->mNextItemPoint = pt;
      KartKiller_updateSettings(self, pt);
    }
  }
}

static inline void applyGravityStateImpl(Kart::Killer* self) {
  if (self->mUseNoGravity) {
    Kart::KartDynamics* dyn = self->kartDynamics();
    dyn->noGravity = true;
    EGG::Vector3f zero(0.0f, 0.0f, 0.0f);
    self->kartDynamics()->externalVel = zero;
  } else {
    Kart::KartDynamics* dyn = self->kartDynamics();
    dyn->noGravity = false;
  }
}

static inline f32 getItemPointRadiusImpl(u16 idx) {
  const System::MapdataItemPoint::SData* data =
      System::CourseMap::instance()->getItemPoint(idx)->mpData;
  f32 scale = lbl_1_rodata_300;
  f32 dev = data->deviation;
  return dev * scale;
}

static inline bool hasSettingImpl(Kart::Killer* self, u32 flag) {
  bool ret = false;
  if (self->mSettings & flag) {
    ret = true;
  }
  return ret;
}

namespace Kart {

Killer::ModelCalc::ModelCalc(ModelDirector* model, u8 playerIdx)
    : ModelCalcCallback(model, nullptr, nw4r::g3d::ScnObj::CALLBACK_TIMING_C),
      mPlayerIdx(playerIdx) {}

void Killer::ModelCalc::calc(u32 param) {
  (void)param;
  EGG::Matrix34f mtx;
  getNodeWorldMtx(&mtx, "body");
  EffectPlayer_createRKKiller(Effects::Mgr::sInstance->mPlayers[mPlayerIdx], &mtx);
}

Killer::Killer(const BRRESHandle& handle) {
  0.0f;
  1.0f;
  mModel = new ModelDirector(10, lbl_1_bss_4274, 0);
  mShadowModel = new ShadowModelDirector(lbl_1_bss_4274, 1, 0);
  f32 clipDist = fn_1_82A30(1);
  mShadowModel->mClipDistance->mDistanceSquared = clipDist * clipDist;
  ShadowModelManager::spInstance->insertModel(mShadowModel);
  KartBRRESHandle_loadKillerModels(&handle, mModel, mShadowModel);
  mUp = RKSystem_ey;
  new ModelCalc(mModel, handle.mPlayerIdx);
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0xd) {
    mIsCourse13 = true;
  } else {
    mIsCourse13 = false;
  }
}

} // namespace Kart

extern "C" {

void KartKiller_activate(Kart::Killer* self, u8 itemPoint) {
  bool useProvided = false;
  if (itemPoint != 0xff && self->kartState()->on(Kart::KART_FLAG_ONLINE_REMOTE)) {
    useProvided = true;
  }
  u8 pt;
  if (useProvided) {
    pt = itemPoint;
  } else {
    pt = Item::ItemManager::spInstance->getPlayer(self->getPlayerIdx())->mPoint.mIdx;
  }
  self->mNextItemPoint = pt;
  self->mPrevItemPoint = 0xff;
  KartKiller_updateSettings(self, pt);
  self->kartState()->set(Kart::KART_FLAG_IN_A_BULLET);
  self->mDuration = 0;
  self->kartMove()->setBulletHardSpeedLimit();
  f32 megaScale = self->kartStats()->megaScale;
  self->kartPhysicsEngine()->resizeAABB(megaScale);
  self->mRotLerp = sRotLerpMin;
  KartObjectProxy_toggleVisible(self, false, true, false, true);
  self->mUp = self->kartMove()->smoothedUp();
  self->mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  reinterpret_cast<Audio::RaceActor*>(self->kartSnd())->startSoundLimited(0x11a, 0.0f);

  s16 passOffsets[12] = {1, 1, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5};
  u8 playerCount = Kart::KartObjectManager::spInstance->getCount();
  self->mTargetPosition =
      (u8)System::RaceManager::spInstance->getPlayer(self->getPlayerIdx())->position -
      passOffsets[playerCount - 1];
  if (self->mTargetPosition <= 0) {
    self->mTargetPosition = 1;
  }

  self->mHasEnded = false;
  self->mIsEnding = false;
  self->mWallTimer = 0;
  self->mWallBufferTimer = 0;
  updateModelImpl(self);

  Kart::KartDynamics* dyn = self->kartDynamics();
  dyn->inBullet = true;
  self->mSpeedMult = 1.0f;
  self->mHasCheckedGravity = false;
  self->mUseNoGravity = false;
  self->mNoGravityCooldown = 0;
  self->mStuckHeightTimer = 0;
  self->mStuckHeightDelta = 0.0f;
  self->mStuckTurnAngle = 0.0f;
  self->mStuckTurnTimer = 0;
  self->mWallNormal.set(1.0f, 0.0f, 0.0f);

  if (self->kartState()->on(Kart::KART_FLAG_ONLINE_LOCAL)) {
    u8 pt = self->mNextItemPoint;
    self->kartNetSender()->mBulletPoint = pt;
    fn_1_8140C(self, 0x19);
  }
}

void KartKiller_update(Kart::Killer* self) {
  KartKiller_updateGravity(self);
  EGG::Vector3f force(0.0f, sSteeringForceY * self->kartState()->stickX(), 0.0f);
  self->kartDynamics()->angVel2 += force;
  fn_1_8BEE8(self);
  syncItemPointIfStuckImpl(self);

  if (!self->kartState()->on(Kart::KART_FLAG_IN_CANNON)) {
    fn_1_8C098(self);
    applyGravityStateImpl(self);
  }

  fn_1_80068(self, 0x16, true, 1.0f);
  self->mDuration++;
  fn_1_8D2A4(self);
  KartKiller_updateDuration(self);

  if (self->mIsCourse13 && fn_1_8D928(self)) {
    cancelBullet(self);
    fn_1_63B10(self->kartCollide(), 0, 0, true);
  } else {
    if (fn_1_8C4D4(self) || self->mHasEnded) {
      cancelBullet(self);
    }
  }
}

void KartKiller_init(Kart::Killer* self) {
  if (!self->mModel->isShown()) {
    return;
  }
  EGG::Vector3f modelPos;
  f32 factor = sUpLerpFactor;
  const EGG::Vector3f& smUp = self->kartMove()->smoothedUp();
  blendKillerUp(self->mUp, smUp, factor);
  if (self->mUp.normalise() < FLT_EPSILON) {
    self->mUp = RKSystem_ey;
  }

  const EGG::Vector3f& pos = self->getPos();
  f32 negInitY = -self->bsp()->initialYpos;
  f32 yOff = sModelHeightOffset + negInitY;
  modelPos.x = pos.x + yOff * self->mUp.x;
  modelPos.y = pos.y + yOff * self->mUp.y;
  modelPos.z = pos.z + yOff * self->mUp.z;
  EGG::Matrix34f mtx;
  mtx.makeQT(self->kartDynamics()->fullRot, modelPos);
  self->mModel->setMtx(mtx);
  self->mModel->setScale(1.0f);
  self->mShadowModel->setMtx(mtx);
  self->mShadowModel->setScale(1.0f);
}

void KartKiller_toggleVisible(Kart::Killer* self, bool visible) {
  self->mModel->setVisible(visible);
  self->mShadowModel->setVisible(visible);
}

void cancelBullet(Kart::Killer* self) {
  u8 pt = self->mNextItemPoint;
  Item::ItemManager::spInstance->getPlayer(self->getPlayerIdx())->mPoint.init(pt, true);
  self->kartState()->reset(Kart::KART_FLAG_IN_A_BULLET);
  self->kartMove()->setRegularHardSpeedLimit();
  self->kartPhysicsEngine()->resizeAABB(1.0f);
  KartObjectProxy_toggleVisible(self, true, false, false, true);
  self->setScale(EGG::Vector3f(1.0f, 1.0f, 1.0f));
  reinterpret_cast<Audio::RaceActor*>(self->kartSnd())->startSoundLimited(0x11b, 0.0f);
  Item::ItemManager::spInstance->getPlayer(self->getPlayerIdx())->onKillerEnd();
  fn_1_80068(self, 0x28, true, 1.0f);
  self->kartState()->set(Kart::KART_FLAG_AFTER_CANNON);
  Kart::KartDynamics* dyn = self->kartDynamics();
  dyn->noGravity = false;
  self->kartDynamics()->inBullet = false;
  f32 one = 1.0f;
  reinterpret_cast<Kart::KartMoveAccess*>(self->kartMove())->setUnk180(one);
  reinterpret_cast<Kart::KartMoveAccess*>(self->kartMove())->setHitboxScale(one);
}

void fn_1_8BEE8(Kart::Killer* self) {
  PlayerPointers_getMalCol2(self);
  EGG::Vector3f prevPos = fn_1_8CA70(self, self->mUseNoGravity, nullptr);
  EGG::Vector3f curPos = fn_1_8CB50(self, self->mUseNoGravity, nullptr);
  EGG::Vector3f dir = curPos - prevPos;
  dir.normalise2();

  bool advance = fn_1_8C7A0(self, curPos, dir);
  if (!advance) {
    System::CourseMap::instance()->getItemPoint(self->mNextItemPoint);
    const System::MapdataItemPoint::SData* data =
        System::CourseMap::instance()->getItemPoint(self->mNextItemPoint)->mpData;
    f32 dev = data->deviation;
    f32 scale = lbl_1_rodata_300;
    f32 radius = dev * scale;
    clampRadiusImpl(radius, sMinPointRadius, sMaxPointRadius);
    advance = isWithinXZRadiusImpl(self, curPos, radius);
  }

  if (advance) {
    self->mPrevItemPoint = self->mNextItemPoint;
    self->mNextItemPoint =
        System::CourseMap::instance()->getNextItemPoint(self->mNextItemPoint, 0);
    KartKiller_updateSettings(self, self->mNextItemPoint);
  }
}

void fn_1_8C098(Kart::Killer* self) {
  EGG::Vector3f targetPos = fn_1_8CB50(self, self->mUseNoGravity, nullptr);
  EGG::Vector3f toTarget = targetPos - self->getPos();
  if (self->kartState()->field(0) & 0x60) {
    toTarget.y = 0.0f;
  }
  if (!toTarget.normalise()) {
    return;
  }

  Kart::QuatPod curRot = reinterpret_cast<const Kart::QuatPod&>(self->kartDynamics()->mainRot);
  EGG::Quatf deltaRot;
  EGG::Vector3f forward;
  VEC3_fromQuaternionRotated(forward, self->kartDynamics()->mainRot, lbl_802A4148);
  deltaRot.makeVectorRotation(forward, toTarget);
  deltaRot = fn_1_8C3E4(reinterpret_cast<const Kart::QuatPod&>(deltaRot),
                        reinterpret_cast<const Kart::QuatPod&>(self->kartDynamics()->mainRot))
                 .asQuat();

  f32 yawDeg = calcYawDiffDegImpl(self, forward, targetPos);
  approachImpl(self->mRotLerp, sRotLerpMin + yawDeg * sRotLerpSlope, sRotLerpSmooth);
  reinterpret_cast<EGG::Quatf&>(curRot).slerpTo(deltaRot, self->mRotLerp,
                                                reinterpret_cast<EGG::Quatf&>(curRot));

  if (self->mStuckTurnTimer > 0) {
    EGG::Vector3f upVec;
    VEC3_fromQuaternionRotated(upVec, self->kartDynamics()->mainRot, RKSystem_ey);
    EGG::Quatf turnQ;
    turnQ.setAxisRotation(upVec, self->mStuckTurnAngle);
    reinterpret_cast<EGG::Quatf&>(curRot) =
        fn_1_8C3E4(reinterpret_cast<const Kart::QuatPod&>(turnQ), curRot).asQuat();
  }

  reinterpret_cast<EGG::Quatf&>(curRot).normalise();
  self->kartDynamics()->mainRot = reinterpret_cast<EGG::Quatf&>(curRot);
}

Kart::QuatPod fn_1_8C3E4(const Kart::QuatPod& a, const Kart::QuatPod& b) {
  return Kart::QuatPod(
      Vec3_add(Vec3_add(VEC3_fromCross(a.vec(), b.vec()), Vec3_fromScale(b.vec(), a.w)),
               Vec3_fromScale(a.vec(), b.w)),
      a.w * b.w - a.vec().dot(b.vec()));
}

} // extern "C"

Kart::QuatPod::QuatPod(const EGG::Vector3f& _v, f32 _w) : v(_v), w(_w) {}

extern "C" {

bool fn_1_8C4D4(Kart::Killer* self) {
  bool hitWall = false;
  if (self->kartState()->field(0) & 0x60) {
    self->mWallNormal = self->bodyColInfo()->wallNrm;
    self->mWallBufferTimer = sWallBufferFrames;
    hitWall = true;
  }

  bool cancel = false;
  if (hitWall || self->mWallBufferTimer > 0) {
    if (++self->mWallTimer >= sWallCancelFrames) {
      self->mWallTimer = 0;
      cancel = true;
    }
  } else {
    self->mWallTimer = 0;
  }

  self->mWallBufferTimer--;
  if (self->mWallBufferTimer < 0) {
    self->mWallBufferTimer = 0;
  }
  return cancel;
}

f32 fn_1_8C5A0(Kart::Killer* self, const EGG::Vector3f& forward, const EGG::Vector3f& targetPos) {
  f32 deg = 0.0f;
  EGG::Vector3f toTarget = targetPos - self->getPos();
  toTarget.y = 0.0f;
  EGG::Vector3f fwdFlat = forward;
  fwdFlat.y = 0.0f;
  if (fwdFlat.normalise() && toTarget.normalise()) {
    f32 dot = fwdFlat.x * toTarget.x + fwdFlat.y * toTarget.y + fwdFlat.z * toTarget.z;
    f32 crossLen = EGG::Math<f32>::sqrt(VEC3_fromCross(fwdFlat, toTarget).squaredLength());
    f32 angle = EGG::Math<f32>::atan2(crossLen, dot);
    angle = (angle > 0.0f) ? angle : -angle;
    deg = 57.29578f * angle;
  }
  return deg;
}

bool fn_1_8C700(Kart::Killer* self, const EGG::Vector3f& point, f32 radius) {
  return isWithinXZRadiusImpl(self, point, radius);
}

bool fn_1_8C7A0(Kart::Killer* self, const EGG::Vector3f& point, const EGG::Vector3f& dir) {
  bool passed = false;
  EGG::Vector3f delta;
  EGG::Vector3f dirFlat = dir;
  dirFlat.y = 0.0f;
  if (dir.isSmall()) {
    return false;
  }
  nw4r::math::VEC3Sub(&delta, &self->getPos(), &point);
  if (dirFlat.x * delta.x + dirFlat.y * delta.y + dirFlat.z * delta.z > 0.0f) {
    passed = true;
  }
  return passed;
}

void KartKiller_updateDuration(Kart::Killer* self) {
  bool dontDrop = hasSettingImpl(self, 8);
  if (!self->mIsEnding) {
    bool reachedPos = false;
    bool minPassed = false;
    if ((s32)(u8)System::RaceManager::spInstance->getPlayer(self->getPlayerIdx())->position == 1) {
      reachedPos = true;
    } else if ((u8)System::RaceManager::spInstance->getPlayer(self->getPlayerIdx())->position <=
               self->mTargetPosition) {
      reachedPos = true;
    }
    if (self->mDuration > sMinDuration && reachedPos) {
      minPassed = true;
    }
    if ((self->mDuration > sMaxDuration || minPassed) &&
        !self->kartState()->on(Kart::KART_FLAG_IN_CANNON) && !dontDrop) {
      self->mIsEnding = true;
      self->mDuration = 0;
      Effects::Player* eff = Effects::Mgr::sInstance->mPlayers[self->getPlayerIdx()];
      eff->mBulletTimer = 0;
    }
    s16 limit = sMaxDuration + 1;
    if (limit < self->mDuration) {
      self->mDuration = limit;
    }
  } else {
    fn_1_1FC3A4(self->kartSnd(), (f32)self->mDuration / (f32)sEndDuration);
    if (self->mDuration > sEndDuration && !dontDrop) {
      self->mHasEnded = true;
    }
  }
}

EGG::Vector3f fn_1_8CA70(Kart::Killer* self, bool raiseY, f32* outRadius) {
  u8 idx = self->mPrevItemPoint;
  if (idx == 0xff) {
    idx = System::CourseMap::instance()->getPrevItemPoint(self->mNextItemPoint, 0);
  }
  EGG::Vector3f pos;
  System::CourseMap::instance()->getItemPoint(idx)->getPosition(pos);
  if (raiseY) {
    pos.y += sNoGravityYOffset;
  }
  if (outRadius != nullptr) {
    *outRadius = getItemPointRadiusImpl(idx);
  }
  return pos;
}

EGG::Vector3f fn_1_8CB50(Kart::Killer* self, bool raiseY, f32* outRadius) {
  EGG::Vector3f pos;
  System::CourseMap::instance()->getItemPoint(self->mNextItemPoint)->getPosition(pos);
  if (raiseY) {
    pos.y += sNoGravityYOffset;
  }
  if (outRadius != nullptr) {
    *outRadius = getItemPointRadiusImpl(self->mNextItemPoint);
  }
  return pos;
}

EGG::Vector3f fn_1_8CC10(Kart::Killer* self, bool raiseY, f32* outRadius) {
  u8 idx = System::CourseMap::instance()->getNextItemPoint(self->mNextItemPoint, 0);
  EGG::Vector3f pos;
  System::CourseMap::instance()->getItemPoint(idx)->getPosition(pos);
  if (raiseY) {
    pos.y += sNoGravityYOffset;
  }
  if (outRadius != nullptr) {
    *outRadius = getItemPointRadiusImpl(idx);
  }
  return pos;
}

f32 fn_1_8CCD0(Kart::Killer* self, u16 idx) {
  (void)self;
  return getItemPointRadiusImpl(idx);
}

bool KartKiller_updateUps(Kart::Killer* self) {
  bool applied = false;
  EGG::Vector3f up(0.0f, 1.0f, 0.0f);
  EGG::Vector3f targetPos(0.0f, 0.0f, 0.0f);
  if (self->mUseNoGravity) {
    applied = true;
    targetPos = fn_1_8CB50(self, self->mUseNoGravity, nullptr);
    if (self->mStuckHeightTimer > 0) {
      targetPos.y += self->mStuckHeightDelta * sStuckHeightScale;
    }
    EGG::Vector3f toTarget = VEC3_sub(targetPos, self->getPos());
    EGG::Vector3f right;
    VEC3_fromQuaternionRotated(right, self->kartDynamics()->mainRot, RKSystem_ex);
    right.y = 0.0f;
    up = VEC3_fromCross(toTarget, right);
    if (up.y < 0.0f) {
      up.y *= -1.0f;
    }
    if (up.isSmall()) {
      up.set(0.0f, 1.0f, 0.0f);
    } else {
      up.normalise2();
    }
    Kart::KartMoveAccess* move = reinterpret_cast<Kart::KartMoveAccess*>(self->kartMove());
    move->targetUpMut() = up;
    move->up() = move->targetUpMut();
    f32 rate = sNoGravityUpRate;
    reinterpret_cast<Kart::KartMoveAccess*>(self->kartMove())->setUpRate(rate);
  }
  return applied;
}

bool fn_1_8CF04(Kart::Killer* self, const EGG::Vector3f& nrm) {
  (void)self;
  return nrm.y < sWallNormalYThreshold;
}

void KartKiller_updateSettings(Kart::Killer* self, u8 itemPoint) {
  s16 setting0 = System::CourseMap::instance()->getItemPoint(itemPoint)->getSetting(0);
  self->mSettings = 0;
  switch (setting0) {
  case 1:
    self->mSettings |= 1;
    break;
  case 2:
    self->mSettings |= 2;
    break;
  case 3:
    self->mSettings |= 4;
    break;
  }

  s16 setting1 = System::CourseMap::instance()->getItemPoint(itemPoint)->getSetting(1);
  if (setting1 > 0) {
    if (setting1 % 10 == 1) {
      self->mSettings |= 8;
    }
    if ((setting1 % 100) / 10 == 1) {
      self->mSettings |= 0x10;
    }
    if ((setting1 % 1000) / 100 == 1) {
      self->mSettings |= 0x20;
    }
  }
}

void KartKiller_updateGravity(Kart::Killer* self) {
  bool setting3 = hasSettingImpl(self, 4);
  if (hasSettingImpl(self, 1)) {
    self->mUseNoGravity = false;
    self->mHasCheckedGravity = false;
  } else if (hasSettingImpl(self, 2)) {
    self->mUseNoGravity = true;
    self->mHasCheckedGravity = false;
  } else if (!self->mHasCheckedGravity) {
    if (fn_1_8D730(self, self->getPos(), !setting3)) {
      self->mUseNoGravity = true;
      self->mHasCheckedGravity = true;
    }
  }

  if (self->mWallTimer > sWallGravityFrame && self->mWallNormal.y < sWallNormalYThreshold) {
    self->mNoGravityCooldown = sWallGravityDuration;
  }
  if (self->kartState()->on(Kart::KART_FLAG_BEFORE_RESPAWN) || self->mNoGravityCooldown > 0) {
    self->mUseNoGravity = false;
    self->mHasCheckedGravity = false;
  }
  self->mNoGravityCooldown--;
  if (self->mNoGravityCooldown < 0) {
    self->mNoGravityCooldown = 0;
  }
}

void fn_1_8D1E8(Kart::Killer* self) {
  syncItemPointIfStuckImpl(self);
}

void fn_1_8D2A4(Kart::Killer* self) {
  if (self->mNoGravityCooldown == 0 && self->kartMove()->speed() < sStuckSpeedThreshold) {
    if (self->mWallTimer == sStuckHeightFrame) {
      self->mStuckHeightTimer = sStuckHeightDuration;
      EGG::Vector3f targetPos = fn_1_8CB50(self, self->mUseNoGravity, nullptr);
      EGG::Vector3f pos = self->getPos();
      self->mStuckHeightDelta = targetPos.y - pos.y;
      if (self->mStuckHeightDelta < sStuckHeightMin) {
        self->mStuckHeightDelta = sStuckHeightMin;
      }
    }
    if (self->mWallTimer == sStuckTurnFrame) {
      self->mStuckTurnTimer = sStuckTurnDuration;
      EGG::Vector3f seg =
          VEC3_sub(fn_1_8CB50(self, false, nullptr), fn_1_8CA70(self, false, nullptr));
      EGG::Vector3f toTarget = VEC3_sub(fn_1_8CB50(self, false, nullptr), self->getPos());
      EGG::Vector3f perp(0.0f, 0.0f, 0.0f);
      if (!seg.isSmall()) {
        EGG::Vector3f proj = fn_1_23ACF8(toTarget, seg);
        perp = VEC3_sub(toTarget, proj);
      }
      EGG::Vector3f right;
      VEC3_fromQuaternionRotated(right, self->kartDynamics()->mainRot, RKSystem_ex);
      self->mStuckTurnAngle =
          (right.x * perp.x + right.y * perp.y + right.z * perp.z < 0.0f) ? -sStuckTurnAngle
                                                                          : sStuckTurnAngle;
    }
  }

  self->mStuckHeightTimer--;
  self->mStuckTurnTimer--;
  if (self->mStuckHeightTimer < 0 || self->mWallTimer == 0) {
    self->mStuckHeightTimer = 0;
  }
  if (self->mStuckTurnTimer < 0 || self->mWallTimer == 0) {
    self->mStuckTurnTimer = 0;
  }
}

void fn_1_8D52C(Kart::Killer* self) {
  applyGravityStateImpl(self);
}

bool fn_1_8D5B0(Kart::Killer* self, u32 flag) {
  return hasSettingImpl(self, flag);
}

EGG::Vector3f fn_1_8D5C8(Kart::Killer* self, const EGG::Vector3f& curPos,
                         const EGG::Vector3f& prevPos) {
  (void)self;
  static const EGG::Vector3f sUp(0.0f, 1.0f, 0.0f);
  EGG::Vector3f seg = VEC3_sub(curPos, prevPos);
  Field::ColInfo colInfo;
  EGG::Vector3f out;
  if (checkSphereFull__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlfUl(
          Field::CourseModel::spInstance, curPos, VEC_INFINITY, 100.0f, 0x20e80fff, &colInfo,
          lbl_1_rodata_16FAC, 0) &&
      isNonNegative(colInfo.floorDist)) {
    out = colInfo.floorNrm;
  } else {
    EGG::Vector3f side = VEC3_fromCross(seg, sUp);
    out = VEC3_fromCross(side, seg);
  }
  out.normalise2();
  return out;
}

bool fn_1_8D730(Kart::Killer* self, const EGG::Vector3f& pos, bool checkBelow) {
  f32 prevRadius = 0.0f;
  f32 curRadius = 0.0f;
  EGG::Vector3f prevPos = fn_1_8CA70(self, false, &prevRadius);
  EGG::Vector3f curPos = fn_1_8CB50(self, false, &curRadius);
  EGG::Vector3f toTarget = VEC3_sub(curPos, pos);
  EGG::Vector3f nrm = fn_1_8D5C8(self, curPos, prevPos);

  if (checkBelow) {
    if (nrm.x * toTarget.x + nrm.y * toTarget.y + nrm.z * toTarget.z > sRouteNormalThreshold) {
      return false;
    }
  }

  EGG::Vector3f seg = VEC3_sub(curPos, prevPos);
  f32 segLen = seg.normalise();
  f32 projLen = toTarget.x * seg.x + toTarget.y * seg.y + toTarget.z * seg.z;
  f32 dist = 0.0f;
  f32 radius = curRadius;
  if (segLen > 0.0f) {
    EGG::Vector3f diff = VEC3_sub(Vec3_scale(seg, projLen), toTarget);
    dist = EGG::Math<f32>::sqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
    f32 t = projLen / segLen;
    if (t > 1.0f) {
      t = 1.0f;
    } else if (t < 0.0f) {
      t = 0.0f;
    }
    radius = curRadius + t * (prevRadius - curRadius);
  }
  return dist < radius;
}

bool fn_1_8D928(Kart::Killer* self) {
  EGG::Vector3f pos = self->getPos();
  EGG::Vector3f upOff;
  EGG::Vector3f fwdOff;
  Kart::QuatPod rot = reinterpret_cast<const Kart::QuatPod&>(self->kartDynamics()->mainRot);
  EGG::Vector3f fwd;
  VEC3_fromQuaternionRotated(fwd, reinterpret_cast<const EGG::Quatf&>(rot), lbl_802A4148);
  fwdOff.x = fwd.x * sCourse13OffsetZ;
  fwdOff.y = fwd.y * sCourse13OffsetZ;
  fwdOff.z = fwd.z * sCourse13OffsetZ;
  EGG::Vector3f up;
  VEC3_fromQuaternionRotated(up, reinterpret_cast<const EGG::Quatf&>(rot), RKSystem_ey);
  upOff.x = up.x * sCourse13OffsetY;
  upOff.y = up.y * sCourse13OffsetY;
  upOff.z = up.z * sCourse13OffsetY;
  pos += Vec3_add(upOff, fwdOff);

  Field::ColInfo colInfo;
  bool hit =
      checkSphereFull__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlfUl(
          Field::CourseModel::spInstance, pos, VEC_INFINITY, 10.0f, 0x20e80dff, &colInfo,
          lbl_1_rodata_16FAC, 0);
  if (!self->kartState()->on(Kart::KART_FLAG_TOUCHING_GROUND) && self->mWallTimer == 0 && hit) {
    return true;
  }
  return false;
}

} // extern "C"

extern const s16 sWallBufferFrames = 4;
extern const s16 sWallCancelFrames = 120;

inline EGG::Vector3f::~Vector3f() {}
