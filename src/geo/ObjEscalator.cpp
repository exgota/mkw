// The escalators of Coconut Mall, and the pair of them with a Pianta between that points to the one
// going up.
// Class names, field meanings and the speed curve from Kinoko (MIT, Copyright (c) 2022-2026 vabold),
// ObjectEscalator.cc and ObjectEscalatorGroup.cc
#pragma legacy_struct_alignment off
#include "field/KCollision.hpp"

#include "field/CollisionEntries.hpp"
#include "geo/obj/SphereTest.hpp"
#include "field/DrivableColInfo.hpp"
#include "geo/ObjExternKcl.hpp"
#include "geo/ObjectCollidable.hpp"
#include "model/AnmDirector.hpp"
#include "sound/ObjectActor.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

extern "C" const EGG::Vector3f lbl_802A4100; // EGG::Vector3f::zero

enum {
  SOUND_ESCALATOR_TURN = 0x2a9,
  SOUND_ESCALATOR_MOVE = 0x2aa,
};

#define KCL_TYPE_MOVING_ROAD 0x200000

static f32 sStepHeight = 10.0f;
static f32 sStepDepth = -30.0f;
static f32 sBrakeFrames = 240.0f; // also how long it takes to get to full speed
static f32 sWaitFrames = 50.0f;

/// One escalator. It turns around two times during a race, at times set in the course file.
class ObjEscalator : public GeoObj::ObjExternKcl {
  friend class ObjEscalatorGroup;

public:
  explicit ObjEscalator(const System::MapdataGeoObj& gobj, u32 isReversed);
  virtual ~ObjEscalator() {}

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual u16 getId() const { return mEscalatorId; }
  virtual void loadModels();
  virtual void updateModelMatrix();
  virtual void onStart();
  virtual void update();
  virtual void loadAnimations() {}
  virtual const EGG::Matrix34f& getTransformAt(u32 timeOffset);
  virtual f32 getMoveRange() { return 1000.0f; }

  virtual bool checkPointFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask,
                                  Field::ColInfo* colInfo, u32* typeMaskOut) {
    return isInRange(pos.y) && ObjExternKcl::checkPointFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut);
  }
  virtual bool checkPointFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask,
                              Field::ColInfo* colInfo, u32* typeMaskOut) {
    return isInRange(pos.y) && ObjExternKcl::checkPointFull(pos, prevPos, typeMask, colInfo, typeMaskOut);
  }
  virtual bool checkPointPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask,
                                     Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return isInRange(pos.y) && ObjExternKcl::checkPointPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut);
  }
  virtual bool checkPointPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask,
                                 Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return isInRange(pos.y) && ObjExternKcl::checkPointPartial(pos, prevPos, typeMask, colInfo, typeMaskOut);
  }
  virtual bool checkSphereFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                                   Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereFullPushImpl(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                               Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return isInRange(pos.y) &&
           ObjExternKcl::checkSphereFull(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSpherePartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                                      Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return isInRange(pos.y) &&
           ObjExternKcl::checkSpherePartialPush(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSpherePartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                                  Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return isInRange(pos.y) &&
           ObjExternKcl::checkSpherePartial(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkPointCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask,
                                        Field::ColInfo* colInfo, u32* typeMaskOut) {
    return isInRange(pos.y) && ObjExternKcl::checkPointCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut);
  }
  virtual bool checkPointCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask,
                                    Field::ColInfo* colInfo, u32* typeMaskOut) {
    return isInRange(pos.y) && ObjExternKcl::checkPointCachedFull(pos, prevPos, typeMask, colInfo, typeMaskOut);
  }
  virtual bool checkPointCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask,
                                           Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return isInRange(pos.y) && ObjExternKcl::checkPointCachedPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut);
  }
  virtual bool checkPointCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask,
                                       Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    return isInRange(pos.y) && ObjExternKcl::checkPointCachedPartial(pos, prevPos, typeMask, colInfo, typeMaskOut);
  }
  virtual bool checkSphereCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius,
                                         u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereCachedFullPushImpl(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                                     Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return isInRange(pos.y) &&
           ObjExternKcl::checkSphereCachedFull(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius,
                                            u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return isInRange(pos.y) &&
           ObjExternKcl::checkSphereCachedPartialPush(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual bool checkSphereCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius,
                                        u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    return isInRange(pos.y) &&
           ObjExternKcl::checkSphereCachedPartial(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }
  virtual void narrowScopeLocal(const EGG::Vector3f& pos, f32 radius, u32 typeMask, u32 unused) {
    mColMgr->narrowScopeLocal(pos, typeMask, radius, unused);
  }
  virtual bool areItemsAllowed() { return false; }
  virtual f32 vf108() { return 100.0f; }
  virtual void calcOtherEntityDistance(Field::DrivableColInfo* colInfo) const { colInfo->flags |= 0x10; }
  virtual void calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const EGG::Vector3f& otherPos) {}
  virtual void updateOtherEntityPos(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos) {}
  virtual void updateOtherEntityPosWithRot(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos,
                                           EGG::Vector3f& otherDir) {}
  virtual s32 vf11c(Field::DrivableColInfo* colInfo) { return 0; }

  virtual bool checkSphereFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                                       Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereCachedFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius,
                                             u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);

private:
  f32 calcStep(s32 time);
  f32 calcSpeed(s32 time);

  bool isInRange(f32 y) const { return mMinY < y && y < mMaxY; }

  u16 mEscalatorId;             // 0x104
  EGG::Vector3f mFirstPosition; // 0x108
  EGG::Vector3f mFirstRotation; // 0x114
  f32 mStep;                    // 0x120, how many steps it has moved, up to 20
  ModelDirector* mModels[4];    // 0x124
  EGG::Vector3f mStepSize;      // 0x134
  EGG::Matrix34f mPastTransform; // 0x140
  s32 mFirstStopTime;           // 0x170
  s32 mSecondStopTime;          // 0x174
  f32 mSpeeds[3];               // 0x178, steps per frame before, between and after the stops
  f32 mMaxY;                    // 0x184
  f32 mMinY;                    // 0x188
};
static_assert(sizeof(ObjEscalator) == 0x18c);

