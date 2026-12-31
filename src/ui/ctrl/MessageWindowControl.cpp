// The controls that show a message on a menu page: the message window (plain, scaling and simple),
// the dark backdrop behind it and the "please wait" symbol.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/ctrl/MessageWindowControl.hpp>

#include <ui/layout/ControlLoader.hpp>

namespace UI {

enum { SOUND_ID_BUSY = 0x1d };

NW4R_UT_RTTI_DEF_DERIVED(MessageWindowControl, LayoutUIControl);

const char* MessageWindowControl::getTypeName() const { return "MessageWindowControl"; }

MessageWindowControl::MessageWindowControl() {}

MessageWindowControl::~MessageWindowControl() {}

void MessageWindowControl::load(const char* folderName, const char* ctrName, const char* variant) {
  ControlLoader loader(this);
  const char* animations[] = {nullptr, nullptr};
  loader.load(folderName, ctrName, variant, animations);
}

NW4R_UT_RTTI_DEF_DERIVED(MessageWindowControlScaleFade, MessageWindowControl);

const char* MessageWindowControlScaleFade::getTypeName() const {
  return "MessageWindowControlScaleFade";
}

MessageWindowControlScaleFade::MessageWindowControlScaleFade() {}

MessageWindowControlScaleFade::~MessageWindowControlScaleFade() {}

//! @return 1 while the page is shown, falling to 0 as it comes in or goes out.
static inline f32 getVisibility(f32 curFrame) {
  return curFrame > 0.0f ? 1.0f - curFrame : 1.0f + curFrame;
}

void MessageWindowControlScaleFade::setPositionAnim(Element& positionAndScale, f32 curFrame) {
  f32 scale = getVisibility(curFrame);
  positionAndScale.scale.x = scale;
  positionAndScale.scale.y = scale;
  solve_screenSpace();
}

NW4R_UT_RTTI_DEF_DERIVED(SimpleMessageWindowControl, LayoutUIControl);

const char* SimpleMessageWindowControl::getTypeName() const {
  return "SimpleMessageWindowControl";
}

SimpleMessageWindowControl::SimpleMessageWindowControl() {}

SimpleMessageWindowControl::~SimpleMessageWindowControl() {}

void SimpleMessageWindowControl::load(const char* folderName, const char* ctrName,
                                      const char* variant) {
  ControlLoader loader(this);
  const char* animations[] = {"Loop", "Loop", nullptr, "Fade", "Show", nullptr, nullptr};
  loader.load(folderName, ctrName, variant, animations);
}

void SimpleMessageWindowControl::initSelf() {
  mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
  mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
}

NW4R_UT_RTTI_DEF_DERIVED(BlackBackControlForMessage, LayoutUIControl);

const char* BlackBackControlForMessage::getTypeName() const {
  return "BlackBackControlForMessage";
}

BlackBackControlForMessage::BlackBackControlForMessage() {}

BlackBackControlForMessage::~BlackBackControlForMessage() {}

void BlackBackControlForMessage::load(const char* folderName, const char* ctrName,
                                      const char* variant) {
  static const char* animations[] = {nullptr, nullptr};
  ControlLoader loader(this);
  loader.load(folderName, ctrName, variant, animations);
}

void BlackBackControlForMessage::setPositionAnim(Element& positionAndScale, f32 curFrame) {
  positionAndScale.opacity = 255.0f * getVisibility(curFrame);
  solve_screenSpace();
}

NW4R_UT_RTTI_DEF_DERIVED(BusySymbol, LayoutUIControl);

const char* BusySymbol::getTypeName() const { return "BusySymbol"; }

BusySymbol::BusySymbol() {}

BusySymbol::~BusySymbol() {}

void BusySymbol::load(const char* folderName, const char* ctrName, const char* variant) {
  ControlLoader loader(this);
  const char* animations[] = {"Loop", "Loop", nullptr, nullptr};
  loader.load(folderName, ctrName, variant, animations);
}

void BusySymbol::initSelf() { mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f); }

void BusySymbol::setPositionAnim(Element& positionAndScale, f32 curFrame) {
  positionAndScale.opacity = 255.0f * getVisibility(curFrame);
  solve_screenSpace();
}

void BusySymbol::onUpdate() {
  if (!mIsHidden) {
    holdSound(SOUND_ID_BUSY, -1);
  }
}

} // namespace UI
