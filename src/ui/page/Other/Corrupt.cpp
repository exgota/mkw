// The pages for a save file that is damaged, missing or cannot be written.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/Corrupt.hpp>

#include <system/Nwc24Manager.hpp>
#include <ui/page/Other/ActionLess.hpp>
#include <ui/page/Other/YesNo.hpp>
#include <ui/section/SectionMgr.hpp>

using System::Nwc24Manager;
using System::ptr_Nwc24Manager;

namespace UI {

enum {
  MESSAGE_ID_NO_FREE_BLOCKS = 0x805,
  MESSAGE_ID_MEMORY_CORRUPT = 0x806,
  MESSAGE_ID_SAVE_CORRUPT = 0x807,
  MESSAGE_ID_MEMORY_INACCESSIBLE = 0x809,
  MESSAGE_ID_CONTINUE_WITHOUT_SAVING = 0x80b,
  MESSAGE_ID_WII_MENU = 0x80c,
  MESSAGE_ID_CREATING_SAVE = 0x811,
  MESSAGE_ID_MII_DATA_CORRUPT = 0x812,
  MESSAGE_ID_NO_FREE_INODES = 0x817,
  MESSAGE_ID_COUNTRY_CHANGED = 0x819,
  MESSAGE_ID_ERASE_SAVE = 0x81a,
  MESSAGE_ID_CREATE_NEW_SAVE = 0x7d0,
};

enum { BUTTON_YES, BUTTON_NO };

namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(CorruptSaveMgr, Page);
NW4R_UT_RTTI_DEF_DERIVED(CannotSave, Page);
NW4R_UT_RTTI_DEF_DERIVED(CorruptMemory, Page);
NW4R_UT_RTTI_DEF_DERIVED(CorruptMiiData, Page);

static inline AutoEnding* getWaitingPage() {
  return castPage<AutoEnding>(SectionMgr::sInstance->mCurSection->mPages[PAGE_AUTO_ENDING]);
}

static inline YesNoFull* getYesNoPage() {
  return castPage<YesNoFull>(SectionMgr::sInstance->mCurSection->mPages[PAGE_YESNO_FULL]);
}

static inline RKSYSRequester* getRequester() { return SectionMgr::sInstance->mRksysRequester; }

//! Takes any controller that is connected if player 1 has none yet.
static inline void findPad() {
  if (SectionMgr::sInstance->pad.getNewID(0) == 0) {
    SectionMgr::sInstance->pad.assignConnectedPad();
    SectionMgr::sInstance->pad.applyPads();
  }
}

CorruptSaveMgr::CorruptSaveMgr()
    : mOnReturnToWiiMenuClickHandler(this, &CorruptSaveMgr::onReturnToWiiMenuClick) {}

CorruptSaveMgr::~CorruptSaveMgr() {}

void CorruptSaveMgr::onInit() {
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(0);
}

void CorruptSaveMgr::onActivate() {
  findPad();
  SectionMgr::sInstance->mCurSection->scheduleDisconnection();
  ptr_Nwc24Manager->cancel();
  getRequester()->close();
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_CREATE_NEW_SAVE: {
    AutoEnding* page = getWaitingPage();
    page->resetText();
    page->setMessageWindowText(MESSAGE_ID_CREATING_SAVE);
    addPageLayer(PAGE_AUTO_ENDING, 0);
    ptr_Nwc24Manager->startDeletingDownloads();
    mState = SAVE_STATE_DELETE_DOWNLOADS;
    break;
  }
  case SECTION_CORRUPT_SAVE:
  case SECTION_COUNTRY_CHANGED:
    askQuestion();
    break;
  }
}

