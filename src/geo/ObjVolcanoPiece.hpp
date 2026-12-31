// Pieces of the volcano ground in Grumble Volcano that shake, crack and fall at a fixed time of the race.
// Class layout from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Objects/KCL/ExternalKCL/VolcanoPiece.hpp
#pragma once

#include "field/CollisionEntries.hpp"
#include "geo/ObjExternKcl.hpp"

class ObjVolcanoPiece : public GeoObj::ObjExternKcl {
public:
  enum State {
    STATE_REST,
    STATE_SHAKE,
    STATE_CRACK, ///< Broken off, but not falling yet
    STATE_FALL,
    STATE_GONE,
  };

  explicit ObjVolcanoPiece(const System::MapdataGeoObj& gobj);
  virtual ~ObjVolcanoPiece() {}

  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const char* getSubFileName() const { return mFileName; }
  virtual void loadCollision();

  virtual const EGG::Matrix34f& getTransformAt(u32 timeOffset) { return calcTransform(nullptr, timeOffset); }
  virtual void setVelocity(const EGG::Vector3f& velocity) {
    mColMgr->setVelocity(velocity);
    if (mColMgrB) {
      mColMgrB->setVelocity(velocity);
    }
  }

  virtual void updateCollisionMatrix(u32 timeOffset);
  virtual void updateCollisionScale(u32 timeOffset);
  virtual bool checkSphereFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);
  virtual bool checkSphereCachedFullPushImpl(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start);

  /// Where the piece is `timeOffset` frames ago, and how far it moved in that frame
  virtual const EGG::Matrix34f& calcTransform(EGG::Vector3f* velocity, u32 timeOffset); // 0x150
  /// Runs in the frame the piece breaks off
  virtual void onCrack();                // 0x154

  virtual bool checkPointFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    State state = updateState(System::RaceManager::spInstance->timer);
    if (state == STATE_REST) {
      return mColMgr->checkPointFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut);
    }
    return mColMgr->checkPointFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut) ||
           (mColMgrB && mColMgrB->checkPointFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut)) ||
           (mColMgrC && mColMgrC->checkPointFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut));
  }

  virtual bool checkPointFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    State state = updateState(System::RaceManager::spInstance->timer);
    if (state == STATE_REST) {
      return mColMgr->checkPointFull(pos, prevPos, typeMask, colInfo, typeMaskOut);
    }
    return mColMgr->checkPointFull(pos, prevPos, typeMask, colInfo, typeMaskOut) ||
           (mColMgrB && mColMgrB->checkPointFull(pos, prevPos, typeMask, colInfo, typeMaskOut)) ||
           (mColMgrC && mColMgrC->checkPointFull(pos, prevPos, typeMask, colInfo, typeMaskOut));
  }

  virtual bool checkPointPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    State state = updateState(System::RaceManager::spInstance->timer);
    if (state == STATE_REST) {
      return mColMgr->checkPointPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut);
    }
    return mColMgr->checkPointPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut) ||
           (mColMgrB && mColMgrB->checkPointPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut)) ||
           (mColMgrC && mColMgrC->checkPointPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut));
  }

  virtual bool checkPointPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    State state = updateState(System::RaceManager::spInstance->timer);
    if (state == STATE_REST) {
      return mColMgr->checkPointPartial(pos, prevPos, typeMask, colInfo, typeMaskOut);
    }
    return mColMgr->checkPointPartial(pos, prevPos, typeMask, colInfo, typeMaskOut) ||
           (mColMgrB && mColMgrB->checkPointPartial(pos, prevPos, typeMask, colInfo, typeMaskOut)) ||
           (mColMgrC && mColMgrC->checkPointPartial(pos, prevPos, typeMask, colInfo, typeMaskOut));
  }

  virtual bool checkSphereFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereFullPushImpl(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }

  virtual bool checkSphereFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    updateCollisionMatrix(start);
    State state = updateState(System::RaceManager::spInstance->timer - start);
    if (state == STATE_REST) {
      return mColMgr->checkSphereFull(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
    }
    return mColMgr->checkSphereFull(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
           (mColMgrB && mColMgrB->checkSphereFull(pos, prevPos, typeMask, colInfo, typeMaskOut, radius)) ||
           (mColMgrC && mColMgrC->checkSphereFull(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
  }

  virtual bool checkSpherePartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    updateCollisionMatrix(start);
    State state = updateState(System::RaceManager::spInstance->timer - start);
    if (state == STATE_REST) {
      return mColMgr->checkSpherePartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
    }
    return mColMgr->checkSpherePartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
           (mColMgrB && mColMgrB->checkSpherePartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius)) ||
           (mColMgrC && mColMgrC->checkSpherePartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
  }

  virtual bool checkSpherePartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    updateCollisionMatrix(start);
    State state = updateState(System::RaceManager::spInstance->timer - start);
    if (state == STATE_REST) {
      return mColMgr->checkSpherePartial(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
    }
    return mColMgr->checkSpherePartial(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
           (mColMgrB && mColMgrB->checkSpherePartial(pos, prevPos, typeMask, colInfo, typeMaskOut, radius)) ||
           (mColMgrC && mColMgrC->checkSpherePartial(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
  }

  virtual bool checkPointCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    State state = updateState(System::RaceManager::spInstance->timer);
    if (state == STATE_REST) {
      return mColMgr->checkPointCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut);
    }
    return mColMgr->checkPointCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut) ||
           (mColMgrB && mColMgrB->checkPointCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut)) ||
           (mColMgrC && mColMgrC->checkPointCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut));
  }

  virtual bool checkPointCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    State state = updateState(System::RaceManager::spInstance->timer);
    if (state == STATE_REST) {
      return mColMgr->checkPointCachedFull(pos, prevPos, typeMask, colInfo, typeMaskOut);
    }
    return mColMgr->checkPointCachedFull(pos, prevPos, typeMask, colInfo, typeMaskOut) ||
           (mColMgrB && mColMgrB->checkPointCachedFull(pos, prevPos, typeMask, colInfo, typeMaskOut)) ||
           (mColMgrC && mColMgrC->checkPointCachedFull(pos, prevPos, typeMask, colInfo, typeMaskOut));
  }

  virtual bool checkPointCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    State state = updateState(System::RaceManager::spInstance->timer);
    if (state == STATE_REST) {
      return mColMgr->checkPointCachedPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut);
    }
    return mColMgr->checkPointCachedPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut) ||
           (mColMgrB && mColMgrB->checkPointCachedPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut)) ||
           (mColMgrC && mColMgrC->checkPointCachedPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut));
  }

  virtual bool checkPointCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut) {
    State state = updateState(System::RaceManager::spInstance->timer);
    if (state == STATE_REST) {
      return mColMgr->checkPointCachedPartial(pos, prevPos, typeMask, colInfo, typeMaskOut);
    }
    return mColMgr->checkPointCachedPartial(pos, prevPos, typeMask, colInfo, typeMaskOut) ||
           (mColMgrB && mColMgrB->checkPointCachedPartial(pos, prevPos, typeMask, colInfo, typeMaskOut)) ||
           (mColMgrC && mColMgrC->checkPointCachedPartial(pos, prevPos, typeMask, colInfo, typeMaskOut));
  }

  virtual bool checkSphereCachedFullPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    return checkSphereCachedFullPushImpl(pos, prevPos, radius, typeMask, colInfo, typeMaskOut, start);
  }

  virtual bool checkSphereCachedFull(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut, u32 start) {
    updateCollisionMatrix(start);
    State state = updateState(System::RaceManager::spInstance->timer - start);
    if (state == STATE_REST) {
      return mColMgr->checkSphereCachedFull(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
    }
    return mColMgr->checkSphereCachedFull(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
           (mColMgrB && mColMgrB->checkSphereCachedFull(pos, prevPos, typeMask, colInfo, typeMaskOut, radius)) ||
           (mColMgrC && mColMgrC->checkSphereCachedFull(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
  }

  virtual bool checkSphereCachedPartialPush(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    updateCollisionMatrix(start);
    State state = updateState(System::RaceManager::spInstance->timer - start);
    if (state == STATE_REST) {
      return mColMgr->checkSphereCachedPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
    }
    return mColMgr->checkSphereCachedPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
           (mColMgrB && mColMgrB->checkSphereCachedPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius)) ||
           (mColMgrC && mColMgrC->checkSphereCachedPartialPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
  }

  virtual bool checkSphereCachedPartial(const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfoPartial* colInfo, u32* typeMaskOut, u32 start) {
    updateCollisionMatrix(start);
    State state = updateState(System::RaceManager::spInstance->timer - start);
    if (state == STATE_REST) {
      return mColMgr->checkSphereCachedPartial(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
    }
    return mColMgr->checkSphereCachedPartial(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
           (mColMgrB && mColMgrB->checkSphereCachedPartial(pos, prevPos, typeMask, colInfo, typeMaskOut, radius)) ||
           (mColMgrC && mColMgrC->checkSphereCachedPartial(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
  }

  /// Runs before every collision check
  virtual void setState(s32 state) {}    // 0x158

  virtual void narrowScopeLocal(const EGG::Vector3f& pos, f32 radius, u32 typeMask, u32 unused) {
    State state = updateState(System::RaceManager::spInstance->timer);
    if (state == STATE_REST) {
      mColMgr->narrowScopeLocal(pos, typeMask, radius, unused);
    } else {
      mColMgr->narrowScopeLocal(pos, typeMask, radius, unused);
      if (mColMgrB) {
        mColMgrB->narrowScopeLocal(pos, typeMask, radius, unused);
      }
      if (mColMgrC) {
        mColMgrC->narrowScopeLocal(pos, typeMask, radius, unused);
      }
    }
  }

protected:
  State calcState(s32 time);
  State updateState(s32 time) {
    State state = calcState(time);
    setState(state);
    return state;
  }
  /// Frames since the current state began
  f32 calcStateTime(s32 time);
  f32 calcHeight(s32 time);

  /// Checks the parts that are solid in the given state
  bool checkSphereFullPushState(State state, const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    switch (state) {
    case STATE_REST:
      return mColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
    case STATE_GONE:
      return mColMgrC && mColMgrC->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
    default:
      return mColMgr->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
             (mColMgrB && mColMgrB->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius)) ||
             (mColMgrC && mColMgrC->checkSphereFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
    }
  }

  /// Checks the parts that are solid in the given state
  bool checkSphereCachedFullPushState(State state, const EGG::Vector3f& pos, const EGG::Vector3f& prevPos, f32 radius, u32 typeMask, Field::ColInfo* colInfo, u32* typeMaskOut) {
    switch (state) {
    case STATE_REST:
      return mColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
    case STATE_GONE:
      return mColMgrC && mColMgrC->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius);
    default:
      return mColMgr->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius) ||
             (mColMgrB && mColMgrB->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius)) ||
             (mColMgrC && mColMgrC->checkSphereCachedFullPush(pos, prevPos, typeMask, colInfo, typeMaskOut, radius));
    }
  }

  char mFileName[0x10];                // 0x104
  EGG::Vector3f mStartPosition;        // 0x114
  EGG::Vector3f mStartRotation;        // 0x120
  f32 mFallSpeed;                      // 0x12c
  s32 mShakeStart;                     // 0x130
  s32 mShakeEnd;                       // 0x134
  s32 mFallStart;                      // 0x138
  EGG::Matrix34f mMatrix;              // 0x13c
  Field::ObjColManager* mColMgrB;      // 0x16c, the surrounding edges, solid once the piece moves
  Field::ObjColManager* mColMgrC;      // 0x170
};