/// Two escalators that move in opposite directions.
class ObjEscalatorGroup : public ObjectCollidable {
public:
  explicit ObjEscalatorGroup(const System::MapdataGeoObj& gobj);
  virtual ~ObjEscalatorGroup() {}

  virtual void onStart();
  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const char* getSubFileName() const { return "monte_a"; }
  virtual const char* getBrresName() const { return "monte_a"; }
  virtual void loadAnimations();
  virtual s32 vfec() { return ANIMATION_COUNT; } // 0xec

private:
  enum { ANIMATION_WAIT, ANIMATION_TURN, ANIMATION_POINT, ANIMATION_COUNT };

  s32 turnAway(bool isRight);
  s32 turnBack(bool isRight);

  f32 getSide(bool isRight) const { return isRight ? 1.0f : -1.0f; }

  ObjEscalator* mRight;         // 0xb0
  ObjEscalator* mLeft;          // 0xb4
  s32 mFirstStopTime;           // 0xb8
  s32 mSecondStopTime;          // 0xbc
  EGG::Vector3f mFirstRotation; // 0xc0
  bool mIsTurnDone;             // 0xcc
  bool mIsRight;                // 0xcd
};
static_assert(sizeof(ObjEscalatorGroup) == 0xd0);

static const char sWait[8] = "wait";
static const char sTurn[8] = "turn";
static const char sPoint[12] = "point_to";

#pragma legacy_struct_alignment on // the blend flags are copied byte by byte
inline void ObjEscalatorGroup::loadAnimations() {
  const char* names[ANIMATION_COUNT] = {sWait, sTurn, sPoint};
  AnmType types[ANIMATION_COUNT] = {ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR};
  u8 blends[ANIMATION_COUNT] = {true, true, true};
  linkAnimations(names, types, ANIMATION_COUNT, blends);
}
#pragma legacy_struct_alignment off

static inline f32 getDirection(bool isReversed) { return isReversed ? -1 : 1; }

ObjEscalator::ObjEscalator(const System::MapdataGeoObj& gobj, u32 isReversed)
    : ObjExternKcl(gobj), mEscalatorId(MapObjManager::spInstance->mObjFlow->getObjectIdByName("escalator")),
      mFirstPosition(mPosition), mFirstRotation(getRotation()), mStep(0.0f) {
  mFirstStopTime = gobj.getSetting(2) * 60;
  mSecondStopTime = gobj.getSetting(4) * 60;
  mSpeeds[0] = (isReversed ? -1 : 1) * (0.15f * gobj.getSetting(1) / 100.0f);
  mSpeeds[1] = (isReversed ? -1 : 1) * (0.15f * gobj.getSetting(3) / 100.0f);
  mSpeeds[2] = (isReversed ? -1 : 1) * (0.15f * gobj.getSetting(5) / 100.0f);

  EGG::Matrix34f mtx;
  mtx.makeR(mFirstRotation);
  EGG::Vector3f stepSize(0.0f, sStepHeight, sStepDepth);
  mStepSize = mtx.multVector(stepSize);
  mMaxY = mFirstPosition.y + 10.0f * (17.5f * sStepHeight);
  mMinY = mFirstPosition.y + 0.5f * (17.5f * sStepHeight);
}

