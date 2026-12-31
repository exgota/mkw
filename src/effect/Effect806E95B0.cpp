// Unified HwanwanBall TU (merged Effect806E95B0, Effect806E9724, Effect806EA784,
// Effect806EB86C, and HwanwanBall part of EffectsMenus).
#define VEC3_DTOR_INLINE
#include <rk_types.h>

#include "geo/obj/SphereTest.hpp"
#include "geo/obj/ObjHwanwan.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/ObjectMath.hpp"
#include "field/CollisionEntries.hpp"
#include "field/CourseModel.hpp"
#include "item/ItemObj.hpp"
#include "system/RaceConfig.hpp"

namespace Field {
EGG::Vector3f getColumn(const EGG::Matrix34f& mtx, int column);
}

extern "C" {
extern EGG::Vector3f lbl_802A4148;
extern EGG::Vector3f VEC_INFINITY;
f32 lbl_80085070(f32 v0, f32 slope0, f32 v1, f32 slope1, f32 t);
void Effect_setColor(EGG::Effect* effect, u8 r, u8 g, u8 b, u8 a);
bool checkSphereFullPush__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlfUl(
    f32 radius, Field::CourseModel* model, const EGG::Vector3f& position, const EGG::Vector3f& lastPosition,
    u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);

void fn_1_1DA310(HwanwanBall* self);
void fn_1_1DA3D0(HwanwanBall* self) NEVER_INLINE;
void fn_1_1DA734(HwanwanBall* self) NEVER_INLINE;
void fn_1_1DA898(EGG::Vector3f* out, const EGG::Vector3f* a, const EGG::Vector3f* b, f32 t) NEVER_INLINE;
void fn_1_1DA920(HwanwanBall* self) NEVER_INLINE;
void fn_1_1DACF4(HwanwanBall* self);
void fn_1_1DADD0(HwanwanBall* self) NEVER_INLINE;
void fn_1_1DB0AC(HwanwanBall* self);
void fn_1_1DB29C(HwanwanBall* self);
void fn_1_1DB4B8(HwanwanBall* self) NEVER_INLINE;
void fn_1_1DB9A4(HwanwanBall* self, f32* values, s32 start, s32 end, f32 a, f32 b, f32 slopeA, f32 slopeB);
void fn_1_1DBBD8(HwanwanBall* self);
void fn_1_1DBC7C(HwanwanBall* self);
void fn_1_1DBD3C(HwanwanBall* self);
void fn_1_1DBECC(HwanwanBall* self);
void fn_1_1DBF48(HwanwanBall* self);
void fn_1_1DC098(HwanwanBall* self);
void fn_1_1DC16C(HwanwanBall* self);
void fn_1_1DC234(HwanwanBall* self);
}

// Inline virtual definitions parsed before onStart() so loadAnimations()'s rodata lands at +0x04
// and weak virtuals emit at the end of the TU in exact target order.
inline u32 HwanwanBall::getPropertiesBitfield() { return PROPERTY_UPDATE; }
inline const char* HwanwanBall::getSubFileName() const { return "wanwan"; }
inline void HwanwanBall::loadRoute() {}
inline u32 HwanwanBall::getAnimationCount() { return 1; }
inline void HwanwanBall::loadAnimations() {
  const char* names[1] = {"wanwan"};
  AnmType types[1] = {ANM_TYPE_SHP};
  u8 loops[1] = {true};
  linkAnimations(names, types, 1, loops);
}
inline void HwanwanBall::updateModelMatrix() {}
inline HwanwanBall::~HwanwanBall() {}

// .data (0x808C7528..0x808C7554)
static f32 sGravity = 2.5f;
static f32 sFloorForce = 12.0f;
static f32 sDropOffset = -400.0f;
static f32 sColRadius = 200.0f;
static f32 sRollStep = 6.0f;
static f32 sBreakFreeY = 150.0f;
static f32 sBreakFreeYAlt = 50.0f;
static f32 sBreakFreePitch = 30.0f;
static f32 sBreakFreePitchDecel = 0.4f;
static f32 sBreakFreeYaw = 1.0f;
static f32 sChainOffsetZ = 140.0f;

