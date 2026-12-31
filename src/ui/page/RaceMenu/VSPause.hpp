#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>
#include <system/RaceConfig.hpp>

namespace UI {

namespace Pages {

class VSPause : public RaceMenu {
public:
  static const PageId id = PAGE_VS_RACE_PAUSE_MENU;

  VSPause() { mMessageBMGId = 0; } // 80624ba0
  NW4R_UT_RTTI_DECL(VSPause);
  ~VSPause() override {}
  u32 getButtonCount() const override { return 2; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override {
    return ::System::RaceConfig::spInstance->mRaceScenario.mLocalPlayerCount <= 1
               ? "PauseMenuVS"
               : "PauseMenuVSMulti";
  }
  bool isPausePage() const override { return true; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(VSPause) == 0x344);


} // namespace Pages

} // namespace UI
