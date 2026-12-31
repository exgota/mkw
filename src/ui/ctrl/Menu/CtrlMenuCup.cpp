#include <ui/ctrl/Menu/CtrlMenuCup.hpp>

#include <stdio.h>
#include <ui/Movie.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/page/Menu/CupSelect.hpp>

//! Returns the number of local players.
extern "C" u8 GetLocalPlayerCount();
//! Returns the message with a cup's name.
extern "C" u32 GetCupNameMsgId(s32 cup);
//! Returns the message with a track's name.
extern "C" u32 getTrackBmgId(s32 courseId);
//! Returns the picture pane with a cup's icon.
extern "C" const char* GetCupIconPaneName(s32 cup);
//! Returns whether the current license has unlocked a cup.
extern "C" BOOL IsCupUnlocked(s32 cup, s32 engineClass, BOOL isMirror, s32 r6);

namespace UI {

static inline void playAnimation(LayoutUIControl& control, u32 group,
                                 u32 animation) {
  control.mAnimator.getAnimationGroupById(group).playAnimationAtFrame(animation,
                                                                      0.0f);
}

static inline s32 getAnimation(LayoutUIControl& control, u32 group) {
  return control.mAnimator.getAnimationGroupById(group).mCurAnimation;
}

NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuCupSelectCup, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuCupSelectCourse, LayoutUIControl);

static const s32 COURSES[8][4] = {
    {0x08, 0x01, 0x02, 0x04}, {0x00, 0x05, 0x06, 0x07},
    {0x09, 0x0f, 0x0b, 0x03}, {0x0e, 0x0a, 0x0c, 0x0d},
    {0x10, 0x14, 0x19, 0x1a}, {0x1b, 0x1f, 0x17, 0x12},
    {0x15, 0x1e, 0x1d, 0x11}, {0x18, 0x16, 0x13, 0x1c},
};

//! The preview movies of all cups share one texture, four in a row.
static const s32 MOVIES_PER_ROW = 4;
static const f32 MOVIE_WIDTH = 0.24456522f;
static const f32 MOVIE_HEIGHT = 0.5f;

static inline s32 getSelectedCup() {
  return Pages::CupSelect::getPageById(PAGE_CUP_SELECT)->mClickedCupId;
}

static inline BOOL isInSection(SectionId sectionId) {
  return getSectionId() == sectionId;
}

static inline const System::RaceConfig::Settings& getMenuSettings() {
  return getRaceConfig()->mMenuScenario.mSettings;
}

const char* CtrlMenuCupSelectCup::getTypeName() const {
  return "CtrlMenuCupSelectCup";
}

const char* CtrlMenuCupSelectCourse::getTypeName() const {
  return "CtrlMenuCupSelectCourse";
}

void CtrlMenuCupSelectCup::load(u32 localPlayerBitfield, bool r8) {
  mCurCupID = 0;
  ControlLoader loader(this);
  const char* variant =
      GetLocalPlayerCount() <= 2 ? "CupSelectCupNULL" : "CupSelectCupNULL_4";
  loader.load("control", "CupSelectNULL", variant, nullptr);
  initControlGroup(9);
  for (s32 i = 0; i < 8; i++) {
    char name[0x14];
    snprintf(name, sizeof(name), "Button%d", i);
    addControl(i, &mCupButtons[i]);
    mCupButtons[i].load("button", "CupSelectCup", name, localPlayerBitfield, r8,
                        false);
    mCupButtons[i].mButtonId = i;
    mCupButtons[i].setMessage(GetCupNameMsgId(i));
    mCupButtons[i].setOnClickHandler(mOnCupButtonClickHandler, 0);
    mCupButtons[i].setOnSelectHandler(mOnCupButtonSelectHandler);
    mCupButtons[i].setPicturePane("icon", GetCupIconPaneName(i));
    mCupButtons[i].setPicturePane("icon_light_01", GetCupIconPaneName(i));
    mCupButtons[i].setPicturePane("icon_light_02", GetCupIconPaneName(i));
  }
  addControl(8, &mCtrlMenuMovieLayout);
  ControlLoader movieLoader(&mCtrlMenuMovieLayout);
  const char* groups[] = {nullptr, nullptr};
  movieLoader.load("control", "CourseSelectMovie", "RaceCupMovie", groups);
  mCtrlMenuMovieLayout.mDrawPriority = -10.0f;
  mCtrlMenuMovieLayout.load();
  Pages::CupSelect::getPageById(PAGE_CUP_SELECT)->selectButton(mCupButtons[0]);
}

void CtrlMenuCupSelectCup::initSelf() {
  for (s32 i = 0; i < 8; i++) {
    BOOL isUnlocked = isCupUnlocked(i);
    mCupButtons[i].mButtonId = isUnlocked ? i : -1;
    PushButton* button = &mCupButtons[i];
    s32 icon = i;
    if (isUnlocked) {
      button->setMessage(GetCupNameMsgId(i));
      button->setOnClickHandler(mOnCupButtonClickHandler, 0);
      button->setOnSelectHandler(mOnCupButtonSelectHandler);
      Pages::Menu* page = dynamicCast<Pages::Menu>(mParentGroup->getPage());
      button->setPlayerBitfield(page->getActivePlayerBitfield());
    } else {
      button->resetMsg();
      icon = -1;
      button->setPlayerBitfield(0);
    }
    button->setPicturePane("icon", GetCupIconPaneName(icon));
    button->setPicturePane("icon_light_01", GetCupIconPaneName(icon));
    button->setPicturePane("icon_light_02", GetCupIconPaneName(icon));
  }
  s32 cup = getSelectedCup();
  for (s32 i = 0; i < 8; i++) {
    if (cup == mCupButtons[i].mButtonId) {
      Pages::CupSelect::getPageById(PAGE_CUP_SELECT)
          ->selectButton(mCupButtons[i]);
      onCupButtonSelect(mCupButtons[i], 0);
    }
  }
}

