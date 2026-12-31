// The Chain Chomp of Mario Circuit and GCN Mario Circuit, its chain and the stake that holds it.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectWanwan.cc
// Class layouts from Pulsar (MIT, Copyright (c) 2023 MelgMKW): GameSource/MarioKartWii/Objects/Collidable/Wanwan.hpp

// Texts of the header checks that this unit keeps its own copy of. MWCC emits the strings of an
// inline function after the vtables, and those of the first function last, so this one comes before
// the includes.
inline void retainObjWanwanDiagnostics() {
  const char* const arithmeticFile = "arithmetic.h";
  const char* const squareRootError = "FSqrt: Input is out of the domain.";
}

#define VEC3_DTOR_INLINE
#include <rk_types.h>

#pragma legacy_struct_alignment on
struct WanwanColor {
  u8 r, g, b, a;
};
#pragma legacy_struct_alignment off
#pragma force_active on
static const WanwanColor sRed = {255, 0, 0, 255};
#pragma force_active reset

#include "geo/obj/SphereTest.hpp"

#include "geo/obj/ObjWanwan.hpp"

#include "driver/DriverManager.hpp"
#include "field/CollisionEntries.hpp"
#include "field/CourseModel.hpp"
#include "field/ObjectCollisionCylinder.hpp"
#include "geo/MapObjManager.hpp"
#include "geo/obj/KartSoundView.hpp"
#include "item/ItemObj.hpp"
#include "kart/KartObjectManager.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

extern "C" {
EGG::Vector3f Vec3_fromScale(const EGG::Vector3f& v, f32 s);
/// Which side of the line from `p0` to `p1` the point `p2` is on, seen from above.
f32 crossXZ__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRCQ23EGG8Vector3f(const EGG::Vector3f& p0,
                                                                          const EGG::Vector3f& p1,
                                                                          const EGG::Vector3f& p2);
/// Turns `v` around the vertical axis, angle in radians.
void rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(const EGG::Vector3f& v, EGG::Vector3f& out, f32 angle);
/// Empty in the released game.
void drawDebugPoint__7ObjectsFv(const EGG::Vector3f& center, const WanwanColor* color, f32 radius);

// The simulated rope
WanwanRope* fn_1_1E2A80(WanwanRope* rope, u8 pointCount, f32 linkLength); // constructor
void __dt__13HanachanChainFv(WanwanRope* rope, s16 isDeleting);
void fn_1_1E2FBC(WanwanRope* rope);                                        // starts the simulation
void fn_1_1E4034(WanwanRope* rope, u8 idx, const EGG::Vector3f& position); // moves a point
void fn_1_1E4078(WanwanRope* rope, u8 idx, const EGG::Vector3f& position); // start position of a point
void fn_1_1E4168(WanwanRope* rope, u8 idx, const EGG::Vector3f& speed);
void fn_1_1E41F0(WanwanRope* rope, u8 idx, const EGG::Vector3f& force);
void fn_1_1E4368(WanwanRope* rope, f32 gravity);
void fn_1_1E43CC(WanwanRope* rope, u8 idx, bool isFixed);
const EGG::Vector3f& fn_1_1E43FC(WanwanRope* rope, u8 idx); // position of a point
bool fn_1_1E448C(WanwanRope* rope, u8 idx);                 // true if the point touches the ground
f32 fn_1_1E44D4(WanwanRope* rope, u8 idx);                  // gravity at a point
void fn_1_1E508C(WanwanRope* rope);                         // one frame of the simulation

// Parameters of all simulated ropes
extern f32 lbl_1_data_14BE0;
extern f32 lbl_1_data_14BE8;
extern f32 lbl_1_data_14BF0;
extern f32 lbl_1_data_14C04;
extern f32 lbl_1_bss_4BDC;
extern f32 lbl_1_bss_4BE0;
extern f32 lbl_1_bss_4BE4;
extern f32 lbl_1_bss_4BE8;
extern f32 lbl_1_bss_4BEC;

s32 fn_1_237848(TargetTracker* tracker); // player that the tracker found
/// Every driver near `center`, except the given one, looks at `target` for some frames.
void fn_1_27D8B8(DriverManager* self, const EGG::Vector3f& target, const EGG::Vector3f& center, s32 frames,
                 s32 priority, s32 unused, s32 exceptPlayerIdx, f32 radius);

/// Solutions of a * x^2 + b * x + c = 0.
void SolveEquation2__Q24nw4r4mathFPffff(f32* solutions, f32 a, f32 b, f32 c);
f32 lbl_80085070(f32 v0, f32 slope0, f32 v1, f32 slope1, f32 t); // Hermite interpolation
void Effect_setColor(EGG::Effect* effect, u8 r, u8 g, u8 b, u8 a);   // colour of an effect
}

