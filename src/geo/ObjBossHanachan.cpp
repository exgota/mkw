// The Wiggler of the tournament boss fight.
// Class layouts from Pulsar (MIT, Copyright (c) 2023 MelgMKW): GameSource/MarioKartWii/Objects/Collidable/Hanachan.hpp

#define VEC3_DTOR_INLINE
#include "geo/obj/SphereTest.hpp"

#include "geo/obj/ObjBossHanachan.hpp"

#include "kart/KartObjectManager.hpp"
#include "kart/KartState.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

extern "C" {
void fn_1_1E4034(HanachanChain* chain, u8 idx, const EGG::Vector3f& position); // moves a point
const EGG::Vector3f& fn_1_1E43FC(HanachanChain* chain, u8 idx);                // position of a point
bool fn_1_1E448C(HanachanChain* chain, u8 idx);                                // does a point touch the ground?
void fn_1_1E427C(HanachanChain* chain, const EGG::Vector3f& force);            // pushes all points
extern f32 lbl_1_bss_4BEC;                                                     // parameter of all simulated chains
}

extern f32 sHanachanSwayAmplitude;
extern f32 sHanachanTurnAmplitude;

static inline void copy(EGG::Vector3f& to, const EGG::Vector3f& from) {
  to.x = from.x;
  to.y = from.y;
  to.z = from.z;
}

static inline f32 getRaceCompletion() { return System::RaceManager::spInstance->players[0]->raceCompletion; }

ObjBossHanachan::ObjBossHanachan(const System::MapdataGeoObj& gobj) : ObjHanachan(gobj) {
  mFirstSpeed = gobj.getSetting(0);
  mSecondSpeed = gobj.getSetting(2);
  mThirdSpeed = gobj.getSetting(4);
  mSecondPhaseCompletion = gobj.getSetting(3) / 100.0f;
  mAngryCompletion = gobj.getSetting(5) / 100.0f;
  mAngerDuration = gobj.getSetting(1);
  mWaitingAngerDuration = gobj.getSetting(6);
  mJumpEffect = new EGG::Effect("rk_jumpSeikou", 0);
  mTailEffectA = new EGG::Effect("rk_jumpTailB", 0);
  mTailEffectB = new EGG::Effect("rk_jumpTailB", 0);
  mIsOnGround = new bool[mPartCount];
  mWasOnGround = new bool[mPartCount];
  mAngles = new f32[mPartCount];
}

void ObjBossHanachan::onStart() {
  ObjHanachan::onStart();
  mPhase = 0;
  mIsAngry = false;
  mWasAngry = false;
  mAngerFrame = FRAME_NONE;
  mBossJumpFrame = FRAME_NONE;
  mJumpStartY = 0.0f;
  mJumpOffset = 0.0f;
  mGravity = 3.0f;
  mJumpAnimationRate = 0.2f;
  mLandingPush = 15.0f;
  mIsLanding = false;
  mFollowsRoute = true;
  mJump.speed = 140.0f;
  mJump.fallSpeed = 7.0f;
  mJump.turnSpeed = 5.0f;
  mJump.startFrame = 15;
  mJump.delay = 0.15f;
  mJump.maxAngle = 600.0f;
  mFirstTurnDuration = 20.0f;
  mSecondTurnDuration = 40.0f;
  mJumpType = JUMP_AROUND_SIDE;
  mNextJumpPoint = 0;
  mWaitsForCompletion = false;
  mWaitCompletion = -1.0f;
  mIsBecomingCalm = false;
  mUnusedJumpA.speed = 140.0f;
  mUnusedJumpA.fallSpeed = 5.0f;
  mUnusedJumpA.turnSpeed = 4.5f;
  mUnusedJumpA.startFrame = 15;
  mUnusedJumpA.delay = 0.08f;
  mUnusedJumpA.maxAngle = 600.0f;
  mUnusedJumpB.speed = 160.0f;
  mUnusedJumpB.fallSpeed = 0.0f;
  mUnusedJumpB.turnSpeed = 3.5f;
  mUnusedJumpB.startFrame = 10;
  mUnusedJumpB.delay = 0.1f;
  mUnusedJumpB.maxAngle = 600.0f;
  mUnusedJumpC.speed = 140.0f;
  mUnusedJumpC.fallSpeed = 5.0f;
  mUnusedJumpC.turnSpeed = 5.0f;
  mUnusedJumpC.startFrame = 15;
  mUnusedJumpC.delay = 0.25f;
  mUnusedJumpC.maxAngle = 600.0f;
  mTailRadius = 2000.0f;
  mTailOffset = 500.0f;
  mTouchedSwayAmplitude = 5.0f;
  mIntroFrame = 0;
  for (int i = 0; i < mPartCount; i++) {
    mIsOnGround[i] = false;
    mAngles[i] = 0.0f;
  }
  lbl_1_bss_4BEC = 0.0f;
  sHanachanTurnAmplitude = 15.0f;
  mJumpPointCount = 0;
  Field::RailInterpolator* rail = mRail;
  for (int i = 0; i < rail->mPointCount; i++) {
    if (rail->mPoints[(u16)i].settings[1] == POINT_JUMP) {
      mJumpPointCount++;
    }
  }
  mJumpPoints = new s16[mJumpPointCount];
  u8 count = 0;
  for (int i = 0; i < rail->mPointCount; i++) {
    if (rail->mPoints[(u16)i].settings[1] == POINT_JUMP) {
      mJumpPoints[count++] = i;
    }
  }
  for (int i = 0; i < mPartCount; i++) {
    mParts[i]->setHitsBoostingKarts(true);
  }
}

