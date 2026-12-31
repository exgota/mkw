// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/ActionLess.hpp>

namespace UI {

namespace Pages {

ActionLess::ActionLess() {}

ActionLess::~ActionLess() {}

void ActionLess::onInit() {
  mCanEnd = false;
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
}

void ActionLess::onActivate() { mCanEnd = false; }

// The page stays for at least half a second.
void ActionLess::afterControlUpdate() {
  if (mCurrentState == STATE_ACTIVE && mCurStateDuration >= 30 && mCanEnd) {
    endStateAnimated(-1, 0.0f);
  }
}

void ActionLess::requestEnd() { mCanEnd = true; }

AutoEndingTransparent::AutoEndingTransparent() {}

AutoEndingTransparent::~AutoEndingTransparent() {}

void AutoEndingTransparent::onInit() {
  ActionLess::onInit();
  initControlGroup(3);
  addControl(0, &mBusySymbol, 0);
  mBusySymbol.load("message_window", "BusySymbol", "BusySymbol");
  addControl(1, &mMessageWindow, 0);
  mMessageWindow.load("message_window", "MessageWindow", "MessageWindowPopup");
  addControl(2, &mBg, 0);
  mBg.load("message_window", "BlackBack", "BlackBack");
  mBg.mDrawPriority = -1.0f;
}

void AutoEndingTransparent::resetText() { mMessageWindow.setMessage(0); }

void AutoEndingTransparent::setMessageWindowText(u32 bmgId, const Text::Info* text) {
  mMessageWindow.setMessage(bmgId, text);
}

AutoEnding::AutoEnding() {}

AutoEnding::~AutoEnding() { delete mMessageWindow; }

void AutoEnding::onInit() {
  mNextPageId = PAGE_NONE;
  ActionLess::onInit();
  initControlGroup(3);
  addControl(0, &mTitleText, 0);
  if (mPageId == PAGE_LARGE_INFO_BOX_WITH_SPINNER) {
    mTitleText.load(1);
  } else {
    mTitleText.load(0);
  }
  addControl(1, &mBusySymbol, 0);
  mBusySymbol.load("message_window", "BusySymbol", "BusySymbol");
  if (mPageId == PAGE_AUTO_ENDING2) {
    SimpleMessageWindowControl* messageWindow = new SimpleMessageWindowControl();
    addControl(2, messageWindow, 0);
    messageWindow->load("globe", "SimpleMessageWindow", "SimpleMessageWindow");
    mMessageWindow = messageWindow;
  } else {
    MessageWindowControl* messageWindow = new MessageWindowControl();
    addControl(2, messageWindow, 0);
    messageWindow->load("message_window", "MessageWindow", "MessageWindow");
    mMessageWindow = messageWindow;
  }
  setTransitionSound(0, 0);
}

void AutoEnding::resetText() {
  mMessageWindow->setMessage(0);
  mTitleText.setMessage(0);
  mNextPageId = PAGE_NONE;
}

void AutoEnding::setTitleText(u32 bmgId, const Text::Info* text) {
  mTitleText.setMessage(bmgId, text);
}

void AutoEnding::setMessageWindowText(u32 bmgId, const Text::Info* text) {
  mMessageWindow->setMessage(bmgId, text);
}

NW4R_UT_RTTI_DEF_DERIVED(ActionLess, Page);
NW4R_UT_RTTI_DEF_DERIVED(AutoEndingTransparent, Page);
NW4R_UT_RTTI_DEF_DERIVED(AutoEnding, Page);

} // namespace Pages

} // namespace UI
