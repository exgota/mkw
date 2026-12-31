// Conveyor belts in Toad's Factory.
#pragma legacy_struct_alignment off
#include "geo/ObjDrivable.hpp"
#include "field/DrivableColInfo.hpp"
#include "field/CollisionEntries.hpp"
#include "model/AnmDirector.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

extern "C" const EGG::Vector3f RKSystem_ex;
extern "C" const EGG::Vector3f lbl_802A4100;
extern "C" EGG::Vector3f VEC3_fromNeg(const EGG::Vector3f&);

static f32 sCurveSpeed = 0.006f;
static f32 sSlowFrames = 60.0f;
static f32 sScrollRate = 1.15f;

class ObjBelt : public GeoObj::ObjDrivable {
public:
  explicit ObjBelt(const System::MapdataGeoObj& gobj);
  virtual ~ObjBelt();
  virtual u32 getPropertiesBitfield();
  virtual void loadCollision();
  virtual void updateCollision();
  virtual void updateCurrentCollisionScale();
  virtual f32 getCollisionDiameter() const;
  virtual bool checkPointPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut);
  virtual bool checkPointPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut);
  virtual bool checkPointFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut);
  virtual bool checkPointFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut);
  virtual bool checkSpherePartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSpherePartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkPointCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut);
  virtual bool checkPointCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut);
  virtual bool checkPointCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut);
  virtual bool checkPointCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut);
  virtual bool checkSphereCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual bool areItemsAllowed();
  virtual f32 vf108();
  virtual void calcOtherEntityDistance(Field::DrivableColInfo*, const EGG::Vector3f&);
  virtual void updateOtherEntityPos(Field::DrivableColInfo*, EGG::Vector3f&);
  virtual void updateOtherEntityPosWithRot(Field::DrivableColInfo*, EGG::Vector3f&, EGG::Vector3f&);
  virtual s32 vf11c(Field::DrivableColInfo*);

  virtual bool processCollision(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius,
                                u32 mask, Field::ColInfo* info, u32* out, u32 timeOffset);
  virtual EGG::Vector3f getVelocity(s32 variant, const EGG::Vector3f& pos, s32 time) = 0;
  virtual bool contains(Field::DrivableColInfo* obj, s32 variant, const EGG::Vector3f& pos) = 0;
  virtual void updateAnimation();
  virtual void calcOtherEntityDistance(Field::DrivableColInfo* info) const;
  virtual void loadAnimations();
  virtual u32 getDrawPriority() const;

protected:
  f32 mSpeed;
  f32 mScrollRate;
};

class ObjBeltEasy : public ObjBelt {
public:
  explicit ObjBeltEasy(const System::MapdataGeoObj& gobj);
  virtual ~ObjBeltEasy();
  virtual u32 getDrawPriority() const;
  virtual EGG::Vector3f getVelocity(s32 variant, const EGG::Vector3f& pos, s32 time);
  virtual bool contains(Field::DrivableColInfo* obj, s32 variant, const EGG::Vector3f& pos);
};

class ObjBeltCrossing : public ObjBelt {
public:
  explicit ObjBeltCrossing(const System::MapdataGeoObj& gobj);
  virtual ~ObjBeltCrossing();
  virtual u32 getDrawPriority() const;
  virtual EGG::Vector3f getVelocity(s32 variant, const EGG::Vector3f& pos, s32 time);
  virtual bool contains(Field::DrivableColInfo* obj, s32 variant, const EGG::Vector3f& pos);
};

class ObjBeltCurveA : public ObjBelt {
public:
  explicit ObjBeltCurveA(const System::MapdataGeoObj& gobj);
  virtual ~ObjBeltCurveA();
  virtual u32 getDrawPriority() const;
  virtual EGG::Vector3f getVelocity(s32 variant, const EGG::Vector3f& pos, s32 time);
  virtual bool contains(Field::DrivableColInfo* obj, s32 variant, const EGG::Vector3f& pos);
  virtual void loadModels();
  virtual void loadAnimations();
  virtual void updateModelMatrix();
  virtual void onStart();
  virtual void update();
  virtual void updateAnimation();
  virtual void calcOtherEntityDistance(Field::DrivableColInfo* info) const;
  f32 getSpeed(s32 time);
  bool isForward(s32 time);

private:
  bool mForward;
  s32 mReverseTime;
  s32 mRestoreTime;
  ModelDirector* mForwardModel;
  ModelDirector* mReverseModel;
  EGG::Matrix34f mTurn;
};

extern "C" void* __vt__7ObjBelt[];

ObjBelt::ObjBelt(const System::MapdataGeoObj& gobj) : ObjDrivable(gobj) {
  0.0f;
  // The base dispatch table is installed even when this constructor is inlined.
  *(void** volatile*)this = __vt__7ObjBelt;
  mSpeed = 32.0f;
}