extern "C" {
// Member functions of the course model. The order of their arguments differs from the header.
bool checkSpherePartial__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUlfUl(
    Field::CourseModel* model, const EGG::Vector3f& position, const EGG::Vector3f& lastPosition, f32 radius,
    u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
bool checkSphereFullPush__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlfUl(
    f32 radius, Field::CourseModel* model, const EGG::Vector3f& position, const EGG::Vector3f& lastPosition,
    u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
}
/// Rotation around the x axis, angle in radians.
static inline void makeRotationX(EGG::Matrix34f& matrix, f32 angle) {
  matrix.makeRT(EGG::Vector3f(angle, 0.0f, 0.0f), lbl_802A4100);
}
/// The points of the rope stay out of this sphere.
static inline void setObstacle(WanwanRope* rope, const EGG::Vector3f& center, f32 radius) {
  rope->mObstacle = center;
  rope->mObstacleRadius = radius;
}
/// Distance between two points.
static inline f32 distance(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 x = a.x - b.x;
  f32 y = a.y - b.y;
  f32 z = a.z - b.z;
  return EGG::Math<f32>::sqrt(z * z + (x * x + y * y));
}
// The original tests mHasBounced twice in a row, the second time as a byte.
static inline bool readFlag(bool flag) { return flag; }
static inline u8 readByte(u8 value) { return value; }
extern EGG::Vector3f VEC_INFINITY;
extern Field::ColInfoPartial* const gColInfo;
extern u32* const lbl_1_rodata_16FAC;

// The unused ones are not static, otherwise the compiler drops them.
f32 sWanwanUnusedA = 80.0f;
f32 sWanwanUnusedB = 50.0f;
static f32 sGravity = 2.5f;
static f32 sFloorForce = 12.0f;
static f32 sRadius = 30.0f;
static f32 sStartGravity = 2.5f;
f32 sWanwanUnusedC = 0.3f;
f32 sWanwanUnusedD = 0.85f;
f32 sWanwanUnusedE = 0.1f;
static f32 sRopeParameterD = 0.9f;
static f32 sRopeParameterE = 1.0f;
static f32 sRopeParameterF = 2.0f;
static f32 sRopeGravity = -35.0f;
static f32 sRopeParameterI = -8.0f;
static f32 sRopeParameterJ = 0.2f;
static f32 sPullBack = 35.0f;
static f32 sWanderSpeed = 8.0f;
static f32 sWanderAccel = 0.5f;
static f32 sTurnRate = 0.04f;
static f32 sUpRate = 0.1f;
f32 sWanwanUnusedF = 0.4f;
static f32 sWanderAngle = 60.0f;
static f32 sMaxTurn = 120.0f;
static f32 sTurnSpeed = 0.3f;
static f32 sWanderShrink = 0.999f;
static f32 sMaxPitch = -60.0f;
static f32 sDigDuration = 35.0f;
f32 sWanwanUnusedG = 0.4f;
f32 sWanwanUnusedH = 0.05f;
f32 sWanwanUnusedI = 0.97f;
static f32 sPitchDuration = 25.0f;
static f32 sPitchBackDuration = 15.0f;
static f32 sTrackerRate = 0.7f;
static f32 sAttackSpeed = 120.0f;
static f32 sBounceFactor = 0.85f;
static f32 sLeadFactor = 1.3f;
static f32 sAttackPitch = -30.0f;
f32 sWanwanUnusedJ = 2500.0f;
static f32 sHitSpeed = 80.0f;
static f32 sHitTurn = 30.0f;
static f32 sTwistRate = 0.2f;
f32 WanwanChain::sLength = 135.0f;
static f32 sRopeParameterA;
static f32 sRopeParameterB;
static f32 sRopeParameterC;
static f32 sRopeParameterG;
f32 sWanwanUnusedK;

ObjWanwan::Entry ObjWanwan::sStates[7] = {
    {STATE_CHOOSE_TARGET, &ObjWanwan::enterChooseTarget, &ObjWanwan::calcChooseTarget},
    {STATE_WANDER, &ObjWanwan::enterWander, &ObjWanwan::calcWander},
    {STATE_LOOK_UP, &ObjWanwan::enterLookUp, &ObjWanwan::calcLookUp},
    {STATE_DIG_DOWN, &ObjWanwan::enterDigDown, &ObjWanwan::calcDigDown},
    {STATE_LOOK_STRAIGHT, &ObjWanwan::enterLookStraight, &ObjWanwan::calcLookStraight},
    {STATE_ATTACK, &ObjWanwan::enterAttack, &ObjWanwan::calcAttack},
    {STATE_RETREAT, &ObjWanwan::enterRetreat, &ObjWanwan::calcRetreat},
};

static EGG::Vector3f interpolateWanwanDirection(const EGG::Vector3f& from, const EGG::Vector3f& to,
                                                f32 ratio) NEVER_INLINE;

static inline f32 multiply(f32 a, f32 b) { return a * b; }
static inline f32 radians(f32 x) { return multiply(x, 0.017453292f); }
static inline f32 magnitude(f32 a) { return __fabsf(a); }
static inline bool isAlmostZero(const EGG::Vector3f& v) { return v.z * v.z + (v.x * v.x + v.y * v.y) <= FLT_EPSILON; }
static inline void addTo(EGG::Vector3f& v, const EGG::Vector3f& w) {
  v.x += w.x;
  v.y += w.y;
  v.z += w.z;
}
static inline void scaleBy(EGG::Vector3f& v, f32 f) {
  v.x *= f;
  v.y *= f;
  v.z *= f;
}
static inline f32 dot(const EGG::Vector3f& a, const EGG::Vector3f& b) { return a.z * b.z + (a.x * b.x + a.y * b.y); }
static inline void copyMatrix(EGG::Matrix34f& to, const EGG::Matrix34f& from) {
  for (int i = 0; i < 12; i++) {
    f32 element = from.mtx[0][i];
    to.mtx[0][i] = element;
  }
}

void WanwanPile::onStart() {
  1.0f; // unused constants only fix the order of the constant pool
  mFrame = FRAME_NONE;
  copyMatrix(mHomeMtx, getTransform());
  mAngle = 0.0f;
  mJumpSpeed = 90.0f;
  mSpinSpeed = -6.0f;
}
void WanwanPile::update() {
  if (mFrame != FRAME_NONE) {
    calcFlying();
  }
}

void WanwanPile::startFlying(const EGG::Vector3f& axis) {
  mFrame = 0;
  mAxis = axis;
  disableCollision();
}

void WanwanPile::calcFlying() {
  3.0f;
  0.017453292f;
  f32 speed = mJumpSpeed;
  mFrame++;
  f32 height = calcParabola__7ObjectsFUlff(speed, mFrame, 3.0f);
  mAngle = mSpinSpeed * mFrame;
  if (height <= 0.0f && mFrame > 5) {
    mFrame = FRAME_NONE;
    mDirtyFlags |= Object::DIRTY_MATRIX;
    mUsesRotation = false;
    copyMatrix(mTransform, mHomeMtx);
    f32 x = mHomeMtx.mtx[0][3], y = mHomeMtx.mtx[1][3], z = mHomeMtx.mtx[2][3];
    mPosition.set(x, y, z);
    enableCollision();
  } else {
    EGG::Matrix34f_aligned8 basis, rotation;
    basis.makeIdentity();
    makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(mAxis, basis);
    EGG::Vector3f angles(radians(mAngle), 0.0f, 0.0f);
    rotation.makeRT(angles, lbl_802A4100);
    basis.multiplyTo(rotation, basis);
    EGG::Vector3f initial = getColumn__5FieldFRCQ23EGG9Matrix34fi(mHomeMtx, 3);
    setColumn(basis, 3, Vec3_add(initial, Vec3_fromScale(RKSystem_ey, height)));
    setTransformAndPosition(basis);
  }
}

void WanwanChain::loadCollision() {
  30.0f;
  mCollision = new Field::ObjectCollisionCylinder(30.0f, 0.5f * WanwanChain::sLength, lbl_802A4100);
}
void WanwanChain::update() { disableCollision(); }
KartReaction WanwanChain::onCollision(Kart::KartObjectProxy*, KartReaction, ObjectReaction, EGG::Vector3f&) {
  return KART_REACTION_NONE;
}
void WanwanChain::updateCollision() {}

ObjWanwan::ObjWanwan(const System::MapdataGeoObj& obj) : ObjectCollidable(obj, "\x83\x8f\x83\x93\x83\x8f\x83\x93") {
  mChainLength = obj.getSetting(0);
  mAttackDistance = 4800.0f + obj.getSetting(2);
  mAttackDelay = obj.getSetting(1);
  mAttackCenterX = 10.0f * obj.getSetting(3);
  mAttackCenterZ = 10.0f * obj.getSetting(4);
  mAttackPeriod = obj.getSetting(5);
  mAttackAngle = obj.getSetting(6);
  if (!mAttackPeriod) {
    mAttackPeriod = 300;
  }
  if (0.0f == mAttackAngle) {
    mAttackAngle = 30.0f;
  }
  mPile = new WanwanPile(positionRef(), getRotation(), scaleRef());
  mPile->init();
  mAnchor = Vec3_add(mPosition, EGG::Vector3f(0.0f, 20.0f, 0.0f));
  mPile->loadSound();
  EGG::Matrix34f_aligned8 initial;
  initial.makeIdentity();
  setColumn(initial, 3, mPosition);
  copyMatrix(mUnusedMtx, initial);
  mDirtyFlags |= DIRTY_SCALE;
  mScale.set(2.0f, 2.0f, 2.0f);
  mFirstLink = new WanwanChain(obj);
  mFirstLink->mClipInfo = mPile->getClipInfo();
  mFirstLink->init();
  f32 sy = mScale.y;
  f32 squared = mChainLength * mChainLength + 300.0f * (300.0f * sy) * sy;
  f32 length = checkedSqrt(squared);
  f32 scale = mScale.y;
  mLinkCount = (int)(length / (WanwanChain::sLength * scale));
  if (mLinkCount % 2) {
    mLinkCount--;
  }
  mLinks = new WanwanChain*[mLinkCount];
  for (int i = 0; i < mLinkCount; i++) {
    mLinks[i] = new WanwanChain(obj);
    mLinks[i]->setScale(2.0f, 2.0f, 2.0f);
    mLinks[i]->mClipInfo = mPile->getClipInfo();
    mLinks[i]->init();
  }
  WanwanRope* rope = (WanwanRope*)operator new(sizeof(WanwanRope));
  if (rope) {
    rope = fn_1_1E2A80(rope, mLinkCount + 1, multiply(WanwanChain::sLength, mLinks[0]->mScale.y));
  }
  mRope = rope;
  mTargetTracker = new TargetTracker();
  loadSound();
  mTracksPlayers = true;
  mHasFixedTiming = MapObjManager::spInstance->mIsTimeTrial || MapObjManager::spInstance->mIsOnline;
  if (mHasFixedTiming) {
    mTracksPlayers = false;
  }
  mStart = Vec3_add(mAnchor, EGG::Vector3f(0.5f * -mChainLength, 600.0f, 0.5f * -mChainLength));
  mClipInfo = mPile->getClipInfo();
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 0) {
    EGG::Vector3f aim(14500.0f, 1300.0f, 44850.0f);
    EGG::Vector3f dir = VEC3_sub(aim, mAnchor);
    dir.y = 0.0f;
    dir.normalise2();
    mWanderCenter = Vec3_add(Vec3_scale(dir, mChainLength), mAnchor);
    mWanderCenter.y = aim.y;
  } else if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId == 17) {
    EGG::Vector3f aim(8012.0f, 1668.0f, -30150.0f);
    EGG::Vector3f dir = VEC3_sub(aim, mAnchor);
    dir.y = 0.0f;
    dir.normalise2();
    mWanderCenter = Vec3_add(Vec3_scale(dir, mChainLength), mAnchor);
    mWanderCenter.y = aim.y;
    sAttackPitch = -20.0f;
  } else {
    mWanderCenter.set(mAnchor.x, mAnchor.y, mAnchor.z + mChainLength);
  }
  initStates(this, sStates);
  initPoses();
}

