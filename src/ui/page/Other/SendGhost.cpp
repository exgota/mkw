// The page that sends a ghost to a friend as a challenge.

#include <ui/page/Other/SendGhost.hpp>

#include <string.h>

#include <system/Nwc24Manager.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/page/Other/ActionLess.hpp>
#include <ui/page/Other/GhostManager.hpp>
#include <ui/section/SectionMgr.hpp>

using System::Nwc24Manager;
using System::ptr_Nwc24Manager;
using System::SaveDataManager;

namespace UI {

enum {
  MESSAGE_ID_NO_FREE_BLOCKS = 0x815,
  MESSAGE_ID_SENT = 0x151c,
  MESSAGE_ID_SENT_MANY = 0x151d,
  MESSAGE_ID_NO_GHOST = 0x151e,
  MESSAGE_ID_TITLE = 0x189c,
  MESSAGE_ID_SENDING = 0x18a1,
  MESSAGE_ID_FAILURE_1 = 0x18a6,
  MESSAGE_ID_FAILURE_2 = 0x18a7,
  MESSAGE_ID_FAILURE_3 = 0x18a8,
  MESSAGE_ID_FAILURE_4 = 0x18a9,
  MESSAGE_ID_FAILURE_5 = 0x18aa,
  MESSAGE_ID_FAILURE_6 = 0x18ab,
  MESSAGE_ID_FAILURE_8 = 0x18ad,
};

namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(SendGhost, Page);

static inline AutoEnding* getWaitingPage() {
  return castPage<AutoEnding>(SectionMgr::sInstance->mCurSection->mPages[PAGE_AUTO_ENDING]);
}

static inline MessageBox* getMessagePage() {
  return castPage<MessageBox>(SectionMgr::sInstance->mCurSection->mPages[PAGE_MESSAGEBOX]);
}

static inline GhostManager* getGhostManager() {
  return castPage<GhostManager>(SectionMgr::sInstance->mCurSection->mPages[PAGE_GHOST_MANAGER]);
}

SendGhost::SendGhost() : mOnMessageCloseHandler(this, &SendGhost::onMessageClose) {}

SendGhost::~SendGhost() {}

void SendGhost::onInit() {
  SectionMgr::sInstance->mCurSection->createFriendList();
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(0);
  mMiis.init(1, 0, nullptr);
}

void SendGhost::onActivate() {
  AutoEnding* page = getWaitingPage();
  page->resetText();
  page->setTitleText(MESSAGE_ID_TITLE);
  page->setMessageWindowText(MESSAGE_ID_SENDING);
  addPageLayer(PAGE_AUTO_ENDING, 0);

  mState = SEND_STATE_LOAD;
  mGhostType = SectionMgr::sInstance->mSectionParams->mGhostType;
  u32 friendIdx = mGhostType - GHOST_FRIEND_FIRST;
  memcpy(&mFriendCode,
         &SectionMgr::sInstance->mCurSection->mFriendList->getFriend(friendIdx)->mData.mFriendCode,
         sizeof(mFriendCode));
  RFLStoreData mii =
      *(const RFLStoreData*)&SectionMgr::sInstance->mCurSection->mFriendList->getFriend(friendIdx)
           ->mData.mMii;
  mMiis.loadMii(0, &mii);
}

void SendGhost::beforeEntranceAnimations() { endState(); }

void SendGhost::beforeExitAnimations() { endExitState(); }

void SendGhost::afterControlUpdate() {
  if (getState() != STATE_ACTIVE) {
    return;
  }
  switch (mState) {
  case SEND_STATE_LOAD: {
    GhostManager* ghostManager = getGhostManager();
    if (ghostManager->mState == GhostManager::STATE_IDLE) {
      SectionMgr::sInstance->mSectionParams->mGhostType = GHOST_BEST_TIME;
      SectionMgr::sInstance->mSectionParams->mLicenseId =
          SaveDataManager::spInstance->getCurrentLicenseId();
      ghostManager->mList.fillWithDownloadedGhosts();
      ghostManager->prepareLoadState(false);
      mState = SEND_STATE_START;
    }
    break;
  }
  case SEND_STATE_START: {
    GhostManager* ghostManager = castPage<GhostManager>(
        SectionMgr::sInstance->mCurSection->mPages[PAGE_GHOST_MANAGER]);
    if (ghostManager->mState == GhostManager::STATE_IDLE) {
      if (SaveDataManager::spInstance->hasRawGhostFile()) {
        if (ptr_Nwc24Manager->sendGhost(&mFriendCode,
                                        SaveDataManager::spInstance->getRawGhostFile())) {
          mState = SEND_STATE_SEND;
        } else {
          castPage<AutoEnding>(
          SectionMgr::sInstance->mCurSection->mPages[PAGE_AUTO_ENDING])->requestEnd();
          mState = SEND_STATE_FAILED;
        }
      } else {
        castPage<AutoEnding>(
          SectionMgr::sInstance->mCurSection->mPages[PAGE_AUTO_ENDING])->requestEnd();
        mState = SEND_STATE_NO_GHOST;
      }
    }
    break;
  }
  case SEND_STATE_SEND:
    if (ptr_Nwc24Manager->getJobState() == Nwc24Manager::JOB_STATE_RUNNING) {
      break;
    }
    switch (ptr_Nwc24Manager->getJobResult()) {
    case Nwc24Manager::JOB_RESULT_SUCCESS: {
      GhostManager* ghostManager = castPage<GhostManager>(
        SectionMgr::sInstance->mCurSection->mPages[PAGE_GHOST_MANAGER]);
      s32 idx = -1;
      for (s32 i = 0; i < ghostManager->mList.getCount(); i++) {
        const GhostData* ghost = ghostManager->mList.getGhostData(i);
        if (ghost->isValid() && mGhostType == ghost->getType() &&
            (CourseId)ghost->getCourseId() == SectionMgr::getSectionParams()->mCourseId) {
          idx = i;
          break;
        }
      }
      ghostManager->mList.eraseEntry(idx);
      SaveDataManager::spInstance->getCurrentLicense()->addSentChallenge();
      SectionMgr::sInstance->mRksysRequester->notifyNewLicenseContent();
      mState = SEND_STATE_ERASE;
      break;
    }
    case Nwc24Manager::JOB_RESULT_FAILED:
      castPage<AutoEnding>(
          SectionMgr::sInstance->mCurSection->mPages[PAGE_AUTO_ENDING])->requestEnd();
      mState = SEND_STATE_FAILED;
      break;
    }
    break;
  case SEND_STATE_ERASE:
    if (castPage<GhostManager>(
        SectionMgr::sInstance->mCurSection->mPages[PAGE_GHOST_MANAGER])->mState == GhostManager::STATE_IDLE) {
      castPage<AutoEnding>(
          SectionMgr::sInstance->mCurSection->mPages[PAGE_AUTO_ENDING])->requestEnd();
    }
    break;
  }
}

void SendGhost::onResume() {
  switch (mState) {
  case SEND_STATE_ERASE: {
    MessageBox* page = getMessagePage();
    page->reset();
    page->setTitleText(MESSAGE_ID_TITLE);
    s32 sentCount = ptr_Nwc24Manager->getSentGhostCount();
    Text::Info info;
    info.mMiis[0] = mMiis.getMii(0);
    if (sentCount < 5) {
      info.mIntToPass[0] = sentCount;
      page->setMessageWindowText(MESSAGE_ID_SENT, &info);
    } else {
      page->setMessageWindowText(MESSAGE_ID_SENT_MANY, &info);
    }
    page->mOnCloseHandler = &mOnMessageCloseHandler;
    addPageLayer(PAGE_MESSAGEBOX, 0);
    mState = SEND_STATE_SHOW_SUCCESS;
    break;
  }
  case SEND_STATE_NO_GHOST: {
    MessageBox* page = getMessagePage();
    page->reset();
    page->setTitleText(MESSAGE_ID_TITLE);
    page->setMessageWindowText(MESSAGE_ID_NO_GHOST);
    page->mOnCloseHandler = &mOnMessageCloseHandler;
    addPageLayer(PAGE_MESSAGEBOX, 0);
    mState = SEND_STATE_SHOW_NO_GHOST;
    break;
  }
  case SEND_STATE_FAILED: {
    MessageBox* page = getMessagePage();
    page->reset();
    u32 messageId = 0;
    switch (ptr_Nwc24Manager->getFailure()) {
    case 1:
      messageId = MESSAGE_ID_FAILURE_1;
      break;
    case 2:
      messageId = MESSAGE_ID_FAILURE_2;
      break;
    case 3:
      messageId = MESSAGE_ID_FAILURE_3;
      break;
    case 4:
      messageId = MESSAGE_ID_FAILURE_4;
      break;
    case 5:
      messageId = MESSAGE_ID_FAILURE_5;
      break;
    case 6:
      messageId = MESSAGE_ID_FAILURE_6;
      break;
    case 8:
      messageId = MESSAGE_ID_FAILURE_8;
      break;
    case 9:
      messageId = MESSAGE_ID_NO_FREE_BLOCKS;
      break;
    case Nwc24Manager::FAILURE_SYSTEM_MEMORY:
      SectionMgr::sInstance->mRksysRequester->showMemoryError();
      endStateAnimated(ANIM_NONE, 0.0f);
      return;
    }
    Text::Info info;
    info.mIntToPass[0] = ptr_Nwc24Manager->getShownErrorCode();
    page->setTitleText(MESSAGE_ID_TITLE);
    page->setMessageWindowText(messageId, &info);
    page->mOnCloseHandler = &mOnMessageCloseHandler;
    addPageLayer(PAGE_MESSAGEBOX, 0);
    mState = SEND_STATE_SHOW_ERROR;
    break;
  }
  case SEND_STATE_SHOW_SUCCESS:
  case SEND_STATE_SHOW_NO_GHOST:
  case SEND_STATE_SHOW_ERROR:
    endStateAnimated(ANIM_NONE, 0.0f);
    break;
  }
}

void SendGhost::onMessageClose(Click& page) {
  switch (mState) {
  case SEND_STATE_SHOW_SUCCESS:
    SectionMgr::sInstance->mSectionParams->mRankingCourseId =
        SectionMgr::sInstance->mSectionParams->mCourseId;
    SectionMgr::sInstance->mSectionParams->mRankingArea = 0;
    SectionMgr::sInstance->setNextSection(SECTION_TIME_TRIAL_LEADERBOARDS, 0);
    SectionMgr::sInstance->requestSceneChange(0, 0xff);
    break;
  case SEND_STATE_SHOW_NO_GHOST:
  case SEND_STATE_SHOW_ERROR:
    SectionMgr::sInstance->setNextSection(SECTION_MAIN_MENU_FROM_MENU, 0);
    SectionMgr::sInstance->requestSceneChange(0, 0xff);
    break;
  }
}

} // namespace Pages
} // namespace UI
