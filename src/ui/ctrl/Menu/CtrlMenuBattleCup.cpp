#include <ui/ctrl/Menu/CtrlMenuBattleCup.hpp>

#include <stdio.h>
#include <ui/Movie.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/page/Menu/BattleCupSelect.hpp>

//! Returns the number of local players.
extern "C" u8 GetLocalPlayerCount();
//! Returns the message with a battle cup's name.
extern "C" u32 fn_1_323350(s32 cup);
//! Returns the message with an arena's name.
extern "C" u32 getArenaBmgId(s32 courseId);
//! Returns the picture pane with a battle cup's icon.
extern "C" const char* GetBattleCupIconPaneName(s32 cup);

namespace UI {

static inline void playAnimation(LayoutUIControl& control, u32 group,
                                 u32 animation) {
  control.mAnimator.getAnimationGroupById(group).playAnimationAtFrame(animation,
                                                                      0.0f);
}

static inline s32 getAnimation(LayoutUIControl& control, u32 group) {
  return control.mAnimator.getAnimationGroupById(group).mCurAnimation;
}

NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuBattleCupSelectCup, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuBattleCupSelectStage, LayoutUIControl);

static const s32 ARENAS[2][5] = {
    {0x21, 0x20, 0x23, 0x22, 0x24},
    {0x27, 0x28, 0x29, 0x25, 0x26},
};

//! Every cup's preview movie takes one slot of this width in the texture.
static const f32 MOVIE_WIDTH = 0.47348485f;

const char* CtrlMenuBattleCupSelectCup::getTypeName() const {
  return "CtrlMenuBattleCupSelectCup";
}

const char* CtrlMenuBattleCupSelectStage::getTypeName() const {
  return "CtrlMenuBattleCupSelectStage";
}

void CtrlMenuBattleCupSelectCup::load(u32 localPlayerBitfield, bool r8) {
  mCurCupID = 0;
  ControlLoader loader(this);
  const char* variant =
      GetLocalPlayerCount() <= 2 ? "CupSelectCupNULL" : "CupSelectCupNULL_4";
  loader.load("control", "BattleCupSelectNULL", variant, nullptr);
  initControlGroup(3);
  for (s32 i = 0; i < 2; i++) {
    char name[0x14];
    snprintf(name, sizeof(name), "Button%d", i);
    addControl(i, &mCupButtons[i]);
    mCupButtons[i].load("button", "BattleCupSelectCup", name,
                        localPlayerBitfield, r8, false);
    mCupButtons[i].mButtonId = i;
    mCupButtons[i].setMessage(fn_1_323350(i));
    mCupButtons[i].setPicturePane("icon", GetBattleCupIconPaneName(i));
    mCupButtons[i].setPicturePane("icon_light_01", GetBattleCupIconPaneName(i));
    mCupButtons[i].setPicturePane("icon_light_02", GetBattleCupIconPaneName(i));
    mCupButtons[i].setOnClickHandler(mOnCupButtonClickHandler, 0);
    mCupButtons[i].setOnSelectHandler(mOnCupButtonSelectHandler);
  }
  addControl(2, &mCtrlMenuMovieLayout);
  ControlLoader movieLoader(&mCtrlMenuMovieLayout);
  const char* groups[] = {nullptr, nullptr};
  movieLoader.load("control", "CourseSelectMovie", "BattleCupMovie", groups);
  mCtrlMenuMovieLayout.load();
  Pages::BattleCupSelect::getPageById(PAGE_BATTLE_CUP_SELECT)
      ->selectButton(mCupButtons[0]);
}

void CtrlMenuBattleCupSelectCup::initSelf() {
  s32 cup =
      Pages::BattleCupSelect::getPageById(PAGE_BATTLE_CUP_SELECT)->mCurCupId;
  if (cup < 0 || 2 <= cup) {
    cup = 0;
  }
  for (s32 i = 0; i < 2; i++) {
    if (cup == mCupButtons[i].mButtonId) {
      Pages::BattleCupSelect::getPageById(PAGE_BATTLE_CUP_SELECT)
          ->selectButton(mCupButtons[i]);
      mCurCupID = mCupButtons[i].mButtonId;
      Pages::BattleCupSelect::getPageById(PAGE_BATTLE_CUP_SELECT)
          ->updateText(*this, mCupButtons[i], 0);
      mCtrlMenuMovieLayout.cropMovie("black_base", MOVIE_WIDTH * mCurCupID,
                                     MOVIE_WIDTH * (mCurCupID + 1), 0.0f, 1.0f);
    }
  }
}

