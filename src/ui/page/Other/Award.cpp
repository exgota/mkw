// Names informed by Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#include <ui/page/Other/Award.hpp>

#include <field/obj/AwardCupModel.hpp>
#include <sound/PlayersVolumeMgr.hpp>
#include <sound/SinglePlayer.hpp>
#include <stdio.h>
#include <system/RaceConfig.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/ctrl/ManipulatorHandlers.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/text/Text.hpp>

typedef System::RaceConfig::Settings Settings;

struct AwardCamera;
extern "C" void showPlayers__17RKAwardDemoCameraFv(AwardCamera* camera);

// Plays the camera animations of the winning run and of the award ceremony.
struct AwardCamera {
  struct Animation {
    u8 _0[8];
  };

  void play(s32 id) {
    mId = id;
    mAnimation = &mAnimations;
    mFrame = 0.0f;
    m_24 = false;
    showPlayers__17RKAwardDemoCameraFv(this);
  }

  u8 _00[0x14];
  Animation mAnimations; // 0x14
  Animation* mAnimation; // 0x1c
  f32 mFrame;            // 0x20
  bool m_24;
  s32 mId;               // 0x28
};

extern "C" {
extern AwardCamera* spInstance__17RKAwardDemoCamera;
bool isEnding__17RKAwardDemoCameraCFv(const AwardCamera* camera);

const char* getCharacterPane(s32 characterId);
const char* GetCupIconPaneName(s32 cupId);      // name of the icon of a cup
u32 GetCupNameMsgId(s32 cupId);              // message with the name of a cup
u32 GetPositionBMGId(u32 position);           // message with a position
u32 fn_1_3233C0(s32 characterId, bool);  // message with the name of a character
u32 fn_1_323484(s32 rank);               // message with the stars of a rank
s32 fn_1_344BF0();                       // section that shows what was unlocked, or -1
s32 fn_1_3FE10(s32 cupId, u32 engineClass, bool isMirror, u8 position);
}

