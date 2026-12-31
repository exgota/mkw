// Bone balls: three of them spread out in a row and fly away together, or one flies alone.
#pragma legacy_struct_alignment off
#define EGG_VECTOR3F_DESTRUCTOR
#include "egg/core/eggBuffer.hpp"
#include <egg/math/eggMath.hpp>

#include "field/CourseModel.hpp"
#include "geo/ObjectCollidable.hpp"
#include "geo/course/EggEffect.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "kart/KartObjectProxy.hpp"

extern "C" {
extern EGG::Vector3f VEC_INFINITY;
extern const EGG::Vector3f lbl_802A4148; // forward
extern u32* const lbl_1_rodata_16FAC;    // null
}

// Used here first: the tables of the classes stand in the reverse order of their first use.
static_assert(sizeof(EGG::TBuffer<EGG::Vector3f>) == 0xc);

/// Effect without flags.
class ObjEggEffect : public EGG::Effect {
public:
  ObjEggEffect(const char* name) : EGG::Effect(name, 0) {}
  ~ObjEggEffect() override {}
};

class HoneBall : public ObjectCollidable {
public:
  enum State { STATE_GROW, STATE_READY, STATE_FLY, STATE_DISAPPEAR, STATE_HIDDEN };

  explicit HoneBall(const System::MapdataGeoObj& gobj);
  ~HoneBall() override;

  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void onStart() override;
  void update() override;
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;

  void unused();
  void prepare(const EGG::Vector3f* forward, const EGG::Vector3f* origin, f32 frames);
  void setReady();
  void launch(int mode, const EGG::Vector3f& direction) NEVER_INLINE;
  void remove();
  void updateDirection();
  void updateGrow();
  void updateReady();
  void updateFly();
  void updateDisappear();
  void move();
  void checkGround() NEVER_INLINE;
  void disappear();
  void hide();

  State mState;                  // 0xb0
  EGG::Vector3f mVelocity;       // 0xb4
  f32 mSize;                     // 0xc0
  f32 mSpeed;                    // 0xc4
  s32 mLifetime;                 // 0xc8
  f32 mAngle;                    // 0xcc
  f32 mRollSpeed;                // 0xd0
  EGG::Matrix34f mLaunchMatrix;  // 0xd4
  const EGG::Vector3f* mForward; // 0x104
  const EGG::Vector3f* mOrigin;  // 0x108
  bool mIsGrown;                 // 0x10c
  f32 mGrowFrames;               // 0x110
  EGG::Effect* mEffect;          // 0x114
  EGG::Effect* mPreviewEffect;   // 0x118
  Kart::KartObjectProxy* mOwner; // 0x11c
  bool mCanShake;                // 0x120
  bool mIsRemoved;               // 0x121
  int mMode;                     // 0x124
};
static_assert(sizeof(HoneBall) == 0x128);

/// The balls that are thrown together.
class HoneBallGroup : public ObjectCollidable {
public:
  explicit HoneBallGroup(const System::MapdataGeoObj& gobj);
  ~HoneBallGroup() override;

  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadModels() override {}
  void loadAnimations() override {}
  void loadCollision() override {}
  void loadClipInfo() override {}
  void onStart() override;
  void update() override;

  void unused();
  void prepare(int mode, const EGG::Vector3f* forward, const EGG::Vector3f* origin, f32 frames);
  void spread(f32 frames);
  void launch() NEVER_INLINE;
  void remove();
  void checkObject(Object* other);
  void setOwner(Kart::KartObjectProxy* owner);
  void addBall(int i, HoneBall* ball);
  void setBallPosition(int i, const EGG::Vector3f& position);

