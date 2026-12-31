#include "geo/ObjectCollidable.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"

#include "field/CourseModel.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "item/ItemObj.hpp"
extern EGG::Vector3f VEC_INFINITY;
extern u32* const lbl_1_rodata_16FAC;
namespace Field { EGG::Vector3f getColumn(const EGG::Matrix34f&, int); }
using EGG::Vector3f;

extern "C" {
float SinFIdx__Q24nw4r4mathFf(float);
float crossXZ__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRCQ23EGG8Vector3f(const Vector3f&, const Vector3f&, const Vector3f&);
Vector3f fn_1_1CC994(const Vector3f&, const Vector3f&, float);
float lbl_1_data_131A0 = 0.1f;
float kuriboMaxWalkSpeed = 10.0f;
float kuriboReverseBegin = 45.0f;
float kuriboReverseEnd = 55.0f;
float kuriboForwardBegin = 15.0f;
float kuriboForwardEnd = 25.0f;
float lbl_1_data_131B8 = 1.5f;
float kuriboSquashHeight = 0.1f;
float kuriboSquashPeriod = 5.0f;
float kuriboSquashWidth = 1.5f;
float lbl_1_data_131C8 = 10.0f;
float lbl_1_data_131CC = 50.0f;
}
#pragma force_active on
struct SparkColor { u8 r, g, b, a; };
static const SparkColor sparkColor = {255, 0, 0, 255};
static const float zero[] = {0.0f};
#pragma force_active reset

#define ZERO zero[0]
// The methods of AnmHolder without their default versions, which would add a zero of their own to the constants of this file.
struct AnimationCalls {
  virtual float getFrameCount() const = 0;
};

namespace Objects {

/// Goomba that walks back and forth along a route.
class Kuribo : public ObjectCollidable, public StatePtmfTrigger<Kuribo> {
public:
  explicit Kuribo(const System::MapdataGeoObj& gobj);
  ~Kuribo() override;

  void onStart() override;
  void drawDebug() override;
  void update() override;
  u32 getPropertiesBitfield() override { return 3; }
  void loadAnimations() override {
    static const char left[8] = "walk_l";
    static const char right[8] = "walk_r";
    const char* names[2] = {left, right};
    AnmType types[2] = {ANM_TYPE_CHR, ANM_TYPE_CHR};
    linkAnimations(names, types, 2, nullptr);
  }
  virtual u32 getAnimationCount() { return 2; }
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                           ObjectReaction objectReaction, EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;

  void enterIdle();
  void calcIdle();
  void enterWalk();
  void calcWalk();

  void calcSquash();
  void startStomp();
  void calcStomp();
  void startHit();
  void calcHit();
  void checkSphereFull() NEVER_INLINE;
  void calcRot(float rate);
  void calcMatFromRotAndForward();
  void calcAnim();
  void calcAnimTimer();