namespace UI {

namespace Pages {

namespace {

enum {
  BMG_POINTS_UNIT = 0x521,
  BMG_POINTS = 0x522,
  BMG_CONGRATULATIONS = 0x534,
  BMG_TOO_BAD = 0x535,
  BMG_AWARD_BALLOON_BATTLE = 0x587,
  BMG_AWARD_COIN_RUNNERS = 0x588,
  BMG_50CC = 0x589,
  BMG_100CC = 0x58a,
  BMG_150CC = 0x58b,
  BMG_MIRROR = 0x58c,
  BMG_AWARD_GRAND_PRIX = 0x58d,
  BMG_AWARD_VS_RACE = 0x58e,
  BMG_MII_NAME = 0x251d,
};

enum {
  SOUND_ID_AWARD_1ST = 0x219,
  SOUND_ID_AWARD_2ND = 0x218,
  SOUND_ID_AWARD_3RD = 0x217,
};

enum { CREDITS_NONE, CREDITS_FIRST, CREDITS_ALL };

inline SectionId getSectionId() { return SectionMgr::sInstance->mCurSection->mSectionId; }

} // namespace

Audio::PlayersVolumeMgr* AwardFade::getPlayersVolumeMgr() { return Audio::PlayersVolumeMgr::sInstance; }

AwardFade::AwardFade() : mOnClickHandler(this, &AwardFade::onClick) {}

AwardFade::~AwardFade() {}

void AwardFade::onInit() {
  mManipulatorManager.init(1, false);
  setManipulatorManager(&mManipulatorManager);
  mManipulatorManager.setGlobalHandler(FORWARD_PRESS, mOnClickHandler, false);
  initControlGroup(1);
  addControl(0, &mWinningRunFade, 0);
  ControlLoader loader(&mWinningRunFade);
  const char* animations[] = {
      "Fade", "Running", "FadeEnter", "FadeExit", "Finish", nullptr,
      nullptr,
  };
  loader.load("winning_run", "WinningRunFade", "Fade", animations);
  mWinningRunFade.mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
}

void AwardFade::onActivate() {
  mAnimationId = 0;
  mWinningRunFade.mAnimator.getAnimationGroupById(0).playAnimationAtFrame(mAnimationId, 0.0f);
}

void AwardFade::beforeEntranceAnimations() { endState(); }

void AwardFade::beforeExitAnimations() { endExitState(); }

void AwardFade::afterControlUpdate() {
  if (mCurrentState != STATE_ACTIVE) {
    return;
  }
  if (::System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode == Settings::CAMERA_MODE_LOSS) {
    endStateAnimated(0, 0.0f);
    return;
  }
  switch (mWinningRunFade.mAnimator.getAnimationGroupById(0).mCurAnimation) {
  case 0:
    if (spInstance__17RKAwardDemoCamera->mId >= 1) {
      endStateAnimated(0, 0.0f);
    }
    break;
  case 1:
    if (!mWinningRunFade.mAnimator.getAnimationGroupById(0).mIsActive) {
      spInstance__17RKAwardDemoCamera->play(1);
      mWinningRunFade.mAnimator.getAnimationGroupById(0).playAnimationAtFrame(2, 0.0f);
      Audio::SinglePlayer::sInstance->playSound(SOUND_ID_TROPHY_SHORT, 0);
    }
    break;
  case 3:
    endStateAnimated(0, 0.0f);
    break;
  }
}

// Skips the rest of the winning run.
void AwardFade::onClick(u32) {
  if (mDuration >= 70 && isEnding__17RKAwardDemoCameraCFv(spInstance__17RKAwardDemoCamera) == true &&
      mWinningRunFade.mAnimator.getAnimationGroupById(0).mCurAnimation == 0) {
    mWinningRunFade.mAnimator.getAnimationGroupById(0).playAnimationAtFrame(1, 0.0f);
    Audio::SinglePlayer::sInstance->stopSound(30);
    Audio::SinglePlayer::sInstance->prepareSound(SOUND_ID_TROPHY_SHORT, false);
    getPlayersVolumeMgr()->fade(true);
  }
}

const char* AwardDemoCongratulations::getTypeName() const { return "AwardDemoCongratulations"; }

AwardDemoCongratulations::AwardDemoCongratulations() {}

AwardDemoCongratulations::~AwardDemoCongratulations() {}

void AwardDemoCongratulations::load(bool isWin, bool isDraw) {
  ControlLoader loader(this);
  const char* animations[] = {
      "Fade", "Hide", "Fadein", "Show", "Fadeout", nullptr,
      nullptr,
  };
  const char* ctrName;
  if (isWin) {
    ctrName = "AwardCongratulationsWin";
  } else if (isDraw) {
    ctrName = "AwardCongratulationsDraw";
  } else {
    ctrName = "AwardCongratulationsLose";
  }
  loader.load("award", ctrName, "Congratulations", animations);
}

void AwardDemoCongratulations::initSelf() { mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f); }

void AwardDemoCongratulations::show() { mAnimator.getAnimationGroupById(0).playAnimationAtFrame(1, 0.0f); }

void AwardDemoCongratulations::hide() { mAnimator.getAnimationGroupById(0).playAnimationAtFrame(3, 0.0f); }

const char* AwardDemoResultItem::getTypeName() const { return "AwardDemoResultItem"; }

AwardDemoResultItem::AwardDemoResultItem() {}

AwardDemoResultItem::~AwardDemoResultItem() {}

void AwardDemoResultItem::load(s32 idx, bool isWin, bool isCentered) {
  ControlLoader loader(this);
  const char* ctrName = isWin ? "AwardItemWin" : "AwardItemLose";
  char variant[16];
  snprintf(variant, sizeof(variant) - 1, "Pos%d%s", idx, isCentered && idx < 4 ? "C" : "");
  const char* animations[] = {
      "Loop", "Loop", nullptr,
      "Player", "Player", "CPU", nullptr,
      "PlayerColorOn", "PlayerColorOn", "PlayerColorOff", nullptr,
      "PlayerColorType", "PlayerColor1P", "PlayerColor2P", "PlayerColor3P", "PlayerColor4P",
      "PlayerColorRed", "PlayerColorBlue", nullptr,
      "CPUColorType", "CPUColorOff", "CPUColorRed", "CPUColorBlue", nullptr,
      "PlayerFlash", "FlashPlayer", "FlashCPU", nullptr,
      nullptr,
  };
  loader.load("award", ctrName, variant, animations);
  mAnimator.getAnimationGroupById(1).playAnimationAtFrame(1, 0.0f);
  mAnimator.getAnimationGroupById(2).playAnimationAtFrame(1, 0.0f);
  mAnimator.getAnimationGroupById(3).playAnimationAtFrame(0, 0.0f);
  mAnimator.getAnimationGroupById(4).playAnimationAtFrame(0, 0.0f);
  mAnimator.getAnimationGroupById(5).playAnimationAtFrame(1, 0.0f);
  setSoundIds(0xdf, 0);
}

void AwardDemoResultItem::initSelf() { mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f); }

