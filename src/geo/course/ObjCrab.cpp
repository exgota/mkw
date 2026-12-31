#define EGG_VECTOR3F_DESTRUCTOR
#include "field/KCollision.hpp"

#include "effect/Items.hpp"
#include "field/CollisionEntries.hpp"
#include "field/CollisionInfo.hpp"
#include "field/CourseModel.hpp"
#include "field/MatrixUtil.hpp"
#include "geo/ObjectCollidable.hpp"
#include "geo/obj/EffectList.hpp"
#include "item/ItemObj.hpp"
#include "kart/KartObjectProxy.hpp"
#include "model/AnmDirector.hpp"
#include "system/RaceManager.hpp"

#pragma legacy_struct_alignment on // loadAnimations copies its flags byte by byte
/// A crab that walks sideways along its route and rests at some points. A hit sends it flying; later it falls back
/// onto its route from above.
class ObjCrab : public ObjectCollidable, public EffectList {
public:
  explicit ObjCrab(const System::MapdataGeoObj& gobj);
  ~ObjCrab() override;

  void onStart() override;
  void update() override;
  KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction, ObjectReaction objectReaction,
                           EGG::Vector3f& push) override;
  ItemReaction onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                               EGG::Vector3f& itemSpeed) override;
  u32 getPropertiesBitfield() override { return PROPERTY_UPDATE; }
  virtual u32 vfEc() { return 3; }
  void loadAnimations() override {
    const char* names[] = {"walk_r", "walk_l", "wait"};
    AnmType types[] = {ANM_TYPE_CHR, ANM_TYPE_CHR, ANM_TYPE_CHR};
    u8 blends[] = {true, true, true};
    linkAnimations(names, types, 3, blends);
  }

private:
  enum State { STATE_WALK, STATE_PAUSE, STATE_FLY, STATE_RETURN };
  enum Step { STEP_ENTER, STEP_RUN, STEP_LEAVE };
  enum Animation { ANIMATION_WALK_RIGHT, ANIMATION_WALK_LEFT, ANIMATION_WAIT };
  enum EffectIdx { EFFECT_HIDE, EFFECT_SPLASH, EFFECT_SAND };

  void setState(u32 state);
  void setAnimationRate(f32 rate) { mModel->getAnmDirector()->getActive(ANM_TYPE_CHR)->setUpdateRate(rate); }
  /// The crab walks sideways, so it stands at a right angle to its route.
  void turnToSide() {
    mAngles.x = 0.0f;
    mAngles.y = 3.14159265f / 2.0f;
    mAngles.z = 0.0f;
    if (mFacesOtherSide) {
      mAngles.y = -mAngles.y;
    }
    if (!mRail->isMovementDirectionForward()) {
      mAngles.y = -mAngles.y;
    }
  }

  static u32 sCount;

  // 0xb0: EffectList
  u32 mIndex;                    // 0xb8
  f32 mSpeed;                    // 0xbc
  u32 mPauseFrames;              // 0xc0
  u32 mPauseFrame;               // 0xc4
  bool mIsPausing;               // 0xc8
  u32 mFrame;                    // 0xcc
  bool mFacesOtherSide;          // 0xd0
  EGG::Vector3f mAngles;         // 0xd4
  EGG::Matrix34f mLaunchMtx;     // 0xe0, forward is the direction the crab flies to
  u8 _110[0x140 - 0x110];
  EGG::Vector3f mLaunchVelocity; // 0x140
  EGG::Vector3f mLaunchPosition; // 0x14c
  EGG::Vector3f mHitPosition;    // 0x158, where the hit came from
  u32 mEndFrame;                 // 0x164
  bool mHasLanded;               // 0x168
  bool mHasWater;                // 0x169
  f32 mWaterY;                   // 0x16c
  f32 mFallHeight;               // 0x170
  s32 mState;                    // 0x174
  u32 mStep;                     // 0x178
  u32 mStateFrame;               // 0x17c
};
static_assert(sizeof(ObjCrab) == 0x180);
#pragma legacy_struct_alignment off

#include "field/VectorDivide.hpp"
#include "field/VectorUtil.hpp"
#include "geo/course/CourseRace.hpp"

using namespace Field;

extern "C" const EGG::Vector3f lbl_802A4100; // zero
extern EGG::Vector3f RKSystem_ey;

