#include "geo/course/ObjPylon01.hpp"

#include "field/KCollision.hpp"

#include "field/CollisionEntries.hpp"
#include "field/CollisionInfo.hpp"
#include "field/CourseModel.hpp"
#include "item/ItemMath.hpp"
#include "kart/KartObjectProxy.hpp"
#include "model/AnmDirector.hpp"
#include "model/Light.hpp"
#include "model/ModelDirector.hpp"
#include "system/RaceConfig.hpp"
#include "system/RaceManager.hpp"

extern "C" {
extern const EGG::Vector3f lbl_802A4100; // zero
extern const EGG::Vector3f RKSystem_ey;
extern const EGG::Vector3f lbl_802A4148; // ez
extern u32* const lbl_1_rodata_16FAC;    // null
EGG::Vector3f VEC3_fromCross(const EGG::Vector3f& a, const EGG::Vector3f& b);
const EGG::Vector3f& PlayerPointers_getMalCol2(Kart::KartObjectProxy*);
Light* ScnMgr_acquireLight();
}

using namespace Field;

static f32 sMaxPushDistance = 1200.0f;
static f32 sLaunchSpeed = 100.0f;
static f32 sSpinSpeed = 0.5f;
static f32 sGravity = 3.0f;
static f32 sLaunchSpeedRatio = 0.7f;

// What a standing cone rests on, and what a flying one bounces off
#define PYLON_REST_MASK 0x60e8dfff
#define PYLON_FLY_MASK 0x6cebdfff

// The first constant of the file comes before the one of the first function that needs a number.
static inline void useFirstConstant() { f32 zero = 0.0f; }

static inline f32 getLength(const EGG::Vector3f& v) { return EGG::Mathf::sqrt(v.squaredLength()); }

static inline u32 hasType(const u32& typeMask, u32 types) { return typeMask & types; }

static inline f32 getDistance(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  EGG::Vector3f difference = VEC3_sub(a, b);
  return getLength(difference);
}

static inline f32 getAngle(const EGG::Vector3f& a, const EGG::Vector3f& b) {
  f32 dot = a.dot(b);
  EGG::Vector3f cross = VEC3_fromCross(a, b);
  return EGG::Mathf::atan2(getLength(cross), dot);
}

static inline void playAnimation(ModelDirector* model, u32 idx, f32 frame, f32 rate) { model->getAnmDirector()->play(idx, frame, rate); }
static inline void setAnimationFrame(ModelDirector* model, AnmType type, f32 frame) {
  model->getAnmDirector()->getActive(type)->setFrameAndUpdateRate(frame);
}

static inline bool hasFloor(const Field::ColInfo& colInfo) { return colInfo.floorDist > -FLT_MIN; }

inline void ObjPylon01::updateLight(u32* typeMask) {
  if (mModel) {
    if (*typeMask) {
      Field::findClosestCollisionEntry(typeMask, 0xffffffff);
    }
    mModel->mLight->mShade = (Field::closestCollisionEntry->attribute >> 8) & 7;
  }
}

ObjPylon01::ObjPylon01(const System::MapdataGeoObj& gobj, u32 kind)
    : ObjectCollidable(gobj), mColor(mGobj->getSetting(0)), mStartPosition(mPosition), mStartScale(mScale),
      mStartRotation(getRotation()), mGhostPylon(nullptr), mKind(kind) {
  useFirstConstant();
  if (MapObjManager::spInstance->mIsTimeTrial && mKind == KIND_NORMAL &&
      System::RaceConfig::spInstance->mRaceScenario.mPlayerCount == 2 &&
      System::RaceConfig::spInstance->mRaceScenario.mPlayers[1].mPlayerType ==
          System::RaceConfig::Player::TYPE_GHOST) {
    mGhostPylon = new ObjPylon01(gobj, KIND_GHOST);
    mGhostPylon->init();
  }
}

u32 ObjPylon01::getDrawPriority() const { return mKind == KIND_GHOST ? 1 : 12; }

void ObjPylon01::loadModels() { Object::loadModels(ScnMgr_acquireLight()); }

