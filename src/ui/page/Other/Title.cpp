// The title screen, the movie and the demo races that it goes on to, and the picture behind the
// main menu.

#include <ui/page/Other/Title.hpp>

#include <host_system/SystemManager.hpp>
#include <net/NetManager.hpp>
#include <sound/DriverSoundManager.hpp>
#include <sound/RaceRSARPlayer.hpp>
#include <sound/SinglePlayer.hpp>
#include <system/GameScene.hpp>
#include <system/RaceConfig.hpp>
#include <system/ResourceManager.hpp>
#include <system/SaveDataManager.hpp>
#include <system/WeightClass.hpp>
#include <ui/Movie.hpp>
#include <ui/section/SectionMgr.hpp>
#include <util/Random.hpp>

using System::GameScene;
using System::License;
using System::RaceConfig;
using System::ResourceManager;
using System::SaveDataManager;
using System::SystemManager;

extern "C" {
s32 getCupForCourseId(s32 courseId);
bool IsCupUnlocked(s32 cupId, s32 engineClass, s32 isMirror, s32 checksAllLicenses); // is a cup unlocked
bool characterIsUnlocked(s32 characterId, s32 checksAllLicenses);
bool IsKartUnlocked(s32 vehicleId, s32 checksAllLicenses); // is a vehicle unlocked
}

namespace UI {

enum {
  SOUND_ID_START = 8,

  COURSE_COUNT = 32,
  FIRST_ARENA = 32,
  ARENA_COUNT = 10,
  CHARACTER_COUNT = 24,
  PLAYER_COUNT = 12,

  // The vehicles that everyone starts with come first, one of each weight class at a time.
  WEIGHT_CLASS_COUNT = 3,
  DEMO_VEHICLE_COUNT = 12,

  UNLOCK_FLAG_MIRROR = 56,