static inline f32 multiply(f32 a, f32 b) { return a * b; }
static inline f32 radians(f32 x) { return multiply(x, 0.017453292f); }
static inline bool isAlmostZero(const EGG::Vector3f& v) { return v.z * v.z + (v.x * v.x + v.y * v.y) <= FLT_EPSILON; }
static inline void addTo(EGG::Vector3f& v, const EGG::Vector3f& w) {
  v.x += w.x;
  v.y += w.y;
  v.z += w.z;
}
static inline void copyMatrix(EGG::Matrix34f& to, const EGG::Matrix34f& from) {
  for (int i = 0; i < 12; i++) {
    f32 element = from.mtx[0][i];
    to.mtx[0][i] = element;
  }
}

static inline void setModelMtx(ModelDirector* model, const EGG::Matrix34f& mtx) {
  for (s32 i = 0; i < 2; i++) {
    nw4r::g3d::ScnObj* scn = model->getScnObj(i);
    if (scn != nullptr) {
      scn->SetMtx(nw4r::g3d::ScnObj::MTX_LOCAL, (const nw4r::math::MTX34*)&mtx);
    }
  }
}

static inline void setAnmFrame(HwanwanBall* self, f32 frame) {
  self->mModel->getAnmDirector()->getActive(ANM_TYPE_SHP)->setFrameAndUpdateRate(frame);
}

static inline void updatePoseImpl(HwanwanBall* self) {
  self->updateMatrix();
  EGG::Matrix34f_aligned8 mtx;
  *(EGG::Matrix34f*)&mtx = self->mTransform;
  setColumn(mtx, 3, lbl_802A4100);
  EGG::Matrix34f_aligned8 rotX;
  rotX.makeRT(EGG::Vector3f(radians(self->mPitch), 0.0f, 0.0f), lbl_802A4100);
  EGG::Matrix34f_aligned8 rotY;
  rotY.makeRT(EGG::Vector3f(0.0f, radians(self->mYaw), 0.0f), lbl_802A4100);
  rotX.multiplyTo(rotY, rotX);
  mtx.multiplyTo(rotX, mtx);
  setColumn(mtx, 3, self->mPathPosition);
  setModelMtx(self->mModel, mtx);
}

static inline void updatePoseDirect(HwanwanBall* self) {
  updatePoseImpl(self);
}

static inline void updatePitchImpl(HwanwanBall* self) {
  if (__fabsf(self->mPitch) > 360.0f) {
    self->mPitch -= (f32)(((s32)self->mPitch / 360) * 360);
  }
  f32 absPitch = __fabsf(self->mPitch);
  if (absPitch < 10.0f) {
    self->mPitch = 0.0f;
  } else {
    self->mPitch += 3.0f;
  }
}

static inline void updateYawImpl(HwanwanBall* self) {
  f32 yaw = self->mYaw;
  f32 absYaw = __fabsf(yaw);
  if (absYaw > 360.0f) {
    self->mYaw = yaw - (f32)(((s32)yaw / 360) * 360);
  }
  if (__fabsf(self->mYaw) < 2.0f) {
    self->mYaw = 0.0f;
  }
  if (self->mYaw > 0.0f) {
    self->mYaw -= 0.5f;
  } else {
    self->mYaw += 0.5f;
  }
}

// 0x806E95B0
HwanwanBall::HwanwanBall(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x83\x8f\x83\x93\x83\x8f\x83\x93\x96\x7b\x91\xcc") {
  initStates(this, sStates);
  mStart = mPosition;
  fn_1_1DB4B8(this);
}

