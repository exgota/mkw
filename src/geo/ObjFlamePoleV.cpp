// The fire pillars of N64 Bowser's Castle. They rise out of the lava, shake and drop again.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectFlamePoleV.cc

#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/SphereTest.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"
#include "system/RaceConfig.hpp"

extern "C" {
int strcmp(const char* a, const char* b);
/// Start speed and deceleration that reach `height` after `frames` frames.
void makeParabola__7ObjectsFRfRfff(f32& speed, f32& accel, f32 frames, f32 height);
}

class ObjFlamePoleV : public ObjectCollidable, public StatePtmfTrigger<ObjFlamePoleV> {
public:
  enum State { STATE_WARN, STATE_RISE, STATE_SHAKE, STATE_DROP, STATE_REST };

  explicit ObjFlamePoleV(const System::MapdataGeoObj& gobj);

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  const char* getBrresName() const override { return "FlamePole_v"; }
  const char* getSubFileName() const override { return "FlamePoleEff"; }
  virtual u32 getAnimationCount() { return 2; }
  void loadAnimations() override {
    const char* names[2] = {"FlamePoleEff", "FlamePoleEff"};
    AnmType types[2] = {ANM_TYPE_TEX_SRT, ANM_TYPE_CHR};
    linkAnimations(names, types, 2, nullptr);
  }
  ~ObjFlamePoleV() override {}

  void enterWarn();
  void calcWarn();
  void enterRise();
  void calcRise();
  void enterShake();
  void calcShake();
  void enterDrop();
  void calcDrop();
  void enterRest();
  void calcRest();
  void updateEffects();

  EGG::Effect* mEffect;     // 0xd0
  EGG::Effect* mFootEffect; // 0xd4
  f32 mBaseHeight;          // 0xd8
  f32 mBaseRadius;          // 0xdc
  u32 mStartDelay;          // 0xe0
  s32 mCycleDuration;       // 0xe4
  s32 mRestDuration;        // 0xe8
  f32 mSizeFactor;          // 0xec
  bool mHasNoFoot;          // 0xf0
  f32 mStartY;              // 0xf4
  f32 mHeight;              // 0xf8
  f32 mDeceleration;        // 0xfc
  f32 mRiseSpeed;           // 0x100
  f32 mDropSpeed;           // 0x104
  bool mIsBig;              // 0x108
  f32 mCurHeight;           // 0x10c
  f32 mDropHeight;          // 0x110, where the drop started

  static f32 sShakeHeight;
  static f32 sShakePeriod;
  static f32 sWarnDuration;
  static f32 sRiseDuration;
  static f32 sDropDuration;
  static StatePtmfTrigger<ObjFlamePoleV>::Entry sStates[5];
};
static_assert(sizeof(ObjFlamePoleV) == 0x114);

/// Effect of the course objects, the same as EGG::Effect.
class ObjEggEffect : public EGG::Effect {
public:
  ObjEggEffect(const char* name) : EGG::Effect(name, 0) {}
  ~ObjEggEffect() override {}
};

f32 ObjFlamePoleV::sShakeHeight = 50.0f;
f32 ObjFlamePoleV::sShakePeriod = 30.0f;
f32 ObjFlamePoleV::sWarnDuration = 50.0f;
f32 ObjFlamePoleV::sRiseDuration = 60.0f;
f32 ObjFlamePoleV::sDropDuration = 180.0f;

StatePtmfTrigger<ObjFlamePoleV>::Entry ObjFlamePoleV::sStates[5] = {
    {STATE_WARN, &ObjFlamePoleV::enterWarn, &ObjFlamePoleV::calcWarn},
    {STATE_RISE, &ObjFlamePoleV::enterRise, &ObjFlamePoleV::calcRise},
    {STATE_SHAKE, &ObjFlamePoleV::enterShake, &ObjFlamePoleV::calcShake},
    {STATE_DROP, &ObjFlamePoleV::enterDrop, &ObjFlamePoleV::calcDrop},
    {STATE_REST, &ObjFlamePoleV::enterRest, &ObjFlamePoleV::calcRest},
};

ObjFlamePoleV::ObjFlamePoleV(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x89\xce\x92\x8c\x81\x69\x89\xce\x8e\x52\x81\x6a") {
  1.0f; // left over from a header function
  mBaseHeight = 384.0f;
  mBaseRadius = 70.0f;
  mStartDelay = gobj.getSetting(1);
  mCycleDuration = gobj.getSetting(0);
  mRestDuration = gobj.getSetting(3) + 200;
  mSizeFactor = gobj.getSetting(2) == 0 ? 5.0f : gobj.getSetting(2);
  mHasNoFoot = true;
  if (strcmp(getName(), "FlamePole_v_big") == 0) {
    mIsBig = true;
    mEffect = new ObjEggEffect("rk_flamePoleL");
    mFootEffect = nullptr;
  } else {
    mIsBig = false;
    if (System::RaceConfig::spInstance->mRaceScenario.mHudCount == 1) {
      mEffect = new ObjEggEffect("rk_flamePole");
      if (!mHasNoFoot) {
        mFootEffect = new ObjEggEffect("rk_flamePoleFoot");
      } else {
        mFootEffect = nullptr;
      }
    } else {
      mEffect = new ObjEggEffect("rk_flamePoleS");
      if (!mHasNoFoot) {
        mFootEffect = new ObjEggEffect("rk_flamePoleFootS");
      } else {
        mFootEffect = nullptr;
      }
    }
  }
  mStartY = mPosition.y;
  if (mIsBig) {
    mHeight = 14.0f * (mBaseHeight * mSizeFactor);
  } else {
    mHeight = mBaseHeight * mSizeFactor;
  }
  initStates(this, sStates);
}