void ObjBossHanachan::update() {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
      System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
    updateIntro();
  } else {
    calcJump();
    ObjHanachan::update();
    calcJumpEffect();
    calcAnimations();
    calcLanding();
  }
}

void ObjBossHanachan::updateIntro() {
  if (mIntroFrame == 0) {
    mShouldWait = true;
  }
  calcJump();
  ObjHanachan::update();
  calcAnimations();
  calcLanding();
  mIntroFrame++;
}

// Every segment makes smoke when it comes down.
void ObjBossHanachan::calcLanding() {
  if (mIsLanding) {
    bool areAllOnGround = true;
    for (int i = 0; i < mPartCount; i++) {
      areAllOnGround = (areAllOnGround & mIsOnGround[i]) != 0;
    }
    if (areAllOnGround) {
      mIsLanding = false;
    }
    for (int i = 0; i < mPartCount; i++) {
      if (!mIsOnGround[i]) {
        mIsOnGround[i] = fn_1_1E448C(mChain, i);
      }
      bool hasLanded = false;
      if (mIsOnGround[i] && !mWasOnGround[i]) {
        hasLanded = true;
      }
      if (hasLanded) {
        mParts[i]->startSmoke();
      }
      mWasOnGround[i] = mIsOnGround[i];
    }
  }
}

// Sways less while the first racer is behind the tail.
void ObjBossHanachan::calcTail() {
  copy(mTailPosition, VEC3_sub(mParts[mPartCount - 1]->mPosition,
                               Vec3_scale(getAxis(mParts[mPartCount - 1], 2), mTailOffset)));
  const EGG::Vector3f& position = Kart::KartObjectManager::spInstance->getObject(0)->getPos();
  f32 x = position.x - mTailPosition.x;
  f32 y = position.y - mTailPosition.y;
  f32 z = position.z - mTailPosition.z;
  if (x * x + y * y + z * z < mTailRadius * mTailRadius) {
    Kart::KartObjectManager::spInstance->getObject(0)->kartState()->set(Kart::KART_FLAG_STH_65);
  }
  if (Kart::KartObjectManager::spInstance->getObject(0)->kartState()->on(Kart::KART_FLAG_STH_64) ||
      Kart::KartObjectManager::spInstance->getObject(0)->kartState()->on(Kart::KART_FLAG_STH_65)) {
    sHanachanSwayAmplitude = mTouchedSwayAmplitude;
  } else {
    sHanachanSwayAmplitude = 15.0f;
  }
}

void ObjBossHanachan::startSpin() {
  mBossJumpFrame = 0;
  mJumpStartY = mHead->mPosition.y;
  mJumpOffset = 0.0f;
  for (int i = 0; i < mPartCount; i++) {
    mIsOnGround[i] = false;
  }
  mFollowsRoute = false;
  if (mJumpType == JUMP_AROUND_UP) {
    copy(mJumpAxis, RKSystem_ey);
  } else if (mJumpType == JUMP_AROUND_SIDE) {
    copy(mJumpAxis, getAxis(mParts[3], 0));
  } else if (mJumpType == JUMP_AROUND_FORWARD) {
    copy(mJumpAxis, getAxis(mParts[3], 2));
  }
}

