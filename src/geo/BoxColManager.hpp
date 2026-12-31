// Adapted in part from Kinoko (MIT License): game/field/BoxColManager.hh
#pragma once

#include <geo/BoxColUnit.hpp>
#include <geo/ObjDrivable.hpp>
#include <egg/core/eggDisposer.hpp>

struct BoxColRightPoint {
  /*
  MKDS:
    u8 leftEndpoint; // left endpoint idx of this segment
    u8 minLeftEndpoint; // from all segments overlapping this x, the left most
                        // left-endpoint idx s16 xPos;
    s16 xPos;
  */
  f32 xPos;
  u8 leftPoint;
  u8 minLeftPoint;
};

struct BoxColLeftPoint {
  /*
  MKDS:
    u8 rightEndpoint; // right endpoint idx of this segment
    u8 colEntryId; // col entry corresponding to this segment
    s16 xPos;
  */
  f32 xPos;
  u8 rightPoint;
  u8 unitID;
};

/**
 * An efficient container data structure for quick spatial accessing of game objects and collision checking.
 */
class BoxColManager {
public:
  static BoxColManager* spInstance;

  static BoxColManager* createInstance();
  static void destroyInstance();

  BoxColManager();
  ~BoxColManager();

  void clear();
  void calc();

  void* nextPlayer();
  void* nextItem();
  void* nextObject();
  GeoObj::ObjDrivable* nextDrivable();

  void resetIterators();

  BoxColUnit* insertPlayer(const EGG::Vector3f* pos, bool alwaysRecalc, void* userData, f32 radius, f32 thickness);
  BoxColUnit* insertItemObj(const EGG::Vector3f* pos, bool alwaysRecalc, void* userData, f32 radius, f32 thickness);
  BoxColUnit* insertObject(const EGG::Vector3f* pos, bool alwaysRecalc, GeoObj::ObjBase* obj, f32 radius, f32 thickness);
  BoxColUnit* insertDrivable(const EGG::Vector3f* pos, bool alwaysRecalc, void* userData, f32 radius, f32 thickness);
  BoxColUnit* insert(const EGG::Vector3f* pos, u32 flags, void* userData, f32 radius, f32 thickness);

  void remove(BoxColUnit*& unit);

  void initIterators(BoxColUnit* unit, u32 boxColFlag);
  void search(BoxColUnit* unit, u32 boxColFlag);

  void initIterators(const EGG::Vector3f& pos, f32 radius, u32 boxColFlag);
  void search(const EGG::Vector3f& pos, f32 radius, u32 boxColFlag);

  void reinsertUnit(BoxColUnit* unit);

  bool isSphereInSpatialCache(const EGG::Vector3f& pos, f32 radius, u32 flag) const;

private:
  inline void iterate(s32& iter, u32 flag) const {
    while (++iter < mMaxID) {
      if ((mppUnits[iter]->flags & flag) != 0) {
        return;
      }
    }
    iter = 0x100;
  }

  EGG::TDisposer<BoxColManager> mDisposer;
  // right point of each box unit in the pool
  BoxColRightPoint* mRightPoints;
  // left point of each box unit in the pool
  BoxColLeftPoint* mLeftPoints;
  // flat array of all units
  BoxColUnit* mpUnitPool;
  // pointer array of colliding units after a bounding box search query
  BoxColUnit** mppUnits;
  s32 mUnitIDs[256];
  // total number of units
  s32 mNumUnits;
  // iterators used when iterating
  s32 mNextUnitID;
  s32 mNextPlayerID;
  s32 mNextItemID;
  s32 mNextObjectID;
  s32 mNextDrivableID;
  // number of results of the last box query
  s32 mMaxID;
  BoxColUnit* mCacheUnit;
  EGG::Vector3f mCachePos;
  f32 mCacheRadius;
  u32 mCacheFlag;
};
