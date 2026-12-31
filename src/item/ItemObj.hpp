// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Item/Obj/ItemObj.hpp
#pragma once

#include "geo/ClipInfo.hpp"
#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggQuat.hpp>
#include <egg/math/eggVector.hpp>

#include "field/KCollision.hpp"
// needs KCollision.hpp
#include "field/CollisionInfo.hpp"

#include "field/CollisionEntries.hpp"
#include "geo/BoxColUnit.hpp"
#include "item/ItemObjParam.hpp"

class ModelDirector;
class Light;
struct BoxColUnit;
class ShadowModelDirector;
class ItemSoundActor;

namespace Kart {
class KartObjectProxy;
}

namespace Item {

class ItemPlayerObj;
class ItemObj;
struct ItemEvent;

// Called when an object touches another one: where it is and which way to it.
typedef void (ItemObj::*ItemObjHitFunc)(const EGG::Vector3f& pos, const EGG::Vector3f& dir);

// Creates a model that needs more than ModelDirector.
typedef ModelDirector* (*ItemModelFunc)(ClipInfo* clipInfo);

struct ItemModelAnim {
  const char* mName;
  u32 mType;
};

// Directions in world space
struct ItemAxes {
  EGG::Vector3f mSide;
  EGG::Vector3f mUp;
  EGG::Vector3f mFront;

  void reset() {
    mSide.set(1.0f, 0.0f, 0.0f);
    mUp.set(0.0f, 1.0f, 0.0f);
    mFront.set(0.0f, 0.0f, 1.0f);
  }

  // Make the axes perpendicular and of length 1. The first one keeps its direction, the second
  // one as far as possible.
  void fixSideUp();
  void fixUpFront();
  void fixFrontSide();
  void fixUpSide();
  void fixFrontUp();
  void fixSideFront();

  void setMtx(const EGG::Matrix34f& mtx) {
    mSide.set(mtx.mtx[0][0], mtx.mtx[1][0], mtx.mtx[2][0]);
    mUp.set(mtx.mtx[0][1], mtx.mtx[1][1], mtx.mtx[2][1]);
    mFront.set(mtx.mtx[0][2], mtx.mtx[1][2], mtx.mtx[2][2]);
  }
  void toMtx(EGG::Matrix34f& mtx, const EGG::Vector3f& pos) const {
    mtx.mtx[0][0] = mSide.x;
    mtx.mtx[0][1] = mUp.x;
    mtx.mtx[0][2] = mFront.x;
    mtx.mtx[0][3] = pos.x;
    mtx.mtx[1][0] = mSide.y;
    mtx.mtx[1][1] = mUp.y;
    mtx.mtx[1][2] = mFront.y;
    mtx.mtx[1][3] = pos.y;
    mtx.mtx[2][0] = mSide.z;
    mtx.mtx[2][1] = mUp.z;
    mtx.mtx[2][2] = mFront.z;
    mtx.mtx[2][3] = pos.z;
  }
};

// The ground and walls an object touches
struct ItemObjCol {
  ItemObjCol() : mKclFlags(0) {}

  void reset() {
    Field::resetCollisionEntries(&mKclFlags);
    mInfo.bboxLow.setZero();
    mInfo.bboxHigh.setZero();
    mInfo.floorDist = mInfo.wallDist = mInfo._50 = -FLT_MIN;
    mInfo.colPerpendicularity = 0.0f;
  }

  // Adds something the object touches. It is offset away.
  static void update(Field::ColInfo& info, f32 dist, const EGG::Vector3f& offset,
                     const EGG::Vector3f& nrm, u32 typeBit) {
    info.update(dist, offset, nrm, typeBit);
  }
  static void update(Field::ColInfo& info, f32 dist, const EGG::Vector3f& offset,
                     const EGG::Vector3f& nrm, Field::KColType type) {
    info.update(dist, offset, nrm, getTypeBit(type));
  }
  static u32 getTypeBit(Field::KColType type) { return KCL_TYPE_BIT(type); }