void CtrlMenuBattleCupSelectCup::onCupButtonSelect(PushButton& button,
                                                   u32 hudSlotId) {
  mCurCupID = button.mButtonId;
  Pages::BattleCupSelect::getPageById(PAGE_BATTLE_CUP_SELECT)
      ->updateText(*this, button, hudSlotId);
  mCtrlMenuMovieLayout.cropMovie("black_base", MOVIE_WIDTH * mCurCupID,
                                 MOVIE_WIDTH * (mCurCupID + 1), 0.0f, 1.0f);
}

void CtrlMenuBattleCupSelectCup::onCupButtonClick(PushButton& button,
                                                  u32 hudSlotId) {
  mCurCupID = button.mButtonId;
  Pages::BattleCupSelect::getPageById(PAGE_BATTLE_CUP_SELECT)
      ->loadNextPage(*this, button, hudSlotId);
}

void CtrlMenuBattleCupSelectStage::load() {
  ControlLoader loader(this);
  const char* variant =
      GetLocalPlayerCount() <= 2 ? "CupSelectCourseNULL" : "CupSelectCourseNULL_4";
  loader.load("control", "BattleCupSelectNULL", variant, nullptr);
  initControlGroup(5);
  for (s32 i = 0; i < 5; i++) {
    char name[0x14];
    snprintf(name, sizeof(name), "Course%d", i);
    addControl(i, &mStageNames[i]);
    ControlLoader stageLoader(&mStageNames[i]);
    const char* groups[] = {
        "Loop",       "Loop",     nullptr,        "Select",
        "Free",       "FreeToSelect", "Select",   "SelectToFree",
        nullptr,      "SelectIn", "SelectIn",     "SelectStop",
        nullptr,      "OK",       "OK",           "OKStop",
        nullptr,      nullptr};
    stageLoader.load("control", "BattleCupSelectStage", name, groups);
  }
}

void CtrlMenuBattleCupSelectStage::updateStageList(s32 cupIndex) {
  for (s32 i = 0; i < 5; i++) {
    playAnimation(mStageNames[i], 0, 0);
    playAnimation(mStageNames[i], 1, 0);
    playAnimation(mStageNames[i], 2, 1);
    playAnimation(mStageNames[i], 3, 1);
    mStageNames[i].setMessage(getArenaBmgId(ARENAS[cupIndex][i]));
    mStageNames[i].setPaneVisibility("waku_null", false);
  }
}

void CtrlMenuBattleCupSelectStage::initSelf() {
  updateStageList(
      Pages::BattleCupSelect::getPageById(PAGE_BATTLE_CUP_SELECT)->mCurCupId);
  mDrawPriority = 10.0f;
}

void CtrlMenuBattleCupSelectStage::onUpdate() {
  s32 current = getSection()->mMoviePlayer->getCurTextureIdx();
  if (Pages::BattleCupSelect::getPageById(PAGE_BATTLE_CUP_SELECT)
              ->getMovieDuration() <= 0 ||
      current < 0 || 5 <= current) {
    for (s32 i = 0; i < 5; i++) {
      playAnimation(mStageNames[i], 1, 0);
    }
    return;
  }
  UIAnimator& animator = mStageNames[current].mAnimator;
  if (animator.getAnimationGroupById(1).mCurAnimation == 0) {
    animator.getAnimationGroupById(1).playAnimationAtFrame(1, 0.0f);
    for (s32 i = 0; i < 5; i++) {
      if (i != current &&
          (getAnimation(mStageNames[i], 1) == 2 ||
           getAnimation(mStageNames[i], 1) == 1)) {
        playAnimation(mStageNames[i], 1, 3);
      }
    }
  }
}

} // namespace UI
