// Fireballs of Grumble Volcano, and the object that shoots them one after another.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectVolcanoBall.cc and
// ObjectVolcanoBallLauncher.cc

#include "field/RailManager.hpp"
#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/KartSoundView.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"

namespace nw4r {
namespace math {
int SolveEquation2(f32* roots, f32 a, f32 b, f32 c);
}
} // namespace nw4r

class ObjVolcanoFireball : public ObjectCollidable, public StatePtmfTrigger<ObjVolcanoFireball> {
public:
  enum State { STATE_HIDDEN, STATE_FALL, STATE_BURN };

  ObjVolcanoFireball(const System::MapdataGeoObj& gobj, const EGG::Vector3f& velocity, f32 accel,
                     f32 finalSquareSpeed, f32 endY);
  ~ObjVolcanoFireball() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;

  void enterHidden();
  void calcHidden();
  void enterFall();
  void calcFall();
  void enterBurn();
  void calcBurn();
  void setHit();

  EGG::Effect* mTailEffect; // 0xd0
  EGG::Effect* mFireEffect; // 0xd4
  EGG::Effect* mHitEffect;  // 0xd8
  f32 mStartSpeed;          // 0xdc
  s16 mBurnDuration;        // 0xe0
  f32 mAccel;               // 0xe4
  f32 mFinalSquareSpeed;    // 0xe8, vertical, when it lands
  f32 mEndY;                // 0xec
  f32 mSquareSpeedXZ;       // 0xf0
  f32 mSpeed;               // 0xf4
  bool mIsHidden;           // 0xf8, on all screens
  bool mIsHit;              // 0xf9

  static StatePtmfTrigger<ObjVolcanoFireball>::Entry sStates[3];
};
static_assert(sizeof(ObjVolcanoFireball) == 0xfc);

class ObjVolcanoBall : public ObjectCollidable {
public:
  explicit ObjVolcanoBall(const System::MapdataGeoObj& gobj);
  ~ObjVolcanoBall() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  void loadModels() override {}
  void loadRoute() override {}
  void loadCollision() override {}
  void loadClipInfo() override {}

  ObjVolcanoFireball** mBalls; // 0xb0
  f32 mStartDelay;             // 0xb4
  f32 mPeriod;                 // 0xb8
  s32 mBallCount;              // 0xbc
  s32 mFrame;                  // 0xc0
  s32 mNextBall;               // 0xc4
  f32 mAccel;                  // 0xc8
  f32 mFallDuration;           // 0xcc
  f32 mFinalSquareSpeed;       // 0xd0
  bool mIsActive;              // 0xd4
};
static_assert(sizeof(ObjVolcanoBall) == 0xd8);

StatePtmfTrigger<ObjVolcanoFireball>::Entry ObjVolcanoFireball::sStates[3] = {
    {STATE_HIDDEN, &ObjVolcanoFireball::enterHidden, &ObjVolcanoFireball::calcHidden},
    {STATE_FALL, &ObjVolcanoFireball::enterFall, &ObjVolcanoFireball::calcFall},
    {STATE_BURN, &ObjVolcanoFireball::enterBurn, &ObjVolcanoFireball::calcBurn},
};

ObjVolcanoFireball::ObjVolcanoFireball(const System::MapdataGeoObj& gobj, const EGG::Vector3f& velocity, f32 accel,
                                       f32 finalSquareSpeed, f32 endY)
    : ObjectCollidable(gobj, "\x89\xce\x82\xcc\x8b\xca"), mStartSpeed(gobj.getSetting(0)),
      mBurnDuration(gobj.getSetting(3)), mAccel(accel), mFinalSquareSpeed(finalSquareSpeed), mEndY(endY),
      mSquareSpeedXZ(velocity.x * velocity.x + velocity.z * velocity.z) {
  0.0f; // left over from header functions
  1.0f;
  if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
    mTailEffect = new EGG::Effect("rk_volcTail", 0);
    mFireEffect = new EGG::Effect("rk_volcFire_L", 0);
  } else {
    mTailEffect = new EGG::Effect("rk_volcTailS", 0);
    mFireEffect = new EGG::Effect("rk_volcFire_LS", 0);
  }
  mHitEffect = new EGG::Effect("rk_volcFire_1T", 0);
  initStates(this, sStates);
}

