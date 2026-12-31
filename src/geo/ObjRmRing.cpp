// The rings of Galaxy Colosseum (ring_mission), which shake and fall off one after another from the outside in.
// Class layout worked out from the game.
#pragma legacy_struct_alignment off
#define EGG_VECTOR3F_DESTRUCTOR
#include <nw4r/math/mathTypes.hpp>
#include <stdio.h>

#include "audio/RaceAmbience.hpp"
#include "field/CollisionEntries.hpp"
#include "geo/ObjExternKcl.hpp"
#include "geo2/ObjDrivableManager.hpp"
#include "model/AnmDirector.hpp"
#include "system/ResourceManager.hpp"

inline EGG::Vector3f::~Vector3f() {}

extern "C" const EGG::Vector3f RKSystem_ey;

static f32 sShakeHeight = 3.0f;
static f32 sBlinkRates[] = {1.0f, 1.0f};

struct RaceAmbienceView {
  u8 _000[0x189];
  bool mIsRingShaking; // 0x189
};

class ObjRmRing1 : public GeoObj::ObjExternKcl {
public:
  explicit ObjRmRing1(const System::MapdataGeoObj& gobj);
  virtual ~ObjRmRing1() {}

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const char* getBrresName() const { return "RM_ring1"; }
  virtual void updateModelScale() {
    Object::updateModelScale();
    if (mEffectModel) {
      mEffectModel->setScale(mScale);
    }
  }
  virtual f32 getMoveRange() { return 200.0f; }

  virtual void loadAnimations();
  virtual const char* getSubFileName() const;
  virtual void loadModels();
  virtual void updateModelMatrix();
  virtual void onStart();
  virtual void loadCollision();
  void setEdgeState(s32 state);
  virtual void updateCollisionMatrix(u32 timeOffset);
  virtual void updateCollision();
  virtual void update();
  virtual bool checkSphereCachedFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius,
                                             u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual void narrowScopeLocal(const EGG::Vector3f& pos, f32 radius, u32 typeMask, u32 unused);
  virtual bool checkSphereFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius,
                                       u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);

private:
  enum { OBJECT_ID = 0x211 };

  enum State {
    STATE_WAIT,
    STATE_SHAKE,
    STATE_BREAK,
    STATE_FALL,
    STATE_GONE,
  };

  /// Which walls stand at the edges of the ring
  enum EdgeState {
    EDGE_NONE,      // neighbours on both sides
    EDGE_OUTSIDE,   // the next ring is gone
    EDGE_BOTH,      // this ring falls
  };

  EGG::Matrix34f& getTransformInv() { return *reinterpret_cast<EGG::Matrix34f*>(_bc); }
  static Field::DrivableColInfo* getDrivableInfo(Field::ColInfo* colInfo) { return colInfo->drivableColInfo; }

  s32 mEdgeState;                          // 0x104
  f32 mFallSpeed;                          // 0x108
  EGG::Vector3f mStartPosition;            // 0x10c
  EGG::Vector3f mStartRotation;            // 0x118
  s32 mShakeTime;                          // 0x124, -1 if the ring never falls
  s32 mFallTime;                           // 0x128
  s32 mBreakDuration;                      // 0x12c
  char mName[0x10];                        // 0x130
  s32 mState;                              // 0x140
  s32 mTime;                               // 0x144
  ModelDirector* mEffectModel;             // 0x148
  ObjRmRing1* mNextRing;                    // 0x14c
  Field::ObjColManager* mOutsideColMgr;    // 0x150
  Field::ObjColManager* mFallColMgr;       // 0x154
};

// The zero is never used, but the original stores it in front of the other constants
ObjRmRing1::ObjRmRing1(const System::MapdataGeoObj& gobj)
    : ObjExternKcl(gobj), mEdgeState(EDGE_NONE), mFallSpeed((0.0f, 0.1f)), mStartPosition(mPosition),
      mStartRotation(getRotation()), mState(STATE_WAIT), mTime(0) {
  snprintf(mName, sizeof(mName), "RM_ring%d", gobj.getSetting(0));
  mShakeTime = gobj.getSetting(1) * 60;
  mBreakDuration = gobj.getSetting(3);
  mFallTime = mBreakDuration + gobj.getSetting(2) * 60;
  if (mShakeTime == 0) {
    mShakeTime = -1;
  }
}

