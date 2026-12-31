#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/SphereTest.hpp"
#include "util/Random.hpp"

using EGG::Vector3f;
using EGG::Matrix34f;

extern "C" {
extern const Vector3f RKSystem_ex, lbl_802A4148;
Util::Random* Object_getRaceinfoRandom();
}

struct ItemVelocityView {
  u8 _00[0x50];
  Vector3f velocity;
};

struct EffectsWaterView {
  u8 _00[0x20];
  f32 waterHeight;
};

static inline float radians(float value) { value *= 0.017453292f; return value; }
static inline float radiansPerDegree() { return 0.017453292f; }
static inline float randomSpin() { return Object_getRaceinfoRandom()->nextU32(12) * radiansPerDegree(); }
static inline float signedDegrees(float angle, const Vector3f& push) {
  float degrees = angle > 0.0f ? angle : -angle;
  degrees *= 57.295776f;
  if (push.x >= 0.0f) degrees = -degrees;
  return degrees;
}
static inline float launchAngle(const Vector3f& direction, const Vector3f& axis) {
  float dot = direction.dot(axis);
  Vector3f cross = VEC3_fromCross(direction, axis);
  return EGG::Mathf::atan2(EGG::Mathf::sqrt(cross.squaredLength()), dot);
}

class ObjBoble : public ObjectCollidable {
public:
  explicit ObjBoble(const System::MapdataGeoObj& gobj);

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return 1; }
  virtual int getAnimationCount() { return 1; }
  void loadAnimations() override {
    const char* names[] = {"boble\0\0"};
    AnmType types[] = {ANM_TYPE_TEX_SRT};
    u8 blends[] = {0};
    linkAnimations(names, types, 1, blends);
  }
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction reaction,
                           ObjectReaction hit, Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction reaction,
                               ObjectReaction hit, Vector3f& push) override;

  void unusedEmpty();
  void followPathInline() {
    mRail->calc();
    setPosition(mRail->getCurPos());
    updateOrientation();
  }
  void followPath();
  void updateLaunched();
  void updateOrientation();
  void launch(const Vector3f& push, const Vector3f& speed);

  void setInitialScale();

  static Vector3f lerpVec3(const Vector3f& from, const Vector3f& to, float fraction) NEVER_INLINE;

  int mState;
  Vector3f mForward;
  int mTimer;
  bool mReady;
  Vector3f mVelocity;
  bool mBelowWater;
  bool mShake;
  EGG::Effect* mEffect;
  Vector3f mSpin;
  Vector3f mAngles;
  Matrix34f mRotation;
};

static_assert(sizeof(ObjBoble) == 0x124);

static const float sDefaultRate[] = {1.0f};
extern const int initialScale = 1;

inline void ObjBoble::setInitialScale() {
  int scale = initialScale;
  mDirtyFlags |= Object::DIRTY_SCALE;
  mScale.set(scale, scale, scale);
}

ObjBoble::ObjBoble(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, nullptr) {
  mEffect = new EGG::Effect("rk_boble", 0);
}

void ObjBoble::onStart() {
  mRail->init(0.0f, 0);
  mForward = mRail->getCurTangentDir();
  mModel->getAnmDirector()->play(0, 0.0f, sDefaultRate[0]);
  mRail->enablePerPointVelocities();
  setInitialScale();
  linkSound(0);
  mShake = true;
}

void ObjBoble::unusedEmpty() {}

void ObjBoble::update() {
  switch (mState) {
  case 0:
    mRail->calc();
    setPosition(mRail->getCurPos());
    updateOrientation();
    break;
  case 1:
    updateLaunched();
    break;
  }
  float water = ((EffectsWaterView*)sInstance__Q27Effects3Mgr)->waterHeight;
  if (mPosition.y >= water) {
    holdSoundLimited(0x1df, 0.0f);
    if (mBelowWater) {
      startNewSoundLimited(0x1de, 0.0f);
      mBelowWater = false;
    }
  } else {
    mBelowWater = true;
  }
  if (!isHiddenOnAllScreens(this)) {
    mEffect->create();
    updateMatrix();
    mEffect->setMtx(&mTransform);
    mEffect->setScale(mScale);
    mEffect->calc();
  }
}

void ObjBoble::followPath() { followPathInline(); }