void ObjPylon01::loadAnimations() {
  const char* names[] = {"pylon01"};
  AnmType types[] = {ANM_TYPE_CLR};
  linkAnimations(names, types, 1, nullptr);
  playAnimation(mModel, 0, mColor, 0.0f);
  setAnimationFrame(mModel, ANM_TYPE_CLR, mColor);
}

void ObjPylon01::onStart() {
  mState = STATE_STANDING;
  mStateStart = 0;
  mVelocity = lbl_802A4100;
  mBounceCount = 0;
  for (s32 i = 0; i < NEIGHBOUR_COUNT; i++) {
    mNeighbours[i] = nullptr;
  }
  setPositionY(getPositionY() - 20.0f);

  Field::ColInfo colInfo;
  u32 typeMask = 0;
  if (Field::CourseModel::spInstance->checkSphereFullPush(
          Vec3_add(mPosition, Vec3_scale(RKSystem_ey, 120.0f)), Vec3_add(mPosition, Vec3_scale(RKSystem_ey, 140.0f)),
          PYLON_FLY_MASK, &colInfo, &typeMask, 120.0f, 0)) {
    setPosition(Vec3_add(mPosition, colInfo.tangentOff));
    if (typeMask & KCL_TYPE_FLOOR) {
      setUpAndForward(colInfo.floorNrm, lbl_802A4148);
      updateLight(&typeMask);
    }
  }

  s32 count = MapObjManager::spInstance->getManagedObjectCount();
  for (s32 i = 0; i < count; i++) {
    ObjPylon01* pylon = (ObjPylon01*)MapObjManager::spInstance->getManagedObject(i);
    if (pylon->mKind != mKind) {
      continue;
    }
    if (getDistance(pylon->mPosition, mPosition) < 2400.0f) {
      for (s32 j = 0; j < NEIGHBOUR_COUNT; j++) {
        if (mNeighbours[j] == nullptr) {
          mNeighbours[j] = pylon;
          break;
        }
      }
      for (s32 j = 0; j < NEIGHBOUR_COUNT; j++) {
        if (pylon->mNeighbours[j] == nullptr) {
          pylon->mNeighbours[j] = this;
          break;
        }
      }
    }
  }
  MapObjManager::spInstance->registerManagedObject(this);
  linkSound(0);
}

