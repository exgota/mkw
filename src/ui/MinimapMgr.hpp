#pragma once

// Class layout adapted from Pulsar (GameSource/MarioKartWii/3D/MinimapMgr.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <egg/math/eggVector.hpp>
#include <ui/Lyt.hpp>

//! Renders the course to a texture for the map on the race HUD.
class MinimapMgr {
public:
  //! Gives the place on the map from 0 to 1, starting at the top left.
  void convertPosition(const EGG::Vector3f& position,
                       EGG::Vector2f& mapPosition); // 807e08e4

  static MinimapMgr* spInstance; // 809c3f58

  u8 _00[0x14];
  bool mIsMirror; // 0x14
  u8 _15[0x58 - 0x15];
  GXTexObj mTexObj; // 0x58
};