ObjVolcanoFireball::~ObjVolcanoFireball() {}

void ObjVolcanoFireball::onStart() {
  mRail->init(0, 0.0f);
  mSpeed = mStartSpeed;
  setPosition(mRail->mCurPos);
  setVisible(false);
  mIsHit = false;
  linkSound(0);
}

KartReaction ObjVolcanoFireball::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                             ObjectReaction objectReaction, EGG::Vector3f& push) {
  switch (mCurrentState) {
  case STATE_FALL:
    ((KartSoundView*)kart->kartSnd())->startSound(0x2d8, 0.0f);
    break;
  case STATE_BURN:
    ((KartSoundView*)kart->kartSnd())->startSound(0x2d9, 0.0f);
    break;
  }
  return kartReaction;
}

ItemReaction ObjVolcanoFireball::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction,
                                                 ObjectReaction objectReaction, EGG::Vector3f& itemSpeed) {
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    if (!mIsHit) {
      mIsHit = true;
    }
    break;
  case OBJECT_REACTION_4:
    if (!mIsHit) {
      mIsHit = true;
    }
    break;
  case OBJECT_REACTION_5:
    if (!mIsHit) {
      mIsHit = true;
    }
    break;
  case OBJECT_REACTION_6:
    if (!mIsHit) {
      mIsHit = true;
    }
    break;
  }
  return itemReaction;
}

void ObjVolcanoFireball::update() {
  calcState();
  mIsHidden = isHiddenOnAllScreens(this);
}

void ObjVolcanoFireball::enterHidden() { onStart(); }

void ObjVolcanoFireball::calcHidden() {}

void ObjVolcanoFireball::enterFall() {
  onStart();
  setVisible(true);
  mIsHit = false;
  bool isSplitscreen = System::RaceConfig::spInstance->mRaceScenario.mHudCount >= 2;
  if (!mIsHidden && !isSplitscreen) {
    EGG::Effect effect("rk_volcErupt", 0);
    effect.create();
    effect.setPos(mPosition);
    effect.calc();
  }
  mTailEffect->create();
  mTailEffect->setScale(mScale.x);
}

void ObjVolcanoFireball::calcFall() {
  f32 squareSpeedY = mFinalSquareSpeed - 2.0f * mAccel * (mPosition.y - mEndY);
  if (squareSpeedY < 0.01f) {
    squareSpeedY = 0.01f;
  }
  mSpeed = checkedSqrt(mSquareSpeedXZ + squareSpeedY);
  mRail->setSpeed(mSpeed);
  if (mRail->calc() == Field::RailInterpolator::STATUS_RAIL_END) {
    enableCollision();
    mNextState = STATE_BURN;
  } else {
    EGG::Vector3f direction = mRail->mCurTangentDir;
    if (__fabsf(direction.y) > 0.1f) {
      direction.y = 0.01f;
    }
    direction.normalise2();
    setUpVector(direction);
    setPosition(mRail->mCurPos);
  }

  if (!mIsHidden) {
    mTailEffect->create();
    mTailEffect->setPos(mPosition);
    mTailEffect->setScale(mScale.x);
    mTailEffect->calc();
  } else {
    mTailEffect->fade();
  }
  if (mRail->getCurPoint().settings[1] == 1) {
    startNewSoundLimited(0x2d5, 0.0f);
  }
}

void ObjVolcanoFireball::enterBurn() {
  mTailEffect->kill();
  if (!mIsHidden) {
    EGG::Effect effect("rk_volcBrk", 0);
    effect.create();
    effect.setPos(mPosition);
    effect.setScale(mScale.x);
    effect.calc();
  }
  startSoundLimited(0x2d6, 0.0f);
}

