// The pages that only show a message and wait for a press of A.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/Message.hpp>

#include <ui/ctrl/ManipulatorHandlers.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/text/Text.hpp>

class AudioManager;
extern "C" AudioManager* lbl_1_bss_4C4C;
// Fades the volume of the game within a number of frames.
extern "C" void fn_1_1E9AC4(AudioManager* manager, u32 r4, f32 volume, u32 frames);

namespace UI {
namespace Pages {

enum {
  SOUND_ID_ENTER = 5,
  SOUND_ID_OPEN = 0x1e,
  SOUND_ID_CLOSE = 0x1f,
};

enum {
  MESSAGE_ID_A_BUTTON = 0x2520,
};

NW4R_UT_RTTI_DEF_DERIVED(Click, Page);

Click::Click() : mOnCloseHandler(nullptr), mOnClickHandler(this, &Click::onClick) {}

Click::~Click() {}

void Click::onInit() {
  mLocalPlayerBitfield = 1;
  mIsClosing = false;
  mManipulatorManager.init(1, false);
  setManipulatorManager(&mManipulatorManager);
  mManipulatorManager.setGlobalHandler(FORWARD_PRESS, mOnClickHandler, false);
}

void Click::onActivate() {
  mIsClosing = false;
  mManipulatorManager.activate(mLocalPlayerBitfield, mLocalPlayerBitfield, false);
}

void Click::afterControlUpdate() {
  if (getState() == STATE_ACTIVE && mIsClosing) {
    endStateAnimated(1, 0.0f);
  }
  setButtonImage();
}

void Click::reset() {
  mLocalPlayerBitfield = 1;
  mOnCloseHandler = nullptr;
}

void Click::onClick(u32 hudSlotId) {
  endStateAnimated(-1, 0.0f);
  if (mOnCloseHandler != nullptr) {
    (*mOnCloseHandler)(*this);
  }
}

NW4R_UT_RTTI_DEF_DERIVED(MessageBoxTransparent, Page);

MessageBoxTransparent::MessageBoxTransparent() {}

MessageBoxTransparent::~MessageBoxTransparent() {}

void MessageBoxTransparent::onInit() {
  Click::onInit();
  initControlGroup(3);

  addControl(0, &mMessageWindow, 0);
  mMessageWindow.load("message_window", "MessageWindow", "MessageWindowPopup");

  addControl(1, &mAButton, 0);
  {
    ControlLoader loader(&mAButton);
    loader.load("message_window", "OKKey", "OKKeyPopup", nullptr);
  }

  addControl(2, &mBackground, 0);
  mBackground.load("message_window", "BlackBack", "BlackBack");
  mBackground.mDrawPriority = -1.0f;
  setTransitionSound(SOUND_ID_ENTER, 0);
}

void MessageBoxTransparent::reset() {
  Click::reset();
  mMessageWindow.setMessage(0);
}

void MessageBoxTransparent::setMessageWindowText(u32 bmgId, const Text::Info* text) {
  mMessageWindow.setMessage(bmgId, text);
}

void MessageBoxTransparent::beforeEntranceAnimations() {
  playSound(SOUND_ID_OPEN, -1);
  fn_1_1E9AC4(lbl_1_bss_4C4C, 5, 0.4f, 30);
}

void MessageBoxTransparent::afterExitAnimations() {
  playSound(SOUND_ID_CLOSE, -1);
  fn_1_1E9AC4(lbl_1_bss_4C4C, 5, 1.0f, 10);
}

// The button of the message shows the controller of the first player.
void MessageBoxTransparent::setButtonImage() {
  Text::Info info;
  info.mPlayerId[0] = 0;
  mAButton.setMessage(MESSAGE_ID_A_BUTTON, &info);
}

NW4R_UT_RTTI_DEF_DERIVED(MessageBox, Page);

MessageBox::MessageBox() {}

MessageBox::~MessageBox() {}

void MessageBox::onInit() {
  mNextPageId = PAGE_NONE;
  Click::onInit();
  initControlGroup(3);

  addControl(0, &mTitleText, 0);
  if (getId() == PAGE_OPTIONS_MESSAGEBOX) {
    mTitleText.load(1);
  } else {
    mTitleText.load(0);
  }

  addControl(1, &mMessageWindow, 0);
  mMessageWindow.load("message_window", "MessageWindow", "MessageWindow");

  addControl(2, &mAButton, 0);
  {
    ControlLoader loader(&mAButton);
    loader.load("message_window", "OKKey", "OKKey", nullptr);
  }
  setTransitionSound(SOUND_ID_ENTER, 0);
}

void MessageBox::reset() {
  Click::reset();
  mTitleText.setMessage(0);
  mMessageWindow.setMessage(0);
  mNextPageId = PAGE_NONE;
}

void MessageBox::setTitleText(u32 bmgId, const Text::Info* text) {
  mTitleText.setMessage(bmgId, text);
}

void MessageBox::setMessageWindowText(u32 bmgId, const Text::Info* text) {
  mMessageWindow.setMessage(bmgId, text);
}

void MessageBox::setButtonImage() {
  Text::Info info;
  info.mPlayerId[0] = 0;
  mAButton.setMessage(MESSAGE_ID_A_BUTTON, &info);
}

} // namespace Pages
} // namespace UI
