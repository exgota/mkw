// The pages that ask for a friend code and add the friend to the list.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/RegisterFriend.hpp>

#include <stdio.h>
#include <string.h>

#include <net/FriendManager.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/ctrl/ManipulatorHandlers.hpp>
#include <ui/page/Other/ActionLess.hpp>
#include <ui/page/Other/Approve.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/section/SectionMgr.hpp>

using System::SaveDataManager;

namespace UI {

enum {
  MESSAGE_ID_UPDATING_LIST = 0x10cd,
  MESSAGE_ID_ENTER_CODE = 0x1126,
  MESSAGE_ID_PRESS_OK = 0x1127,
  MESSAGE_ID_TITLE = 0x138e,
  MESSAGE_ID_CONFIRM = 0x13ed,
  MESSAGE_ID_INVALID_CODE = 0x13ee,
  MESSAGE_ID_ADDED = 0x13ef,
  MESSAGE_ID_OWN_CODE = 0x13f0,
  MESSAGE_ID_DIGIT = 0x13f1,
  MESSAGE_ID_ALREADY_FRIENDS = 0x13f6,
  MESSAGE_ID_CODE_OF_LICENSE = 0x13f9,
};

enum {
  SOUND_ID_DIGIT = 0x17,
  SOUND_ID_BACKSPACE = 0x18,
};

namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(RegisteringFriend, Page);
NW4R_UT_RTTI_DEF_DERIVED(RegisterFriend, Page);

//! Splits a friend code into its three groups of four digits.
static inline void setFriendCodeText(Text::Info& info, u64 friendCode) {
  info.mIntToPass[0] = friendCode / 100000000 % 10000;
  info.mIntToPass[1] = friendCode / 10000 % 10000;
  info.mIntToPass[2] = friendCode % 10000;
}

static inline RegisterFriend* getRegisterFriendPage() {
  return castPage<RegisterFriend>(
      SectionMgr::sInstance->mCurSection->mPages[PAGE_REGISTER_FRIEND]);
}

static inline Approve* getApprovePage(Section* section) {
  return castPage<Approve>(section->mPages[PAGE_APPROVE]);
}

static inline AutoEnding* getWaitingPage() {
  return castPage<AutoEnding>(SectionMgr::sInstance->mCurSection->mPages[PAGE_AUTO_ENDING]);
}

static inline MessageBox* getMessagePage(Section* section) {
  return castPage<MessageBox>(section->mPages[PAGE_MESSAGEBOX]);
}

//! Returns the page that was opened last as T.
template <typename T> static inline T* getOpenedPage(Page* page) {
  return castPage<T>(page);
}

RegisteringFriend::RegisteringFriend() {}

RegisteringFriend::~RegisteringFriend() {}

void RegisteringFriend::onInit() {
  mState = REGISTER_STATE_NONE;
  mOpenedPage = nullptr;
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);

  initControlGroup(1);
  addControl(0, &mTitleText, 0);
  mTitleText.load(0);
  mTitleText.setMessage(MESSAGE_ID_TITLE);

  SectionMgr::sInstance->mCurSection->createFriendList();
}

void RegisteringFriend::onActivate() {
  mFriendCode = 0;
  mFriendCodeText.reset();
  mOwnCodeText.reset();
  getRegisterFriendPage()->reset();
  mState = REGISTER_STATE_ENTER_CODE;
  mOpenedPage = addPageLayer(PAGE_REGISTER_FRIEND, 0);
}

void RegisteringFriend::beforeEntranceAnimations() { endState(); }

void RegisteringFriend::beforeExitAnimations() { endExitState(); }

void RegisteringFriend::afterControlUpdate() {
  switch (mState) {
  case REGISTER_STATE_UPDATE_LIST:
    if (!SectionMgr::sInstance->mCurSection->mFriendList->isUpdating()) {
      memcpy(SaveDataManager::spInstance->getCurrentLicense()->getDwcFriends(),
             lbl_1_bss_4A30->m_friendListCopy, sizeof(lbl_1_bss_4A30->m_friendListCopy));
      SectionMgr::sInstance->mRksysRequester->requestSaveLicense();
      mState = REGISTER_STATE_SAVE;
    }
    break;
  case REGISTER_STATE_SAVE:
    if (!SectionMgr::sInstance->mRksysRequester->checkRequests()) {
      getOpenedPage<AutoEnding>(mOpenedPage)->requestEnd();
    }
    break;
  }
}

