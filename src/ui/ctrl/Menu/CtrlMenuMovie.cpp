#include <ui/ctrl/Menu/CtrlMenuMovie.hpp>

#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/page/Other/SELECTStageMgr.hpp>

//! Returns whether the section belongs to online play.
extern "C" BOOL IsOnlineSection(UI::SectionId sectionId);

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuMovieButton, PushButton);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuSingleTopMovieButton, PushButton);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuMovieLayout, LayoutUIControl);

//! The engine class of mirror mode, after 50cc, 100cc and 150cc.
static const s32 ENGINE_CLASS_MIRROR = 3;

static const char* sPaneNames[] = {"black_base"};
static const char* sSingleTopPaneNames[] = {"black_base", "black_base_00",
                                            "black_base_01", "black_base_02"};

void CtrlMenuMovieHandler::toggle(bool hide, u32 delay) {
  if (mIsHidden && !hide) {
    mIsHidden = hide;
    mDelay = 0x7fffffff;
  } else if (!mIsHidden && hide) {
    mIsHidden = hide;
    mDelay = delay + mParentPage->mDuration;
  }
}

BOOL CtrlMenuMovieHandler::isMirror() {
  if (IsOnlineSection(getSectionId()) &&
      getSection()->mPages[PAGE_SELECT_STAGE_MGR] != nullptr) {
    switch (getSectionId()) {
    case SECTION_P1_WIFI_FROOM_VS_VOTING:
    case SECTION_P1_WIFI_FROOM_TEAMVS_VOTING:
    case SECTION_P2_WIFI_FROOM_VS_VOTING:
    case SECTION_P2_WIFI_FROOM_TEAMVS_VOTING:
    case SECTION_P1_WIFI_VS_VOTING:
    case SECTION_P2_WIFI_VS_VOTING:
      return dynamicCast<Pages::SELECTStageMgr>(
                 getSection()->mPages[PAGE_SELECT_STAGE_MGR])
                 ->getEngineClass() == ENGINE_CLASS_MIRROR;
    }
    return FALSE;
  }
  if (!IsOnlineSection(getSectionId())) {
    return getRaceConfig()->mMenuScenario.mSettings.mModeFlags &
           System::RaceConfig::Settings::MODE_FLAG_MIRROR;
  }
  return FALSE;
}

const char** CtrlMenuMovieButton::getPaneNames() const { return sPaneNames; }

const char** CtrlMenuMovieLayout::getPaneNames() const { return sPaneNames; }

const char** CtrlMenuSingleTopMovieButton::getPaneNames() const {
  return sSingleTopPaneNames;
}

const char* CtrlMenuMovieButton::getTypeName() const { return "CtrlMenuMovieButton"; }

void CtrlMenuMovieButton::onLoad() {
  mPanes = new nw4r::lyt::Pane*[getMovieCount()];
  mScales = new nw4r::math::VEC2[getMovieCount()];
  for (s32 i = 0; i < getMovieCount(); i++) {
    const char* name = getPaneNames()[i];
    mPanes[i] = mLayout.getPaneByName(name);
    mScales[i] = mPanes[i]->mScale;
  }
  mParentPage = dynamicCast<Pages::Menu>(mParentGroup->getPage());
  mParentPage->mMovies[mParentPage->mCurMovieCount++] = this;
}

void CtrlMenuMovieButton::initSelf() {
  if (mParentGroup->getPage()->getState() <= STATE_DEACTIVATED) {
    return;
  }
  for (s32 i = 0; i < getMovieCount(); i++) {
    nw4r::math::VEC2 scale = mScales[i];
    if (isMirror()) {
      scale.x = -scale.x;
    }
    mPanes[i]->SetScale(scale);
    mPanes[i]->SetAlpha(1);
  }
}

void CtrlMenuMovieButton::onUpdate() {
  if (CtrlMenuMovieHandler::mIsHidden) {
    s32 alpha = (mParentPage->mDuration - mDelay) * 7;
    if (alpha > 0xff) {
      alpha = 0xff;
    }
    if (alpha < 1) {
      alpha = 1;
    }
    for (s32 i = 0; i < getMovieCount(); i++) {
      mPanes[i]->SetAlpha(alpha);
    }
  } else {
    for (s32 i = 0; i < getMovieCount(); i++) {
      mPanes[i]->SetAlpha(1);
    }
  }
}

