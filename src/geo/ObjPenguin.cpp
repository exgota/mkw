// Penguins that walk along a route. The small ones also slide on their belly and have a reflection
// in the ice. All of them spin when something hits them.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectPenguin.cc

#include "geo/obj/EffectUtil.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/SphereTest.hpp"

/// Effect of the course objects, the same as EGG::Effect.
class ObjEggEffect : public EGG::Effect {
public:
  ObjEggEffect(const char* name) : EGG::Effect(name, 0) {}
  ~ObjEggEffect() override;
};

// The functions inside the classes copy their small arrays byte by byte, as with this alignment
#pragma legacy_struct_alignment on
class ObjPenguin : public ObjectCollidable {
public:
  enum State { STATE_WALK, STATE_DIVE, STATE_SLIDE, STATE_SLIDE_SLOW, STATE_STAND_UP, STATE_SPIN };

  explicit ObjPenguin(const System::MapdataGeoObj& gobj);
  ~ObjPenguin() override;

  void onStart() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  virtual u32 getAnimationCount() { return 1; }
  void loadAnimations() override {
    const char* names[1] = {"walk"};
    AnmType types[1] = {ANM_TYPE_CHR};
    u8 blends[1] = {true};
    linkAnimations(names, types, 1, blends);
  }
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;

  virtual void calcWalk();      // 0xf0
  virtual void calcSpin();      // 0xf4
  virtual void calcSpinTurn();  // 0xf8
  virtual void calcTurn();      // 0xfc
  virtual void calcPosition();  // 0x100
  virtual void enterWalk();     // 0x104
  virtual void startSpin();     // 0x108

  void initSpin();

  void playAnimation(u32 idx) { mModel->getAnmDirector()->play(idx, 0.0f, 1.0f); }

  s32 mState;                // 0xb0
  EGG::Vector3f mForward;    // 0xb4
  s32 mSpinFrames;           // 0xc0, left until the penguin walks again
  f32 mSpinSpeed;            // 0xc4, degrees per frame
  ObjEggEffect* mSpinEffect; // 0xc8
  f32 mSlideEffectScale;     // 0xcc
  f32 mSpinEffectScale;      // 0xd0
  bool mCanRumble;           // 0xd4, once per hit
};
static_assert(sizeof(ObjPenguin) == 0xd8);

/// Upside-down copy of a small penguin below the ice.
class ObjPenguinSReflection : public ObjectCollidable {
public:
  explicit ObjPenguinSReflection(const System::MapdataGeoObj& gobj);

  u32 getDrawPriority() const override { return 5; }
  void update() override {}
  virtual u32 getAnimationCount() { return 4; }
  void loadAnimations() override {
    const char* names[4] = {"walk", "dive", "slider", "stand_up"};
    AnmType types[4] __attribute__((aligned(8))) = {ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR};
    u8 blends[4] = {true, true, true, true};
    linkAnimations(names, types, 4, blends);
  }
};

class ObjPenguinS : public ObjPenguin {
public:
  explicit ObjPenguinS(const System::MapdataGeoObj& gobj);
  ~ObjPenguinS() override;

  void onStart() override;
  void update() override;
  void updateModelMatrix() override;
  virtual u32 getAnimationCount() { return 4; }
  void loadAnimations() override {
    const char* names[4] = {"walk", "dive", "slider", "stand_up"};
    AnmType types[4] __attribute__((aligned(8))) = {ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR};
    u8 blends[4] = {true, true, true, true};
    linkAnimations(names, types, 4, blends);
  }

  void calcWalk() override;
  void calcSpin() override;
  void enterWalk() override;
  void startSpin() override;

  void initFrames();
  void calcDive();
  void calcSlide();
  void calcStandUp();
  void calcRail();
  void enterDive();
  void enterSlide();
  void enterSlideSlow();
  void enterStandUp();

  void playBlend(u32 idx) {
    mModel->getAnmDirector()->playBlend(idx, true, 0.0f, 1.0f);
    mReflection->mModel->getAnmDirector()->playBlend(idx, true, 0.0f, 1.0f);
  }