void CtrlMenuCupSelectCup::onCupButtonSelect(PushButton& button,
                                             u32 hudSlotId) {
  mCurCupID = button.mButtonId;
  Pages::CupSelect::getPageById(PAGE_CUP_SELECT)
      ->updateText(*this, button, hudSlotId);
  s32 row = mCurCupID / MOVIES_PER_ROW;
  s32 column = mCurCupID % MOVIES_PER_ROW;
  mCtrlMenuMovieLayout.cropMovie(
      "black_base", MOVIE_WIDTH * column, MOVIE_WIDTH * (column + 1),
      MOVIE_HEIGHT * row, MOVIE_HEIGHT * (row + 1));
}

void CtrlMenuCupSelectCup::onCupButtonClick(PushButton& button, u32 hudSlotId) {
  mCurCupID = button.mButtonId;
  Pages::CupSelect::getPageById(PAGE_CUP_SELECT)
      ->loadNextPage(*this, button, hudSlotId);
}

BOOL CtrlMenuCupSelectCup::isCupUnlocked(s32 cup) {
  if ((isInSection(SECTION_SINGLE_P_FROM_MENU) ||
       isInSection(SECTION_SINGLE_P_TT_CHANGE_CHARA) ||
       isInSection(SECTION_SINGLE_P_TT_CHANGE_COURSE)) &&
      getMenuSettings().mGameMode ==
          System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX) {
    return IsCupUnlocked(cup, getMenuSettings().mEngineClass,
                      getMenuSettings().mModeFlags & 1, 0);
  }
  return IsCupUnlocked(cup, 0, FALSE, 0) || IsCupUnlocked(cup, 1, FALSE, 0) ||
      IsCupUnlocked(cup, 2, FALSE, 0) || IsCupUnlocked(cup, 2, TRUE, 0);
}

void CtrlMenuCupSelectCourse::load() {
  ControlLoader loader(this);
  const char* variant =
      GetLocalPlayerCount() <= 2 ? "CupSelectCourseNULL" : "CupSelectCourseNULL_4";
  loader.load("control", "CupSelectNULL", variant, nullptr);
  initControlGroup(4);
  for (s32 i = 0; i < 4; i++) {
    char name[0x14];
    snprintf(name, sizeof(name), "Course%d", i);
    addControl(i, &mTrackNames[i]);
    ControlLoader trackLoader(&mTrackNames[i]);
    const char* groups[] = {
        "Loop",       "Loop",     nullptr,        "Select",
        "Free",       "FreeToSelect", "Select",   "SelectToFree",
        nullptr,      "SelectIn", "SelectIn",     "SelectStop",
        nullptr,      "OK",       "OK",           "OKStop",
        nullptr,      nullptr};
    trackLoader.load("control", "CupSelectCourse", name, groups);
  }
}

void CtrlMenuCupSelectCourse::updateTrackList(s32 cupIndex) {
  for (s32 i = 0; i < 4; i++) {
    playAnimation(mTrackNames[i], 0, 0);
    playAnimation(mTrackNames[i], 1, 0);
    playAnimation(mTrackNames[i], 2, 1);
    playAnimation(mTrackNames[i], 3, 1);
    mTrackNames[i].setMessage(getTrackBmgId(COURSES[cupIndex][i]));
    mTrackNames[i].setPaneVisibility("waku_null", false);
  }
}

void CtrlMenuCupSelectCourse::initSelf() {
  updateTrackList(
      Pages::CupSelect::getPageById(PAGE_CUP_SELECT)->mClickedCupId);
  mDrawPriority = 10.0f;
}

void CtrlMenuCupSelectCourse::onUpdate() {
  if (dynamicCast<Pages::Menu>(mParentGroup->getPage()) == nullptr) {
    return;
  }
  s32 current = -1;
  MoviePlayer* player = getSection()->mMoviePlayer;
  if (player != nullptr) {
    current = player->getCurTextureIdx();
  }
  if (Pages::CupSelect::getPageById(PAGE_CUP_SELECT)->getMovieDuration() <= 0 ||
      current < 0 || 4 <= current) {
    for (s32 i = 0; i < 4; i++) {
      playAnimation(mTrackNames[i], 1, 0);
    }
    return;
  }
  UIAnimator& animator = mTrackNames[current].mAnimator;
  if (animator.getAnimationGroupById(1).mCurAnimation == 0) {
    animator.getAnimationGroupById(1).playAnimationAtFrame(1, 0.0f);
    for (s32 i = 0; i < 4; i++) {
      if (i != current &&
          (getAnimation(mTrackNames[i], 1) == 2 ||
           getAnimation(mTrackNames[i], 1) == 1)) {
        playAnimation(mTrackNames[i], 1, 3);
      }
    }
  }
}

} // namespace UI