void ObjRmRing1::loadAnimations() {
  char loopName[0x14];
  char endName[0x14];
  snprintf(loopName, sizeof(loopName), "%s_Roop", mName);
  snprintf(endName, sizeof(endName), "%s_Fin", mName);
  if (mGobj->getSetting(0) == 1 || mGobj->getSetting(0) == 3) {
    const char* names[] = {loopName, endName, getSubFileName(), getSubFileName()};
    AnmType types[] = {ANM_TYPE_CLR, ANM_TYPE_CLR, ANM_TYPE_CHR, ANM_TYPE_TEX_SRT};
    linkAnimations(names, types, 4, nullptr);
    mModel->getAnmDirector()->play(2, 0.0f, 1.0f);
    mModel->getAnmDirector()->play(3, 0.0f, 1.0f);
  } else {
    const char* names[] = {loopName, endName};
    AnmType types[] = {ANM_TYPE_CLR, ANM_TYPE_CLR};
    linkAnimations(names, types, 2, nullptr);
  }
  if (mEffectModel) {
    mEffectModel->linkAnimation(0, mResFile, "RM_ring_e", ANM_TYPE_TEX_SRT, false, nullptr, 9);
    mEffectModel->linkAnimation(1, mResFile, "RM_ring_e", ANM_TYPE_CLR, false, nullptr, 9);
  }
}

const char* ObjRmRing1::getSubFileName() const { return mName; }

void ObjRmRing1::loadModels() {
  Object::loadModels();
  char name[0x20];
  snprintf(name, sizeof(name), "%s_e", getSubFileName());
  if (ModelDirector::hasModel(name, mResFile)) {
    if (getClipInfo()) {
      mEffectModel = new ModelDirector(getDrawPriority(), getClipInfo(), 0);
    } else {
      mEffectModel = new ModelDirector(getDrawPriority(), 0);
    }
    mEffectModel->load(name, mResFile, nullptr);
    loadSound();
    linkSound(0);
  }
}

void ObjRmRing1::updateModelMatrix() {
  Object::updateModelMatrix();
  if (mEffectModel) {
    mEffectModel->setMtx(getTransform());
  }
}

void ObjRmRing1::onStart() {
  mNextRing = nullptr;
  s32 number = mGobj->getSetting(0);
  bool isInnermost = true;
  for (s32 i = 0; i < GeoObj::ObjDrivableManager::spInstance->objCount; i++) {
    GeoObj::ObjDrivable* obj = GeoObj::ObjDrivableManager::spInstance->objs[i];
    if (obj->getId() == OBJECT_ID && number + 1 == obj->getGobj()->getSetting(0)) {
      mNextRing = static_cast<ObjRmRing1*>(obj);
    }
    if (obj->getId() == OBJECT_ID && number - 1 == obj->getGobj()->getSetting(0)) {
      isInnermost = false;
    }
  }
  if (isInnermost) {
    mEdgeState = EDGE_OUTSIDE;
  }
}

void ObjRmRing1::loadCollision() {
  ObjExternKcl::loadCollision();
  char path[0x80];
  snprintf(path, sizeof(path), "%sb.kcl", getSubFileName());
  void* file = System::ResourceManager::getInstance()->getFile(1, path, nullptr);
  mOutsideColMgr = nullptr;
  if (file) {
    mOutsideColMgr = new Field::ObjColManager(*static_cast<const Field::KCollisionHeader*>(file));
  }

  snprintf(path, sizeof(path), "%sc.kcl", getSubFileName());
  if (mGobj->getSetting(0) == 3) {
    snprintf(path, sizeof(path), "ring_mission_b.kcl");
  }
  file = System::ResourceManager::getInstance()->getFile(1, path, nullptr);
  mFallColMgr = nullptr;
  if (file) {
    mFallColMgr = new Field::ObjColManager(*static_cast<const Field::KCollisionHeader*>(file));
  }

  EGG::Matrix34f mtx;
  mtx.makeRT(mStartRotation, mStartPosition);
  EGG::Matrix34f mtxInv;
  mtx.inverseTo(mtxInv);
  mColMgr->setMtx(mtx, mtxInv);
  if (mOutsideColMgr) {
    mOutsideColMgr->setMtx(mtx, mtxInv);
  }
  if (mFallColMgr) {
    mFallColMgr->setMtx(mtx, mtxInv);
  }
}