void AwardDemoResultItem::setValues(u8 playerIdx, bool isTeams, bool isMultiplayer) {
  const ::System::RaceConfig::Player& player =
      ::System::RaceConfig::spInstance->mAwardsScenario.mPlayers[playerIdx];
  if (player.mPlayerType == ::System::RaceConfig::Player::TYPE_NONE) {
    mIsHidden = true;
    return;
  }
  mIsHidden = false;

  if (!isTeams) {
    setTextBoxMessage("position", GetPositionBMGId(player._e0));
  } else {
    setTextBoxMessage("position", 0);
  }

  if (player.mCharacterId < 24) {
    const char* pane = getCharacterPane(player.mCharacterId);
    setPicturePane("chara_icon", pane);
    setPicturePane("chara_icon_sha", pane);
  } else {
    setMiiPane("chara_icon", SectionMgr::sInstance->mSectionParams->mPlayerMiis, playerIdx, 2);
    setMiiPane("chara_icon_sha", SectionMgr::sInstance->mSectionParams->mPlayerMiis, playerIdx, 2);
  }

  bool showMiiName = false;
  s32 characterId = player.mCharacterId;
  if (player.mPlayerType == ::System::RaceConfig::Player::TYPE_REAL_LOCAL &&
      (!isMultiplayer || characterId >= 24)) {
    showMiiName = true;
  }
  if (showMiiName) {
    Text::Info info;
    info.mMiis[0] = SectionMgr::sInstance->mSectionParams->mPlayerMiis.getMii(playerIdx);
    setTextBoxMessage("mii_name", BMG_MII_NAME, &info);
  } else {
    setTextBoxMessage("mii_name", fn_1_3233C0(characterId, true));
  }

  u16 score = player.mPreviousScore;
  Text::Info info;
  info.mIntToPass[0] = score;
  setTextBoxMessage("point", BMG_POINTS, &info);
  setTextBoxMessage("pts", BMG_POINTS_UNIT, &info);

  if (player.mPlayerType == ::System::RaceConfig::Player::TYPE_REAL_LOCAL) {
    if (isTeams) {
      switch (player.mTeam) {
      case 0:
        mAnimator.getAnimationGroupById(3).playAnimationAtFrame(4, 0.0f);
        break;
      case 1:
        mAnimator.getAnimationGroupById(3).playAnimationAtFrame(5, 0.0f);
        break;
      }
    } else {
      switch (playerIdx) {
      case 0:
        mAnimator.getAnimationGroupById(3).playAnimationAtFrame(0, 0.0f);
        break;
      case 1:
        mAnimator.getAnimationGroupById(3).playAnimationAtFrame(1, 0.0f);
        break;
      case 2:
        mAnimator.getAnimationGroupById(3).playAnimationAtFrame(2, 0.0f);
        break;
      case 3:
        mAnimator.getAnimationGroupById(3).playAnimationAtFrame(3, 0.0f);
        break;
      }
    }
    mAnimator.getAnimationGroupById(2).playAnimationAtFrame(0, 0.0f);
    mAnimator.getAnimationGroupById(4).playAnimationAtFrame(0, 0.0f);
  } else {
    if (isTeams) {
      switch (player.mTeam) {
      case 0:
        mAnimator.getAnimationGroupById(4).playAnimationAtFrame(1, 0.0f);
        break;
      case 1:
        mAnimator.getAnimationGroupById(4).playAnimationAtFrame(2, 0.0f);
        break;
      }
    } else {
      mAnimator.getAnimationGroupById(4).playAnimationAtFrame(0, 0.0f);
    }
    mAnimator.getAnimationGroupById(2).playAnimationAtFrame(1, 0.0f);
  }

  if (player.mPlayerType == ::System::RaceConfig::Player::TYPE_REAL_LOCAL) {
    mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
    mAnimator.getAnimationGroupById(5).playAnimationAtFrame(0, 0.0f);
  } else {
    mAnimator.getAnimationGroupById(1).playAnimationAtFrame(1, 0.0f);
    mAnimator.getAnimationGroupById(5).playAnimationAtFrame(1, 0.0f);
  }
}

