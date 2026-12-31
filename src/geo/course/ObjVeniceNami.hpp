// Layout from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Objects/Collidable/VeniceNami.hpp
#pragma once

#include "geo/ObjectCollidable.hpp"

/// The water of Delfino Pier, which rises and falls in steps during a battle.
class ObjVeniceNami : public ObjectCollidable {
public:
  explicit ObjVeniceNami(const System::MapdataGeoObj& gobj);
  virtual ~ObjVeniceNami() {}
  virtual void update();
  virtual u32 getPropertiesBitfield() { return PROPERTY_UPDATE; }
  virtual u32 getDrawPriority() const { return 15; }
  virtual const char* getSubFileName() const { return "venice_tex"; }
  virtual void loadModels();
  virtual void loadAnimations();
  virtual void updateModelMatrix();

  static f32 sWaveHeight;

private:
  /// Works out the height of the water without the waves.
  f32 calcHeight(s32 timer);
  f32 getWave(s32 timer) const;

  f32 mStartHeight; // 0xb0
  s32 mTimer; // 0xb4
  ModelDirector* mDark; // 0xb8, the deep water
  ModelDirector* mWaves; // 0xbc
  ModelDirector* mSand; // 0xc0, the wet sand. Only there with one player.
  f32 mSpeed; // 0xc4, while the water changes its level
  f32 mSlowSpeed; // 0xc8, while it stays at a level
  s32 mFirstPause; // 0xcc, frames
  s32 mSecondPause; // 0xd0
  s32 mFirstMove; // 0xd4
  s32 mSecondMove; // 0xd8
  s32 mThirdMove; // 0xdc
  f32 mFirstLevel; // 0xe0, all above the start height
  f32 mSecondLevel; // 0xe4
  f32 mLastLevel; // 0xe8
  f32 mHeight; // 0xec
};
static_assert(sizeof(ObjVeniceNami) == 0xf0);