void CorruptSaveMgr::afterControlUpdate() {
  if (getState() != STATE_ACTIVE) {
    return;
  }
  switch (mState) {
  case SAVE_STATE_DELETE_DOWNLOADS:
    if (ptr_Nwc24Manager->getJobState() == Nwc24Manager::JOB_STATE_RUNNING) {
      ptr_Nwc24Manager->update();
    } else {
      if (ptr_Nwc24Manager->getJobResult() == Nwc24Manager::JOB_RESULT_FAILED &&
          ptr_Nwc24Manager->getFailure() == Nwc24Manager::FAILURE_SYSTEM_MEMORY) {
        getRequester()->showMemoryError();
      }
      getRequester()->requestEraseAllGhosts();
      mState = SAVE_STATE_RESET_SAVE;
    }
    break;
  case SAVE_STATE_RESET_SAVE:
    if (!getRequester()->checkRequests()) {
      if (!ptr_Nwc24Manager->isReady()) {
        ptr_Nwc24Manager->startInit();
        mState = SAVE_STATE_INIT_DOWNLOADS;
      } else {
        mState = SAVE_STATE_DONE;
      }
    }
    break;
  case SAVE_STATE_INIT_DOWNLOADS:
    if (ptr_Nwc24Manager->getJobState() == Nwc24Manager::JOB_STATE_RUNNING) {
      ptr_Nwc24Manager->update();
    } else {
      if (ptr_Nwc24Manager->getJobResult() == Nwc24Manager::JOB_RESULT_FAILED &&
          ptr_Nwc24Manager->getFailure() == Nwc24Manager::FAILURE_SYSTEM_MEMORY) {
        getRequester()->showMemoryError();
      }
      mState = SAVE_STATE_DONE;
    }
    break;
  case SAVE_STATE_DONE:
    // The message stays for at least two seconds.
    if (mDuration >= 120 && SectionMgr::sInstance->mFadeSceneAction == 0) {
      getWaitingPage()->requestEnd();
      changeSectionBySceneChange(SECTION_MAIN_MENU_FROM_BOOT, 0, 0.0f);
    }
    break;
  }
}

void CorruptSaveMgr::onResume() {
  if (mState == SAVE_STATE_QUESTION && getYesNoPage()->mClickedButtonId == BUTTON_YES) {
    createSave();
  }
}

int CorruptSaveMgr::isHomeMenuWorking() const { return mState == SAVE_STATE_QUESTION ? 2 : 7; }

__declspec(noinline) void CorruptSaveMgr::askQuestion() {
  YesNoFull* page = getYesNoPage();
  page->reset();
  switch (SectionMgr::sInstance->getSectionId()) {
  case SECTION_CORRUPT_SAVE:
    page->setMessageBoxMsg(MESSAGE_ID_SAVE_CORRUPT, nullptr);
    page->prepareButton(BUTTON_YES, MESSAGE_ID_CREATE_NEW_SAVE, nullptr, 0, nullptr);
    page->prepareButton(BUTTON_NO, MESSAGE_ID_WII_MENU, nullptr, 1,
                        &mOnReturnToWiiMenuClickHandler);
    break;
  case SECTION_COUNTRY_CHANGED:
    page->setMessageBoxMsg(MESSAGE_ID_COUNTRY_CHANGED, nullptr);
    page->prepareButton(BUTTON_YES, MESSAGE_ID_ERASE_SAVE, nullptr, 0, nullptr);
    page->prepareButton(BUTTON_NO, MESSAGE_ID_WII_MENU, nullptr, 1,
                        &mOnReturnToWiiMenuClickHandler);
    break;
  }
  page->mInitialButtonIdx = BUTTON_NO;
  addPageLayer(PAGE_YESNO_FULL, 0);
  mState = SAVE_STATE_QUESTION;
}

void CorruptSaveMgr::createSave() {
  AutoEnding* page = getWaitingPage();
  page->resetText();
  page->setMessageWindowText(MESSAGE_ID_CREATING_SAVE);
  addPageLayer(PAGE_AUTO_ENDING, 0);
  ptr_Nwc24Manager->startDeletingDownloads();
  mState = SAVE_STATE_DELETE_DOWNLOADS;
}