AwardResults::AwardResults() : mOnClickHandler(this, &AwardResults::onClick) {}

AwardResults::~AwardResults() {}

void AwardResults::onInit() {
  mManipulatorManager.init(1, false);
  setManipulatorManager(&mManipulatorManager);
  mManipulatorManager.setGlobalHandler(FORWARD_PRESS, mOnClickHandler, false);
  countPlayers();

  bool isDraw;
  bool isWin;
  isWin = false;
  switch (::System::RaceConfig::spInstance->mRaceScenario.mSettings.getCameraMode()) {
  case Settings::CAMERA_MODE_GRAND_PRIX_WIN:
  case Settings::CAMERA_MODE_SOLO_VS_WIN:
  case Settings::CAMERA_MODE_TEAM_VS_WIN:
  case Settings::CAMERA_MODE_BATTLE_WIN:
    isWin = true;
    break;
  case Settings::CAMERA_MODE_LOSS:
    isWin = false;
    break;
  }
  isDraw = false;
  if (SectionMgr::sInstance->mCurSection->mSectionId >= SECTION_AWARD_37 && getSectionId() <= SECTION_AWARD_38 &&
      SectionMgr::sInstance->mSectionParams->mLastBattleWinningTeam == 2) {
    isDraw = true;
  }

  initControlGroup(15);
  addControl(0, &mAwardTypeWin, 0);
  {
    ControlLoader loader(&mAwardTypeWin);
    loader.load("award", isWin ? "AwardTypeWin" : "AwardTypeLose", "Type", nullptr);
  }
  addControl(1, &mAwardRankWin, 0);
  {
    ControlLoader loader(&mAwardRankWin);
    loader.load("award", isWin ? "AwardRankWin" : "AwardRankLose", "Rank", nullptr);
  }
  addControl(2, &mCongratulations, 0);
  mCongratulations.load(isWin, isDraw);

  bool isCentered = false;
  if (mPlayerCount <= 4 && !mIsTeams) {
    isCentered = true;
  }
  for (u8 i = 0; i < 12; i++) {
    addControl(i + 3, &mDemoResultItems[i], 0);
    mDemoResultItems[i].load(i, isWin, isCentered);
  }

  setAwardType();
  setRank();
  setCongratulations();
  setResultItems();
  loadCupModel();
  saveCup();
}

void AwardResults::onActivate() {
  if (mAwardCupModel != nullptr) {
    mAwardCupModel->prepare();
  }
}

void AwardResults::beforeEntranceAnimations() {
  if (mAwardCupModel != nullptr) {
    mAwardCupModel->activate();
  }
}

void AwardResults::afterControlUpdate() {
  if (mDuration == 10) {
    mCongratulations.show();
  }
  if (mAwardCupModel != nullptr) {
    mAwardCupModel->update();
  }
  if (mDuration == 180) {
    switch (::System::RaceConfig::spInstance->mAwardsScenario.mPlayers[0].computeGpRank()) {
    case 0:
      playSound(SOUND_ID_AWARD_1ST, -1);
      break;
    case 1:
      playSound(SOUND_ID_AWARD_2ND, -1);
      break;
    case 2:
      playSound(SOUND_ID_AWARD_3RD, -1);
      break;
    }
  }
}

