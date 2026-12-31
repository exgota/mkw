#include "geo/ObjPsea.hpp"

#include <egg/math/eggMath.hpp>
#include <nw4r/math/mathTriangular.hpp>

#include "geo/obj/SphereTest.hpp"

/// Height of the water surface above the origin of the model
static f32 sSurfaceHeight = 9590.399f;

ObjPsea::ObjPsea(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "Psea1sand") {
  mTimer = 0;
  mPeriod = 1200;
  mTideHeight = 140.0f;
  mAngularSpeed = 6.2831855f / mPeriod;

  mSand = new ObjPsea1sand(gobj);
  mDark = new ObjPsea2dark(gobj);
  mWaves = new ObjPsea3nami(gobj);
  mSurface = new ObjPsea4tex(gobj);
  mReflections = new ObjPsea5spc(gobj);

  EGG::Vector3f offset = Vec3_scale(EGG::Vector3f(0.0f, 6.75f, 0.0f), 96.0f);
  mSand->setPosition(VEC3_sub(Vec3_add(mSand->mPosition, offset), Vec3_scale(EGG::Vector3f(0.0f, 0.5f, 0.0f), 96.0f)));
  mDark->setPosition(Vec3_add(mDark->mPosition, offset));
  mWaves->setPosition(Vec3_add(mWaves->mPosition, offset));
  mSurface->setPosition(Vec3_add(mSurface->mPosition, offset));
  mReflections->setPosition(Vec3_add(Vec3_add(mReflections->mPosition, offset), EGG::Vector3f(0.0f, 1.0f, 0.0f)));
  mSand->init();
  mDark->init();
  mWaves->init();
  mSurface->init();
  mReflections->init();

  mSand->mStartHeight = mSand->mPosition.y;
  mDark->mStartHeight = mDark->mPosition.y;
  mWaves->mStartHeight = mWaves->mPosition.y;
  mSurface->mStartHeight = mSurface->mPosition.y;
  mReflections->mStartHeight = mReflections->mPosition.y;

  MapObjManager::spInstance->mWater = this;
}

inline f32 ObjPsea::getTide() const { return mTideHeight * EGG::Mathf::sin(mAngularSpeed * mTimer); }

inline s32 ObjPsea::getSandTimer() const {
  s32 period = mPeriod;
  s32 quarter = period / 4;
  s32 timer = mTimer;
  if (timer <= quarter) {
    return timer;
  }
  if (timer <= quarter + 100) {
    return quarter;
  }
  if (timer <= period * 3 / 4 + 100) {
    return timer - 100;
  }
  return timer;
}

inline f32 ObjPsea::getSandTide() const {
  s32 sandTimer = getSandTimer();
  return mTideHeight * nw4r::math::SinFIdx(40.743664f * (mAngularSpeed * sandTimer));
}

void ObjPsea::update() {
  moveLayer(mDark);
  moveLayer(mReflections);
  moveLayer(mWaves);
  moveLayer(mSurface);
  mSand->setPositionY(mSand->mStartHeight + getSandTide());

  if (mTimer++ > mPeriod) {
    mTimer = 0;
  }
  setPositionY(mReflections->getPositionY() + sSurfaceHeight);
}
