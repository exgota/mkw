// The backdrop behind the menus: a tinted picture with a turning model on top of it.
// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/BackModel.hpp>

#include <ui/layout/ControlLoader.hpp>
#include <ui/section/SectionMgr.hpp>

namespace UI {
namespace Pages {

BackModel::BackModel() {}

BackModel::~BackModel() {}

void BackModel::onInit() {
  mManager.init(0, false);
  setManipulatorManager(&mManager);
  initControlGroup(2);

  addControl(0, &mBg, 0);
  {
    ControlLoader loader(&mBg);
    const char* animations[] = {"eAFLoop", "Loop", nullptr, nullptr};
    loader.load("bg", "MenuBG", "MenuBG", animations);
    mBg.mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
  }

  addControl(1, &mBackgroundModel, 0);
  mBackgroundModel.load();

  switch (SectionMgr::sInstance->mCurSection->mSectionId) {
  case SECTION_P1_WIFI_FROOM_VS_VOTING:
  case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
  case SECTION_P2_WIFI_FROOM_VS_VOTING:
  case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
    mBackgroundModel.requestModel(BACKMODEL_TROPHY);
    break;
  case SECTION_SINGLE_P_TT_CHANGE_CHARA:
  case SECTION_SINGLE_P_TT_CHANGE_COURSE:
  case SECTION_SINGLE_P_CHAN_RACE_GHOST:
  case SECTION_SINGLE_P_LB_RACE_GHOST:
  case SECTION_SINGLE_P_LIST_RACE_GHOST:
    mBackgroundModel.requestModel(BACKMODEL_STOPWATCH);
    break;
  case SECTION_SINGLE_P_VS_NEXT_RACE:
  case SECTION_P1_WIFI_VS_VOTING:
  case SECTION_P2_WIFI_VS_VOTING:
    mBackgroundModel.requestModel(BACKMODEL_FLAG);
    break;
  case SECTION_SINGLE_P_BT_NEXT_BATTLE:
  case SECTION_P1_WIFI_BATTLE_VOTING:
  case SECTION_P2_WIFI_BATTLE_VOTING:
  case SECTION_P1_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P1_WIFI_FROOM_COIN_VOTING:
  case SECTION_P2_WIFI_FROOM_BALLOON_VOTING:
  case SECTION_P2_WIFI_FROOM_COIN_VOTING:
    mBackgroundModel.requestModel(BACKMODEL_BALLOON);
    break;
  }
}

NW4R_UT_RTTI_DEF_DERIVED(BackModel, Page);

} // namespace Pages
} // namespace UI