static inline void setBeltVelocity(Field::ColInfo* info, f32 distance, const EGG::Vector3f& velocity) {
  bool closer;
  if (distance > info->_50) {
    info->_50 = distance;
    closer = true;
  } else {
    closer = false;
  }
  if (closer) info->_3c = velocity;
}

bool ObjBelt::processCollision(const EGG::Vector3f& pos, const EGG::Vector3f&, f32,
                               u32, Field::ColInfo* info, u32* out, u32 timeOffset) {
  Field::DrivableColInfo* obj = info->drivableColInfo;
  EGG::Vector3f velocity = lbl_802A4100;
  if (obj && ((obj->flags & 0x100) && obj->drivable == this ? true : false)) {
    u16 variant = obj->flags >> 16;
    if (contains(obj, variant, pos)) {
      velocity = getVelocity(variant, pos, System::RaceManager::spInstance->timer - timeOffset);
    } else {
      velocity = getVelocity(variant, pos, System::RaceManager::spInstance->timer - timeOffset);
      obj->flags |= 4;
    }
    setBeltVelocity(info, 100.0f, velocity);
    return true;
  }
  if (!Field::lookupCollisionEntry(out, 0x200000) ||
      !contains(obj, (Field::closestCollisionEntry->attribute >> 5) & 7, pos)) return false;
  velocity = getVelocity((Field::closestCollisionEntry->attribute >> 5) & 7, pos,
                          System::RaceManager::spInstance->timer - timeOffset);
  setBeltVelocity(info, Field::closestCollisionEntry->dist, velocity);
  if (obj && !obj->hasDrivable()) {
    obj->set(this, Field::closestCollisionEntry->dist);
    obj->flags = (((Field::closestCollisionEntry->attribute >> 5) & 7) << 16) | (obj->flags & 0xffff);
  }
  return true;
}

ObjBeltEasy::ObjBeltEasy(const System::MapdataGeoObj& gobj) : ObjBelt(gobj) {
  *(volatile f32*)&mSpeed = 20.0f;
  mScrollRate = 0.9f;
}

ObjBelt::~ObjBelt() {}

EGG::Vector3f ObjBeltEasy::getVelocity(s32 variant, const EGG::Vector3f&, s32) {
  switch (variant) {
  case 3: return Vec3_scale(VEC3_fromNeg(RKSystem_ex), mSpeed);
  case 2: return Vec3_scale(RKSystem_ex, mSpeed);
  default: return lbl_802A4100;
  }
}

bool ObjBeltEasy::contains(Field::DrivableColInfo* obj, s32 variant, const EGG::Vector3f& pos) {
  if (obj && obj->isDrivable(this)) {
    bool valid = variant == 3;
    if (!valid) valid = variant == 2;
    if (valid) valid = __fabsf(pos.x - mPosition.x) < 2500.0f;
    return valid;
  }
  return variant == 3 || variant == 2;
}

ObjBeltCrossing::ObjBeltCrossing(const System::MapdataGeoObj& gobj) : ObjBelt(gobj) {
  *(volatile f32*)&mSpeed = 28.0f;
  mScrollRate = 1.25f;
}

EGG::Vector3f ObjBeltCrossing::getVelocity(s32 variant, const EGG::Vector3f&, s32) {
  switch (variant) {
  case 1: return Vec3_scale(RKSystem_ex, mSpeed);
  case 0: return Vec3_scale(VEC3_fromNeg(RKSystem_ex), mSpeed);
  default: return lbl_802A4100;
  }
}

bool ObjBeltCrossing::contains(Field::DrivableColInfo* obj, s32 variant, const EGG::Vector3f& pos) {
  if (obj && obj->isDrivable(this)) {
    bool valid = false;
    if ((variant == 0 && pos.x > mPosition.x) || (variant == 1 && pos.x < 21658.06f + mPosition.x)) valid = true;
    return valid;
  }
  return variant == 0 || variant == 1;
}

ObjBeltCurveA::ObjBeltCurveA(const System::MapdataGeoObj& gobj) : ObjBelt(gobj) {
  mForward = gobj.getSetting(1) == 1;
  mReverseTime = gobj.getSetting(2) * 60;
  mRestoreTime = gobj.getSetting(3) * 60;
  EGG::Vector3f rotation(0.0f, 1.5707964f, 0.0f);
  mTurn.makeR(rotation);
}