static f32 sRadius = 10.0f;
static inline f32 getRadius() { return sRadius; }
static f32 sWalkSpeed = 9.0f; // at which the animation has its normal speed
static f32 sWalkAnimationRate = 1.0f;
static u32 sSpinFrames = 45;
static f32 sLaunchSpeed = 74.0f;
static f32 sLaunchAngle = 0.78f;
static f32 sVelocityRate = 0.99f;
static f32 sCenterHeight = 105.0f;
static u32 sFlyFrames = 300;
static f32 sEffectDepth = -50.0f;
static f32 sFallHeight = -250.0f;
static f32 sFallTilt = 1.0f;
static f32 sFallSpeed = 5.0f;
static f32 sTiltHeight = -70.0f;
static f32 sTiltRate = 0.05f;
static u32 sSandFrames = 20;
s16 sCrabUnused[4] = {-1, 0, 0, 0};

u32 ObjCrab::sCount;
static EGG::Vector3f sSpin(0.0f, 0.0f, 0.5f);
static EGG::Vector3f sGravity(0.0f, -2.4f, 0.0f);
static f32 sFlyAnimationRate;
static f32 sSandHeight;
inline EGG::Vector3f::~Vector3f() {}

static inline f32 getLength(const EGG::Vector3f& v) { return EGG::Mathf::sqrt(v.squaredLength()); }

static inline Item::ItemObjId getObjId(const Item::ItemObj* item) { return item->mObjId; }

/// Copies the elements one by one.
static inline void copyMatrix(EGG::Matrix34f& to, const EGG::Matrix34f& from) {
  const f32* source = &from.mtx[0][0];
  f32* target = &to.mtx[0][0];
  for (int i = 0; i < 12; i++) {
    f32 value = source[i];
    target[i] = value;
  }
}

ObjCrab::ObjCrab(const System::MapdataGeoObj& gobj)
    : ObjectCollidable(gobj, "\x83J\x83j"), EffectList(3) { // "crab"
  mIndex = sCount;
  create(EFFECT_HIDE, "rk_crabHide", false);
  create(EFFECT_SPLASH, "rk_crabPocha", false);
  create(EFFECT_SAND, "rk_crab", true);
  sCount++;
}

ObjCrab::~ObjCrab() { sCount--; }

void ObjCrab::onStart() {
  mRail->init(0, 0.0f);
  mFacesOtherSide = mGobj->getSetting(1) != 0;
  turnToSide();
  mSpeed = mGobj->getSetting(0);
  mRail->setSpeed(mSpeed);
  Object::setPosition(mRail->getCurPos());

  EGG::Matrix34f mtx;
  mtx.makeIdentity();
  EGG::Matrix34f part;
  part.makeR(EGG::Vector3f(0.0f, mAngles.y, 0.0f));
  part.multiplyTo(mtx, mtx);
  copyMatrix(part, makeBasis(mRail->getCurTangentDir(), RKSystem_ey));
  part.multiplyTo(mtx, mtx);
  setTransform(mtx);

  setVisible(true);
  set9d(true);
  mModel->getAnmDirector()->play(ANIMATION_WAIT, 0.0f, 1.0f);
  setClipInfo(EFFECT_SAND, getClipInfo());
  setClipInfo(EFFECT_HIDE, getClipInfo());
  setClipInfo(EFFECT_SPLASH, getClipInfo());
  linkSound(0);
  mFrame = System::RaceManager::spInstance->timer;
  mPauseFrames = 0;
  mPauseFrame = 0;
  mIsPausing = false;
  setState(STATE_WALK);
}