void CorruptSaveMgr::onReturnToWiiMenuClick(s32 buttonId, PushButton& button) {
  if (buttonId == BUTTON_NO) {
    SectionMgr::sInstance->setNextSection(SECTION_RETURN_TO_WIIMENU_1, 1);
    SectionMgr* sectionMgr = SectionMgr::sInstance;
    sectionMgr->requestSceneChange(button.getAnimationFrameSize(), 0xff);
  }
}

CannotSave::CannotSave() : mOnYesNoClickHandler(this, &CannotSave::onYesNoClick) {}

CannotSave::~CannotSave() {}

void CannotSave::onInit() {
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(0);
}

void CannotSave::onActivate() {
  findPad();
  YesNoFull* page = getYesNoPage();
  page->reset();
  u32 nandError = getRequester()->getNandError();
  if (nandError & RKSYSRequester::NAND_ERROR_NO_FREE_BLOCKS) {
    page->setMessageBoxMsg(MESSAGE_ID_NO_FREE_BLOCKS, nullptr);
  } else if (nandError & RKSYSRequester::NAND_ERROR_NO_FREE_INODES) {
    page->setMessageBoxMsg(MESSAGE_ID_NO_FREE_INODES, nullptr);
  }
  page->prepareButton(BUTTON_YES, MESSAGE_ID_CONTINUE_WITHOUT_SAVING, nullptr, 0,
                      &mOnYesNoClickHandler);
  page->prepareButton(BUTTON_NO, MESSAGE_ID_WII_MENU, nullptr, 1, &mOnYesNoClickHandler);
  page->mInitialButtonIdx = BUTTON_NO;
  addPageLayer(PAGE_YESNO_FULL, 0);
  getRequester()->close();
}

void CannotSave::onYesNoClick(s32 buttonId, PushButton& button) {
  if (buttonId == BUTTON_YES) {
    getRequester()->disable();
    SectionMgr::sInstance->setNextSection(SECTION_MAIN_MENU_FROM_BOOT, 0);
  } else {
    SectionMgr::sInstance->setNextSection(SECTION_RETURN_TO_WIIMENU_1, 1);
  }
  SectionMgr* sectionMgr = SectionMgr::sInstance;
  sectionMgr->requestSceneChange(button.getAnimationFrameSize(), 0xff);
}

CorruptMemory::CorruptMemory() {}

CorruptMemory::~CorruptMemory() {}

void CorruptMemory::onInit() {
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(1);
  addControl(0, &mMessageWindow, 0);
  mMessageWindow.load("message_window", "MessageWindow", "MessageWindow");
  if (getRequester()->hasMemoryError()) {
    mMessageWindow.setMessage(MESSAGE_ID_MEMORY_CORRUPT);
  } else {
    mMessageWindow.setMessage(MESSAGE_ID_MEMORY_INACCESSIBLE);
  }
}

void CorruptMemory::onActivate() {
  findPad();
  SectionMgr::sInstance->mCurSection->scheduleDisconnection();
  ptr_Nwc24Manager->cancel();
}

CorruptMiiData::CorruptMiiData() : mOnButtonClickHandler(this, &CorruptMiiData::onButtonClick) {}

CorruptMiiData::~CorruptMiiData() {}

void CorruptMiiData::onInit() {
  mManipulatorManager.init(1, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(2);
  addControl(0, &mMessageWindow, 0);
  mMessageWindow.load("message_window", "MessageWindowHalf", "MessageWindowHalf");
  mMessageWindow.setMessage(MESSAGE_ID_MII_DATA_CORRUPT);
  addControl(1, &mPushButton, 0);
  mPushButton.load("message_window", "ConfirmOK", "OK", 1, false, false);
  mPushButton.setMessage(MESSAGE_ID_WII_MENU);
  mPushButton.setOnClickHandler(mOnButtonClickHandler, false);
  mPushButton.selectInitial(0);
}

void CorruptMiiData::onActivate() { findPad(); }

void CorruptMiiData::onButtonClick(PushButton& button, u32) {
  changeSectionBySceneChange(SECTION_RETURN_TO_WIIMENU_1, 0, button.getAnimationFrameSize());
}

} // namespace Pages
} // namespace UI
