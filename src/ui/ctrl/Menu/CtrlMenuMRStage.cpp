#include <ui/ctrl/Menu/CtrlMenuMission.hpp>

#include <stdio.h>
#include <system/ResourceManager.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/page/Menu/Mission.hpp>

//! Returns the message with a mission level's number, as text or as an icon.
extern "C" u32 GetMissionLevelNameMsgId(s32 level, BOOL isIcon);
//! The y unit vector that the game itself defines.
extern "C" const EGG::Vector3f RKSystem_ey;
extern "C" EGG::Vector3f Vec3_scale(const EGG::Vector3f& vector, f32 scale);

namespace UI {

static inline void playAnimation(LayoutUIControl& control, u32 group,
                                 u32 animation) {
  control.mAnimator.getAnimationGroupById(group).playAnimationAtFrame(animation,
                                                                      0.0f);
}

static inline s32 getAnimation(LayoutUIControl& control, u32 group) {
  return control.mAnimator.getAnimationGroupById(group).mCurAnimation;
}

static inline void setInaccessible(Pages::MissionSelectSub& page,
                                   bool inaccessible) {
  ManipulatorManager& manager = page.getManipulatorManager();
  manager.mInaccessible = inaccessible;
}

static inline const MissionEntry* loadMissions(const char* path) {
  return static_cast<const MissionEntry*>(
      System::ResourceManager::getInstance()->getFile(2, path, nullptr));
}

NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuMRStageSelectLevelSub, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuMRStageSelectLevel, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(CtrlMenuMRStageSelectStage, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(MRStageButton, CtrlMenuMovieButton);

//! The preview movies of all levels share one texture, five in a row.
static const f32 TEXTURE_WIDTH = 608.0f;
static const f32 MOVIE_WIDTH = 120.0f / TEXTURE_WIDTH;
//! A button shows a fifth of its movie.
static const f32 MOVIE_PART_WIDTH = MOVIE_WIDTH / 5;
static const f32 MOVIE_HEIGHT = 0.99f;

const char* CtrlMenuMRStageSelectLevelSub::getTypeName() const {
  return "CtrlMenuMRStageSelectLevelSub";
}

const char* CtrlMenuMRStageSelectLevel::getTypeName() const {
  return "CtrlMenuMRStageSelectLevel";
}

const char* CtrlMenuMRStageSelectStage::getTypeName() const {
  return "CtrlMenuMRStageSelectStage";
}

const char* MRStageButton::getTypeName() const {
  return "MRStageButton";
}

void CtrlMenuMRStageSelectLevel::load() {
  const MissionEntry* missions =
      loadMissions("parameter/mission_ui_single.bin");
  mMissions = new const MissionEntry*[MISSION_LEVEL_COUNT];
  for (s32 i = 0; i < MISSION_LEVEL_COUNT; i++) {
    mMissions[i] = &missions[i * LEVEL_MISSION_COUNT];
  }
  ControlLoader loader(this);
  loader.load("control", "MissionLevelSelectNULL", "LevelSelectLevelNULL",
              nullptr);
  initControlGroup(8);
  for (s32 i = 0; i < 8; i++) {
    char name[0x14];
    snprintf(name, sizeof(name), "Button%d", i);
    addControl(i, &mLevelIcons[i]);
    ControlLoader iconLoader(&mLevelIcons[i]);
    const char* groups[] = {
        "Loop",      "Loop",            nullptr,       "OK",
        "OK",        "OKStop",          nullptr,       "SelectIn",
        "SelectIn",  "SelectStop",      nullptr,       "Fuchi",
        "free",      "fuchi_on_to_off", "fuchi_off",   "fuchi_off_to_on",
        "select",    nullptr,           nullptr};
    iconLoader.load("control", "MissionStageSelectLevel", name, groups);
    mLevelIcons[i].setMessage(GetMissionLevelNameMsgId(i + 1, FALSE));
    mLevelIcons[i].setTextBoxMessage("text", GetMissionLevelNameMsgId(i + 1, TRUE));
  }
}

void CtrlMenuMRStageSelectLevel::initSelf() {
  s32 level = 0;
  if (getSection()->mPages[PAGE_MISSION_INFORMATION_PROMPT] != nullptr) {
    level = Pages::MissionInformationPrompt::getPageById()->mLevelId;
  }
  for (s32 i = 0; i < 8; i++) {
    bool isSelected = i == level;
    playAnimation(mLevelIcons[i], 0, 0);
    playAnimation(mLevelIcons[i], 1, isSelected ? 0 : 1);
    playAnimation(mLevelIcons[i], 2, isSelected ? 0 : 1);
    playAnimation(mLevelIcons[i], 3, isSelected);
    mLevelIcons[i].setRelativePosition(mAbsolutePosition);
    mLevelIcons[i].mSelected = i == level;
  }
}

void CtrlMenuMRStageSelectLevelSub::setRelativePosition(
    const Element& parentPosition) {
  mRelativePosition = Vec3_scale(RKSystem_ey, parentPosition.trans.y);
}

void CtrlMenuMRStageSelectLevelSub::initSelf() {
  mSelectFrame = 0.0f;
  mFadePane = mLayout.getPaneByName("pause_w_fade_n");
  mIsLeaving = false;
  mFadePane->SetAlpha(0xff);
}

void CtrlMenuMRStageSelectLevelSub::onUpdate() {
  f32 step = 20.0f;
  if (!mIsLeaving && mSelectFrame <= 300.0f) {
    setInaccessible(*Pages::MissionSelectSub::getPageById(), true);
    mSelectFrame += step;
    if (mSelected) {
      mDrawPriority = 100.0f;
    } else {
      mDrawPriority = 0.0f;
      s32 alpha = 300.0f - mSelectFrame;
      if (alpha < 0) {
        alpha = 0;
      }
      if (alpha > 0xff) {
        alpha = 0xff;
      }
      mFadePane->SetAlpha(alpha);
    }
  } else if (mIsLeaving && 0.0f < mSelectFrame) {
    setInaccessible(*Pages::MissionSelectSub::getPageById(), true);
    mSelectFrame -= step;
    if (mSelectFrame < 0.0f) {
      mSelectFrame = 0.0f;
    }
    if (mSelected) {
      mDrawPriority = 100.0f;
      if (getAnimation(*this, 3) == 2) {
        playAnimation(*this, 1, 1);
        playAnimation(*this, 2, 0);
        playAnimation(*this, 3, 3);
      }
    } else {
      mDrawPriority = 0.0f;
      s32 alpha = 300.0f - mSelectFrame;
      if (alpha < 0) {
        alpha = 0;
      }
      if (alpha > 0xff) {
        alpha = 0xff;
      }
      mFadePane->SetAlpha(alpha);
    }
  } else if (mIsLeaving) {
    setInaccessible(*Pages::MissionSelectSub::getPageById(), true);
    Pages::MissionSelectSub::getPageById()->loadPrevPageWithDelay(0.0f);
  } else {
    setInaccessible(*Pages::MissionSelectSub::getPageById(), false);
  }
}

void CtrlMenuMRStageSelectStage::load(u32 localPlayerBitfield, bool r8) {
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
    snprintf(name, sizeof(name), "Button%d", i);
    addControl(i, &mStageButtons[i]);
    const char* groups[] = {"Waku",     "waku_on", "waku_on_to_off",
                            "waku_off", nullptr,   nullptr};
    mStageButtons[i].loadWithAnims(groups, "button", "MissionStageSelectStage",
                                   name, localPlayerBitfield, r8);
    mStageButtons[i].setOnClickHandler(mOnStageButtonClickHandler, 0);
    mStageButtons[i].setOnSelectHandler(mOnStageButtonSelectHandler);
    mStageButtons[i].cropMovie("black_base", MOVIE_WIDTH * i,
                               MOVIE_WIDTH * (i + 1), 0.0f, MOVIE_HEIGHT);
  }
  mStageButtons[0].selectInitial(0);
}

void CtrlMenuMRStageSelectStage::initSelf() {
  s32 level = 0;
  if (getSection()->mPages[PAGE_MISSION_INFORMATION_PROMPT] != nullptr) {
    level = Pages::MissionInformationPrompt::getPageById()->mLevelId;
  }
  s32 mission = 0;
  if (getSection()->mPages[PAGE_MISSION_INFORMATION_PROMPT] != nullptr) {
    mission = Pages::MissionInformationPrompt::getPageById()->mMissionId;
  }
  mStageButtons[mission].selectInitial(0);
  for (s32 i = 0; i < 8; i++) {
    Text::Info info;
    info.mIntToPass[0] = level + 1;
    info.mIntToPass[1] = i + 1;
    mStageButtons[i].setMessage(mMissions[level][i].mMessageId,
                                &info);
    mStageButtons[i].mButtonId = i;
  }
  s32 index = 7;
  for (s32 i = 0; i < 8; i++) {
    mStageButtons[i].cropMovie(
        "black_base", MOVIE_WIDTH * index + MOVIE_PART_WIDTH * i,
        MOVIE_WIDTH * index + MOVIE_PART_WIDTH * (i + 1), 0.0f, MOVIE_HEIGHT);
  }
}

void CtrlMenuMRStageSelectStage::onStageButtonClick(PushButton& button,
                                                    u32 hudSlotId) {
  Pages::MissionSelectSub::getPageById()
      ->loadNextPage(*this, button, hudSlotId);
}

void CtrlMenuMRStageSelectStage::onStageButtonSelect(PushButton& button,
                                                     u32 hudSlotId) {
  Pages::MissionSelectSub::getPageById()
      ->updateBottomText(*this, button, hudSlotId);
  s32 index = -1;
  for (s32 i = 0; i < 8; i++) {
    if (&mStageButtons[i] == &button) {
      index = i;
    }
  }
  for (s32 i = 0; i < 8; i++) {
    mStageButtons[i].cropMovie(
        "black_base", MOVIE_WIDTH * index + MOVIE_PART_WIDTH * i,
        MOVIE_WIDTH * index + MOVIE_PART_WIDTH * (i + 1), 0.0f, MOVIE_HEIGHT);
  }
}

} // namespace UI