void ObjRmRing1::setEdgeState(s32 state) { mEdgeState = state; }

void ObjRmRing1::updateCollisionMatrix(u32 timeOffset) {
  if (timeOffset == 0) {
    updateCollision();
    return;
  }

  EGG::Matrix34f mtx;
  mtx.copyFrom(getTransformAt(timeOffset));
  EGG::Matrix34f mtxInv;
  mtx.inverseTo(mtxInv);
  mColMgr->setMtx(mtx, mtxInv);
  if (mOutsideColMgr) {
    mOutsideColMgr->setMtx(mtx, mtxInv);
  }
  if (mFallColMgr && mGobj->getSetting(0) != 3) {
    mFallColMgr->setMtx(mtx, mtxInv);
  }
}

void ObjRmRing1::updateCollision() {
  getTransform().inverseTo(getTransformInv());
  mColMgr->setMtx(getTransform(), getTransformInv());
  if (mOutsideColMgr) {
    mOutsideColMgr->setMtx(getTransform(), getTransformInv());
  }
  if (mFallColMgr && mGobj->getSetting(0) != 3) {
    mFallColMgr->setMtx(getTransform(), getTransformInv());
  }
}

void ObjRmRing1::update() {
  if (mShakeTime == -1) {
    return;
  }

  EGG::Vector3f oldPosition = mPosition;
  mTime++;
  switch (mState) {
  case STATE_WAIT:
    if (mTime > mShakeTime) {
      mState = STATE_SHAKE;
      mTime = 0;
      mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
      f32 rate = sBlinkRates[0];
      mModel->getAnmDirector()->getActive(ANM_TYPE_CLR)->setUpdateRate(rate);
    }
    break;
  case STATE_SHAKE:
    if (mTime > mFallTime - mBreakDuration) {
      mState = STATE_BREAK;
      mTime = 0;
      mModel->getAnmDirector()->play(1, 0.0f, 1.0f);
      f32 rate = sBlinkRates[1];
      mModel->getAnmDirector()->getActive(ANM_TYPE_CLR)->setUpdateRate(rate);
    } else {
      s32 step = mTime % 8 + 1;
      if (step > 4) {
        step = 4 - step;
      }
      setPosition(Vec3_add(mPosition, Vec3_scale(Vec3_scale(RKSystem_ey, step), sShakeHeight)));
    }
    holdSoundLimited(0x315, 0.0f);
    startNewSoundLimited(0x316, 0.0f);
    reinterpret_cast<RaceAmbienceView*>(RaceAmbience::spInstance)->mIsRingShaking = true;
    break;
  case STATE_BREAK:
    if (mTime > mBreakDuration) {
      mState = STATE_FALL;
      mTime = 0;
      if (mEffectModel) {
        mEffectModel->getAnmDirector()->play(0, 0.0f, 1.0f);
        mEffectModel->getAnmDirector()->play(1, 0.0f, 1.0f);
      }
      setEdgeState(EDGE_BOTH);
      if (mNextRing) {
        mNextRing->setEdgeState(EDGE_OUTSIDE);
      }
      startNewSoundLimited(0x317, 0.0f);
      startNewSoundLimited(0x318, 0.0f);
    } else {
      reinterpret_cast<RaceAmbienceView*>(RaceAmbience::spInstance)->mIsRingShaking = true;
    }
    break;
  case STATE_FALL:
    setPosition(VEC3_sub(mPosition, Vec3_scale(Vec3_scale(RKSystem_ey, mTime), mFallSpeed)));
    if (mPosition.y < -10000.0f) {
      mState = STATE_GONE;
    }
    break;
  case STATE_GONE:
    setVisible(false);
    break;
  }
  setVelocity(VEC3_sub(mPosition, oldPosition));
}

