// The notices at the start of the game: the ESRB screen and the page that suggests the 60 Hz mode.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/Notices.hpp>
#include <ui/page/Other/Suggest60Hz.hpp>

#include <ui/layout/ControlLoader.hpp>
#include <ui/section/SectionMgr.hpp>

namespace UI {
namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(ESRBNotice, Page);

ESRBNotice::ESRBNotice() {}

ESRBNotice::~ESRBNotice() {}

void ESRBNotice::onInit() {
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(1);
  addControl(0, &mEsrbNoticeControl, 0);
  ControlLoader loader(&mEsrbNoticeControl);
  loader.load("esrb", "ESRB", "ESRB", nullptr);
}

void ESRBNotice::afterControlUpdate() {
  if (getState() == STATE_ACTIVE && SectionMgr::sInstance->mFadeSceneAction == 0 &&
      mDuration > 90) {
    SectionMgr::sInstance->setNextSection(SectionMgr::sInstance->mBootSectionId, 0);
    SectionMgr::sInstance->requestSceneChange(0, 0xff);
  }
}

NW4R_UT_RTTI_DEF_DERIVED(Suggest60Hz, Page);

Suggest60Hz::Suggest60Hz() {}

Suggest60Hz::~Suggest60Hz() {}

void Suggest60Hz::onInit() {
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(1);
  addControl(0, &mHzSuggestion, 0);
  ControlLoader loader(&mHzSuggestion);
  loader.load("pal60", "PAL60", "PAL60", nullptr);
}

void Suggest60Hz::onActivate() {
  mHasAController = false;
  SectionMgr::sInstance->pad.resetAllPads();
  SectionMgr::sInstance->pad.requestPad(0);
}

void Suggest60Hz::afterControlUpdate() {
  if (!mHasAController) {
    mHasAController = SectionMgr::sInstance->pad.hasAController(0);
  }
  if (SectionMgr::sInstance->mFadeSceneAction == 0 && mHasAController) {
    switch (SectionMgr::sInstance->mCurSection->mSectionId) {
    case SECTION_RECOMMEND_60HZ_1:
      SectionMgr::sInstance->setNextSection(SECTION_CREATE_NEW_SAVE, 0);
      break;
    case SECTION_RECOMMEND_60HZ_2:
      SectionMgr::sInstance->setNextSection(SECTION_GAME_CANNOT_BE_SAVED, 0);
      break;
    }
    SectionMgr::sInstance->requestSceneChange(0, 0xff);
  }
}

} // namespace Pages
} // namespace UI