ObjWanwan::~ObjWanwan() {
  __dt__13HanachanChainFv(mRope, 1);
  delete mTargetTracker;
}
void ObjWanwan::drawDebug() {}

void ObjWanwan::onStart() {
  setPosition(mStart);
  mUnusedPosition = mStart;
  mChainPosition = mStart;
  const EGG::Vector3f& separation = VEC3_sub(mAnchor, mStart);
  EGG::Vector3f dir = separation;
  f32 interval = dir.normalise() / mLinkCount;
  for (int i = 0; i < mLinkCount; i++) {
    mLinks[i]->onStart();
    mLinks[i]->setPosition(Vec3_add(mStart, Vec3_scale(Vec3_scale(dir, interval), i)));
  }
  fn_1_1E2FBC(mRope);
  for (u8 i = 0; i < mLinkCount; i++) {
    fn_1_1E4078(mRope, i, mLinks[i]->mPosition);
  }
  fn_1_1E4078(mRope, mLinkCount, mAnchor);
  setRopeParameters(sRopeParameterA, sRopeParameterB, sRopeParameterC, sRopeParameterD, sRopeParameterE,
                    sRopeParameterF, sRopeParameterG, sRopeGravity, sRopeParameterI, sRopeParameterJ);
  if (mTracksPlayers) {
    mTargetTracker->reset();
  }
  mVelocity.set(0.0f);
  mAccel.set(0.0f);
  mSpeed = 0.0f;
  mForward.set(1.0f, 0.0f, 0.0f);
  mUp.set(0.0f, 1.0f, 0.0f);
  mFloorNormal.set(0.0f, 1.0f, 0.0f);
  mIsOnGround = false;
  mGravity = sStartGravity;
  mIsChainTight = false;
  mFrame = 0;
  mPileRange = 350.0f;
  mLinkLength = multiply(WanwanChain::sLength, mLinks[0]->mScale.y);
  mTarget.set(0.0f);
  mTargetDirection.set(0.0f, 0.0f, 1.0f);
  mHasNewTarget = false;
  mWanderOffset.set(0.0f, 0.0f, 1.0f);
  mMaxTurn = 0.0f;
  mTurn = 0.0f;
  mTargetPlayer = -1;
  mAttackTimer = 0;
  mIsHeld = false;
  mCanMakeSmoke = true;
  mChainDistance = 3000.0f;
  mHitFrame = HIT_FRAME_NONE;
  mRetreatDirection.set(1.0f, 0.0f, 0.0f);
  mNextState = STATE_CHOOSE_TARGET;
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  linkSound(0);
  mPile->linkSound(0);
}

void ObjWanwan::update() {
  calcState();
  calcPosition();
  calcAttackMatrix();
  calcFloor();
  calcMatrix();
  if (mHitFrame != HIT_FRAME_NONE) {
    calcHit();
  }
  calcModel();
  calcChainStart();
  calcChain();
  mFrame++;
  bool fell = mPosition.y < mAnchor.y - 1000.0f;
  if (fell) {
    setPositionY(1000.0f + mAnchor.y);
    mVelocity.y = 0.0f;
  }
}