void ObjBoble::updateLaunched() {
  mRail->calc();
  mVelocity.y -= 2.0f;
  setPosition(Vec3_add(mPosition, mVelocity));
  if (--mTimer == 0) mReady = true;
  mAngles.x += mSpin.x;
  mAngles.y += mSpin.y;
  mAngles.z += mSpin.z;
  Matrix34f spin __attribute__((aligned(8))), transform __attribute__((aligned(8)));
  spin.makeR(mAngles);
  mRotation.multiplyTo(spin, transform);
  transform.mtx[0][3] = mPosition.x;
  transform.mtx[1][3] = mPosition.y;
  transform.mtx[2][3] = mPosition.z;
  setTransformAndPosition(transform);
  if (mReady && mRail->getCurPoint().settings[1] == 1) {
    mState = 0;
    mShake = true;
  }
}

void ObjBoble::updateOrientation() {
  Vector3f tangent = mRail->getCurTangentDir();
  mForward = lerpVec3(mForward, tangent, 0.2f);
  mForward.normalise();
  Vector3f right = VEC3_fromCross(mForward, RKSystem_ex);
  if (right.normalise() == 0.0f) {
    right = VEC3_fromCross(mForward, lbl_802A4148);
    right.normalise();
  }
  Vector3f up = VEC3_fromCross(right, mForward);
  setUpAndForward(up, mForward);
}

Vector3f ObjBoble::lerpVec3(const Vector3f& from, const Vector3f& to, float fraction) {
  Vector3f delta = VEC3_sub(to, from);
  Vector3f step = Vec3_scale(delta, fraction);
  const Vector3f& result = Vec3_add(from, step);
  return result;
}

KartReaction ObjBoble::onCollision(Kart::KartObjectProxy* kart, KartReaction reaction,
                                   ObjectReaction hit, Vector3f& push) {
  if (hit == 3 || hit == 5) {
    launch(push, *playerPointers_getSpeed(kart));
    if (mShake) {
      fn_1_800C4(kart, false);
      mShake = false;
    }
  }
  return reaction;
}

ItemReaction ObjBoble::onItemCollision(Item::ItemObj* item, ItemReaction reaction,
                                       ObjectReaction hit, Vector3f& push) {
  if (!item) return reaction;
  if (hit == 3) launch(push, ((ItemVelocityView*)item)->velocity);
  return reaction;
}

void ObjBoble::launch(const Vector3f& push, const Vector3f& speed) {
  mState = 1;
  mTimer = 180;
  Vector3f axis(0.0f, 0.0f, sDefaultRate[0]);
  Vector3f direction = Vec3_add(VEC3_fromNeg(push), speed);
  Vector3f angles;
  direction.y = 0.0f;
  direction.normalise();
  Matrix34f yaw, pitch, rotation;
  float magnitude;
  float angle = launchAngle(direction, axis);
  float degrees = signedDegrees(angle, push);
  float yawAngle = -90.0f + degrees + Object_getRaceinfoRandom()->nextF32(180.0f);
  angles.set(0.0f, radians(yawAngle), 0.0f);
  yaw.makeR(angles);
  float pitchAngle = -(30.0f + Object_getRaceinfoRandom()->nextF32(30.0f));
  angles.set(radians(pitchAngle), 0.0f, 0.0f);
  pitch.makeR(angles);
  yaw.multiplyTo(pitch, rotation);
  float incoming = EGG::Math<float>::sqrt(speed.squaredLength());
  float sum = EGG::Math<float>::sqrt(push.squaredLength());
  sum += incoming;
  if (sum < 30.0f) magnitude = 30.0f;
  else if (sum < 100.0f) magnitude = 50.0f;
  else magnitude = 100.0f;
  mVelocity = Vec3_scale(rotation.multVector(axis), magnitude);
  mSpin = Vec3_add(Vector3f(-0.10471976f, -0.10471976f, -0.10471976f),
                   Vector3f(randomSpin(), randomSpin(), randomSpin()));
  switch (Object_getRaceinfoRandom()->nextU32(3)) {
  case 0: mSpin.x = 0.0f; break;
  case 1: mSpin.y = 0.0f; break;
  case 2: mSpin.z = 0.0f; break;
  }
  mAngles.set(0.0f, 0.0f, 0.0f);
  updateMatrix();
  for (int i = 0; i < 3; ++i)
    for (int j = 0; j < 4; ++j) mRotation.mtx[i][j] = mTransform.mtx[i][j];
}