  u32 mKclFlags;
  Field::ColInfo mInfo;
};

// Something that moves and carries objects lying on it
struct ItemObjRide {
  enum {
    FLAG_1 = 0x1,
    FLAG_BREAK = 0x2, // breaks the objects on it
    FLAG_FALL = 0x4,  // drops them
    FLAG_STOP = 0x8,
    FLAG_10 = 0x10,
    FLAG_MOVES = 0x20,
    FLAG_TURNS = 0x40,
    FLAG_200 = 0x200,
  };

  bool isLeft() const {
    bool ret = false;
    if ((mFlags & FLAG_1) && (mFlags & FLAG_200)) {
      ret = true;
    }
    return ret;
  }

  bool isLeftBy() const {
    bool ret = false;
    if (isLeft() && mLastObj == mObj) {
      ret = true;
    }
    return ret;
  }

  u32 mFlags;
  void* mObj; // 0x04
  f32 _08;
  void* mLastObj; // 0x0c
};

// What an object lies on
struct ItemObjGround {
  ~ItemObjGround() {}

  Field::DrivableColInfo* drivable() const { return (Field::DrivableColInfo*)mRide; }

  ItemObjRide* mRide;
  u32 mKclFlags; // 0x04
};

enum {
  // mFlags74, cleared every frame
  FLAG74_1 = 0x1,
  FLAG74_REMOVED = 0x4,
  FLAG74_HIT_WALL = 0x8,
  FLAG74_BOUNCED = 0x10,
  FLAG74_20 = 0x20,
  FLAG74_SCALED = 0x40,
  FLAG74_HAS_UP = 0x80,
  // mFlags78
  FLAG78_1 = 0x1,
  FLAG78_ACTIVE = 0x2,
  FLAG78_4 = 0x4,
  FLAG78_ON_GROUND = 0x8,
  FLAG78_10 = 0x10,
  FLAG78_TOUCHES_GROUND = 0x20,
  FLAG78_DYING = 0xc0,
  FLAG78_FIXED_SCALE = 0x400,
  FLAG78_800 = 0x800,
  FLAG78_SLIDES = 0x1000,
  FLAG78_2000 = 0x2000,
  FLAG78_WAS_DROPPED = 0x8000,
  FLAG78_NO_BALLOON = 0x10000,
  FLAG78_20000 = 0x20000,
  FLAG78_40000 = 0x40000,
  FLAG78_80000 = 0x80000,
  FLAG78_BREAK_DRAGGED = 0x200000,
  FLAG78_DISAPPEAR_DRAGGED = 0x400000,
  FLAG78_EXPLODE_DRAGGED = 0x800000,
  FLAG78_USES_QUAT = 0x1000000, // the model follows mQuat instead of mAxes
  FLAG78_THROWN = 0x2000000,
  FLAG78_4000000 = 0x4000000,
  FLAG78_WAS_DRAGGED = 0x38000000,
  // mFlags7c
  FLAG7C_HELD = 0x1,
  FLAG7C_REMOTE = 0x2,
  FLAG7C_FOLLOWS_HAND = 0x8,
  FLAG7C_ONLINE = 0x20,
  FLAG7C_DUMMY = 0x40,
  FLAG7C_SENT = 0x80,
  FLAG7C_HIT_BY_PLAYER = 0x100,
  FLAG7C_HAS_ENTITY = 0x1000,
  FLAG7C_ENTITY_REMOVED = 0x40000,
};

// Kart collision types that an object takes part in
const u32 COL_ITEM = 0x6cebdfff;
const u32 COL_ANY = 0x20e80fff;
const u32 COL_WALL = 0xd010f000;

class ItemObj {
public:
  ItemObj();

  virtual void hide();
  virtual void loadModel();
  virtual void calcModel();
  virtual void calcModelClipped();
  virtual void onSpawn();
  virtual void initLight();
  virtual bool initThrow(ItemPlayerObj* holder);
  virtual s32 onBreak();
  virtual void onRelease();
  virtual void onRemove();
  virtual void vf_30();
  virtual void vf_34();

