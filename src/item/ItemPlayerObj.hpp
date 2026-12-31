// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Item/PlayerObj.hpp
#pragma once

#include "item/ItemObj.hpp"
#include "kart/KartObjectProxy.hpp"

namespace Item {

class ItemPlayer;

// The objects a player is holding or trailing.
class ItemPlayerObj : public Kart::KartObjectProxy {
public:
  enum HoldType {
    HOLD_USE,
    HOLD_TRAIL,
    HOLD_TRIPLE_TRAIL,
    HOLD_CIRCLE,
    HOLD_NONE,
  };

  ItemPlayerObj();
  void init(ItemPlayer* player);
  void remove(ItemObj* obj);
  void use(s32 arg);
  void calc();
  void calcRemote();
  void startRace();
  void release(s32 arg);
  void clear();
  void reset();
  // Something hit an object of this kind. Removes held ones until count are left.
  void removeUntil(ItemObj* obj, s32 count);

  // Direction and power to throw an object with
  f32 calcThrowDir(bool arg, EGG::Vector3f& dir, f32 angle, f32 minPower, f32 maxPower);
  f32 calcBackThrowDir(bool arg, EGG::Vector3f& dir, f32 angle, f32 minPower, f32 maxPower);

  bool isHolding() const { return mObjId != OBJ_NONE; }
  bool canRelease() const {
    return mObjId != OBJ_NONE && _54 == 0 && !_154;
  }
  bool hasTriple() const {
    return mObjId != OBJ_NONE && isTriple(mItemId);
  }
  bool hasMultiple() const {
    return mObjId != OBJ_NONE && isMultiple(mItemId);
  }

  ItemPlayer* mPlayer;          // 0x0c
  u8 mPlayerIdx;                // 0x10
  ItemObjId mObjId;             // 0x14
  ItemId mItemId;               // 0x18
  HoldType mHoldType;           // 0x1c
  ItemObj* mObjs[3];            // 0x20
  EGG::Vector3f _2c[3];
  s32 mCount;                   // 0x50
  s32 _54;
  ItemAxes mKartAxes;           // 0x58
  EGG::Vector3f mKartPos;       // 0x7c
  EGG::Vector3f mKartSpeed;     // 0x88
  f32 mEngineSpeed;             // 0x94
  f32 mSpeedRatio;              // 0x98
  EGG::Vector3f mPosDelta;      // 0x9c
  f32 mHopHeight;               // 0xa8
  bool _ac;
  EGG::Vector3f mKartScale;     // 0xb0
  EGG::Vector3f mWheelPos;      // 0xbc
  f32 mRearWheelHeight;         // 0xc8
  f32 mWheelieOffset;           // 0xcc
  f32 mCircleRadiusX;           // 0xd0
  f32 mCircleRadiusZ;           // 0xd4
  f32 mCircleRadiusScaled;      // 0xd8
  f32 mTrailOffsetY;            // 0xdc
  f32 mTrailOffsetZ;            // 0xe0
  EGG::Vector3f mItemPos;       // 0xe4
  EGG::Vector3f mTrailDir;      // 0xf0
  EGG::Vector3f mTrailPos[3];   // 0xfc
  f32 _120[3];
  EGG::Vector3f mLastTrailDir;  // 0x12c
  f32 mBounceHeight;            // 0x138
  f32 mBounceSpeed;             // 0x13c
  f32 mTurnRateY;               // 0x140
  f32 mTurnRateXZ;              // 0x144
  f32* mBounceHistory[2];       // 0x148, ring buffers with 16 entries
  s32 mHistoryIdx;              // 0x150
  bool _154;
  u16 mSpinAngle;               // 0x156
  u16 mSpinSpeed;               // 0x158
  f32 mSpinRadiusX;             // 0x15c
  f32 mSpinRadiusZ;             // 0x160
  f32 mSpinHeight;              // 0x164
  EGG::Vector3f mSpinCenter;    // 0x168
  u16 mSpawnedIdxs[3];          // 0x174
  u16 mObjAngle;                // 0x17a
  s32 mTrailedState;            // 0x17c, last state from the network

private:
  typedef void (ItemPlayerObj::*HoldFunc)();
  typedef void (ItemPlayerObj::*RemoveFunc)(s32 idx, ItemObj* obj);

  // One entry for each kind of HoldType
  static HoldFunc sPrepareFuncs[4];
  static HoldFunc sUpdateFuncs[4];
  static RemoveFunc sRemoveFuncs[4];

  void attachObjs();
  void calcObjs();
  void scaleObj(ItemObj* obj);
  void scaleObjs();
  // Returns true if the scale of the kart changed.
  bool updateParams();
  void dropObj(ItemObj* obj, s32 idx);
  void calcDrop();
  // Hands an object over to the course.
  void detachObj(ItemObj* obj);
  void throwObj(bool notify);
  void removeObj(ItemObj* obj);
  void swapObjs(s32 idx0, s32 idx1);
  void despawnLast();
  void despawnAll();
  void calcCollision(s32 idx);
  void calcThrowAxis(bool arg, EGG::Vector3f v, EGG::Vector3f& out) NEVER_INLINE;

  void initTrail();
  void calcTrail();
  void trailPrepare();
  void trailUpdate();
  void trailRemove(s32 idx, ItemObj* obj);
  void tripleTrailPrepare();
  void tripleTrailUpdate();
  void tripleTrailRemove(s32 idx, ItemObj* obj);
  void calcSpin();
  void spinPrepare();
  void spinUpdate();
  void spinRemove(s32 idx, ItemObj* obj);
};
static_assert(sizeof(ItemPlayerObj) == 0x180);

} // namespace Item
