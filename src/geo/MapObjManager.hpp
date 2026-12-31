// Layout and most names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Objects/ObjectsMgr.hpp
#pragma once

#include <egg/math/eggMatrix.hpp>
#include <egg/math/eggVector.hpp>

#include "field/ObjectCollisionBase.hpp"
#include "geo/GeoHitTable.hpp"
#include "geo/ObjectParameter.hpp"
#include "system/CourseMap.hpp"

class Object;
class ObjectCollidable;

namespace System {
class MiiRandomParam;
}

namespace Item {
class ItemObj;
}

namespace Kart {
class KartObjectProxy;
}

/// Objects that move other objects, for example the cars of a highway.
struct ManagedObjects {
  ManagedObjects() : mCount(0) {}
  ~ManagedObjects() {}
  void push(Object* object);

  Object* mObjects[0x3c];
  u32 mCount; // 0xf0
};

/// The sphere that is tested against the objects, for example around an item
class ObjectCollisionPoint : public Field::ObjectCollisionBase {
public:
  virtual ~ObjectCollisionPoint() {}
  virtual const EGG::Vector3f& getSupport(const EGG::Vector3f& v) const { return mPosition; }
  virtual void transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale) {}
  virtual void transform(const EGG::Matrix34f& mat, const EGG::Vector3f& scale, const EGG::Vector3f& speed) {}
  virtual f32 getBoundingRadius() const { return mRadius; }

  void set(const EGG::Vector3f& position, f32 radius) {
    mPosition.x = position.x;
    mPosition.y = position.y;
    mPosition.z = position.z;
    mRadius = radius;
  }

private:
  f32 mRadius;             // 0x1c
  EGG::Vector3f mPosition; // 0x20
};

/// Creates and updates every course object without its own KCL.
class MapObjManager {
public:
  enum { MAX_OBJECTS = 200 };

  struct ObjectList {
    void push(Object* object) { mObjects[mCount++] = object; }

    u16 mCount;
    Object** mObjects;
  };

  MapObjManager();
  virtual ~MapObjManager();

  static MapObjManager* createInstance();
  static void destroyInstance();

  /// Starts all objects at the beginning of the race
  void init();
  void update();
  void updateBattle();
  void drawDebug();

  /// Builds the object for one GOBJ entry
  void createObject(const System::MapdataGeoObj& gobj);
  /// Builds all objects of the course: first the ones that show a Mii, later the others
  void createObjects(bool miiPass);
  bool isMiiObject(const System::MapdataGeoObj& gobj);
  /// Returns the index of the object, or -1 if it is already there
  s32 push(ObjectCollidable* object);

  // Test everything that the last BoxColManager search found. They return the number of objects that were hit; which
  // ones, how far and with what effect is in _40, mCollisionSpeeds and mKartReactions.
  s32 checkKartCollision(Kart::KartObjectProxy* kart, Field::ObjectCollisionBase* kartCollision);
  s32 checkItemCollision(Item::ItemObj* item, const EGG::Vector3f& position, f32 radius);
  s32 checkSphereCollision(const EGG::Vector3f& position, f32 radius);

  void registerManagedObject(Object* object);
  Object* getManagedObject(u32 idx);
  s32 getManagedObjectCount();
  void onItemUse(s32 itemId);

  // Rising and falling water (Psea, venice_nami)
  static f32 getHeightAboveWater(f32 height);
  static f32 getWaterHeight();
  static f32 getWaterKillPlaneHeight();
  static f32 getWaterValue();

  static EGG::Vector3f getHitSpeed(s32 idx);
  // Results of the last collision check
  static const EGG::Vector3f& getCollisionSpeed(int idx) { return spInstance->mCollisionSpeeds[idx]; }
  static s32 getReaction(int idx) { return spInstance->mKartReactions[idx]; }
  static s32 getHitTableColumn(const Kart::KartObjectProxy* kart);

  static MapObjManager* spInstance;

  Field::ObjectParameter* mObjFlow; // 0x04
  GeoHitTable* mHitTableItem;              // 0x08
  GeoHitTable* mHitTableItemObj;           // 0x0c
  GeoHitTable* mHitTableKart;              // 0x10
  GeoHitTable* mHitTableKartObj;           // 0x14
  ObjectList mAll;                  // 0x18
  ObjectList mUpdated;              // 0x20
  ObjectList mProperty8;            // 0x28
  ObjectList mDebugDrawn;           // 0x30
  ObjectList mSolid;                // 0x38
  Object** _40;                     // 0x40, the objects that were hit
  EGG::Vector3f* mCollisionSpeeds;  // 0x44
  u32* mKartReactions;              // 0x48
  s32 mHitCount;                    // 0x4c
  Object* mWater;                   // 0x50, Psea or venice_nami
  bool mIsOnline;                   // 0x54
  bool mIsTimeTrial;                // 0x55
  ManagedObjects* mManagedObjects;  // 0x58
  System::MiiRandomParam* mMiiRandomParam; // 0x5c
  bool mHasHanachan;                     // 0x60
  EGG::Matrix34f mMatrices[4]; // 0x64
  f32 mAngles[4];              // 0x124
  ObjectCollisionPoint mSphere; // 0x134
};
static_assert(sizeof(MapObjManager) == 0x160);