void ObjCrab::update() {
  u32 timer = System::RaceManager::spInstance->timer;
  for (; mFrame <= timer; mFrame++) {
    if (mIsPausing) {
      mPauseFrame++;
      if (mPauseFrames <= mPauseFrame) {
        mRail->setSpeed(mSpeed);
        mIsPausing = false;
        continue;
      }
    } else {
      RailInterpolator::Status status = mRail->calc();
      if (status == RailInterpolator::STATUS_SEGMENT_END || status == RailInterpolator::STATUS_RAIL_END) {
        u16 setting = mRail->getCurPoint().settings[0];
        s16 frames = setting;
        if (frames > 0) {
          mRail->setSpeed(0.0f);
          mPauseFrames = frames;
          mPauseFrame = 0;
          mIsPausing = true;
        }
      }
    }

    while (true) {
      if (mState == STATE_WALK) {
        if (mStep == STEP_ENTER) {
          setVisible(true);
          set9d(true);
          bool isForward = mRail->isMovementDirectionForward();
          u32 animation;
          if (mFacesOtherSide) {
            animation = isForward != 0;
          } else {
            if (isForward) {
              animation = ANIMATION_WALK_RIGHT;
            } else {
              animation = ANIMATION_WALK_LEFT;
            }
          }
          mModel->getAnmDirector()->playBlend(animation, false, 0.0f, 1.0f);
          setAnimationRate(sWalkAnimationRate * mSpeed / sWalkSpeed);
          mStep = STEP_RUN;
        } else if (mStep == STEP_RUN) {
          Object::setPosition(mRail->getCurPos());
          calcAll();
          if (mIsPausing) {
            mStep = STEP_LEAVE;
          }
          break;
        } else {
          setState(STATE_PAUSE);
        }
      } else if (mState == STATE_PAUSE) {
        if (mStep == STEP_ENTER) {
          Object::setPosition(mRail->getCurPos());
          turnToSide();
          EGG::Matrix34f mtx;
          mtx.makeIdentity();
          EGG::Matrix34f part;
          part.makeR(EGG::Vector3f(0.0f, mAngles.y, 0.0f));
          part.multiplyTo(mtx, mtx);
          copyMatrix(part, makeBasis(mRail->getCurTangentDir(), RKSystem_ey));
          part.multiplyTo(mtx, mtx);
          setTransform(mtx);
          setVisible(true);
          set9d(true);
          mModel->getAnmDirector()->playBlend(ANIMATION_WAIT, false, 0.0f, 1.0f);
          mStep = STEP_RUN;
        } else if (mStep == STEP_RUN) {
          calcAll();
          if (!mIsPausing) {
            mStep = STEP_LEAVE;
          }
          break;
        } else {
          setState(STATE_WALK);
        }
      } else if (mState == STATE_FLY) {
        if (mStep == STEP_ENTER) {
          turnToSide();
          EGG::Matrix34f mtx;
          mtx.makeIdentity();
          EGG::Matrix34f part;
          part.makeR(mAngles);
          part.multiplyTo(mtx, mtx);
          copyMatrix(part, makeBasis(mRail->getCurTangentDir(), RKSystem_ey));
          part.multiplyTo(mtx, mtx);
          setTransform(mtx);

          EGG::Vector3f up = getColumn(getTransform(), 1);
          EGG::Vector3f position = rejectFrom(mPosition, EGG::Vector3f(up));
          EGG::Vector3f hitPosition = rejectFrom(mHitPosition, EGG::Vector3f(up));
          EGG::Vector3f direction = VEC3_sub(position, hitPosition);
          if (direction.isSmall()) {
            direction = VEC3_fromNeg(getColumn(getTransform(), 2));
          }
          direction.normalise2();
          mLaunchMtx.copyFrom(makeBasis(direction, up));
          EGG::Matrix34f rise;
          setColumn(rise, 3, lbl_802A4100);
          rise.setAxisRotation(getColumn(mLaunchMtx, 0), -sLaunchAngle);
          direction = rise.multVector(direction);
          mLaunchVelocity = Vec3_scale(direction, sLaunchSpeed);
          mLaunchPosition = Vec3_add(mRail->getCurPos(), Vec3_scale(up, sCenterHeight));
          set9d(false);
          mHasLanded = false;
          mHasWater = Effects::Mgr::sInstance->mHasWater;
          if (mHasWater) {
            mWaterY = Effects::Mgr::sInstance->mWaterHeight;
          }
          mModel->getAnmDirector()->playBlend(ANIMATION_WAIT, true, 0.0f, 1.0f);
          setAnimationRate(sFlyAnimationRate);
          mStateFrame = 0;
          mEndFrame = sFlyFrames;
          mStep = STEP_RUN;
        } else if (mStep == STEP_RUN) {
          f32 t = (f32)mStateFrame / sSpinFrames;
          if (1.0f < t) {
            t = 1.0f;
          }
          EGG::Vector3f angles = interpolate(EGG::Vector3f(sSpin), EGG::Vector3f(lbl_802A4100), t);
          mLaunchVelocity =
              interpolate(EGG::Vector3f(mLaunchVelocity), Vec3_add(mLaunchVelocity, sGravity), sVelocityRate);
          mLaunchPosition += mLaunchVelocity;

          EGG::Matrix34f mtx;
          mtx.copyFrom(getTransform());
          setColumn(mtx, 3, Vec3_scale(getColumn(mtx, 1), -sCenterHeight));
          EGG::Matrix34f flight;
          flight.makeIdentity();
          EGG::Matrix34f toLaunch;
          toLaunch.mtx[0][0] = mLaunchMtx.mtx[0][0];
          toLaunch.mtx[0][1] = mLaunchMtx.mtx[1][0];
          toLaunch.mtx[0][2] = mLaunchMtx.mtx[2][0];
          toLaunch.mtx[1][0] = mLaunchMtx.mtx[0][1];
          toLaunch.mtx[1][1] = mLaunchMtx.mtx[1][1];
          toLaunch.mtx[1][2] = mLaunchMtx.mtx[2][1];
          toLaunch.mtx[2][0] = mLaunchMtx.mtx[0][2];
          toLaunch.mtx[2][1] = mLaunchMtx.mtx[1][2];
          toLaunch.mtx[2][2] = mLaunchMtx.mtx[2][2];
          setColumn(toLaunch, 3, getColumn(mLaunchMtx, 3));
          toLaunch.multiplyTo(flight, flight);
          EGG::Matrix34f spin;
          spin.makeR(angles);
          spin.multiplyTo(flight, flight);
          mLaunchMtx.multiplyTo(flight, flight);
          flight.multiplyTo(mtx, mtx);
          setColumn(mtx, 3, Vec3_add(getColumn(mtx, 3), mLaunchPosition));
          setTransformAndPosition(mtx);

          ColInfo colInfo;
          u32 typeMask = 0;
          if (mLaunchVelocity.y < 0.0f && !mHasLanded) {
            EGG::Vector3f effectPosition;
            u32 effect;
            if (CourseModel::spInstance->checkSphereFullPush(mLaunchPosition, VEC_INFINITY, 0x20e80fff, &colInfo,
                                                             &typeMask, getRadius(), 0)) {
              EGG::Vector3f offset = colInfo.tangentOff;
              f32 length = getLength(offset);
              if (!offset.isSmall()) {
                EGG::Vector3f normal = offset;
                normal.normalise2();
                EGG::Vector3f push;
                if (length < sRadius) {
                  push = Vec3_scale(VEC3_fromNeg(normal), sRadius - length);
                } else {
                  push = Vec3_scale(normal, length - sRadius);
                }
                effectPosition =
                    Vec3_add(Vec3_add(getTransform().multVector(Vec3_scale(RKSystem_ey, sCenterHeight)), push),
                             Vec3_scale(colInfo.floorNrm, sEffectDepth));
                effect = typeMask & 4 ? findClosestCollisionEntry(&typeMask, 4, 4) : 0;
                mHasLanded = true;
              }
              if (mStateFrame + 3 < mEndFrame) {
                mEndFrame = mStateFrame + 3;
              }
            } else if (MapObjManager::spInstance->mWater &&
                       mLaunchPosition.y - sRadius < MapObjManager::getWaterHeight()) {
              effectPosition.set(mLaunchPosition.x, MapObjManager::getWaterHeight(), mLaunchPosition.z);
              effect = EFFECT_SPLASH;
              mHasLanded = true;
            } else if (mHasWater && mLaunchPosition.y - sRadius < mWaterY) {
              effectPosition.set(mLaunchPosition.x, mWaterY, mLaunchPosition.z);
              effect = EFFECT_SPLASH;
              mHasLanded = true;
            }
            if (mHasLanded) {
              start(effect);
              EffectList::setScale(effect, getScale());
              EffectList::setPosition(effect, effectPosition);
              if (mStateFrame + 3 < mEndFrame) {
                mEndFrame = mStateFrame + 3;
              }
            }
          }
          if (mEndFrame == mStateFrame) {
            setVisible(false);
          }
          calcAll();
          mStateFrame++;
          f32 distance = getLength(VEC3_sub(mRail->getCurPos(), mRail->mPoints[mRail->getNextPointIdx()].pos));
          f32 returnDistance = sWalkSpeed * (-sFallHeight / sFallSpeed + sFallTilt / sTiltRate);
          if (!mIsPausing && returnDistance < distance && sFlyFrames <= mStateFrame) {
            mStep = STEP_LEAVE;
          }
          break;
        } else {
          setState(STATE_RETURN);
        }
      } else if (mState == STATE_RETURN) {
        if (mStep == STEP_ENTER) {
          f32 speed = mSpeed / sWalkSpeed;
          mAngles.set(0.0f, 3.14159265f / 2.0f, -sFallTilt);
          if (mFacesOtherSide) {
            mAngles.y = -mAngles.y;
            mAngles.z = -mAngles.z;
          }
          if (!mRail->isMovementDirectionForward()) {
            mAngles.y = -mAngles.y;
            mAngles.z = -mAngles.z;
          }
          mFallHeight = sFallHeight;
          setVisible(true);
          set9d(true);
          mModel->getAnmDirector()->playBlend(mRail->isMovementDirectionForward() != 0, false, 0.0f, 1.0f);
          setAnimationRate(sWalkAnimationRate * speed);
          start(EFFECT_SAND, sSandFrames);
          EffectList::setScale(EFFECT_SAND, getScale());
          mStep = STEP_RUN;
        } else if (mStep == STEP_RUN) {
          f32 speed = mSpeed / sWalkSpeed;
          if (mFallHeight < -sFallSpeed * speed) {
            mFallHeight += sFallSpeed * speed;
          } else {
            mFallHeight = 0.0f;
          }
          Object::setPosition(Vec3_add(mRail->getCurPos(), EGG::Vector3f(0.0f, mFallHeight, 0.0f)));
          if (sTiltHeight <= mFallHeight) {
            if (sTiltRate * speed <= mAngles.z) {
              mAngles.z -= sTiltRate * speed;
            } else if (mAngles.z <= -sTiltRate * speed) {
              mAngles.z += sTiltRate * speed;
            } else {
              mAngles.z = 0.0f;
            }
          }

          EGG::Matrix34f mtx;
          mtx.makeIdentity();
          EGG::Matrix34f part;
          part.makeR(EGG::Vector3f(0.0f, 0.0f, mAngles.z));
          part.multiplyTo(mtx, mtx);
          part.makeR(EGG::Vector3f(0.0f, mAngles.y, 0.0f));
          part.multiplyTo(mtx, mtx);
          copyMatrix(part, makeBasis(mRail->getCurTangentDir(), RKSystem_ey));
          part.multiplyTo(mtx, mtx);
          setTransform(mtx);

          EGG::Vector3f sandPosition = Vec3_add(mRail->getCurPos(), Vec3_scale(RKSystem_ey, sSandHeight));
          EffectList::setPosition(EFFECT_SAND, sandPosition);
          calcAll();
          if (0.0f <= mFallHeight && 0.0f == mAngles.z) {
            mStep = STEP_LEAVE;
          }
          break;
        } else {
          setState(STATE_WALK);
        }
      } else {
        break;
      }
    }
  }
}

