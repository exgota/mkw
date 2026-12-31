// A spectator turns toward a nearby kart and claps as it passes.
#include "geo/ObjMonte.hpp"
#include "kart/KartObjectManager.hpp"

namespace Field {
EGG::Vector3f getColumn(const EGG::Matrix34f&, int);
}

extern "C" {
s32 fn_1_272754(const EGG::Vector3f&, f32);
int fn_1_272924(u8, const EGG::Vector3f&, f32);
#pragma explicit_zero_data on
extern float lbl_1_data_1CF00[2];
float lbl_1_data_1CF00[2] = {5.0f, 0.0f};
#pragma explicit_zero_data reset
}

ObjMonte::ObjMonte(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, nullptr) {
  mMode = gobj.getSetting(1);
  mWatchDistance = gobj.getSetting(2);
  mClapDistance = gobj.getSetting(3);
}

void ObjMonte::onStart() {
  mState = Idle;
  mModel->mAnmDirector->play(0, sObjMonteZero[0], 1.0f);
  linkSound(0);
  updateMatrix();
  mDirection = Field::getColumn(mTransform, 2);
  mDirection.normalise();
  mInitialDirection = mDirection;
}

void ObjMonte::update() {
  if (mMode == 1) {
    switch (mState) {
    case Idle: updateIdle(); break;
    case Watching: updateWatching(); break;
    case Clapping: updateClapping(); break;
    }
  }
}

void ObjMonte::updateIdle() {
  s32 index = fn_1_272754(mPosition, mWatchDistance);
  if (index >= 0) {
    mKart = Kart::KartObjectManager::spInstance->getObject(index);
    mState = Watching;
  }
  mDirection = Vec3_add(mDirection, Vec3_div(mInitialDirection, lbl_1_data_1CF00[0]));
  mDirection.normalise();
  setUpVector(mDirection);
}

void ObjMonte::updateWatching() {
  if (fn_1_272924(mKart->getPlayerIdx(), mPosition, mClapDistance)) {
    mState = Clapping;
    mModel->mAnmDirector->playBlend(1, true, sObjMonteZero[0], 1.0f);
  } else if (!fn_1_272924(mKart->getPlayerIdx(), mPosition, mWatchDistance)) {
    mState = Idle;
  }
  turnTowardKart();
}

void ObjMonte::updateClapping() {
  if (!fn_1_272924(mKart->getPlayerIdx(), mPosition, mClapDistance)) {
    mState = Watching;
    mModel->mAnmDirector->playBlend(0, true, sObjMonteZero[0], 1.0f);
  }
  turnTowardKart();
}

void ObjMonte::turnTowardKart() {
  EGG::Vector3f direction = VEC3_sub(mKart->getPos(), mPosition);
  direction.y = sObjMonteZero[0];
  direction.normalise();
  mDirection = Vec3_add(mDirection, Vec3_div(direction, lbl_1_data_1CF00[0]));
  mDirection.normalise();
  setUpVector(mDirection);
}
