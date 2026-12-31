// Shy Guy on a snowboard, DK Summit. It rides along a route and jumps at the ramps.
// Behaviour and some names from Kinoko (MIT): source/game/field/obj/ObjectHeyho.cc
// Class layout from Pulsar (MIT): GameSource/MarioKartWii/Objects/Collidable/Heyho.hpp

#include "field/CourseModel.hpp"
#include "field/Rail.hpp"
#include "field/RailManager.hpp"
#include "geo/obj/ObjectUtil.hpp"
#include "geo/obj/SphereTest.hpp"
#include "geo/obj/StatePtmfTrigger.hpp"

extern "C" {
extern const EGG::Vector3f lbl_802A4148; // forward axis
extern const EGG::Vector3f VEC_INFINITY;
extern u32* const lbl_1_rodata_16FAC; // null
void makeUprightMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(const EGG::Vector3f& position, const EGG::Vector3f& forward, EGG::Matrix34f& mtx);
void GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(
    const nw4r::g3d::ScnMdlSimple* model, EGG::Matrix34f* out, s32 type, u32 nodeIdx);
void makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(EGG::Matrix34f& mtx, const EGG::Vector3f& translation);
}

class ObjHeyho : public ObjectCollidable, public StatePtmfTrigger<ObjHeyho> {
public:
  enum State { STATE_MOVE, STATE_JUMP };
  enum Animation { ANIMATION_MOVE = 1, ANIMATION_JUMP = 2, ANIMATION_LAND = 3 };
  enum Color { COLOR_RED, COLOR_YELLOW, COLOR_GREEN };

  explicit ObjHeyho(const System::MapdataGeoObj& gobj);
  ~ObjHeyho() override;

  void onStart() override;
  void drawDebug() override;
  void update() override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE | PROPERTY_DEBUG_DRAW; }
  void updateShadow() override;
  void updateCollision() override {
    if (getCollision()) {
      EGG::Vector3f translation(0.0f, sCollisionHeight, 0.0f);
      EGG::Matrix34f offset;
      offset.makeZero();
      makeT__Q23EGG9Matrix34fFRCQ23EGG8Vector3f(offset, translation);
      EGG::Matrix34f mtx;
      getTransform().multiplyTo(offset, mtx);
      getCollision()->transform(mtx, mScale, mStartVelocity);
    }
  }
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;
  virtual u32 getAnimationCount() { return 4; }
  void loadAnimations() override {
    const char* names[4] = {"body_color", "move", "jump", "jump_ed"};
    AnmType types[4] = {ANM_TYPE_TEX_PAT, ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR};
    linkAnimations(names, types, 4, nullptr);
  }

  void enterMove();
  void calcMove();
  void enterJump();
  void calcJump();

  void startSpin();
  void calcSpin();
  void calcStateTransition();
  void calcMotion();
  void calcOrientation();
  void checkShadow();
  void updateFixedShadow();

  void setAnimation(Animation animation) {
    mModel->getAnmDirector()->play(animation, 0.0f, 1.0f);
    mAnimation = animation;
  }
  void setPositionX(f32 x) {
    mDirtyFlags |= DIRTY_POSITION;
    mPosition.x = x;
  }
  void setPositionZ(f32 z) {
    mDirtyFlags |= DIRTY_POSITION;
    mPosition.z = z;
  }

  s32 mColor;                   // 0xd0
  f32 mMaxSpeed;                // 0xd4
  f32 mTopY;                    // 0xd8, of the higher end of the route
  EGG::Vector3f mMidpoint;      // 0xdc, lowest point of the route
  EGG::Vector3f mStartVelocity; // 0xe8
  f32 mSpeed;                   // 0xf4
  f32 mAccel;                   // 0xf8, squared speed lost per unit of height
  f32 mMaxSpeedSquared;         // 0xfc
  EGG::Vector3f mUp;            // 0x100, follows the floor
  EGG::Vector3f mForward;       // 0x10c
  EGG::Vector3f mFloorNormal;   // 0x118
  EGG::Vector3f mStartForward;  // 0x124
  bool mIsTouchingFloor;        // 0x130
  s32 mAnimation;               // 0x134
  bool mIsFalling;              // 0x138, off the route
  f32 mLaunchSpeed;             // 0x13c
  s16 mJumpFrame;               // 0x140
  s16 mTurnStartFrame;          // 0x142
  s16 mTurnRate;                // 0x144, degrees per frame
  bool mHasFixedShadow;         // 0x146
  f32 mFirstRampY;              // 0x148
  f32 mLastRampY;               // 0x14c
  u16 mPointCount;              // 0x150
  bool mIsSpinning;             // 0x152, after a hit
  u16 mSpinFrame;               // 0x154
  EGG::Vector3f mHitForward;    // 0x158
  f32 mSpinAngle;               // 0x164, degrees
  f32 mSpinDecel;               // 0x168
  EGG::Vector3f mSpinForward;   // 0x16c
  f32 mLastSpinAngle;           // 0x178

  static Entry sStates[2];
  static f32 sRadius;
  static f32 sSphereOffset;
  static f32 sFloorOffset;
  static f32 sUnused;
  static f32 sGravity;
  static f32 sCollisionHeight;
  static f32 sShadowHeight;
  static f32 sShadowDistance;
  static s32 sSpinDuration;
  static f32 sSpinRate;
};
static_assert(sizeof(ObjHeyho) == 0x17c);