  static void initResources();
  void init(s32 idx, s32 effectIdx, ItemObjId objId);
  // For an object that only stands in for something else in collisions.
  void initDummy();
  void spawn(ItemObjId objId, u8 playerIdx, const EGG::Vector3f& pos, bool arg);
  // Sets up an object that another console threw, dragged or dropped.
  void spawnFromEvent(ItemObjId objId, ItemEvent& event, bool isDragged, bool isDropped,
                      u8 playerIdx);
  // Returns true if the object was removed.
  bool calc(bool isCatchingUp);
  void initBoxCol(bool useSmallRadius);
  f32 getRadius(bool useSmallRadius) const;
  void finishRemove();
  // Objects older than five seconds may go when there are too many.
  bool canExpire() const;
  void expire();
  void expireIfOld();
  // With onlySphere the exact shape of the kart does not matter.
  bool checkKartCollision(Kart::KartObjectProxy* kart, s32 onlySphere);
  // True for objects that vanish when a kart runs into them.
  bool isLoose() const;
  void onKartCollision(Kart::KartObjectProxy* kart, bool isStar);
  // Hits all objects around pos in the role of objId.
  void hitObjs(const EGG::Vector3f& pos, ItemObjId objId, f32 radius);
  void setLastPos(const EGG::Vector3f& pos);
  void setMtx(const EGG::Matrix34f& mtx);
  void calcHeldPos(const EGG::Vector3f* lastPos);
  void releaseFromTrail();
  void startThrown(f32 arg);
  void initThrown();
  void onHitByPlayer(u8 playerIdx);

  // Lies down on the ground below, or moves on if there is none.
  void land(const EGG::Vector3f& nrm, f32 gravity);
  void slowDownAtWall(const EGG::Vector3f& nrm);

  // Ways to go. With sendEvent the other consoles hear about it.
  void breakSelf(bool sendEvent);
  void breakByObject(bool sendEvent);
  void disappear(bool sendEvent);
  void explode(bool sendEvent);
  void breakDragged();
  void disappearDragged();
  void explodeDragged();
  static u32 packThrow(void* packet, ItemObj* obj, bool send);
  void loadModel(const char* name, const char* shadowName, const ItemModelAnim* anims,
                 u32 bufferOption, u32 flags);
  // For models from the file of another item
  void loadModel(const char* fileName, const char* name, const char* shadowName,
                 const ItemModelAnim* anims);
  // Shadows that are not in group 0 are drawn apart from the others.
  void loadModel(const char* name, const char* shadowName, u32 shadowGroup,
                 const ItemModelAnim* anims, u32 bufferOption, ItemModelFunc create);
  // fileName may be null if the file has the name of the model. create may be null too.
  void loadModel(const char* fileName, const char* name, const char* shadowName, u32 shadowGroup,
                 const ItemModelAnim* anims, u32 bufferOption, ItemModelFunc create, u32 flags);
  // Adds the balloon that shows the team of the owner.
  void loadTeamModel();

  // Move the model to the object, turned by an angle in degrees. mtx gets the matrix unless it is
  // null.
  void calcModelMtx(EGG::Matrix34f* mtx, f32 angle);
  // The same for objects that follow mQuat
  void calcModelMtxFromQuat(EGG::Matrix34f* mtx) NEVER_INLINE;
  // Moves the shadow. mtx is the matrix of the model and gets that of the shadow.
  void setModelMtx(EGG::Matrix34f& mtx);