void ObjEscalator::loadModels() {
  Object::loadModels();
  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
    mModels[0] = new ModelDirector(getDrawPriority(), 0);
    mModels[0]->load("escalatorA", mResFile, nullptr);
    mModels[1] = new ModelDirector(getDrawPriority(), 0);
    mModels[1]->load("escalatorB", mResFile, nullptr);
    mModels[2] = new ModelDirector(getDrawPriority(), 0);
    mModels[2]->load("escalatorA", mResFile, nullptr);
    mModels[3] = new ModelDirector(getDrawPriority(), 0);
    mModels[3]->load("escalatorB", mResFile, nullptr);
  } else {
    mModels[0] = new ModelDirector(getDrawPriority(), 0);
    mModels[0]->load("escalatorA-low", mResFile, nullptr);
    mModels[1] = new ModelDirector(getDrawPriority(), 0);
    mModels[1]->load("escalatorB-low", mResFile, nullptr);
    mModels[2] = new ModelDirector(getDrawPriority(), 0);
    mModels[2]->load("escalatorA-low", mResFile, nullptr);
    mModels[3] = new ModelDirector(getDrawPriority(), 0);
    mModels[3]->load("escalatorB-low", mResFile, nullptr);
  }
}

static inline void setModelScale(ModelDirector* model, f32 x, f32 y, f32 z) { model->setScale(EGG::Vector3f(x, y, z)); }

// The steps that leave at one end shrink while others grow at the other end
void ObjEscalator::updateModelMatrix() {
  Object::updateModelMatrix();
  EGG::Vector3f offset0 = Vec3_fromScale(mStepSize, 160.0f);
  EGG::Vector3f position0 = Vec3_add(mPosition, offset0);
  mModels[0]->setPosition(position0);
  EGG::Vector3f offset1 = Vec3_fromScale(mStepSize, 150.0f);
  EGG::Vector3f position1 = Vec3_add(mPosition, offset1);
  mModels[1]->setPosition(position1);
  if (0.0f <= mStep && mStep < 10.0f) {
    mModels[0]->setVisible(true);
    mModels[1]->setVisible(true);
    setModelScale(mModels[0], 1.0f, (10.0f - mStep) / 10.0f, 1.0f);
    setModelScale(mModels[1], 1.0f, 1.0f, 1.0f);
    mModels[2]->setVisible(true);
    mModels[3]->setVisible(true);
    {
      EGG::Vector3f back = Vec3_fromScale(mStepSize, 20.0f);
      EGG::Vector3f base = VEC3_sub(mPosition, back);
      EGG::Vector3f rise(0.0f, 25.0f - mStep, 0.0f);
      EGG::Vector3f offset = Vec3_scale(rise, 10.0f);
      EGG::Vector3f position = Vec3_add(base, offset);
      mModels[2]->setPosition(position);
    }
    {
      EGG::Vector3f back = Vec3_fromScale(mStepSize, 10.0f);
      EGG::Vector3f base = VEC3_sub(mPosition, back);
      EGG::Vector3f rise(0.0f, 15.0f - 1.5f * mStep, 0.0f);
      EGG::Vector3f offset = Vec3_scale(rise, 10.0f);
      EGG::Vector3f position = Vec3_add(base, offset);
      mModels[3]->setPosition(position);
    }
    setModelScale(mModels[2], 1.0f, 0.0f, 1.0f);
    setModelScale(mModels[3], 1.0f, mStep / 10.0f, 1.0f);
  } else if (mStep < 20.0f) {
    mModels[0]->setVisible(false);
    mModels[1]->setVisible(true);
    setModelScale(mModels[1], 1.0f, (20.0f - mStep) / 10.0f, 1.0f);
    mModels[2]->setVisible(true);
    mModels[3]->setVisible(false);
    {
      EGG::Vector3f back = Vec3_fromScale(mStepSize, 20.0f);
      EGG::Vector3f base = VEC3_sub(mPosition, back);
      EGG::Vector3f rise(0.0f, 30.0f - 1.5f * mStep, 0.0f);
      EGG::Vector3f offset = Vec3_scale(rise, 10.0f);
      EGG::Vector3f position = Vec3_add(base, offset);
      mModels[2]->setPosition(position);
    }
    setModelScale(mModels[2], 1.0f, (mStep - 10.0f) / 10.0f, 1.0f);
  } else {
    mModels[0]->setVisible(false);
    mModels[1]->setVisible(false);
    mModels[2]->setVisible(true);
    mModels[3]->setVisible(true);
    setModelScale(mModels[2], 1.0f, 0.0f, 1.0f);
    setModelScale(mModels[3], 1.0f, 0.0f, 1.0f);
  }
}