  int mMode;                            // 0xb0, 0 for all balls, 1 for one
  int mCount;                           // 0xb4
  int mState;                           // 0xb8
  const EGG::Vector3f* mOrigin;         // 0xbc
  const EGG::Vector3f* mForward;        // 0xc0
  EGG::TBuffer<EGG::Vector3f> mOffsets; // 0xc4
  s32 mSpreadFrame;                     // 0xd0
  bool mIsSpreading;                    // 0xd4
  f32 mSpreadFrames;                    // 0xd8
  EGG::TBuffer<HoneBall*> mBalls;       // 0xdc
  u32 _e8[2];
};
static_assert(sizeof(HoneBallGroup) == 0xf0);

class ObjHoneBall : public ObjectCollidable {
public:
  explicit ObjHoneBall(const System::MapdataGeoObj& gobj);
  ~ObjHoneBall() override;

  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadModels() override {}
  void loadAnimations() override {}
  void loadCollision() override {}
  void loadClipInfo() override {}
  void onStart() override;
  void update() override;

  void prepare(int mode, const EGG::Vector3f* forward, const EGG::Vector3f* origin, f32 frames);
  void spread(f32 frames);
  void launch();
  void remove();
  void setOwner(Kart::KartObjectProxy* owner);
  void addGroup(int i, HoneBallGroup* group);

  enum { TARGET_OBJECT_ID = 0xdb };

  static ObjHoneBall* spInstance;

  s32 mState;                           // 0xb0
  EGG::TBuffer<HoneBallGroup*> mGroups; // 0xb4
  s32 mCurrent;                         // 0xc0
  s32 mLaunched;                        // 0xc4
  EGG::TBuffer<Object*> mTargets;       // 0xc8
  s32 mTargetCount;                     // 0xd4
};
static_assert(sizeof(ObjHoneBall) == 0xd8);

namespace EGG {
template <> inline void TBuffer<Vector3f>::errRangeOver() {}
template <> inline void TBuffer<HoneBall*>::errRangeOver() {}
template <> inline void TBuffer<HoneBallGroup*>::errRangeOver() {}
template <> inline void TBuffer<Object*>::errRangeOver() {}
} // namespace EGG

static f32 sBallGravity = 5.0f;
static f32 sBounce = 0.98f;
static f32 sSpreadSpeed = 30.0f;
static f32 sSingleSpeed = 180.0f;
static f32 sUpwardSpeed = 40.0f;
static int sLifetime = 150;
static f32 sRollSpeed = 5.0f;
static int sBallCount = 3;
static f32 sMinAngle = -40.0f;
static f32 sMaxAngle = 40.0f;
static f32 sBallDistance = 420.0f;
static f32 sHitDistance = 490.0f;
static int sGroupCount = 2;

HoneBall::HoneBall(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, "MapObjHoneBall") {
  mEffect = new ObjEggEffect("rk_honeBall");
  mPreviewEffect = new ObjEggEffect("rk_honeBallPre");
  mOwner = nullptr;
}

HoneBall::~HoneBall() {}

void HoneBall::onStart() {
  mState = STATE_HIDDEN;
  setVisible(false);
  mAngle = 0.0f;
  mRollSpeed = 0.0f;
  linkSound(0);
  mForward = nullptr;
}

void HoneBall::unused() {}

// Also inlined into HoneBallGroup::prepare().
#pragma push
#pragma inline_max_auto_size(2000)
void HoneBall::prepare(const EGG::Vector3f* forward, const EGG::Vector3f* origin, f32 frames) {
  mIsRemoved = false;
  mOrigin = origin;
  setPosition(*origin);
  mForward = forward;
  EGG::Vector3f dir = *forward;
  dir.y = 0.0f;
  if (dir.normalise() == 0.0f) {
    dir = lbl_802A4148;
  }
  setUpAndForward(RKSystem_ey, dir);
  setVisible(true);
  mSize = 0.01f;
  mModel->setScale(mSize);
  mState = STATE_GROW;
  mGrowFrames = frames;
  mIsGrown = false;
  enableCollision();
}
#pragma pop

void HoneBall::setReady() {
  if (!mIsRemoved) {
    mState = STATE_READY;
  }
}

