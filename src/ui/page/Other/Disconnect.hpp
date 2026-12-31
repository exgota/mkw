#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/Disconnect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <net/DisconnectInfo.hpp>
#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>

namespace UI {
namespace Pages {

//! Watches the connection and goes to the error screen when it is lost.
class DisconnectMgr : public Page {
public:
  static const PageId id = PAGE_DISCONNECT_MGR;

  DisconnectMgr();           // 80649470
  ~DisconnectMgr() override; // 806494bc
  void onInit() override;    // 80649524
  void onUpdate() override;  // 80649590
  NW4R_UT_RTTI_DECL(DisconnectMgr);

  void setDisabled(bool disabled) { mIsDisabled = disabled; }

private:
  ManipulatorManager mManipulatorManager; // 0x44
  bool mIsDisabled;                       // 0x54
};
static_assert(sizeof(DisconnectMgr) == 0x58);

//! Shows why the connection was lost.
class DisconnectError : public Page {
public:
  static const PageId id = PAGE_DISCONNECT_ERROR;

  DisconnectError();                        // 80649988
  ~DisconnectError() override;              // 80649a14
  int isHomeMenuWorking() const override;   // 80649d6c
  void onInit() override;                   // 80649a94
  void onActivate() override;               // 80649b90
  void beforeEntranceAnimations() override; // 80649d60
  void afterControlUpdate() override;       // 80649d18
  NW4R_UT_RTTI_DECL(DisconnectError);

private:
  void onClick(u32 hudSlotId);              // 80649fd8
  static u32 getErrorMessageId(s32 code);   // 80649da4

  PageManipulatorManager mManipulatorManager;                 // 0x44
  Net::DisconnectInfo mInfo;                                  // 0x188
  MessageWindowControl mMessageWindow;                        // 0x190
  LayoutUIControl mAButton;                                   // 0x304
  PtmfHolder_1A<DisconnectError, void, u32> mOnClickHandler; // 0x478
};
static_assert(sizeof(DisconnectError) == 0x48c);

} // namespace Pages
} // namespace UI