void AwardResults::onClick(u32) {
  s32 credits = CREDITS_NONE;
  if (getSectionId() == SECTION_GP_AWARD) {
    const Settings& settings = ::System::RaceConfig::spInstance->mAwardsScenario.mSettings;
    credits = fn_1_3FE10(settings.mCupId, settings.mEngineClass,
                         settings.mModeFlags & Settings::MODE_FLAG_MIRROR, mBestPosition);
  }
  switch (credits) {
  case CREDITS_NONE:
    if (getSectionId() == SECTION_GP_AWARD) {
      s32 sectionId = fn_1_344BF0();
      if (sectionId == -1) {
        changeSectionBySceneChange(SECTION_MAIN_MENU_FROM_MENU, 0, 0.0f);
      } else {
        changeSectionBySceneChange((SectionId)sectionId, 0, 0.0f);
      }
    } else {
      changeSectionBySceneChange(SECTION_MAIN_MENU_FROM_MENU, 0, 0.0f);
    }
    break;
  case CREDITS_FIRST:
    ::System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode = Settings::GAMEMODE_CREDITS;
    ::System::RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId = (::System::CourseId)0x3a;
    changeSectionBySceneChange((SectionId)0x39, 0, 0.0f);
    break;
  case CREDITS_ALL:
    ::System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode = Settings::GAMEMODE_CREDITS;
    ::System::RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId = (::System::CourseId)0x3a;
    changeSectionBySceneChange((SectionId)0x3a, 0, 0.0f);
    break;
  }
}

void AwardResults::countPlayers() {
  ::System::RaceConfig::Scenario& scenario = ::System::RaceConfig::spInstance->mAwardsScenario;
  mIsTeams = (scenario.mSettings.mModeFlags & Settings::MODE_FLAG_TEAMS) != 0;
  mPlayerCount = 0;
  mLocalPlayerCount = 0;
  mBestPosition = 12;
  for (u8 i = 0; i < 12; i++) {
    const ::System::RaceConfig::Player& player = scenario.mPlayers[i];
    if (player.mPlayerType != ::System::RaceConfig::Player::TYPE_NONE) {
      mPlayerCount++;
      if (player.mPlayerType == ::System::RaceConfig::Player::TYPE_REAL_LOCAL) {
        mLocalPlayerCount++;
        if (!mIsTeams && player._e0 < mBestPosition) {
          mBestPosition = player._e0;
        }
      }
    }
  }
}

void AwardResults::setAwardType() {
  const Settings& settings = ::System::RaceConfig::spInstance->mAwardsScenario.mSettings;
  u32 bmgId = 0;
  Text::Info info;
  const char* icon = nullptr;
  switch (getSectionId()) {
  case SECTION_GP_AWARD: {
    s32 cupId = settings.mCupId;
    icon = GetCupIconPaneName(cupId);
    bmgId = BMG_AWARD_GRAND_PRIX;
    switch ((s32)settings.mEngineClass) {
    case 0:
      info.mBmgToPass[0] = BMG_50CC;
      break;
    case 1:
      info.mBmgToPass[0] = BMG_100CC;
      break;
    case 2:
      if (settings.mModeFlags & Settings::MODE_FLAG_MIRROR) {
        info.mBmgToPass[0] = BMG_MIRROR;
      } else {
        info.mBmgToPass[0] = BMG_150CC;
      }
      break;
    }
    info.mBmgToPass[1] = GetCupNameMsgId(cupId);
    break;
  }
  case SECTION_VS_RACE_AWARD:
  case SECTION_AWARD_37:
    icon = "icon_11_flag";
    bmgId = BMG_AWARD_VS_RACE;
    switch ((s32)settings.mEngineClass) {
    case 0:
      info.mBmgToPass[0] = BMG_50CC;
      break;
    case 1:
      info.mBmgToPass[0] = BMG_100CC;
      break;
    case 2:
      if (settings.mModeFlags & Settings::MODE_FLAG_MIRROR) {
        info.mBmgToPass[0] = BMG_MIRROR;
      } else {
        info.mBmgToPass[0] = BMG_150CC;
      }
      break;
    }
    break;
  case SECTION_AWARD_38:
    switch ((s32)settings.mBattleType) {
    case 0:
      bmgId = BMG_AWARD_BALLOON_BATTLE;
      icon = "icon_09_balloon";
      break;
    case 1:
      bmgId = BMG_AWARD_COIN_RUNNERS;
      icon = "icon_10_coin";
      break;
    }
    break;
  }
  mAwardTypeWin.setPicturePane("cup_icon", icon);
  mAwardTypeWin.setTextBoxMessage("cup_name", bmgId, &info);
}