  void setAxes(const EGG::Vector3f& front);
  // Update functions, one for each way an object can move
  void updateDisappear();
  void updateBreak();
  void startSpread();
  void updateSpread();
  void updateDrop();
  void updateKouraGreen();
  void updateKouraRed();
  void updateKouraTogezo();
  void updateBanana();
  void updateBomb();
  void updateFib();
  void updateKumo();
  void updateNothing();
  void updateExplode();
  // Called when the object touches a wall
  void onHitWallBreak(const EGG::Vector3f& pos, const EGG::Vector3f& dir);
  void onHitWallSpread(const EGG::Vector3f& pos, const EGG::Vector3f& dir);
  void onHitWallDrop(const EGG::Vector3f& pos, const EGG::Vector3f& dir);
  void onHitWallSlide(const EGG::Vector3f& pos, const EGG::Vector3f& dir);
  void onHitWallThrow(const EGG::Vector3f& pos, const EGG::Vector3f& dir);
  void onHitWallKouraRed(const EGG::Vector3f& pos, const EGG::Vector3f& dir);
  void breakByPlayer(bool sendEvent, u8 playerIdx);
  void flyAway(const EGG::Vector3f& pos, const EGG::Vector3f& speed, const EGG::Vector3f& dir,
               bool arg);
  void removeBoxCol();
  void scaleHitbox(bool useSmallRadius);
  // Grows the object by step. Returns false once it has reached the limit.
  bool expandScaleFactor(f32 limit, f32 step);
  void fixScale();
  void setScale(const EGG::Vector3f& scale);
  void setKart(ItemPlayerObj* holder);
  void setVisible(bool visible, bool changeClip);
  void setLight(Light* light);
  void setBrightness(s32 brightness);
  void calcLastPos(ItemPlayerObj& holder);
  void setupBalloonModel();
  void reset(ItemObjId objId);
  void stopFollowingHand();
  void sendSpawn();
  bool calcSquash();
  bool calcStretch();
  void calcHitPlayer();
  void calcBoxObjects();
  void calcBoxItems();
  void hitItem(ItemObj* other);
  void hitItemHeld(ItemObj* other);
  // Tests against the positions of the previous frame
  bool testLastPos(const ItemObj* other) const {
    bool ret = false;
    if (isHit(other->mLastPos, other->mRadius) && other->isHit(mLastPos, mRadius)) {
      ret = true;
    }
    return ret;
  }
  bool wasTouching(const ItemObj* other) const { return testLastPos(other); }
  bool testPos(const ItemObj* other) const {
    bool ret;
    if (isHit(other->mPos, other->mRadius)) {
      ret = true;
    } else {
      ret = false;
      if (isHit(other->mLastPos, other->mRadius) && other->isHit(mLastPos, mRadius)) {
        ret = true;
      }
    }
    return ret;
  }
  bool isTouching(const ItemObj* other) const { return testPos(other); }
  bool isTouchingBoxItem(const ItemObj* other) const { return isTouching(other); }
  void applyHits(ItemObj* other, s32 reaction, const EGG::Vector3f& speed);
  void hitBoxItemHeld(ItemObj* other);
  bool touches(const ItemObj* other) const;
  s32 getHitReaction(const ItemObj* other) const;
  // pos and speed are those of the thing that hit the object.
  void onHit(s32 reaction, const EGG::Vector3f& pos, const EGG::Vector3f& speed);
  void slideAway(const EGG::Vector3f& pos, EGG::Vector3f& dir);
  void moveOut(const EGG::Vector3f& pos, const EGG::Vector3f& dir);
  bool contains(const EGG::Vector3f& pos) const;
  bool isInKart(Kart::KartObjectProxy* kart) const;
  void calcFollowHand();
  void moveFromHand(const EGG::Vector3f& lastPos, bool isThrown, s32 timer);
  void moveFromHandNow(const EGG::Vector3f& lastPos, bool isThrown, s32 timer);
  bool usesTeamBanana();
  // For debugging
  const char* getPosText() const;
  const char* getCourseText() const;
  bool breakIfFacing(const EGG::Vector3f& dir);
  f32 getClipRadius() const;
  // Sound IDs of 0 mean no sound.
  void playCourseSound(u32 soundId);
  void startSound(u32 soundId, f32 volume);
  void holdSound(u32 soundId, f32 volume);
  void startNewSound(u32 soundId, f32 volume);
  void useSpawnPos();
  void leaveSpawnPos();
  // An object can lie on something that moves, such as a conveyor belt.
  void startRiding();
  void startRiding(const EGG::Vector3f& pos);
  void stopRiding();
  bool isSameTeam(u32 playerIdx) const;
  bool canHitOwner() const;
  bool isHit(const EGG::Vector3f& pos, f32 radius) const;
  s32 getSpawnTimer();
  s32 toSpawnTimer(s32 age) const;
  void calcHandPos(const EGG::Matrix34f& mtx);
  bool canBounce() const;
  bool isGrown() const;

  void drop(s32 arg, const EGG::Vector3f& pos, const EGG::Vector3f& speed, const EGG::Vector3f& dir);

