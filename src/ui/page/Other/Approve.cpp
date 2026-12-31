// The page that asks the player to approve or decline something.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/Approve.hpp>

#include <ui/ctrl/ManipulatorHandlers.hpp>
#include <ui/text/Text.hpp>

class AudioManager;
extern "C" AudioManager* lbl_1_bss_4C4C;
// Fades the volume of the game within a number of frames.
extern "C" void fn_1_1E9AC4(AudioManager* manager, u32 r4, f32 volume, u32 frames);

namespace UI {
namespace Pages {

enum {
  MESSAGE_ID_OK = 2000,
};

NW4R_UT_RTTI_DEF_DERIVED(Approve, Page);

//! Puts the cursor of every player who takes part on the button.
inline void Approve::selectApproveButton() {
  for (int i = 0; i < 5; i++) {
    if (mLocalPlayerBitfield & (1 << i)) {
      mApproveButton.selectInitial(i);
    }
  }
}

Approve::Approve()
    : mOnApproveButtonClickHandler(this, &Approve::onApproveButtonClick),
      mOnBackButtonClickHandler(this, &Approve::onBackButtonClick),
      mOnBackPressHandler(this, &Approve::onBackPress) {}

Approve::~Approve() {}

void Approve::onInit() {
  mLocalPlayerBitfield = 1;
  mOnApproveHandler = nullptr;
  mOnDisapproveHandler = nullptr;
  mResult = RESULT_NONE;
  mNextPageId = PAGE_NONE;

  mManipulatorManager.init(1, false);
  setManipulatorManager(&mManipulatorManager);
  mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);

  initControlGroup(4);
  addControl(0, &mTitleText, 0);
  if (mPageId == PAGE_INFO_BOX_WITH_OK_PROMPT) {
    mTitleText.load(1);
  } else {
    mTitleText.load(0);
  }

  addControl(1, &mApproveButton, 0);
  mApproveButton.load("message_window", "ConfirmOK", "OK", 0x1f, false, false);
  mApproveButton.setOnClickHandler(mOnApproveButtonClickHandler, false);

  addControl(2, &mBackButton, 0);
  mBackButton.load("message_window", "Back", "ButtonBackPopup", 0x1f, false, true);
  mBackButton.setOnClickHandler(mOnBackButtonClickHandler, false);

  addControl(3, &mMessageWindow, 0);
  mMessageWindow.load("message_window", "MessageWindowHalf", "MessageWindowHalf");

  selectApproveButton();
  mApproveButton.setMessage(MESSAGE_ID_OK);
}

void Approve::onActivate() {
  mResult = RESULT_NONE;
  mManipulatorManager.activate(mLocalPlayerBitfield, mLocalPlayerBitfield, false);
  selectApproveButton();
}

void Approve::onDeactivate() {}

void Approve::reset() {
  mLocalPlayerBitfield = 1;
  mOnApproveHandler = nullptr;
  mOnDisapproveHandler = nullptr;
  mResult = RESULT_NONE;
  mApproveButton.selectInitial(0);
  mNextPageId = PAGE_NONE;
  mTitleText.setMessage(0);
  mApproveButton.setMessage(MESSAGE_ID_OK);
  mMessageWindow.setMessage(0);
}

void Approve::setTitleMessage(u32 bmgId, const Text::Info* text) {
  mTitleText.setMessage(bmgId, text);
}

void Approve::setMessageWindowMessage(u32 bmgId, const Text::Info* text) {
  mMessageWindow.setMessage(bmgId, text);
}

void Approve::setApproveButtonMessage(u32 bmgId, const Text::Info* text) {
  mApproveButton.setMessage(bmgId, text);
}

void Approve::onApproveButtonClick(PushButton& button, u32 hudSlotId) {
  mResult = RESULT_APPROVED;
  endStateAnimated(0, button.getAnimationFrameSize());
  if (mOnApproveHandler) {
    (*mOnApproveHandler)(*this, button.getAnimationFrameSize());
  }
}

void Approve::onBackButtonClick(PushButton& button, u32 hudSlotId) {
  mResult = RESULT_DECLINED;
  endStateAnimated(1, button.getAnimationFrameSize());
  if (mOnDisapproveHandler) {
    (*mOnDisapproveHandler)(*this, button.getAnimationFrameSize());
  }
}

void Approve::onBackPress(u32 hudSlotId) {
  mResult = RESULT_DECLINED;
  endStateAnimated(1, 0.0f);
  if (mOnDisapproveHandler) {
    (*mOnDisapproveHandler)(*this, 0.0f);
  }
}

void Approve::beforeEntranceAnimations() { fn_1_1E9AC4(lbl_1_bss_4C4C, 3, 0.55f, 30); }

void Approve::afterExitAnimations() { fn_1_1E9AC4(lbl_1_bss_4C4C, 3, 1.0f, 30); }

PageId Approve::getNextPage() const { return mNextPageId; }

} // namespace Pages
} // namespace UI
