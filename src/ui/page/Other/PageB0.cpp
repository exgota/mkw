// Stands in front of the competition page: leaves the online session if there is one and asks the
// server about an open competition first.

#include <ui/page/Other/PageB0.hpp>

#include <net/NetManager.hpp>
#include <system/Nwc24Manager.hpp>
#include <ui/page/Other/ActionLess.hpp>
#include <ui/section/RKSYSRequester.hpp>
#include <ui/section/SectionMgr.hpp>

namespace UI {

enum {
  MESSAGE_ID_WAITING = 0x1997,
  MESSAGE_ID_ERROR = 0x1998,
  MESSAGE_ID_NO_COMPETITION = 0x199c,
  MESSAGE_ID_DISCONNECT_YES = 0x17e9,
  MESSAGE_ID_DISCONNECT_QUESTION = 0x17ea,
};

enum { SOUND_ID_COMPETITION_FOUND = 0x50 };

namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(PageB0, Page);

static inline AutoEnding* getWaitingPage() {
  return castPage<AutoEnding>(SectionMgr::sInstance->mCurSection->mPages[PAGE_AUTO_ENDING]);
}

static inline MessageBox* getMessageBox() {
  return castPage<MessageBox>(SectionMgr::sInstance->mCurSection->mPages[PAGE_MESSAGEBOX]);
}

static inline Approve* getApprove() {
  return castPage<Approve>(SectionMgr::sInstance->mCurSection->mPages[PAGE_APPROVE]);
}

PageB0::PageB0()
    : mOnErrorClose(this, &PageB0::onErrorClose),
      mOnDisconnectDecline(this, &PageB0::onDisconnectDecline) {}

PageB0::~PageB0() {}

void PageB0::onInit() {
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(0);
  setTransitionSound(0, 0);
}

inline void PageB0::openWaiting() {
  AutoEnding* page =
      castPage<AutoEnding>(SectionMgr::sInstance->mCurSection->mPages[PAGE_AUTO_ENDING]);
  page->resetText();
  page->setMessageWindowText(MESSAGE_ID_WAITING);
  addPageLayer(PAGE_AUTO_ENDING, 0);
  mStep = STEP_DOWNLOADING;
}

inline void PageB0::openDisconnectQuestion() {
  Approve* page = getApprove();
  page->reset();
  page->setMessageWindowMessage(MESSAGE_ID_DISCONNECT_QUESTION);
  page->setApproveButtonMessage(MESSAGE_ID_DISCONNECT_YES);
  page->mOnDisapproveHandler = &mOnDisconnectDecline;
  addPageLayer(PAGE_APPROVE, 0);
  mStep = STEP_CONFIRM_DISCONNECT;
}

inline void PageB0::chooseNextPage() {
  ::System::CompetitionWrapper competition;
  ::System::ptr_Nwc24Manager->getCompetition(&competition);
  if (competition.competitionUnavailable) {
    MessageBox* messageBox = getMessageBox();
    messageBox->reset();
    messageBox->setMessageWindowText(MESSAGE_ID_NO_COMPETITION);
    messageBox->mNextPageId = PAGE_COMPETITION_GHOST_SCATTER_PLOT;
    mNextPageId = PAGE_MESSAGEBOX;
  } else {
    mNextPageId = PAGE_COMPETITION_GHOST_SCATTER_PLOT;
  }
}

void PageB0::onActivate() {
  mNextPageId = PAGE_NONE;
  if (::System::ptr_Nwc24Manager->hasOpenCompetition()) {
    if (Net::NetManager::spInstance->isConnectionStateIdleOrInMM()) {
      requestCompetition();
    } else {
      openDisconnectQuestion();
    }
  } else {
    chooseNextPage();
    mStep = STEP_DONE;
  }
}

void PageB0::beforeEntranceAnimations() { endState(); }

void PageB0::afterEntranceAnimations() {
  if (mStep == STEP_DONE) {
    endStateAnimated(0, 0.0f);
  }
}

void PageB0::beforeExitAnimations() { endExitState(); }

void PageB0::afterControlUpdate() {
  if (mStep != STEP_DOWNLOADING) {
    return;
  }
  if (::System::ptr_Nwc24Manager->getJobState() == ::System::Nwc24Manager::JOB_STATE_RUNNING) {
    return;
  }
  switch (::System::ptr_Nwc24Manager->getJobResult()) {
  case ::System::Nwc24Manager::JOB_RESULT_SUCCESS:
    SectionMgr::sInstance->mRksysRequester->notifyNewLicenseContent();
    mStep = STEP_DOWNLOADED;
    break;
  case ::System::Nwc24Manager::JOB_RESULT_NOT_FOUND: {
    u32 competitionId;
    if (::System::ptr_Nwc24Manager->findNextCompetition(&competitionId)) {
      SectionMgr::sInstance->mRksysRequester->notifyNewLicenseContent();
      mStep = STEP_DOWNLOADED;
    } else {
      mStep = STEP_FAILED;
    }
    break;
  }
  case 4:
    mStep = STEP_FAILED;
    break;
  case 5:
    mStep = STEP_FAILED;
    break;
  default:
    mStep = STEP_FAILED;
    break;
  }
  getWaitingPage()->requestEnd();
}

void PageB0::onResume() {
  switch (mStep) {
  case STEP_CONFIRM_DISCONNECT:
    switch (getApprove()->mResult) {
    case Approve::RESULT_APPROVED:
      addPageLayer(PAGE_WFC_CONNECT, 0);
      mStep = STEP_DISCONNECTING;
      break;
    case Approve::RESULT_DECLINED:
      endStateAnimated(1, 0.0f);
      break;
    }
    break;
  case STEP_DISCONNECTING:
    if (Net::NetManager::spInstance->isConnectionStateIdleOrInMM()) {
      if (::System::ptr_Nwc24Manager->requestCompetition(mRequestResult)) {
        AutoEnding* page = 
            castPage<AutoEnding>(SectionMgr::sInstance->mCurSection->mPages[PAGE_AUTO_ENDING]);
        page->resetText();
        page->setMessageWindowText(MESSAGE_ID_WAITING);
        addPageLayer(PAGE_AUTO_ENDING, 0);
        mStep = STEP_DOWNLOADING;
      } else {
        openError();
      }
    }
    break;
  case STEP_DOWNLOADED:
    chooseNextPage();
    endStateAnimated(0, 0.0f);
    playSound(SOUND_ID_COMPETITION_FOUND, -1);
    break;
  case STEP_FAILED:
    openError();
    break;
  }
}

void PageB0::requestCompetition() {
  if (::System::ptr_Nwc24Manager->requestCompetition(mRequestResult)) {
    openWaiting();
  } else {
    openError();
  }
}

void PageB0::openError() {
  MessageBox* messageBox = getMessageBox();
  messageBox->reset();
  Text::Info info;
  info.mIntToPass[0] = ::System::ptr_Nwc24Manager->getErrorCode();
  messageBox->setMessageWindowText(MESSAGE_ID_ERROR, &info);
  messageBox->mOnCloseHandler = &mOnErrorClose;
  addPageLayer(PAGE_MESSAGEBOX, 0);
  mStep = STEP_SHOW_ERROR;
}

void PageB0::onErrorClose(Click& messageBox) {
  changeSectionBySceneChange(SECTION_CHANNEL_FROM_CHECK_RANKINGS, 0, 0.0f);
}

void PageB0::onDisconnectDecline(Approve& approve, f32 delay) {
  SectionMgr::sInstance->setNextSection(SECTION_CHANNEL_FROM_CHECK_RANKINGS, 1);
  SectionMgr::sInstance->requestSceneChange((s32)delay, 0xff);
}

PageId PageB0::getNextPage() const { return mNextPageId; }

} // namespace Pages
} // namespace UI