static nw4r::math::VEC3 interpolateHeyhoUp(f32 rate, const EGG::Vector3f& from, const EGG::Vector3f& to) NEVER_INLINE;
static inline f32 toRadians(f32 degrees) { f32 r = degrees; r *= 0.017453292f; return r; }
static inline bool hasFloor(const Field::ColInfo& colInfo) { return colInfo.floorDist > -FLT_MIN; }
static inline bool isFinished(AnmHolder* anm) { return anm->getFrame() >= anm->getFrameCount(); }

ObjHeyho::Entry ObjHeyho::sStates[2] = {
    {STATE_MOVE, &ObjHeyho::enterMove, &ObjHeyho::calcMove},
    {STATE_JUMP, &ObjHeyho::enterJump, &ObjHeyho::calcJump},
};
f32 ObjHeyho::sRadius = 100.0f;
f32 ObjHeyho::sSphereOffset = 10.0f;
f32 ObjHeyho::sFloorOffset = 30.0f;
f32 ObjHeyho::sUnused = 5.0f;
f32 ObjHeyho::sGravity = 1.0f;
f32 ObjHeyho::sCollisionHeight = 100.0f;
f32 ObjHeyho::sShadowHeight = 400.0f;
f32 ObjHeyho::sShadowDistance = 300.0f;
s32 ObjHeyho::sSpinDuration = 120;
f32 ObjHeyho::sSpinRate = 40.0f;

static inline const Field::RailPoint& getNextPoint(const Field::RailInterpolator* rail) {
  return rail->mPoints[rail->mNextPointIdx];
}

static inline Field::Rail* getRail(const System::MapdataGeoObj& gobj) {
  return Field::RailManager::sInstance->getRail(gobj.getPathId());
}

