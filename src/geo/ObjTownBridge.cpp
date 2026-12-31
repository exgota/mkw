// The bascule bridges of Delfino Square, which open and close in a fixed cycle.
// Class layout and most names from Pulsar (Objects/KCL/ExternalKCL/TownBridgeDS.hpp).
#pragma legacy_struct_alignment off
#include <math.h>
#include <stdio.h>

#include "geo/ObjExternKcl.hpp"
#include "model/AnmDirector.hpp"
#include "system/ResourceManager.hpp"

extern "C" const EGG::Vector3f RKSystem_ey;

static f32 sTownBridgeLowAngle = 10.0f;
static f32 sTownBridgeMiddleAngle = 30.0f;

namespace Field {

// Every original file that includes the header of this function starts its constants with 0. The link drops this copy.
__declspec(weak) EGG::Vector3f getColumn(const EGG::Matrix34f& mtx, int column) {
  0.0f;
  f32 x = mtx.mtx[0][column];
  f32 y = mtx.mtx[1][column];
  f32 z = mtx.mtx[2][column];
  return EGG::Vector3f(x, y, z);
}

}

class ObjTownBridge : public GeoObj::ObjExternKcl {
public:
  enum State { STATE_RISING, STATE_UP, STATE_DESCENDING, STATE_DOWN };

  explicit ObjTownBridge(const System::MapdataGeoObj& gobj);
  virtual ~ObjTownBridge() {}

  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const EGG::Matrix34f& getTransformAt(u32 timeOffset) {
    s32 time = System::RaceManager::spInstance->timer - timeOffset;
    EGG::Vector3f rotation(mStartRotation);
    f32 angle;
    f32 frame;
    calcAngleAndFrame(time, angle, frame);
    rotation.z = 3.1415927f * angle / 180.0f;
    mTransformAt.makeRT(rotation, mPosition);
    return mTransformAt;
  }
  virtual void loadAnimations() {
    const char* names[2] = {getSubFileName(), getSubFileName()};
    AnmType types[2] = {ANM_TYPE_CHR, ANM_TYPE_TEX_SRT};
    linkAnimations(names, types, 2, nullptr);
    mModel->prepareAllAnimations();
  }
  virtual f32 getMoveRange() { return 500.0f; }
  virtual bool areItemsAllowed() { return true; }
  virtual f32 vf108() { return 100.0f; }
  virtual s32 vf11c(Field::DrivableColInfo* colInfo) { return 0; }

  virtual void loadCollision();
  virtual void update();
  virtual void calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const EGG::Vector3f& otherPos);
  virtual void updateOtherEntityPosWithRot(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos, EGG::Vector3f& otherDir);

private:
  f32 calcAngle(s32 time);
  State calcState(s32 time);
  f32 calcStateTime(s32 time);

  void setRotationZ(f32 angle) {
    mDirtyFlags |= DIRTY_ROTATION;
    bool& usesRotation = mUsesRotation;
    if (!usesRotation) {
      f32 x = getRotation().x;
      f32 y = getRotation().y;
      setRotation(x, y, 3.1415927f * angle / 180.0f);
    }
    mRotation.z = 3.1415927f * angle / 180.0f;
  }
  void calcAngleAndFrame(s32 time, f32& angle, f32& frame) {
    angle = calcAngle(time);
    if (angle < -45.0f) {
      angle = -45.0f;
    } else if (angle > 45.0f) {
      angle = 45.0f;
    }
    frame = 89.0f * fabsf(angle) / 45.0f;
    if (frame < 0.0f) {
      frame = 0.0f;
    } else if (frame > 89.0f) {
      frame = 89.0f;
    }
  }

  EGG::Vector3f mStartRotation;       // 0x104
  bool mIsReversed;                   // 0x110
  f32 mAngle;                         // 0x114
  s32 mMoveTime;                      // 0x118
  s32 mUpTime;                        // 0x11c
  s32 mDownTime;                      // 0x120
  s32 mCycleTime;                     // 0x124
  State mState;                       // 0x128
  EGG::Matrix34f mTransformAt;        // 0x12c
  Field::ObjColManager* mHighColMgr;  // 0x15c
  Field::ObjColManager* mMiddleColMgr; // 0x160
  Field::ObjColManager* mLowColMgr;   // 0x164
};

ObjTownBridge::ObjTownBridge(const System::MapdataGeoObj& gobj) : ObjExternKcl(gobj) {
  mStartRotation = getRotation();
  mIsReversed = getRotation().y < 0.0f;
  mAngle = gobj.getSetting(0);
  mMoveTime = gobj.getSetting(1);
  mUpTime = gobj.getSetting(2);
  mDownTime = gobj.getSetting(3);
  mCycleTime = mMoveTime * 2 + mUpTime + mDownTime;
  mState = STATE_RISING;
}