  // The network code counts in unsigned numbers and uses the highest one for none.
  void clearEventIdx() { *(u16*)&mEventIdx = 0xffff; }

  const ItemObjParam& getParam() const { return ItemObjParamTable::sParams[mObjId]; }

  void setScale(f32 scale) {
    mScaleFactor = scale;
    mScale.set(scale);
  }

  static f32 getBigRadius(ItemObjId objId) { return ItemObjParamTable::sParams[objId].mBigRadius; }
  static f32 getSquash(ItemObjId objId) { return ItemObjParamTable::sParams[objId]._54; }
  f32 getClipScale() { return ItemObjParamTable::sParams[mObjId]._34; }

  static f32 getMaxScale(ItemObjId objId) { return ItemObjParamTable::sParams[objId].mScale; }
  f32 getClipDistance() { return ItemObjParamTable::sParams[mObjId].mClipDistance; }
  f32 getMaxScale() const { return ItemObjParamTable::sParams[mObjId].mScale; }
  // How much an object grows in one frame after a player threw it
  static f32 getThrownGrowth(ItemObjId objId) { return ItemObjParamTable::sParams[objId]._4c; }

  f32 getHeightScale() const { return ItemObjParamTable::sParams[mObjId]._38; }
  f32 getSmallRadius() const { return ItemObjParamTable::sParams[mObjId].mSmallRadius; }
  f32 getBigRadius() const { return ItemObjParamTable::sParams[mObjId].mBigRadius; }

  const EGG::Vector3f& getModelPos() const {
    return (mFlags7c & FLAG7C_FOLLOWS_HAND) ? mHeldPos : *mCurPos;
  }

  void setHitbox(f32 smallOrBigRadius) {
    mHeight = mScale.y * getHeightScale();
    mRadius = mScale.z * smallOrBigRadius;
    mClipInfo->mRadius = mRadius * getClipScale();
  }

  void applyScale(f32 scale) {
    mFlags74 |= FLAG74_SCALED;
    mScale.set(scale);
    setHitbox(getBigRadius());
  }

  // Turns a tilted object back up by a part of the way.
  void turnUp(f32 rate) {
    VEC3Scale((nw4r::math::VEC3*)&mUp, (const nw4r::math::VEC3*)&mUp, 1.0f - rate);
    mUp.y += rate;
  }

  bool hasFlag78(u32 flag) const { return (mFlags78 & flag) != 0; }

  bool hasEntity() const { return mEntity != nullptr; }

  bool isSlowing() const { return (mFlags78 & FLAG78_800) != 0; }

  void startSlowing() {
    if (!isSlowing()) {
      mFlags78 |= FLAG78_800;
      mSlideDir.set(0.0f, 0.0f, 0.0f);
    }
  }

  void calcPosFromGround() {
    f32 height = mHeight;
    mPos.x = mGroundPos.x + mUp.x * height;
    mPos.y = mGroundPos.y + mUp.y * height;
    mPos.z = mGroundPos.z + mUp.z * height;
  }

  void setBoxColRadius(f32 radius, f32 thickness) {
    BoxColUnit* entity = mEntity;
    entity->radius = radius;
    entity->range = radius + thickness;
    entity->flags |= BOXCOL_FLAG_CHANGE_SIZE;
  }

  // Objects on their way out keep their last update function.
  void setUpdate(ItemObjFunc update) {
    if (!isDying()) {
      mUpdate = update;
    }
  }

  bool isOnline() const { return (mFlags7c & FLAG7C_ONLINE) != 0; }

  // True for objects that no player of another console holds.
  bool isFree() const {
    bool ret = false;
    if (!(mFlags7c & FLAG7C_HELD) || (mFlags78 & FLAG78_WAS_DRAGGED)) {
      ret = true;
    }
    return ret;
  }

  // True if the other consoles do not know about the object yet.
  bool canSendSpawn() const {
    bool isFreeOnline, ret;
    ret = false;
    isFreeOnline = false;
    if (isOnline()) {
      if (isFree()) {
        isFreeOnline = true;
      }
    }
    if (isFreeOnline && !(mFlags7c & (FLAG7C_REMOTE | 0x10))) {
      ret = true;
    }
    return ret;
  }