void HoneBall::launch(int mode, const EGG::Vector3f& direction) {
  if (mIsRemoved) {
    return;
  }
  mState = STATE_FLY;
  mCanShake = true;
  mMode = mode;
  if (mode == 0) {
    mSpeed = sSpreadSpeed;
    mVelocity = Vec3_scale(direction, mSpeed);
  } else {
    mSpeed = sSingleSpeed;
    mVelocity = Vec3_scale(direction, mSpeed);
  }
  mVelocity.y = sUpwardSpeed;
  mLifetime = sLifetime;
  EGG::Vector3f horizontal = direction;
  horizontal.y = 0.0f;
  horizontal.normalise();
  setUpAndForward(RKSystem_ey, horizontal);
  mAngle = 0.0f;
  mRollSpeed = sRollSpeed;
  updateMatrix();
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 4; ++j) mLaunchMatrix(i,j) = mTransform(i,j);
}

void HoneBall::remove() {
  mState = STATE_DISAPPEAR;
  disableCollision();
  setVisible(false);
  mIsRemoved = true;
}


void HoneBall::update() {
  switch (mState) {
  case STATE_GROW: updateGrow(); break;
  case STATE_READY: updateReady(); break;
  case STATE_FLY:
    updateFly();
    holdSoundLimited(0x321, 0.0f);
    break;
  case STATE_DISAPPEAR: updateDisappear(); break;
  }
  if (mState == STATE_HIDDEN || mState == STATE_GROW || mIsRemoved) {
    mEffect->followFade();
  } else {
    mEffect->create();
    mEffect->setPos(mPosition);
    mEffect->calc();
  }
  if (mState == STATE_GROW) {
    mPreviewEffect->create();
    updateMatrix();
    mPreviewEffect->setMtx(&mTransform);
    mPreviewEffect->calc();
  } else {
    mPreviewEffect->followFade();
    updateMatrix();
    mPreviewEffect->setMtx(&mTransform);
    mPreviewEffect->calc();
  }
}

void HoneBall::updateDirection() {
  EGG::Vector3f direction = *mForward;
  direction.y = 0.0f;
  if (direction.normalise() == 0.0f) {
    direction = lbl_802A4148;
  }
  setUpAndForward(RKSystem_ey, direction);
}

void HoneBall::updateGrow() {
  setPosition(*mOrigin);
  mSize += 1.0f / mGrowFrames;
  if (mSize > 1.0f) {
    mSize = 1.0f;
    mIsGrown = true;
  }
  mModel->setScale(mSize);
  updateDirection();
  holdSoundLimited(0x31f, 0.0f);
}

void HoneBall::updateReady() {
  updateDirection();
  holdSoundLimited(0x31f, 0.0f);
}

void HoneBall::updateFly() {
  move();
  if (--mLifetime == 0) {
    disappear();
  }
}

void HoneBall::updateDisappear() {
  move();
  mState = STATE_HIDDEN;
}

void HoneBall::move() {
  mVelocity.y -= sBallGravity;
  setPosition(Vec3_add(mPosition, mVelocity));
  checkGround();
}

static inline f32 pi() { return 3.1415927f; }
void HoneBall::checkGround() {
  Field::ColInfo info;
  float radius = 50.0f;
  float height = -90.0f;
  EGG::Vector3f offset(0.0f, height, 0.0f);
  EGG::Vector3f center = Vec3_add(mPosition, offset);
  if (Field::CourseModel::spInstance->checkSphereFull(center, VEC_INFINITY, 0x20e80fff,
                                                      &info, lbl_1_rodata_16FAC, radius, 0)) {
    mVelocity.y *= -sBounce;
    mRollSpeed += 1.0f;
    360.0f;
    280.0f;
    f32 maxSpeed = 360.0f * mSpeed / (280.0f * mScale.x * pi());
    if (mRollSpeed > maxSpeed) {
      mRollSpeed = maxSpeed;
    }
    setPosition(Vec3_add(mPosition, info.tangentOff));
  }
}