// 0x806E9724
void HwanwanBall::onStart() {
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  mPathPosition = Vec3_add(mStart, Vec3_scale(RKSystem_ey, __fabsf(sDropOffset)));
  f32 scaleY = mScale.y;
  f32 scale = scaleY;
  mSpeed.setZero();
  mBounceSpeed.setZero();
  mPitch = 0.0f;
  mForward = lbl_802A4148;
  mUp = RKSystem_ey;
  mTargetUp = RKSystem_ey;
  mPoseFrame = 0;
  mHasGroundHit = false;
  mGroundY = mStart.y;
  mBreakFreeY = 0.0f;
  mPathY = mPathPosition.y;
  mLight = 0;
  updateMatrix();
  copyMatrix(mChainMatrix, mTransform);
  setColumn(mChainMatrix, 3,
            VEC3_sub(Field::getColumn(mChainMatrix, 3),
                     Vec3_scale(Vec3_scale(Field::getColumn(mChainMatrix, 2), 250.0f), scale)));
  copyMatrix(mPrevChainMtx, mChainMatrix);
  EGG::Vector3f unused = Field::getColumn(mChainMatrix, 3);
  mFreeChainStart = Vec3_add(
      VEC3_sub(Field::getColumn(mChainMatrix, 3),
               Vec3_scale(Vec3_scale(Field::getColumn(mChainMatrix, 2), sChainOffsetZ), scale)),
      Vec3_scale(Vec3_scale(Field::getColumn(mChainMatrix, 1), 20.0f), scale));
  mChainStart = mFreeChainStart;
  mNextState = STATE_WALK;
  linkSound(0);
}

// 0x806E9A78
void HwanwanBall::update() {
  mIsOnGround = false;
  calcState();
  fn_1_1DA310(this);
  fn_1_1DA3D0(this);
  fn_1_1DA734(this);
  fn_1_1DA920(this);
  fn_1_1DACF4(this);
}

// 0x806E9CAC
KartReaction HwanwanBall::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                      ObjectReaction objectReaction, EGG::Vector3f& push) {
  switch (objectReaction) {
  case 0:
    if (kart->getSpeedRatioCapped() < 0.5f) {
      kartReaction = KART_REACTION_WALL_ALL_SPEED;
    }
    break;
  case 3:
    if (getState() != STATE_BREAK_FREE) {
      fn_1_800C4(kart, true);
      mNextState = STATE_BREAK_FREE;
    }
    break;
  case 5:
    if (getState() != STATE_BREAK_FREE) {
      fn_1_800C4(kart, true);
      mNextState = STATE_BREAK_FREE;
    }
    break;
  }
  return kartReaction;
}

// 0x806E9D6C
ItemReaction HwanwanBall::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                          ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) {
  switch (objectReaction) {
  case 3:
    if (getState() != STATE_BREAK_FREE) {
      mNextState = STATE_BREAK_FREE;
    }
    break;
  case 4:
    if (getState() != STATE_BREAK_FREE) {
      mNextState = STATE_BREAK_FREE;
    }
    break;
  case 5:
    if (getState() != STATE_BREAK_FREE) {
      mNextState = STATE_BREAK_FREE;
    }
    break;
  case 6:
    if (getState() != STATE_BREAK_FREE) {
      mNextState = STATE_BREAK_FREE;
    }
    break;
  }
  return itemReaction;
}

// 0x806E9E04
void HwanwanBall::enterWalk() {
  mPoseFrame = 10;
}

// 0x806E9E10
void HwanwanBall::calcWalk() {
  if (mHasGroundHit) {
    addTo(mBounceSpeed, Vec3_scale(RKSystem_ey, sFloorForce));
  }
  updatePitchImpl(this);
  updateYawImpl(this);
  fn_1_1DADD0(this);
}

// 0x806E9FE0
void HwanwanBall::enterRoll() {}

static inline void rollUpdate(HwanwanBall* self) {
  self->mPitch += sRollStep;
  updateYawImpl(self);
}

// 0x806E9FE4
void HwanwanBall::calcRoll() {
  rollUpdate(this);
  mPoseFrame = 9;
  setAnmFrame(this, mPoseFrame);
  updatePoseDirect(this);
}

// 0x806EA288
void HwanwanBall::enterBreakFree() {
  mLandTime = -1;
  mYaw = 0.0f;
  mBreakFreeY = sBreakFreeY;
  mBreakFreePitch = sBreakFreePitch;
  mBreakFreePitchDecel = sBreakFreePitchDecel;
  mBreakFreeYaw = sBreakFreeYaw;
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0 && mLight == 1) {
    mBreakFreeY = sBreakFreeYAlt;
    mBreakFreePitch = 0.0f;
    mBreakFreePitchDecel = 0.0f;
    mBreakFreeYaw = 0.0f;
  }
}

