// Layout and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW), MarioKartWii/System/HomeButton.hpp
#pragma once

#include <rk_types.h>

#include <egg/core/eggHeap.hpp>
#include <rvl/hbm/hbm.h>
#include <rvl/kpad/kpad.h>
#include <rvl/tpl/tpl.h>

namespace System {

//! @brief Opens the menu of the HOME button.
class HomeMenuMgr {
public:
  //! @brief States of the icon that is shown when the menu cannot be opened.
  enum IconState {
    ICON_FADE_IN,
    ICON_VISIBLE,
    ICON_FADE_OUT,
    ICON_HIDDEN,
  };

  static HomeMenuMgr* sInstance;

  static HomeMenuMgr* createInstance(EGG::Heap* heap);
  static void destroyInstance();

  HomeMenuMgr(EGG::Heap* heap);
  virtual ~HomeMenuMgr();                         // [vt+0x08]

  void* loadFile(const char* path, EGG::Heap* heap, bool isCompressed, u32* size);
  void* load(const char* path, EGG::Heap* heap, bool isCompressed, u32* size);
  void clearControllerData();
  void open();
  void close();
  bool movePointer(KPADStatus* status, Vec2* position);
  void updateControllerData(HBMControllerData* controllers);
  void showIcon();
  void calcIcon();
  void calc();
  void resetControllerData();
  void setupDraw();
  void drawIcon();
  void draw();

  u8* mMemory;                                    // [this+0x004]
  HBMDataInfo mInfo;                              // [this+0x008]
  TPLPalette* mIcon;                              // [this+0x048]
  bool mIsActive;                                 // [this+0x04c]
  bool mIsAllowed;                                // [this+0x04d]
  bool mWas30Fps;                                 // [this+0x04e]
  u32 mIconStartTick;                             // [this+0x050]
  u8 mIconAlpha;                                  // [this+0x054]
  s32 mIconState;                                 // [this+0x058]
  HBMControllerData mControllers;                 // [this+0x05c]
  KPADStatus mStatuses[4];                        // [this+0x09c]
  s32 mSelected;                                  // [this+0x2ac]
  bool mDpdStates[4];                             // [this+0x2b0]
};
static_assert(sizeof(HomeMenuMgr) == 0x2b4);

} // namespace System