  void playWalk(u32 index) {
    float rate = mAnimRate;
    float frame = mAnimTimer;
    mModel->getAnmDirector()->play(index, frame, rate);
    setAnimFrame(mAnimTimer);
  }
  void setAnimFrame(float frame) {
    mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setFrameAndUpdateRate(frame);
  }
  void calcDamage() {
    if (mSquashed) calcSquash();
    if (mStomped) calcStomp();
    if (mHit) calcHit();
  }
  s16 mRespawnTime;            // 0xd0
  f32 mAccel;                  // 0xd4
  f32 mAnimRate;               // 0xd8
  EGG::Vector3f mForward;      // 0xdc
  f32 mAnimDuration;           // 0xe8
  Vector3f mThrowDirection, mRailDirection;
  bool mSpawnItem;
  u32 mCurrFrame;              // 0x108
  f32 mCurrSpeed;              // 0x10c
  EGG::Vector3f mSmoothedUp;   // 0x110
  EGG::Vector3f mFloorNrm;     // 0x11c
  f32 mAnimTimer;              // 0x128
  float mHeight, mWidth;
  u16 mSquashDuration;
  bool mSquashed;              // 0x136
  int mSquashFrames;
  bool mStomped;               // 0x13c
  int mStompFrames;            // 0x140
  bool mHit;                   // 0x144
  u8 _145[0x148 - 0x145];
  int mHitFrames;              // 0x148
};

extern "C" Kuribo::Entry lbl_1_data_131D0[] = {
  {0, &Kuribo::enterIdle, &Kuribo::calcIdle},
  {1, &Kuribo::enterWalk, &Kuribo::calcWalk},
  {2, &Kuribo::startStomp, &Kuribo::calcStomp},
  {3, &Kuribo::startHit, &Kuribo::calcHit}
};
static_assert(sizeof(Kuribo) == 0x14c);

Kuribo::Kuribo(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x83\x4e\x83\x8a\x83\x7b\x81\x5b") {
  1.0f;
  mRespawnTime = mGobj->getSetting(0);
  mAnimRate = mGobj->getSetting(2) / 100.0f;
  mAccel = mGobj->getSetting(1) / 100.0f;
  initStates(this, lbl_1_data_131D0);
  bool spawn = false;
  if (!MapObjManager::spInstance->mIsTimeTrial && (int)System::RaceConfig::spInstance->mRaceScenario.mSettings.mItemMode != 3) spawn = true;
  mSpawnItem = spawn;
}

Kuribo::~Kuribo() {}

void Kuribo::onStart() {
  updateMatrix();
  mForward = Field::getColumn(mTransform, 2);
  mRail->init(0, ZERO);
  mRail->setSpeed(ZERO);
  linkSound(0);
  mCurrSpeed = ZERO;
  mSquashed = false;
  mSquashFrames = 0;
  mStomped = false;
  mStompFrames = 0;
  mHit = false;
  mHitFrames = 0;
  mAnimTimer = ZERO;
  mCurrFrame = 0;
  mThrowDirection = mForward;
  mRailDirection = mRail->getCurTangentDir();
  playWalk(0);
  mAnimDuration = ((AnimationCalls*)mModel->getAnmDirector()->getActive(ANM_TYPE_CHR))->getFrameCount();
  setAnimFrame(mAnimTimer);
  mNextState = 1;
}

void Kuribo::drawDebug() {}

void Kuribo::update() {
  calcAnimTimer();
  calcState();
  mCurrFrame++;
}

extern "C" {
void fn_1_1CCD74(Kuribo*, const Vector3f&);
void drawDebugCircle__7ObjectsFv(const Vector3f&, const Vector3f&, const SparkColor*, float);
extern void* spInstance__Q24Item11ItemManager;
void spawnThrown__Q24Item11ItemManagerFQ24Item9ItemObjIdRCQ23EGG8Vector3fRCQ23EGG8Vector3fl(void*, int, const Vector3f&, const Vector3f&, int);
}

template <class Owner>
static inline void squash(Kuribo* self, Owner owner, bool withItem) {
  self->disableCollision();
  self->startSoundLimited(0x22a, ZERO);
  self->mHeight = 1.0f;
  self->mWidth = 1.0f;
  self->mSquashDuration = 0;
  self->mSquashed = true;
  self->mSquashFrames = 0;
  if (withItem) {
    SparkColor color = sparkColor;
    drawDebugCircle__7ObjectsFv(self->mPosition, self->mThrowDirection, &color, 1000.0f);
    if (self->mSpawnItem)
      spawnThrown__Q24Item11ItemManagerFQ24Item9ItemObjIdRCQ23EGG8Vector3fRCQ23EGG8Vector3fl(
          spInstance__Q24Item11ItemManager, 3, self->mPosition, Vec3_scale(self->mThrowDirection, lbl_1_data_131CC), owner);
    int id = self->getId();
    System::RaceConfig* config = System::RaceConfig::spInstance;
    MissionRaceView* race = (MissionRaceView*)System::RaceManager::spInstance;
    if (config->mRaceScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
        (int)config->mRaceScenario.mCompetitionSettings.objective == 5) {
      MissionModeView* mode = race->mMode;
      if (id < 1 || mode->countsHit(id)) mode->mHits++;
    }
  }
}

static inline void hitByKart(Kuribo* self, Kart::KartObjectProxy* kart) {
  fn_1_1CCD74(self, *playerPointers_getSpeed(kart));
  if (!self->mSquashed) {
    fn_1_800C4(kart, false);
    squash(self, kart->getPlayerIdx(), true);
  }
}

KartReaction Kuribo::onCollision(Kart::KartObjectProxy* kart, KartReaction reaction,
                                  ObjectReaction objectReaction, Vector3f& push) {
  switch (objectReaction) {
  case OBJECT_REACTION_3: hitByKart(this, kart); break;
  case OBJECT_REACTION_5: hitByKart(this, kart); break;
  }
  return reaction;
}

static inline void hitByItem(Kuribo* self, Item::ItemObj* item, bool down) {
  if (item) fn_1_1CCD74(self, item->mSpeed);
  if (!self->mSquashed) {
    if (item) {
      int owner = !(item->mFlags78 & 0x8000) ? item->mPlayerIdx : 12;
      squash(self, owner, true);
    } else if (!down) squash(self, 12, false);
  }
}

ItemReaction Kuribo::onItemCollision(Item::ItemObj* item, ItemReaction reaction,
                                      ObjectReaction objectReaction, Vector3f& speed) {
  bool down = mSquashed || mStomped;
  switch (objectReaction) {
  case OBJECT_REACTION_3: hitByItem(this, item, down); break;
  case OBJECT_REACTION_4: hitByItem(this, item, down); break;
  case OBJECT_REACTION_5: hitByItem(this, item, down); break;
  case OBJECT_REACTION_6: hitByItem(this, item, down); break;
  }
  return reaction;
}

void Kuribo::enterIdle() {}

void Kuribo::calcIdle() {
  if (mStateFrames > mRail->getCurPoint().settings[0]) {
    if (mRail->isMovementDirectionForward()) playWalk(0);
    else playWalk(1);
    mNextState = 1;
  }
  checkSphereFull();
  calcRot(lbl_1_data_131A0);
  calcMatFromRotAndForward();
  calcDamage();
}

void Kuribo::enterWalk() {}

void Kuribo::calcWalk() {
  calcAnim();
  if (mSquashed) {
    calcSquash();
  }
  if (mStomped) {
    calcStomp();
  }
  if (mHit) {
    calcHit();
  }
}

extern "C" void fn_1_1CC0AC(Kuribo* self, int owner, bool withItem) {
  squash(self, owner, withItem);
}

void Kuribo::calcSquash() {
  calcAnim();
  float amplitude = lbl_1_data_131B8 - 1.0f;
  if (lbl_1_data_131B8 <= 2.0f && mHeight < 1.0f) amplitude = 1.0f;
  float angle = 6.2831855f * mSquashFrames / (4.0f * kuriboSquashPeriod);
  mHeight = 1.0f + amplitude * SinFIdx__Q24nw4r4mathFf(40.743664f * angle);
  if (mHeight < kuriboSquashHeight) {
    mHeight = kuriboSquashHeight;
    mSquashDuration = mSquashFrames;
    mSquashed = false;
    mSquashFrames = 0;
    startStomp();
    setScale(Vector3f(kuriboSquashWidth, kuriboSquashHeight, kuriboSquashWidth));
  } else {
    if (mHeight < 1.0f) {
      mWidth += 0.1f;
      if (mWidth > kuriboSquashWidth) mWidth = kuriboSquashWidth;
    }
    setScale(Vector3f(mWidth, mHeight, mWidth));
    mSquashFrames++;
  }
}

void Kuribo::startStomp() {
  mStomped = true;
  mStompFrames = 0;
}

void Kuribo::calcStomp() {
  calcAnim();
  if (mStompFrames + mSquashDuration > mRespawnTime) {
    mStomped = false;
    mStompFrames = 0;
    startHit();
  } else {
    if (mStompFrames > 71) setVisible(false);
    else if (mStompFrames > 70) {
      if (mStompFrames % 5) setVisible(false);
      else setVisible(true);
    } else if (mStompFrames > 50) {
      if (mStompFrames % 3 == 0) setVisible(false);
      else setVisible(true);
    } else if (mStompFrames > 30) {
      if (mStompFrames % 10 == 0) setVisible(false);
      else setVisible(true);
    }
    mStompFrames++;
  }
}

void Kuribo::startHit() {
  setVisible(true);
  startSoundLimited(0x22b, ZERO);
  mHit = true;
  mHitFrames = 0;
}

void Kuribo::calcHit() {
  calcAnim();
  float angle = 6.2831855f * mHitFrames / (4.0f * lbl_1_data_131C8);
  mHeight = lbl_1_data_131B8 * SinFIdx__Q24nw4r4mathFf(40.743664f * angle);
  if (mHitFrames > lbl_1_data_131C8 && mHeight <= 1.0f) {
    mHit = false;
    mHitFrames = 0;
    enableCollision();
    setScale(Vector3f(1.0f, 1.0f, 1.0f));
  } else {
    mWidth += 0.1f;
    if (mWidth > 1.0f) mWidth = 1.0f;
    setScale(Vector3f(mWidth, mHeight, mWidth));
    mHitFrames++;
  }
}

namespace Output {
#ifdef __MWERKS__
extern "C" void Vec3_scale(Vector3f*, const Vector3f*, float);
extern "C" void VEC3_sub(Vector3f*, const Vector3f*, const Vector3f*);
extern "C" void Vec3_add(Vector3f*, const Vector3f*, const Vector3f*);
#else
static inline void Vec3_scale(Vector3f* out, const Vector3f* a, float s) {
  *out = ::Vec3_scale(*a, s);
}
static inline void VEC3_sub(Vector3f* out, const Vector3f* a, const Vector3f* b) {
  *out = ::VEC3_sub(*a, *b);
}
static inline void Vec3_add(Vector3f* out, const Vector3f* a, const Vector3f* b) {
  *out = ::Vec3_add(*a, *b);
}
#endif
}
void Kuribo::checkSphereFull() {
  if (mCurrentState) setPositionY(mPosition.y - 2.0f);
  Vector3f offset(ZERO, 50.0f, ZERO);
  struct FloorCheck {
    Vector3f low, high, offset, normal;
    u8 pad30[0x18];
    float distance;
    u8 pad4C[0xc];
    void* drivable;
  } info;
  info.low.set(ZERO, ZERO, ZERO);
  info.high.set(ZERO, ZERO, ZERO);
  info.drivable = nullptr;
  Vector3f center;
  Output::Vec3_add(&center,&mPosition,&offset);
  if (Field::CourseModel::spInstance->checkSphereFull(center,VEC_INFINITY,0x20e80fff,(Field::ColInfo*)&info,lbl_1_rodata_16FAC,50.0f,0)) {
    Vector3f p;
    Output::Vec3_add(&p, &mPosition, &info.offset);
    float z = p.z;
    float y = p.y;
    float x = p.x;
    setPosition(x, y, z);
    if (isNonNegative(info.distance)) mFloorNrm = info.normal;
  }
}

void Kuribo::calcRot(float rate) {
  mSmoothedUp = fn_1_1CC994(mSmoothedUp, mFloorNrm, rate);
  bool small = mSmoothedUp.z*mSmoothedUp.z + (mSmoothedUp.x*mSmoothedUp.x + mSmoothedUp.y*mSmoothedUp.y) <= FLT_EPSILON;
  if (small) mSmoothedUp.set(ZERO, 1.0f, ZERO);
  else mSmoothedUp.normalise2();
}

extern "C" __declspec(noinline) Vector3f fn_1_1CC994(const Vector3f& a, const Vector3f& b, float t) {
  Vector3f diff, scaled, sum;
  Output::VEC3_sub(&diff, &b, &a);
  Output::Vec3_scale(&scaled, &diff, t);
  Output::Vec3_add(&sum, &a, &scaled);
  const Vector3f& result = sum;
  return result;
}

void Kuribo::calcMatFromRotAndForward() { setUpAndForward(mSmoothedUp, mForward); }

void Kuribo::calcAnim() {
  bool accelerate;
  if (mRail->isMovementDirectionForward())
    accelerate = mAnimTimer > kuriboForwardBegin && mAnimTimer < kuriboForwardEnd;
  else
    accelerate = mAnimTimer > kuriboReverseBegin && mAnimTimer < kuriboReverseEnd;
  if (accelerate) {
    mCurrSpeed += mAccel;
    if (mCurrSpeed > kuriboMaxWalkSpeed) mCurrSpeed = kuriboMaxWalkSpeed;
    mRail->setSpeed(mCurrSpeed);
  } else {
    mCurrSpeed -= mAccel;
    if (mCurrSpeed < ZERO) mCurrSpeed = ZERO;
    mRail->setSpeed(mCurrSpeed);
  }
  mPosition.x = mRail->getCurPos().x;
  mDirtyFlags |= DIRTY_POSITION;
  mPosition.z = mRail->getCurPos().z;
  mDirtyFlags |= DIRTY_POSITION;
  if (mRail->calc() == 2) {
    mNextState = 0;
    mCurrSpeed = ZERO;
  }
  checkSphereFull();
  calcRot(lbl_1_data_131A0);
  calcMatFromRotAndForward();
}

extern "C" void fn_1_1CCC24(Kuribo* self) { self->calcDamage(); }

void Kuribo::calcAnimTimer() {
  float elapsed = mCurrFrame * mAnimRate;
  mAnimTimer = elapsed;
  // Preserve the elapsed frame store before wrapping it to the animation.
  *(volatile float*)&mAnimTimer = elapsed - mAnimDuration * (int)(elapsed / mAnimDuration);
  bool damaged = mSquashed || mStomped || mHit;
  if (!damaged) setAnimFrame(mAnimTimer);
}

extern "C" __declspec(noinline) void fn_1_1CCD74(Kuribo* self, const Vector3f& velocity) {

  // Remove the component of the impact along the route.
  float dot = self->mRailDirection.z * velocity.z + (self->mRailDirection.x * velocity.x + self->mRailDirection.y * velocity.y);
  Vector3f parallel, lateral, center, sum, point;
  Output::Vec3_scale(&parallel, &self->mRailDirection, dot);
  Output::VEC3_sub(&lateral, &velocity, &parallel);
  Field::RailInterpolator* route = self->mRail;
  Output::Vec3_add(&sum, &route->mPoints[0].pos, &static_cast<const Field::RailInterpolator*>(route)->mPoints[route->mPointCount - 1].pos);
  Output::Vec3_scale(&center, &sum, 0.5f);
  self->mThrowDirection = self->mForward;
  Output::Vec3_add(&point, &center, &lateral);
  route = self->mRail;
  bool reverse = crossXZ__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRCQ23EGG8Vector3f(point, route->mPoints[0].pos, static_cast<const Field::RailInterpolator*>(route)->mPoints[route->mPointCount - 1].pos) > ZERO;
  if (reverse) {
    self->mThrowDirection.x *= -1.0f;
    self->mThrowDirection.y *= -1.0f;
    self->mThrowDirection.z *= -1.0f;
  }
}

} // namespace Objects