ObjHeyho::ObjHeyho(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x83\x77\x83\x43\x83\x7a\x81\x5b"), mColor(gobj.getSetting(1)),
      mMaxSpeed(gobj.getSetting(0)),
      mTopY(getRail(gobj)->getPoints()[0].pos.y >=
                    getRail(gobj)->getPoints()[gobj.getPointInfo()->getPointCount() - 1].pos.y
                ? getRail(gobj)->getPoints()[0].pos.y
                : getRail(gobj)->getPoints()[gobj.getPointInfo()->getPointCount() - 1].pos.y),
      mMidpoint(getRail(gobj)->getPoints()[gobj.getPointInfo()->getPointCount() / 2].pos) {
  mFirstRampY = getRail(gobj)->getPointPos(1).y;
  const System::MapdataPointInfo* info = gobj.getPointInfo();
  Field::Rail* rail = getRail(gobj);
  u16 lastRamp = info->getPointCount() - 2;
  mLastRampY = rail->getPointPos(lastRamp).y;
  mPointCount = getRail(gobj)->getPointCount();
  mMaxSpeedSquared = mMaxSpeed * mMaxSpeed;
  mAccel = mMaxSpeedSquared / (mTopY - mMidpoint.y);
  initStates(this, sStates);
}

ObjHeyho::~ObjHeyho() {}

void ObjHeyho::onStart() {
  if (mRail) {
    mRail->init(mRail->mPointCount / 2, 0.0f);
    f32 z = mRail->getCurPos().z;
    f32 y = mRail->getCurPos().y;
    f32 x = mRail->getCurPos().x;
    setPosition(x, y, z);
    f32 height = y - mMidpoint.y;
    mSpeed = checkedSqrt(mMaxSpeedSquared - mAccel * height);
    assign(mStartVelocity, Vec3_fromScale(mRail->getCurTangentDir(), mSpeed));
    mIsTouchingFloor = false;
    mUp = RKSystem_ey;
    mForward = lbl_802A4148;
    mStartForward = mRail->getCurTangentDir();
    mIsFalling = false;
    mJumpFrame = 0;
    mTurnStartFrame = 5;
    mTurnRate = 12;
    mIsSpinning = false;
    mSpinFrame = 0;
    mHitForward = lbl_802A4148;
    mSpinAngle = 0.0f;
    mSpinDecel = 0.0f;
    mSpinForward = lbl_802A4148;
    mLastSpinAngle = 0.0f;
  }
  f32 colorFrame = mColor;
  mModel->getAnmDirector()->play(0, colorFrame, 0.0f);
  linkSound(0);
  setAnimation(ANIMATION_MOVE);
}

void ObjHeyho::drawDebug() {}

void ObjHeyho::update() {
  calcStateTransition();
  calcMotion();
  calcState();
  if (mIsSpinning) {
    calcSpin();
  }
  calcOrientation();
  updateFixedShadow();
}

KartReaction ObjHeyho::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                   ObjectReaction objectReaction, EGG::Vector3f& push) {
  switch (objectReaction) {
  case OBJECT_REACTION_NONE:
    return kartReaction;
  case OBJECT_REACTION_3:
    if (!mIsSpinning) {
      fn_1_800C4(kart, false);
      startSpin();
    }
    return kartReaction;
  case OBJECT_REACTION_5:
    if (!mIsSpinning) {
      fn_1_800C4(kart, false);
      startSpin();
    }
    return kartReaction;
  }
  return kartReaction;
}

ItemReaction ObjHeyho::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                       EGG::Vector3f& itemSpeed) {
  switch (objectReaction) {
  case OBJECT_REACTION_3:
    if (!mIsSpinning) {
      startSpin();
    }
    break;
  case OBJECT_REACTION_4:
    if (!mIsSpinning) {
      startSpin();
    }
    break;
  case OBJECT_REACTION_5:
    if (!mIsSpinning) {
      startSpin();
    }
    break;
  case OBJECT_REACTION_6:
    if (!mIsSpinning) {
      startSpin();
    }
    break;
  }
  return itemReaction;
}

static inline const nw4r::g3d::ScnMdlSimple* getScnMdl(const EGG::ScnMdlEx* model) {
  return model->mType == 1 ? (const nw4r::g3d::ScnMdlSimple*)model->mScnObj : nullptr;
}

static inline void makeShadowMtx(EGG::Matrix34f& mtx, const EGG::Vector3f& position, const EGG::Vector3f& up) {
  makeUprightMatrix__7ObjectsFRCQ23EGG8Vector3fRCQ23EGG8Vector3fRQ23EGG9Matrix34f(Vec3_add(position, Vec3_scale(RKSystem_ey, 50.0f)), up, mtx);
}

void ObjHeyho::updateShadow() {
  EGG::Matrix34f modelMtx;
  GetScnMtxPos__Q34nw4r3g3d12ScnMdlSimpleCFPQ34nw4r4math5MTX34Q44nw4r3g3d6ScnObj13ScnObjMtxTypeUl(
      getScnMdl(mModel->mCurScnMdl), &modelMtx, 1, 0);
  EGG::Vector3f up = getColumn__5FieldFRCQ23EGG9Matrix34fi(modelMtx, 1);
  EGG::Matrix34f mtx;
  makeShadowMtx(mtx, mPosition, up);
  if (mHasFixedShadow) {
    EGG::Vector3f position = mPosition;
    position.y = mFirstRampY + sShadowHeight;
    setColumn(mtx, 3, position);
  }
  mShadowModel->setMtx(mtx);
}

void ObjHeyho::enterMove() {}

