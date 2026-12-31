// Layout from Pulsar (MIT, Copyright (c) 2023 MelgMKW), Objects/Collidable/WLscreenGC.hpp
#pragma once

#include "geo/ObjectCollidable.hpp"

class TextureHolder;

/// A big screen that shows the race: "WLscreenGC", "fks_screen_wii" and "dkmonitor".
class ObjScreen : public ObjectCollidable {
public:
  explicit ObjScreen(const System::MapdataGeoObj& gobj);
  virtual ~ObjScreen();
  virtual void onStart();
  virtual void update();
  virtual void loadModels();

private:
  static TextureHolder* sTexture;
  static s32 sCount;
};
static_assert(sizeof(ObjScreen) == 0xb0);
