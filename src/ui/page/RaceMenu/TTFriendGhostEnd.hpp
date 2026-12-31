#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class TTFriendGhostEnd : public RaceMenu {
public:
  static const PageId id = PAGE_TT_FRIENDGHOST_END;

  TTFriendGhostEnd() { mMessageBMGId = 0x451; } // 80625024
  NW4R_UT_RTTI_DECL(TTFriendGhostEnd);
  ~TTFriendGhostEnd() override {}
  u32 getButtonCount() const override { return 2; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override { return "AfterMenuFriendGhost"; }
  bool isPausePage() const override { return false; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(TTFriendGhostEnd) == 0x344);


} // namespace Pages

} // namespace UI
