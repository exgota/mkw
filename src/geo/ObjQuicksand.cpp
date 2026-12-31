// A round field of quicksand. It pulls everything towards its center until a giant Thwomp lands there, which makes the
// sand burst outwards in waves.
// Texts of the header checks that this unit keeps its own copy of. MWCC emits the strings of an
// inline function after the vtables, and those of the first function last, so this one comes before
// the includes.
inline void retainObjQuicksandDiagnostics() {
  const char* const arithmeticFile = "arithmetic.h";
  const char* const squareRootError = "FSqrt: Input is out of the domain.";
}

#pragma legacy_struct_alignment off
#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/math/eggMath.hpp>
#include <float.h>
#include <nw4r/math/mathTriangular.hpp>

#include "field/KCollision.hpp"
#include "field/CollisionEntries.hpp"
#include "field/CollisionInfo.hpp"
#include "field/CourseModel.hpp"
#include "field/DrivableColInfo.hpp"
#include "geo/ObjDrivable.hpp"
#include "geo/course/EggEffect.hpp"
#include "model/AnmDirector.hpp"

inline EGG::Vector3f::~Vector3f() {}

class CameraManager {
public:
  static CameraManager* spInstance;
};

// Strings of the inline functions in nw4r/math, one copy for the whole module.
extern const char lbl_1_data_2B00[]; // "FSqrt: Input is out of the domain."
extern const char lbl_1_data_2B24[]; // "arithmetic.h"

extern "C" {
extern const EGG::Vector3f lbl_802A4100; // zero
extern const EGG::Vector3f RKSystem_ey;
extern const EGG::Vector3f VEC_INFINITY;
extern u32* const lbl_1_rodata_16FAC; // null, for callers that do not need the type mask
int snprintf(char* buffer, size_t size, const char* format, ...);
void VWarning(const char* file, int line, const char* format, ...);
f32 FrSqrt(f32 x);
EGG::Vector3f VEC3_fromNeg(const EGG::Vector3f& v);
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f& a, const EGG::Vector3f& b);
void startShake__13CameraManagerFllf(CameraManager* cameraManager, s32 type, s32 id, f32 strength); // shakes the camera
}

namespace Field {

// Defined in a header of the original, so its constant comes first in this file
__declspec(weak) EGG::Vector3f getColumn(const EGG::Matrix34f& mtx, int column) __attribute__((never_inline));
__declspec(weak) EGG::Vector3f getColumn(const EGG::Matrix34f& mtx, int column) {
  0.0f;
  return EGG::Vector3f(mtx.mtx[0][column], mtx.mtx[1][column], mtx.mtx[2][column]);
}

} // namespace Field

// After getColumn, because the names in it are constants too
#include "geo/ObjDossun.hpp"

using namespace Field;

/// The rows of a GeoHitTable
struct GeoHitTableView {
  s16 getReaction(s32 objId, s16 column) const { return mRows[mRowIndices[objId]][column]; }

  u8 _00[0xc];
  const s16** mRows;      // 0x0c
  const s16* mRowIndices; // 0x10
};

/// The Thwomp in the middle of the quicksand. It falls whenever the sand bursts out.
class ObjQuicksandDossun : public ObjDossunNormal {
public:
  explicit ObjQuicksandDossun(const System::MapdataGeoObj& gobj)
      : ObjDossunNormal(gobj, "\x82\xb3\x82\xce\x82\xad\x82\xcc\x83\x68\x83\x62\x83\x58\x83\x93") {
    mEffect = new EGG::Effect("rk_qsandDossun", 0);
  }
  virtual ~ObjQuicksandDossun() {}

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual u16 getId() const { return 0xf1; }
  virtual const char* getBrresName() const { return "dossun"; }
  virtual const char* getSubFileName() const { return "dossun"; }

  virtual void onStart();
  virtual void update();
  virtual KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                   ObjectReaction objectReaction, EGG::Vector3f& push);
};
static_assert(sizeof(ObjQuicksandDossun) == 0x128);

static const s32 JOINT_COUNT = 20;
#define JOINT_DISTANCE 500.0f

// Distances from the center
#define INNER_RADIUS 3000.0f
#define OUTER_RADIUS 9500.0f

enum QuicksandPhase {
  PHASE_START, // the sand starts to pull towards the center
  PHASE_PULL,
  PHASE_BURST, // waves run over the sand and push everything outwards
};

static u16 sIsSticky; // whether the sand pulls karts down
static s32 sPhaseTime;
static bool sIsControlled; // the phase is set from outside instead of following from the time, and there is no Thwomp

