#include <ui/ctrl/Menu/CtrlMenuPressStart.hpp>

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuPressStart, LayoutUIControl);

const char* CtrlMenuPressStart::getTypeName() const {
  return "CtrlMenuPressStart";
}

void CtrlMenuPressStart::initSelf() {
  mAnimator.getAnimationGroupById(0).playAnimationAtFrame(1, 0.0f);
  mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
  mAnimator.getAnimationGroupById(2).playAnimationAtFrame(0, 0.0f);
}

void CtrlMenuPressStart::onUpdate() {}

void CtrlMenuPressStart::load() {
  ControlLoader loader(this);
  const char* groups[] = {"eAFFade", "Hide", "Fadein", nullptr,
                          "eAFLoop", "Loop", nullptr,
                          "eAFPressStart", "Before", "PressStart", nullptr,
                          nullptr};
  loader.load("press_start", "PressStart", "press_start", groups);
}

} // namespace UI
