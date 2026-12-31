// The pages that offer to add the Mario Kart Channel to the Wii Menu.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/AddMKChannel.hpp>

#include <system/ChannelInstaller.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/section/SectionMgr.hpp>

using System::ChannelInstaller;

namespace UI {

enum {
  MESSAGE_ID_ADD_CHANNEL = 0xa28,
  MESSAGE_ID_ADD = 0xa29,
  MESSAGE_ID_CANCEL = 0xa2a,
  MESSAGE_ID_TITLE = 0xa2f,
  MESSAGE_ID_EXPLANATION = 0xa30,
  MESSAGE_ID_ALREADY_INSTALLED = 0xa31,
  MESSAGE_ID_NO_FREE_BLOCKS = 0xa32,
  MESSAGE_ID_NO_FREE_INODES = 0xa33,
  MESSAGE_ID_NO_FREE_SYSTEM_BLOCKS = 0xa34,
  MESSAGE_ID_INSTALL_ERROR = 0xa35,
};

namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(AddMKChannel, Page);
NW4R_UT_RTTI_DEF_DERIVED(MKChannelExplanation, Page);

static inline MessageBoxTransparent* getMessagePage() {
  return castPage<MessageBoxTransparent>(
      SectionMgr::sInstance->mCurSection->mPages[PAGE_MESSAGE_BOX_TRANSPARENT]);
}

AddMKChannel::AddMKChannel()
    : mOnAddButtonClickHandler(this, &AddMKChannel::onAddButtonClick),
      mOnCancelButtonClickHandler(this, &AddMKChannel::onCancelButtonClick),
      mOnBackButtonClickHandler(this, &AddMKChannel::onBackButtonClick),
      mOnBackPressHandler(this, &AddMKChannel::onBackPress) {}

AddMKChannel::~AddMKChannel() {}

void AddMKChannel::onInit() {
  mManipulatorManager.init(1, false);
  setManipulatorManager(&mManipulatorManager);
  mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
  mManipulatorManager.setDistanceFunc(2);

  initControlGroup(5);
  addControl(0, &mTitleText, 0);
  mTitleText.load(1);
  mTitleText.setMessage(MESSAGE_ID_TITLE);

  addControl(1, &mMessageWindow, 0);
  mMessageWindow.load("message_window", "OptionMessageWindowHalf", "MessageWindowHalf");
  u16 blocks;
  u16 inodes;
  if (!ChannelInstaller::sInstance->getRequiredSpace(ChannelInstaller::CHANNEL_MARIO_KART, &blocks,
                                                     &inodes)) {
    blocks = 0;
    inodes = 0;
  }
  Text::Info info;
  info.mIntToPass[0] = blocks;
  mMessageWindow.setMessage(MESSAGE_ID_ADD_CHANNEL, &info);

  addControl(2, &mAddButton, 0);
  mAddButton.load("button", "OptionSelectButton", "Option0_2", 1, false, false);
  mAddButton.setMessage(MESSAGE_ID_ADD);
  mAddButton.setOnClickHandler(mOnAddButtonClickHandler, false);

  addControl(3, &mCancelButton, 0);
  mCancelButton.load("button", "OptionSelectButton", "Option1_2", 1, false, false);
  mCancelButton.setMessage(MESSAGE_ID_CANCEL);
  mCancelButton.setOnClickHandler(mOnCancelButtonClickHandler, false);

  addControl(4, &mBackButton, 0);
  mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
  mBackButton.setOnClickHandler(mOnBackButtonClickHandler, false);

  mCancelButton.selectInitial(0);
}

void AddMKChannel::onDispose() {}

void AddMKChannel::onActivate() {}

void AddMKChannel::onDeactivate() {}

PageId AddMKChannel::getNextPage() const {
  return mAnimDirection == ANIM_NEXT ? PAGE_NONE : PAGE_MKCHANNEL_EXPLANATION;
}

void AddMKChannel::onAddButtonClick(PushButton& button, u32 hudSlotId) {
  ChannelInstaller::State state =
      ChannelInstaller::sInstance->getState(ChannelInstaller::CHANNEL_MARIO_KART);
  if (state == ChannelInstaller::STATE_CAN_INSTALL) {
    changeSectionBySceneChange(SECTION_ID_INSTALL_CHANNEL, 0, button.getAnimationFrameSize());
    return;
  }

  MessageBoxTransparent* page = getMessagePage();
  page->reset();
  u16 blocks;
  u16 inodes;
  if (!ChannelInstaller::sInstance->getRequiredSpace(ChannelInstaller::CHANNEL_MARIO_KART, &blocks,
                                                     &inodes)) {
    blocks = 0;
    inodes = 0;
  }
  Text::Info info;
  info.mIntToPass[0] = blocks;
  switch (state) {
  case ChannelInstaller::STATE_INSTALLED:
    page->setMessageWindowText(MESSAGE_ID_ALREADY_INSTALLED);
    break;
  case ChannelInstaller::STATE_NO_FREE_BLOCKS:
    page->setMessageWindowText(MESSAGE_ID_NO_FREE_BLOCKS, &info);
    break;
  case ChannelInstaller::STATE_NO_FREE_INODES:
    page->setMessageWindowText(MESSAGE_ID_NO_FREE_INODES);
    break;
  case ChannelInstaller::STATE_NO_FREE_SYSTEM_BLOCKS:
    page->setMessageWindowText(MESSAGE_ID_NO_FREE_SYSTEM_BLOCKS);
    break;
  case ChannelInstaller::STATE_ERROR:
    page->setMessageWindowText(MESSAGE_ID_INSTALL_ERROR);
    break;
  }
  addPageLayer(PAGE_MESSAGE_BOX_TRANSPARENT, 0);
  button.setClickSoundId(0);
}

void AddMKChannel::onCancelButtonClick(PushButton& button, u32 hudSlotId) {
  if (SectionMgr::sInstance->getSectionId() == SECTION_OPTIONS) {
    changeSectionBySceneChange(SECTION_OPTIONS, 0, button.getAnimationFrameSize());
  } else {
    changeSectionBySceneChange(SECTION_CHANNEL_FROM_MENU, 0, button.getAnimationFrameSize());
  }
}

void AddMKChannel::onBackButtonClick(PushButton& button, u32 hudSlotId) {
  endStateAnimated(1, button.getAnimationFrameSize());
}

void AddMKChannel::onBackPress(u32 hudSlotId) { endStateAnimated(1, 0.0f); }

enum { BUTTON_NEXT = 2, BUTTON_BACK = 3 };

MKChannelExplanation::MKChannelExplanation()
    : mOnButtonClickHandler(this, &MKChannelExplanation::onButtonClick),
      mOnBackPressHandler(this, &MKChannelExplanation::onBackPress) {}

MKChannelExplanation::~MKChannelExplanation() {}

void MKChannelExplanation::onInit() {
  mManipulatorManager.init(1, false);
  setManipulatorManager(&mManipulatorManager);
  mManipulatorManager.setDistanceFunc(1);
  mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);