  // Objects that a kart dropped have no thrower.
  bool isThrown() const { return (mFlags78 & FLAG78_THROWN) != 0; }
  u8 getPlayerIdx() const { return mPlayerIdx; }
  bool hasThrower() const { bool ret = !(mFlags78 & FLAG78_WAS_DROPPED); return ret; }
  u8 getThrowerIdx() const { return hasThrower() ? mPlayerIdx : 12; }

  s16 getEventIdx() const { return mEventIdx; }
  ItemObjId getObjId() const { return mObjId; }
  s32 getTimer() const { return mTimer; }

  // True if something hit the object before the other consoles knew about it.
  bool isHitEarly() const {
    return (mFlags78 & (FLAG78_BREAK_DRAGGED | FLAG78_DISAPPEAR_DRAGGED | FLAG78_EXPLODE_DRAGGED)) !=
           0;
  }

  bool isShell() const {
    return ((1 << mObjId) & ((1 << OBJ_KOURA_GREEN) | (1 << OBJ_KOURA_RED) |
                             (1 << OBJ_KOURA_TOGEZO))) != 0;
  }

  bool isDying() const { return (mFlags78 & FLAG78_DYING) != 0; }

  bool isSpinning() const {
    bool ret = false;
    if (!(mFlags7c & 0x40) && (mFlags78 & 2)) {
      ret = true;
    }
    return ret;
  }

  ItemObjId mObjId;             // 0x04
  s16 mIdx;                     // 0x08
  s16 mEffectIdx;               // 0x0a
  s16 mEventIdx;                // 0x0c, identifies the object in network events
  EGG::Quatf mQuat;             // 0x10
  ItemAxes mAxes;               // 0x20
  EGG::Vector3f mPos;           // 0x44
  EGG::Vector3f mSpeed;         // 0x50
  EGG::Vector3f mScale;         // 0x5c
  f32 mScaleFactor;             // 0x68
  u8 mPlayerIdx;                // 0x6c
  u8 mHitPlayerIdx;             // 0x6d
  s16 mDelay;                   // 0x6e, frames the object is behind the console that threw it
  s16 mLateFrames;              // 0x70, frames it still has to catch up
  u32 mFlags74;                 // 0x74
  u32 mFlags78;                 // 0x78
  u32 mFlags7c;                 // 0x7c
  EGG::Vector3f mSpawnPos;      // 0x80
  EGG::Vector3f mHeldPos;       // 0x8c
  EGG::Vector3f* mCurPos;       // 0x98
  ModelDirector* mModel;        // 0x9c
  ShadowModelDirector* mShadow; // 0xa0
  ClipInfo* mClipInfo;          // 0xa4
  ModelDirector* mLightModel;   // 0xa8
  Light* mLight;                // 0xac
  BoxColUnit* mEntity;          // 0xb0
  f32 mHeight;                  // 0xb4
  f32 mRadius;                  // 0xb8
  EGG::Vector3f mLastPos;       // 0xbc
  EGG::Vector3f mUp;            // 0xc8, away from the ground
  ItemObjCol mCol;              // 0xd4
  ItemObjGround mGround;        // 0x134
  u8 mHitByPlayerIdx;           // 0x13c
  f32 mSquashSpeed;             // 0x140
  EGG::Vector3f mGroundPos;     // 0x144, the point the object stands on
  EGG::Vector3f mSlideDir;      // 0x150
  s16 mAirFrames;               // 0x15c
  s16 mWaterTimer;              // 0x15e, frames until the object sinks
  s32 mTimer;                   // 0x160
  unk32 _164;
  ItemObjFunc mUpdate;          // 0x168
  PTMF_PADDING(mUpdate)
  ItemObjHitFunc mOnHitWall;    // 0x174
  PTMF_PADDING(mOnHitWall)
  ::ItemSoundActor* mSound;     // 0x180
  u8 _184;
  bool mIsShrinking;            // 0x185, sinks out of sight instead of vanishing at once
};
static_assert(sizeof(ItemObj) == 0x188);

} // namespace Item