// 0x806EA2FC
void HwanwanBall::calcBreakFree() {
  if (mLandTime != -1 && mStateFrames > (u32)(mLandTime + 10) && mHasGroundHit) {
    mNextState = STATE_WALK;
    mIsOnGround = true;
    fn_1_1DADD0(this);
    return;
  }
  if (mStateFrames >= 10 && mHasGroundHit) {
    mLandTime = mStateFrames;
  }
  if (mLandTime == -1) {
    mPathPosition.y += mBreakFreeY - sGravity * (f32)mStateFrames;
  } else {
    mPathPosition.y += 0.6f * mBreakFreeY - sGravity * (f32)(mStateFrames - mLandTime);
  }
  if (mLandTime == -1) {
    mPitch -= mBreakFreePitch - mBreakFreePitchDecel * (f32)mStateFrames;
    mYaw += mBreakFreeYaw;
  } else {
    if (__fabsf(mPitch) > 360.0f) {
      mPitch -= (f32)(((s32)mPitch / 360) * 360);
    }
    mPitch -= 1.5f;
    mYaw -= 2.5f * mBreakFreeYaw;
  }
  if (mLandTime == -1) {
    mPoseFrame = 7;
  } else if (mStateFrames <= (u32)(mLandTime + 16)) {
    mPoseFrame = 9;
  }
  setAnmFrame(this, mPoseFrame);
  updatePoseDirect(this);
}

// 0x806EA6C4
extern "C" void fn_1_1DA310(HwanwanBall* self) {
  addTo(self->mSpeed, VEC3_sub(self->mBounceSpeed, EGG::Vector3f(0.0f, sGravity, 0.0f)));
  addTo(self->mPathPosition, self->mSpeed);
  self->mBounceSpeed.setZero();
}

struct Vec3Words {
  u32 w[3];
};

static inline bool hasCol(u32 mask, u32 type) { return (mask & type) != 0; }

enum GroundHit {
  GROUND_NONE = 0,
  GROUND_HIT = 1,
};

struct KclMask {
  u32 value;
  bool has(u32 bits) const { return (value & bits) != 0; }
};

static inline GroundHit checkGround(f32 radius, const EGG::Vector3f& pos, Field::ColInfo* colInfo, u32* typeMask,
                                    bool nearGround) {
  GroundHit hit = GROUND_NONE;
  if (checkSphereFullPush__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlfUl(
          radius, Field::CourseModel::spInstance, pos, VEC_INFINITY, 0x20E80FFF, colInfo, typeMask, 0)) {
    if (nearGround) {
      hit = GROUND_HIT;
    }
  }
  return hit;
}

// 0x806EA784
extern "C" void fn_1_1DA3D0(HwanwanBall* self) {
  self->mHasGroundHit = false;
  bool nearGround = self->mPathPosition.y + sDropOffset - self->mPathY < 300.0f;
  Field::ColInfo colInfo;
  KclMask typeMask;
  typeMask.value = 0;
  GroundHit hit = checkGround(sColRadius, Vec3_add(self->mPathPosition, EGG::Vector3f(0.0f, sDropOffset, 0.0f)),
                              &colInfo, &typeMask.value, nearGround);
  if (hit) {
    self->mHasGroundHit = true;
    Vec3Words offw = *(Vec3Words*)&colInfo.tangentOff;
    EGG::Vector3f& off = *(EGG::Vector3f*)&offw;
    addTo(self->mPathPosition, Vec3_scale(RKSystem_ey, EGG::Math<f32>::sqrt(off.squaredLength())));
    if (isNonNegative(colInfo.floorDist)) {
      self->mTargetUp = colInfo.floorNrm;
    }
    self->mSpeed.y = 0.0f;
    self->mGroundY = self->mPathPosition.y;
    u32 maskVal = typeMask.value;
    if (typeMask.has(0x20E80FFF)) {
      if (maskVal != 0) {
        Field::findClosestCollisionEntry(&typeMask.value, 0xFFFFFFFF);
      }
      self->mLight = (Field::closestCollisionEntry->attribute >> 8) & 7;
    }
    if (Field::lookupCollisionEntry(&typeMask.value, 2)) {
      if (((Field::closestCollisionEntry->attribute >> 5) & 7) == 1) {
        bool blocked = isHiddenOnAllScreens(self);
        bool isRoll = self->getState() == HwanwanBall::STATE_ROLL;
        if (blocked || isRoll) {
          return;
        }
        EGG::Effect smoke("rk_wanSmk", 0);
        smoke.create();
        smoke.setPos(VEC3_sub(Vec3_add(self->mPathPosition, EGG::Vector3f(0.0f, sDropOffset, 0.0f)),
                              EGG::Vector3f(0.0f, sColRadius, 0.0f)));
        Effect_setColor(&smoke, 0xFF, 0xFF, 0xD0, 0xFF);
        smoke.calc();
      }
    }
  }
}

