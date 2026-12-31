#pragma once

#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/GhostInfoControl.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/PushButton.hpp>

namespace UI {
namespace Pages {

// Asks before the ghost is watched.
class PageB2 : public Page { // ID 0xb2
public:
  static const PageId id = PAGE_B2;

  PageB2();                   // 806449f8
  ~PageB2() override;         // 80644b50 vtable 808bf6dc
  void onInit() override;     // 0x28 80644bf0
  void onActivate() override; // 0x30 80644d58
  NW4R_UT_RTTI_DECL(PageB2);  // 0x60 80645348

private:
  void onOkButtonClick(PushButton& button, u32 hudSlotId);   // 80644e40
  void onBackButtonClick(PushButton& button, u32 hudSlotId); // 80645078
  void onBackPress(u32 hudSlotId);                           // 80645110
  void prepareReplay();                                      // 80645178

  ControlsManipulatorManager mManipulatorManager;                      // 0x44
  CtrlMenuPageTitleText mTitleText;                                    // 0x268
  GhostInfoControl mGhostInfo;                                         // 0x3dc
  PushButton mOkButton;                                                // 0x628
  CtrlMenuBackButton mBackButton;                                      // 0x87c
  PtmfHolder_2A<PageB2, void, PushButton&, u32> mOnOkButtonClick;      // 0xae0
  PtmfHolder_2A<PageB2, void, PushButton&, u32> mOnBackButtonClick;    // 0xaf4
  PtmfHolder_1A<PageB2, void, u32> mOnBackPress;                       // 0xb08
};
static_assert(sizeof(PageB2) == 0xb1c);

} // namespace Pages
} // namespace UI