void ObjEscalator::onStart() {
  EGG::Matrix34f mtx;
  mtx.makeRT(mFirstRotation, mFirstPosition);
  mModels[0]->setMtx(mtx);
  mModels[1]->setMtx(mtx);
  mModels[2]->setMtx(mtx);
  mModels[3]->setMtx(mtx);
  linkSound(0);
}

void ObjEscalator::update() {
  u32 time = System::RaceManager::spInstance->timer;
  EGG::Vector3f velocity = Vec3_fromScale(mStepSize, calcSpeed(time));
  setVelocity(velocity);
  mStep = calcStep(time);
  EGG::Vector3f offset = Vec3_scale(mStepSize, mStep);
  setPosition(Vec3_add(mFirstPosition, offset));
  if (time == mFirstStopTime) {
    startSoundLimited(SOUND_ESCALATOR_TURN, 0.0f);
  } else if (time == mSecondStopTime) {
    startSoundLimited(SOUND_ESCALATOR_TURN, 0.0f);
  }
  holdSoundLimited(SOUND_ESCALATOR_MOVE, 0.0f);
}

const EGG::Matrix34f& ObjEscalator::getTransformAt(u32 timeOffset) {
  s32 time = System::RaceManager::spInstance->timer - timeOffset;
  EGG::Vector3f offset = Vec3_scale(mStepSize, calcStep(time));
  EGG::Vector3f position = Vec3_add(mFirstPosition, offset);
  mPastTransform.makeRT(getRotation(), position);
  return mPastTransform;
}

static inline s32 minimum(s32 a, s32 b) { return a < b ? a : b; }

f32 ObjEscalator::calcStep(s32 time) {
  // Speeding up, moving evenly and braking, for the parts before, between and after the two stops
  s32 frames[7];
  frames[0] = minimum(time, mFirstStopTime - sBrakeFrames);
  frames[1] = minimum(time - (mFirstStopTime - sBrakeFrames), sBrakeFrames);
  frames[2] = minimum(time - (mFirstStopTime + sWaitFrames), sBrakeFrames);
  frames[3] = minimum(time - (sBrakeFrames + (mFirstStopTime + sWaitFrames)),
                       (mSecondStopTime - sBrakeFrames) - (sBrakeFrames + (mFirstStopTime + sWaitFrames)));
  frames[4] = minimum(time - (mSecondStopTime - sBrakeFrames), sBrakeFrames);
  frames[5] = minimum(time - (mSecondStopTime + sWaitFrames), sBrakeFrames);
  frames[6] = time - (sBrakeFrames + (mSecondStopTime + sWaitFrames));
  for (int i = 0; i < 7; i++) {
    if (frames[i] < 0) {
      frames[i] = 0;
    }
  }
  f64 steps = frames[6] * mSpeeds[2] +
              (frames[5] * (0.5 * frames[5] * mSpeeds[2]) / sBrakeFrames +
               (0.5 * frames[4] * (mSpeeds[1] + mSpeeds[1] * (1.0f - frames[4] / sBrakeFrames)) +
                (frames[3] * mSpeeds[1] +
                 (frames[2] * (0.5 * frames[2] * mSpeeds[1]) / sBrakeFrames +
                  (frames[0] * mSpeeds[0] +
                   0.5 * frames[1] * (mSpeeds[0] + mSpeeds[0] * (1.0f - frames[1] / sBrakeFrames)))))));
  f32 height = (s32)(10.0f * (f32)steps) % 200;
  if (height < 0.0f) {
    height += 200.0f;
  }
  return height / 10.0f;
}

