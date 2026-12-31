// Layout from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/ClipInfoMgr.hpp
#pragma once

#include <egg/math/eggVector.hpp>

/// What ClipInfoManager knows about the visibility of one item, kart or course object.
struct ClipInfo {
  // True if the object is off screen for all players.
  bool isClipped() const { return !(~mFlags & 0x01010101); }
  // The same for one screen
  bool isClipped(s32 screenIdx) const { return (mScreenFlags[screenIdx] & 1) != 0; }
  bool isHidden() const { return (mFlags & 0x20202020) != 0; }

  void hide() { mFlags |= 0x21212121; }

  const EGG::Vector3f* mPos;    // 0x00
  f32 mRadius;                  // 0x04
  f32 mFarDistanceSquared;      // 0x08
  f32 mCameraDistanceSquared[4]; // 0x0c, one for each screen
  u16 mAreaGroups;              // 0x1c
  u8 mAreaClip;                 // 0x1e
  union {
    u32 mFlags;                 // 0x20
    u8 mScreenFlags[4];         // one for each screen
  };
};