void AwardResults::setRank() {
  if (getSectionId() == SECTION_GP_AWARD) {
    s32 rank = ::System::RaceConfig::spInstance->mAwardsScenario.mPlayers[0].computeGpRank();
    mAwardRankWin.setTextBoxMessage("star", fn_1_323484(rank));
    mAwardRankWin.mIsHidden = false;
  } else {
    mAwardRankWin.mIsHidden = true;
  }
}

void AwardResults::setCongratulations() {
  const ::System::RaceConfig* raceConfig = ::System::RaceConfig::spInstance;
  switch (getSectionId()) {
  case SECTION_GP_AWARD:
  case SECTION_VS_RACE_AWARD: {
    u32 bmgId;
    switch (mBestPosition) {
    case 1:
      bmgId = 0x4c3;
      break;
    case 2:
      bmgId = 0x4c4;
      break;
    case 3:
      bmgId = 0x4c5;
      break;
    default:
      bmgId = 0x4c6;
      break;
    }
    mCongratulations.setMessage(bmgId);
    break;
  }
  case SECTION_AWARD_37:
  case SECTION_AWARD_38: {
    u32 teamBmgId = 0;
    u32 bmgId = 0;
    switch (SectionMgr::sInstance->mSectionParams->mLastBattleWinningTeam) {
    case 0:
      switch (raceConfig->mRaceScenario.mSettings.getCameraMode()) {
      case Settings::CAMERA_MODE_TEAM_VS_WIN:
      case Settings::CAMERA_MODE_BATTLE_WIN:
        teamBmgId = 0x4c0;
        bmgId = BMG_CONGRATULATIONS;
        break;
      case Settings::CAMERA_MODE_LOSS:
        teamBmgId = 0x4c8;
        bmgId = BMG_TOO_BAD;
        break;
      }
      break;
    case 1:
      switch (raceConfig->mRaceScenario.mSettings.getCameraMode()) {
      case Settings::CAMERA_MODE_TEAM_VS_WIN:
      case Settings::CAMERA_MODE_BATTLE_WIN:
        teamBmgId = 0x4c1;
        bmgId = BMG_TOO_BAD;
        break;
      case Settings::CAMERA_MODE_LOSS:
        teamBmgId = 0x4c7;
        bmgId = BMG_CONGRATULATIONS;
        break;
      }
      break;
    default:
      bmgId = 0x4c2;
      teamBmgId = 0;
      break;
    }
    Text::Info info;
    info.mBmgToPass[0] = teamBmgId;
    mCongratulations.setTextBoxMessage("text_00", bmgId, &info);
    mCongratulations.setTextBoxMessage("text_light", teamBmgId);
    break;
  }
  }
}

void AwardResults::setResultItems() {
  const ::System::RaceConfig::Scenario& scenario = ::System::RaceConfig::spInstance->mAwardsScenario;
  bool isMultiplayer = mLocalPlayerCount >= 2;
  if (mIsTeams) {
    // Empty every row, then put each team in its own column.
    for (u8 i = 0; i < 12; i++) {
      mDemoResultItems[i].setValues(11, mIsTeams, isMultiplayer);
    }
    for (u8 i = 0; i < mPlayerCount; i++) {
      const ::System::RaceConfig::Player& player = scenario.mPlayers[i];
      u8 row = player._e0 - 1;
      if (player.mTeam == 1) {
        row += 6;
      }
      mDemoResultItems[row].setValues(i, mIsTeams, isMultiplayer);
    }
  } else {
    for (u8 i = 0; i < mPlayerCount; i++) {
      mDemoResultItems[scenario.mPlayers[i]._e0 - 1].setValues(i, mIsTeams, isMultiplayer);
    }
    for (u8 i = mPlayerCount; i < 12; i++) {
      mDemoResultItems[i].setValues(i, mIsTeams, isMultiplayer);
    }
  }
}

