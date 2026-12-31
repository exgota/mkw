#pragma once

#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/page/Other/Approve.hpp>
#include <ui/page/Other/Message.hpp>

namespace UI {
namespace Pages {

// Stands in front of the competition page: leaves the online session if there is one and asks the
// server about an open competition first.
class PageB0 : public Page { // ID 0xb0
public:
  enum Step {
    STEP_DONE,
    STEP_CONFIRM_DISCONNECT,
    STEP_DISCONNECTING,
    STEP_DOWNLOADING,
    STEP_DOWNLOADED,
    STEP_FAILED,
    STEP_SHOW_ERROR,
  };

  static const PageId id = PAGE_B0;

  PageB0();                                // 805c4768
  ~PageB0() override;                      // 805c481c vtable 808b7e18
  PageId getNextPage() const override;     // 0x10 805c5728
  void onInit() override;                  // 0x28 805c4884
  void onActivate() override;              // 0x30 805c48f0
  void beforeEntranceAnimations() override; // 0x38 805c4ce8
  void afterEntranceAnimations() override; // 0x3c 805c4cec
  void beforeExitAnimations() override;    // 0x40 805c4d0c
  void afterControlUpdate() override;      // 0x4c 805c4d10
  void onResume() override;                // 0x54 805c4e80
  NW4R_UT_RTTI_DECL(PageB0);               // 0x60 805c5730

private:
  void requestCompetition(); // 805c5388
  void openError();          // 805c558c
  void onErrorClose(Click& messageBox);          // 805c56ac
  void onDisconnectDecline(Approve& approve, f32 delay); // 805c56cc
  void openWaiting();
  void openDisconnectQuestion();
  void chooseNextPage();

  PtmfHolder_1A<PageB0, void, Click&> mOnErrorClose;               // 0x44
  PtmfHolder_2A<PageB0, void, Approve&, f32> mOnDisconnectDecline; // 0x58
  ManipulatorManager mManipulatorManager;                          // 0x6c
  s32 mStep;                                                       // 0x7c
  u8 mRequestResult[4];                                            // 0x80
  PageId mNextPageId;                                              // 0x84
};
static_assert(sizeof(PageB0) == 0x88);

} // namespace Pages
} // namespace UI