// 0x806EAAE8
extern "C" void fn_1_1DA734(HwanwanBall* self) {
  EGG::Matrix34f_aligned8 mtx;
  nw4r::g3d::ScnObj* scn = self->mModel->mCurScnMdl->mScnObj;
  if (scn != nullptr) {
    PSMTXCopy(scn->mMtxArray[nw4r::g3d::ScnObj::MTX_LOCAL].mtx, mtx.mtx);
  } else {
    PSMTXIdentity(mtx.mtx);
  }
  EGG::Vector3f axis = Field::getColumn(mtx, 2);
  EGG::Vector3f tmp1;
  fn_1_1DA898(&tmp1, &self->mForward, &axis, 0.1f);
  self->mForward = tmp1;
  if (isAlmostZero(self->mForward)) {
    self->mForward.set(0.0f, 0.0f, 1.0f);
  } else {
    self->mForward.normalise2();
  }
  EGG::Vector3f tmp2;
  fn_1_1DA898(&tmp2, &self->mUp, &self->mTargetUp, 0.1f);
  self->mUp = tmp2;
  if (isAlmostZero(self->mUp)) {
    self->mUp.set(0.0f, 1.0f, 0.0f);
  } else {
    self->mUp.normalise2();
  }
}

// 0x806EAC4C
extern "C" void fn_1_1DA898(EGG::Vector3f* out, const EGG::Vector3f* a, const EGG::Vector3f* b, f32 t) {
  EGG::Vector3f delta = VEC3_sub(*b, *a);
  EGG::Vector3f scaled = Vec3_scale(delta, t);
  EGG::Vector3f result = Vec3_add(*a, scaled);
  *(Vec3Words*)out = *(Vec3Words*)&result;
}

// 0x806EACD4
extern "C" void fn_1_1DA920(HwanwanBall* self) {
  EGG::Matrix34f_aligned8 mtx;
  nw4r::g3d::ScnObj* scn = self->mModel->mCurScnMdl->mScnObj;
  if (scn != nullptr) {
    PSMTXCopy(scn->mMtxArray[nw4r::g3d::ScnObj::MTX_LOCAL].mtx, mtx.mtx);
  } else {
    PSMTXIdentity(mtx.mtx);
  }
  f32 scale = self->mScale.y;
  if (!isAlmostZero(Field::getColumn(mtx, 3))) {
    setColumn(mtx, 3,
              VEC3_sub(Field::getColumn(mtx, 3),
                       Vec3_scale(Vec3_scale(Field::getColumn(mtx, 2), 250.0f), scale)));
    copyMatrix(self->mChainMatrix, mtx);
    EGG::Matrix34f_aligned8 prev;
    *(EGG::Matrix34f*)&prev = self->mPrevChainMtx;
    setColumn(prev, 3,
              Vec3_add(Vec3_scale(Field::getColumn(self->mChainMatrix, 3), 0.8f),
                       Vec3_scale(Field::getColumn(self->mPrevChainMtx, 3), 0.2f)));
    self->mChainStart = Vec3_add(
        VEC3_sub(Field::getColumn(prev, 3),
                 Vec3_scale(Vec3_scale(Field::getColumn(prev, 2), sChainOffsetZ), scale)),
        Vec3_scale(Vec3_scale(Field::getColumn(prev, 1), 20.0f), scale));
    self->mFreeChainStart =
        VEC3_sub(Field::getColumn(self->mChainMatrix, 3),
                 Vec3_scale(Vec3_scale(Field::getColumn(self->mChainMatrix, 2),
                                       sChainOffsetZ - 20.0f),
                            scale));
    copyMatrix(self->mPrevChainMtx, self->mChainMatrix);
  }
}