EGG::Vector3f ObjBeltCurveA::getVelocity(s32 variant, const EGG::Vector3f& pos, s32 time) {
  EGG::Vector3f tangent;
  EGG::Vector3f radial = VEC3_sub(pos, mPosition);
  radial.y = 0.0f;
  PSMTXMultVec(mTurn.mtx, (const Vec*)&radial, (Vec*)&tangent);
  bool forward = isForward(time);
  switch (variant) {
  case 4: {
    EGG::Vector3f direction = Vec3_scale(tangent, forward ? 1 : -1);
    return Vec3_scale(direction, getSpeed(time));
  }
  case 5: {
    EGG::Vector3f direction = Vec3_scale(tangent, forward ? -1 : 1);
    return Vec3_scale(direction, getSpeed(time));
  }
  default: return lbl_802A4100;
  }
}

bool ObjBeltCurveA::contains(Field::DrivableColInfo* obj, s32 variant, const EGG::Vector3f&) {
  bool valid = variant == 4;
  if (!valid) valid = variant == 5;
  if (valid) {
    bool blocked = obj != nullptr;
    if (blocked) blocked = obj->hasDrivable();
    if (blocked) blocked = obj->flags & 0x400;
    valid = !blocked;
  }
  return valid;
}

void ObjBeltCurveA::loadModels() {
  Object::loadModels();
  mForwardModel = new ModelDirector(7, 0);
  mReverseModel = new ModelDirector(7, 0);
  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
    mForwardModel->load("BeltCurveB", mResFile, nullptr);
    mReverseModel->load("BeltCurveC", mResFile, nullptr);
  } else {
    mForwardModel->load("BeltCurveB-low", mResFile, nullptr);
    mReverseModel->load("BeltCurveC-low", mResFile, nullptr);
  }
}

void ObjBeltCurveA::loadAnimations() {
  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
    mModel->linkAnimation(0, mResFile, "BeltCurveA", ANM_TYPE_TEX_SRT, 0, nullptr, 9);
    mForwardModel->linkAnimation(0, mResFile, "BeltCurveB", ANM_TYPE_TEX_SRT, 0, nullptr, 9);
    mReverseModel->linkAnimation(0, mResFile, "BeltCurveC", ANM_TYPE_TEX_SRT, 0, nullptr, 9);
  } else {
    mModel->linkAnimation(0, mResFile, "BeltCurveA-low", ANM_TYPE_TEX_SRT, 0, nullptr, 9);
    mForwardModel->linkAnimation(0, mResFile, "BeltCurveB-low", ANM_TYPE_TEX_SRT, 0, nullptr, 9);
    mReverseModel->linkAnimation(0, mResFile, "BeltCurveC-low", ANM_TYPE_TEX_SRT, 0, nullptr, 9);
  }
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  mForwardModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  mReverseModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
    mForwardModel->linkAnimation(1, mResFile, "B_on_off", ANM_TYPE_CLR, 0, nullptr, 9);
    mReverseModel->linkAnimation(1, mResFile, "C_on_off", ANM_TYPE_CLR, 0, nullptr, 9);
  } else {
    mForwardModel->linkAnimation(1, mResFile, "Blow_on_off", ANM_TYPE_CLR, 0, nullptr, 9);
    mReverseModel->linkAnimation(1, mResFile, "Clow_on_off", ANM_TYPE_CLR, 0, nullptr, 9);
  }
  mForwardModel->getAnmDirector()->play(1, 0.0f, 1.0f);
  mReverseModel->getAnmDirector()->play(1, 0.0f, 1.0f);
}

void ObjBeltCurveA::updateModelMatrix() {
  Object::updateModelMatrix();
  mForwardModel->setMtx(getTransform());
  mReverseModel->setMtx(getTransform());
}

void ObjBeltCurveA::onStart() { linkSound(0); }

void ObjBeltCurveA::update() {
  u32 time = System::RaceManager::spInstance->timer;
  if (isForward(time)) {
    mForwardModel->setVisible(true);
    mReverseModel->setVisible(false);
  } else {
    mForwardModel->setVisible(false);
    mReverseModel->setVisible(true);
  }
  if (time == mReverseTime - sSlowFrames) startSoundLimited(0x29e, 0.0f);
  else if (time == mReverseTime) startSoundLimited(0x29d, 0.0f);
  else if (time == mRestoreTime - sSlowFrames) startSoundLimited(0x29e, 0.0f);
  else if (time == mRestoreTime) startSoundLimited(0x29d, 0.0f);
  updateAnimation();
}

static inline f32 absoluteFrames(f32 value) { return __fabsf(value); }

static inline s32 minFrames(s32 first, s32 second) { return first < second ? first : second; }