void ObjHeyho::calcMove() {
  EGG::Vector3f direction = VEC3_sub(getNextPoint(mRail).pos, mRail->getCurPoint().pos);
  assign(mForward, direction);
  mIsTouchingFloor = false;
  Field::ColInfo colInfo;
  EGG::Vector3f offset(0.0f, sSphereOffset, 0.0f);
  EGG::Vector3f center = Vec3_add(mPosition, offset);
  f32 radius = sRadius;
  if (Field::CourseModel::spInstance->checkSphereFull(center, VEC_INFINITY, 0x20e80fff, &colInfo, lbl_1_rodata_16FAC,
                                                      radius, 0)) {
    mIsTouchingFloor = true;
    if (hasFloor(colInfo)) {
      mFloorNormal = colInfo.floorNrm;
    }
    EGG::Vector3f position = Vec3_add(mPosition, colInfo.tangentOff);
    EGG::Vector3f floorOffset = Vec3_scale(mFloorNormal, sRadius - sSphereOffset - sFloorOffset);
    setPosition(VEC3_sub(position, floorOffset));
    if (mAnimation == ANIMATION_LAND) {
      if (isFinished(getAnm(this, ANM_TYPE_CHR))) {
        setAnimation(ANIMATION_MOVE);
      }
    }
    holdSoundLimited(0x2b5, 0.0f);
  }
}

void ObjHeyho::enterJump() {
  mJumpFrame = 0;
  startSoundLimited(0x2b6, 0.0f);
}

void ObjHeyho::calcJump() {
  mIsTouchingFloor = false;
  Field::ColInfo colInfo;
  u32 typeMask = 0;
  EGG::Vector3f offset(0.0f, sSphereOffset, 0.0f);
  EGG::Vector3f center = Vec3_add(mPosition, offset);
  f32 radius = sRadius;
  if (Field::CourseModel::spInstance->checkSphereFull(center, VEC_INFINITY, 0xeaf8bdff, &colInfo, &typeMask, radius,
                                                      0)) {
    mIsTouchingFloor = true;
    if (hasFloor(colInfo)) {
      mFloorNormal = colInfo.floorNrm;
    }
    setPositionX(mPosition.x + colInfo.tangentOff.x - mFloorNormal.x * (sRadius - sSphereOffset - sFloorOffset));
    setPositionZ(mPosition.z + colInfo.tangentOff.z - mFloorNormal.z * (sRadius - sSphereOffset - sFloorOffset));
    if (!(typeMask & 0x2000) && mAnimation != ANIMATION_MOVE) {
      assign(mForward, VEC3_sub(getNextPoint(mRail).pos, mRail->getCurPoint().pos));
      if (mAnimation == ANIMATION_JUMP) {
        setAnimation(ANIMATION_LAND);
      }
    } else {
      mIsTouchingFloor = false;
      const EGG::Vector3f& next = getNextPoint(mRail).pos;
      const EGG::Vector3f& current = mRail->getCurPoint().pos;
      if (next.y > current.y) {
        assign(mForward, VEC3_sub(next, mMidpoint));
      } else {
        assign(mForward, VEC3_sub(current, mMidpoint));
      }
      if (mColor == COLOR_RED) {
        if (mJumpFrame - mTurnStartFrame >= 0 && mJumpFrame - mTurnStartFrame <= 720 / mTurnRate) {
          EGG::Matrix34f mtx;
          mtx.setAxisRotation(mUp, (f32)(mJumpFrame - mTurnStartFrame) * toRadians((f32)-mTurnRate));
          setColumn(mtx, 3, lbl_802A4100);
          assign(mForward, mtx.multVector(mForward));
        }
      }
      mJumpFrame++;
    }
  }
  if (mRail->getSegmentT() > 0.6f && mAnimation == ANIMATION_MOVE) {
    setAnimation(ANIMATION_JUMP);
  }
}

void ObjHeyho::startSpin() {
  mIsSpinning = true;
  mSpinFrame = 0;
  mHitForward = mForward;
  mSpinDecel = 0.8f * sSpinRate / sSpinDuration;
}