void ObjBossHanachan::calcJump() {
  if (mBossJumpFrame != FRAME_NONE && mJumpType != JUMP_NONE) {
    mJumpOffset = calcParabola__7ObjectsFUlff(mJump.speed, mBossJumpFrame, mGravity);
    mHeadY = mJumpStartY + mJumpOffset;
    if (mHeadY <= mRail->getCurPos().y && mBossJumpFrame > 10 && fn_1_1E448C(mChain, 1)) {
      mBossJumpFrame = FRAME_NONE;
      mHeadY = mRail->getCurPos().y;
      mIsLanding = true;
      mFollowsRoute = true;
      for (int i = 0; i < mPartCount; i++) {
        mAngles[i] = 0.0f;
      }
      startJump();
      return;
    }
    mBossJumpFrame++;
    !mJumpEffect->isAlive() ? lbl_1_bss_4BEC = mJump.fallSpeed : lbl_1_bss_4BEC = 0.0f;
    mFollowsRoute = false;
    for (int i = 0; i < mPartCount; i++) {
      if (mAngles[i] >= mJump.maxAngle) {
        mAngles[i] = mJump.maxAngle;
      } else if (mBossJumpFrame >= mJump.startFrame && mBossJumpFrame < mJump.startFrame + mFirstTurnDuration) {
        mAngles[i] += mJump.turnSpeed * (1.0f - mJump.delay * (i - 3));
      } else if (mBossJumpFrame >= mJump.startFrame + mFirstTurnDuration &&
                 mBossJumpFrame < mJump.startFrame + mFirstTurnDuration + mSecondTurnDuration) {
        mAngles[i] += mJump.turnSpeed;
      } else if (mBossJumpFrame >= mJump.startFrame + mFirstTurnDuration + mSecondTurnDuration) {
        mAngles[i] += mJump.turnSpeed * (1.0f + mJump.delay * (i - 3));
      }
    }
  } else {
    mHeadY = mRail->getCurPos().y;
  }
}

void ObjBossHanachan::calcAnimations() { calcJumpAnimations(); }

void ObjBossHanachan::startJumpEffect() {
  if (mJumpType != JUMP_NONE) {
    mJumpEffect->create();
    mHead->startNewSoundLimited(0x275, 0.0f);
  }
}

void ObjBossHanachan::calcJumpEffect() {
  if (mJumpEffect->isAlive()) {
    mJumpEffect->setPos(fn_1_1E43FC(mChain, 3));
    mJumpEffect->setScale(10.0f);
    mJumpEffect->calc();
  }
}

void ObjBossHanachan::drawDebugA() {}

void ObjBossHanachan::drawDebugB() {}

void ObjBossHanachan::calcAnger() {
  if (!mIsAngry && getRaceCompletion() >= mAngryCompletion) {
    mIsAngry = true;
  }
  bool hasBecomeAngry = mIsAngry && !mWasAngry;
  if (hasBecomeAngry && mStateFrames == 0) {
    mAngerDuration = mWaitingAngerDuration;
  }
  if (hasBecomeAngry) {
    startColorChange();
    mHead->startSound(0x272);
  }
  if (mIsAngry && !calcBecomeAngry()) {
    mAngerFrame = 0;
  }
  mWasAngry = mIsAngry;
}

void ObjBossHanachan::onRailPoint() {
  calcPhase();
  u16 point = mRail->getCurPointIdx();
  if (point == mJumpPoints[mNextJumpPoint] && mJumpType != JUMP_NONE) {
    startSpin();
  }
  if (point == mJumpPoints[mNextJumpPoint] + 2) {
    startJumpEffect();
  }
  if (point == mJumpPoints[mNextJumpPoint] + 4 && mJumpType != JUMP_NONE) {
    fn_1_1E427C(mChain, Vec3_scale(RKSystem_ey, mLandingPush));
  }
  if (point == mJumpPoints[mNextJumpPoint] + 6 && mJumpType != JUMP_NONE) {
    fn_1_1E427C(mChain, Vec3_scale(RKSystem_ey, 2.5f));
    mNextJumpPoint++;
    if (mNextJumpPoint == mJumpPointCount) {
      mNextJumpPoint = 0;
    }
  }
}

