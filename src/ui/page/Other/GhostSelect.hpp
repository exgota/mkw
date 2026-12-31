#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/GhostSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/GhostInfoControl.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/SheetSelect.hpp>
#include <ui/page/Other/GhostManager.hpp>

namespace UI {
namespace Pages {

//! Waits for the ghosts of the chosen course to be loaded, then opens the page that shows them. If
//! there are none, offers a race without a ghost.
class GhostSelectSupporting : public Page { // ID 0x70
public:
  static const PageId id = PAGE_GHOST_SELECT_SUPPORTING;

  GhostSelectSupporting();                  // 80638e88
  ~GhostSelectSupporting() override;        // 80638ecc
  void onInit() override;                   // 80638f34
  void onActivate() override;               // 80638fa0
  void beforeEntranceAnimations() override; // 80639144
  void beforeExitAnimations() override;     // 80639148
  void afterControlUpdate() override;       // 8063914c
  void onResume() override;                 // 80639260
  NW4R_UT_RTTI_DECL(GhostSelectSupporting);
  PageId getNextPage() const override { return mNextPageId; } // 8063a4cc

private:
  enum State {
    SUPPORT_STATE_START,
    SUPPORT_STATE_LOAD,
    SUPPORT_STATE_ASK_SOLO, //!< Asks whether to race without a ghost.
    SUPPORT_STATE_NEXT,
    SUPPORT_STATE_BACK,
  };

  void showGhosts(); // 806393c8

  ManipulatorManager mManipulatorManager; // 0x44
  PageId mNextPageId;                     // 0x54
  State mState;                           // 0x58
};
static_assert(sizeof(GhostSelectSupporting) == 0x5c);

//! Shows the ghosts of a course one at a time, to race against or to watch.
class GhostSelect : public Page { // ID 0x71
public:
  static const PageId id = PAGE_GHOST_SELECT;

  GhostSelect();                            // 806395ec
  ~GhostSelect() override;                  // 8063982c
  void onInit() override;                   // 80639908
  void onActivate() override;               // 80639bd0
  void beforeEntranceAnimations() override; // 80639d34
  void onResume() override;                 // 80639d6c
  NW4R_UT_RTTI_DECL(GhostSelect);
  PageId getNextPage() const override { return mNextPageId; } // 8063a4b8

private:
  enum {
    CONTROL_TITLE,
    CONTROL_GHOST_INFO,
    CONTROL_OTHER_GHOST_INFO,
    CONTROL_ARROWS,
    CONTROL_PAGE_NUMBER,
    CONTROL_CHALLENGE_BUTTON,
    CONTROL_WATCH_BUTTON,
    CONTROL_SOLO_BUTTON,
    CONTROL_BACK_BUTTON,
    CONTROL_COUNT,
  };

  void onRightArrowPress(SheetSelectControl& control, u32 hudSlotId); // 8063a1a4
  void onLeftArrowPress(SheetSelectControl& control, u32 hudSlotId);  // 8063a2a4
  void onChallengeButtonClick(PushButton& button, u32 hudSlotId);     // 8063a3a0
  void onWatchButtonClick(PushButton& button, u32 hudSlotId);         // 8063a3c0
  void onSoloButtonClick(PushButton& button, u32 hudSlotId);          // 8063a3e0
  void onBackButtonClick(PushButton& button, u32 hudSlotId);          // 8063a400
  void onBackPress(u32 hudSlotId);                                    // 8063a444
  bool areGhostInfosStill();                                          // 8063a45c
  void updatePageNumber();
  void swapGhostInfos();

  ControlsManipulatorManager mManipulatorManager;                                // 0x44
  CtrlMenuPageTitleText mTitleText;                                              // 0x268
  GhostInfoControl mGhostInfo;                                                   // 0x3dc
  GhostInfoControl mOtherGhostInfo;                                              // 0x628
  SheetSelectControl mArrows;                                                    // 0x874
  LayoutUIControl mPageNumber;                                                   // 0xdac
  PushButton mChallengeButton;                                                   // 0xf20
  PushButton mWatchButton;                                                       // 0x1174
  PushButton mSoloButton;                                                        // 0x13c8
  CtrlMenuBackButton mBackButton;                                                // 0x161c
  GhostInfoControl* mShownGhostInfo;                                             // 0x1880
  GhostInfoControl* mHiddenGhostInfo; //!< Slides in when the page is turned.       0x1884
  s32 mSelectedControl; //!< The button that opened the confirmation page.          0x1888
  PtmfHolder_2A<GhostSelect, void, SheetSelectControl&, u32> mOnRightArrowPressHandler; // 0x188c
  PtmfHolder_2A<GhostSelect, void, SheetSelectControl&, u32> mOnLeftArrowPressHandler;  // 0x18a0
  PtmfHolder_2A<GhostSelect, void, PushButton&, u32> mOnChallengeButtonClickHandler;    // 0x18b4
  PtmfHolder_2A<GhostSelect, void, PushButton&, u32> mOnWatchButtonClickHandler;        // 0x18c8
  PtmfHolder_2A<GhostSelect, void, PushButton&, u32> mOnSoloButtonClickHandler;         // 0x18dc
  PtmfHolder_2A<GhostSelect, void, PushButton&, u32> mOnBackButtonClickHandler;         // 0x18f0
  PtmfHolder_1A<GhostSelect, void, u32> mOnBackPressHandler;                            // 0x1904
  GhostList* mGhostList;                                                         // 0x1918
  s32 mGhostIdx;                                                                 // 0x191c
  PageId mNextPageId;                                                            // 0x1920
};
static_assert(sizeof(GhostSelect) == 0x1924);

} // namespace Pages
} // namespace UI