// 0x806EB0A8
extern "C" void fn_1_1DACF4(HwanwanBall* self) {
  EGG::Matrix34f_aligned8 mtx;
  Objects::makeUpForwardMatrix(self->mUp, self->mForward, mtx);
  setColumn(mtx, 3, self->mPathPosition);
  self->setTransformAndPosition(mtx);
}

// 0x806EB184
extern "C" void fn_1_1DADD0(HwanwanBall* self) {
  s32 frame = self->mPoseFrame % 15;
  self->mModel->getAnmDirector()->getActive(ANM_TYPE_SHP)->setFrameAndUpdateRate(frame);
  self->mPoseFrame++;
  if (frame == 9) {
    self->startSoundLimited(0x235, 0.0f);
  }
  self->holdSoundLimited(0x234, 0.0f);
  self->updateMatrix();
  EGG::Matrix34f_aligned8 mtx;
  *(EGG::Matrix34f*)&mtx = self->mTransform;
  setColumn(mtx, 3, lbl_802A4100);
  EGG::Matrix34f_aligned8 rotX;
  rotX.makeRT(EGG::Vector3f(radians(self->mPitch), 0.0f, 0.0f), lbl_802A4100);
  EGG::Matrix34f_aligned8 rotY;
  rotY.makeRT(EGG::Vector3f(0.0f, radians(self->mYaw), 0.0f), lbl_802A4100);
  EGG::Matrix34f_aligned8 anim;
  *(EGG::Matrix34f*)&anim = self->mPoses[frame];
  EGG::Vector3f offset = mtx.multVector(Field::getColumn(anim, 3));
  rotX.multiplyTo(anim, anim);
  anim.multiplyTo(rotY, rotY);
  mtx.multiplyTo(rotY, mtx);
  setColumn(mtx, 3, Vec3_add(Vec3_scale(offset, self->mScale.y), self->mPathPosition));
  setModelMtx(self->mModel, mtx);
}

// 0x806EB460
extern "C" void fn_1_1DB0AC(HwanwanBall* self) {
  self->mPoseFrame = 9;
  setAnmFrame(self, self->mPoseFrame);
  updatePoseImpl(self);
}

// 0x806EB650
extern "C" void fn_1_1DB29C(HwanwanBall* self) {
  if (self->mLandTime == -1) {
    self->mPoseFrame = 7;
  } else if (self->mStateFrames <= (u32)(self->mLandTime + 16)) {
    self->mPoseFrame = 9;
  }
  setAnmFrame(self, self->mPoseFrame);
  updatePoseImpl(self);
}

// 0x806EB86C
extern "C" void fn_1_1DB4B8(HwanwanBall* self) {
  f32 pitch[15], y[15], z[15];
  fn_1_1DB9A4(self, pitch, 0, 5, 0.0f, 10.0f, 2.0f, -1.11111104f);
  fn_1_1DB9A4(self, pitch, 5, 9, 10.0f, -10.0f, -1.11111104f, -1.11111104f);
  fn_1_1DB9A4(self, pitch, 9, 14, -10.0f, 0.0f, -1.11111104f, 2.0f);
  fn_1_1DB9A4(self, y, 0, 3, 0.0f, -27.35f, -9.11666584f, 3.75f);
  fn_1_1DB9A4(self, y, 3, 9, -27.35f, 33.75f, 3.75f, 2.48636389f);
  fn_1_1DB9A4(self, y, 9, 14, 33.75f, 0.0f, 2.48636389f, -6.75f);
  fn_1_1DB9A4(self, z, 0, 5, 0.0f, -33.75f, -6.75f, -4.82142782f);
  fn_1_1DB9A4(self, z, 5, 7, -33.75f, -33.75f, -4.82142782f, 8.4375f);
  fn_1_1DB9A4(self, z, 7, 9, -33.75f, 0.0f, 8.4375f, 14.4649992f);
  fn_1_1DB9A4(self, z, 9, 11, 0.0f, 24.11f, 14.4649992f, 0.0f);
  fn_1_1DB9A4(self, z, 11, 14, 24.11f, 0.0f, 0.0f, -8.03666687f);
  for (int i = 0; i < 15; i++) {
    EGG::Matrix34f_aligned8 matrix;
    matrix.makeR(EGG::Vector3f(radians(pitch[i]), 0.0f, 0.0f));
    setColumn(matrix, 3, EGG::Vector3f(0.0f, y[i], z[i]));
    EGG::Matrix34f* poses = self->mPoses;
    copyMatrix(poses[i], matrix);
  }
}

