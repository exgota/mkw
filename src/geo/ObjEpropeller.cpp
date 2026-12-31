// Propeller of an airship: three blades that turn around one axis, each with an effect and a collision cylinder.
#pragma legacy_struct_alignment off
#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/core/eggBuffer.hpp>
#include <egg/math/eggMath.hpp>

#include "field/MatrixUtil.hpp"
#include "field/ObjectCollisionCylinder.hpp"
#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "kart/KartObjectProxy.hpp"

extern "C" {
extern const EGG::Vector3f lbl_802A4100; // zero
extern const EGG::Vector3f RKSystem_ey;
}

class ObjEpropeller : public ObjectCollidable {
public:
  enum { BLADE_COUNT = 3 };

  explicit ObjEpropeller(const System::MapdataGeoObj& gobj);
  virtual ~ObjEpropeller();

  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadCollision();
  virtual void updateCollision();
  virtual f32 getCollisionDiameter() const;
  virtual KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                   ObjectReaction objectReaction, EGG::Vector3f& push);
  virtual bool checkCollision(Field::ObjectCollisionBase* other, EGG::Vector3f& distance);

private:
  void unused();
  void calc();
  void turn();
  void calcEffects() __attribute__((never_inline));
  void start();

  // Reads the id first; getCollisionSizeX() and getCollisionSizeY() give other registers.
  const Field::ObjectParameter::Parameter* getBladeParameter() const {
    u16 id = getId();
    return &MapObjManager::spInstance->mObjFlow->mpEntries[MapObjManager::spInstance->mObjFlow->mpRemapTable[id]];
  }
  s16 getBladeSizeX() const { return getBladeParameter()->data.P5; }
  s16 getBladeSizeY() const { return getBladeParameter()->data.P6; }

  void readSpeed() {
    mSpeed = mGobj->getSetting(0);
    if (mGobj->getSetting(1) == 1) {
      mSpeed = -mSpeed;
    }
  }

  s32 mState;                                            // 0xb0
  f32 mSpeed;                                            // 0xb4, degrees in two frames
  f32 mAngle;                                            // 0xb8, degrees
  EGG::Vector3f mAxis;                                   // 0xbc
  EGG::Matrix34f mBase;                                  // 0xc8
  EGG::Matrix34f mRotationMtx;                           // 0xf8
  EGG::Matrix34f mRaised;                                // 0x128
  EGG::Effect* mEffects[BLADE_COUNT];                    // 0x158
  EGG::TBuffer<Field::ObjectCollisionBase*> mCollisions; // 0x164
};

inline EGG::Vector3f::~Vector3f() {}

static f32 sBladeDistance = 250.0f;

static inline f32 radiansPerDegree() { return 0.017453292f; }

static inline void setTranslation(EGG::Matrix34f& matrix, const EGG::Vector3f& position) {
  matrix(0, 3) = position.x;
  matrix(1, 3) = position.y;
  matrix(2, 3) = position.z;
}

ObjEpropeller::ObjEpropeller(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {
  0.0f;
  1.0f;
  100.0f;
  for (int i = 0; i < BLADE_COUNT; i++) {
    if (System::RaceConfig::spInstance->mRaceScenario.mHudCount > 1) {
      mEffects[i] = new EGG::Effect("rk_epropellerS", 0);
    } else {
      mEffects[i] = new EGG::Effect("rk_epropeller", 0);
    }
  }
  mCollisions.allocate(BLADE_COUNT, 0);
}

ObjEpropeller::~ObjEpropeller() {}

void ObjEpropeller::onStart() {
  readSpeed();
  mState = 0;
  mBase.makeR(getRotation());
  EGG::Matrix34f& base = mBase;
  setTranslation(base, mPosition);
  mAxis = Field::getColumn(base, 2);
  for (int row = 0; row < 3; row++) {
    for (int column = 0; column < 4; column++) {
      mRaised(row, column) = mBase(row, column);
    }
  }
  setTranslation(mRaised, Vec3_add(mPosition, Vec3_scale(RKSystem_ey, 100.0f)));
  linkSound(0);
}

void ObjEpropeller::unused() {}

void ObjEpropeller::update() {
  if (mState == 0) {
    calc();
  }
}

void ObjEpropeller::calc() {
  turn();
  calcEffects();
  holdSoundLimited(0x2c6, 0.0f);
}

void ObjEpropeller::turn() {
  mAngle += mSpeed / 2.0f;
  mRotationMtx.makeIdentity();
  mRotationMtx.setAxisRotation(mAxis, mAngle * radiansPerDegree());
  EGG::Matrix34f transform;
  mRotationMtx.multiplyTo(mBase, transform);
  setTransform(transform);
}

void ObjEpropeller::calcEffects() {
  if (!isHiddenOnAllScreens(this)) {
    for (int i = 0; i < BLADE_COUNT; i++) {
      EGG::Matrix34f rotation;
      EGG::Matrix34f transform;
      setTranslation(rotation, lbl_802A4100);
      rotation.setAxisRotation(mAxis, (i * 120) * radiansPerDegree());
      rotation.multiplyTo(getTransform(), transform);
      mEffects[i]->create();
      mEffects[i]->setPos(mPosition);
      mEffects[i]->setMtx(&transform);
      mEffects[i]->calc();
    }
  } else {
    for (int i = 0; i < BLADE_COUNT; i++) {
      mEffects[i]->fade();
    }
  }
}

void ObjEpropeller::start() {
  mState = 0;
  readSpeed();
}

void ObjEpropeller::loadCollision() {
  ObjectCollidable::loadCollision();
  for (int i = 0; i < BLADE_COUNT; i++) {
    mCollisions(i) = new Field::ObjectCollisionCylinder(getBladeSizeX(), getBladeSizeY(), getSolidityCenter());
  }
}

namespace EGG {
template <> void TBuffer<Field::ObjectCollisionBase*>::errRangeOver() {}
}

void ObjEpropeller::updateCollision() {
  for (int i = 0; i < BLADE_COUNT; i++) {
    EGG::Matrix34f rotation;
    EGG::Matrix34f transform;
    setTranslation(rotation, lbl_802A4100);
    rotation.setAxisRotation(mAxis, (i * 120) * radiansPerDegree());
    rotation.multiplyTo(getTransform(), transform);
    EGG::Vector3f offset = Field::getColumn(transform, 1);
    offset.normalise();
    offset *= sBladeDistance;
    setTranslation(transform, Vec3_add(mPosition, offset));
    mCollisions(i)->transform(transform, mScale);
  }
}

KartReaction ObjEpropeller::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                        ObjectReaction objectReaction, EGG::Vector3f& push) {
  u8 player = kart->getPlayerIdx();
  ((EffectMgrView*)sInstance__Q27Effects3Mgr)->mPlayers[player]->mIsHitByPropeller = true;
  return kartReaction;
}

f32 ObjEpropeller::getCollisionDiameter() const { return ObjectCollidable::getCollisionDiameter() * 5.0f; }

bool ObjEpropeller::checkCollision(Field::ObjectCollisionBase* other, EGG::Vector3f& distance) {
  EGG::Vector3f distance0, distance1, distance2;
  distance0 = lbl_802A4100;
  distance1 = lbl_802A4100;
  distance2 = lbl_802A4100;
  bool hit = other->check(*mCollisions(0), distance0) || other->check(*mCollisions(1), distance1);
  if (!hit) {
    hit = other->check(*mCollisions(2), distance2);
  }
  distance = Vec3_add(Vec3_add(distance0, distance1), distance2);
  return hit;
}
