// Motion and layout informed by Kinoko (MIT), ObjectBulldozer.
#pragma legacy_struct_alignment off
#include <string.h>
#include <egg/math/eggMath.hpp>
#include "geo/ObjExternKcl.hpp"
#include "field/CollisionEntries.hpp"
#include "model/AnmDirector.hpp"
#include "system/RaceManager.hpp"
#include "system/RaceConfig.hpp"

extern "C" const EGG::Vector3f VEC_INFINITY;
extern "C" void set__Q25Field15DrivableColInfoFPQ26GeoObj11ObjDrivableUsf(Field::DrivableColInfo*, GeoObj::ObjDrivable*, u32, f32);

class ObjBulldozer : public GeoObj::ObjExternKcl {
public:
  explicit ObjBulldozer(const System::MapdataGeoObj& gobj);
  virtual ~ObjBulldozer() {}
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadAnimations();
  virtual void update();
  f32 calcOffset(s32 time);
  virtual void calcOtherEntityDistance(Field::DrivableColInfo* info, const EGG::Vector3f& pos);
  virtual void updateOtherEntityPos(Field::DrivableColInfo* info, EGG::Vector3f& pos);
  virtual bool checkSphereFullPushImpl(const EGG::Vector3f&, const EGG::Vector3f&, f32, u32, Field::ColInfo*, u32*, u32);
  virtual bool checkSphereCachedFullPushImpl(const EGG::Vector3f&, const EGG::Vector3f&, f32, u32, Field::ColInfo*, u32*, u32);
  virtual void initCollision();
  virtual const EGG::Matrix34f& getTransformAt(u32 offset) {
    EGG::Vector3f pos = mStartPosition;
    if (mLeft) {
      pos.x += calcOffset(mTimeOffset + System::RaceManager::spInstance->timer - offset);
    } else {
      pos.x -= calcOffset(mTimeOffset + System::RaceManager::spInstance->timer - offset);
    }
    mTransformAt.makeRT(mStartRotation, pos);
    return mTransformAt;
  }
  virtual s32 vf11c(Field::DrivableColInfo*) { return -1; }
  virtual f32 getMoveRange() { return mAmplitude; }

private:
  s32 mPhase;
  EGG::Vector3f mStartPosition;
  EGG::Vector3f mStartScale;
  EGG::Vector3f mStartRotation;
  EGG::Vector3f mDisplacement;
  s16 mTimeOffset;
  s16 mTime;
  s16 mPeriod;
  s16 mRest;
  s16 mFullPeriod;
  s16 mHalfPeriod;
  s16 mAmplitude;
  bool mLeft;
  f32 mFrequency;
  EGG::Matrix34f mInitialTransform;
  EGG::Matrix34f mTransformAt;
  static f32 sTrackLength;
  static f32 sTrackSpeed;
};

ObjBulldozer::ObjBulldozer(const System::MapdataGeoObj& gobj)
    : ObjExternKcl(gobj), mStartPosition(mPosition), mStartScale(mScale), mStartRotation(getRotation()),
      mTimeOffset(gobj.getSetting(3) * 2), mTime(0), mPeriod(gobj.getSetting(2)), mRest(gobj.getSetting(4)),
      mAmplitude(gobj.getSetting(1)), mLeft(strcmp(getName(), "bulldozer_left") == 0) {
  0.0f;
  if (mPeriod < 2) mPeriod = 2;
  mFrequency = 6.2831855f / mPeriod;
  mFullPeriod = mPeriod + mRest * 2;
  mHalfPeriod = mFullPeriod / 2;
}

void ObjBulldozer::loadAnimations() {
  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
    if (mLeft) mModel->linkAnimation(0, mResFile, "bulldozer_LT", ANM_TYPE_TEX_SRT, 0, nullptr, 9);
    else mModel->linkAnimation(0, mResFile, "bulldozer_RT", ANM_TYPE_TEX_SRT, 0, nullptr, 9);
  } else {
    if (mLeft) mModel->linkAnimation(0, mResFile, "bulldozer_LT-low", ANM_TYPE_TEX_SRT, 0, nullptr, 9);
    else mModel->linkAnimation(0, mResFile, "bulldozer_RT-low", ANM_TYPE_TEX_SRT, 0, nullptr, 9);
  }
  mModel->getAnmDirector()->play(0, 0.0f, 0.0f);
}

void ObjBulldozer::update() {
  EGG::Vector3f previous = mPosition;
  if (mLeft) {
    mPosition.x = mStartPosition.x + calcOffset(mTimeOffset + System::RaceManager::spInstance->timer);
    mDirtyFlags |= DIRTY_POSITION;
    setVelocity(VEC3_sub(mPosition, previous));
    mDisplacement = VEC3_sub(mPosition, previous);
  } else {
    mPosition.x = mStartPosition.x - calcOffset(mTimeOffset + System::RaceManager::spInstance->timer);
    mDirtyFlags |= DIRTY_POSITION;
    setVelocity(VEC3_sub(mPosition, previous));
    mDisplacement = VEC3_sub(mPosition, previous);
  }
  f32 speed = EGG::Mathf::sqrt(mDisplacement.squaredLength()) / sTrackSpeed;
  f32 frame = mModel->getAnmDirector()->getActive(ANM_TYPE_TEX_SRT)->getFrame();
  if (mPhase == 0) mModel->getAnmDirector()->play(0, frame, speed);
  else if (mPhase == 2) mModel->getAnmDirector()->play(0, frame, -speed);
  else mModel->getAnmDirector()->play(0, frame, 0.0f);
}