f32 ObjEscalator::calcSpeed(s32 time) {
  if (time < mFirstStopTime - sBrakeFrames) {
    return mSpeeds[0];
  }
  if (time < mFirstStopTime) {
    return mSpeeds[0] * (mFirstStopTime - time) / sBrakeFrames;
  }
  if (time <= mFirstStopTime + sWaitFrames) {
    return 0.0f;
  }
  if (time < sBrakeFrames + (mFirstStopTime + sWaitFrames)) {
    return mSpeeds[1] * (time - (mFirstStopTime + sWaitFrames)) / sBrakeFrames;
  }
  if (time < mSecondStopTime - sBrakeFrames) {
    return mSpeeds[1];
  }
  if (time < mSecondStopTime) {
    return mSpeeds[1] * (mSecondStopTime - time) / sBrakeFrames;
  }
  if (time <= mSecondStopTime + sWaitFrames) {
    return 0.0f;
  }
  if (time < sBrakeFrames + (mSecondStopTime + sWaitFrames)) {
    return mSpeeds[2] * (time - (mSecondStopTime + sWaitFrames)) / sBrakeFrames;
  }
  return mSpeeds[2];
}

static inline void setRoadVelocity(Field::ColInfo* info, f32 distance, const EGG::Vector3f& velocity) {
  bool closer;
  if (distance > info->_50) {
    info->_50 = distance;
    closer = true;
  } else {
    closer = false;
  }
  if (closer) {
    info->_3c = velocity;
  }
}

bool ObjEscalator::checkSphereFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius,
                                           u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
  EGG::Vector3f velocity = lbl_802A4100;
  s32 time = System::RaceManager::spInstance->timer - start;
  updateCollisionMatrix(start);
  Field::DrivableColInfo* drivableColInfo = colInfo->drivableColInfo;
  if (drivableColInfo && drivableColInfo->isDrivable(this)) {
    if (isInRange(pos.y)) {
      velocity = Vec3_fromScale(mStepSize, calcSpeed(time));
    } else {
      velocity = Vec3_fromScale(mStepSize, calcSpeed(time));
      drivableColInfo->flags |= 4;
    }
    setRoadVelocity(colInfo, 100.0f, velocity);
    return true;
  }
  if (!isInRange(pos.y) || !mColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
      !Field::lookupCollisionEntry(typeMaskOut, KCL_TYPE_MOVING_ROAD)) {
    return false;
  }
  velocity = Vec3_fromScale(mStepSize, calcSpeed(time));
  setRoadVelocity(colInfo, Field::closestCollisionEntry->dist, velocity);
  if (drivableColInfo && !drivableColInfo->hasDrivable()) {
    drivableColInfo->set(this, Field::closestCollisionEntry->dist);
  }
  return true;
}

bool ObjEscalator::checkSphereCachedFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius,
                                                 u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
  EGG::Vector3f velocity = lbl_802A4100;
  s32 time = System::RaceManager::spInstance->timer - start;
  updateCollisionMatrix(start);
  Field::DrivableColInfo* drivableColInfo = colInfo->drivableColInfo;
  if (drivableColInfo && drivableColInfo->isDrivable(this)) {
    if (isInRange(pos.y)) {
      velocity = Vec3_fromScale(mStepSize, calcSpeed(time));
    } else {
      velocity = Vec3_fromScale(mStepSize, calcSpeed(time));
      drivableColInfo->flags |= 4;
    }
    setRoadVelocity(colInfo, 100.0f, velocity);
    return true;
  }
  if (!isInRange(pos.y) || !mColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
      !Field::lookupCollisionEntry(typeMaskOut, KCL_TYPE_MOVING_ROAD)) {
    return false;
  }
  velocity = Vec3_fromScale(mStepSize, calcSpeed(time));
  setRoadVelocity(colInfo, Field::closestCollisionEntry->dist, velocity);
  if (drivableColInfo && !drivableColInfo->hasDrivable()) {
    drivableColInfo->set(this, Field::closestCollisionEntry->dist);
  }
  return true;
}