void ObjBossHanachan::calcPhase() {
  u16 type = mRail->getCurPoint().settings[1];
  if (type == POINT_NEXT_PHASE) {
    mPhase++;
    if (mPhase == 2) {
      bool shouldWait = getRaceCompletion() < mSecondPhaseCompletion;
      if (shouldWait) {
        mShouldWait = true;
      }
    } else if (mPhase == 3) {
      mShouldWait = true;
    }
  } else if (type == POINT_WAIT) {
    mWaitCompletion = mRail->getCurPoint().settings[0] / 100.0f;
    bool shouldWait = getRaceCompletion() < mWaitCompletion;
    if (shouldWait) {
      mShouldWait = true;
      mWaitsForCompletion = true;
    }
  } else if (type == POINT_BECOME_CALM) {
    if (mPhase >= 3) {
      mShouldWait = true;
      mIsBecomingCalm = true;
      startColorChange();
    }
  }
}

bool ObjBossHanachan::shouldStartMoving() {
  if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode ==
      System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO) {
    return false;
  }
  bool shouldStart = false;
  if (mIsBecomingCalm) {
    calcBecomeCalm();
  } else if (!mWaitsForCompletion) {
    if (mPhase == 2) {
      shouldStart = getRaceCompletion() >= mSecondPhaseCompletion;
    } else if (mPhase == 3) {
      calcAnger();
      if (isAngerOver()) {
        shouldStart = true;
      }
    }
  } else {
    shouldStart = getRaceCompletion() >= mWaitCompletion;
    if (shouldStart) {
      mWaitsForCompletion = false;
      mWaitCompletion = -1.0f;
    }
  }
  return shouldStart;
}

void ObjBossHanachan::startMoving() {
  if (mPhase == 0) {
    setSpeed(mFirstSpeed);
  } else if (mPhase == 1) {
    setSpeed(mFirstSpeed);
  } else if (mPhase == 2) {
    setSpeed(mSecondSpeed);
  } else if (mPhase == 3) {
    setSpeed(mThirdSpeed);
  }
}

bool ObjBossHanachan::isAngerOver() {
  bool isOver = false;
  if (mAngerFrame != FRAME_NONE) {
    mAngerFrame++;
  }
  if (mAngerFrame >= mAngerDuration) {
    isOver = true;
  }
  return isOver;
}

void ObjBossHanachan::updateChainHead() {
  ObjHanachan::updateChainHead();
  EGG::Vector3f position = mRail->getCurPos();
  position.y = mHeadY;
  fn_1_1E4034(mChain, 0, position);
}

void ObjBossHanachan::calcWalkAnimation() {
  ObjHanachan::calcWalkAnimation();
  if (mBossJumpFrame != FRAME_NONE) {
    mHead->setAnimationRate(mJumpAnimationRate);
    for (int i = 0; i < mBodyCount; i++) {
      mBodies[i]->setAnimationRate(mJumpAnimationRate);
    }
  }
  if (mIsAngry) {
    mHead->holdSoundLimited(0x274, 0.0f);
  }
}

// During a jump the segments turn around the fourth one.
void ObjBossHanachan::setPartTransform(HanachanPart* part, const EGG::Vector3f& position, const EGG::Vector3f& up,
                                       const EGG::Vector3f& forward, int idx) {
  EGG::Matrix34f mtx;
  setColumn(mtx, 3, lbl_802A4100);
  makeUpForwardMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(up, forward, mtx);
  EGG::Vector3f center = fn_1_1E43FC(mChain, 3);
  EGG::Vector3f offset = VEC3_sub(position, center);
  EGG::Matrix34f rotation;
  if (mJumpType != JUMP_NONE) {
    f32 angle = mAngles[idx];
    angle *= 0.017453292f;
    rotation.setAxisRotation(mJumpAxis, angle);
    setColumn(rotation, 3, lbl_802A4100);
  } else {
    setColumn(mtx, 3, position);
    part->setTransformAndPosition(mtx);
    return;
  }
  EGG::Vector3f rotated = rotation.multVector(offset);
  mtx.multiplyTo(rotation, mtx);
  setColumn(mtx, 3, Vec3_add(center, rotated));
  part->setTransformAndPosition(mtx);
}
