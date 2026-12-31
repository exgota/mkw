#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/AddMKChannel.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/PushButton.hpp>

namespace UI {
namespace Pages {

//! Asks whether to add the Mario Kart Channel to the Wii Menu.
class AddMKChannel : public Page {
public:
  static const PageId id = PAGE_ADD_MKCHANNEL_PROMPT;

  AddMKChannel();                       // 805be66c
  ~AddMKChannel() override;             // 805be84c
  PageId getNextPage() const override;  // 805beb34
  void onInit() override;               // 805be8f8
  void onDispose() override;            // 805beb28
  void onActivate() override;           // 805beb2c
  void onDeactivate() override;         // 805beb30
  NW4R_UT_RTTI_DECL(AddMKChannel);

private:
  void onAddButtonClick(PushButton& button, u32 hudSlotId);    // 805beb4c
  void onCancelButtonClick(PushButton& button, u32 hudSlotId); // 805bed74
  void onBackButtonClick(PushButton& button, u32 hudSlotId);   // 805bee00
  void onBackPress(u32 hudSlotId);                             // 805bee3c

  PtmfHolder_2A<AddMKChannel, void, PushButton&, u32> mOnAddButtonClickHandler;    // 0x44
  PtmfHolder_2A<AddMKChannel, void, PushButton&, u32> mOnCancelButtonClickHandler; // 0x58
  PtmfHolder_2A<AddMKChannel, void, PushButton&, u32> mOnBackButtonClickHandler;   // 0x6c
  PtmfHolder_1A<AddMKChannel, void, u32> mOnBackPressHandler;                      // 0x80
  ControlsManipulatorManager mManipulatorManager;                                  // 0x94
  CtrlMenuPageTitleText mTitleText;                                                // 0x2b8
  MessageWindowControl mMessageWindow;                                             // 0x42c
  PushButton mAddButton;                                                           // 0x5a0
  PushButton mCancelButton;                                                        // 0x7f4
  CtrlMenuBackButton mBackButton;                                                  // 0xa48
};
static_assert(sizeof(AddMKChannel) == 0xcac);

//! Explains what the Mario Kart Channel on the Wii Menu does.
class MKChannelExplanation : public Page {
public:
  static const PageId id = PAGE_MKCHANNEL_EXPLANATION;

  MKChannelExplanation();              // 805bee4c
  ~MKChannelExplanation() override;    // 805bef64
  PageId getNextPage() const override; // 805bf1ac
  void onInit() override;              // 805bf004
  void onActivate() override;          // 805bf1a0
  NW4R_UT_RTTI_DECL(MKChannelExplanation);

private:
  void onButtonClick(PushButton& button, u32 hudSlotId); // 805bf1e4
  void onBackPress(u32 hudSlotId);                       // 805bf290

  PtmfHolder_2A<MKChannelExplanation, void, PushButton&, u32> mOnButtonClickHandler; // 0x44
  PtmfHolder_1A<MKChannelExplanation, void, u32> mOnBackPressHandler;                // 0x58
  ControlsManipulatorManager mManipulatorManager;                                    // 0x6c
  CtrlMenuPageTitleText mTitleText;                                                  // 0x290
  MessageWindowControl mMessageWindow;                                               // 0x404
  PushButton mNextButton;                                                            // 0x578
  CtrlMenuBackButton mBackButton;                                                    // 0x7cc
};
static_assert(sizeof(MKChannelExplanation) == 0xa30);

} // namespace Pages
} // namespace UI
