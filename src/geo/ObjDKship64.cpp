// The paddle steamer of N64 DK's Jungle Parkway. It follows its route, with a cylinder as the collision of
// the paddle wheel. With one screen it also has a splash and three groups of passengers.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectShip64.cc

// The three offsets below are registered with their destructor: this has to come before field/Rail.hpp.
#define EGG_VECTOR3F_DESTRUCTOR
#include <egg/math/eggVector.hpp>

#include "field/Rail.hpp"
#include "field/ObjectCollisionCylinder.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/SphereTest.hpp"

#include <egg/core/eggBuffer.hpp>

extern "C" const EGG::Vector3f lbl_802A4148; // z axis

/// A group of passengers on the deck, moved by the ship.
class ObjDKshipEnemy : public ObjectCollidable {
public:
  explicit ObjDKshipEnemy(const System::MapdataGeoObj& gobj);

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadCollision() override {}

  EGG::Vector3f mForward; // 0xb0
};
static_assert(sizeof(ObjDKshipEnemy) == 0xbc);

/// The three groups. The original has their strings in the order of one enclosing class.
struct DKshipEnemies {
  class ObjDKshipEnemyA : public ObjDKshipEnemy {
  public:
    explicit ObjDKshipEnemyA(const System::MapdataGeoObj& gobj);

    const char* getSubFileName() const override { return "group_enemy_a"; }
    const char* getBrresName() const override { return "group_enemy_a"; }
  };

  class ObjDKshipEnemyB : public ObjDKshipEnemy {
  public:
    explicit ObjDKshipEnemyB(const System::MapdataGeoObj& gobj);

    const char* getSubFileName() const override { return "group_enemy_b"; }
    const char* getBrresName() const override { return "group_enemy_b"; }
  };

  class ObjDKshipEnemyC : public ObjDKshipEnemy {
  public:
    explicit ObjDKshipEnemyC(const System::MapdataGeoObj& gobj);

    const char* getSubFileName() const override { return "group_enemy_a"; }
    const char* getBrresName() const override { return "group_enemy_a"; }
  };
};

class ObjDKship64 : public ObjectCollidable {
public:
  explicit ObjDKship64(const System::MapdataGeoObj& gobj);
  ~ObjDKship64() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  bool checkCollision(Field::ObjectCollisionBase* other, EGG::Vector3f& push) override {
    EGG::Vector3f shipPush;
    assign(shipPush, lbl_802A4100);
    EGG::Vector3f wheelPush;
    assign(wheelPush, lbl_802A4100);
    bool isHit = other->check(*mCollision, shipPush) || other->check(*mWheelCollision, wheelPush);
    assign(push, Vec3_add(shipPush, wheelPush));
    return isHit;
  }
  const char* getSubFileName() const override { return "DKship64"; }
  const char* getBrresName() const override { return "DKship64"; }
  virtual u32 getAnimationCount() { return 1; }
  void loadAnimations() override {
    const char* names[1] = {"DKship64"};
    AnmType types[1] = {ANM_TYPE_CHR};
    u8 blends[1] = {true};
    linkAnimations(names, types, 1, blends);
  }
  void loadCollision() override;
  void updateCollision() override;

  void calcNothing();
  void calcPosition() { setPosition(mRail->mCurPos); }
  void calcEnemies();
  void calcForward();

  EGG::TBuffer<ObjDKshipEnemy*> mEnemies;         // 0xb0
  EGG::Vector3f mForward;                         // 0xbc
  EGG::Effect* mSplash;                           // 0xc8
  bool mHasEnemies;                               // 0xcc
  Field::ObjectCollisionCylinder* mWheelCollision; // 0xd0
};
static_assert(sizeof(ObjDKship64) == 0xd4);

static EGG::Vector3f sEnemyOffset0(-1300.0f, 265.0f, -60.0f);
static EGG::Vector3f sEnemyOffset1(-800.0f, 1060.0f, 1000.0f);
static EGG::Vector3f sEnemyOffset2(-800.0f, 1060.0f, -750.0f);

inline EGG::Vector3f::~Vector3f() {}

static nw4r::math::VEC3 interpolateForward(f32 rate, const EGG::Vector3f& from, const EGG::Vector3f& to) NEVER_INLINE;

ObjDKship64::ObjDKship64(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {
  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount > 1) {
    mHasEnemies = false;
    mSplash = nullptr;
  } else {
    mHasEnemies = true;
    mSplash = new EGG::Effect("rk_DKshipSplash", 0);
  }
}

ObjDKship64::~ObjDKship64() {}