void ObjTownBridge::loadCollision() {
  ObjExternKcl::loadCollision();

  char path[0x80];
  snprintf(path, sizeof(path), "%s2.kcl", getSubFileName());
  void* file = System::ResourceManager::getInstance()->getFile(1, path, nullptr);
  if (!file) {
    snprintf(path, sizeof(path), "%s2.kcl", getBrresName());
    file = System::ResourceManager::getInstance()->getFile(1, path, nullptr);
  }
  mMiddleColMgr = new Field::ObjColManager(*static_cast<const Field::KCollisionHeader*>(file));

  snprintf(path, sizeof(path), "%s3.kcl", getSubFileName());
  file = System::ResourceManager::getInstance()->getFile(1, path, nullptr);
  if (!file) {
    snprintf(path, sizeof(path), "%s3.kcl", getBrresName());
    file = System::ResourceManager::getInstance()->getFile(1, path, nullptr);
  }
  mLowColMgr = new Field::ObjColManager(*static_cast<const Field::KCollisionHeader*>(file));
  mHighColMgr = mColMgr;
}

void ObjTownBridge::update() {
  s32 time = System::RaceManager::spInstance->timer;
  f32 angle;
  f32 frame;
  calcAngleAndFrame(time, angle, frame);
  mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setFrameAndUpdateRate(frame);

  if (fabsf(angle) <= sTownBridgeLowAngle) {
    mColMgr = mLowColMgr;
  } else if (fabsf(angle) <= sTownBridgeMiddleAngle) {
    mColMgr = mMiddleColMgr;
  } else {
    mColMgr = mHighColMgr;
  }
  setRotationZ(angle);

  State state = calcState(time);
  if (mState != state) {
    if (state == STATE_UP || state == STATE_DOWN) {
      startSoundLimited(0x385, 0.0f);
    }
    mState = state;
  }
  if (mState == STATE_RISING || mState == STATE_DESCENDING) {
    holdSoundLimited(0x384, 0.0f);
  }
}

f32 ObjTownBridge::calcAngle(s32 time) {
  switch (calcState(time)) {
  case STATE_UP:
    return mAngle * (mIsReversed ? -1 : 1);
  case STATE_DOWN:
    return 0.0f;
  case STATE_RISING: {
    s32 stateTime = calcStateTime(time);
    return mAngle * (stateTime * (mIsReversed ? -1 : 1)) / mMoveTime;
  }
  case STATE_DESCENDING: {
    s32 stateTime = calcStateTime(time);
    return mAngle * ((mIsReversed ? -1 : 1) * (mMoveTime - stateTime)) / mMoveTime;
  }
  }
  return 0.0f;
}

ObjTownBridge::State ObjTownBridge::calcState(s32 time) {
  s32 cycleTime = time % mCycleTime;
  State state;
  if (cycleTime < mMoveTime) {
    state = STATE_RISING;
  } else if (cycleTime < mMoveTime + mUpTime) {
    state = STATE_UP;
  } else if (cycleTime < mMoveTime + mUpTime + mMoveTime) {
    state = STATE_DESCENDING;
  } else {
    state = STATE_DOWN;
  }
  return state;
}

f32 ObjTownBridge::calcStateTime(s32 time) {
  s32 cycleTime = time % mCycleTime;
  if (cycleTime < mMoveTime) {
    return cycleTime;
  } else if (cycleTime < mMoveTime + mUpTime) {
    return cycleTime - mMoveTime;
  } else if (cycleTime < mMoveTime + mUpTime + mMoveTime) {
    return cycleTime - (mMoveTime + mUpTime);
  }
  return cycleTime - mMoveTime - mUpTime - mMoveTime;
}

void ObjTownBridge::calcOtherEntityDistance(Field::DrivableColInfo* colInfo, const EGG::Vector3f& otherPos) {
  s32 time = System::RaceManager::spInstance->timer;
  EGG::Vector3f rotation(mStartRotation);
  f32 angle;
  f32 frame;
  calcAngleAndFrame(time, angle, frame);
  rotation.z = 3.1415927f * angle / 180.0f;
  EGG::Matrix34f mtx;
  mtx.makeRT(rotation, mPosition);
  EGG::Matrix34f mtxInv;
  mtx.inverseTo(mtxInv);
  colInfo->distance = mtxInv.multVector(otherPos);
  colInfo->flags |= 0x40;
}

void ObjTownBridge::updateOtherEntityPosWithRot(Field::DrivableColInfo* colInfo, EGG::Vector3f& otherPos, EGG::Vector3f& otherDir) {
  s32 time = System::RaceManager::spInstance->timer;
  EGG::Vector3f rotation(mStartRotation);
  f32 angle;
  f32 frame;
  calcAngleAndFrame(time, angle, frame);
  rotation.z = 3.1415927f * angle / 180.0f;
  EGG::Matrix34f mtx;
  mtx.makeRT(rotation, mPosition);
  EGG::Matrix34f mtxR;
  mtxR.makeR(rotation);
  EGG::Vector3f distance(colInfo->distance);
  otherPos = mtx.multVector(distance);
  otherDir = mtxR.multVector(RKSystem_ey);
  otherDir.normalise2();
}