void RegisteringFriend::onResume() {
  Section* section = SectionMgr::sInstance->mCurSection;
  switch (mState) {
  case REGISTER_STATE_ENTER_CODE: {
    RegisterFriend* page = getOpenedPage<RegisterFriend>(mOpenedPage);
    switch (page->getResult()) {
    case RegisterFriend::RESULT_ENTERED: {
      mFriendCode = page->getFriendCode();
      mFriendCodeText.mIntToPass[0] = mFriendCode / 100000000 % 10000;
      mFriendCodeText.mIntToPass[1] = mFriendCode / 10000 % 10000;
      mFriendCodeText.mIntToPass[2] = mFriendCode % 10000;
      mState = REGISTER_STATE_CONFIRM;
      Approve* approve = getApprovePage(section);
      approve->reset();
      approve->setMessageWindowMessage(MESSAGE_ID_CONFIRM, &mFriendCodeText);
      mOpenedPage = addPageLayer(PAGE_APPROVE, 0);
      break;
    }
    case RegisterFriend::RESULT_CANCELLED:
      mState = REGISTER_STATE_NONE;
      endStateAnimated(1, 0.0f);
      mOpenedPage = nullptr;
      break;
    }
    break;
  }
  case REGISTER_STATE_CONFIRM:
    switch (getOpenedPage<Approve>(mOpenedPage)->mResult) {
    case Approve::RESULT_APPROVED: {
      SectionMgr::sInstance->mCurSection->mFriendList->addFriend(mFriendCode);
      SectionMgr::sInstance->mCurSection->mFriendList->saveToRKSYS();
      SectionMgr::sInstance->mCurSection->mFriendList->sendFriendCodes();
      AutoEnding* page = getWaitingPage();
      page->resetText();
      page->setMessageWindowText(MESSAGE_ID_UPDATING_LIST);
      mOpenedPage = addPageLayer(PAGE_AUTO_ENDING, 0);
      mState = REGISTER_STATE_UPDATE_LIST;
      break;
    }
    case Approve::RESULT_DECLINED:
      mState = REGISTER_STATE_ENTER_CODE;
      mOpenedPage = addPageLayer(PAGE_REGISTER_FRIEND, 1);
      break;
    }
    break;
  case REGISTER_STATE_SAVE: {
    MessageBox* page = getMessagePage(section);
    page->reset();
    page->setMessageWindowText(MESSAGE_ID_ADDED, &mFriendCodeText);
    mOpenedPage = addPageLayer(PAGE_MESSAGEBOX, 0);
    mState = REGISTER_STATE_SHOW_FRIEND_CODE;
    break;
  }
  case REGISTER_STATE_SHOW_FRIEND_CODE: {
    u64 friendCode = FriendMgr_createFriendCode(lbl_1_bss_4A30);
    setFriendCodeText(mOwnCodeText, friendCode);
    mState = REGISTER_STATE_SHOW_OWN_CODE;
    MessageBox* page = getMessagePage(SectionMgr::sInstance->mCurSection);
    page->reset();
    page->setMessageWindowText(MESSAGE_ID_OWN_CODE, &mOwnCodeText);
    mOpenedPage = addPageLayer(PAGE_MESSAGEBOX, 0);
    break;
  }
  case REGISTER_STATE_SHOW_OWN_CODE:
    mState = REGISTER_STATE_NONE;
    endStateAnimated(0, 0.0f);
    mOpenedPage = nullptr;
    break;
  }
}

PageId RegisteringFriend::getNextPage() const {
  switch (SectionMgr::sInstance->mCurSection->getSectionId()) {
  case SECTION_P1_WIFI:
  case SECTION_P1_WIFI_FROM_FROOM_RACE:
  case SECTION_P1_WIFI_FROM_FIND_FRIEND:
  case SECTION_P2_WIFI:
  case SECTION_P2_WIFI_FROM_FROOM_RACE:
  case SECTION_P2_WIFI_FROM_FIND_FRIEND:
    return PAGE_WFC_FRIENDS_MENU;
  case SECTION_FRIENDS_LIST_1:
  case SECTION_FRIENDS_LIST_2:
    return PAGE_MKCHANNEL_FRIENDS_MENU;
  }
  return PAGE_NONE;
}