ObjEscalatorGroup::ObjEscalatorGroup(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj),
                                     mFirstStopTime(gobj.getSetting(2) * 60), mSecondStopTime(gobj.getSetting(4) * 60),
      mFirstRotation(getRotation()) {
  mIsRight = gobj.getSetting(1) > 0;
  EGG::Vector3f centerOffset(0.0f, 510.0f, 50.0f);
  EGG::Vector3f center = Vec3_add(mPosition, centerOffset);
  setPosition(center);
  setScale(1.75f);
  mRight = new ObjEscalator(gobj, false);
  mLeft = new ObjEscalator(gobj, true);
  EGG::Vector3f rightOffset(1465.0f, -510.0f, -50.0f);
  EGG::Vector3f rightRotated = getTransform().multVector33(rightOffset);
  EGG::Vector3f right = Vec3_add(mPosition, rightRotated);
  mRight->mFirstPosition = right;
  EGG::Vector3f leftOffset(-1465.0f, -510.0f, -50.0f);
  EGG::Vector3f leftRotated = getTransform().multVector33(leftOffset);
  EGG::Vector3f left = Vec3_add(mPosition, leftRotated);
  mLeft->mFirstPosition = left;
  mRight->init();
  mLeft->init();
}

void ObjEscalatorGroup::onStart() {
  mModel->getAnmDirector()->play(ANIMATION_WAIT, 0.0f, 1.0f);
  mModel->getAnmDirector()->setBlendStep(ANM_TYPE_CHR, 0.025f);
  setRotationY(mFirstRotation.y + 0.5 * 3.1415927f * getSide(mIsRight));
  mSound = new Audio::ObjectActor();
  linkSound(getId() + 10000);
}

void ObjEscalatorGroup::update() {
  s32 time = System::RaceManager::spInstance->timer;
  s32 current = mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->mIdx;
  s32 animation;
  if (time < mFirstStopTime - sBrakeFrames) {
    animation = ANIMATION_POINT;
  } else if (time < mFirstStopTime) {
    animation = turnBack(mIsRight);
  } else if (time <= mFirstStopTime + sWaitFrames) {
    setRotationY(mFirstRotation.y);
    animation = ANIMATION_WAIT;
  } else if (time < sBrakeFrames + (mFirstStopTime + sWaitFrames)) {
    if (current == ANIMATION_POINT) {
      animation = ANIMATION_POINT;
    } else {
      animation = turnAway(!mIsRight);
    }
  } else if (time < mSecondStopTime - sBrakeFrames) {
    animation = ANIMATION_POINT;
  } else if (time < mSecondStopTime) {
    animation = turnBack(!mIsRight);
  } else if (time <= mSecondStopTime + sWaitFrames) {
    animation = ANIMATION_WAIT;
    setRotationY(mFirstRotation.y);
  } else if (time < sBrakeFrames + (mSecondStopTime + sWaitFrames)) {
    if (current == ANIMATION_POINT) {
      animation = ANIMATION_POINT;
    } else {
      animation = turnAway(mIsRight);
    }
  } else {
    animation = ANIMATION_POINT;
  }
  if (animation != mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->mIdx) {
    mModel->getAnmDirector()->playBlend(animation, false, 0.0f, 1.0f);
  }
}
static inline f32 clamp(f32 value, f32 low, f32 high) {
  if (value < low) {
    value = low;
  } else if (value > high) {
    value = high;
  }
  return value;
}

static inline f32 getTurnAngle(f32 frame) { return 0.5 * (3.1415927f * (clamp(frame, 0.0f, 14.0f) / 14.0f)); }

s32 ObjEscalatorGroup::turnAway(bool isRight) {
  f32 frame = mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->getFrame();
  s32 current = mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->mIdx;
  if (current == ANIMATION_WAIT) {
    return ANIMATION_TURN;
  }
  if (current == ANIMATION_TURN && 24.0f <= frame) {
    return ANIMATION_POINT;
  }
  f32 angle = getTurnAngle(frame - 10.0f);
  if (0.0f != angle) {
    setRotationY(mFirstRotation.y + angle * getSide(isRight));
  }
  return ANIMATION_TURN;
}

s32 ObjEscalatorGroup::turnBack(bool isRight) {
  s32 current = mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->mIdx;
  if (current == ANIMATION_POINT) {
    mIsTurnDone = false;
  } else if (!mIsTurnDone) {
    f32 angle = getTurnAngle(14.0f - mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->getFrame());
    if (0.0f == angle) {
      mIsTurnDone = true;
    }
    setRotationY(mFirstRotation.y + angle * getSide(isRight));
  } else {
    setRotationY(mFirstRotation.y);
  }
  return ANIMATION_WAIT;
}

#pragma legacy_struct_alignment on