inline bool ObjPylon01::checkCourse(const EGG::Vector3f& nextPosition, Field::ColInfo& colInfo, u32& typeMask) {
  u32 mask = getStateFrames() < 5 ? 0 : KCL_TYPE_FLOOR;
  return Field::CourseModel::spInstance->checkSphereFullPush(nextPosition, mPosition,
                                                             (mask | KCL_TYPE_WALL) & PYLON_FLY_MASK, &colInfo,
                                                             &typeMask, 140.0f * getScaleX(), 0);
}
void ObjPylon01::update() {
  switch (mState) {
  case STATE_FLYING: {
    mVelocity.y -= sGravity;
    if (mVelocity.squaredLength() < 0.5f || mPosition.y < 0.0f || (f32)getStateFrames() > 300.0f) {
      mStateStart = System::RaceManager::spInstance->timer;
      mState = STATE_VANISHING;
      break;
    }
    Field::ColInfo colInfo;
    u32 typeMask = 0;
    if (checkCourse(Vec3_add(mPosition, mVelocity), colInfo, typeMask)) {
      EGG::Vector3f normal = RKSystem_ey;
      if (hasType(typeMask, KCL_TYPE_FLOOR) && getStateFrames() > 5) {
        normal = colInfo.floorNrm;
        fn_1_2CE580(&mVelocity, &mVelocity, normal, 0.6f, 0.4f, 0.0f);
        mVelocity.y = 0.75f * -mVelocity.y;
        startSoundLimited(0x1fa, 0.0f);
        updateLight(&typeMask);
      } else if (hasType(typeMask, KCL_TYPE_WALL)) {
        normal = colInfo.wallNrm;
        fn_1_2CE580(&mVelocity, &mVelocity, normal, 0.6f, 0.4f, 0.0f);
        startSoundLimited(0x1fa, 0.0f);
      }
      setRotation(Vec3_add(getRotation(), mSpin));
      setPosition(Vec3_add(Vec3_add(mPosition, mVelocity), colInfo.tangentOff));
      if (mBounceCount >= 4) {
        setState(STATE_VANISHING);
      }
      mBounceCount++;
    } else {
      setRotation(Vec3_add(getRotation(), mSpin));
      setPosition(Vec3_add(mPosition, mVelocity));
    }
    break;
  }
  case STATE_VANISHING:
    if (getStateFrames() > 10) {
      setState(STATE_HIDDEN);
      setRotation(mStartRotation);
      disableCollision();
    } else {
      setRotation(Vec3_add(getRotation(), mSpin));
      setScale(1.0f / getStateFrames());
      disableCollision();
    }
    break;
  case STATE_HIDDEN:
    if (getStateFrames() > 900) {
      setState(STATE_APPEARING);
      setRotation(mStartRotation);
      setVisible(true);
    } else {
      setVisible(false);
    }
    break;
  case STATE_APPEARING:
    enableCollision();
    setVisible(true);
    if (getStateFrames() > 10) {
      mBounceCount = 0;
      setState(STATE_STANDING);
      mVelocity = lbl_802A4100;
      mSpin = lbl_802A4100;
      setPosition(mStartPosition);
      setScale(mStartScale);
      setRotation(mStartRotation);
      setPositionY(mPosition.y - 10.0f);

      Field::ColInfo colInfo;
      u32 typeMask = 0;
      if (Field::CourseModel::spInstance->checkSphereFullPush(
              Vec3_add(mPosition, Vec3_scale(Vec3_scale(RKSystem_ey, 120.0f), mScale.x)),
              Vec3_add(mPosition, Vec3_scale(Vec3_scale(RKSystem_ey, 130.0f), mScale.x)), PYLON_REST_MASK, &colInfo,
              &typeMask, 120.0f * getScaleX(), 0)) {
        setPosition(Vec3_add(mPosition, colInfo.tangentOff));
        if (typeMask & KCL_TYPE_FLOOR) {
          setUpAndForward(colInfo.floorNrm, lbl_802A4148);
          startSoundLimited(0x1fb, 0.0f);
          updateLight(&typeMask);
          mState = STATE_STANDING;
        }
      }
    } else {
      mBounceCount = 0;
      mVelocity = lbl_802A4100;
      mSpin = lbl_802A4100;
      setPosition(Vec3_add(mStartPosition, Vec3_scale(Vec3_scale(RKSystem_ey, 100.0f), 10 - getStateFrames())));
      setScale(mStartScale);
      setRotation(mStartRotation);

      Field::ColInfo colInfo;
      u32 typeMask = 0;
      if (Field::CourseModel::spInstance->checkSphereFull(
              Vec3_add(mPosition, Vec3_scale(Vec3_scale(RKSystem_ey, 120.0f), mScale.x)),
              Vec3_add(mPosition, Vec3_scale(Vec3_scale(RKSystem_ey, 130.0f), mScale.x)), PYLON_REST_MASK, &colInfo,
              lbl_1_rodata_16FAC, 120.0f * getScaleX(), 0)) {
        setPosition(Vec3_add(mPosition, colInfo.tangentOff));
        if (typeMask & KCL_TYPE_FLOOR) {
          setUpAndForward(colInfo.floorNrm, lbl_802A4148);
          startSoundLimited(0x1fb, 0.0f);
          updateLight(&typeMask);
          mState = STATE_STANDING;
        }
      }
    }
    break;
  case STATE_PUSHED:
    if (getStateFrames() > 5) {
      mState = STATE_STANDING;
    }
    break;
  }
}