KartReaction ObjCrab::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                  ObjectReaction objectReaction, EGG::Vector3f& push) {
  if (mState == STATE_FLY) {
    return KART_REACTION_NONE;
  }
  if (objectReaction == OBJECT_REACTION_3 || objectReaction == OBJECT_REACTION_5) {
    if (kart) {
      mHitPosition = kart->getPos();
    } else {
      mHitPosition = mPosition;
    }
    setState(STATE_FLY);
    ((RaceManagerView*)System::RaceManager::spInstance)->addMissionObjectHit(getId());
  }
  return kartReaction;
}

ItemReaction ObjCrab::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                      EGG::Vector3f& itemSpeed) {
  if (mState == STATE_FLY) {
    return ITEM_REACTION_NONE;
  }
  if (objectReaction == OBJECT_REACTION_3 || objectReaction == OBJECT_REACTION_5) {
    if (item) {
      if (getObjId(item) == Item::OBJ_KOURA_GREEN || getObjId(item) == Item::OBJ_KOURA_RED) {
        mHitPosition = VEC3_sub(mPosition, item->mSpeed);
      } else {
        mHitPosition = item->mPos;
      }
    } else {
      mHitPosition = mPosition;
    }
    setState(STATE_FLY);
    ((RaceManagerView*)System::RaceManager::spInstance)->addMissionObjectHit(getId());
  }
  return itemReaction;
}

void ObjCrab::setState(u32 state) {
  mState = state;
  mStep = STEP_ENTER;
  mStateFrame = 0;
}
