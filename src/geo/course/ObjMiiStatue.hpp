// Layout from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Objects/Collidable/MiiStatue.hpp
#pragma once

#include "field/CourseModel.hpp"
#include "field/DrivableColInfo.hpp"
#include "geo/ObjectCollidable.hpp"

class MiiHeadsModel;

namespace System {
class Mii;
class MiiRandomParam;
} // namespace System

/// A statue, or a person in the audience, with the face of a Mii.
class ObjMiiStatue : public ObjectCollidable {
public:
  explicit ObjMiiStatue(const System::MapdataGeoObj& gobj);
  virtual ~ObjMiiStatue();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void onStart();
  virtual void update();

private:
  void pickMii(s32 kind);
  enum { KIND_COUNT = 16 };
  static const s32 sObjectIds[KIND_COUNT];

  MiiHeadsModel* mHead; // 0xb0
  System::Mii* mMii; // 0xb4
  EGG::Vector3f mRidePosition; // 0xb8, on a moving object
  EGG::Vector3f mRideDirection; // 0xc4
  EGG::Vector3f mStartPosition; // 0xd0
  u32 mGroundTypes; // 0xdc
  Field::ColInfo mGround; // 0xe0
  Field::DrivableColInfo* mRide; // 0x13c
};
static_assert(sizeof(ObjMiiStatue) == 0x140);
