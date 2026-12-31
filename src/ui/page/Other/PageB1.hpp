#pragma once

#include <ui/Page.hpp>

namespace UI {
namespace Pages {

// Shows a message until the ghost that is to be watched is loaded.
class PageB1 : public Page { // ID 0xb1
public:
  static const PageId id = PAGE_B1;

  NW4R_UT_RTTI_DECL(PageB1);                      // 0x60 8064535c

  PageB1();                                       // 806446b8
  ~PageB1() override;                             // 806446fc vtable 808bf770
  PageId getNextPage() const override { return PAGE_B2; } // 0x10 80645354
  void onInit() override;                         // 0x28 80644764
  void onActivate() override;                     // 0x30 806447c0
  void beforeEntranceAnimations() override;       // 0x38 806448b8
  void beforeExitAnimations() override;           // 0x40 806448bc
  void afterControlUpdate() override;             // 0x4c 806448c0
  void onResume() override;                       // 0x54 806449e8

private:
  ManipulatorManager mManipulatorManager; // 0x44
};
static_assert(sizeof(PageB1) == 0x54);

} // namespace Pages
} // namespace UI
