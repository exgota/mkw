#pragma once

// Game globals the course objects use.

#include <rk_types.h>

#include <kart/KartObjectManager.hpp>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>


extern "C" {
extern void* sInstance__Q27Effects3Mgr;
int EffectMgr_isEveryoneLookingForwards(void*);
}

struct RaceModeView {
  virtual void vf08();
  virtual void vf0c();
  virtual void vf10();
  virtual void vf14();
  virtual void vf18();
  virtual void vf1c();
  virtual void vf20();
  virtual void vf24();
  virtual void vf28();
  virtual void vf2c();
  virtual void vf30();
  virtual void vf34();
  virtual bool vf38();

  u32 _04;
  s32 mMissionHits; // _08
};

/// Parts of RaceManager the shared header does not declare yet.
struct RaceManagerView {
  u8 _00[0x10];
  RaceModeView* raceMode; // _10

  /// In the "hit the objects" mission, counts a hit on an object.
  void addMissionObjectHit(s32 objId);
  /// In the "break the item boxes" mission, counts a box.
  void addMissionItemboxHit();
};

inline void RaceManagerView::addMissionObjectHit(s32 objId) {
  System::RaceConfig* config = System::RaceConfig::spInstance;
  if (config->mRaceScenario.mSettings.mGameMode ==
          System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
      (s32)*(const u16*)((const u8*)config + 0xb9e) == 5) {
    RaceModeView* mode = raceMode;
    if (objId < 1 || mode->vf38()) {
      mode->mMissionHits++;
    }
  }
}

inline void RaceManagerView::addMissionItemboxHit() {
  System::RaceConfig* config = System::RaceConfig::spInstance;
  if (config->mRaceScenario.mSettings.mGameMode ==
          System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT &&
      (s32)*(const u16*)((const u8*)config + 0xb9e) == 4) {
    raceMode->mMissionHits++;
  }
}

/// The bits of ClipInfo at 0x20 say which screens currently clip an object.
struct ClipInfoView {
  u8 _00[0x20];
  u32 mClippedScreens; // _20

  bool isClippedOnAll(u32 screens) const {
    return (screens & ~mClippedScreens) == 0;
  }
};
