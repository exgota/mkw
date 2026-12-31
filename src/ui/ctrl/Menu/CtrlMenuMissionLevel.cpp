#include <ui/ctrl/Menu/CtrlMenuMission.hpp>

#include <stdio.h>
#include <system/ResourceManager.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/page/Menu/Mission.hpp>

//! Returns the message with a mission level's number, as text or as an icon.
extern "C" u32 GetMissionLevelNameMsgId(s32 level, BOOL isIcon);

namespace UI {

static inline void playAnimation(LayoutUIControl& control, u32 group,
                                 u32 animation) {
  control.mAnimator.getAnimationGroupById(group).playAnimationAtFrame(animation,
                                                                      0.0f);
}

NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuMRLevelSelectLevel, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuMRLevelSelectStage, LayoutUIControl);

//! The preview movies of all levels share one texture, five in a row.
static const s32 MOVIES_PER_ROW = 5;
static const f32 MOVIE_WIDTH = 0.2f;
static const f32 MOVIE_HEIGHT = 0.5f;

static inline s32 getSelectedLevel() {
  s32 level = 0;
  if (getSection()->mPages[PAGE_MISSION_INFORMATION_PROMPT] != nullptr) {
    level = Pages::MissionInformationPrompt::getPageById()->mLevelId;
  }
  return level;
}

static inline const MissionEntry* loadMissions(const char* path) {
  return static_cast<const MissionEntry*>(
      System::ResourceManager::getInstance()->getFile(2, path, nullptr));
}

const char* CtrlMenuMRLevelSelectLevel::getTypeName() const {
  return "CtrlMenuMRLevelSelectLevel";
}

const char* CtrlMenuMRLevelSelectStage::getTypeName() const {
  return "CtrlMenuMRLevelSelectStage";
}

void CtrlMenuMRLevelSelectLevel::load(u32 localPlayerBitfield, bool r8) {
  const MissionEntry* missions =
      loadMissions("parameter/mission_ui_single.bin");
  mMissions = new const MissionEntry*[MISSION_LEVEL_COUNT];
  for (s32 i = 0; i < MISSION_LEVEL_COUNT; i++) {
    mMissions[i] = &missions[i * LEVEL_MISSION_COUNT];
  }
  mCurrentLevelId = 0;
  ControlLoader loader(this);
  loader.load("control", "MissionLevelSelectNULL", "LevelSelectLevelNULL",
              nullptr);
  initControlGroup(9);
  for (s32 i = 0; i < 8; i++) {
    char name[0x14];
    snprintf(name, sizeof(name), "Button%d", i);
    addControl(i, &mLevelButtons[i]);
    mLevelButtons[i].load("button", "MissionLevelSelectLevel", name,
                          localPlayerBitfield, r8, false);
    mLevelButtons[i].mButtonId = i;
    mLevelButtons[i].setMessage(GetMissionLevelNameMsgId(i + 1, FALSE));
    mLevelButtons[i].setTextBoxMessage("text", GetMissionLevelNameMsgId(i + 1, TRUE));
    mLevelButtons[i].setOnClickHandler(mOnLevelButtonClickHandler, 0);
    mLevelButtons[i].setOnSelectHandler(mOnLevelButtonSelectHandler);
    mLevelButtons[i].setPaneVisibility("level_icon", false);
  }
  addControl(8, &mMovieLayout);
  ControlLoader movieLoader(&mMovieLayout);
  const char* groups[] = {nullptr, nullptr};
  movieLoader.load("control", "MissionStageSelectMovie", "MovieTest", groups);
  mMovieLayout.load();
  Pages::MissionLevelSelect::getPageById()->selectButton(mLevelButtons[0]);
}

void CtrlMenuMRLevelSelectLevel::initSelf() {
  s32 level = 0;
  if (getSection()->mPages[PAGE_MISSION_INFORMATION_PROMPT] != nullptr) {
    level = Pages::MissionInformationPrompt::getPageById()->mLevelId;
  }
  for (s32 i = 0; i < 8; i++) {
    if (level == mLevelButtons[i].mButtonId) {
      Pages::MissionLevelSelect::getPageById()->selectButton(mLevelButtons[i]);
      onLevelButtonSelect(mLevelButtons[i], 0);
    }
  }
}

void CtrlMenuMRLevelSelectLevel::onLevelButtonSelect(PushButton& button,
                                                     u32 hudSlotId) {
  mCurrentLevelId = button.mButtonId;
  Pages::MissionLevelSelect::getPageById()
      ->updateStageList(*this, button, hudSlotId);
  s32 row = mCurrentLevelId / MOVIES_PER_ROW;
  s32 column = mCurrentLevelId % MOVIES_PER_ROW;
  mMovieLayout.cropMovie("black_base", MOVIE_WIDTH * column,
                         MOVIE_WIDTH * (column + 1), MOVIE_HEIGHT * row,
                         MOVIE_HEIGHT * (row + 1));
}

void CtrlMenuMRLevelSelectLevel::onLevelButtonClick(PushButton& button,
                                                    u32 hudSlotId) {
  mCurrentLevelId = button.mButtonId;
  Pages::MissionLevelSelect::getPageById()
      ->loadNextPage(*this, button, hudSlotId);
}

void CtrlMenuMRLevelSelectStage::load() {
  const MissionEntry* missions =
      loadMissions("parameter/mission_ui_single.bin");
  mMissions = new const MissionEntry*[MISSION_LEVEL_COUNT];
  for (s32 i = 0; i < MISSION_LEVEL_COUNT; i++) {
    mMissions[i] = &missions[i * LEVEL_MISSION_COUNT];
  }
  ControlLoader loader(this);
  loader.load("control", "MissionLevelSelectNULL", "LevelSelectStageNULL",
              nullptr);
  initControlGroup(8);
  for (s32 i = 0; i < 8; i++) {
    char name[0x14];
    snprintf(name, sizeof(name), "Stage%d", i);
    addControl(i, &mStageNames[i]);
    ControlLoader stageLoader(&mStageNames[i]);
    const char* groups[] = {
        "Loop",       "Loop",     nullptr,        "Select",
        "Free",       "FreeToSelect", "Select",   "SelectToFree",
        nullptr,      "SelectIn", "SelectIn",     "SelectStop",
        nullptr,      "OK",       "OK",           "OKStop",
        nullptr,      nullptr};
    stageLoader.load("control", "MissionLevelSelectStage", name, groups);
  }
}

void CtrlMenuMRLevelSelectStage::updateStageList(s32 level) {
  for (s32 i = 0; i < 8; i++) {
    playAnimation(mStageNames[i], 0, 0);
    playAnimation(mStageNames[i], 1, 0);
    playAnimation(mStageNames[i], 2, 1);
    playAnimation(mStageNames[i], 3, 1);
    Text::Info info;
    info.mIntToPass[0] = level + 1;
    info.mIntToPass[1] = i + 1;
    mStageNames[i].setMessage(mMissions[level][i].mMessageId,
                              &info);
  }
}

void CtrlMenuMRLevelSelectStage::initSelf() {
  updateStageList(getSelectedLevel());
  mDrawPriority = 10.0f;
}

void CtrlMenuMRLevelSelectStage::onUpdate() {}

} // namespace UI
