#pragma once

#include "field/CourseModel.hpp"
#include "field/DrivableColInfo.hpp"
#include "geo/ObjectCollidable.hpp"

/// An item box. It grows out of the ground at the start of the race and some time after it was taken.
class ObjItembox : public ObjectCollidable {
public:
  explicit ObjItembox(const System::MapdataGeoObj& gobj);
  /// For the boxes that another object carries
  explicit ObjItembox(const EGG::Vector3f& position);
  virtual ~ObjItembox() {}

  virtual void updateShadow() {}
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadShadow() {
    if (mHasNoShadow == 0) {
      Object::loadShadow();
    }
  }
  virtual void updateModelMatrix() {}
  virtual void updateModelScale() {}
  virtual void onNormalCollision(Kart::KartObjectProxy* kart) {}
  virtual bool isSolid() const { return true; }
  virtual bool IsActive() { return mBoxState == BOX_STATE_ACTIVE; } // 0xec

  virtual void update();
  virtual KartReaction onCollision(Kart::KartObjectProxy* kart, KartReaction kartReaction,
                                   ObjectReaction objectReaction, EGG::Vector3f& push);

protected:
  enum BoxState {
    BOX_STATE_TAKEN = 0,
    BOX_STATE_ACTIVE = 1,
  };

  s32 mBoxState;    // 0xb0
  s32 mTimer;       // 0xb4, frames in the current state
  s32 mRespawnTime; // 0xb8
  u16 mRandomTime;  // 0xbc
  s16 mHasNoShadow; // 0xbe
  u8 _c0[0xc8 - 0xc0];
};
static_assert(sizeof(ObjItembox) == 0xc8);

/// An item box that moves along a rail. The points of the rail set its speed.
class ObjFItembox : public ObjItembox {
public:
  explicit ObjFItembox(const System::MapdataGeoObj& gobj);
  virtual ~ObjFItembox() {}
  virtual void onStart();
  virtual void update();

private:
  void setSpeedOfPoint();

  s16 mFirstPoint; // 0xc8
};
static_assert(sizeof(ObjFItembox) == 0xcc);

/// An item box that drops to the ground at the start of the race. If it lands on a moving object, it rides along.
class ObjSItembox : public ObjItembox {
public:
  explicit ObjSItembox(const System::MapdataGeoObj& gobj);
  virtual ~ObjSItembox() {}
  virtual void onStart();
  virtual void update();

private:
  EGG::Vector3f mRidePosition;       // 0xc8
  EGG::Vector3f mRideDirection;      // 0xd4
  EGG::Vector3f mStartPosition;      // 0xe0
  u32 mGroundTypes;                  // 0xec
  Field::ColInfo mGround;            // 0xf0
  Field::DrivableColInfo* mRide;     // 0x14c
};
static_assert(sizeof(ObjSItembox) == 0x150);
