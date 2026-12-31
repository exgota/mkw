#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>
#include <system/RaceConfig.hpp>

namespace UI {

namespace Pages {

class BattlePause : public RaceMenu {
public:
  static const PageId id = PAGE_BATTLE_PAUSE_MENU;

  BattlePause() { mMessageBMGId = 0; } // 80624c28
  NW4R_UT_RTTI_DECL(BattlePause);
  ~BattlePause() override {}
  u32 getButtonCount() const override { return 2; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override {
    return ::System::RaceConfig::spInstance->mRaceScenario.mLocalPlayerCount <= 1
               ? "PauseMenuBT"
               : "PauseMenuBTMulti";
  }
  bool isPausePage() const override { return true; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(BattlePause) == 0x344);


} // namespace Pages

} // namespace UI