void ObjHeyho::calcSpin() {
  mSpinForward = mForward;
  if (mSpinFrame < sSpinDuration) {
    mSpinAngle = sSpinRate * mSpinFrame - 0.5f * mSpinDecel * mSpinFrame * mSpinFrame;
    rotateAroundAxis__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(mUp, mSpinForward, toRadians(-mSpinAngle));
    mForward = mSpinForward;
    mLastSpinAngle = mSpinAngle;
  } else {
    mSpinAngle = mLastSpinAngle + 0.1f * sSpinRate * (mSpinFrame - sSpinDuration);
    rotateAroundAxis__7ObjectsFRCQ23EGG8Vector3fRQ23EGG8Vector3ff(mUp, mSpinForward, toRadians(-mSpinAngle));
    if (mIsTouchingFloor || mCurrentState != STATE_JUMP) {
      EGG::Vector3f spinForward = mSpinForward;
      EGG::Vector3f forward = mForward;
      spinForward.y = 0.0f;
      forward.y = 0.0f;
      if (spinForward.dot(forward) > 0.97f) {
        mIsSpinning = false;
      }
    } else {
      mForward = mSpinForward;
    }
  }
  holdSoundLimited(0x2b8, 0.0f);
  mSpinFrame++;
}

void ObjHeyho::calcStateTransition() {
  if (mRail->getCurPoint().settings[1] == 0 ||
      getNextPoint(mRail).settings[1] == 0) {
    if (mCurrentState != STATE_MOVE) {
      mNextState = STATE_MOVE;
    }
  } else {
    if (mCurrentState != STATE_JUMP) {
      mNextState = STATE_JUMP;
    }
  }
}

void ObjHeyho::calcMotion() {
  if (!mIsFalling) {
    f32 speedSquared = mMaxSpeedSquared - mAccel * (mPosition.y - mMidpoint.y);
    if (speedSquared <= 0.0f) {
      speedSquared = 0.001f;
    }
    mSpeed = checkedSqrt(speedSquared);
    mRail->setSpeed(mSpeed);
    if (mRail->calc() == Field::RailInterpolator::STATUS_RAIL_END) {
      mLaunchSpeed = mSpeed;
      if (mSpeed > 1.0f) {
        mIsFalling = true;
      }
    }
    if (mCurrentState == STATE_MOVE && !mIsTouchingFloor) {
      setPositionX(mRail->getCurPos().x);
      setPositionZ(mRail->getCurPos().z);
    } else {
      setPosition(mRail->getCurPos());
    }
  } else {
    mSpeed -= sGravity;
    setPositionY(getPositionY() + mSpeed);
  }
  if (mSpeed < 0.0f && __fabsf(mPosition.y - mRail->getCurPos().y) <= -mSpeed) {
    mSpeed = mLaunchSpeed;
    mIsFalling = false;
  }
}

void ObjHeyho::calcOrientation() {
  assign(mUp, interpolateHeyhoUp(0.2f, mUp, mFloorNormal));
  mUp.normalise2();
  mForward.normalise2();
  setUpAndForward(mUp, mForward);
}

static nw4r::math::VEC3 interpolateHeyhoUp(f32 rate, const EGG::Vector3f& from, const EGG::Vector3f& to) {
  EGG::Vector3f difference = VEC3_sub(to, from);
  EGG::Vector3f step = Vec3_scale(difference, rate);
  return Vec3_add(from, step);
}

// The same check as checkShadow(), which nothing calls. update() contains this copy, and the compiler orders its
// registers differently.
inline void ObjHeyho::updateFixedShadow() {
  mHasFixedShadow = false;
  Field::RailInterpolator* rail = mRail;
  s32 next = rail->mNextPointIdx;
  if (next == 0 || rail->mCurrPointIdx == 0) {
    if (mPosition.y - mFirstRampY > sShadowDistance) {
      mHasFixedShadow = true;
    }
  } else {
    s32 count = mPointCount;
    s32 last = count - 1;
    if (last == next || last == rail->mCurrPointIdx) {
      if (mPosition.y - mLastRampY > sShadowDistance) {
        mHasFixedShadow = true;
      }
    }
  }
}

void ObjHeyho::checkShadow() {
  mHasFixedShadow = false;
  s16 next = mRail->mNextPointIdx;
  s16 current;
  if (next == 0 || (current = mRail->mCurrPointIdx) == 0) {
    if (mPosition.y - mFirstRampY > sShadowDistance) {
      mHasFixedShadow = true;
    }
  } else if (mPointCount - 1 == next || mPointCount - 1 == current) {
    if (mPosition.y - mLastRampY > sShadowDistance) {
      mHasFixedShadow = true;
    }
  }
}