KartReaction ObjWanwan::onCollision(Kart::KartObjectProxy* kart, KartReaction reaction, ObjectReaction response,
                                    EGG::Vector3f& push) {
  switch (response) {
  case OBJECT_REACTION_NONE: {
    bool attacking = mCurrentState == STATE_ATTACK && !mIsHeld;
    if (kart->getSpeedRatioCapped() < 0.5f && !attacking) {
      reaction = KART_REACTION_WALL_ALL_SPEED;
    }
    break;
  }
  case OBJECT_REACTION_3:
    if (mHitFrame == HIT_FRAME_NONE) {
      fn_1_800C4(kart, true);
      startHit();
    }
    break;
  case OBJECT_REACTION_5:
    if (mHitFrame == HIT_FRAME_NONE) {
      fn_1_800C4(kart, true);
      startHit();
    }
    break;
  }
  if (mCurrentState == STATE_ATTACK) {
    ((KartSoundView*)kart->kartSnd())->holdSound(0x233, 0.0f);
  } else {
    ((KartSoundView*)kart->kartSnd())->holdSound(0x232, 0.0f);
  }
  return reaction;
}

ItemReaction ObjWanwan::onItemCollision(Item::ItemObj*, ItemReaction reaction, ObjectReaction response,
                                        EGG::Vector3f&) {
  switch (response) {
  case OBJECT_REACTION_3:
    if (mHitFrame == HIT_FRAME_NONE) {
      startHit();
    }
    break;
  case OBJECT_REACTION_4:
    if (mHitFrame == HIT_FRAME_NONE) {
      startHit();
    }
    break;
  case OBJECT_REACTION_5:
    if (mHitFrame == HIT_FRAME_NONE) {
      startHit();
    }
    break;
  case OBJECT_REACTION_6:
    if (mHitFrame == HIT_FRAME_NONE) {
      startHit();
    }
    break;
  }
  return reaction;
}

void ObjWanwan::calcChain() {
  EGG::Vector3f position = Vec3_add(Vec3_scale(mChainPosition, 0.8f), Vec3_scale(mLastChainPosition, 0.2f));
  if (mCurrentState == STATE_ATTACK) {
    fn_1_1E4034(mRope, 0, mChainPosition);
  } else {
    fn_1_1E4034(mRope, 0, position);
  }
  fn_1_1E4168(mRope, 0, lbl_802A4100);
  fn_1_1E41F0(mRope, 0, Vec3_scale(RKSystem_ey, fn_1_1E44D4(mRope, 0)));
  fn_1_1E43CC(mRope, 0, true);
  EGG::Vector3f lastLink = fn_1_1E43FC(mRope, mLinkCount - 1);
  EGG::Vector3f direction = VEC3_sub(mAnchor, lastLink);
  direction.normalise2();
  EGG::Vector3f end = Vec3_add(mAnchor, Vec3_scale(direction, 120.0f));
  if (distance(lastLink, end) > mLinkLength) {
    fn_1_1E4034(mRope, mLinkCount, end);
    fn_1_1E4168(mRope, mLinkCount, lbl_802A4100);
    fn_1_1E41F0(mRope, mLinkCount, Vec3_scale(RKSystem_ey, fn_1_1E44D4(mRope, 0)));
    fn_1_1E43CC(mRope, mLinkCount, true);
  }
  setObstacle(mRope, mPosition, 700.0f);
  fn_1_1E508C(mRope);
  calcLinks();
  if (mHitFrame != HIT_FRAME_NONE) {
    f32 dx = lastLink.x - mAnchor.x, dy = lastLink.y - mAnchor.y, dz = lastLink.z - mAnchor.z;
    if (dz * dz + (dx * dx + dy * dy) >= mPileRange * mPileRange && mPile->mFrame == WanwanPile::FRAME_NONE) {
      EGG::Vector3f axis = VEC3_fromNeg(direction);
      axis.y = 0.0f;
      axis.normalise2();
      mPile->startFlying(axis);
    }
  }
}

void ObjWanwan::calcPosition() {
  EGG::Vector3f gravity(0.0f, sGravity, 0.0f);
  EGG::Vector3f change = VEC3_sub(mAccel, gravity);
  addTo(mVelocity, change);
  const EGG::Vector3f& p = Vec3_add(mPosition, mVelocity);
  f32 z = p.z, y = p.y, x = p.x;
  setPosition(x, y, z);
  mAccel.set(0.0f);
}

#pragma legacy_struct_alignment on
void ObjWanwan::calcFloor() {
  mIsOnGround = false;
  Field::ColInfo colInfo;
  u32 mask = 0;

  if (checkSphereFullPush__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field7ColInfoPUlfUl(
          sRadius, Field::CourseModel::spInstance, Vec3_add(mPosition, EGG::Vector3f(0.0f, sRadius - 600.0f, 0.0f)),
          VEC_INFINITY, 0x20e80fff, &colInfo, &mask, 0)) {
    mIsOnGround = true;
    EGG::Vector3f shift = colInfo.tangentOff;
    setPosition(Vec3_add(mPosition, Vec3_scale(RKSystem_ey, shift.normalise())));
    if (isNonNegative(colInfo.floorDist)) {
      mFloorNormal = colInfo.floorNrm;
    }
    addTo(mAccel, EGG::Vector3f(0.0f, sGravity, 0.0f));
    if (Field::lookupCollisionEntry(&mask, 8) && ((Field::closestCollisionEntry->attribute >> 5) & 7) == 0) {
      bool impact = mHitFrame != HIT_FRAME_NONE && mHasBounced && 0.0f == mHitHeight;
      if (impact) {
        WanwanColor color = sRed;
        drawDebugPoint__7ObjectsFv(mPosition, &color, 1000.0f);
      }
      if (mHitFrame == HIT_FRAME_NONE) {
        if ((mCurrentState == STATE_ATTACK && mCanMakeSmoke) || mCurrentState != STATE_ATTACK) {
          bool skip = mPile->getClipInfo()->isClipped() && EffectMgr_isEveryoneLookingForwards(sInstance__Q27Effects3Mgr);
          if (!skip) {
            startSmoke();
          }
        }
      } else if (impact) {
        startSmoke();
      }
    }
  }
}

#pragma legacy_struct_alignment off
void ObjWanwan::calcMatrix() {
  EGG::Matrix34f_aligned8 matrix, rotation;
  if (mCurrentState == STATE_ATTACK) {
    makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(RKSystem_ey, mForward, matrix);
  } else {
    makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(mUp, mForward, matrix);
  }
  setColumn(matrix, 3, lbl_802A4100);
  makeRotationX(rotation, radians(mPitch));
  if (mHitFrame == HIT_FRAME_NONE) {
    matrix.multiplyTo(rotation, matrix);
  }
  setColumn(matrix, 3, mPosition);
  setTransformAndPosition(matrix);
}