void ObjVolcanoFireball::calcBurn() {
  setVisible(false);
  if (mStateFrames < mBurnDuration) {
    if (!mIsHidden && !mIsHit) {
      mFireEffect->create();
      mFireEffect->setPos(mPosition);
      mFireEffect->setScale(mScale.x);
    } else {
      mFireEffect->fade();
    }
    mFireEffect->calc();
  } else {
    mFireEffect->fade();
    mNextState = STATE_HIDDEN;
  }
  if (mIsHit) {
    disableCollision();
  }
  holdSoundLimited(0x2d7, 0.0f);
}

void ObjVolcanoFireball::setHit() { mIsHit = true; }

ObjVolcanoBall::ObjVolcanoBall(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x89\xce\x82\xcc\x8b\xca\x83\x57\x83\x46\x83\x6c\x83\x8c\x81\x5b\x83\x5e"),
      mStartDelay(gobj.getSetting(1)), mPeriod(gobj.getSetting(2)) {
  s16 railIdx = mGobj->getPathId();
  u16 pointCount = Field::RailManager::sInstance->getRail(railIdx)->getPointCount();
  f32 topY = 0.0f;
  for (u16 i = 0; i < pointCount; i++) {
    if (Field::RailManager::sInstance->getRail(railIdx)->getPoint(i).settings[0] == 1) {
      topY = Field::RailManager::sInstance->getRail(railIdx)->getPoint(i).pos.y;
      break;
    }
  }

  EGG::Vector3f direction = VEC3_sub(Field::RailManager::sInstance->getRail(railIdx)->getPoint(1).pos,
                                     Field::RailManager::sInstance->getRail(railIdx)->getPoint(0).pos);
  direction.normalise2();
  checkedSqrt(direction.x * direction.x + direction.z * direction.z);
  f32 y = direction.y;
  f32 speedY = y * mGobj->getSetting(0);
  f32 startY = Field::RailManager::sInstance->getRail(railIdx)->getPoint(0).pos.y;
  mAccel = speedY * speedY / (2.0f * (topY - startY));
  f32 endY = Field::RailManager::sInstance->getRail(railIdx)->getPoint(pointCount - 1).pos.y;

  f32 times[2];
  times[0] = -1.0f;
  times[1] = -1.0f;
  nw4r::math::SolveEquation2(times, 0.5f * mAccel, -speedY, endY - startY);
  mFallDuration = -1.0f;
  for (int i = 0; i < 2; i++) {
    if (times[i] <= 0.0f) {
      times[i] = -1.0f;
    } else {
      mFallDuration = times[i];
    }
  }

  mFinalSquareSpeed = 2.0f * mAccel * (topY - endY);
  mBallCount = (s32)((mFallDuration + mGobj->getSetting(3)) / mPeriod) + 2;
  mBalls = new ObjVolcanoFireball*[mBallCount];
  for (int i = 0; i < mBallCount; i++) {
    mBalls[i] = new ObjVolcanoFireball(*mGobj, Vec3_scale(direction, mGobj->getSetting(0)), mAccel,
                                       mFinalSquareSpeed, endY);
    mBalls[i]->init();
  }
  mIsActive = false;
}

ObjVolcanoBall::~ObjVolcanoBall() {}

void ObjVolcanoBall::onStart() {
  for (int i = 0; i < mBallCount; i++) {
    mBalls[i]->onStart();
    mBalls[i]->mNextState = ObjVolcanoFireball::STATE_HIDDEN;
  }
  mFrame = 0;
  mNextBall = 0;
}

void ObjVolcanoBall::update() {
  if (!mIsActive) {
    mFrame = System::RaceManager::spInstance->timer;
    if (mFrame == mStartDelay) {
      mBalls[mNextBall]->mNextState = ObjVolcanoFireball::STATE_FALL;
      mNextBall++;
      mIsActive = true;
      if (mNextBall == mBallCount) {
        mNextBall = 0;
      }
    }
  } else {
    mFrame = (s32)(System::RaceManager::spInstance->timer - (s32)mStartDelay) % (s32)mPeriod;
    if (mFrame == mPeriod - 1.0f) {
      mBalls[mNextBall]->mNextState = ObjVolcanoFireball::STATE_FALL;
      mNextBall++;
    }
    if (mNextBall == mBallCount) {
      mNextBall = 0;
    }
  }
}
