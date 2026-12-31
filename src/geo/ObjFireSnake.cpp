// The bouncing fire snakes of DS Desert Hills, shot by the sun.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectFireSnake.cc
// Class layout from Pulsar (MIT): GameSource/MarioKartWii/Objects/Collidable/FireSnake.hpp

// Texts of the header checks that this unit keeps its own copy of. MWCC emits the strings of an
// inline function after the vtables, and those of the first function last, so this one comes before
// the includes.
inline void retainObjFireSnakeDiagnostics() {
  const char* const arithmeticFile = "arithmetic.h";
  const char* const squareRootError = "FSqrt: Input is out of the domain.";
  const char* const triangularFile = "triangular.h";
  const char* const arcCosineError = "AcosRad: Input is out of the domain.";
  const char* const triangularFile2 = "triangular.h";
  const char* const cosineRangeError = "NW4R:Failed assertion x <= 1.f && x >= -1.f";
}

#define VEC3_DTOR_INLINE
#include "geo/obj/SphereTest.hpp"

#include "geo/obj/ObjFireSnake.hpp"

extern "C" {
extern const char lbl_1_data_2C48[]; // "NW4R:Failed assertion x <= 1.f && x >= -1.f"
extern const char lbl_1_data_2C74[]; // "triangular.h"
extern const char lbl_1_data_2C84[]; // "AcosRad: Input is out of the domain."
extern const char lbl_1_data_2CAC[]; // "triangular.h"
void Panic(const char* file, int line, const char* format, ...);
f64 acos(f64 x);
/// Turns `v` around the vertical axis, angle in radians.
void rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(const EGG::Vector3f& v, EGG::Vector3f& out, f32 angle);
}

static inline f32 acosRad(f32 x) {
  bool isValid = x <= 1.0f && x >= -1.0f;
  if (!isValid) {
    VWarning(lbl_1_data_2CAC, 0xf2, lbl_1_data_2C84);
  }
  bool isValidAssert = x <= 1.0f && x >= -1.0f;
  if (!isValidAssert) {
    Panic(lbl_1_data_2C74, 0xf3, lbl_1_data_2C48);
  }
  return (f32)acos(x);
}

static inline f32 toRadians(f32 angle) {
  angle *= 0.017453292f;
  return angle;
}

static inline void copy(EGG::Vector3f& to, const EGG::Vector3f& from) {
  to.x = from.x;
  to.y = from.y;
  to.z = from.z;
}

f32 ObjFireSnake::sGravity = 3.0f;
f32 ObjFireSnake::sSpiralRadius = 200.0f;
f32 ObjFireSnake::sSpiralSpeed = 50.0f;
f32 ObjFireSnake::sBounceSpeedXZ = 20.0f;
f32 ObjFireSnake::sBounceSpeedY = 60.0f;
f32 ObjFireSnake::sMaxDistance = 1000.0f;
u32 ObjFireSnake::sRestDuration = 30;
f32 ObjFireSnake::sAnimationRate = 1.0f;
f32 ObjFireSnake::sRadius = 130.0f;

StatePtmfTrigger<ObjFireSnake>::Entry ObjFireSnake::sStates[6] = {
    {STATE_HIDDEN, &ObjFireSnake::enterHidden, &ObjFireSnake::calcHidden},
    {STATE_FALL, &ObjFireSnake::enterFall, &ObjFireSnake::calcFall},
    {STATE_HIGH_BOUNCE, &ObjFireSnake::enterHighBounce, &ObjFireSnake::calcHighBounce},
    {STATE_REST, &ObjFireSnake::enterRest, &ObjFireSnake::calcRest},
    {STATE_BOUNCE, &ObjFireSnake::enterBounce, &ObjFireSnake::calcBounce},
    {STATE_BROKEN, &ObjFireSnake::enterBroken, &ObjFireSnake::calcBroken},
};

FireSnakeBall::FireSnakeBall(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x83\x58\x83\x6c\x81\x5b\x83\x4e\x8e\x71\x8b\x9f") {
  mEffect = new EGG::Effect("rk_fireSnake", 0);
}

void FireSnakeBall::onStart() {
  1.0f; // left over from a header function
  startAnimation();
  getAnm(this, ANM_TYPE_TEX_SRT)->setUpdateRate(2.5f);
  setVisible(false);
}

void FireSnakeBall::startAnimation() { mModel->getAnmDirector()->play(0, 0.0f, 1.0f); }

void FireSnakeBall::setVisible(bool isVisible) { Object::setVisible(isVisible); }

void FireSnakeBall::update() {}

