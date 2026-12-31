#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/LiveViewWaiting.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>

namespace UI {
namespace Pages {

//! Shown to a player who joins a room during a race, until the live view starts.
class LiveViewWaiting : public Page {
public:
  static const PageId id = PAGE_LIVE_VIEW_WAITING;

  LiveViewWaiting();                         // 8064a0b0
  ~LiveViewWaiting() override;               // 8064a10c
  PageId getNextPage() const override;       // 8064a2d8
  void onInit() override;                    // 8064a198
  void beforeEntranceAnimations() override;  // 8064a370
  void beforeExitAnimations() override;      // 8064a324
  void afterExitAnimations() override;       // 8064a3c8
  void afterControlUpdate() override;        // 8064a298
  NW4R_UT_RTTI_DECL(LiveViewWaiting);

private:
  BusySymbol mBusySymbol;                       // 0x44
  MessageWindowControlScaleFade mMessageWindow; // 0x1b8
  BlackBackControlForMessage mBackground;       // 0x32c
  ManipulatorManager mManipulatorManager;       // 0x4a0
};
static_assert(sizeof(LiveViewWaiting) == 0x4b0);

} // namespace Pages
} // namespace UI