static s16 sPullDuration = 1200; // frames
static s16 sBurstDuration = 800;
static s32 sStartDuration = 600;
static f32 sBurstWaveHeight = 200.0f;
static f32 sBurstHalfPeriod = 40.0f;
static f32 sWaveCount = 1.5f;
static f32 sDepth = 360.0f;
static f32 sDossunHeight = 11000.0f;
static f32 sDossunScale = 3.0f;
static f32 sFadeAngle = 15.0f;
static f32 sAnmRate = 3.0f;
static f32 sFlowSpeed = 13.0f;
static f32 sStickiness = 0.2f;
static f32 sCenterRadius = 900.0f;
static s32 sDossunDelay = 7;
static f32 sCameraShakeDuration = 30.0f;
static f32 sDossunShakeDuration = 180.0f;
static s32 sPhase = PHASE_PULL; // only used if sIsControlled is set
static f32 sCenterPush = 1.0f;

static inline f32 sinRad(f32 angle) { return nw4r::math::SinFIdx(40.743664f * angle); }
static inline f32 cosRad(f32 angle) { return nw4r::math::CosFIdx(40.743664f * angle); }
static inline f32 sinDeg(f32 angle) { return nw4r::math::SinFIdx(0.7111111f * angle); }

static inline f32 squareRoot(f32 x) {
  if (!(x >= 0.0f)) {
    VWarning(lbl_1_data_2B24, 0x273, lbl_1_data_2B00);
  }
  return x <= 0.0f ? 0.0f : x * FrSqrt(x);
}

static inline f32 horizontalLength(const EGG::Vector3f& v) { return squareRoot(v.z * v.z + v.x * v.x); }

static inline f32 clamp(f32 x, f32 low, f32 high) {
  if (x < low) {
    x = low;
  } else if (x > high) {
    x = high;
  }
  return x;
}

static inline u32 getRaceTime() {
  return System::RaceManager::spInstance->isAtLeastStage(System::RACE) ? System::RaceManager::spInstance->timer : 0;
}

static inline void setTranslate(nw4r::g3d::ResNode& node, const EGG::Vector3f& translate) {
  node.SetTranslate(translate.x, translate.y, translate.z);
}

static inline void clear(nw4r::math::VEC3* vector) { vector->x = vector->y = vector->z = 0.0f; }

static inline u32 typeBit(u32 type) { return KCL_TYPE_BIT(type); }

// What differs between the partial and the full collision info

static inline Field::DrivableColInfo* getDrivableColInfo(Field::ColInfoPartial* colInfo) { return nullptr; }
static inline Field::DrivableColInfo* getDrivableColInfo(Field::ColInfo* colInfo) { return colInfo->drivableColInfo; }

static inline void updateInfo(Field::ColInfoPartial* colInfo, f32 dist, const EGG::Vector3f& offset,
                              const EGG::Vector3f& normal, u32 type) {
  nw4r::math::VEC3Minimize(&colInfo->bboxLow, &colInfo->bboxLow, &offset);
  nw4r::math::VEC3Maximize(&colInfo->bboxHigh, &colInfo->bboxHigh, &offset);
}
static inline void updateInfo(Field::ColInfo* colInfo, f32 dist, const EGG::Vector3f& offset,
                              const EGG::Vector3f& normal, u32 type) {
  colInfo->update(dist, offset, normal, typeBit(type));
}

static inline void updateMovement(Field::ColInfoPartial* colInfo, f32 dist, const EGG::Vector3f& movement) {}
static inline void updateMovement(Field::ColInfo* colInfo, f32 dist, const EGG::Vector3f& movement) {
  colInfo->updateFloorVelocity(dist, movement);
}

class ObjQuicksand : public GeoObj::ObjDrivable {
public:
  explicit ObjQuicksand(const System::MapdataGeoObj& gobj);
  virtual ~ObjQuicksand() {}

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadCollision() {}
  virtual void updateCollision() {}
  virtual void updateCurrentCollisionScale() {}
  virtual const char* getBrresName() const { return "quicksand"; }
  virtual const char* getSubFileName() const { return "quicksand"; }
  virtual void loadAnimations() {
    const char* names[1] = {getSubFileName()};
    AnmType types[1] = {ANM_TYPE_TEX_SRT};
    linkAnimations(names, types, 1, nullptr);
    mModel->prepareAllAnimations();
  }
  virtual f32 getCollisionDiameter() const { return 100.0f + mSize.z; }