void HoneBall::disappear() {
  mState = STATE_DISAPPEAR;
  disableCollision();
  setVisible(false);
}
void HoneBall::hide() { mState = STATE_HIDDEN; }

KartReaction HoneBall::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                                   EGG::Vector3f&) {
  if (kart->getPlayerIdx() == mOwner->getPlayerIdx()) {
    return KART_REACTION_NONE;
  }
  if (objectReaction == OBJECT_REACTION_3 || objectReaction == OBJECT_REACTION_5) {
    remove();
    if (mCanShake) {
      fn_1_800C4(kart, false);
      mCanShake = false;
    }
  }
  return kartReaction;
}

inline void HoneBallGroup::addBall(int i, HoneBall* ball) {
  mBalls(i) = ball;
  mBalls(i)->init();
}

HoneBallGroup::HoneBallGroup(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, "MapObjHoneBallGroup") {
  mBalls.allocate(sBallCount, 0);
  mOffsets.allocate(sBallCount, 0);
  for (int i = 0; i < sBallCount; ++i) {
    HoneBall* ball = new HoneBall(gobj);
    addBall(i, ball);
  }
}

HoneBallGroup::~HoneBallGroup() {}

void HoneBallGroup::onStart() { mState = 3; }
void HoneBallGroup::unused() {}

inline void HoneBallGroup::setBallPosition(int i, const EGG::Vector3f& position) {
  mBalls(i)->setPosition(position);
}

void HoneBallGroup::update() {
  switch (mState) {
  case 0:
    for (int i = 0; i < mCount; ++i) {
      HoneBall* ball = mBalls(i);
      const EGG::Vector3f& pos = *mOrigin;
      ball->setPosition(pos.x, pos.y, pos.z);
    }
    break;
  case 1: {
    ++mSpreadFrame;
    EGG::Vector3f side = VEC3_fromCross(*mForward, RKSystem_ey);
    side.normalise();
    EGG::Vector3f position = Vec3_scale(side, sBallDistance * (mCount - 1) / 2.0f);
    EGG::Vector3f offset;
    for (int i = 0; i < mCount; ++i) {
      if (i) {
        EGG::Vector3f step = Vec3_scale(side, sBallDistance);
        position.x -= step.x;
        position.y -= step.y;
        position.z -= step.z;
      }
      mOffsets(i) = position;
    }
    for (int i = 0; i < mCount; ++i) {
      if (mSpreadFrame < mSpreadFrames) {
        offset = Vec3_scale(mOffsets(i), mSpreadFrame / mSpreadFrames);
        mIsSpreading = true;
      } else {
        offset = mOffsets(i);
      }
      setBallPosition(i, Vec3_add(*mOrigin, offset));
    }
    break;
  }
  }
}



void HoneBallGroup::prepare(int mode, const EGG::Vector3f* forward, const EGG::Vector3f* origin, f32 frames) {
  mMode = mode;
  mForward = forward;
  mOrigin = origin;
  if (mode == 1) mCount = 1;
  else mCount = sBallCount;
  for (int i = 0; i < mCount; ++i) {
    mBalls(i)->prepare(mForward, origin, frames);
  }
  mState = 0;
}

void HoneBallGroup::spread(f32 frames) {
  for (int i = 0; i < mCount; i++) {
    mBalls(i)->setReady();
  }
  mState = 1;
  mSpreadFrame = 0;
  mSpreadFrames = frames;
  mIsSpreading = false;
}

static inline f32 launchRadians() { return 0.017453292f; }
void HoneBallGroup::launch() {
  for (int i = 0; i < mCount; ++i) {
    EGG::Matrix34f rotation;
    EGG::Vector3f forward = *mForward;
    forward.y = 0.0f;
    forward.normalise();
    f32 angle = mMode == 0 ?
        sMinAngle + i * ((sMaxAngle - sMinAngle) / (mCount - 1)) : 0.0f;
    rotation.makeIdentity();
    rotation.setAxisRotation(RKSystem_ey, angle * launchRadians());
    EGG::Vector3f direction;
    PSMTXMultVec(rotation.mtx, (Vec*)&forward, (Vec*)&direction);
    mBalls(i)->launch(mMode, direction);
  }
  mState = 2;
}

