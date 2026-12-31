#include "geo/course/ObjVeniceNami.hpp"

#include "geo/MapObjManager.hpp"
#include "geo/obj/SphereTest.hpp"
#include "model/ModelDirector.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

#include <nw4r/math/mathTriangular.hpp>

static s16 sWavePeriod = 400;
/// The sand dries this many frames after the wave has left.
static s16 sSandDelay = 28;
static f32 sWavesOffset = 10.0f;
static f32 sDarkOffset = -260.0f;
f32 ObjVeniceNami::sWaveHeight = 80.0f;

static inline f32 sinRad(f32 angle) { return nw4r::math::SinFIdx(40.743664f * angle); }

ObjVeniceNami::ObjVeniceNami(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {
  mStartHeight = mPosition.y;
  mSpeed = gobj.getSetting(0) / 100.0f;
  mFirstLevel = gobj.getSetting(2);
  mFirstPause = gobj.getSetting(3);
  mSecondLevel = gobj.getSetting(4);
  mSecondPause = gobj.getSetting(5);
  mLastLevel = gobj.getSetting(1);
  mSlowSpeed = gobj.getSetting(6) / 100.0f;
  mHeight = mFirstLevel;
  mFirstMove = mFirstLevel / mSpeed;
  mSecondMove = (mSecondLevel - (mFirstLevel + mFirstPause * mSlowSpeed)) / mSpeed;
  mThirdMove = (mLastLevel - (mSecondLevel + mSecondPause * mSlowSpeed)) / mSpeed;
  MapObjManager::spInstance->mWater = this;
}

void ObjVeniceNami::loadModels() {
  Object::loadModels();
  if (getClipInfo()) {
    mDark = new ModelDirector(14, getClipInfo(), 0);
    mWaves = new ModelDirector(16, getClipInfo(), 0);
    if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
      mSand = new ModelDirector(13, getClipInfo(), 0);
    }
  } else {
    mDark = new ModelDirector(14, 0);
    mWaves = new ModelDirector(16, 0);
    if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
      mSand = new ModelDirector(13, 0);
    }
  }
  mDark->load("venice_dark", mResFile, nullptr);
  mWaves->load("venice_nami", mResFile, nullptr);
  if (mSand) {
    mSand->load("venice_sand", mResFile, nullptr);
  }
}

void ObjVeniceNami::loadAnimations() {
  mWaves->linkAnimation(0, mResFile, "venice_nami", ANM_TYPE_TEX_SRT, false, nullptr, 9);
  mModel->linkAnimation(0, mResFile, "venice_tex", ANM_TYPE_TEX_SRT, false, nullptr, 9);
  mWaves->prepareAllAnimations();
  mModel->prepareAllAnimations();
}

void ObjVeniceNami::updateModelMatrix() {
  Object::updateModelMatrix();
  updateMatrix();
  EGG::Matrix34f mtx = mTransform;
  f32 wave = getWave(mTimer);
  f32 height = calcHeight(mTimer);
  mtx.mtx[1][3] = height + wave + sDarkOffset;
  mDark->setMtx(mtx);
  mtx.mtx[1][3] = height + wave + sWavesOffset;
  mWaves->setMtx(mtx);

  s32 sandTimer = mTimer % sWavePeriod;
  if (sandTimer > 0.25f * sWavePeriod) {
    sandTimer = (mTimer + sWavePeriod - sSandDelay) % sWavePeriod;
  }
  if (mSand) {
    f32 water = wave + sWavesOffset;
    f32 sand = getWave(sandTimer);
    mtx.mtx[1][3] = height + (sand > water ? sand : water);
    mSand->setMtx(mtx);
  }
}

void ObjVeniceNami::update() {
  mTimer = System::RaceManager::spInstance->timer;
  updateMatrix();
  EGG::Matrix34f mtx = mTransform;
  f32 wave = getWave(mTimer);
  f32 height = calcHeight(mTimer);
  mtx.mtx[1][3] = height + wave;
  setTransformAndPosition(mtx);
}

f32 ObjVeniceNami::calcHeight(s32 timer) {
  if (timer < mFirstMove) {
    mHeight = mStartHeight + timer * mSpeed;
  } else if (timer < mFirstMove + mFirstPause) {
    mHeight = mStartHeight + mFirstLevel + mSlowSpeed * (timer - mFirstMove);
  } else if (timer < mFirstMove + mFirstPause + mSecondMove) {
    mHeight = mStartHeight + mFirstLevel + mFirstPause * mSlowSpeed +
              mSpeed * (timer - (mFirstMove + mFirstPause));
  } else if (timer < mFirstMove + mFirstPause + mSecondMove + mSecondPause) {
    mHeight = mStartHeight + mSecondLevel + mSlowSpeed * (timer - (mFirstMove + mFirstPause + mSecondMove));
  } else if (timer < mFirstMove + mFirstPause + mSecondMove + mSecondPause + mThirdMove) {
    mHeight = mStartHeight + mSecondLevel + mSecondPause * mSlowSpeed +
              mSpeed * (timer - (mFirstMove + mFirstPause + mSecondMove + mSecondPause));
  } else {
    mHeight = mStartHeight + mLastLevel;
  }
  return mHeight;
}

f32 ObjVeniceNami::getWave(s32 timer) const {
  return sWaveHeight * sinRad(3.1415927f * (timer % sWavePeriod * 2) / sWavePeriod);
}
