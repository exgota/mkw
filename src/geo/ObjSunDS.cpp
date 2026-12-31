// Sun of Desert Hills. It stops at some points of its route to throw a fire snake.
// Behaviour and most names from Kinoko (MIT): source/game/field/obj/ObjectSunDS.cc

#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/SphereTest.hpp"
#include "ObjSunDS.hpp"
#include "camera/CameraManager.hpp"

extern "C" void ScreenEffects_enableExternalLensFlare(ScreenEffects* effects, const EGG::Vector3f& sunPosition);

StatePtmfTrigger<ObjSunDS>::Entry ObjSunDS::sStates[2] = {
    {STATE_STILL, &ObjSunDS::enterStill, &ObjSunDS::calcStill},
    {STATE_REVOLVING, &ObjSunDS::enterRevolving, &ObjSunDS::calcRevolving},
};

ObjSunDS::ObjSunDS(const System::MapdataGeoObj& gobj)
    : Objects::MapObjShooter(gobj, "\x91\xbe\x97\x7a"), mRevolutionSpeed(gobj.getSetting(0)), mStartFrame(gobj.getSetting(1)) {
  initStates(this, sStates);
}

ObjSunDS::~ObjSunDS() {}

void ObjSunDS::onStart() {
  initThrow();
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
}

void ObjSunDS::update() {
  ScreenEffects_enableExternalLensFlare(CameraManager::spInstance->mScreenEffects, mPosition);
  if (System::RaceManager::spInstance->timer < mStartFrame) {
    return;
  }
  calcRail();
  calcState();
  calcPosition();
}

inline void ObjSunDS::calcPulse(u32 frame) {
  if (frame >= mSwellFrame && frame < mShrinkFrame) {
    s32 duration = mSwellFrame - mShrinkFrame;
    frame -= mShrinkFrame;
    f32 factor = (mMaxPulse - 1.0f) / (f32)duration / (f32)duration;
    f32 square = frame * frame;
    mPulse = mMaxPulse + -factor * square;
  } else if (frame >= mShrinkFrame && frame < mSettleFrame) {
    s32 duration = mSettleFrame - mShrinkFrame;
    frame -= mSettleFrame;
    mPulse = mMinPulse + (mMaxPulse - mMinPulse) / (f32)duration / (f32)duration * (f32)(frame * frame);
  } else if (frame >= mSettleFrame && frame < mEndFrame) {
    f32 rate = 1.0f / (f32)(s32)(mEndFrame - mSettleFrame);
    f32 decay = 1.0f - rate * (f32)(frame - mSettleFrame);
    f32 angle = 6.2831855f * ((f32)frame - 0.25f * mSettlePeriod) / mSettlePeriod;
    mPulse = 1.0f + (1.0f - mMinPulse) * decay * nw4r::math::SinFIdx(40.743664f * angle);
  }
}

void ObjSunDS::enterStill() { mRail->setSpeed(0.0f); }

void ObjSunDS::calcStill() {
  if (mStateFrames >= mStillDuration) {
    mNextState = STATE_REVOLVING;
  }
  calcPulse(mStateFrames);
  mDirtyFlags |= DIRTY_SCALE;
  mScale.set(mPulse, mPulse, mPulse);
}

void ObjSunDS::enterRevolving() {
  mRail->setSpeed(mRevolutionSpeed);
  mPulse = 1.0f;
}

void ObjSunDS::calcRevolving() {}

void ObjSunDS::calcRail() {
  if (mRail->calc() == Field::RailInterpolator::STATUS_SEGMENT_END) {
    mRail->setT(0.0f);
    checkStop();
  }
}

void ObjSunDS::calcPosition() { setPosition(mRail->mCurPos); }

void ObjSunDS::initThrow() {
  mStillDuration = 0;
  mThrowDelay = 30;
  mSwellFrame = 10;
  mShrinkFrame = 30;
  mSettleFrame = 40;
  mEndFrame = 60;
  mMaxPulse = 1.5f;
  mMinPulse = 0.7f;
  mPulse = 1.0f;
  mSettlePeriod = 8.0f;
}

void ObjSunDS::checkStop() {
  u16 stillDuration = mRail->getCurPoint().settings[0];
  if (stillDuration != 0) {
    mStillDuration = stillDuration;
    mNextState = STATE_STILL;
  }
}