void FireSnakeBall::updateEffect(const EGG::Vector3f& position) {
  if (mEffect->isAlive()) {
    mEffect->setPos(position);
    mEffect->calc();
  }
}

void FireSnakeBall::startEffect() {
  mEffect->create();
  mEffect->setScale(mScale.x);
}

void FireSnakeBall::stopEffect() { mEffect->fade(); }

inline void FireSnakeBall::setSize(f32 scale) { setScale(scale); }

ObjFireSnake::ObjFireSnake(const System::MapdataGeoObj& gobj, const char* debugName)
    : MapObjProjectile(gobj, debugName), mShotPoint(gobj.getSetting(0)), mMaxAge(gobj.getSetting(1)) {
  if (MapObjManager::spInstance->getManagedObjectCount() != 0) {
    registerManagedObject();
  }
  initStates(this, sStates);
  const System::MapdataGeoObj::SData* data = gobj.getData();
  f32 z = data->translation.z;
  f32 y = data->translation.y;
  f32 x = data->translation.x;
  mTarget.x = x;
  mTarget.y = y;
  mTarget.z = z;
  mEffect = new EGG::Effect("rk_fireSnake", 0);
  for (int i = 0; i < BALL_COUNT; i++) {
    mBalls[i] = new FireSnakeBall(gobj);
    mBalls[i]->init();
    f32 scaleY = mScale.y;
    mBalls[i]->setSize((0.75f - 0.25f * i) * scaleY);
  }
  mEye = new FireSnakeEye(gobj);
  mEye->init();
  for (int i = 0; i < TRAIL_LENGTH; i++) {
    mTrail[i].makeIdentity();
  }
}

ObjFireSnake::~ObjFireSnake() {}

void ObjFireSnake::onStart() {
  mNextState = STATE_HIDDEN;
  enterHidden();
  mStart = lbl_802A4100;
  copy(mStartForward, getColumn__5FieldFRCQ23EGG9Matrix34fi(getTransform(), 2));
  copy(mStartRight, getColumn__5FieldFRCQ23EGG9Matrix34fi(getTransform(), 0));
  copy(mBounceDirection, mStartRight);
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  f32 rate = sAnimationRate;
  getAnm(this, ANM_TYPE_TEX_SRT)->setUpdateRate(rate);
  linkSound(0);
}

void ObjFireSnake::update() {
  calcState();
  u16 state = mCurrentState;
  if (state >= STATE_HIGH_BOUNCE && state <= STATE_BOUNCE) {
    mAge++;
    if (mAge >= mMaxAge && state == STATE_REST) {
      mNextState = STATE_HIDDEN;
    }
  }
  bool isOffScreen = isHiddenOnAllScreens(this);
  state = mCurrentState;
  bool isShown = state >= STATE_FALL && state <= STATE_BOUNCE;
  bool isGone = state == STATE_HIDDEN || state == STATE_BROKEN;
  if (isShown && !isOffScreen) {
    mEffect->create();
  }
  if (isGone || isOffScreen) {
    mEffect->fade();
  }
  if (mEffect->isAlive()) {
    mEffect->setPos(mPosition);
    mEffect->calc();
  }
  if (isShown) {
    mEye->setVisible(true);
    mEye->setTransformAndPosition(getTransform());
  } else {
    mEye->setVisible(false);
  }
  calcBalls();
  if (mShotPoint == 11) {
    1.0f; // left over from a debug check
  }
}

KartReaction ObjFireSnake::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                       ObjectReaction objectReaction, EGG::Vector3f& push) {
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    if (mCurrentState != STATE_BROKEN) {
      fn_1_800C4(kart, false);
      mNextState = STATE_BROKEN;
    }
    break;
  case OBJECT_REACTION_5:
    if (mCurrentState != STATE_BROKEN) {
      fn_1_800C4(kart, false);
      mNextState = STATE_BROKEN;
    }
    break;
  }
  return kartReaction;
}

ItemReaction ObjFireSnake::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                           ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) {
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    if (mCurrentState != STATE_BROKEN) {
      mNextState = STATE_BROKEN;
    }
    break;
  case OBJECT_REACTION_4:
    if (mCurrentState != STATE_BROKEN) {
      mNextState = STATE_BROKEN;
    }
    break;
  case OBJECT_REACTION_5:
    if (mCurrentState != STATE_BROKEN) {
      mNextState = STATE_BROKEN;
    }
    break;
  case OBJECT_REACTION_6:
    if (mCurrentState != STATE_BROKEN) {
      mNextState = STATE_BROKEN;
    }
    break;
  }
  return itemReaction;
}

