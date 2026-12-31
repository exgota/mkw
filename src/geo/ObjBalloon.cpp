// Balloons and airships that follow a route and bob up and down.

#include "geo/obj/ObjectUtil.hpp"
#include "model/ShadowModelDirector.hpp"

#include <float.h>

extern "C" {
int strcmp(const char* a, const char* b);
/// Turns a vector around the vertical axis, angle in radians.
void rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(const EGG::Vector3f& v, EGG::Vector3f& result, f32 angle);
}

class ObjBalloon : public ObjectCollidable {
public:
  enum Kind { KIND_MASH_BALLOON, KIND_HEYHO_SHIP, KIND_SKYSHIP, KIND_CASTLE_BALLOON };

  explicit ObjBalloon(const System::MapdataGeoObj& gobj);
  ~ObjBalloon() override;

  void onStart() override;
  void drawDebug() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE | PROPERTY_DEBUG_DRAW; }
  void updateShadow() override;
  s32 getShadowListIdx() override { return 1; }

  f32 mBobHeight;     // 0xb0
  s32 mKind;          // 0xb4
  EGG::Vector3f mUp;  // 0xb8, follows the direction of the route
  f32 mTurnRate;      // 0xc4
  f32 mBobPeriod;     // 0xc8, frames
  s32 mFrame;         // 0xcc
  f32 mShadowY;       // 0xd0
};
static_assert(sizeof(ObjBalloon) == 0xd4);

static nw4r::math::VEC3 interpolateBalloonUp(f32 rate, const EGG::Vector3f& from, const EGG::Vector3f& to) NEVER_INLINE;
static inline bool isTooShort(const EGG::Vector3f& v) { return v.squaredLength() <= FLT_EPSILON; }

ObjBalloon::ObjBalloon(const System::MapdataGeoObj& gobj) 
    : ObjectCollidable(gobj, MapObjManager::spInstance->mObjFlow->getParameter(gobj.getId())->data.Name),
      mBobHeight(gobj.getSetting(1)) {
  0.0f; // left over from a header function
  if (strcmp(getName(), "MashBalloonGC") == 0) {
    mKind = KIND_MASH_BALLOON;
  } else if (strcmp(getName(), "HeyhoShipGBA") == 0) {
    mKind = KIND_HEYHO_SHIP;
  } else if (strcmp(getName(), "skyship") == 0) {
    mKind = KIND_SKYSHIP;
  } else if (strcmp(getName(), "castleballoon1") == 0) {
    mKind = KIND_CASTLE_BALLOON;
  }
}

ObjBalloon::~ObjBalloon() {}

void ObjBalloon::onStart() {
  mRail->init(0, 0.0f);
  mRail->enablePerPointVelocities();
  setPosition(mRail->mCurPos);
  mUp = mRail->mCurTangentDir;
  if (mKind == KIND_HEYHO_SHIP) {
    EGG::Vector3f turned;
    rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(mUp, turned, 1.5707964f);
    mUp = turned;
  }
  mTurnRate = 0.01f;
  mFrame = 0;
  mShadowY = 0.0f;
  switch (mKind) {
  case KIND_MASH_BALLOON:
    mBobPeriod = 900.0f;
    break;
  case KIND_HEYHO_SHIP:
    mBobPeriod = 100.0f;
    break;
  case KIND_SKYSHIP:
    mBobPeriod = 900.0f;
    break;
  case KIND_CASTLE_BALLOON:
    mBobPeriod = 500.0f;
    break;
  }
  if (mKind == KIND_HEYHO_SHIP || mKind == KIND_SKYSHIP) {
    linkSound(0);
  }
}

void ObjBalloon::drawDebug() {}

void ObjBalloon::update() {
  mRail->calc();
  if (mKind != KIND_CASTLE_BALLOON) {
    EGG::Vector3f direction = mRail->mCurTangentDir;
    if (mKind == KIND_HEYHO_SHIP) {
      EGG::Vector3f turned;
      rotateAroundY__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(direction, turned, 1.5707964f);
      direction = turned;
    }
    if (__fabsf(direction.y) > 0.1f) {
      direction.y = 0.01f;
    }
    assign(mUp, interpolateBalloonUp(mTurnRate, mUp, direction));
    if (isTooShort(mUp)) {
      mUp.set(0.0f, 0.0f, 1.0f);
    } else {
      mUp.normalise2();
    }
    setUpVector(mUp);
  }

  setPosition(mRail->mCurPos);
  addPositionY(mBobHeight * sinDeg(360.0f * mFrame / mBobPeriod));
  mFrame++;
  if (mKind == KIND_SKYSHIP) {
    holdSoundLimited(0x289, 0.0f);
  }
}

static nw4r::math::VEC3 interpolateBalloonUp(f32 rate, const EGG::Vector3f& from, const EGG::Vector3f& to) {
  return Vec3_add(from, Vec3_scale(VEC3_sub(to, from), rate));
}

static inline void setShadowPosition(ShadowModelDirector* model, const f32& x, f32 y, f32 z) {
  EGG::Vector3f position(x, y, z);
  EGG::Matrix34f mtx;
  model->getMtx(mtx);
  setColumn(mtx, 3, position);
  model->setMtx(mtx);
}

void ObjBalloon::updateShadow() {
  if (mKind != KIND_CASTLE_BALLOON) {
    ObjectCollidable::updateShadow();
  } else {
    setShadowPosition(mShadowModel, mPosition.x, mShadowY, mPosition.z);
  }
}
