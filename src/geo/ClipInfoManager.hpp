// Names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), 3D/ClipInfoMgr.hpp
#pragma once

#include <egg/math/eggVector.hpp>
#include <nw4r/math/mathTypes.hpp>

#include "geo/ClipInfo.hpp"

/// Per-screen camera frustum planes used by ClipInfoManager.
struct ClipScreenInfo {
  nw4r::math::VEC3 mPos;      // 0x00
  f32 mFarPlane;              // 0x0c
  nw4r::math::VEC3 mLeftNrm;  // 0x10
  nw4r::math::VEC3 mLeftDir;  // 0x1c
  nw4r::math::VEC3 mRightNrm; // 0x28
  nw4r::math::VEC3 mRightDir; // 0x34
  nw4r::math::VEC3 mTopNrm;   // 0x40
  nw4r::math::VEC3 mBotNrm;   // 0x4c
  f32 mFovScaleSq;            // 0x58
  u16 mGroupId;               // 0x5c
  u8 mPad5E[2];               // 0x5e
};
static_assert(sizeof(ClipScreenInfo) == 0x60);

/// Decides per screen whether items, karts and objects are close enough to draw.
class ClipInfoManager {
public:
  enum AreaClip {
    AREA_CLIP_DISABLE,
    AREA_CLIP_DISABLE_AND_RECALCULATE,
    AREA_CLIP_NONE,
  };

  static ClipInfoManager* spInstance;

  ClipInfo* insert(EGG::Vector3f* position, bool isDynamic, AreaClip areaClip, u32 r7, s32 r8, f32 nearDistance,
                   f32 maxSpeed, f32 farDistance);

  void* mVtable;            // 0x00
  u8 mDisposer[0x0c];       // 0x04
  ClipInfo* mClipInfos;     // 0x10
  s32 mMaxClipInfos;        // 0x14
  s32 mClipInfoCount;       // 0x18
  ClipScreenInfo* mScreens; // 0x1c
};
static_assert(sizeof(ClipInfoManager) == 0x20);