void ObjWanwan::calcModel() {
  int index = mFrame % POSE_COUNT;
  if (mCurrentState == STATE_ATTACK) {
    index = 0;
  } else {
    getAnm(this, ANM_TYPE_SHP)->setFrameAndUpdateRate(index);
  }
  copyMatrix(mPose, mPoses[index]);
  EGG::Matrix34f matrix = getTransform();
  setColumn(matrix, 3, lbl_802A4100);
  EGG::Vector3f offset = matrix.multVector(getColumn__5FieldFRCQ23EGG9Matrix34fi(mPose, 3));
  if (mHitFrame != HIT_FRAME_NONE) {
    offset = lbl_802A4100;
    int current = 0;
    if (!readFlag(mHasBounced)) {
      current = 7;
    } else if (readByte(mHasBounced)) {
      if (mHitFrame <= 16.0f + mHitDuration) {
        current = 9;
      }
    }
    getAnm(this, ANM_TYPE_SHP)->setFrameAndUpdateRate(current);
  }
  if (index == 9 && mHitFrame == HIT_FRAME_NONE) {
    startSoundLimited(0x22c, 0.0f);
  }
  holdSoundLimited(0x234, 0.0f);
  setColumn(matrix, 3, Vec3_add(Vec3_add(Vec3_scale(offset, 2.0f), mPosition), Vec3_scale(RKSystem_ey, mHitHeight)));
  mModel->setMtx(matrix);
}

void ObjWanwan::enterChooseTarget() {
  mHasNewTarget = false;
  mVelocity.x = 0.0f;
  mVelocity.z = 0.0f;
  mAccel.x = 0.0f;
  mAccel.z = 0.0f;
  mSpeed = 0.0f;
  f32 rotation = 0.66f * sWanderAngle + System::RaceManager::spInstance->random1->nextF32(0.33f * sWanderAngle);
  bool clockwise = crossXZ__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRCQ23EGG8Vector3f(
                       Vec3_add(mPosition, mForward), Vec3_add(mPosition, lbl_802A4100), mAnchor) >= 0.0f;
  if (clockwise) {
    rotation *= -1.0f;
  }
  f32 z = mPosition.z;
  f32 y = mAnchor.y;
  f32 x = mPosition.x;
  rotation = radians(rotation);
  EGG::Vector3f flat(x, y, z);
  EGG::Vector3f direction = VEC3_sub(mAnchor, flat);
  direction.normalise2();
  EGG::Vector3f rotated;
  rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(direction, rotated, rotation);
  f32 factor = 0.7f;
  if (mChainLength < 3000.0f) {
    factor = 0.5f;
  }
  mTarget = Vec3_add(Vec3_scale(Vec3_scale(rotated, mChainLength), factor), mAnchor);
}

void ObjWanwan::calcChooseTarget() {
  EGG::Vector3f direction = VEC3_sub(mTarget, mPosition);
  direction.y = 0.0f;
  f32 distance;
  if (!isAlmostZero(direction)) {
    distance = direction.normalise();
  }
  if (!mHasNewTarget && distance < 0.55f * mChainLength) {
    EGG::Vector3f radial = VEC3_sub(mTarget, mAnchor);
    f32 rotation = 0.66f * (0.5f * sWanderAngle) +
                   System::RaceManager::spInstance->random1->nextF32(0.33f * (0.5f * sWanderAngle));
    if (crossXZ__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRCQ23EGG8Vector3f(mTarget, mWanderCenter, mAnchor) >=
        0.0f) {
      rotation *= -1.0f;
    }
    EGG::Vector3f rotated;
    rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(radial, rotated, radians(rotation));
    mTarget = Vec3_add(rotated, mAnchor);
    mHasNewTarget = true;
  }
  if (distance < 300.0f) {
    mNextState = STATE_LOOK_UP;
  }
  mTargetDirection = direction;
  calcForward(sTurnRate);
  calcUp(sUpRate);
  calcSpeed();
  calcGravity();
  calcAttackTimer();
}

void ObjWanwan::enterWander() {
  mVelocity.x = 0.0f;
  mVelocity.z = 0.0f;
  mAccel.x = 0.0f;
  mAccel.z = 0.0f;
  mSpeed = 0.0f;
  mTurn = 0.0f;
  mMaxTurn = 0.66f * sMaxTurn + System::RaceManager::spInstance->random1->nextF32(0.33f * sMaxTurn);
  if (System::RaceManager::spInstance->random1->nextF32(1.0f) >= 0.5f) {
    mMaxTurn *= -1.0f;
  }
  EGG::Vector3f point;
  point = mTarget;
  mWanderOffset = VEC3_sub(point, mAnchor);
}

void ObjWanwan::calcWander() {
  f32 turn = magnitude(mTurn);
  if (turn < magnitude(mMaxTurn)) {
    if (mMaxTurn >= 0.0f) {
      mTurn += sTurnSpeed;
    } else {
      mTurn -= sTurnSpeed;
    }
  }
  EGG::Vector3f rotated;
  rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(mWanderOffset, rotated, radians(mTurn));
  mTarget = Vec3_add(rotated, mAnchor);
  mTargetDirection = VEC3_sub(mTarget, mPosition);
  mTargetDirection.y = 0.0f;
  f32 distance = mTargetDirection.normalise();
  scaleBy(mWanderOffset, sWanderShrink);
  turn = magnitude(mTurn);
  if (turn > magnitude(mMaxTurn) && distance < 400.0f) {
    mNextState = STATE_CHOOSE_TARGET;
  }
  calcForward(sTurnRate);
  calcUp(sUpRate);
  calcSpeed();
  calcGravity();
  calcAttackTimer();
}

void ObjWanwan::enterLookUp() {
  mVelocity.x = 0.0f;
  mVelocity.z = 0.0f;
  mAccel.x = 0.0f;
  mAccel.z = 0.0f;
  mSpeed = 0.0f;
  mPitch = 0.0f;
}

void ObjWanwan::calcLookUp() {
  mPitch += sMaxPitch / sPitchDuration;
  if (__fabsf(mPitch) > magnitude(sMaxPitch)) {
    mNextState = STATE_DIG_DOWN;
  }
  calcGravity();
  calcAttackTimer();
}

void ObjWanwan::enterDigDown() {
  startSound(0x22e);
  startSoundLimited(0x22d, 0.0f);
}

void ObjWanwan::calcDigDown() {
  360.0f;
  0.25f;
  f32 phase = 360.0f * (0.25f * sDigDuration + mStateFrames) / sDigDuration;
  mPitch = sMaxPitch * sinDeg(phase);
  calcGravity();
  calcAttackTimer();
  if (mStateFrames > 0.5f * sDigDuration) {
    mNextState = STATE_LOOK_STRAIGHT;
  }
}

void ObjWanwan::enterLookStraight() {}

void ObjWanwan::calcLookStraight() {
  mPitch += sMaxPitch / sPitchBackDuration;
  if (__fabsf(mPitch) < 2.0f) {
    mNextState = STATE_WANDER;
  }
  calcGravity();
  calcAttackTimer();
}