f32 ObjBulldozer::calcOffset(s32 time) {
  s32 phase = time % mFullPeriod;
  if (phase < mHalfPeriod - mRest) {
    mPhase = 0;
  } else if (mHalfPeriod - mRest <= phase && phase < mHalfPeriod) {
    mPhase = 1;
    phase = mPeriod / 2;
  } else if (mHalfPeriod <= phase && phase < mFullPeriod - mRest) {
    phase -= mRest;
    mPhase = 2;
  } else {
    mPhase = 3;
    phase = mPeriod;
  }
  if (phase == 1 || phase == mPeriod / 2 + 1) startSoundLimited(0x2a2, 0.0f);
  return mAmplitude * (1.0f + EGG::Mathf::cos(mFrequency * phase)) / 2.0f;
}

void ObjBulldozer::calcOtherEntityDistance(Field::DrivableColInfo* info, const EGG::Vector3f& pos) {
  info->distance = pos;
  info->flags |= 0x20;
}

void ObjBulldozer::updateOtherEntityPos(Field::DrivableColInfo* info, EGG::Vector3f& pos) {
  if ((info->flags >> 16) & 0x8000) return;
  pos = info->distance;
  pos.x += mDisplacement.x;
  pos.y += mDisplacement.y;
  pos.z += mDisplacement.z;
  info->distance = pos;
}

bool ObjBulldozer::checkSphereFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prev,
                                           f32 radius, u32 mask, Field::ColInfo* info, u32* out, u32 start) {
  Field::DrivableColInfo* obj = info->drivableColInfo;
  updateCollisionMatrix(start);
  updateCollisionScale(start);
  if (obj) {
    u32 flags = obj->flags;
    u32 attachedFlag = flags & 0x100;
    bool attached = false;
    if (attachedFlag && obj->drivable == this) attached = true;
    if (attached) {
      if (!((flags >> 16) & 0x8000)) return false;
      if (mColMgr->checkSphereFullPush(pos, VEC_INFINITY, mask, info, out, radius)) {
        obj->flags |= 2;
        return true;
      }
      if (((static_cast<const Field::DrivableColInfo*>(obj)->flags >> 16) & 0x7fff) == ((System::RaceManager::spInstance->timer - start) & 0x7fff))
        obj->flags |= 8;
      return false;
    }
    if (!attachedFlag) {
      if (mColMgr->checkSphereFullPush(pos, prev, mask, info, out, radius)) {
        if (*out & 0x20e80fff) {
          Field::lookupCollisionEntry(out, 0xffffffff);
          set__Q25Field15DrivableColInfoFPQ26GeoObj11ObjDrivableUsf(obj, this, 0, Field::closestCollisionEntry->dist);
        }
        return true;
      }
      if (*out & 0x20e80fff) {
        u16 until = ((mFullPeriod + System::RaceManager::spInstance->timer - start) & 0x7fff) + 0x8000;
        Field::lookupCollisionEntry(out, 0x20e80fff);
        set__Q25Field15DrivableColInfoFPQ26GeoObj11ObjDrivableUsf(obj, this, until, Field::closestCollisionEntry->dist);
        return true;
      }
      return false;
    }
    if (mColMgr->checkSphereFullPush(pos, prev, mask, info, out, radius)) {
      obj->flags |= 2;
      return true;
    }
  }
  return mColMgr->checkSphereFullPush(pos, prev, mask, info, out, radius);
}

bool ObjBulldozer::checkSphereCachedFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prev,
                                                 f32 radius, u32 mask, Field::ColInfo* info, u32* out, u32 start) {
  updateCollisionMatrix(start);
  updateCollisionScale(start);
  return mColMgr->checkSphereCachedFullPush(pos, prev, mask, info, out, radius);
}

void ObjBulldozer::initCollision() {
  EGG::Matrix34f inv;
  getTransform().inverseTo(inv);
  mColMgr->setMtx(getTransform(), inv);
  mColMgr->setScale(getScaleYAt(0));
  EGG::Vector3f center;
  EGG::Vector3f high;
  EGG::Vector3f low;
  Field::ObjColManager::kclHighWorld(high, *mColMgr);
  Field::ObjColManager::kclLowWorld(low, *mColMgr);
  EGG::Vector3f sum = Vec3_add(high, low);
  center = Vec3_div(sum, 2.0f);
  ObjExternKcl::initCollision();
  mCenter = center;
}

static inline f32 trackLength() { return 1112.1238f; }
f32 ObjBulldozer::sTrackLength = trackLength();
f32 ObjBulldozer::sTrackSpeed = sTrackLength / 61.0f;
