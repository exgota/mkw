#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/Approve.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/PushButton.hpp>

namespace UI {
namespace Pages {

//! Shows a message with one button and a back button. Another page sets the texts and the handlers.
class Approve : public Page {
public:
  static const PageId id = PAGE_APPROVE;

  enum Result {
    RESULT_NONE = -1,
    RESULT_APPROVED = 0,
    RESULT_DECLINED = 1,
  };

  //! Called with the delay of the page's exit animation.
  typedef PtmfHolderBase_2A<void, Approve&, f32> ResultHandler;

  Approve();                                          // 805c1cc0
  ~Approve() override;                                // 805c1e18
  PageId getNextPage() const override;                // 805c235c
  void onInit() override;                             // 805c1eb8
  void onActivate() override;                         // 805c208c
  void onDeactivate() override;                       // 805c2118
  void beforeEntranceAnimations() override;           // 805c2324
  void afterExitAnimations() override;                // 805c2340
  NW4R_UT_RTTI_DECL(Approve);
  virtual void reset();                               // 805c211c

  void setTitleMessage(u32 bmgId, const Text::Info* text = nullptr);         // 805c21a8
  void setMessageWindowMessage(u32 bmgId, const Text::Info* text = nullptr); // 805c21b0
  void setApproveButtonMessage(u32 bmgId, const Text::Info* text = nullptr); // 805c21b8

private:
  void onApproveButtonClick(PushButton& button, u32 hudSlotId); // 805c21c0
  void onBackButtonClick(PushButton& button, u32 hudSlotId);    // 805c223c
  void onBackPress(u32 hudSlotId);                              // 805c22b8
  void selectApproveButton();

public:
  CtrlMenuPageTitleText mTitleText;                                              // 0x44
  PushButton mApproveButton;                                                     // 0x1b8
  CtrlMenuBackButton mBackButton;                                                // 0x40c
  MessageWindowControl mMessageWindow;                                           // 0x670
  PtmfHolder_2A<Approve, void, PushButton&, u32> mOnApproveButtonClickHandler;   // 0x7e4
  PtmfHolder_2A<Approve, void, PushButton&, u32> mOnBackButtonClickHandler;      // 0x7f8
  PtmfHolder_1A<Approve, void, u32> mOnBackPressHandler;                         // 0x80c
  const ResultHandler* mOnApproveHandler;                                        // 0x820
  const ResultHandler* mOnDisapproveHandler;                                     // 0x824
  ControlsManipulatorManager mManipulatorManager;                                // 0x828
  u32 mLocalPlayerBitfield;                                                      // 0xa4c
  Result mResult;                                                                // 0xa50
  PageId mNextPageId;                                                            // 0xa54
};
static_assert(sizeof(Approve) == 0xa58);

} // namespace Pages
} // namespace UI
