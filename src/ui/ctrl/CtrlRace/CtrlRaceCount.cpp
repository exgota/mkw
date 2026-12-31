#include <ui/ctrl/CtrlRace/CtrlRaceCount.hpp>

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlRaceCount, LayoutUIControl);

const char* CtrlRaceCount::getTypeName() const { return "CtrlRaceCount"; }

void CtrlRaceCount::load(const char* ctrName, const char* variant) {
  ControlLoader loader(this);
  const char* groups[] = {"Fade", "Hide", "Fadein", nullptr, nullptr};
  loader.load("game_image", ctrName, variant, groups);
  mDrawPriority = 7000.0f;
}

void CtrlRaceCount::init() {
  mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
  LayoutUIControl::init();
}

void CtrlRaceCount::onUpdate() {
  mIsHidden = mAnimator.getAnimationGroupById(0).mCurAnimation == 0;
}

bool CtrlRaceCount::isFadingIn() {
  return mAnimator.getAnimationGroupById(0).mCurAnimation == 1;
}

void CtrlRaceCount::fadeIn() {
  mAnimator.getAnimationGroupById(0).playAnimationAtFrame(1, 0.0f);
}

} // namespace UI