KartReaction ObjPylon01::onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                     ObjectReaction objectReaction, EGG::Vector3f& push) {
  if (MapObjManager::spInstance->mIsTimeTrial) {
    u8 playerIdx = kart->getPlayerIdx();
    if (System::RaceConfig::spInstance->mRaceScenario.mPlayers[playerIdx].mPlayerType ==
            System::RaceConfig::Player::TYPE_GHOST &&
        playerIdx == 1) {
      if (mKind != KIND_GHOST) {
        return KART_REACTION_NONE;
      }
    } else if (mKind == KIND_GHOST) {
      return KART_REACTION_NONE;
    }
  }

  u32 timer = System::RaceManager::spInstance->timer;
  if (mState == STATE_APPEARING) {
    launch(kart, push, 0.5f);
    mStateStart = System::RaceManager::spInstance->timer;
    return KART_REACTION_17;
  }
  s32 frames = timer - mStateStart;
  if (frames > 5 && mState == STATE_PUSHED) {
    mState = STATE_STANDING;
    return KART_REACTION_17;
  }
  if (frames > 5 && mState == STATE_FLYING) {
    ObjectCollidable::onNormalCollision(kart);
    return KART_REACTION_17;
  }
  if (mState == STATE_FLYING) {
    return KART_REACTION_NONE;
  }
  if ((kart->getSpeedRatioCapped() < sLaunchSpeedRatio || mState == STATE_PUSHED) && mState != STATE_VANISHING &&
      mState != STATE_HIDDEN) {
    pushAside(push);
    mState = STATE_PUSHED;
    const EGG::Vector3f& forward = PlayerPointers_getMalCol2(kart);
    f32 angle = EGG::Mathf::abs(getAngle(push, forward));
    if (angle < 0.5235988f || 2.6179941f < angle) {
      return KART_REACTION_17;
    }
    return KART_REACTION_NONE;
  }
  if (mState == STATE_STANDING) {
    launch(kart, push, kart->getSpeedRatioCapped());
    mStateStart = System::RaceManager::spInstance->timer;
    return KART_REACTION_17;
  }
  ObjectCollidable::onNormalCollision(kart);
  return KART_REACTION_17;
}

ItemReaction ObjPylon01::onItemCollision(Item::ItemObj* item, ItemReaction itemReaction, ObjectReaction objectReaction,
                                         EGG::Vector3f& itemSpeed) {
  if (&itemSpeed != nullptr && (mState == STATE_STANDING || mState == STATE_PUSHED)) {
    mStateStart = System::RaceManager::spInstance->timer;
    launch(nullptr, itemSpeed, 0.5f);
    startSoundLimited(0x1f9, 0.0f);
  }
  return ITEM_REACTION_NONE;
}

void ObjPylon01::pushAside(const EGG::Vector3f& push) {
  setPosition(VEC3_sub(mPosition, push));
  for (s32 i = 0; i < NEIGHBOUR_COUNT; i++) {
    if (mNeighbours[i]) {
      EGG::Vector3f distance;
      if (getCollision()->check(*mNeighbours[i]->getCollision(), distance)) {
        setPosition(Vec3_add(mPosition, distance));
      }
    }
  }

  EGG::Vector3f offset = VEC3_sub(mPosition, mStartPosition);
  if (getLength(offset) > sMaxPushDistance) {
    offset.x += push.z;
    offset.z -= push.x;
    offset.normalise2();
    setPosition(Vec3_add(mStartPosition, Vec3_scale(offset, sMaxPushDistance)));
  }
  setPositionY(getPositionY() - 20.0f);

  Field::ColInfo colInfo;
  u32 typeMask = 0;
  if (Field::CourseModel::spInstance->checkSphereFullPush(Vec3_add(mPosition, Vec3_scale(RKSystem_ey, 120.0f)),
                                                          mPosition, PYLON_REST_MASK, &colInfo, &typeMask, 120.0f,
                                                          0)) {
    setPosition(Vec3_add(mPosition, colInfo.tangentOff));
    if (hasFloor(colInfo)) {
      setUpAndForward(colInfo.floorNrm, lbl_802A4148);
    }
    updateLight(&typeMask);
  }
}

void ObjPylon01::launch(Kart::KartObjectProxy* kart, EGG::Vector3f& push, f32 speed) {
  if (kart) {
    ObjectCollidable::onNormalCollision(kart);
  }
  mState = STATE_FLYING;
  mVelocity.set(-push.x, 0.0f, -push.z);
  mVelocity.normalise2();
  mSpin = Vec3_scale(Vec3_scale(mVelocity, speed), sSpinSpeed);
  mVelocity.y = 0.85f;
  mVelocity *= speed * sLaunchSpeed;
  push.normalise2();
}

void ObjPylon01::onNormalCollision(Kart::KartObjectProxy* kart) {
  f64 zero = 0.0; // the original has this constant and never reads it
}