int RegisteringFriend::isHomeMenuWorking() const {
  int result = 0;
  switch (mState) {
  case REGISTER_STATE_UPDATE_LIST:
  case REGISTER_STATE_SAVE:
    result = 3;
  }
  return result;
}

RegisterFriend::RegisterFriend()
    : mOnDigitClickHandler(this, &RegisterFriend::onDigitClick),
      mOnBackSpaceClickHandler(this, &RegisterFriend::onBackSpaceClick),
      mOnOkButtonClickHandler(this, &RegisterFriend::onOkButtonClick),
      mOnBackButtonClickHandler(this, &RegisterFriend::onBackButtonClick),
      mOnButtonSelectHandler(this, &RegisterFriend::onButtonSelect),
      mOnButtonDeselectHandler(this, &RegisterFriend::onButtonDeselect),
      mOnBackPressHandler(this, &RegisterFriend::onBackPress) {}

RegisterFriend::~RegisterFriend() {}

void RegisterFriend::onInit() {
  mResult = RESULT_NONE;
  mManipulatorManager.init(1, false);
  mManipulatorManager.setDistanceFunc(2);
  setManipulatorManager(&mManipulatorManager);
  mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);

  initControlGroup(CONTROL_COUNT);
  for (int i = 0; i < 10; i++) {
    char variant[16];
    addControl(i, &mDigitButtons[i], 0);
    sprintf(variant, "Key%d", i);
    mDigitButtons[i].load("button", "RegisterFriendKeyboard", variant, 1, false, false);
    Text::Info info;
    info.mIntToPass[0] = i;
    mDigitButtons[i].setMessage(MESSAGE_ID_DIGIT, &info);
    mDigitButtons[i].mButtonId = i;
    mDigitButtons[i].setOnClickHandler(mOnDigitClickHandler, false);
  }

  addControl(BUTTON_BACKSPACE, &mBackSpaceButton, 0);
  mBackSpaceButton.load("button", "RegisterFriendKeyboard", "KeyBackSpace", 1, false, false);
  mBackSpaceButton.mButtonId = BUTTON_BACKSPACE;
  mBackSpaceButton.setOnClickHandler(mOnBackSpaceClickHandler, false);

  addControl(BUTTON_OK, &mOkButton, 0);
  mOkButton.load("button", "RegisterFriendKeyboard", "OK", 1, false, false);
  mOkButton.mButtonId = BUTTON_OK;
  mOkButton.setOnClickHandler(mOnOkButtonClickHandler, false);
  mOkButton.setOnSelectHandler(mOnButtonSelectHandler);
  mOkButton.setOnDeselectHandler(mOnButtonDeselectHandler);

  addControl(BUTTON_BACK, &mBackButton, 0);
  mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
  mBackButton.mButtonId = BUTTON_BACK;
  mBackButton.setOnClickHandler(mOnBackButtonClickHandler, false);
  mBackButton.setOnSelectHandler(mOnButtonSelectHandler);
  mBackButton.setOnDeselectHandler(mOnButtonDeselectHandler);

  addControl(CONTROL_NUMERIC_BOX, &mNumericBox, 0);
  mNumericBox.load(12, "button", "FriendCodeEditBox", "EditBox", "FriendCodeEditBoxLetter",
                   "Letter", 1, false, false);

  addControl(CONTROL_INSTRUCTION_TEXT, &mInstructionText, 0);
  mInstructionText.load();

  mDigitButtons[1].selectInitial(0);
  mInstructionText.setMessage(MESSAGE_ID_ENTER_CODE);
}

void RegisterFriend::onActivate() {
  mResult = RESULT_NONE;
  mDigitButtons[1].selectInitial(0);
  mInstructionText.setMessage(MESSAGE_ID_ENTER_CODE);
  if (mNumericBox.hasFullDigits()) {
    mOkButton.setPlayerBitfield(1);
  } else {
    mOkButton.setPlayerBitfield(0);
  }
}

void RegisterFriend::reset() {
  mNumericBox.removeAllDigits();
  mDigitButtons[1].selectInitial(0);
  mInstructionText.setMessage(MESSAGE_ID_ENTER_CODE);
  mOkButton.setPlayerBitfield(0);
}