void ObjWanwan::enterAttack() {
  mVelocity.x = 0.0f;
  mVelocity.z = 0.0f;
  mAccel.x = 0.0f;
  mAccel.z = 0.0f;
  mSpeed = 0.0f;
  mPitch = 0.0f;
  mAttackTimer = 0;
  mIsHeld = false;
  mIsChainTight = false;
  mCanMakeSmoke = true;
  mAnchor.y += 30.0f;
  calcAttackTarget();
  lbl_1_data_14BF0 = 10.0f;
  getAnm(this, ANM_TYPE_SHP)->setFrameAndUpdateRate(7.0f);
  startSound(0x22f);
}

void ObjWanwan::calcAttack() {
  retainObjWanwanDiagnostics();
  if (mStateFrames > 120) {
    mNextState = STATE_RETREAT;
  }
  f32 pitch = magnitude(mPitch);
  if (pitch < magnitude(sAttackPitch)) {
    mPitch -= sAttackPitch / sPitchDuration;
  }
  calcForward(10.0f * sTurnRate);
  calcUp(sUpRate);
  if (!mIsChainTight && !mIsHeld) {
    mVelocity.x = mForward.x * sAttackSpeed;
    mVelocity.z = mForward.z * sAttackSpeed;
  } else {
    if (!mIsHeld) {
      startSoundLimited(0x230, 0.0f);
      mPile->startSoundLimited(0x231, 0.0f);
      lbl_1_data_14BF0 = sRopeParameterJ;
      EGG::Vector3f reach = VEC3_sub(mChainPosition, mAnchor);
      scaleBy(reach, 2.0f);
      mTarget = Vec3_add(mAnchor, reach);
      f32 height = mPosition.y;
      mTarget.y = height;
      mTargetDirection = VEC3_sub(mTarget, mPosition);
      mTargetDirection.y = 0.0f;
      mTargetDirection.normalise2();
      EGG::Vector3f offset = VEC3_sub(mPosition, mChainPosition);
      offset.y = 0.0f;
      f32 distance = EGG::Math<f32>::sqrt(dot(offset, offset));
      EGG::Vector3f direction = VEC3_sub(mChainPosition, mAnchor);
      direction.y = 0.0f;
      direction.normalise2();
      f32 x = mChainPosition.x + direction.x * distance;
      mDirtyFlags |= DIRTY_POSITION;
      mPosition.x = x;
      f32 z = mChainPosition.z + direction.z * distance;
      mDirtyFlags |= DIRTY_POSITION;
      mPosition.z = z;
      EGG::Vector3f combined;
      combined = Vec3_add(mForward, direction);
      combined.y = 0.0f;
      if (!isAlmostZero(combined)) {
        combined.normalise2();
      }
      mForward = combined;
    }
    mIsHeld = true;
    if (mTargetPlayer >= 0) {
      DriverManager::spInstance->lookAt(mPosition, mTargetPlayer, 30, 0);
      fn_1_27D8B8(DriverManager::spInstance, mPosition, mPosition, 30, 0, 15, 12, 5000.0f);
    }
    mVelocity.y = 0.0f;
    scaleBy(mVelocity, -sBounceFactor);
    getAnm(this, ANM_TYPE_SHP)->setFrameAndUpdateRate(14.0f);
  }
}

void ObjWanwan::enterRetreat() {
  mVelocity.x = 0.0f;
  mVelocity.z = 0.0f;
  mAccel.x = 0.0f;
  mAccel.z = 0.0f;
  mSpeed = 15.0f;
  mPitch = -sAttackPitch;
  mRetreatDirection = VEC3_sub(mAnchor, mPosition);
  mRetreatDirection.y = 0.0f;
  mRetreatDirection.normalise2();
  mIsHeld = false;
  mIsChainTight = false;
  mAnchor.y -= 30.0f;
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
}

void ObjWanwan::calcRetreat() {
  if (__fabsf(mPitch) > 2.0f) {
    mPitch += sAttackPitch / sPitchBackDuration;
  }
  mVelocity.x = 1.5f * (mRetreatDirection.x * mSpeed);
  mVelocity.z = 1.5f * (mRetreatDirection.z * mSpeed);
  calcGravity();
  if (mStateFrames > 90) {
    mNextState = STATE_CHOOSE_TARGET;
  }
}

void ObjWanwan::startHit() {
  disableCollision();
  mHitFrame = 0;
  mHitHeight = 0.0f;
  mHitAngle = 0.0f;
  mHitDuration = 2.0f * sHitSpeed / sGravity;
  mHitSpin = sHitTurn / mHitDuration;
  mHitUp = mUp;
  mHasBounced = false;
}

void ObjWanwan::calcHit() {
  if (!mHasBounced) {
    f32 speed = sHitSpeed;
    mHitHeight = calcParabola__7ObjectsFUlff(speed, mHitFrame, sGravity);
    mHitAngle = mHitSpin * mHitFrame;
  } else {
    mHitHeight = calcParabola__7ObjectsFUlff(0.6f * sHitSpeed, mHitFrame - mHitDuration, sGravity);
    mHitAngle -= (0.2f * sHitTurn) / (0.6f * mHitDuration);
  }
  EGG::Vector3f offset(0.0f, sRadius - 600.0f, 0.0f);
  const EGG::Vector3f& center = Vec3_add(mPosition, Vec3_scale(RKSystem_ey, mHitHeight));
  bool touch =
      checkSpherePartial__Q25Field11CourseModelFRCQ23EGG8Vector3fRCQ23EGG8Vector3fUlPQ25Field14ColInfoPartialPUlfUl(
          Field::CourseModel::spInstance, Vec3_add(center, offset), VEC_INFINITY, 50.0f, 0x64ebdfff, gColInfo,
          lbl_1_rodata_16FAC, 0);
  if (touch && mHitFrame > 5 && !mHasBounced) {
    mHasBounced = true;
    f32 duration = mHitFrame;
    mHitHeight = 0.0f;
    mHitDuration = duration;
  } else if (touch && mHitFrame > 1.0f + mHitDuration && mHasBounced) {
    mHitFrame = HIT_FRAME_NONE;
    mHitHeight = 0.0f;
    enableCollision();
    mUp = getAxis(this, 1);
    return;
  }
  mHitFrame++;
}

void ObjWanwan::calcSpeed() {
  if (mSpeed < sWanderSpeed) {
    mSpeed += sWanderAccel;
    const EGG::Vector3f& v = Vec3_scale(mForward, sWanderAccel);
    mAccel.x = v.x;
    mAccel.z = v.z;
  } else {
    mSpeed = sWanderSpeed;
    mAccel.x = 0.0f;
    mAccel.z = 0.0f;
    mVelocity.x = mForward.x * mSpeed;
    mVelocity.z = mForward.z * mSpeed;
  }
}

void ObjWanwan::calcGravity() {
  if (mIsOnGround) {
    mVelocity.y = 0.0f;
    addTo(mAccel, Vec3_scale(RKSystem_ey, sFloorForce));
  } else {
    mAccel.y = 0.0f;
  }
}