void ObjBeltCurveA::updateAnimation() {
  s32 time = System::RaceManager::spInstance->timer;
  f32 reverseDelta = time - mReverseTime;
  s32 restoreDelta = absoluteFrames(time - mRestoreTime);
  s32 frames = minFrames((s32)absoluteFrames(reverseDelta), restoreDelta);
  f32 rate;
  if (frames > sSlowFrames) {
    rate = sScrollRate;
    mForwardModel->getAnmDirector()->play(1, 0.0f, 0.0f);
    mReverseModel->getAnmDirector()->play(1, 0.0f, 0.0f);
    holdSoundLimited(0x29f, 0.0f);
  } else {
    rate = sScrollRate * frames / sSlowFrames;
    mForwardModel->getAnmDirector()->play(1, sSlowFrames - frames, 0.0f);
    mReverseModel->getAnmDirector()->play(1, sSlowFrames - frames, 0.0f);
  }
  mModel->getAnmDirector()->getActive(ANM_TYPE_TEX_SRT)->setUpdateRate(rate);
  mForwardModel->getAnmDirector()->getActive(ANM_TYPE_TEX_SRT)->setUpdateRate(rate);
  mReverseModel->getAnmDirector()->getActive(ANM_TYPE_TEX_SRT)->setUpdateRate(rate);
}

f32 ObjBeltCurveA::getSpeed(s32 time) {
  f32 reverseDelta = time - mReverseTime;
  s32 beforeReverse;
  s32 beforeRestore = absoluteFrames(time - mRestoreTime);
  beforeReverse = (s32)absoluteFrames(reverseDelta);
  s32 frames = beforeReverse < beforeRestore ? beforeReverse : beforeRestore;
  if (frames > sSlowFrames) return sCurveSpeed;
  return sCurveSpeed * frames / sSlowFrames;
}

bool ObjBeltCurveA::isForward(s32 time) {
  if (time <= mReverseTime) return mForward;
  if (time <= mRestoreTime) return !mForward;
  return mForward;
}

s32 ObjBelt::vf11c(Field::DrivableColInfo*) { return 0; }

void ObjBelt::updateOtherEntityPosWithRot(Field::DrivableColInfo*, EGG::Vector3f&, EGG::Vector3f&) {}

void ObjBelt::updateOtherEntityPos(Field::DrivableColInfo*, EGG::Vector3f&) {}

void ObjBelt::calcOtherEntityDistance(Field::DrivableColInfo*, const EGG::Vector3f&) {}

f32 ObjBelt::vf108() { return 100.0f; }

bool ObjBelt::areItemsAllowed() { return false; }

bool ObjBelt::checkSphereCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return false;
  }

bool ObjBelt::checkSphereCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return false;
  }

bool ObjBelt::checkSphereCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return false;
  }

bool ObjBelt::checkSphereCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return processCollision(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }

bool ObjBelt::checkPointCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return false;
  }

bool ObjBelt::checkPointCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return false;
  }

bool ObjBelt::checkPointCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return false;
  }

bool ObjBelt::checkPointCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return processCollision(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }

bool ObjBelt::checkSpherePartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return false;
  }

bool ObjBelt::checkSpherePartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return false;
  }

bool ObjBelt::checkSphereFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return false;
  }

bool ObjBelt::checkSphereFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return processCollision(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }

bool ObjBelt::checkPointPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return false;
  }

bool ObjBelt::checkPointPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return false;
  }

bool ObjBelt::checkPointFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return false;
  }

bool ObjBelt::checkPointFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    return processCollision(pos, prevPos, 0.0f, typeMask, colInfo, typeMaskOut, 0);
  }

f32 ObjBelt::getCollisionDiameter() const { return 25000.0f; }

void ObjBelt::updateCurrentCollisionScale() {}

void ObjBelt::updateCollision() {}

void ObjBelt::loadCollision() {}

u32 ObjBelt::getPropertiesBitfield() { return PROPERTY_UPDATE; }

void ObjBeltCurveA::calcOtherEntityDistance(Field::DrivableColInfo* info) const { info->flags |= 0x90; }
u32 ObjBeltCurveA::getDrawPriority() const { return 6; }
ObjBeltCurveA::~ObjBeltCurveA() {}

void ObjBelt::calcOtherEntityDistance(Field::DrivableColInfo* info) const { info->flags |= 0x10; }

void ObjBelt::updateAnimation() {
  f32 rate = mScrollRate;
  mModel->getAnmDirector()->getActive(ANM_TYPE_TEX_SRT)->setUpdateRate(rate);
}

void ObjBelt::loadAnimations() {
  Object::loadAnimations();
  updateAnimation();
}

u32 ObjBeltCrossing::getDrawPriority() const { return 6; }
ObjBeltCrossing::~ObjBeltCrossing() {}
u32 ObjBeltEasy::getDrawPriority() const { return 6; }
ObjBeltEasy::~ObjBeltEasy() {}
u32 ObjBelt::getDrawPriority() const { return 7; }