void ObjFireSnake::enterHidden() {
  if (getEntity()) {
    removeEntity();
  }
  setVisible(false);
  mEye->setVisible(false);
  copy(mPathPosition, mStart);
  setPosition(mStart);
}

void ObjFireSnake::calcHidden() {}

void ObjFireSnake::enterFall() {
  setVisible(true);
  mEye->setVisible(true);
  if (!getEntity()) {
    initEntity(0.0f);
  }
  startSoundLimited(0x256, 0.0f);
}

void ObjFireSnake::calcFall() {
  retainObjFireSnakeDiagnostics();
  f32 speedY = -sGravity * mStateFrames;
  f32 y = mPathPosition.y + speedY;
  if (y <= mTarget.y) {
    mNextState = STATE_HIGH_BOUNCE;
    setPosition(Vec3_add(Vec3_scale(mPathPosition, 0.5f), Vec3_scale(mTarget, 0.5f)));
  } else {
    mPathPosition.y = y;
    mPathPosition.x += mFallDirection.x * mFallSpeedXZ;
    mPathPosition.z += mFallDirection.z * mFallSpeedXZ;
    EGG::Vector2f slope(mFallSpeedXZ, speedY);
    slope.normalise2();
    f32 angle = acosRad(slope.x);
    EGG::Vector3f up = RKSystem_ey;
    rotateAroundAxis__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(mFallAxis, up, angle);
    f32 spin = sSpiralSpeed * mStateFrames;
    EGG::Vector3f offset = up;
    EGG::Vector3f axis(mFallDirection.x * mFallSpeedXZ, -speedY, mFallDirection.z * mFallSpeedXZ);
    axis.normalise2();
    rotateAroundAxis__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(axis, offset, toRadians(spin));
    s32 frame = mStateFrames - (u16)(0.9f * mFallDuration);
    f32 radius = sSpiralRadius;
    if (frame >= 0) {
      f32 rate = radius / (0.9f * mFallDuration);
      radius -= rate * frame;
    }
    setPosition(Vec3_add(mPathPosition, Vec3_scale(offset, radius)));
    if (mShotPoint == 11) {
      radius = 0.0f;
    }
  }
}

void ObjFireSnake::enterHighBounce() {
  copy(mPathPosition, mTarget);
  setPosition(mTarget);
  if (System::RaceManager::spInstance->random1->nextF32() >= 0.5f) {
    copy(mBounceDirection, mStartRight);
  } else {
    copy(mBounceDirection, VEC3_fromNeg(mStartRight));
  }
  mAge = 0;
}

static inline void add(EGG::Vector3f& to, const EGG::Vector3f& offset) {
  to.x += offset.x;
  to.y += offset.y;
  to.z += offset.z;
}

void ObjFireSnake::calcHighBounce() {
  f32 speedY = 1.6f * sBounceSpeedY - sGravity * mStateFrames;
  mPathPosition.x += mBounceDirection.x * sBounceSpeedXZ;
  mPathPosition.z += mBounceDirection.z * sBounceSpeedXZ;
  mPathPosition.y += speedY;
  Field::ColInfo colInfo;
  if (mStateFrames > 10) {
    f32 radius = sRadius;
    if (Field::CourseModel::spInstance->checkSphereFull(mPathPosition, VEC_INFINITY, 0x64ebdfff, &colInfo,
                                                        lbl_1_rodata_16FAC, radius, 0)) {
      add(mPathPosition, colInfo.tangentOff);
      mNextState = STATE_REST;
    }
  }
  setPosition(mPathPosition);
}

static inline f32 squaredDistance(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 x = a.x - b.x;
  f32 y = a.y - b.y;
  f32 z = a.z - b.z;
  return x * x + y * y + z * z;
}

void ObjFireSnake::enterRest() {
  if (squaredDistance(mPathPosition, mTarget) >= sMaxDistance * sMaxDistance) {
    copy(mBounceDirection, VEC3_sub(mTarget, mPathPosition));
    mBounceDirection.normalise2();
  } else {
    f32 angle = System::RaceManager::spInstance->random1->nextF32(90.0f) - 45.0f;
    if (System::RaceManager::spInstance->random1->nextF32() >= 0.5f) {
      angle += 180.0f;
    }
    rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(mStartRight, mBounceDirection, toRadians(angle));
  }
  startSoundLimited(0x257, 0.0f);
}

static EGG::Vector3f interpolateDirection(const EGG::Vector3f& from, const EGG::Vector3f& to,
                                          f32 ratio) NEVER_INLINE;

