// Layout from Pulsar (MIT, Copyright (c) 2023 MelgMKW), MarioKartWii/3D/Camera/CameraMgr.hpp
#pragma once

#include <egg/core/eggDisposer.hpp>
#include <rk_types.h>

#include "camera/CameraLink.hpp"
#include "camera/RaceCamera.hpp"

struct ClipInfo;

namespace System {
class MapdataGeoObj;
}

class ScreenEffects {
public:
  ScreenEffects(s32 screenCount);

  // White flash of the lightning item.
  void startFlash(u32 screenIdx);
  void addLensFlare(System::MapdataGeoObj* gobj);

  u8 _00[0x1c];
};

//! Owns the race cameras.
class CameraManager : public CameraLinkCallback {
public:
  static CameraManager* spInstance;

  static CameraManager* createInstance();
  static void destroyInstance();

  CameraManager();
  virtual ~CameraManager();
  virtual void onCalc();

  void createCamera(u8 idx, u8 playerId, s32 screenIdx, bool isMain, bool isCopy);
  bool haveOpeningPansEnded() const;
  void startShake(ClipInfo* clipInfo, s32 type, s32 range, s32 rumbleId);
  void startShake(s32 type, s32 rumbleId, f32 strength);
  void calcExtraScreen();
  void setFocusedCamera(u8 idx);
  static void changeFocusedCamera(u8 idx);

  bool isLiveView() const { return mIsLiveView; }
  RaceCamera* getSortedCamera(u8 idx) const { return mSortedCameras[idx]; }
  RaceCamera* getCameraOnScreen(s32 idx) const { return mSortedCameras[idx]; }

  EGG::TDisposer<CameraManager> mDisposer; // 0x04
  RaceCamera** mCameras;                   // 0x14
  RaceCamera** mSortedCameras;             // 0x18, by the screen that shows them
  s32 mCameraCount;                        // 0x1c
  s32 mScreenCount;                        // 0x20
  bool mHasDemoEnded;                      // 0x24
  bool mIsLiveView;                        // 0x25
  bool mHasExtraScreen;                    // 0x26, the fourth screen with three players
  u8 mFocusedIdx;                          // 0x27
  bool mIsAwardWin;                        // 0x28
  s16 mExtraScreenFrame;                   // 0x2a
  s16 mExtraScreenIdx;                     // 0x2c
  ScreenEffects* mScreenEffects;           // 0x30
  BCP* mOpeningPan;                        // 0x34
};
static_assert(sizeof(CameraManager) == 0x38);