  initControlGroup(4);
  addControl(0, &mTitleText, 0);
  mTitleText.load(1);
  mTitleText.setMessage(MESSAGE_ID_TITLE);

  addControl(1, &mMessageWindow, 0);
  mMessageWindow.load("message_window", "MessageWindow", "MessageWindow");
  mMessageWindow.setMessage(MESSAGE_ID_EXPLANATION);

  addControl(BUTTON_NEXT, &mNextButton, 0);
  mNextButton.load("button", "OptionExplanationButton", "Next", 1, false, false);
  mNextButton.mButtonId = BUTTON_NEXT;
  mNextButton.setOnClickHandler(mOnButtonClickHandler, false);

  addControl(BUTTON_BACK, &mBackButton, 0);
  mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
  mBackButton.mButtonId = BUTTON_BACK;
  mBackButton.setOnClickHandler(mOnButtonClickHandler, false);

  mNextButton.selectInitial(0);
}

void MKChannelExplanation::onActivate() { mNextButton.selectInitial(0); }

PageId MKChannelExplanation::getNextPage() const {
  if (mAnimDirection == ANIM_NEXT) {
    return PAGE_ADD_MKCHANNEL_PROMPT;
  }
  return SectionMgr::sInstance->getSectionId() == SECTION_OPTIONS ? PAGE_OPTIONS : PAGE_NONE;
}

void MKChannelExplanation::onButtonClick(PushButton& button, u32 hudSlotId) {
  switch (button.mButtonId) {
  case BUTTON_NEXT:
    endStateAnimated(0, button.getAnimationFrameSize());
    break;
  case BUTTON_BACK:
    if (SectionMgr::sInstance->getSectionId() == SECTION_OPTIONS) {
      endStateAnimated(1, button.getAnimationFrameSize());
    } else {
      changeSectionBySceneChange(SECTION_CHANNEL_FROM_MENU, 1, button.getAnimationFrameSize());
    }
    break;
  }
}

void MKChannelExplanation::onBackPress(u32 hudSlotId) {
  if (SectionMgr::sInstance->getSectionId() == SECTION_OPTIONS) {
    endStateAnimated(1, 0.0f);
  } else {
    changeSectionBySceneChange(SECTION_CHANNEL_FROM_MENU, 1, 0.0f);
  }
}

} // namespace Pages
} // namespace UI