void ObjFlamePoleV::onStart() {
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  mModel->getAnmDirector()->play(1, 0.0f, 1.0f);
  mNextState = STATE_WARN;
  setVisible(false);
  disableCollision();
  if (0.0f != mSizeFactor) {
    setScale(mSizeFactor);
  }
  if (mIsBig) {
    setScale(13.0f, 14.0f, 13.0f);
  }
  f32 scaleY = mScale.y;
  resizeEntity(mBaseRadius * scaleY, 0.0f);
  mCurHeight = 0.0f;
  mDropSpeed = mHeight / sDropDuration;
  linkSound(0);
}

void ObjFlamePoleV::update() {
  if (System::RaceManager::spInstance->timer > mStartDelay) {
    calcState();
    setPositionY(mCurHeight + (mStartY - mHeight));
    updateEffects();
  }
}

void ObjFlamePoleV::enterWarn() {
  enableCollision();
  startSoundLimited(0x1d9, 0.0f);
}

void ObjFlamePoleV::calcWarn() {
  if (mStateFrames >= sWarnDuration) {
    mNextState = STATE_RISE;
  }
}

void ObjFlamePoleV::enterRise() {
  setVisible(true);
  mCurHeight = 0.0f;
  makeParabola__7ObjectsFRfRfff(mRiseSpeed, mDeceleration, sRiseDuration, mHeight);
  startSoundLimited(0x1da, 0.0f);
}

void ObjFlamePoleV::calcRise() {
  if (mStateFrames >= sRiseDuration) {
    mNextState = STATE_SHAKE;
  }
  mCurHeight = calcParabola__7ObjectsFUlff(mRiseSpeed, mStateFrames, mDeceleration);
  holdSoundLimited(0x1db, mCurHeight / mHeight);
}

void ObjFlamePoleV::enterShake() { (f32)mRestDuration; }

void ObjFlamePoleV::calcShake() {
  if (mStateFrames >= mCycleDuration - sWarnDuration - sRiseDuration - sDropDuration - mRestDuration) {
    mNextState = STATE_DROP;
  }
  mCurHeight = mHeight + sShakeHeight * sinDeg(360.0f * mStateFrames / sShakePeriod);
  holdSoundLimited(0x1db, mCurHeight / mHeight);
}

void ObjFlamePoleV::enterDrop() {
  mDropHeight = mCurHeight;
  mDropSpeed = mHeight / sDropDuration;
  startSoundLimited(0x1dc, 0.0f);
}

void ObjFlamePoleV::calcDrop() {
  if (mIsBig) {
    if (mCurHeight <= -300.0f) {
      mNextState = STATE_REST;
    }
  } else if (mCurHeight <= 0.0f) {
    mNextState = STATE_REST;
  }
  mCurHeight = mDropHeight - mDropSpeed * mStateFrames;
}

void ObjFlamePoleV::enterRest() {
  setVisible(false);
  disableCollision();
}

void ObjFlamePoleV::calcRest() {
  if (mStateFrames >= mRestDuration) {
    mNextState = STATE_WARN;
  }
}

void ObjFlamePoleV::updateEffects() {
  bool isHidden = isHiddenOnAllScreens(this);
  u16 state = mCurrentState;
  bool isBurning = (u16)(state + 0xffff) <= STATE_DROP - STATE_RISE;
  bool isOver = state == STATE_WARN || state == STATE_REST;
  if (isBurning && !isHidden) {
    mEffect->create();
  }
  if (isOver || isHidden) {
    mEffect->fade();
  }
  if (mEffect->isAlive()) {
    mEffect->setPos(mPosition);
    mEffect->setScale(mScale.y);
    mEffect->calc();
  }
  if (mFootEffect) {
    state = mCurrentState;
    bool isFootBurning = state <= STATE_DROP || (state == STATE_REST && mStateFrames <= 10);
    bool isFootOver = state == STATE_REST && mStateFrames > 10;
    if (isFootBurning && !isHidden) {
      EGG::Vector3f position = mPosition;
      position.y = mStartY;
      mFootEffect->create();
      mFootEffect->setPos(position);
      mFootEffect->setScale(mScale.y);
    }
    if (isFootOver || isHidden) {
      mFootEffect->fade();
    }
    if (mFootEffect->isAlive()) {
      mFootEffect->calc();
    }
  }
}