// 0x806EBD58
extern "C" void fn_1_1DB9A4(HwanwanBall* self, f32* values, s32 start, s32 end, f32 a, f32 b, f32 slopeA, f32 slopeB) {
  values[start] = a;
  values[end] = b;
  f32 step = 1.0f / (end - start);
  for (int i = start + 1; i < end; i++) {
    values[i] = lbl_80085070(a, slopeA, b, slopeB, step * (i - start));
  }
}

// 0x806EBE90
void HwanwanBall::updateShadow() {
  updateMatrix();
  EGG::Matrix34f_aligned8 mtx;
  *(EGG::Matrix34f*)&mtx = mTransform;
  EGG::Vector3f pos = mPathPosition;
  pos.y = mGroundY;
  setColumn(mtx, 3, pos);
  setModelMtx(mShadowModel, mtx);
}

// 0x806EBF8C
extern "C" void fn_1_1DBBD8(HwanwanBall* self) {
  updatePitchImpl(self);
}

// 0x806EC030
extern "C" void fn_1_1DBC7C(HwanwanBall* self) {
  updateYawImpl(self);
}

// 0x806EC0F0
extern "C" void fn_1_1DBD3C(HwanwanBall* self) {
  self->updateMatrix();
  EGG::Matrix34f_aligned8 mtx;
  *(EGG::Matrix34f*)&mtx = self->mTransform;
  setColumn(mtx, 3, lbl_802A4100);
  EGG::Matrix34f_aligned8 rotX;
  rotX.makeRT(EGG::Vector3f(radians(self->mPitch), 0.0f, 0.0f), lbl_802A4100);
  EGG::Matrix34f_aligned8 rotY;
  rotY.makeRT(EGG::Vector3f(0.0f, radians(self->mYaw), 0.0f), lbl_802A4100);
  rotX.multiplyTo(rotY, rotX);
  mtx.multiplyTo(rotX, mtx);
  setColumn(mtx, 3, self->mPathPosition);
  setModelMtx(self->mModel, mtx);
}

// 0x806EC280
extern "C" void fn_1_1DBECC(HwanwanBall* self) {
  if (self->mHasGroundHit) {
    addTo(self->mBounceSpeed, Vec3_scale(RKSystem_ey, sFloorForce));
  }
}

// 0x806EC2FC
extern "C" void fn_1_1DBF48(HwanwanBall* self) {
  if (__fabsf(self->mPitch) > 360.0f) {
    self->mPitch -= (f32)(((s32)self->mPitch / 360) * 360);
  }
  if (__fabsf(self->mPitch) < 10.0f) {
    self->mPitch = 0.0f;
  } else {
    self->mPitch += 3.0f;
  }
  updateYawImpl(self);
}

// 0x806EC44C
extern "C" void fn_1_1DC098(HwanwanBall* self) {
  self->mPitch += sRollStep;
  updateYawImpl(self);
}

// 0x806EC520
extern "C" void fn_1_1DC16C(HwanwanBall* self) {
  if (self->mStateFrames >= 10 && self->mHasGroundHit) {
    self->mLandTime = self->mStateFrames;
  }
  if (self->mLandTime == -1) {
    self->mPathPosition.y += self->mBreakFreeY - sGravity * (f32)self->mStateFrames;
  } else {
    self->mPathPosition.y += 0.6f * self->mBreakFreeY - sGravity * (f32)(self->mStateFrames - self->mLandTime);
  }
}

// 0x806EC5E8
extern "C" void fn_1_1DC234(HwanwanBall* self) {
  if (self->mLandTime == -1) {
    self->mPitch -= self->mBreakFreePitch - self->mBreakFreePitchDecel * (f32)self->mStateFrames;
    self->mYaw += self->mBreakFreeYaw;
  } else {
    if (__fabsf(self->mPitch) > 360.0f) {
      self->mPitch -= (f32)(((s32)self->mPitch / 360) * 360);
    }
    self->mPitch -= 1.5f;
    self->mYaw -= 2.5f * self->mBreakFreeYaw;
  }
}
