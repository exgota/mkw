// Layout and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), MarioKartWii/3D/Scn/GameScreen.hpp
#pragma once

#include <egg/gfx/eggCamera.hpp>
#include <nw4r/math/mathTriangular.hpp>

//! One player's part of the TV picture
class GameScreen {
public:
  void setFovY(f32 fovY) {
    if (mFovY != fovY) {
      mFovY = fovY;
      f32 halfFovY = mFovY / 2.0f;
      f32 cos, sin;
      nw4r::math::SinCosDeg(&sin, &cos, halfFovY);
      mCotHalfFovY = cos / sin;
    }
  }

  u8 _00[0x10];
  f32 mFovY;                   // 0x10
  f32 mCotHalfFovY;            // 0x14
  f32 mNearZ;                  // 0x18
  f32 mFarZ;                   // 0x1c
  u8 _20[0x48];
  u32 mIdx;                    // 0x68
  EGG::LookAtCamera* mCamera;  // 0x6c
};

//! All parts of the TV picture
class ScreensHolder {
public:
  virtual ~ScreensHolder();
  virtual void init(u32 screenCount);
  virtual void init(u32 screenCount, bool useOtherHeap);
  virtual void vf_14();
  virtual void onInvalidIndex(); // 0x18

  bool isValid(s32 idx) const { return idx >= 0 && idx < mScreenCount; }
  GameScreen* getScreen(s32 idx) {
    if (!isValid(idx)) {
      onInvalidIndex();
    }
    return mScreens[idx];
  }
  //! The game cuts the index of the cameras to 8 bits
  GameScreen* getCameraScreen(s32 idx) {
    if (!isValid(idx)) {
      onInvalidIndex();
    }
    return mScreens[static_cast<u8>(idx)];
  }

  s32 mScreenCount;      // 0x04
  GameScreen** mScreens; // 0x08
};

extern "C" {
extern ScreensHolder lbl_1_bss_4188;

//! Chooses and loads one of the projections
void GameScreen_setAndLoadProjection(GameScreen* screen, u32 projection, u32 arg);
//! World space to view space
void GameScreen_getAbsoluteToView(GameScreen* screen, EGG::Vector3f* out, EGG::Vector3f position);
//! View space to screen space
bool thunk_unk_80227e18(GameScreen* screen, EGG::Vector3f* out,
                        EGG::Vector3f viewPosition);
}
