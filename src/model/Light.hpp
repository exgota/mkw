#pragma once

#include <nw4r/ut/utList.hpp>
#include <rk_types.h>

/// Light setting of a model
class Light {
public:
  void copyFrom(Light& other);

  u8 _00[0x10];
  s8 mLightSetIdx; // 0x10
  u8 _11[0x21 - 0x11];
  u8 mShade; // 0x21, comes from the KCL attribute of the ground below
};

/// The lights of a scene. Models that need an own one borrow it.
class LightMgrHolder {
public:
  s32 getFreeLightCount() const { return nw4r::ut::List_GetSize(&mFreeLights); }

  nw4r::ut::List mUsedLights; // 0x00
  nw4r::ut::List mFreeLights; // 0x0c
};