  virtual bool checkPointFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return checkFullPush(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return checkFull(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return checkPartialPush(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return checkPartial(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }

  virtual bool checkSphereFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkFullPush(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkFull(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSpherePartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkPartialPush(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSpherePartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkPartial(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }

  virtual bool checkPointCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return checkFullPush(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return checkFull(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return checkPartialPush(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }
  virtual bool checkPointCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return checkPartial(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }

  virtual bool checkSphereCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkFullPush(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkFull(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkPartialPush(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return checkPartial(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }

  virtual bool areItemsAllowed() { return true; }
  virtual f32 vf108() { return 100.0f; }
  virtual s32 vf11c(Field::DrivableColInfo* colInfo) { return -1; }

  virtual void onStart();
  virtual void update();
  virtual void calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const EGG::Vector3f& otherPos);
  virtual void updateOtherEntityPosWithRot(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos,
                                           EGG::Vector3f& otherDir);

  static void setPhase(s32 phase);
  static s32 getPhase();
  static void setPhaseTime(s32 time);
  static s32 calcPhase(s32 time);
  static s32 calcPhaseTime(s32 time);

private:
  f32 calcHeight(f32 distance, s32 time);
  nw4r::g3d::ResNode getNode(const char* name) const { return getResMdl().GetResNode(name); }
  static f32 toWorldHeight(f32 height, f32 ground) { return height + ground; }
  f32 calcWaveHeight(s32 time);
  bool calcCollision(const EGG::Vector3f& pos, f32 radius, s32 time, EGG::Vector3f& offset, EGG::Vector3f& normal,
                     f32& dist);
  bool calcCollisionAbove(const EGG::Vector3f& pos, f32 radius, s32 time, EGG::Vector3f& offset, EGG::Vector3f& normal,
                          f32& dist);
  EGG::Vector3f calcFlow(s32 time, const EGG::Vector3f& pos);

  nw4r::g3d::ResMdl getResMdl() const { return *(nw4r::g3d::ResMdl*)&mModel->mResMdl; }

  // The same check four times: with full or partial collision info, and with or without a collision entry
  template <class Info>
  bool checkFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                     u32* typeMaskOut, u32 start);
  template <class Info>
  bool checkFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                 u32* typeMaskOut, u32 start);
  template <class Info>
  bool checkPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                        u32* typeMaskOut, u32 start);
  template <class Info>
  bool checkPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                    u32* typeMaskOut, u32 start);

  f32 _ac;                      // radians. Not used
  EGG::Vector3f mSize;          // 0xb0
  u32 mJointIds[JOINT_COUNT];   // 0xbc
  ObjQuicksandDossun* mDossun;  // 0x10c
  EGG::Effect* mSmokeEffect;    // 0x110
  f32 mGroundHeight;            // 0x114
};
static_assert(sizeof(ObjQuicksand) == 0x118);

void ObjQuicksand::setPhase(s32 phase) {
  // These constants come from an inline function in a shared header that nothing here calls
  FLT_EPSILON;
  -1.0f;
  299.0f;
  1.9f;
  10.0f;
  0.5f;

  sPhase = phase;
}

s32 ObjQuicksand::getPhase() { return sPhase; }

void ObjQuicksand::setPhaseTime(s32 time) { sPhaseTime = time; }

s32 ObjQuicksand::calcPhase(s32 time) {
  if (sIsControlled) {
    return sPhase;
  }
  s32 phaseTime = time % (sStartDuration + (sPullDuration + sBurstDuration));
  if (phaseTime < sPullDuration) {
    return PHASE_PULL;
  } else {
    return phaseTime < sPullDuration + sBurstDuration ? PHASE_BURST : PHASE_START;
  }
}

s32 ObjQuicksand::calcPhaseTime(s32 time) {
  if (sIsControlled) {
    return sPhaseTime;
  }
  s32 phaseTime = time % (sStartDuration + (sPullDuration + sBurstDuration));
  if (phaseTime < sPullDuration) {
    return phaseTime;
  }
  if (phaseTime < sPullDuration + sBurstDuration) {
    return phaseTime - sPullDuration;
  }
  return phaseTime - (sPullDuration + sBurstDuration);
}

void ObjQuicksandDossun::onStart() {
  mGroundDuration = sBurstDuration;
  setPositionY(sDossunHeight);
  mWaitTime = 10000;
  ObjDossunBase::onStart();
  mShakeDuration = sDossunShakeDuration;
}

void ObjQuicksandDossun::update() {
  f32 time = getRaceTime();
  s32 phase = ObjQuicksand::calcPhase(time);
  s32 phaseTime = ObjQuicksand::calcPhaseTime(time);
  switch (phase) {
  case PHASE_PULL:
    phaseTime += sDossunDelay;
    mWaitTime = sPullDuration - (phaseTime + mFallDuration + 10);
    if (mWaitTime < 1) {
      mWaitTime = 1;
    }
    break;
  case PHASE_BURST:
    if (phaseTime == 0) {
      startNewSoundLimited(0x312, 0.0f);
    } else if (phaseTime <= sCameraShakeDuration) {
      startShake__13CameraManagerFllf(CameraManager::spInstance, 2, 0x2c, 1.0f);
    }
    mWaitTime = 1000.0f * sBurstDuration;
    break;
  case PHASE_START:
    mWaitTime = 1000.0f * sBurstDuration;
    break;
  }
  ObjDossunNormal::update();
}

KartReaction ObjQuicksandDossun::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                             ObjectReaction objectReaction, EGG::Vector3f& push) {
  EGG::Vector3f down = VEC3_fromNeg(RKSystem_ey);
  f32 dot = push.x * down.x + push.y * down.y + push.z * down.z;
  EGG::Vector3f cross = VEC3_fromCross(push, down);
  f32 angle = EGG::Mathf::abs(EGG::Mathf::atan2(EGG::Mathf::sqrt(cross.squaredLength()), dot));
  angle *= 57.295776f;
  bool isBelow = false;
  if (angle < 29.0f && mPhase != PHASE_RISE) {
    isBelow = true;
  }
  if (isBelow) {
    s16 column = MapObjManager::getHitTableColumn(kart);
    kartReaction = (KartReaction)reinterpret_cast<const GeoHitTableView*>(MapObjManager::spInstance->mHitTableKart)
                       ->getReaction(mHitTableId, column);
    startSound(0x245);
  }
  return kartReaction;
}

ObjQuicksand::ObjQuicksand(const System::MapdataGeoObj& gobj) : ObjDrivable(gobj) {
  _ac = 0.05235988f;
  mSize.set(2000.0f, 2000.0f, OUTER_RADIUS);
  sPhase = PHASE_PULL;
  sIsControlled = gobj.getSetting(0) == 1;
  if (!sIsControlled) {
    mDossun = new ObjQuicksandDossun(gobj);
    mDossun->setPositionY(sDossunHeight);
    mDossun->setScale(sDossunScale);
    mDossun->init();
  } else {
    sBurstWaveHeight = gobj.getSetting(1);
    sBurstHalfPeriod = gobj.getSetting(2);
    sFlowSpeed = gobj.getSetting(3);
  }
  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount >= 2) {
    mSmokeEffect = new EGG::Effect("rk_qsandSmkS", 0);
  } else {
    mSmokeEffect = new EGG::Effect("rk_qsandSmk", 0);
  }
}

void ObjQuicksand::onStart() {
  retainObjQuicksandDiagnostics();
  s32 time = 0;
  for (s32 i = 0; i < JOINT_COUNT; i++) {
    char name[10];
    snprintf(name, sizeof(name), "wave%d", i);
    mJointIds[i] = getNode(name).GetID();
    nw4r::g3d::ResNode node = getResMdl().GetResNode(mJointIds[i]);
    const f32& distance = JOINT_DISTANCE * i;
    f32 height = 0.99f * calcHeight(distance, time);
    EGG::Vector3f translate(0.0f, height, 0.0f);
    setTranslate(node, translate);
  }
  if (mDossun) {
    mDossun->onStart();
  }
  f32 rate = -sAnmRate;
  mModel->getAnmDirector()->getActive(ANM_TYPE_TEX_SRT)->setUpdateRate(rate);

  EGG::Vector3f pos = mPosition;
  while (true) {
    pos.y = -100.0f;
    Field::ColInfo colInfo;
    f32 radius = 100.0f;
    if (Field::CourseModel::spInstance->checkSphereFull(Vec3_add(pos, EGG::Vector3f(0.0f, radius, 0.0f)), VEC_INFINITY,
                                                        KCL_TYPE_FLOOR, &colInfo, lbl_1_rodata_16FAC, radius, 0)) {
      pos += colInfo.tangentOff;
      mGroundHeight = pos.y;
      break;
    } else {
      radius = 100.0f;
    }
  }
  linkSound(getId() * 10);
}

void ObjQuicksand::update() {
  f32 time = getRaceTime();
  for (s32 i = 0; i < JOINT_COUNT; i++) {
    nw4r::g3d::ResNode node = getResMdl().GetResNode(mJointIds[i]);
    const f32& distance = JOINT_DISTANCE * i;
    f32 height = 0.99f * calcHeight(distance, time);
    EGG::Vector3f translate(0.0f, height, 0.0f);
    setTranslate(node, translate);
  }

  switch (calcPhase(time)) {
  case PHASE_BURST: {
    f32 rate = sAnmRate;
    f32 phaseTime = calcPhaseTime(time);
    if (sBurstDuration - 60 < phaseTime) {
      rate = rate * (sBurstDuration - phaseTime) / 60.0f;
    }
    mModel->getAnmDirector()->getActive(ANM_TYPE_TEX_SRT)->setUpdateRate(rate);
    mSmokeEffect->fade();
    holdSoundLimited(0x311, 0.0f);
    break;
  }
  case PHASE_START: {
    f32 rate = -sAnmRate;
    f32 phaseTime = calcPhaseTime(time);
    if (phaseTime < 240.0f) {
      rate = rate * phaseTime / 240.0f;
    }
    mModel->getAnmDirector()->getActive(ANM_TYPE_TEX_SRT)->setUpdateRate(rate);
    EGG::Vector3f pos = mPosition;
    pos.y = mGroundHeight;
    mSmokeEffect->create();
    mSmokeEffect->setPos(pos);
    mSmokeEffect->calc();
    holdSoundLimited(0x310, 0.0f);
    break;
  }
  case PHASE_PULL: {
    f32 rate = -sAnmRate;
    mModel->getAnmDirector()->getActive(ANM_TYPE_TEX_SRT)->setUpdateRate(rate);
    mSmokeEffect->create();
    EGG::Vector3f pos = mPosition;
    pos.y = mGroundHeight;
    mSmokeEffect->setPos(pos);
    mSmokeEffect->calc();
    holdSoundLimited(0x310, 0.0f);
    break;
  }
  }
}

f32 ObjQuicksand::calcHeight(f32 distance, s32 time) {
  f32 waveHeight = calcWaveHeight(time);
  f32 waveCount = sWaveCount;
  f32 phase = 6.2831855f - 3.1415927f * (2.0f * distance) / mSize.z;
  return phase * waveHeight * sinRad(phase * waveCount + 3.1415927f * time / sBurstHalfPeriod) - sDepth * phase;
}

static inline f64 getFadeAngle() { return sFadeAngle = clamp(sFadeAngle, 0.0f, 180.0f); }

// The waves grow and shrink at both ends of the burst
f32 ObjQuicksand::calcWaveHeight(s32 time) {
  s32 phase = calcPhase(time);
  s32 phaseTime = calcPhaseTime(time);
  f32 height = 0.0f;
  const f32& angle = getFadeAngle();
  f32 growDuration = 180.0f - angle;
  f32 shrinkDuration = 20.0f * angle;
  if (phase == PHASE_BURST) {
    if (phaseTime < growDuration) {
      height = sBurstWaveHeight * sinDeg(growDuration * phaseTime / growDuration);
    } else if (phaseTime < sBurstDuration - shrinkDuration) {
      height = sBurstWaveHeight * sinDeg(angle);
    } else {
      height = sBurstWaveHeight * sinDeg(angle * (sBurstDuration - phaseTime) / shrinkDuration);
    }
  }
  return height;
}

__declspec(noinline) bool ObjQuicksand::calcCollision(const EGG::Vector3f& pos, f32 radius, s32 time, EGG::Vector3f& offset,
                                             EGG::Vector3f& normal, f32& dist) {
  f32 distance = horizontalLength(pos);
  f32 depth = radius - (pos.y - calcHeight(distance, time));
  if (depth > 0.0f) {
    // The slope at this place is calculated, but the sand always reports the same one
    f32 waveCount = sWaveCount;
    f32 waveHeight = calcWaveHeight(time);
    f32 phase = 3.1415927f * (2.0f * pos.z) / mSize.z;
    f32 sine = sinRad(phase * waveCount + 3.1415927f * time / sBurstHalfPeriod);
    f32 cosine = cosRad(phase * waveCount + 3.1415927f * time / sBurstHalfPeriod);
    f32 steepness = waveHeight * (waveCount * phase);
    f32 slope = steepness * cosine + waveHeight * sine;
    normal.set(0.0f, 1.0f, slope);
    normal.normalise2();
    normal.set(0.0f, 1.0f, 0.0f);
    offset = Vec3_scale(normal, depth);
    dist = depth;
    return true;
  }
  return false;
}

__declspec(noinline) bool ObjQuicksand::calcCollisionAbove(const EGG::Vector3f& pos, f32 radius, s32 time, EGG::Vector3f& offset,
                                             EGG::Vector3f& normal, f32& dist) {
  f32 distance = horizontalLength(pos);
  f32 depth = pos.y - calcHeight(distance, time) - radius;
  if (depth > 0.0f) {
    // The slope at this place is calculated, but the sand always reports the same one
    f32 waveCount = sWaveCount;
    f32 waveHeight = calcWaveHeight(time);
    f32 phase = 3.1415927f * (2.0f * pos.z) / mSize.z;
    f32 sine = sinRad(phase * waveCount + 3.1415927f * time / sBurstHalfPeriod);
    f32 cosine = cosRad(phase * waveCount + 3.1415927f * time / sBurstHalfPeriod);
    f32 steepness = waveHeight * (waveCount * phase);
    f32 slope = steepness * cosine + waveHeight * sine;
    normal.set(0.0f, 1.0f, slope);
    normal.normalise2();
    normal.set(0.0f, 1.0f, 0.0f);
    offset = Vec3_scale(normal, -depth);
    dist = depth;
    return true;
  }
  return false;
}

__declspec(noinline) EGG::Vector3f ObjQuicksand::calcFlow(s32 time, const EGG::Vector3f& pos) {
  f32 distance = horizontalLength(pos);
  EGG::Vector3f flow = lbl_802A4100;
  s32 phase = calcPhase(time);
  s32 frames = calcPhaseTime(time);
  f32 speed = -1.0f;
  f32 phaseTime = frames;
  f32 acceleration = -10.0f / sPullDuration;
  switch (phase) {
  case PHASE_START:
    speed = clamp(acceleration * phaseTime, -1.0f, 0.0f);
    break;
  case PHASE_PULL:
    speed = -1.0f;
    break;
  case PHASE_BURST:
    speed = 10.0f + acceleration * phaseTime;
    break;
  }
  flow = pos;
  // The compiler would drop the copy of the height otherwise. The original has both writes
  volatile f32& height = flow.y;
  height = 0.0f;
  flow.normalise2();
  if (phase == PHASE_BURST && phaseTime < 10.0f) {
    flow.x = 0.0f;
    flow.y = sCenterPush;
    flow.z = 0.0f;
  }
  distance = clamp(distance, INNER_RADIUS, OUTER_RADIUS);
  flow = Vec3_div(Vec3_scale(Vec3_scale(Vec3_scale(flow, speed), sFlowSpeed), 2000.0f), distance);
  return flow;
}

void ObjQuicksand::calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const EGG::Vector3f& otherPos) {
  colInfo->distance = otherPos;
  colInfo->flags |= Field::DrivableColInfo::FLAG_CARRY_AND_TURN;
}

void ObjQuicksand::updateOtherEntityPosWithRot(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos,
                                               EGG::Vector3f& otherDir) {
  EGG::Vector3f distance = colInfo->distance;
  s32 time = getRaceTime();
  f32 length = horizontalLength(distance);
  if (length < 0.6f * sCenterRadius) {
    colInfo->flags |= 2;
  } else if (OUTER_RADIUS < length) {
    colInfo->flags |= 4;
  }
  EGG::Vector3f flow = calcFlow(time, distance);
  otherPos.x = distance.x + flow.x;
  otherPos.y = toWorldHeight(calcHeight(length, time), mPosition.y);
  otherPos.z = distance.z + flow.z;
  colInfo->distance = otherPos;
  otherDir = RKSystem_ey;
}

template <class Info>
bool ObjQuicksand::checkFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                        u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  f32 distance = horizontalLength(relPos);
  if (distance > OUTER_RADIUS) {
    return false;
  }
  s32 surface;
  s32 time = System::RaceManager::spInstance->timer - start;
  s32 phase = calcPhase(time);
  Field::DrivableColInfo* drivableColInfo = colInfo ? getDrivableColInfo(colInfo) : nullptr;
  if (typeMask & (KCL_TYPE_FLOOR | KCL_TYPE_BIT(COL_TYPE_FALL_BOUNDARY))) {
    surface = INNER_RADIUS < distance ? COL_TYPE_SLIPPERY_ROAD : COL_TYPE_WEAK_OFF_ROAD;
    // Only one drivable object at a time can carry a kart
    if (drivableColInfo && (drivableColInfo->isDrivable(this) || drivableColInfo->hasDrivable())) {
      return false;
    }
    EGG::Vector3f offset;
    EGG::Vector3f normal;
    f32 dist;
    clear(&offset);
    clear(&normal);
    dist = 0.0f;
    if (calcCollision(relPos, radius, time, offset, normal, dist)) {
      EGG::Mathf::sqrt(offset.squaredLength());
      if (colInfo) {
        if (drivableColInfo) {
          drivableColInfo->set(this, dist);
        }
        updateInfo(colInfo, dist, offset, normal, surface);
        updateMovement(colInfo, dist, calcFlow(time, pos));
      }
      if (typeMaskOut) {
        if (distance < 0.4f * sCenterRadius && phase != PHASE_BURST && time != 0) {
          Field::pushCollisionEntry(dist, typeMaskOut, KCL_TYPE_BIT(COL_TYPE_FALL_BOUNDARY), COL_TYPE_FALL_BOUNDARY);
          Field::setCurrentColVariant(typeMaskOut, 6);
        } else {
          Field::pushCollisionEntry(dist, typeMaskOut, KCL_TYPE_BIT(surface), surface);
          Field::setCurrentColTrickable(typeMaskOut, phase == PHASE_BURST);
        }
      }
      return true;
    }
    if (sIsSticky && time != 0 &&
        typeMask & (KCL_TYPE_BIT(COL_TYPE_ROAD) | KCL_TYPE_BIT(COL_TYPE_SLIPPERY_ROAD) | KCL_TYPE_BIT(COL_TYPE_OFF_ROAD) |
                    KCL_TYPE_BIT(COL_TYPE_HEAVY_OFF_ROAD)) &&
        colInfo && calcCollisionAbove(relPos, radius, time, offset, normal, dist)) {
      offset *= sStickiness;
      updateInfo(colInfo, dist, offset, normal, surface);
      EGG::Vector3f flow = pos;
      flow.y = 0.0f;
      flow.normalise2();
      distance = clamp(distance, INNER_RADIUS, OUTER_RADIUS);
      flow = Vec3_div(Vec3_scale(Vec3_scale(flow, sFlowSpeed), 2000.0f), distance);
      updateMovement(colInfo, dist, flow);
      return true;
    }
  }
  return false;
}

template <class Info>
bool ObjQuicksand::checkFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                        u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  f32 distance = horizontalLength(relPos);
  if (distance > OUTER_RADIUS) {
    return false;
  }
  s32 surface;
  s32 time = System::RaceManager::spInstance->timer - start;
  s32 phase = calcPhase(time);
  Field::DrivableColInfo* drivableColInfo = colInfo ? getDrivableColInfo(colInfo) : nullptr;
  if (typeMask & (KCL_TYPE_FLOOR | KCL_TYPE_BIT(COL_TYPE_FALL_BOUNDARY))) {
    surface = INNER_RADIUS < distance ? COL_TYPE_SLIPPERY_ROAD : COL_TYPE_WEAK_OFF_ROAD;
    // Only one drivable object at a time can carry a kart
    if (drivableColInfo && (drivableColInfo->isDrivable(this) || drivableColInfo->hasDrivable())) {
      return false;
    }
    EGG::Vector3f offset;
    EGG::Vector3f normal;
    f32 dist;
    clear(&offset);
    clear(&normal);
    dist = 0.0f;
    if (calcCollision(relPos, radius, time, offset, normal, dist)) {
      EGG::Mathf::sqrt(offset.squaredLength());
      if (colInfo) {
        if (drivableColInfo) {
          drivableColInfo->set(this, dist);
        }
        updateInfo(colInfo, dist, offset, normal, surface);
        updateMovement(colInfo, dist, calcFlow(time, pos));
      }
      if (typeMaskOut) {
        if (distance < 0.4f * sCenterRadius && phase != PHASE_BURST && time != 0) {
          *typeMaskOut |= KCL_TYPE_BIT(COL_TYPE_FALL_BOUNDARY);
        } else {
          *typeMaskOut |= KCL_TYPE_BIT(surface);
        }
      }
      return true;
    }
    if (sIsSticky && time != 0 &&
        typeMask & (KCL_TYPE_BIT(COL_TYPE_ROAD) | KCL_TYPE_BIT(COL_TYPE_SLIPPERY_ROAD) | KCL_TYPE_BIT(COL_TYPE_OFF_ROAD) |
                    KCL_TYPE_BIT(COL_TYPE_HEAVY_OFF_ROAD)) &&
        colInfo && calcCollisionAbove(relPos, radius, time, offset, normal, dist)) {
      offset *= sStickiness;
      updateInfo(colInfo, dist, offset, normal, surface);
      EGG::Vector3f flow = pos;
      flow.y = 0.0f;
      flow.normalise2();
      distance = clamp(distance, INNER_RADIUS, OUTER_RADIUS);
      flow = Vec3_div(Vec3_scale(Vec3_scale(flow, sFlowSpeed), 2000.0f), distance);
      updateMovement(colInfo, dist, flow);
      return true;
    }
  }
  return false;
}

template <class Info>
bool ObjQuicksand::checkPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                        u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  f32 distance = horizontalLength(relPos);
  if (distance > OUTER_RADIUS) {
    return false;
  }
  s32 surface;
  s32 time = System::RaceManager::spInstance->timer - start;
  s32 phase = calcPhase(time);
  Field::DrivableColInfo* drivableColInfo = colInfo ? getDrivableColInfo(colInfo) : nullptr;
  if (typeMask & (KCL_TYPE_FLOOR | KCL_TYPE_BIT(COL_TYPE_FALL_BOUNDARY))) {
    surface = INNER_RADIUS < distance ? COL_TYPE_SLIPPERY_ROAD : COL_TYPE_WEAK_OFF_ROAD;
    // Only one drivable object at a time can carry a kart
    if (drivableColInfo && (drivableColInfo->isDrivable(this) || drivableColInfo->hasDrivable())) {
      return false;
    }
    EGG::Vector3f offset;
    EGG::Vector3f normal;
    f32 dist;
    clear(&offset);
    clear(&normal);
    dist = 0.0f;
    if (calcCollision(relPos, radius, time, offset, normal, dist)) {
      EGG::Mathf::sqrt(offset.squaredLength());
      if (colInfo) {
        if (drivableColInfo) {
          drivableColInfo->set(this, dist);
        }
        updateInfo(colInfo, dist, offset, normal, surface);
        updateMovement(colInfo, dist, calcFlow(time, pos));
      }
      if (typeMaskOut) {
        if (distance < 0.4f * sCenterRadius && phase != PHASE_BURST && time != 0) {
          Field::pushCollisionEntry(dist, typeMaskOut, KCL_TYPE_BIT(COL_TYPE_FALL_BOUNDARY), COL_TYPE_FALL_BOUNDARY);
          Field::setCurrentColVariant(typeMaskOut, 6);
        } else {
          Field::pushCollisionEntry(dist, typeMaskOut, KCL_TYPE_BIT(surface), surface);
          Field::setCurrentColTrickable(typeMaskOut, phase == PHASE_BURST);
        }
      }
      return true;
    }
    if (sIsSticky && time != 0 &&
        typeMask & (KCL_TYPE_BIT(COL_TYPE_ROAD) | KCL_TYPE_BIT(COL_TYPE_SLIPPERY_ROAD) | KCL_TYPE_BIT(COL_TYPE_OFF_ROAD) |
                    KCL_TYPE_BIT(COL_TYPE_HEAVY_OFF_ROAD)) &&
        colInfo && calcCollisionAbove(relPos, radius, time, offset, normal, dist)) {
      offset *= sStickiness;
      updateInfo(colInfo, dist, offset, normal, surface);
      EGG::Vector3f flow = pos;
      flow.y = 0.0f;
      flow.normalise2();
      distance = clamp(distance, INNER_RADIUS, OUTER_RADIUS);
      flow = Vec3_div(Vec3_scale(Vec3_scale(flow, sFlowSpeed), 2000.0f), distance);
      updateMovement(colInfo, dist, flow);
      return true;
    }
  }
  return false;
}