  MOVIE_FRAME_COUNT = 4200,
};

NW4R_UT_RTTI_DEF_DERIVED(TitleImage, LayoutUIControl);

namespace Pages {
NW4R_UT_RTTI_DEF_DERIVED(Title, Page);
NW4R_UT_RTTI_DEF_DERIVED(BlurryTitle, Page);
} // namespace Pages

NW4R_UT_RTTI_DEF_DERIVED(TitleMovieControl, LayoutUIControl);

namespace Pages {
NW4R_UT_RTTI_DEF_DERIVED(TitleMovie, Page);
NW4R_UT_RTTI_DEF_DERIVED(BlinkingPressA, Page);
} // namespace Pages

struct AnimationNames {
  const char* mNames[7];
};

//! @return A copy of the names, which lives until the end of the statement.
static inline const char** getNames(AnimationNames names) { return names.mNames; }

const char* TitleImage::getTypeName() const { return "TitleImage"; }

TitleImage::TitleImage() {}

TitleImage::~TitleImage() {}

//! The animation group of the control, followed by its animations.
static const AnimationNames sTitleImageAnimations = {
    {"Fade", "Hide", "Fadein", "Show", "Fadeout", nullptr, nullptr}};

void TitleImage::load() {
  ControlLoader loader(this);
  loader.load("title", "TitleImage", "TitleImage", getNames(sTitleImageAnimations));
}

void TitleImage::initSelf() {
  mAnimator.getAnimationGroupById(0).playAnimationAtFrame(ANIMATION_HIDDEN, 0.0f);
}

void TitleImage::fadeIn() {
  AnimationGroup& group = mAnimator.getAnimationGroupById(0);
  switch (group.mCurAnimation) {
  case ANIMATION_HIDDEN:
    group.playAnimationAtFrame(ANIMATION_FADE_IN, 0.0f);
    break;
  case ANIMATION_FADE_OUT:
    group.playAnimationAtPercent(ANIMATION_FADE_IN, 1.0f - group.getPercent(group.mCurAnimation));
    break;
  }
}

void TitleImage::show() {
  mAnimator.getAnimationGroupById(0).playAnimationAtFrame(ANIMATION_SHOWN, 0.0f);
}

void TitleImage::fadeOut() {
  AnimationGroup& group = mAnimator.getAnimationGroupById(0);
  switch (group.mCurAnimation) {
  case ANIMATION_FADE_IN:
    group.playAnimationAtPercent(ANIMATION_FADE_OUT, 1.0f - group.getPercent(group.mCurAnimation));
    break;
  case ANIMATION_SHOWN:
    group.playAnimationAtFrame(ANIMATION_FADE_OUT, 0.0f);
    break;
  }
}

void TitleImage::hide() {
  mAnimator.getAnimationGroupById(0).playAnimationAtFrame(ANIMATION_HIDDEN, 0.0f);
}

void TitleImage::setPicture(bool isMirrorUnlocked, s32 picture) {
  const char* name;
  if (isMirrorUnlocked) {
    switch (picture) {
    case TITLE_PICTURE_MARIO_1:
      name = "mario1";
      break;
    case TITLE_PICTURE_MARIO_2:
      name = "mario2";
      break;
    case TITLE_PICTURE_PEACH:
      name = "peach";
      break;
    case TITLE_PICTURE_LUIGI:
      name = "luiji";
      break;
    case TITLE_PICTURE_BOWSER:
      name = "koopa";
      break;
    }
    if (SectionMgr::sInstance->mCurSection != nullptr &&
        SectionMgr::sInstance->mCurSection->getTopLayerPage() != nullptr &&
        SectionMgr::sInstance->mCurSection->getTopLayerPage()->mPageId == PAGE_TITLE) {
      Sound::DriverSoundManager::sInstance->playTitleSound(picture);
    }
  } else {
    name = "mario_luiji";
  }
  setPicturePane("title_bottom", name);
}

namespace Pages {

Title::Title() {}

Title::~Title() {}

void Title::onInit() {
  mShownSince = 0;
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(2);
  addControl(0, &mTitleImage, 0);
  addControl(1, &mPressStart, 0);
  {
    ControlLoader loader(&mTitleImage);
    loader.load("title", "TitleImage", "TitleImage", getNames(sTitleImageAnimations));
  }
  mPressStart.load();
  mIsMirrorUnlocked = false;
  for (u8 i = 0; i < 4; i++) {
    if (SaveDataManager::spInstance->hasLicense(i)) {
      const License* license = SaveDataManager::spInstance->getLicense(i);
      if (license != nullptr && license->unlockFlags().get(UNLOCK_FLAG_MIRROR)) {
        mIsMirrorUnlocked = true;
        break;
      }
    }
  }
  if (mIsMirrorUnlocked) {
    Util::Random random;
    do {
      mPicture = random.nextU32(TITLE_PICTURE_COUNT);
    } while (mPicture == SectionMgr::sInstance->mSectionParams->mPrevTitlePicture);
    SectionMgr::sInstance->mSectionParams->mPrevTitlePicture = mPicture;
  } else {
    mPicture = TITLE_PICTURE_MARIO_1;
  }
  setTransitionSound(0, 0);
  Net::NetManager::spInstance->resetDisconnectInfo();
}

void Title::onDispose() {}

void Title::onActivate() {
  GameScene::clearRaceConfig();
  mNextPageId = PAGE_NONE;
  SectionMgr::sInstance->pad.resetAllPads();
  SectionMgr::sInstance->pad.requestPad(0);
  mHasController = false;
  SectionMgr::sInstance->mSectionParams->resetMiisGhostsAndSub();
  mTitleImage.setPicture(mIsMirrorUnlocked, mPicture);
}

void Title::beforeEntranceAnimations() { mTitleImage.fadeIn(); }

void Title::afterEntranceAnimations() {
  mTitleImage.show();
  mShownSince = mDuration;
}

void Title::beforeExitAnimations() { mTitleImage.fadeOut(); }

void Title::afterExitAnimations() { mTitleImage.hide(); }

void Title::afterControlUpdate() {
  if (SectionMgr::sInstance->mCurSection->isPageTopLayer(this) && !mHasController) {
    mHasController = SectionMgr::sInstance->pad.hasAController(0);
  }
  if (getState() != STATE_ACTIVE) {
    return;
  }
  if (mHasController) {
    mNextPageId = PAGE_LICENSE_SELECT;
    endStateAnimated(0, 0.0f);
    playSound(SOUND_ID_START, -1);
  } else if (SectionMgr::sInstance->mCurSection->isPageTopLayer(this) &&
             SectionMgr::sInstance->mFadeSceneAction == 0 &&
             Audio::SinglePlayer::sInstance->mIsTitleOver) {
    if (SectionMgr::sInstance->mSectionParams->mTitleParams.mIsNextEventTitleTHP) {
      addPageLayer(PAGE_TITLE_MOVIE, 0);
    } else {
      prepareDemo();
      Audio::RaceRSARPlayer::sInstance->_0c = true;
      SectionMgr::sInstance->setNextSection(SECTION_DEMO, 0);
      SectionMgr::sInstance->requestSceneChange(0, 0xffffffff);
    }
  }
}

void Title::onResume() { mShownSince = mDuration; }

static inline TitleParams& getTitleParams() {
  return SectionMgr::sInstance->mSectionParams->mTitleParams;
}

static inline void setModeFlag(RaceConfig::Settings& settings, u32 flag) {
  settings.mModeFlags = (RaceConfig::Settings::ModeFlags)(settings.mModeFlags | flag);
}

static inline void clearModeFlag(RaceConfig::Settings& settings, u32 flag) {
  settings.mModeFlags = (RaceConfig::Settings::ModeFlags)(settings.mModeFlags & ~flag);
}

void Title::prepareDemo() {
  RaceConfig::spInstance->clear();
  Util::Random random;
  ::System::UnlockFlags unlockFlags;
  SaveDataManager::spInstance->getUnlockFlagsUnion(&unlockFlags);
  clearModeFlag(RaceConfig::spInstance->mMenuScenario.mSettings, RaceConfig::Settings::MODE_FLAG_MIRROR);
  RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode =
      (RaceConfig::Settings::CameraMode)getTitleParams().mNextDemoType;
  RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode =
      (RaceConfig::Settings::GameMode)getTitleParams().mNextDemoMode;
  RaceConfig::spInstance->mMenuScenario.mSettings.mCpuMode = CPU_HARD;
  switch (getTitleParams().mNextDemoMode) {
  case MODE_VS_RACE: {
    RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = CC_150;
    clearModeFlag(RaceConfig::spInstance->mMenuScenario.mSettings, RaceConfig::Settings::MODE_FLAG_TEAMS);
    s32 courseId;
    s32 cupId;
    do {
      do {
        courseId = random.nextU32(COURSE_COUNT);
      } while (courseId == getTitleParams().mDemoCourse);
      cupId = getCupForCourseId(courseId);
    } while (!IsCupUnlocked(cupId, CC_50, false, true) && !IsCupUnlocked(cupId, CC_100, false, true) &&
             !IsCupUnlocked(cupId, CC_150, false, true) && !IsCupUnlocked(cupId, CC_150, true, true));
    RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId = (::System::CourseId)courseId;
    getTitleParams().mDemoCourse = (CourseId)courseId;
    ResourceManager::getInstance()->preloadCourseAsync((::System::CourseId)courseId);
    break;
  }
  case MODE_BATTLE: {
    RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = CC_50;
    setModeFlag(RaceConfig::spInstance->mMenuScenario.mSettings, RaceConfig::Settings::MODE_FLAG_TEAMS);
    RaceConfig::spInstance->mMenuScenario.mSettings.mBattleType =
        getTitleParams().mNextDemoBattleType;
    s32 courseId;
    do {
      courseId = random.nextU32(ARENA_COUNT) + FIRST_ARENA;
    } while (courseId == getTitleParams().mDemoArena);
    RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId = (::System::CourseId)courseId;
    getTitleParams().mDemoArena = (CourseId)courseId;
    ResourceManager::getInstance()->preloadCourseAsync((::System::CourseId)courseId);
    break;
  }
  }

  u32 usedCharacters = 0;
  for (u8 i = 0; i < PLAYER_COUNT; i++) {
    RaceConfig::spInstance->mMenuScenario.playerAt(i).mVehicleId =
        (::System::VehicleId)STANDARD_KART_M;
    s32 characterId;
    do {
      characterId = random.nextU32(CHARACTER_COUNT);
    } while (!characterIsUnlocked(characterId, true) || (usedCharacters & 1 << characterId));
    usedCharacters |= 1 << characterId;
    RaceConfig::spInstance->mMenuScenario.playerAt(i).mCharacterId =
        (::System::CharacterId)characterId;
    switch (getTitleParams().mNextDemoMode) {
    case MODE_VS_RACE: {
      s32 vehicleId;
      do {
        vehicleId = random.nextU32(DEMO_VEHICLE_COUNT) * WEIGHT_CLASS_COUNT +
                    getCharacterWeightClass(characterId);
      } while (!IsKartUnlocked(vehicleId, true));
      RaceConfig::spInstance->mMenuScenario.playerAt(i).mVehicleId = (::System::VehicleId)vehicleId;
      break;
    }
    case MODE_BATTLE:
      if (random.nextU32(2) == 0) {
        switch (getCharacterWeightClass(characterId)) {
        case WEIGHT_CLASS_LIGHT:
          RaceConfig::spInstance->mMenuScenario.playerAt(i).mVehicleId =
              (::System::VehicleId)STANDARD_KART_S;
          break;
        case WEIGHT_CLASS_MEDIUM:
          RaceConfig::spInstance->mMenuScenario.playerAt(i).mVehicleId =
              (::System::VehicleId)STANDARD_KART_M;
          break;
        case WEIGHT_CLASS_HEAVY:
          RaceConfig::spInstance->mMenuScenario.playerAt(i).mVehicleId =
              (::System::VehicleId)STANDARD_KART_L;
          break;
        }
      } else {
        switch (getCharacterWeightClass(characterId)) {
        case WEIGHT_CLASS_LIGHT:
          RaceConfig::spInstance->mMenuScenario.playerAt(i).mVehicleId =
              (::System::VehicleId)STANDARD_BIKE_S;
          break;
        case WEIGHT_CLASS_MEDIUM:
          RaceConfig::spInstance->mMenuScenario.playerAt(i).mVehicleId =
              (::System::VehicleId)STANDARD_BIKE_M;
          break;
        case WEIGHT_CLASS_HEAVY:
          RaceConfig::spInstance->mMenuScenario.playerAt(i).mVehicleId =
              (::System::VehicleId)STANDARD_BIKE_L;
          break;
        }
      }
      {
        // The game assigns the team twice.
        RaceConfig::Player& player = RaceConfig::spInstance->mMenuScenario.playerAt(i);
        player.mTeam = player.mTeam = (::System::BattleTeam)(i & 1);
      }
      break;
    }
    RaceConfig::spInstance->mMenuScenario.playerAt(i).mPlayerType = RaceConfig::Player::TYPE_CPU;
  }
}

BlurryTitle::BlurryTitle() {}

BlurryTitle::~BlurryTitle() {}

void BlurryTitle::onInit() {
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(1);
  addControl(0, &mPicture, 0);
  {
    ControlLoader loader(&mPicture);
    const char* animations[] = {nullptr, nullptr};
    loader.load("title", "TitleBack", "TitleBack", animations);
  }
  setTransitionSound(0, 0);
}

void BlurryTitle::onActivate() {
  Title* title = dynamicCast<Title>(SectionMgr::sInstance->mCurSection->mPages[PAGE_TITLE]);
  const char* name;
  if (title->mIsMirrorUnlocked) {
    switch (title->mPicture) {
    case TITLE_PICTURE_MARIO_1:
      name = "mario1_boke";
      break;
    case TITLE_PICTURE_MARIO_2:
      name = "mario2_boke";
      break;
    case TITLE_PICTURE_PEACH:
      name = "peach_boke";
      break;
    case TITLE_PICTURE_LUIGI:
      name = "luiji_boke";
      break;
    case TITLE_PICTURE_BOWSER:
      name = "koopa_boke";
      break;
    }
  } else {
    name = "mario_luiji_boke";
  }
  mPicture.setPicturePane("chara", name);
}

void BlurryTitle::beforeEntranceAnimations() {}

} // namespace Pages

const char* TitleMovieControl::getTypeName() const { return "TitleMovieControl"; }

TitleMovieControl::TitleMovieControl() {}

TitleMovieControl::~TitleMovieControl() {}

//! The animation group of the control, followed by its animations.
static const AnimationNames sTitleMovieControlAnimations = {
    {"Fade", "Hide", "Fadein", "Show", "Fadeout", nullptr, nullptr}};

void TitleMovieControl::load() {
  ControlLoader loader(this);
  loader.load("title", "TitleMovie", "TitleMovie", getNames(sTitleMovieControlAnimations));
}

void TitleMovieControl::initSelf() {
  mAnimator.getAnimationGroupById(0).playAnimationAtFrame(ANIMATION_HIDDEN, 0.0f);
}

void TitleMovieControl::onUpdate() {}

void TitleMovieControl::fadeIn() {
  AnimationGroup& group = mAnimator.getAnimationGroupById(0);
  switch (group.mCurAnimation) {
  case ANIMATION_HIDDEN:
    group.playAnimationAtFrame(ANIMATION_FADE_IN, 0.0f);
    break;
  case ANIMATION_FADE_OUT:
    group.playAnimationAtPercent(ANIMATION_FADE_IN, 1.0f - group.getPercent(group.mCurAnimation));
    break;
  }
}

void TitleMovieControl::fadeOut() {
  AnimationGroup& group = mAnimator.getAnimationGroupById(0);
  switch (group.mCurAnimation) {
  case ANIMATION_FADE_IN:
    group.playAnimationAtPercent(ANIMATION_FADE_OUT, 1.0f - group.getPercent(group.mCurAnimation));
    break;
  case ANIMATION_SHOWN:
    group.playAnimationAtFrame(ANIMATION_FADE_OUT, 0.0f);
    break;
  }
}

bool TitleMovieControl::isHidden() const {
  return getAnimation() == ANIMATION_HIDDEN;
}

namespace Pages {

TitleMovie::TitleMovie() {}

TitleMovie::~TitleMovie() {}

void TitleMovie::onInit() {
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(1);
  addControl(0, &mMovie, 0);
  {
    ControlLoader loader(&mMovie);
    loader.load("title", "TitleMovie", "TitleMovie", getNames(sTitleMovieControlAnimations));
  }
  SectionMgr::sInstance->mCurSection->createMoviePlayer();
  setTransitionSound(0, 0);
}

void TitleMovie::onActivate() {
  SectionMgr::sInstance->pad.resetAllPads();
  SectionMgr::sInstance->pad.requestPad(0);
  mShownSince = 0;
  mHasController = false;
  if (SystemManager::isPal50()) {
    if (SystemManager::sInstance->mAspectRatio == 0) {
      const char* paths[] = {"thp/title/title_SD_50.thp"};
      SectionMgr::sInstance->mCurSection->mMoviePlayer->prepare(paths, 1, nullptr, false);
    } else {
      const char* paths[] = {"thp/title/title_50.thp"};
      SectionMgr::sInstance->mCurSection->mMoviePlayer->prepare(paths, 1, nullptr, false);
    }
  } else {
    if (SystemManager::sInstance->mAspectRatio == 0) {
      const char* paths[] = {"thp/title/title_SD.thp"};
      SectionMgr::sInstance->mCurSection->mMoviePlayer->prepare(paths, 1, nullptr, false);
    } else {
      const char* paths[] = {"thp/title/title.thp"};
      SectionMgr::sInstance->mCurSection->mMoviePlayer->prepare(paths, 1, nullptr, false);
    }
  }
}

void TitleMovie::afterExitAnimations() {
  SectionMgr::sInstance->pad.resetAllPads();
  SectionMgr::sInstance->mCurSection->mMoviePlayer->close();
}

void TitleMovie::onDeactivate() { SectionMgr::sInstance->mSectionParams->mTitleParams.reset(); }

void TitleMovie::beforeControlUpdate() {
  if (getState() >= STATE_ENTERING && getState() <= STATE_ACTIVE) {
    if (!mHasController) {
      mHasController = SectionMgr::sInstance->pad.hasAController(0);
    }
    if (mMovie.getAnimation() == TitleMovieControl::ANIMATION_HIDDEN &&
        SectionMgr::sInstance->mCurSection->mMoviePlayer->isPlaying()) {
      mMovie.fadeIn();
      mShownSince = mDuration;
    }
  }
}

void TitleMovie::afterControlUpdate() {
  if (getState() != STATE_ACTIVE) {
    return;
  }
  if (mHasController && SectionMgr::sInstance->mFadeSceneAction == 0) {
    SectionMgr::sInstance->setNextSection(SECTION_MAIN_MENU_FROM_BOOT, 0);
    SectionMgr::sInstance->requestSceneChange(0, 0xffffffff);
    playSound(SOUND_ID_START, -1);
  } else if (mMovie.getAnimation() != TitleMovieControl::ANIMATION_HIDDEN &&
              (s32)(mDuration - mShownSince) == MOVIE_FRAME_COUNT) {
    SectionMgr::sInstance->setNextSection(SECTION_MAIN_MENU_FROM_BOOT, 0);
    SectionMgr::sInstance->requestSceneChange(0, 0xffffffff);
  }
}

BlinkingPressA::BlinkingPressA() {}

BlinkingPressA::~BlinkingPressA() {}

void BlinkingPressA::onInit() {
  mManipulatorManager.init(0, false);
  setManipulatorManager(&mManipulatorManager);
  initControlGroup(1);
  addControl(0, &mPressStart, 0);
  mPressStart.load();
  setTransitionSound(0, 0);
}

void BlinkingPressA::onActivate() {
  SectionMgr::sInstance->pad.resetAllPads();
  SectionMgr::sInstance->pad.requestPad(0);
  mHasController = false;
}

void BlinkingPressA::onDeactivate() {
  SectionMgr::sInstance->mSectionParams->mTitleParams.reset();
}

void BlinkingPressA::afterControlUpdate() {
  if (!mHasController) {
    mHasController = SectionMgr::sInstance->pad.hasAController(0);
  }
  if (getState() != STATE_ACTIVE) {
    return;
  }
  bool isDemoOver = Audio::SinglePlayer::sInstance->mIsDemoOver;
  if ((mHasController || isDemoOver) && SectionMgr::sInstance->mFadeSceneAction == 0) {
    SectionMgr::sInstance->setNextSection(SECTION_MAIN_MENU_FROM_BOOT, 0);
    SectionMgr::sInstance->requestSceneChange(0, 0xffffffff);
    Audio::RaceRSARPlayer::sInstance->_0c = true;
    if (!isDemoOver) {
      Audio::SinglePlayer::sInstance->updateNextMark();
      playSound(SOUND_ID_START, -1);
    }
  }
}

} // namespace Pages
} // namespace UI
