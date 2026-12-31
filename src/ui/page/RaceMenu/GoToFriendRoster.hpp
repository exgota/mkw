#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class GoToFriendRoster : public RaceMenu {
public:
  static const PageId id = PAGE_GO_TO_FRIEND_ROSTER;

  GoToFriendRoster() { mMessageBMGId = 0x457; } // 80624fe0
  NW4R_UT_RTTI_DECL(GoToFriendRoster);
  ~GoToFriendRoster() override {}
  u32 getButtonCount() const override { return 2; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override { return "AfterMenuGoFriendRoom"; }
  bool isPausePage() const override { return false; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(GoToFriendRoster) == 0x344);


} // namespace Pages

} // namespace UI