bool ObjRmRing1::checkSphereCachedFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius,
                                              u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
  Field::DrivableColInfo* objInfo = getDrivableInfo(colInfo);
  updateCollisionMatrix(start);
  bool result = false;
  if (objInfo) {
    if (!objInfo->isDrivable(this) && !objInfo->hasDrivable()) {
      switch (mEdgeState) {
      case EDGE_NONE:
        result = mColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
        break;
      case EDGE_OUTSIDE:
        result = mColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
                 (mOutsideColMgr && mOutsideColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
        break;
      case EDGE_BOTH:
        result = mColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
                 (mOutsideColMgr && mOutsideColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius)) ||
                 (mFallColMgr && mFallColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
        break;
      }
      if (result) {
        Field::lookupCollisionEntry(typeMaskOut, 0xffffffff);
        objInfo->set(this, Field::closestCollisionEntry->dist);
        return true;
      }
      return false;
    }
    return false;
  }
  switch (mEdgeState) {
  case EDGE_NONE:
    result = mColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
    break;
  case EDGE_OUTSIDE:
    result = mColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
             (mOutsideColMgr && mOutsideColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
    break;
  case EDGE_BOTH:
    result = mColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
             (mOutsideColMgr && mOutsideColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius)) ||
             (mFallColMgr && mFallColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
    break;
  }
  return result;
}

void ObjRmRing1::narrowScopeLocal(const EGG::Vector3f& pos, f32 radius, u32 typeMask, u32 unused) {
  switch (mEdgeState) {
  case EDGE_NONE:
    mColMgr->narrowScopeLocal(pos, typeMask, radius, unused);
    break;
  case EDGE_OUTSIDE:
    mColMgr->narrowScopeLocal(pos, typeMask, radius, unused);
    if (mOutsideColMgr) {
      mOutsideColMgr->narrowScopeLocal(pos, typeMask, radius, unused);
    }
    break;
  case EDGE_BOTH:
    mColMgr->narrowScopeLocal(pos, typeMask, radius, unused);
    if (mOutsideColMgr) {
      mOutsideColMgr->narrowScopeLocal(pos, typeMask, radius, unused);
    }
    if (mFallColMgr) {
      mFallColMgr->narrowScopeLocal(pos, typeMask, radius, unused);
    }
    break;
  }
}

bool ObjRmRing1::checkSphereFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius,
                                        u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
  Field::DrivableColInfo* objInfo = getDrivableInfo(colInfo);
  bool result = false;
  updateCollisionMatrix(start);
  if (objInfo) {
    if (!objInfo->isDrivable(this) && !objInfo->hasDrivable()) {
      switch (mEdgeState) {
      case EDGE_NONE:
        result = mColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
        break;
      case EDGE_OUTSIDE:
        result = mColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
                 (mOutsideColMgr && mOutsideColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
        break;
      case EDGE_BOTH:
        result = mColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
                 (mOutsideColMgr && mOutsideColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius)) ||
                 (mFallColMgr && mFallColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
        break;
      }
      if (result) {
        Field::lookupCollisionEntry(typeMaskOut, 0xffffffff);
        objInfo->set(this, Field::closestCollisionEntry->dist);
        return true;
      }
      return false;
    }
    return false;
  }
  switch (mEdgeState) {
  case EDGE_NONE:
    result = mColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
    break;
  case EDGE_OUTSIDE:
    result = mColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
             (mOutsideColMgr && mOutsideColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
    break;
  case EDGE_BOTH:
    result = mColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
             (mOutsideColMgr && mOutsideColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius)) ||
             (mFallColMgr && mFallColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
    break;
  }
  return result;
}