u64 RegisterFriend::getFriendCode() { return mNumericBox.computeSum(); }

void RegisterFriend::onDigitClick(PushButton& digit, u32 hudSlotId) {
  mNumericBox.addDigit(digit.mButtonId);
  if (mNumericBox.hasFullDigits()) {
    mOkButton.setPlayerBitfield(1);
    mOkButton.select(0);
  }
  playSound(SOUND_ID_DIGIT, -1);
}

void RegisterFriend::onBackSpaceClick(PushButton& backSpace, u32 hudSlotId) {
  mNumericBox.removeDigit();
  mOkButton.setPlayerBitfield(0);
  playSound(SOUND_ID_BACKSPACE, -1);
}

void RegisterFriend::onOkButtonClick(PushButton& okButton, u32 hudSlotId) {
  mNumericBox.hasFullDigits();
  u64 friendCode = mNumericBox.computeSum();
  Text::Info info;
  info.mIntToPass[0] = friendCode / 10000 / 10000 % 10000;
  info.mIntToPass[1] = friendCode / 10000 % 10000;
  info.mIntToPass[2] = friendCode % 10000;

  MessageBoxTransparent* page = castPage<MessageBoxTransparent>(
      SectionMgr::sInstance->mCurSection->mPages[PAGE_MESSAGE_BOX_TRANSPARENT]);
  page->reset();
  if (!mNumericBox.hasFullDigits()) {
    page->setMessageWindowText(MESSAGE_ID_INVALID_CODE, &info);
    addPageLayer(PAGE_MESSAGE_BOX_TRANSPARENT, 0);
    okButton.setClickSoundId(0);
  } else if (!FriendMgr_checkFriendCode(lbl_1_bss_4A30, &friendCode)) {
    page->setMessageWindowText(MESSAGE_ID_INVALID_CODE, &info);
    addPageLayer(PAGE_MESSAGE_BOX_TRANSPARENT, 0);
    okButton.setClickSoundId(0);
  } else if (SectionMgr::sInstance->mCurSection->mFriendList->hasFriend(friendCode) == true) {
    page->setMessageWindowText(MESSAGE_ID_ALREADY_FRIENDS, &info);
    addPageLayer(PAGE_MESSAGE_BOX_TRANSPARENT, 0);
    okButton.setClickSoundId(0);
  } else if (FriendMgr_getFriendCodeLicenseIdx(lbl_1_bss_4A30, &friendCode) >= 0) {
    info.mLicenseId[0] = FriendMgr_getFriendCodeLicenseIdx(lbl_1_bss_4A30, &friendCode);
    page->setMessageWindowText(MESSAGE_ID_CODE_OF_LICENSE, &info);
    addPageLayer(PAGE_MESSAGE_BOX_TRANSPARENT, 0);
    okButton.setClickSoundId(0);
  } else {
    mResult = RESULT_ENTERED;
    endStateAnimated(0, okButton.getAnimationFrameSize());
  }
}

void RegisterFriend::onBackButtonClick(PushButton& backButton, u32 hudSlotId) {
  mResult = RESULT_CANCELLED;
  endStateAnimated(1, backButton.getAnimationFrameSize());
}

void RegisterFriend::onButtonSelect(PushButton& button, u32 hudSlotId) {
  switch (button.mButtonId) {
  case BUTTON_OK:
    mInstructionText.setMessage(MESSAGE_ID_PRESS_OK);
    break;
  case BUTTON_BACK:
    mInstructionText.setMessage(0);
    break;
  }
}

void RegisterFriend::onButtonDeselect(PushButton& button, u32 hudSlotId) {
  mInstructionText.setMessage(MESSAGE_ID_ENTER_CODE);
}

void RegisterFriend::onBackPress(u32 hudSlotId) {
  if (mNumericBox.hasNoDigits()) {
    mResult = RESULT_CANCELLED;
    endStateAnimated(1, 0.0f);
  } else {
    mNumericBox.removeDigit();
    if (mOkButton.isSelected()) {
      mDigitButtons[1].select(0);
    }
    mOkButton.setPlayerBitfield(0);
  }
}

} // namespace Pages
} // namespace UI