void ObjWanwan::calcAttackTimer() {
  if (mHasFixedTiming) {
    calcFixedAttackTimer();
  } else if (mTracksPlayers) {
    if (mAttackTimer < mAttackDelay) {
      if (mTracksPlayers) {
        mTargetTracker->mMode = 0;
      }
    } else if (mTracksPlayers) {
      mTargetTracker->mMode = 1;
    }
    int player = fn_1_237848(mTargetTracker);
    if (player >= 0) {
      bool same = player == mTargetPlayer;
      if (same && mAttackTimer > mAttackDelay * 4) {
        same = false;
      }
      if (!mIsChainTight && !same && mHitFrame == HIT_FRAME_NONE) {
        mTargetPlayer = player;
        mTargetTracker->mMode = 2;
        mTargetTracker->mSelected = player;
        mNextState = STATE_ATTACK;
      }
    }
    mAttackTimer++;
    if (0.0f == mAttackCenterX) {
      mAttackCenterX = mPosition.x;
    }
    if (0.0f == mAttackCenterZ) {
      mAttackCenterZ = mPosition.z;
    }
    f32 z = mAttackCenterZ;
    f32 y = mPosition.y;
    mTargetTracker->update(EGG::Vector3f(mAttackCenterX, y, z), mAttackDistance, sTrackerRate);
  }
}

void ObjWanwan::calcFixedAttackTimer() {
  if (mAttackTimer >= mAttackPeriod) {
    mNextState = STATE_ATTACK;
  }
  mAttackTimer++;
}

void ObjWanwan::calcChainStart() {
  mLastChainPosition = mChainPosition;
  EGG::Matrix34f_aligned8 matrix;
  mModel->getMtx(matrix);
  EGG::Vector3f origin = getColumn__5FieldFRCQ23EGG9Matrix34fi(matrix, 3);
  if (!isAlmostZero(origin)) {
    f32 scale = mScale.x;
    setColumn(matrix, 3,
              VEC3_sub(getColumn__5FieldFRCQ23EGG9Matrix34fi(matrix, 3),
                       Vec3_scale(Vec3_scale(getColumn__5FieldFRCQ23EGG9Matrix34fi(matrix, 2), 250.0f), scale)));
    mFirstLink->setTransformAndPosition(matrix);
    mFirstLink->setScale(scale, scale, scale);
    mChainPosition =
        Vec3_add(VEC3_sub(getColumn__5FieldFRCQ23EGG9Matrix34fi(matrix, 3),
                          Vec3_scale(Vec3_scale(getColumn__5FieldFRCQ23EGG9Matrix34fi(matrix, 2), 140.0f), scale)),
                 Vec3_scale(Vec3_scale(getColumn__5FieldFRCQ23EGG9Matrix34fi(matrix, 1), 20.0f), scale));
  }
}

void ObjWanwan::calcForward(f32 t) {
  mForward = interpolateWanwanDirection(mForward, mTargetDirection, t);
  if (isAlmostZero(mForward)) {
    mForward = mTargetDirection;
  } else {
    mForward.normalise2();
  }
}

EGG::Vector3f interpolateWanwanDirection(const EGG::Vector3f& from, const EGG::Vector3f& to, f32 ratio) {
  EGG::Vector3f difference = VEC3_sub(to, from);
  EGG::Vector3f offset = Vec3_scale(difference, ratio);
  const EGG::Vector3f& result = Vec3_add(from, offset);
  return result;
}

void ObjWanwan::calcUp(f32 t) {
  mUp = interpolateWanwanDirection(mUp, mFloorNormal, t);
  if (isAlmostZero(mUp)) {
    mUp.set(0.0f, 1.0f, 0.0f);
  } else {
    mUp.normalise2();
  }
}

void ObjWanwan::drawDebugChain() {}

void ObjWanwan::calcLinks() {
  for (u8 i = 0; i < mLinkCount; i++) {
    EGG::Vector3f a = fn_1_1E43FC(mRope, i);
    EGG::Vector3f b = fn_1_1E43FC(mRope, i + 1);
    EGG::Vector3f direction = VEC3_sub(a, b);
    direction.normalise2();
    if (mCurrentState == STATE_ATTACK) {
      EGG::Vector3f step = Vec3_scale(direction, 5.5f);
      EGG::Vector3f adjustment = Vec3_scale(step, i + 1);
      a.x -= adjustment.x;
      a.y -= adjustment.y;
      a.z -= adjustment.z;
    }
    f32 angle;
    if (!fn_1_1E448C(mRope, i)) {
      angle = i % 2 == 0 ? 1.5707964f : 0.0f;
    } else {
      angle = i % 2 == 0 ? 0.44879895f : -0.44879895f;
    }
    f32 rate = sTwistRate;
    mLinks[i]->mTwist += rate * (angle - mLinks[i]->mTwist);
    mLinks[i]->mDirection = interpolateWanwanDirection(mLinks[i]->mDirection, direction, 1.0f);
    setLinkTransform(mLinks[i], a, direction, mLinks[i]->mTwist);
  }
}

void ObjWanwan::setLinkTransform(WanwanChain* link, const EGG::Vector3f& position, const EGG::Vector3f& direction,
                                 f32 twist) {
  EGG::Matrix34f_aligned8 base, result, rotation;
  makeForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRQ23EGG9Matrix34f(direction, base);
  setColumn(base, 3, position);
  rotation.makeR(EGG::Vector3f(0.0f, 0.0f, twist));
  setColumn(rotation, 3, lbl_802A4100);
  base.multiplyTo(rotation, result);
  link->setTransformAndPosition(result);
}

void ObjWanwan::setRopeParameters(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f, f32 g, f32 h, f32 i, f32 j) {
  lbl_1_data_14BE0 = a;
  lbl_1_bss_4BDC = b;
  lbl_1_bss_4BE0 = c;
  lbl_1_data_14BE8 = d;
  lbl_1_data_14C04 = e;
  lbl_1_bss_4BE4 = f;
  lbl_1_bss_4BE8 = g;
  fn_1_1E4368(mRope, h);
  lbl_1_bss_4BEC = i;
  lbl_1_data_14BF0 = j;
}

