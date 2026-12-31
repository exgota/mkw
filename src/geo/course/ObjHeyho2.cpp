#include "geo/course/ObjHeyho2.hpp"

#include "field/Rail.hpp"
#include "geo/obj/SphereTest.hpp"
#include "model/ModelDirector.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

extern "C" {
extern const EGG::Vector3f RKSystem_ey;
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f& a, const EGG::Vector3f& b);
}

static inline void setColumn(EGG::Matrix34f& mtx, int column, const EGG::Vector3f& v) {
  mtx.mtx[0][column] = v.x;
  mtx.mtx[1][column] = v.y;
  mtx.mtx[2][column] = v.z;
}

static s32 sLiftCount = 20;
static s32 sRiderCount = 2;

ObjHeyho2::ObjHeyho2(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {
  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount != 1) {
    sLiftCount = 10;
    sRiderCount = 1;
  }
  for (s32 i = 0; i < sLiftCount; i++) {
    mLifts[i] = new ObjHeyho2Lift(gobj, *this, i);
  }
}

void ObjHeyho2::onStart() {
  for (s32 i = 0; i < sLiftCount; i++) {
    mLifts[i]->init();
  }
}

ObjHeyho2Lift::ObjHeyho2Lift(const System::MapdataGeoObj& gobj, ObjHeyho2& parent, s32 index)
    : ObjectCollidable(gobj), mHasOtherModel(gobj.getSetting(0) == 1), mNextPoint(-1), mIndex(index), mSpeed(30.0f) {
  if (mIndex >= sLiftCount / 2) {
    mRiderCount = System::RaceManager::spInstance->random2->nextU32(sRiderCount + 1);
    for (s32 i = 0; i < sRiderCount; i++) {
      s32 seat;
      if (mRiderCount == 1) {
        seat = ObjHeyho2Rider::SEAT_MIDDLE;
      } else {
        seat = i == 0 ? ObjHeyho2Rider::SEAT_RIGHT : ObjHeyho2Rider::SEAT_LEFT;
      }
      mRiders[i] = new ObjHeyho2Rider(this, parent.mLifts[mIndex - sLiftCount / 2], seat);
      parent.mLifts[mIndex - sLiftCount / 2]->mRiders[i] = mRiders[i];
    }
  }
}

void ObjHeyho2Lift::onStart() {
  mRail->init(0, 0.0f);
  mRail->setSpeed(mSpeed);
  f32 spacing = mRail->getRailLength() / sLiftCount;
  f32 distance = 0.0f;
  while (distance < spacing * mIndex) {
    mRail->calc();
    distance += mRail->getSpeedPerFrame();
  }
  setPosition(mRail->getCurPos());
  if (mIndex >= sLiftCount / 2) {
    for (s32 i = 0; i < sRiderCount; i++) {
      mRiders[i]->onStart();
      if (mRiderCount <= i) {
        mRiders[i]->setVisible(false);
      }
    }
  }
}

void ObjHeyho2Lift::update() {
  mRail->calc();
  setPosition(mRail->getCurPos());
  if (mNextPoint != mRail->getNextPointIdx()) {
    EGG::Vector3f forward = mRail->getCurTangentDir();
    forward.y = 0.0f;
    forward.normalise();
    EGG::Vector3f right = VEC3_fromCross(RKSystem_ey, forward);
    EGG::Matrix34f mtx;
    setColumn(mtx, 0, right);
    setColumn(mtx, 1, RKSystem_ey);
    setColumn(mtx, 2, forward);
    setTransform(mtx);
    mNextPoint = mRail->getNextPointIdx();
  }
  if (mIndex >= sLiftCount / 2) {
    for (s32 i = 0; i < mRiderCount; i++) {
      mRiders[i]->update();
    }
  }
}

void ObjHeyho2Lift::updateModelMatrix() {
  mModel->setMtx(getTransform());
  if (mIndex >= sLiftCount / 2) {
    for (s32 i = 0; i < mRiderCount; i++) {
      mRiders[i]->updateModel();
    }
  }
}

ObjHeyho2Rider::ObjHeyho2Rider(ObjHeyho2Lift* lift, ObjHeyho2Lift* oppositeLift, s32 seat)
    : ObjectCollidable(*lift->getGobj()), mLift(lift), mOppositeLift(oppositeLift) {
  f32 scale = 10.0f;
  switch (seat) {
  case SEAT_MIDDLE:
    mSeatOffset = Vec3_fromScale(EGG::Vector3f(0.0f, -282.0f, 0.0f), scale);
    break;
  case SEAT_RIGHT:
    mSeatOffset = Vec3_fromScale(EGG::Vector3f(-45.0f, -282.0f, 0.0f), scale);
    break;
  case SEAT_LEFT:
    mSeatOffset = Vec3_fromScale(EGG::Vector3f(45.0f, -282.0f, 0.0f), scale);
    break;
  }
  mColor = System::RaceManager::spInstance->random2->nextU32() % 3;
}

void ObjHeyho2Rider::onStart() {
  loadModels();
  loadAnimations();
  loadCollision();
  setPosition(mLift->getTransform().multVector(mSeatOffset));
  setTransform(mLift->getTransform());
}

void ObjHeyho2Rider::loadAnimations() {}

void ObjHeyho2Rider::update() {
  ObjHeyho2Lift* lift = mLift;
  if (mOppositeLift->mRail->getCurPoint().settings[0] != 0) {
    lift = mOppositeLift;
  }
  setPosition(lift->getTransform().multVector(mSeatOffset));
  setTransform(lift->getTransform());
}