  s32 mStateBeforeSpin;               // 0xd8
  s32 mStateFrames;                   // 0xdc, left in the current state
  f32 mAnimationRate;                 // 0xe0
  ObjEggEffect* mSlideEffect;         // 0xe4
  ObjPenguinSReflection* mReflection; // 0xe8
};
static_assert(sizeof(ObjPenguinS) == 0xec);

class ObjPenguinM : public ObjPenguin {
public:
  explicit ObjPenguinM(const System::MapdataGeoObj& gobj);
};

class ObjPenguinReflection : public ObjectCollidable {
public:
  explicit ObjPenguinReflection(const System::MapdataGeoObj& gobj);

  u32 getDrawPriority() const override { return 5; }
  void update() override {}
  virtual u32 getAnimationCount() { return 1; }
  void loadAnimations() override {
    const char* names[1] = {"walk"};
    AnmType types[1] = {ANM_TYPE_CHR};
    u8 blends[1] = {true};
    linkAnimations(names, types, 1, blends);
  }
};

class ObjPenguinL : public ObjPenguin {
public:
  explicit ObjPenguinL(const System::MapdataGeoObj& gobj);

  void onStart() override;
  void updateModelMatrix() override;
  bool usesShadowMatrix() override { return true; }
};

static nw4r::math::VEC3 interpolate(f32 rate, const EGG::Vector3f& from, const EGG::Vector3f& to) NEVER_INLINE;

#pragma legacy_struct_alignment off
extern "C" void* __vt__10ObjPenguin[];
ObjPenguin::ObjPenguin(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {
  // Keep the base dispatch table when the constructor is inlined.
  *(void** volatile*)this = __vt__10ObjPenguin;
  mSpinEffectScale = 1.0f;
}

ObjPenguin::~ObjPenguin() {}

void ObjPenguin::onStart() {
  initSpin();
  mRail->init(0, 0.0f);
  mState = STATE_WALK;
  playAnimation(0);
  mForward.set(0.0f, 0.0f, 1.0f);
  linkSound(0);
  mCanRumble = true;
}

void ObjPenguin::initSpin() { mSpinFrames = 0; }

void ObjPenguin::update() {
  switch (mState) {
  case STATE_WALK:
    calcWalk();
    return;
  case STATE_SPIN:
    calcSpin();
    return;
  }
}

void ObjPenguin::calcWalk() {
  mRail->calc();
  calcPosition();
  calcTurn();
}

void ObjPenguin::calcSpin() {
  mRail->calc();
  calcPosition();
  calcSpinTurn();
  if (--mSpinFrames == 0) {
    enterWalk();
  }
}

void ObjPenguin::enterWalk() {
  mState = STATE_WALK;
  EGG::Matrix34f mtx = getTransform();
  mForward = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 2);
  mCanRumble = true;
}

static inline f32 multiply(f32 x, f32 y) { return x * y; }

void ObjPenguin::calcSpinTurn() {
  mSpinSpeed -= 1.0f;
  if (mSpinSpeed < 12.0f) {
    mSpinSpeed += 1.0f;
  }
  f32 yaw = getRotation().y + multiply(mSpinSpeed, 0.017453292f);
  setRotationY(yaw);

  mSpinEffect->setMtx(&getTransform());
  mSpinEffect->calc();
}

void ObjPenguin::calcTurn() {
  EGG::Vector3f direction = mRail->mCurTangentDir;
  assign(mForward, interpolate(0.2f, mForward, direction));
  mForward.normalise();
  setUpVector(mForward);
}

static nw4r::math::VEC3 interpolate(f32 rate, const EGG::Vector3f& from, const EGG::Vector3f& to) {
  EGG::Vector3f difference = VEC3_sub(to, from);
  EGG::Vector3f step = Vec3_scale(difference, rate);
  return Vec3_add(from, step);
}

void ObjPenguin::calcPosition() { setPosition(mRail->mCurPos); }