const char* CtrlMenuSingleTopMovieButton::getTypeName() const { return "CtrlMenuSingleTopMovieButton"; }

void CtrlMenuSingleTopMovieButton::onLoad() {
  mPanes = new nw4r::lyt::Pane*[getMovieCount()];
  mScales = new nw4r::math::VEC2[getMovieCount()];
  for (s32 i = 0; i < getMovieCount(); i++) {
    const char* name = getPaneNames()[i];
    mPanes[i] = mLayout.getPaneByName(name);
    mScales[i] = mPanes[i]->mScale;
  }
  mParentPage = dynamicCast<Pages::Menu>(mParentGroup->getPage());
  mParentPage->mMovies[mParentPage->mCurMovieCount++] = this;
}

u8 CtrlMenuSingleTopMovieButton::getMovieCount() const { return 4; }

void CtrlMenuSingleTopMovieButton::initSelf() {
  if (mParentGroup->getPage()->getState() <= STATE_DEACTIVATED) {
    return;
  }
  for (s32 i = 0; i < getMovieCount(); i++) {
    nw4r::math::VEC2 scale = mScales[i];
    if (isMirror()) {
      scale.x = -scale.x;
    }
    mPanes[i]->SetScale(scale);
    mPanes[i]->SetAlpha(1);
  }
}

void CtrlMenuSingleTopMovieButton::onUpdate() {
  if (CtrlMenuMovieHandler::mIsHidden) {
    s32 alpha = (mParentPage->mDuration - mDelay) * 7;
    if (alpha > 0xff) {
      alpha = 0xff;
    }
    if (alpha < 1) {
      alpha = 1;
    }
    for (s32 i = 0; i < getMovieCount(); i++) {
      mPanes[i]->SetAlpha(alpha);
    }
  } else {
    for (s32 i = 0; i < getMovieCount(); i++) {
      mPanes[i]->SetAlpha(1);
    }
  }
}

const char* CtrlMenuMovieLayout::getTypeName() const { return "CtrlMenuMovieLayout"; }

void CtrlMenuMovieLayout::load() {
  mPanes = new nw4r::lyt::Pane*[getMovieCount()];
  mScales = new nw4r::math::VEC2[getMovieCount()];
  for (s32 i = 0; i < getMovieCount(); i++) {
    const char* name = getPaneNames()[i];
    mPanes[i] = mLayout.getPaneByName(name);
    mScales[i] = mPanes[i]->mScale;
  }
  mParentPage = dynamicCast<Pages::Menu>(mParentGroup->getPage());
  mParentPage->mMovies[mParentPage->mCurMovieCount++] = this;
}

u8 CtrlMenuMovieLayout::getMovieCount() const { return 1; }

void CtrlMenuMovieLayout::initSelf() {
  if (mParentGroup->getPage()->getState() <= STATE_DEACTIVATED) {
    return;
  }
  for (s32 i = 0; i < getMovieCount(); i++) {
    nw4r::math::VEC2 scale = mScales[i];
    if (isMirror()) {
      scale.x = -scale.x;
    }
    mPanes[i]->SetScale(scale);
    mPanes[i]->SetAlpha(1);
  }
}

void CtrlMenuMovieLayout::onUpdate() {
  if (CtrlMenuMovieHandler::mIsHidden) {
    s32 alpha = (mParentPage->mDuration - mDelay) * 7;
    if (alpha > 0xff) {
      alpha = 0xff;
    }
    if (alpha < 1) {
      alpha = 1;
    }
    for (s32 i = 0; i < getMovieCount(); i++) {
      mPanes[i]->SetAlpha(alpha);
    }
  } else {
    for (s32 i = 0; i < getMovieCount(); i++) {
      mPanes[i]->SetAlpha(1);
    }
  }
}

} // namespace UI