void ObjFireSnake::calcRest() {
  if (mStateFrames >= sRestDuration) {
    mNextState = STATE_BOUNCE;
  }
  EGG::Vector3f forward = interpolateDirection(getColumn__5FieldFRCQ23EGG9Matrix34fi(getTransform(), 2), mBounceDirection, 0.3f);
  forward.normalise2();
  setUpAndForward(RKSystem_ey, forward);
}

EGG::Vector3f interpolateDirection(const EGG::Vector3f& from, const EGG::Vector3f& to, f32 ratio) {
  EGG::Vector3f difference = VEC3_sub(to, from);
  EGG::Vector3f offset = Vec3_scale(difference, ratio);
  const EGG::Vector3f& result = Vec3_add(from, offset);
  return result;
}

void ObjFireSnake::enterBounce() {}

void ObjFireSnake::calcBounce() {
  f32 speedY = sBounceSpeedY - sGravity * mStateFrames;
  mPathPosition.x += mBounceDirection.x * sBounceSpeedXZ;
  mPathPosition.z += mBounceDirection.z * sBounceSpeedXZ;
  mPathPosition.y += speedY;
  Field::ColInfo colInfo;
  if (mStateFrames > 10) {
    f32 radius = sRadius;
    if (Field::CourseModel::spInstance->checkSphereFull(mPathPosition, VEC_INFINITY, 0x64ebdfff, &colInfo,
                                                        lbl_1_rodata_16FAC, radius, 0)) {
      add(mPathPosition, colInfo.tangentOff);
      mNextState = STATE_REST;
    }
  }
  setPosition(mPathPosition);
}

void ObjFireSnake::enterBroken() { mNextState = STATE_HIDDEN; }

void ObjFireSnake::calcBroken() {}

void ObjFireSnake::setStart(const EGG::Vector3f& position) {
  copy(mStart, position);
  copy(mFallDirection, VEC3_sub(mTarget, mStart));
  mFallDirection.y = 0.0f;
  mFallDirection.normalise2();
  f32 x = mStart.x - mTarget.x;
  f32 z = mStart.z - mTarget.z;
  mDistance = EGG::Mathf::sqrt(x * x + z * z);
  mHeight = mStart.y - mTarget.y;
  rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(mFallDirection, mFallAxis, 1.5707964f);
  mFallSpeedXZ = mDistance * checkedSqrt(sGravity / 2.0f / mHeight);
  mFallDuration = mDistance / mFallSpeedXZ;
}

static inline void copyMatrix(EGG::Matrix34f& to, const EGG::Matrix34f& from) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      to.mtx[i][j] = from.mtx[i][j];
    }
  }
}

void ObjFireSnake::calcBalls() {
  for (int i = TRAIL_LENGTH - 1; i > 0; i--) {
    int previous = i - 1;
    EGG::Matrix34f& to = mTrail[i];
    EGG::Matrix34f& from = mTrail[previous];
    copyMatrix(to, from);
  }
  copyMatrix(mTrail[0], getTransform());
  setColumn(mTrail[0], 3, mPosition);
  for (int i = 0; i < BALL_COUNT; i++) {
    int delay = i * BALL_DELAY + BALL_DELAY;
    if (mCurrentState == STATE_FALL && delay == mStateFrames) {
      mBalls[i]->setVisible(true);
      mBalls[i]->mIsActive = true;
      if (!mBalls[i]->getEntity()) {
        mBalls[i]->initEntity(0.0f);
      }
    }
    if (mCurrentState == STATE_HIDDEN && mStateFrames == 0) {
      if (mBalls[i]->getEntity()) {
        mBalls[i]->removeEntity();
      }
      mBalls[i]->setVisible(false);
      mBalls[i]->mIsActive = false;
    }
    if (!followsHead(delay)) {
      mBalls[i]->setMatrix(mTrail[delay]);
    } else {
      mBalls[i]->setMatrix(getTransform());
    }
  }
}

BoxColUnit* FireSnakeBall::getEntity() const { return mEntity; }

void FireSnakeBall::initEntity(f32 thickness) { registerEntity(getCollisionDiameter(), thickness); }

void FireSnakeBall::removeEntity() { Object::removeEntity(); }

static inline f32 getElement(const EGG::Matrix34f& mtx, int row, int column) { return mtx.mtx[row][column]; }

void FireSnakeBall::setMatrix(EGG::Matrix34f mtx) {
  mDirtyFlags |= DIRTY_MATRIX;
  mUsesRotation = false;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      mTransform.mtx[i][j] = getElement(mtx, i, j);
    }
  }
  mPosition.x = getElement(mtx, 0, 3);
  mPosition.y = getElement(mtx, 1, 3);
  mPosition.z = getElement(mtx, 2, 3);
}