void ObjDKship64::onStart() {
  if (mHasEnemies) {
    mEnemies.allocate(3, 0);
    mEnemies(0) = new DKshipEnemies::ObjDKshipEnemyA(*mGobj);
    mEnemies(0)->init();
    mEnemies(1) = new DKshipEnemies::ObjDKshipEnemyB(*mGobj);
    mEnemies(1)->init();
    mEnemies(2) = new DKshipEnemies::ObjDKshipEnemyC(*mGobj);
    mEnemies(2)->init();
  }
  mRail->init(0, 0.0f);
  mForward = mRail->mCurTangentDir;
  linkSound(0);
  mRail->enablePerPointVelocities();
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  update();
  updateModel();
  if (mHasEnemies) {
    for (int i = 0; i < 3; i++) {
      mEnemies(i)->updateModel();
    }
  }
}

namespace EGG {
template <> void TBuffer<ObjDKshipEnemy*>::errRangeOver() {}
}

void ObjDKship64::calcNothing() {}

void ObjDKship64::update() {
  mRail->calc();
  calcPosition();
  calcForward();
  bool isHidden = isHiddenOnAllScreens(this);
  if (mSplash != nullptr) {
    if (!isHidden) {
      mSplash->create();
      mSplash->setMtx(&getTransform());
      mSplash->calc();
    } else {
      mSplash->fade();
    }
  }
  if (mHasEnemies) {
    calcEnemies();
    holdSoundLimited(0x356, 0.0f);
  }
  holdSoundLimited(0x355, 0.0f);
}

void ObjDKship64::calcEnemies() {
  EGG::Matrix34f mtx;
  mtx.copyFrom(getTransform());
  setColumn(mtx, 3, lbl_802A4100);
  EGG::Matrix34f rotation;
  rotation.makeIdentity();
  rotation.setAxisRotation(RKSystem_ey, -1.5707964f);
  EGG::Matrix34f enemyMtx;
  rotation.multiplyTo(mtx, enemyMtx);

  EGG::Vector3f offset = mtx.multVector(sEnemyOffset0);
  mEnemies(0)->setPosition(Vec3_add(mPosition, offset));
  mEnemies(0)->setTransform(enemyMtx);
  offset = mtx.multVector(sEnemyOffset1);
  mEnemies(1)->setPosition(Vec3_add(mPosition, offset));
  mEnemies(1)->setTransform(enemyMtx);
  offset = mtx.multVector(sEnemyOffset2);
  mEnemies(2)->setPosition(Vec3_add(mPosition, offset));
  mEnemies(2)->setTransform(enemyMtx);
}

void ObjDKship64::calcForward() {
  EGG::Vector3f direction = mRail->mCurTangentDir;
  assign(mForward, interpolateForward(0.2f, mForward, direction));
  mForward.normalise();
  setUpVector(mForward);
}

static nw4r::math::VEC3 interpolateForward(f32 rate, const EGG::Vector3f& from, const EGG::Vector3f& to) {
  EGG::Vector3f difference = VEC3_sub(to, from);
  EGG::Vector3f step = Vec3_scale(difference, rate);
  return Vec3_add(from, step);
}

void ObjDKship64::loadCollision() {
  ObjectCollidable::loadCollision();
  mWheelCollision = new Field::ObjectCollisionCylinder(1500.0f, 3500.0f, EGG::Vector3f(0.0f, 0.0f, 0.0f));
}

void ObjDKship64::updateCollision() {
  ObjectCollidable::updateCollision();
  EGG::Matrix34f mtx = getTransform();
  EGG::Vector3f right = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 0);
  right.normalise();
  EGG::Matrix34f rotation;
  rotation.setAxisRotation(right, 1.5707964f);
  setColumn(rotation, 3, mPosition);
  mWheelCollision->transform(rotation, mScale);
}

ObjDKshipEnemy::ObjDKshipEnemy(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {}

void ObjDKshipEnemy::onStart() {
  Object::onStart();
  mForward = lbl_802A4148;
}

void ObjDKshipEnemy::update() {}

DKshipEnemies::ObjDKshipEnemyA::ObjDKshipEnemyA(const System::MapdataGeoObj& gobj) : ObjDKshipEnemy(gobj) {}

DKshipEnemies::ObjDKshipEnemyB::ObjDKshipEnemyB(const System::MapdataGeoObj& gobj) : ObjDKshipEnemy(gobj) {}

DKshipEnemies::ObjDKshipEnemyC::ObjDKshipEnemyC(const System::MapdataGeoObj& gobj) : ObjDKshipEnemy(gobj) {}
