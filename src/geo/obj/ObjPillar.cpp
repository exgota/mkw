// Falling pillars in Dry Dry Ruins. Layout and motion informed by Kinoko (MIT), ObjectPillar.
#pragma legacy_struct_alignment off
#include <nw4r/math/mathTriangular.hpp>
#include "geo/ObjExternKcl.hpp"
#include "geo/ObjectCollidable.hpp"
#include "geo/course/EggEffect.hpp"
#include "system/RaceManager.hpp"
#include "system/RaceConfig.hpp"

extern "C" {
extern const EGG::Vector3f lbl_802A4148;
void makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(EGG::Matrix34f*, const EGG::Vector3f&);
extern void* spInstance__13CameraManager;
void startShake__13CameraManagerFP8ClipInfolll(void*, ClipInfo*, int, int, int);
extern void* sInstance__Q27Effects3Mgr;
bool EffectMgr_isEveryoneLookingForwards(void*);
void setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(EGG::Effect*, const EGG::Matrix34f&);
}

static f32 sPillarFallAcceleration = 0.0000001f;

class ObjPillarBase : public GeoObj::ObjExternKcl {
public:
  explicit ObjPillarBase(const System::MapdataGeoObj& gobj)
      : ObjExternKcl(gobj, "\x92\x8c\x82\xcc\x93\x79\x91\xe4") {}
  virtual ~ObjPillarBase();
  static const char* baseName() { return "dc_pillar_base"; }
  virtual const char* getSubFileName() const;
  virtual f32 getMoveRange();
};

class ObjPillarC : public ObjectCollidable {
public:
  explicit ObjPillarC(const System::MapdataGeoObj& gobj);
  virtual ~ObjPillarC();
  virtual u16 getId() const;
  virtual f32 getCollisionDiameter() const;
  virtual void updateCollision();
  virtual KartReaction onCollision(Kart::KartObjectProxy*, KartReaction reaction, ObjectReaction, EGG::Vector3f&);

private:
  u16 mCollisionId;
  u32 mFallStart;
};

class ObjPillar : public GeoObj::ObjExternKcl {
public:
  explicit ObjPillar(const System::MapdataGeoObj& gobj);
  virtual ~ObjPillar();
  virtual u32 getPropertiesBitfield();
  virtual s32 getShadowListIdx();
  virtual void updateModelScale();
  virtual f32 getMoveRange();
  virtual void onStart();
  virtual void update();
  virtual void updateShadow();
  virtual const EGG::Matrix34f& getTransformAt(u32 offset);
  f32 calcRotation(s32 frame);

private:
  enum State { Upright, Falling, Ground };
  State mState;
  s32 mFallStart;
  f32 mTargetRotation;
  f32 mInitialAngle;
  EGG::Vector3f mInitialRotation;
  EGG::Matrix34f mInitialMatrix;
  u32 _150;
  ObjPillarBase* mBase;
  ObjPillarC* mCollidable;
  EGG::Matrix34f mTransformAt;
  s32 mFallEnd;
};

