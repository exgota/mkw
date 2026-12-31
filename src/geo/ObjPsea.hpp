#pragma once

#include "geo/ObjectCollidable.hpp"

// The sea of Peach Beach consists of five models that move up and down with the tide.

/// The wet sand
class ObjPsea1sand : public ObjectCollidable {
public:
  explicit ObjPsea1sand(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, "Psea1sand") {}
  virtual ~ObjPsea1sand() {}
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const char* getSubFileName() const { return "Psea1sand"; }
  virtual const char* getName() const { return "Psea1sand"; }
  virtual u32 getDrawPriority() const { return 13; }

  f32 mStartHeight; // 0xb0
};

/// The dark deep water
class ObjPsea2dark : public ObjectCollidable {
public:
  explicit ObjPsea2dark(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, "Psea2dark") {}
  virtual ~ObjPsea2dark() {}
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const char* getSubFileName() const { return "Psea2dark"; }
  virtual const char* getName() const { return "Psea2dark"; }
  virtual u32 getDrawPriority() const { return 14; }

  f32 mStartHeight; // 0xb0
};

/// The waves
class ObjPsea3nami : public ObjectCollidable {
public:
  explicit ObjPsea3nami(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, "Psea3nami") {}
  virtual ~ObjPsea3nami() {}
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const char* getSubFileName() const { return "Psea3nami"; }
  virtual const char* getName() const { return "Psea3nami"; }
  virtual u32 getDrawPriority() const { return 13; }

  f32 mStartHeight; // 0xb0
};

/// The surface
class ObjPsea4tex : public ObjectCollidable {
public:
  explicit ObjPsea4tex(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, "Psea4tex") {}
  virtual ~ObjPsea4tex() {}
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const char* getSubFileName() const { return "Psea4tex"; }
  virtual const char* getName() const { return "Psea4tex"; }
  virtual u32 getDrawPriority() const { return 15; }

  f32 mStartHeight; // 0xb0
};

/// The reflections
class ObjPsea5spc : public ObjectCollidable {
public:
  explicit ObjPsea5spc(const System::MapdataGeoObj& gobj) : ObjectCollidable(gobj, "Psea5spc") {}
  virtual ~ObjPsea5spc() {}
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual const char* getSubFileName() const { return "Psea5spc"; }
  virtual const char* getName() const { return "Psea5spc"; }
  virtual u32 getDrawPriority() const { return 16; }

  f32 mStartHeight; // 0xb0
};

class ObjPsea : public ObjectCollidable {
public:
  explicit ObjPsea(const System::MapdataGeoObj& gobj);
  virtual ~ObjPsea() {}
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual void loadModels() {}
  virtual void update();

private:
  f32 getTide() const;
  s32 getSandTimer() const;
  template <typename T>
  void moveLayer(T* layer) {
    layer->setPositionY(layer->mStartHeight + getTide());
  }
  /// The wet sand stays behind for a moment when the water goes back.
  f32 getSandTide() const;

  ObjPsea1sand* mSand; // 0xb0
  ObjPsea2dark* mDark; // 0xb4
  ObjPsea3nami* mWaves; // 0xb8
  ObjPsea4tex* mSurface; // 0xbc
  ObjPsea5spc* mReflections; // 0xc0
  s16 mTimer; // 0xc4
  s16 mPeriod; // 0xc6, frames
  f32 mTideHeight; // 0xc8
  f32 mAngularSpeed; // 0xcc
  unk32 _d0;
};
static_assert(sizeof(ObjPsea) == 0xd4);