template <class Info>
bool ObjQuicksand::checkPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Info* colInfo,
                        u32* typeMaskOut, u32 start) {
  EGG::Vector3f relPos = VEC3_sub(pos, mPosition);
  f32 distance = horizontalLength(relPos);
  if (distance > OUTER_RADIUS) {
    return false;
  }
  s32 surface;
  s32 time = System::RaceManager::spInstance->timer - start;
  s32 phase = calcPhase(time);
  Field::DrivableColInfo* drivableColInfo = colInfo ? getDrivableColInfo(colInfo) : nullptr;
  if (typeMask & (KCL_TYPE_FLOOR | KCL_TYPE_BIT(COL_TYPE_FALL_BOUNDARY))) {
    surface = INNER_RADIUS < distance ? COL_TYPE_SLIPPERY_ROAD : COL_TYPE_WEAK_OFF_ROAD;
    // Only one drivable object at a time can carry a kart
    if (drivableColInfo && (drivableColInfo->isDrivable(this) || drivableColInfo->hasDrivable())) {
      return false;
    }
    EGG::Vector3f offset;
    EGG::Vector3f normal;
    f32 dist;
    clear(&offset);
    clear(&normal);
    dist = 0.0f;
    if (calcCollision(relPos, radius, time, offset, normal, dist)) {
      EGG::Mathf::sqrt(offset.squaredLength());
      if (colInfo) {
        if (drivableColInfo) {
          drivableColInfo->set(this, dist);
        }
        updateInfo(colInfo, dist, offset, normal, surface);
        updateMovement(colInfo, dist, calcFlow(time, pos));
      }
      if (typeMaskOut) {
        if (distance < 0.4f * sCenterRadius && phase != PHASE_BURST && time != 0) {
          *typeMaskOut |= KCL_TYPE_BIT(COL_TYPE_FALL_BOUNDARY);
        } else {
          *typeMaskOut |= KCL_TYPE_BIT(surface);
        }
      }
      return true;
    }
    if (sIsSticky && time != 0 &&
        typeMask & (KCL_TYPE_BIT(COL_TYPE_ROAD) | KCL_TYPE_BIT(COL_TYPE_SLIPPERY_ROAD) | KCL_TYPE_BIT(COL_TYPE_OFF_ROAD) |
                    KCL_TYPE_BIT(COL_TYPE_HEAVY_OFF_ROAD)) &&
        colInfo && calcCollisionAbove(relPos, radius, time, offset, normal, dist)) {
      offset *= sStickiness;
      updateInfo(colInfo, dist, offset, normal, surface);
      EGG::Vector3f flow = pos;
      flow.y = 0.0f;
      flow.normalise2();
      distance = clamp(distance, INNER_RADIUS, OUTER_RADIUS);
      flow = Vec3_div(Vec3_scale(Vec3_scale(flow, sFlowSpeed), 2000.0f), distance);
      updateMovement(colInfo, dist, flow);
      return true;
    }
  }
  return false;
}
