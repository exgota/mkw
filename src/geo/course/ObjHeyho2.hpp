// Layout from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Objects/Collidable/Heyho2.hpp
#pragma once

#include "geo/ObjectCollidable.hpp"

class ObjHeyho2;
class ObjHeyho2Lift;

/// A Shy Guy on a chair
class ObjHeyho2Rider : public ObjectCollidable {
public:
  enum Seat { SEAT_MIDDLE, SEAT_RIGHT, SEAT_LEFT };

  ObjHeyho2Rider(ObjHeyho2Lift* lift, ObjHeyho2Lift* oppositeLift, s32 seat);
  virtual ~ObjHeyho2Rider() {}
  virtual u32 getPropertiesBitfield() { return 0; }
  virtual const char* getSubFileName() const {
    switch (mColor) {
    case 0:
      return "heyho2_model_r";
    case 1:
      return "heyho2_model_y";
    case 2:
      return "heyho2_model_g";
    }
    return nullptr;
  }
  virtual const char* getBrresName() const { return "heyho2"; }
  virtual bool isMat1Shp1() { return true; }
  virtual void loadRoute() {}
  virtual void onStart();
  virtual void loadAnimations();
  virtual void update();

private:
  unk32 _b0;
  s32 mColor; // 0xb4
  EGG::Vector3f mSeatOffset; // 0xb8
  ObjHeyho2Lift* mLift; // 0xc4
  ObjHeyho2Lift* mOppositeLift; // 0xc8
};
static_assert(sizeof(ObjHeyho2Rider) == 0xcc);

/// A chair of the ski lift. The first and second half of the chairs form pairs that are on opposite sides of the
/// route and share their riders.
class ObjHeyho2Lift : public ObjectCollidable {
public:
  ObjHeyho2Lift(const System::MapdataGeoObj& gobj, ObjHeyho2& parent, s32 index);
  virtual ~ObjHeyho2Lift() {}
  virtual bool isMat1Shp1() { return true; }
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const char* getSubFileName() const { return mHasOtherModel ? "K_chairlift01" : "K_chairlift00"; }
  virtual const char* getBrresName() const { return "K_chairlift00"; }
  virtual void onStart();
  virtual void update();
  virtual void updateModelMatrix();

  ObjHeyho2Rider* mRiders[2]; // 0xb0
  bool mHasOtherModel; // 0xb8
  s16 mNextPoint; // 0xba
  u8 mRiderCount; // 0xbc
  s32 mIndex; // 0xc0
  f32 mSpeed; // 0xc4
};
static_assert(sizeof(ObjHeyho2Lift) == 0xc8);

/// The ski lift of DK Summit. Has no model itself.
class ObjHeyho2 : public ObjectCollidable {
public:
  explicit ObjHeyho2(const System::MapdataGeoObj& gobj);
  virtual ~ObjHeyho2() {}
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadAnimations() {}
  virtual void loadModels() {}
  virtual void update() {}
  virtual void loadRoute() {}
  virtual void onStart();

  ObjHeyho2Lift* mLifts[20]; // 0xb0
};
static_assert(sizeof(ObjHeyho2) == 0x100);