ObjPillarC::ObjPillarC(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x92\x8c\x93\x7c\x89\xf3\x92\x86" "Dummy") {
  mCollisionId = MapObjManager::spInstance->mObjFlow->getObjectIdByName("dc_pillar_c");
  switch ((s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mEngineClass) {
  case 2: mFallStart = gobj.getSetting(0); break;
  case 1: mFallStart = gobj.getSetting(2); break;
  case 0: mFallStart = gobj.getSetting(3); break;
  }
}

static inline f32 pillarHeight(f32 scale) { return 1900.0f * scale; }

void ObjPillarC::updateCollision() {
  0.0f;
  1.0f;
  2.0f;
  if (getCollision()) {
    EGG::Matrix34f local, world;
    EGG::Vector3f offset(0.0f, 2.0f * pillarHeight(mScale.y) / 3.0f, 0.0f);
    local.makeZero();
    makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(&local, offset);
    getTransform().multiplyTo(local, world);
    EGG::Vector3f front;
    EGG::Vector3f direction = Vec3_scale(lbl_802A4148, 1000.0f);
    PSMTXMultVec(getTransform().mtx, (const Vec*)&direction, (Vec*)&front);
    getCollision()->transform(world, mScale, front);
  }
}

KartReaction ObjPillarC::onCollision(Kart::KartObjectProxy*, KartReaction reaction, ObjectReaction, EGG::Vector3f&) {
  if (System::RaceManager::spInstance->timer < mFallStart) reaction = KART_REACTION_WALL_ALL_SPEED;
  return reaction;
}

static inline const System::MapdataGeoObj& collisionParams(const System::MapdataGeoObj& p) { return p; }

ObjPillar::ObjPillar(const System::MapdataGeoObj& gobj) : ObjExternKcl(gobj), mState(Upright) {
  switch ((s32)System::RaceConfig::spInstance->mRaceScenario.mSettings.mEngineClass) {
  case 2: mFallStart = gobj.getSetting(0); break;
  case 1: mFallStart = gobj.getSetting(2); break;
  case 0: mFallStart = gobj.getSetting(3); break;
  }
  mTargetRotation = 3.1415927f * gobj.getSetting(1) / 180.0f;
  mInitialAngle = getRotation().x;
  mBase = new ObjPillarBase(*mGobj);
  mCollidable = new ObjPillarC(collisionParams(*mGobj));
  mBase->init();
  mCollidable->init();
  mFallEnd = 0x7fffffff;
}

void ObjPillar::onStart() {
  Object::onStart();
  EGG::Matrix34f shadow;
  EGG::Vector3f rotation = getRotation();
  rotation.x = 1.5707964f;
  shadow.makeRT(rotation, mPosition);
  mShadowModel->setMtx(shadow);
  EGG::Vector3f scale(0.001f, 0.001f, 0.001f);
  mShadowModel->setScale(scale);
  mCollidable->disableCollision();
  mInitialRotation = getRotation();
  linkSound(0);
  disableCollision();
}

void ObjPillar::update() {
  s32 frame = System::RaceManager::spInstance->timer;
  f32 angle;
  if (mState == Upright && frame < mFallStart) {
    mState = Upright;
    mCollidable->enableCollision();
  } else if (mState == Upright && frame == mFallStart) {
    mState = Falling;
    startSoundLimited(0x2ca, 0.0f);
  } else if (mState == Falling && (angle = calcRotation(frame)) < mTargetRotation) {
    mState = Falling;
    EGG::Matrix34f transform = getTransformAt(0);
    setTransformAndPosition(transform);
    mCollidable->setTransformAndPosition(transform);
    setRotation(angle, mInitialRotation.y, mInitialRotation.z);
  } else if (mState == Falling) {
    mState = Ground;
    mCollidable->disableCollision();
    enableCollision();
    startShake__13CameraManagerFP8ClipInfolll(spInstance__13CameraManager, getClipInfo(), 0, 0, 44);
    bool clipped = false;
    if (getClipInfo()->isClipped() && EffectMgr_isEveryoneLookingForwards(sInstance__Q27Effects3Mgr)) clipped = true;
    if (!clipped) {
      EGG::Effect dust("rk_dc_pillar", 0);
      dust.create();
      setMtx__Q23EGG6EffectFRCQ23EGG9Matrix34f(&dust, getTransform());
      dust.calc();
    }
    mFallEnd = System::RaceManager::spInstance->timer;
    startSoundLimited(0x2cb, 0.0f);
  } else {
    mState = Ground;
  }
}

static inline f32 shadowAngle(f32 angle) { return angle; }

void ObjPillar::updateShadow() {
  if (mState == Falling) {
    EGG::Matrix34f shadow;
    EGG::Vector3f rotation = getRotation();
    if (getRotation().x < 1.5707964f) rotation.x = 1.5707964f;
    else rotation.x = getRotation().x;
    shadow.makeRT(rotation, mPosition);
    mShadowModel->setMtx(shadow);
    40.743664f;
    EGG::Vector3f scale(1.0f, 0.0001f + nw4r::math::SinFIdx(shadowAngle(getRotation().x) * 40.743664f), 1.0f);
    EGG::Vector3f scaled = Vec3_scale(scale, 0.99f);
    mShadowModel->setScale(scaled);
    f32 angle = getRotation().x;
    mShadowModel->setVisible(true);
  } else {
    mShadowModel->setVisible(false);
  }
}

const EGG::Matrix34f& ObjPillar::getTransformAt(u32 offset) {
  s32 frame = System::RaceManager::spInstance->timer - offset;
  EGG::Vector3f rotation = mInitialRotation;
  rotation.x = calcRotation(frame);
  mTransformAt.makeRT(rotation, mPosition);
  return mTransformAt;
}

f32 ObjPillar::calcRotation(s32 frame) {
  if (mFallEnd < frame) return mTargetRotation;
  s32 delta = frame - mFallStart;
  f32 angle = mInitialAngle + sPillarFallAcceleration * (delta * delta * delta);
  if (mTargetRotation < angle) angle = mTargetRotation;
  return angle;
}

f32 ObjPillar::getMoveRange() { 100.0f; return 4000.0f; }

void ObjPillar::updateModelScale() {
  Object::updateModelScale();
  mBase->updateModelScale();
  mCollidable->updateModelScale();
}

s32 ObjPillar::getShadowListIdx() { return 1; }

u32 ObjPillar::getPropertiesBitfield() { return PROPERTY_UPDATE; }

ObjPillar::~ObjPillar() {}
f32 ObjPillarC::getCollisionDiameter() const { return 3000.0f; }
u16 ObjPillarC::getId() const { return mCollisionId; }
f32 ObjPillarBase::getMoveRange() { return 0.0f; }
const char* ObjPillarBase::getSubFileName() const { return baseName(); }
ObjPillarBase::~ObjPillarBase() {}
ObjPillarC::~ObjPillarC() {}