void HoneBallGroup::remove() {
  for (int i = 0; i < mCount; ++i) {
    mBalls(i)->remove();
  }
  mState = 3;
}

static inline bool isNan(f32 value) { return __fpclassifyf(value) == 1; }
static inline bool invalidXY(const EGG::Vector3f& v) { return isNan(v.x) || isNan(v.y); }
static inline bool invalidVector(const EGG::Vector3f& v) {
  return invalidXY(v) || isNan(v.z);
}

void HoneBallGroup::checkObject(Object* other) {
  for (int i = 0; i < mCount; ++i) {
    EGG::Vector3f dir = VEC3_sub(mBalls(i)->mPosition, other->mPosition);
    bool invalid = invalidVector(dir);
    if (!invalid && EGG::Math<float>::sqrt(dir.squaredLength()) < sHitDistance)
      mBalls(i)->remove();
  }
}

void HoneBallGroup::setOwner(Kart::KartObjectProxy* owner) {
  for (int i = 0; i < sBallCount; ++i) {
    mBalls(i)->mOwner = owner;
  }
}

ObjHoneBall* ObjHoneBall::spInstance;

inline void ObjHoneBall::addGroup(int i, HoneBallGroup* group) {
  mGroups(i) = group;
  mGroups(i)->init();
}

ObjHoneBall::ObjHoneBall(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, "Manager") {
  mGroups.allocate(sGroupCount, 0);
  for (int i = 0; i < sGroupCount; i++) {
    HoneBallGroup* group = new HoneBallGroup(gobj);
    addGroup(i, group);
  }
  spInstance = this;
  mState = 3;
  mTargetCount = 0;
  for (int i = 0; i < MapObjManager::spInstance->mAll.mCount; ++i) {
    if (MapObjManager::spInstance->mAll.mObjects[i]->getId() == TARGET_OBJECT_ID) {
      ++mTargetCount;
    }
  }
  mTargets.allocate(mTargetCount, 0);
  int index = 0;
  for (int i = 0; i < MapObjManager::spInstance->mAll.mCount; ++i) {
    Object* object = MapObjManager::spInstance->mAll.mObjects[i];
    if (object->getId() == TARGET_OBJECT_ID) {
      mTargets(index++) = object;
    }
  }
}

ObjHoneBall::~ObjHoneBall() { spInstance = nullptr; }

void ObjHoneBall::onStart() {
  mCurrent = 0;
  mLaunched = 0;
  loadSound();
  linkSound(0);
}

void ObjHoneBall::update() {
  for (int i = 0; i < mTargetCount; ++i) {
    mGroups(mLaunched)->checkObject(mTargets(i));
  }
}

void ObjHoneBall::prepare(int mode, const EGG::Vector3f* forward, const EGG::Vector3f* origin, f32 frames) {
  mGroups(mCurrent)->prepare(mode, forward, origin, frames);
}

void ObjHoneBall::spread(f32 frames) {
  mGroups(mCurrent)->spread(frames);
}

void ObjHoneBall::launch() {
  mGroups(mCurrent)->launch();
  mLaunched = mCurrent;
  if (++mCurrent == sGroupCount) {
    mCurrent = 0;
  }
}

void ObjHoneBall::remove() {
  mGroups(mCurrent)->remove();
  if (++mCurrent == sGroupCount) {
    mCurrent = 0;
  }
}

void ObjHoneBall::setOwner(Kart::KartObjectProxy* kart) {
  for (int i = 0; i < sGroupCount; ++i) {
    mGroups(i)->setOwner(kart);
  }
}

inline EGG::Vector3f::~Vector3f() {}