void ObjWanwan::calcAttackTarget() {
  if (mHasFixedTiming) {
    calcFixedAttackTarget();
  } else {
    Kart::KartObject* kart = Kart::KartObjectManager::spInstance->getObject(mTargetPlayer);
    EGG::Vector3f position = kart->getPos();
    EGG::Vector3f speed = *playerPointers_getSpeed(kart);
    position.y = mPosition.y;
    speed.y = 0.0f;
    f32 speedLength = speed.normalise();
    f32 rate = speedLength * sLeadFactor;
    if (rate < 0.01f) {
      rate = 0.01f;
    }
    f32 chompSpeed = sAttackSpeed;
    EGG::Vector3f delta = VEC3_sub(position, mPosition);
    f32 distance = delta.normalise();
    f32 cosine = dot(speed, VEC3_fromNeg(delta));
    if (rate > chompSpeed && cosine < 0.0f) {
      rate = 0.5f * chompSpeed;
    }
    f32 solutions[2];
    solutions[0] = -1.0f;
    solutions[1] = -1.0f;
    SolveEquation2__Q24nw4r4mathFPffff(solutions, chompSpeed * chompSpeed - rate * rate,
                                       cosine * ((2.0f * distance) * rate), -distance * distance);
    f32 maximum = 100000.0f;
    mHitTime = -1.0f;
    for (int i = 0; i < 2; i++) {
      if (solutions[i] <= 0.0f || solutions[i] > maximum) {
        solutions[i] = -1.0f;
      } else {
        mHitTime = solutions[i];
      }
    }
    if (-1.0f == mHitTime) {
      mHitTime = 100.0f;
    }
    EGG::Vector3f lead = Vec3_add(position, Vec3_scale(Vec3_scale(speed, rate), mHitTime));
    mTarget = lead;
    mTargetDirection = VEC3_sub(mTarget, mPosition);
    mTargetDirection.y = 0.0f;
    mTargetDirection.normalise2();
  }
}

void ObjWanwan::calcFixedAttackTarget() {
  f32 angle = System::RaceManager::spInstance->random1->nextF32(2.0f * mAttackAngle) - mAttackAngle;
  EGG::Vector3f point(mAttackCenterX, 0.0f, mAttackCenterZ);
  EGG::Vector3f dir = VEC3_sub(point, mAnchor);
  dir.y = 0.0f;
  dir.normalise2();
  EGG::Vector3f rotated;
  rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(dir, rotated, radians(angle));
  mTarget = Vec3_add(mAnchor, Vec3_scale(rotated, mAttackDistance));
  mTargetDirection = VEC3_sub(mTarget, mPosition);
  mTargetDirection.y = 0.0f;
  mTargetDirection.normalise2();
  for (int i = 0; i < System::RaceConfig::spInstance->mRaceScenario.mPlayerCount; i++) {
    const EGG::Vector3f& pos = Kart::KartObjectManager::spInstance->getObject(i)->getPos();
    f32 x = pos.x - mTarget.x, z = pos.z - mTarget.z;
    if (x * x + z * z <= mChainLength * mChainLength) {
      mTargetPlayer = i;
      break;
    }
    mTargetPlayer = -1;
  }
}

void ObjWanwan::startSmoke() {
  EGG::Effect smoke("rk_wanSmk", 0);
  smoke.create();
  EGG::Vector3f offset(0.0f, sRadius - 600.0f, 0.0f);
  EGG::Vector3f center = Vec3_add(mPosition, offset);
  smoke.setPos(VEC3_sub(center, EGG::Vector3f(0.0f, sRadius, 0.0f)));
  Effect_setColor(&smoke, 231, 220, 143, 255);
  smoke.calc();
  mCanMakeSmoke = false;
}

void ObjWanwan::initPoses() {
  f32 pitch[POSE_COUNT], y[POSE_COUNT], z[POSE_COUNT];
  interpolatePose(pitch, 0, 5, 0.0f, 10.0f, 2.0f, -1.11111104f);
  interpolatePose(pitch, 5, 9, 10.0f, -10.0f, -1.11111104f, -1.11111104f);
  interpolatePose(pitch, 9, 14, -10.0f, 0.0f, -1.11111104f, 2.0f);
  interpolatePose(y, 0, 3, 0.0f, -27.35f, -9.11666584f, 3.75f);
  interpolatePose(y, 3, 9, -27.35f, 33.75f, 3.75f, 2.48636389f);
  interpolatePose(y, 9, 14, 33.75f, 0.0f, 2.48636389f, -6.75f);
  interpolatePose(z, 0, 5, 0.0f, -33.75f, -6.75f, -4.82142782f);
  interpolatePose(z, 5, 7, -33.75f, -33.75f, -4.82142782f, 8.4375f);
  interpolatePose(z, 7, 9, -33.75f, 0.0f, 8.4375f, 14.4649992f);
  interpolatePose(z, 9, 11, 0.0f, 24.11f, 14.4649992f, 0.0f);
  interpolatePose(z, 11, 14, 24.11f, 0.0f, 0.0f, -8.03666687f);
  for (int i = 0; i < POSE_COUNT; i++) {
    EGG::Matrix34f_aligned8 matrix;
    matrix.makeR(EGG::Vector3f(radians(pitch[i]), 0.0f, 0.0f));
    setColumn(matrix, 3, EGG::Vector3f(0.0f, y[i], z[i]));
    EGG::Matrix34f* poses = mPoses;
    copyMatrix(poses[i], matrix);
  }
}

void ObjWanwan::interpolatePose(f32* values, s32 start, s32 end, f32 a, f32 b, f32 slopeA, f32 slopeB) {
  values[start] = a;
  values[end] = b;
  f32 step = 1.0f / (end - start);
  for (int i = start + 1; i < end; i++) {
    values[i] = lbl_80085070(a, slopeA, b, slopeB, step * (i - start));
  }
}

void ObjWanwan::calcAttackMatrix() {
  if (mCurrentState != STATE_ATTACK) {
    return;
  }
  EGG::Matrix34f_aligned8 temp, rotation, matrix;
  makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(RKSystem_ey, mForward, matrix);
  setColumn(matrix, 3, lbl_802A4100);
  makeRotationX(rotation, radians(mPitch));
  if (mHitFrame == HIT_FRAME_NONE) {
    matrix.multiplyTo(rotation, matrix);
  }
  setColumn(matrix, 3, mPosition);
  setTransformAndPosition(matrix);
  copyMatrix(temp, getTransform());
  f32 scale = mScale.x;
  setColumn(temp, 3,
            VEC3_sub(getColumn__5FieldFRCQ23EGG9Matrix34fi(temp, 3),
                     Vec3_scale(Vec3_scale(getColumn__5FieldFRCQ23EGG9Matrix34fi(temp, 2), 250.0f), scale)));
  mChainPosition =
      Vec3_add(VEC3_sub(getColumn__5FieldFRCQ23EGG9Matrix34fi(temp, 3),
                        Vec3_scale(Vec3_scale(getColumn__5FieldFRCQ23EGG9Matrix34fi(temp, 2), 140.0f), scale)),
               Vec3_scale(Vec3_scale(getColumn__5FieldFRCQ23EGG9Matrix34fi(temp, 1), 20.0f), scale));
  EGG::Vector3f radial = VEC3_sub(mChainPosition, mAnchor);
  mChainDistance = radial.normalise();
  f32 excess = mChainDistance - mLinkLength * mLinkCount;
  if (excess > 0.0f || mIsHeld) {
    mIsChainTight = true;
    setPosition(VEC3_sub(mPosition, Vec3_scale(radial, excess)));
    setPosition(Vec3_add(mPosition, Vec3_scale(radial, sPullBack)));
  }
}