void AwardResults::loadCupModel() {
  if (::System::RaceConfig::spInstance->mRaceScenario.mSettings.mCameraMode == Settings::CAMERA_MODE_LOSS) {
    mAwardCupModel = nullptr;
    return;
  }
  mAwardCupModel = AwardCupModel::sInstance;
  switch (getSectionId()) {
  case SECTION_GP_AWARD: {
    u32 modelId;
    switch (::System::RaceConfig::spInstance->mAwardsScenario.mSettings.mCupId) {
    case ::System::MUSHROOM_CUP:
      modelId = 0;
      break;
    case ::System::FLOWER_CUP:
      modelId = 1;
      break;
    case ::System::STAR_CUP:
      modelId = 2;
      break;
    case ::System::SPECIAL_CUP:
      modelId = 3;
      break;
    case ::System::SHELL_CUP:
      modelId = 4;
      break;
    case ::System::BANANA_CUP:
      modelId = 5;
      break;
    case ::System::LEAF_CUP:
      modelId = 6;
      break;
    case ::System::LIGHTNING_CUP:
      modelId = 7;
      break;
    }
    mAwardCupModel->load(modelId, mBestPosition);
    break;
  }
  case SECTION_VS_RACE_AWARD:
    mAwardCupModel->load(8, mBestPosition);
    break;
  case SECTION_AWARD_37:
  case SECTION_AWARD_38:
    mAwardCupModel->load(8, 1);
    break;
  }
}

// Keeps the best trophy and the best rank of a Grand Prix cup.
#pragma push
#pragma legacy_struct_alignment on // copies the Mii byte by byte
void AwardResults::saveCup() {
  if (getSectionId() != SECTION_GP_AWARD) {
    return;
  }
  const ::System::RaceConfig::Scenario& scenario = ::System::RaceConfig::spInstance->mAwardsScenario;
  s32 trophy;
  switch (scenario.mPlayers[0]._e0) {
  case 1:
    trophy = 0;
    break;
  case 2:
    trophy = 1;
    break;
  case 3:
    trophy = 2;
    break;
  default:
    trophy = 3;
    break;
  }
  s32 rank = scenario.mPlayers[0].computeGpRank();
  s32 engineClass;
  switch ((s32)scenario.mSettings.mEngineClass) {
  case 0:
    engineClass = 0;
    break;
  case 1:
    engineClass = 1;
    break;
  case 2:
    engineClass = 2;
    if (scenario.mSettings.mModeFlags & Settings::MODE_FLAG_MIRROR) {
      engineClass = 3;
    }
    break;
  }
  s32 cupId = scenario.mSettings.mCupId;
  const ::System::License::Cup& oldCup =
      ::System::SaveDataManager::spInstance->getCurrentLicense()->cupAt(engineClass, cupId);
  ::System::License::Cup cup;
  bool isBetter = false;
  if (!oldCup.mTime.mIsValid) {
    cup.mRank = rank;
    cup.mType = trophy;
    isBetter = true;
  } else {
    if (trophy < oldCup.mType) {
      cup.mType = trophy;
      isBetter = true;
    } else {
      cup.mType = oldCup.mType;
    }
    if (rank < oldCup.mRank) {
      cup.mRank = rank;
      isBetter = true;
    } else {
      cup.mRank = oldCup.mRank;
    }
  }
  if (isBetter) {
    cup.mTime.set(0, 0, 0);
    ::System::SaveDataManager::spInstance->getCurrentLicense()->setCup(cup, engineClass, cupId);
    SectionMgr::sInstance->mRksysRequester->notifyNewLicenseContent();
  }
}
#pragma pop

NW4R_UT_RTTI_DEF_DERIVED(AwardFade, Page);
NW4R_UT_RTTI_DEF_DERIVED(AwardDemoCongratulations, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(AwardDemoResultItem, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(AwardResults, Page);

} // namespace Pages

} // namespace UI