KartReaction ObjPenguin::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                     ObjectReaction objectReaction, EGG::Vector3f& push) {
  if (objectReaction == OBJECT_REACTION_3 || objectReaction == OBJECT_REACTION_5) {
    startSpin();
    if (mCanRumble) {
      fn_1_800C4(kart, false);
      mCanRumble = false;
    }
  }
  return kartReaction;
}

ItemReaction ObjPenguin::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                         EGG::Vector3f& itemSpeed) {
  if (objectReaction == OBJECT_REACTION_3 || objectReaction == OBJECT_REACTION_5) {
    startSpin();
  }
  return itemReaction;
}

void ObjPenguin::startSpin() {
  if (mState != STATE_SPIN) {
    mState = STATE_SPIN;
    mSpinFrames = 180;
    mSpinSpeed = 60.0f;
    if (!isHiddenOnAllScreens(this)) {
      mSpinEffect->create();
      mSpinEffect->setMtx(&getTransform());
      mSpinEffect->setScale(mSpinEffectScale);
      mSpinEffect->calc();
    }
    u32 soundId = 0x34e;
    if (getId() == 0xd8) {
      soundId = 0x345;
    }
    startSound(soundId);
  }
}

ObjPenguinS::ObjPenguinS(const System::MapdataGeoObj& gobj) : ObjPenguin(gobj) {
  mReflection = new ObjPenguinSReflection(gobj);
  mReflection->loadModels();
  mReflection->loadAnimations();
  mReflection->onStart();
  mReflection->updateModel();
  mSlideEffectScale = 1.0f;
  mSpinEffect = new ObjEggEffect("rk_pgnSpin_s");
  mSlideEffect = new ObjEggEffect("rk_pgnSlider_s");
}

ObjPenguinS::~ObjPenguinS() {}

void ObjPenguinS::onStart() {
  initFrames();
  mRail->init(0, 0.0f);
  mForward = mRail->mCurTangentDir;
  mState = STATE_WALK;
  mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  mReflection->mModel->getAnmDirector()->play(0, 0.0f, 1.0f);
  linkSound(0);
  mCanRumble = true;
}

void ObjPenguinS::initFrames() {
  mSpinFrames = 0;
  mStateFrames = 0;
}

void ObjPenguinS::update() {
  switch (mState) {
  case STATE_WALK:
    calcWalk();
    break;
  case STATE_DIVE:
    calcDive();
    break;
  case STATE_SLIDE:
    calcSlide();
    break;
  case STATE_SLIDE_SLOW:
    calcWalk();
    holdSoundLimited(0x34a, 0.0f);
    mSlideEffect->setMtx(&getTransform());
    mSlideEffect->calc();
    break;
  case STATE_SPIN:
    calcSpin();
    break;
  case STATE_STAND_UP:
    calcStandUp();
    break;
  }
}

void ObjPenguinS::calcWalk() {
  calcRail();
  calcPosition();
  calcTurn();
}

void ObjPenguinS::calcDive() {
  mAnimationRate += 0.03f;
  if (mAnimationRate > 3.0f) {
    mAnimationRate = 3.0f;
  }
  f32 frame = getAnm(this, ANM_TYPE_CHR)->getFrame();
  mModel->getAnmDirector()->play(0, frame, mAnimationRate);
  mReflection->mModel->getAnmDirector()->play(0, frame, mAnimationRate);
  calcWalk();
}

void ObjPenguinS::calcSlide() {
  calcRail();
  calcPosition();
  calcTurn();
  if (--mStateFrames == 0) {
    enterSlideSlow();
  }

  bool isHidden = isHiddenOnAllScreens(this);
  if (mStateFrames == 18 && !isHidden) {
    mSlideEffect->create();
    mSlideEffect->setMtx(&getTransform());
    mSlideEffect->setScale(mSlideEffectScale);
    mSlideEffect->calc();
  } else if (mStateFrames < 18) {
    mSlideEffect->setMtx(&getTransform());
    mSlideEffect->calc();
  }
  if (mStateFrames <= 25) {
    holdSoundLimited(0x34a, 0.0f);
  }
}

