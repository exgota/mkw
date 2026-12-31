// Pieces of the volcano ground in Grumble Volcano that shake, crack and fall at a fixed time of the race.
// Class layout from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Objects/KCL/ExternalKCL/VolcanoPiece.hpp
#pragma legacy_struct_alignment off
#include "geo/ObjVolcanoPiece.hpp"

#include <stdio.h>

#include "camera/CameraManager.hpp"
#include "system/ResourceManager.hpp"

extern "C" void startShake__13CameraManagerFP8ClipInfolll(CameraManager* cameraManager, ClipInfo* clipInfo, u32 arg2, u32 arg3, u32 arg4);

static s32 sVolcanoPieceFallTime = 900;

static inline Field::DrivableColInfo* getDrivableColInfo(Field::ColInfo* colInfo) { return colInfo->drivableColInfo; }

ObjVolcanoPiece::ObjVolcanoPiece(const System::MapdataGeoObj& gobj)
    : ObjExternKcl(gobj), mStartPosition(mPosition), mStartRotation(getRotation()) {
  0.0f;
  mFallSpeed = 10.0f;
  snprintf(mFileName, sizeof(mFileName), "VolcanoPiece%d", gobj.getSetting(0));

  // Every engine class has its own times
  u8 restSetting = 1;
  u8 shakeSetting = 2;
  const System::RaceConfig::Settings& settings = System::RaceConfig::spInstance->mRaceScenario.mSettings;
  switch ((s32)settings.mEngineClass) {
  case 1:
    restSetting = 3;
    shakeSetting = 4;
    break;
  case 0:
    restSetting = 5;
    shakeSetting = 6;
    break;
  }
  if (settings.mCourseId == 0x21) {
    restSetting = 1;
    shakeSetting = 2;
  }

  mShakeStart = gobj.getSetting(restSetting) * 60;
  mShakeEnd = mShakeStart + gobj.getSetting(shakeSetting) * 60;
  mFallStart = mShakeEnd + gobj.getSetting(7) + 1;
}

void ObjVolcanoPiece::loadCollision() {
  ObjExternKcl::loadCollision();

  char path[0x80];
  snprintf(path, sizeof(path), "%sb.kcl", getSubFileName());
  void* file = System::ResourceManager::getInstance()->getFile(1, path, nullptr);
  if (file) {
    mColMgrB = new Field::ObjColManager(*static_cast<const Field::KCollisionHeader*>(file));
  }
  snprintf(path, sizeof(path), "%sc.kcl", getSubFileName());
  file = System::ResourceManager::getInstance()->getFile(1, path, nullptr);
  if (file) {
    mColMgrC = new Field::ObjColManager(*static_cast<const Field::KCollisionHeader*>(file));
  }

  EGG::Matrix34f mtx;
  mtx.makeRT(mStartRotation, mStartPosition);
  EGG::Matrix34f mtxInv;
  mtx.inverseTo(mtxInv);
  mColMgr->setMtx(mtx, mtxInv);
  if (mColMgrB) {
    mColMgrB->setMtx(mtx, mtxInv);
  }
  if (mColMgrC) {
    mColMgrC->setMtx(mtx, mtxInv);
  }
  mColMgr->setScale(mScale.y);
  if (mColMgrB) {
    mColMgrB->setScale(mScale.y);
  }
  if (mColMgrC) {
    mColMgrC->setScale(mScale.y);
  }
}

void ObjVolcanoPiece::updateCollisionMatrix(u32 timeOffset) {
  f32 time = System::RaceManager::spInstance->timer - timeOffset;
  State state = calcState(time);
  setState(state);
  if (state == STATE_REST || state == STATE_GONE) {
    return;
  }

  EGG::Vector3f velocity;
  EGG::Matrix34f mtx;
  mtx.copyFrom(calcTransform(&velocity, timeOffset));
  EGG::Matrix34f mtxInv;
  mtx.inverseTo(mtxInv);
  mColMgr->setMtx(mtx, mtxInv);
  if (mColMgrB) {
    mColMgrB->setMtx(mtx, mtxInv);
  }
  setVelocity(velocity);
}

void ObjVolcanoPiece::updateCollisionScale(u32 timeOffset) {
  f32 time = System::RaceManager::spInstance->timer - timeOffset;
  State state = calcState(time);
  setState(state);
  if (state == STATE_REST || state == STATE_GONE) {
    return;
  }

  f32 scale = getScaleYAt(timeOffset);
  mColMgr->setScale(scale);
  if (mColMgrB) {
    mColMgrB->setScale(scale);
  }
}

