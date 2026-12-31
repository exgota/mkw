#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/RaceMenu/RaceMenu.hpp>

namespace UI {

namespace Pages {

class SendTournamentRecord : public RaceMenu {
public:
  static const PageId id = PAGE_SEND_TOURNEY_RECORD;

  SendTournamentRecord() { mMessageBMGId = 0x458; } // 80625068
  NW4R_UT_RTTI_DECL(SendTournamentRecord);
  ~SendTournamentRecord() override {}
  u32 getButtonCount() const override { return 2; }
  const u32* getVariantsIdxArray() const override { return sButtonVariants; }
  const char* getButtonsBRCTRName() const override { return "AfterMenuSendRecord"; }
  bool isPausePage() const override { return false; }
  int getMessageBMG() const override { return mMessageBMGId; }

  static const u32 sButtonVariants[];
};
static_assert(sizeof(SendTournamentRecord) == 0x344);


} // namespace Pages

} // namespace UI