void ObjPenguinS::calcStandUp() {
  calcRail();
  calcPosition();
  calcTurn();
  if (--mStateFrames == 0) {
    enterWalk();
  }
}

void ObjPenguinS::calcSpin() {
  calcRail();
  calcPosition();
  calcSpinTurn();
  if (--mSpinFrames == 0) {
    switch (mStateBeforeSpin) {
    case STATE_WALK:
    case STATE_DIVE:
    case STATE_STAND_UP:
      enterWalk();
      break;
    case STATE_SLIDE:
    case STATE_SLIDE_SLOW:
      enterStandUp();
      break;
    }
    EGG::Matrix34f mtx = getTransform();
    mForward = getColumn__5FieldFRCQ23EGG9Matrix34fi(mtx, 2);
  }
}

#pragma push
#pragma opt_propagation off // the original reads the setting of the point again for each comparison
void ObjPenguinS::calcRail() {
  if (mRail->calc() == Field::RailInterpolator::STATUS_SEGMENT_END) {
    // What to do from this point on: 0 walk, 1 slide, 2 get faster
    if (mRail->getCurPoint().settings[0] == 0 && (mState == STATE_SLIDE_SLOW || mState == STATE_SPIN)) {
      enterStandUp();
    } else if (mRail->getCurPoint().settings[0] == 1 &&
               (mState == STATE_DIVE || mState == STATE_WALK || mState == STATE_SPIN)) {
      enterSlide();
    } else if (mRail->getCurPoint().settings[0] == 2 && mState == STATE_WALK) {
      enterDive();
    }
    mRail->setSpeed(mRail->getCurPoint().settings[1]);
  }
}
#pragma pop

void ObjPenguinS::enterWalk() {
  playBlend(0);
  mState = STATE_WALK;
  mCanRumble = true;
}

void ObjPenguinS::enterDive() {
  mState = STATE_DIVE;
  mAnimationRate = 1.0f;
}

void ObjPenguinS::enterSlide() {
  playBlend(1);
  mStateFrames = getAnm(this, ANM_TYPE_CHR)->getFrameCount();
  mState = STATE_SLIDE;
  startSoundLimited(0x348, 0.0f);
}

void ObjPenguinS::enterSlideSlow() {
  playBlend(2);
  mState = STATE_SLIDE_SLOW;
}

void ObjPenguinS::enterStandUp() {
  playBlend(3);
  mStateFrames = getAnm(this, ANM_TYPE_CHR)->getFrameCount();
  mState = STATE_STAND_UP;
}

void ObjPenguinS::startSpin() {
  if (mState != STATE_SPIN) {
    mStateBeforeSpin = mState;
    ObjPenguin::startSpin();
  }
}

void ObjPenguinS::updateModelMatrix() {
  Object::updateModelMatrix();

  EGG::Matrix34f mtx = getTransform();
  EGG::Vector3f up(mtx(0, 1), mtx(1, 1), mtx(2, 1));
  up = VEC3_fromNeg(up);
  setColumn(mtx, 1, up);
  mReflection->setTransformAndPosition(mtx);
  mReflection->updateModelMatrix();
}

ObjPenguinSReflection::ObjPenguinSReflection(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {}

ObjPenguinM::ObjPenguinM(const System::MapdataGeoObj& gobj) : ObjPenguin(gobj) {
  mSpinEffect = new ObjEggEffect("rk_pgnSpin_m_l");
  mSlideEffectScale = 2.0f;
}

ObjPenguinL::ObjPenguinL(const System::MapdataGeoObj& gobj) : ObjPenguin(gobj) {
  mSlideEffectScale = 8.0f;
  static_cast<volatile f32&>(mSpinEffectScale) = 2.5f;
  mSpinEffect = new ObjEggEffect("rk_pgnSpin_m_l");
}

void ObjPenguinL::onStart() { ObjPenguin::onStart(); }

void ObjPenguinL::updateModelMatrix() { Object::updateModelMatrix(); }

ObjPenguinReflection::ObjPenguinReflection(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj) {}