const EGG::Matrix34f& ObjVolcanoPiece::calcTransform(EGG::Vector3f* velocity, u32 timeOffset) {
  f32 time = System::RaceManager::spInstance->timer - timeOffset;
  f32 height = calcHeight(time);
  if (velocity) {
    f32 previousHeight = calcHeight(time - 1.0f);
    velocity->set(0.0f, height - previousHeight, 0.0f);
  }
  EGG::Vector3f position(mStartPosition.x, height, mStartPosition.z);
  mMatrix.makeRT(getRotation(), position);
  return mMatrix;
}

ObjVolcanoPiece::State ObjVolcanoPiece::calcState(s32 time) {
  if (time < mShakeStart) {
    return STATE_REST;
  }
  if (time < mShakeEnd) {
    return STATE_SHAKE;
  }
  if (time < mFallStart) {
    return STATE_CRACK;
  }
  if (time < mFallStart + sVolcanoPieceFallTime) {
    return STATE_FALL;
  }
  return STATE_GONE;
}

f32 ObjVolcanoPiece::calcStateTime(s32 time) {
  if (time < mShakeStart) {
    return time;
  }
  if (time < mShakeEnd) {
    return time - mShakeStart;
  }
  if (time < mFallStart) {
    return time - mShakeEnd;
  }
  if (time < mFallStart + sVolcanoPieceFallTime) {
    return time - mFallStart;
  }
  return time - mFallStart - sVolcanoPieceFallTime;
}

f32 ObjVolcanoPiece::calcHeight(s32 time) {
  f32 height = mStartPosition.y;
  switch (calcState(time)) {
  case STATE_SHAKE: {
    s32 step = (s32)calcStateTime(time) % 8 + 1;
    if (step > 4) {
      step = 4 - step;
    }
    height += step * 5;
    break;
  }
  case STATE_FALL:
    height -= mFallSpeed * (s32)calcStateTime(time);
    break;
  case STATE_GONE:
    height -= mFallSpeed * sVolcanoPieceFallTime;
    break;
  }
  return height;
}

void ObjVolcanoPiece::onCrack() {}

void ObjVolcanoPiece::update() {
  f32 time = System::RaceManager::spInstance->timer;
  switch (calcState(time)) {
  case STATE_SHAKE:
    if (getId() == 0x20d) {
      holdSoundLimited(0x2ff, 0.0f);
    } else {
      holdSoundLimited(0x2d1, 0.0f);
    }
    break;
  case STATE_CRACK:
    if (0.0f == calcStateTime(time)) {
      if (getClipInfo()) {
        startShake__13CameraManagerFP8ClipInfolll(CameraManager::spInstance, getClipInfo(), 2, 1, 44);
      }
      startSoundLimited(0x2d2, 0.0f);
      onCrack();
    }
    // fall through
  case STATE_FALL:
    if (getId() != 0x20d) {
      holdSoundLimited(0x2d3, 0.0f);
    }
    if (sVolcanoPieceFallTime - 1 == calcStateTime(time)) {
      updateCollisionMatrix(0);
    }
    break;
  case STATE_GONE:
    setVisible(false);
    if (getClipInfo()) {
      getClipInfo()->hide();
    }
    break;
  }

  EGG::Vector3f velocity;
  setTransformAndPosition(calcTransform(&velocity, 0));
  setVelocity(velocity);
}

bool ObjVolcanoPiece::checkSphereFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                                              Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
  State state = calcState(System::RaceManager::spInstance->timer - start);
  setState(state);
  Field::DrivableColInfo* objInfo = getDrivableColInfo(colInfo);
  updateCollisionMatrix(start);

  if (objInfo) {
    if (!objInfo->isDrivable(this) && !objInfo->hasDrivable()) {
      if (checkSphereFullPushState(state, pos, prevPos, radius, typeMask, colInfo, typeMaskOut)) {
        Field::lookupCollisionEntry(typeMaskOut, 0xffffffff);
        objInfo->set(this, Field::closestCollisionEntry->dist);
        return true;
      }
      return false;
    }
    return false;
  }
  return checkSphereFullPushState(state, pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}

bool ObjVolcanoPiece::checkSphereCachedFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask,
                                              Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
  State state = calcState(System::RaceManager::spInstance->timer - start);
  setState(state);
  Field::DrivableColInfo* objInfo = getDrivableColInfo(colInfo);
  updateCollisionMatrix(start);

  if (objInfo) {
    if (!objInfo->isDrivable(this) && !objInfo->hasDrivable()) {
      if (checkSphereCachedFullPushState(state, pos, prevPos, radius, typeMask, colInfo, typeMaskOut)) {
        Field::lookupCollisionEntry(typeMaskOut, 0xffffffff);
        objInfo->set(this, Field::closestCollisionEntry->dist);
        return true;
      }
      return false;
    }
    return false;
  }
  return checkSphereCachedFullPushState(state, pos, prevPos, radius, typeMask, colInfo, typeMaskOut);
}
