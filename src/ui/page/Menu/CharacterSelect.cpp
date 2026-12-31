// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/CharacterSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/Menu/CharacterSelect.hpp>

#include <stdio.h>
#include <sound/DriverSoundManager.hpp>
#include <sound/SinglePlayer.hpp>
#include <system/MenuModelMgr.hpp>
#include <system/MiiManager.hpp>
#include <system/Nwc24Manager.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/page/Menu/MiiSelect.hpp>
#include <ui/page/Menu/VSTeamsView.hpp>
#include <ui/page/Other/ModelRenderer.hpp>
#include <util/Random.hpp>

extern "C" {
BOOL isMii(s32 characterId);
s32 getCharacterWeightClass(s32 characterId);
BOOL isCharacterAvailable(s32 characterId);
//! Returns the message with a character's name.
u32 fn_1_3233C0(s32 characterId, s32 usesMiiName);
//! Returns whether the section is a race or battle menu for one player.
bool fn_1_35009C(UI::SectionId sectionId);
//! Returns whether the section belongs to the online modes of two players.
bool IsOnlineSection(UI::SectionId sectionId);
//! Returns whether the section belongs to a race against a downloaded ghost.
bool IsGhostRaceSection(UI::SectionId sectionId);
//! Returns whether the section belongs to a competition.
bool IsTournamentSection(UI::SectionId sectionId);
//! Returns the number of drivers, including those the game controls.
u8 GetActiveRacedataPlayers();
//! Returns the number of local players.
u8 GetLocalPlayerCount();
//! Returns whether the menus are set to a battle.
bool IsBattle();
//! Returns the page that shows the teams.
UI::Pages::VSTeamsView* VSTeamsView_getPageById(UI::PageId id);
//! Fills the teams of the page that shows them.
void VSTeamsView_assignTeams(UI::Pages::VSTeamsView* page);
}

namespace UI {

void getHudSlotColor(s32 hudSlotId, GXColorS10& first, GXColorS10& second);

NW4R_UT_RTTI_DEF_DERIVED(CharaName, LayoutUIControl);

const char* CharaName::getTypeName() const { return "CharaName"; }

namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(CharacterSelect, Menu);

enum { BUTTON_BACK = -100 };

static inline void setDriverState(u8 playerId, MenuDriverModel::State state) {
  if (MenuModelMgr::sInstance && MenuModelMgr::sInstance->mDriverModels) {
    MenuDriverModel* model =
        MenuModelMgr::sInstance->mDriverModels->mPlayers[playerId].mModel;
    if (model) {
      model->switchState(playerId, state);
    }
  }
}

static inline MenuDriverModel* getDriverModel(u8 playerId) {
  return MenuModelMgr::sInstance->mDriverModels->mPlayers[playerId].mModel;
}

static inline ModelRenderer* getModelRenderer() {
  return dynamicCast<ModelRenderer>(getSection()->mPages[PAGE_MODEL_RENDERER]);
}

//! Returns what to add to the character of a Mii to get the outfit that the
//! given character wears.
static inline s32 getOutfitOffset(s32 characterId) {
  s32 offset = 0;
  if (characterId >= MII_S_B_MALE && characterId <= MII_S_B_FEMALE ||
      characterId >= MII_M_B_MALE && characterId <= MII_M_B_FEMALE ||
      characterId >= MII_L_B_MALE && characterId <= MII_L_B_FEMALE) {
    offset = 2;
  }
  return offset;
}

static inline void prepareMusic(SectionId sectionId) {
  Audio::SinglePlayer* player = Audio::SinglePlayer::sInstance;
  player->prepareSound(Section::getSoundId(sectionId), false);
}

CharacterSelect* CharacterSelect::getPageById(PageId pageId) {
  return dynamicCast<CharacterSelect>(
      dynamicCast<Menu>(getSection()->mPages[pageId]));
}

void CharacterSelect::onInit() {
  mTimer = nullptr;
  mLocalPlayerCount = GetLocalPlayerCount();
  mInternControlCount = mLocalPlayerCount * 2 + 1;
  mActivePlayerBitfield = 0;
  for (s32 i = 0; i < mLocalPlayerCount; i++) {
    mActivePlayerBitfield |= 1 << i;
    mLocalPlayerMiis[i] = nullptr;
    mText.mMiis[i] = nullptr;
  }
  mPlayerBitfield = mActivePlayerBitfield;
  mHasBackButton = true;

  switch (getSectionId()) {
  case SECTION_SINGLE_P_TT_CHANGE_CHARA:
  case SECTION_SINGLE_P_TT_CHANGE_COURSE:
    mPrevPageId = PAGE_SINGLE_PLAYER_MENU;
    getRaceConfig()->mMenuScenario.mSettings.mGameMode =
        ::System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL;
    getSectionParams()->mCategory = 0;
    break;
  }

  if (IsOnlineSection(getSectionId())) {
    mPlayerMiis = &getSectionParams()->mLocalPlayerMiis;
    for (s32 i = 0; i < mLocalPlayerCount; i++) {
      mLocalPlayerMiis[i] = mPlayerMiis->getMii(i);
    }
  } else {
    mPlayerMiis = &getSectionParams()->mPlayerMiis;
    for (s32 i = 0; i < mLocalPlayerCount; i++) {
      switch (getSectionId()) {
      case SECTION_SINGLE_P_VS_NEXT_RACE:
      case SECTION_SINGLE_P_BT_NEXT_BATTLE:
      case SECTION_LOCAL_MULTIPLAYER:
        if (getSectionParams()->getMiiIndex(i) <
            ::System::MiiManager::spInstance->mOfficialCount) {
          mPlayerMiis->loadOfficialMii(
              i, static_cast<u8>(getSectionParams()->getMiiIndex(i)));
        } else {
          mPlayerMiis->loadDefaultMii(
              i, static_cast<u8>(
                     getSectionParams()->getMiiIndex(i) -
                     ::System::MiiManager::spInstance->mOfficialCount));
        }
        break;
      default:
        getSectionParams()->mPlayerMiis.copyMiiFrom(
            getSectionParams()->mLocalPlayerMiis, 0, i);
        break;
      }
      mPlayerMiis->setMiiShown(i, true);
      mLocalPlayerMiis[i] = mPlayerMiis->getMii(i);
    }
  }

  if (fn_1_35009C(getSectionId()) || IsOnlineSection(getSectionId())) {
    for (s32 i = 0; i < mLocalPlayerCount; i++) {
      mText.mMiis[i] = mLocalPlayerMiis[i];
    }
  }

  mNames = new CharaName[mLocalPlayerCount];
  mModels = new DriverModelControl[mLocalPlayerCount];
  Menu::onInit();
}

UIControl* CharacterSelect::createExternalControl(u32 id) { return nullptr; }

UIControl* CharacterSelect::createControl(u32 id) {
  s32 controlId = id;
  if (controlId < mLocalPlayerCount) {
    addControl(mControlCount++, &mModels[controlId], 0);
    mModels[controlId].load("CharacterSelectModel", controlId);
    return &mModels[controlId];
  }
  if (controlId < mLocalPlayerCount * 2) {
    s32 hudSlotId = controlId - mLocalPlayerCount;
    char variant[0x20];
    if (mLocalPlayerCount == 1) {
      snprintf(variant, sizeof(variant), "CharacterSelectName");
    } else if (mLocalPlayerCount == 2) {
      snprintf(variant, sizeof(variant), "CharacterSelectName%dP2",
               hudSlotId + 1);
    } else {
      snprintf(variant, sizeof(variant), "CharacterSelectName%dP4",
               hudSlotId + 1);
    }
    mNames[hudSlotId].mHudSlotId = hudSlotId;
    addControl(mControlCount++, &mNames[hudSlotId], 0);
    ControlLoader loader(&mNames[hudSlotId]);
    loader.load("control", "CharacterSelectName", variant, nullptr);
    if (mLocalPlayerCount > 2) {
      mNames[hudSlotId].mDrawPriority = -1.0f;
    } else {
      mNames[hudSlotId].mDrawPriority = 1.0f;
    }
    return &mNames[hudSlotId];
  }
  addControl(mControlCount++, &mCtrlMenuCharSelect, 0);
  mCtrlMenuCharSelect.load(mLocalPlayerCount);
  return &mCtrlMenuCharSelect;
}

void CharacterSelect::onActivate() {
  if (mAnimDirection == ANIM_NEXT) {
    switch (getSectionId()) {
    case SECTION_SINGLE_P_FROM_MENU:
    case SECTION_SINGLE_P_TT_CHANGE_CHARA:
    case SECTION_LOCAL_MULTIPLAYER:
      switch (getRaceConfig()->mMenuScenario.mSettings.mGameMode) {
      case ::System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX:
        prepareMusic(SECTION_GP_INTRO);
        break;
      case ::System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL:
        prepareMusic(SECTION_TT);
        break;
      case ::System::RaceConfig::Settings::GAMEMODE_BATTLE:
        prepareMusic(SECTION_BALLOON_BATTLE_INTRO);
        break;
      case ::System::RaceConfig::Settings::GAMEMODE_VS_RACE:
        prepareMusic(SECTION_VS_RACE_INTRO);
        break;
      }
      break;
    }
  }

  mLocalPlayerCount = GetLocalPlayerCount();
  mActivePlayerBitfield = 0;
  for (s32 i = 0; i < mLocalPlayerCount; i++) {
    mActivePlayerBitfield |= 1 << i;
  }
  mPlayerBitfield = mActivePlayerBitfield;
  Menu::onActivate();
  static_cast<ControlsManipulatorManager&>(getManipulatorManager())
      .setDistanceFunc(0);

  switch (getSectionId()) {
  case SECTION_SINGLE_P_CHAN_RACE_GHOST:
  case SECTION_SINGLE_P_LB_RACE_GHOST:
  case SECTION_SINGLE_P_LIST_RACE_GHOST:
    for (int i = 2; i < 12; i++) {
      getRaceConfig()->mMenuScenario.playerAt(i).mPlayerType =
          ::System::RaceConfig::Player::TYPE_NONE;
    }
    getRaceConfig()->mMenuScenario.mSettings.mEngineClass = 2;
    getRaceConfig()->mMenuScenario.mSettings.mModeFlags =
        static_cast< ::System::RaceConfig::Settings::ModeFlags>(
            getRaceConfig()->mMenuScenario.mSettings.mModeFlags &
            ~::System::RaceConfig::Settings::MODE_FLAG_MIRROR);
    getRaceConfig()->mMenuScenario.mSettings.mCameraMode =
        ::System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_NO_INTRO;
    getRaceConfig()->mMenuScenario.mSettings.mGameMode =
        ::System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL;
    getRaceConfig()->mMenuScenario.mSettings.mModeFlags =
        static_cast< ::System::RaceConfig::Settings::ModeFlags>(
            getRaceConfig()->mMenuScenario.mSettings.mModeFlags &
            ~::System::RaceConfig::Settings::MODE_FLAG_TEAMS);
    break;
  }

  for (s32 i = 0; i < mLocalPlayerCount; i++) {
    if (MenuModelMgr::sInstance && MenuModelMgr::sInstance->mDriverModels) {
      if (getDriverModel(i)) {
        getDriverModel(i)->switchState(static_cast<u8>(i), MenuDriverModel::STATE_IDLE);
      }
      if (getDriverModel(i)) {
        getDriverModel(i)->mVehicleAnimations = nullptr;
      }
    }
  }
  Sound::DriverSoundManager::sInstance->reset();
  mBackButton.setPlayerBitfield(1);
}

ManipulatorManager& CharacterSelect::getManipulatorManager() {
  return mControlsManipulatorManager;
}

static inline s32 getDriverState(MenuDriverModel* model) {
  return model ? model->mState : MenuDriverModel::STATE_IDLE;
}

void CharacterSelect::afterControlUpdate() {
  ModelRenderer* modelRenderer = getModelRenderer();
  for (s32 i = 0; i < mLocalPlayerCount; i++) {
    if (!static_cast<ControlsManipulatorManager&>(getManipulatorManager())
             .mHolders[i]
             .mInfo.mEnabled &&
        !modelRenderer->mParams[static_cast<u8>(i)].mIsVisible) {
      static_cast<ControlsManipulatorManager&>(getManipulatorManager())
          .initHolders(i, !modelRenderer->mParams[static_cast<u8>(i)].unk_0x9);
    }
  }

  for (s32 i = 0; i < mLocalPlayerCount; i++) {
    if (MenuModelMgr::sInstance && MenuModelMgr::sInstance->mDriverModels) {
      if (getDriverState(getDriverModel(i)) != MenuDriverModel::STATE_IDLE &&
          getDriverState(getDriverModel(i)) !=
              MenuDriverModel::STATE_SELECTED) {
        if (getDriverModel(i)) {
          getDriverModel(i)->switchState(static_cast<u8>(i), MenuDriverModel::STATE_IDLE);
        }
      }
    }
  }

  if (getSection()->getTopLayerPage()->mCurrentState == STATE_ACTIVE &&
      mTimer && mTimer->mIsActive) {
    mBackButton.disable();
  }
}

//! Makes the voice of a player fit the Mii in the given slot.
static inline void setVoiceMii(MiiGroup* miis, u32 hudSlotId) {
  Sound::DriverSoundManager* soundManager =
      Sound::DriverSoundManager::sInstance;
  soundManager->setMii(miis->getMii(hudSlotId), hudSlotId);
}

void CharacterSelect::onButtonDriverClick(PushButton* button, s32 characterId,
                                          u32 hudSlotId) {
  getSectionParams()->copyMiisToRaceConfig();
  if (isMii(characterId)) {
    s32 outfit = 0;
    if (characterId >= MII_S_B_MALE && characterId <= MII_S_B_FEMALE ||
        characterId >= MII_M_B_MALE && characterId <= MII_M_B_FEMALE ||
        characterId >= MII_L_B_MALE && characterId <= MII_L_B_FEMALE) {
      outfit = 2;
    }
    characterId = outfit + MenuDriverModelMgr::getMiiCharacter(mPlayerMiis->getMii(hudSlotId));
    Text::Info info;
    info.mMiis[0] = mLocalPlayerMiis[hudSlotId];
    mNames[hudSlotId].setMessage(fn_1_3233C0(characterId, 1), &info);
    setVoiceMii(mPlayerMiis, hudSlotId);
    Sound::DriverSoundManager::sInstance->playMiiSound(hudSlotId);
  }
  mModels[hudSlotId].requestModel(static_cast<CharacterId>(characterId));
  getSectionParams()->mCharacters[hudSlotId] =
      static_cast<CharacterId>(characterId);

  s32 delay = button->getAnimationFrameSize();
  if (MenuModelMgr::sInstance && MenuModelMgr::sInstance->mDriverModels &&
      delay < MenuModelMgr::sInstance->mDriverModels->mLongestAnimation) {
    delay = MenuModelMgr::sInstance->mDriverModels->mLongestAnimation;
  }
  setDriverState(hudSlotId, MenuDriverModel::STATE_SELECTED);
  static_cast<ControlsManipulatorManager&>(getManipulatorManager())
      .initHolders(hudSlotId, false);

  if (IsOnlineSection(getSectionId())) {
    getSectionParams()->mCombos[hudSlotId].mSelCharacter =
        static_cast<CharacterId>(characterId);
    if (areAllPlayersActive()) {
      if (mLocalPlayerCount == 1 && IsBattle()) {
        loadNextPageWithDelayById(PAGE_BATTLE_KART_SELECT, delay);
      } else if (mLocalPlayerCount == 1) {
        loadNextPageWithDelayById(PAGE_KART_SELECT, delay);
      } else {
        loadNextPageWithDelayById(IsBattle() ? PAGE_MULTIPLAYER_KART_SELECT
                                                : PAGE_MULTIPLAYER_KART_SELECT,
                                  delay);
      }
    }
    if (IsBattle()) {
      for (s32 i = 0; i < mLocalPlayerCount; i++) {
        getRaceConfig()->mMenuScenario.playerAt(0).mTeam =
            ::System::BATTLE_TEAM_RED;
      }
    }
    castPage<ModelRenderer>(getSection()->mPages[PAGE_MODEL_RENDERER])
      ->loadKartModelsByCharacter(
        hudSlotId, static_cast<CharacterId>(characterId));
    return;
  }

  getRaceConfig()->mMenuScenario.playerAt(hudSlotId).mPlayerType =
      ::System::RaceConfig::Player::TYPE_REAL_LOCAL;
  if (characterId !=
      getRaceConfig()->mMenuScenario.playerAt(hudSlotId).mCharacterId) {
    getRaceConfig()->mMenuScenario.playerAt(hudSlotId).mVehicleId =
        static_cast< ::System::VehicleId>(-1);
  }
  getRaceConfig()->mMenuScenario.playerAt(hudSlotId).mCharacterId =
      static_cast< ::System::CharacterId>(characterId);
  if (fn_1_35009C(getSectionId()) && !IsOnlineSection(getSectionId())) {
    getSectionParams()->mPlayerMiis.loadMii(
        hudSlotId,
        reinterpret_cast<const RFLCreateID*>(
            &::System::SaveDataManager::spInstance->getCurrentLicense()
                 ->miiId()));
  }
  castPage<ModelRenderer>(getSection()->mPages[PAGE_MODEL_RENDERER])
      ->loadKartModelsByCharacter(
      hudSlotId, static_cast<CharacterId>(characterId));

  if (areAllPlayersActive()) {
    if (IsTournamentSection(getSectionId())) {
      setCompetitionCPUCharacters();
    } else {
      randomizeCPUCharacters();
    }
    u32 isTeams = getRaceConfig()->mMenuScenario.mSettings.mModeFlags &
                   ::System::RaceConfig::Settings::MODE_FLAG_TEAMS;
    if (isTeams && mLocalPlayerCount <= 1) {
      VSTeamsView_assignTeams(VSTeamsView_getPageById(PAGE_VS_TEAMS_VIEW));
      loadNextPageWithDelayById(PAGE_VS_TEAMS_VIEW, delay);
    } else if (isTeams) {
      loadNextPageWithDelayById(PAGE_MULTIPLAYER_TEAM_SELECT, delay);
    } else if (mLocalPlayerCount >= 2) {
      loadNextPageWithDelayById(PAGE_MULTIPLAYER_KART_SELECT, delay);
    } else {
      loadNextPageWithDelayById(PAGE_KART_SELECT, delay);
    }
  }
}

void CharacterSelect::onButtonDriverSelect(PushButton* button, s32 characterId,
                                           u32 hudSlotId) {
  if (isMii(characterId)) {
    s32 outfit = getOutfitOffset(characterId);
    characterId = outfit + MenuDriverModelMgr::getMiiCharacter(mPlayerMiis->getMii(hudSlotId));
  }
  if (mCurrentState != STATE_UNLOADED) {
    if (isMii(characterId) && mText.mMiis[hudSlotId]) {
      Text::Info info;
      info.mMiis[0] = mLocalPlayerMiis[hudSlotId];
      mNames[hudSlotId].setMessage(fn_1_3233C0(characterId, 1), &info);
    } else {
      mNames[hudSlotId].setMessage(fn_1_3233C0(characterId, 0));
    }
    mModels[hudSlotId].requestModel(static_cast<CharacterId>(characterId));
    mModels[hudSlotId].mIsHidden = false;
  }
}

void CharacterSelect::onButtonClick(PushButton& button, u32 hudSlotId) {
  if (button.mButtonId != BUTTON_BACK) {
    return;
  }
  if (IsOnlineSection(getSectionId())) {
    if (mTimer && mTimer->mIsActive) {
      return;
    }
    getSectionParams()->mCombos[0].mSelCharacter = CHARACTER_NONE;
    getSectionParams()->mCombos[1].mSelCharacter = CHARACTER_NONE;
    mNextPageId = PAGE_NONE;
    f32 delay = button.getAnimationFrameSize();
    endStateAnimated(ANIM_BACK, delay);
  } else if (IsGhostRaceSection(getSectionId())) {
    mNextPageId = PAGE_NONE;
    f32 delay = button.getAnimationFrameSize();
    endStateAnimated(ANIM_BACK, delay);
  } else if (IsTournamentSection(getSectionId())) {
    mNextPageId = PAGE_NONE;
    endStateAnimated(ANIM_BACK, 0.0f);
  } else {
    switch (getSectionId()) {
    case SECTION_SINGLE_P_CHAN_RACE_GHOST:
    case SECTION_SINGLE_P_LB_RACE_GHOST:
      forceChangeSectionById(SECTION_TIME_TRIAL_LEADERBOARDS, button);
      break;
    case SECTION_SINGLE_P_LIST_RACE_GHOST:
      forceChangeSectionById(SECTION_DOWNLOADED_GHOST_DATA, button);
      break;
    default:
      if (hudSlotId == 0) {
        loadPrevPage(button);
      }
      break;
    }
  }
}

void CharacterSelect::onExternalButtonSelect(PushButton& button,
                                             u32 hudSlotId) {
  if (mCurrentState < STATE_ACTIVATING) {
    return;
  }
  if (button.mButtonId != BUTTON_BACK) {
    return;
  }
  if (mLocalPlayerCount < 2) {
    return;
  }
  mModels[hudSlotId].mIsHidden = true;
  mNames[hudSlotId].resetMsg();
}

void CharacterSelect::onButtonDeselect(PushButton& button, u32 hudSlotId) {}

void CharacterSelect::onBackPress(u32 hudSlotId) {
  ModelRenderer* modelRenderer = getModelRenderer();
  if (!static_cast<ControlsManipulatorManager&>(getManipulatorManager())
           .mHolders[hudSlotId]
           .mInfo.mEnabled &&
      !modelRenderer->mParams[static_cast<u8>(hudSlotId)].unk_0x9) {
    setDriverState(hudSlotId, MenuDriverModel::STATE_IDLE);
    if (!mText.mMiis[hudSlotId]) {
      mNames[hudSlotId].setMessage(
          fn_1_3233C0(getSectionParams()->mCharacters[hudSlotId], 0));
    }
    static_cast<ControlsManipulatorManager&>(getManipulatorManager())
        .initHolders(hudSlotId, true);
    playSound(6, -1);
  } else if (hudSlotId == 0) {
    if (IsOnlineSection(getSectionId())) {
      if (mTimer && mTimer->mIsActive) {
        return;
      }
      getSectionParams()->mCombos[0].mSelCharacter = CHARACTER_NONE;
      getSectionParams()->mCombos[1].mSelCharacter = CHARACTER_NONE;
      mNextPageId = PAGE_NONE;
      endStateAnimated(ANIM_BACK, 0.0f);
    } else if (IsGhostRaceSection(getSectionId())) {
      mNextPageId = PAGE_NONE;
      endStateAnimated(ANIM_BACK, 0.0f);
    } else if (IsTournamentSection(getSectionId())) {
      mNextPageId = PAGE_NONE;
      endStateAnimated(ANIM_BACK, 0.0f);
    } else {
      switch (getSectionId()) {
      case SECTION_SINGLE_P_CHAN_RACE_GHOST:
      case SECTION_SINGLE_P_LB_RACE_GHOST:
        forceChangeSectionWithDelayById(SECTION_TIME_TRIAL_LEADERBOARDS, 0.0f);
        break;
      case SECTION_SINGLE_P_LIST_RACE_GHOST:
        forceChangeSectionWithDelayById(SECTION_DOWNLOADED_GHOST_DATA,
                                        0.0f);
        break;
      default:
        if (hudSlotId == 0) {
          loadPrevPageWithDelay(0.0f);
        }
        break;
      }
    }
  }
}

void CharacterSelect::randomizeCPUCharacters() {
  u8 playerCount = GetLocalPlayerCount();
  s32 cpuCount = GetActiveRacedataPlayers() - playerCount;
  s32 weightCounts[3];
  weightCounts[0] = 0;
  weightCounts[1] = 0;
  weightCounts[2] = 0;
  Util::Random random;
  s32 characters[12];
  for (s32 i = 0; i < playerCount; i++) {
    characters[i] = getRaceConfig()->mMenuScenario.playerAt(i).mCharacterId;
    weightCounts[getCharacterWeightClass(characters[i])]++;
  }
  for (s32 i = playerCount; i < static_cast<u8>(cpuCount + playerCount); i++) {
    characters[i] = random.nextU32(MII_S_A_MALE);
    while (true) {
      s32 weightClass = getCharacterWeightClass(characters[i]);
      bool isValid = true;
      if (!isCharacterAvailable(characters[i])) {
        isValid = false;
      }
      if (weightCounts[weightClass] >=
          (GetActiveRacedataPlayers() + GetActiveRacedataPlayers() % 3) / 3) {
        isValid = false;
      }
      for (u8 j = 0; isValid && j < i; j++) {
        if (characters[i] == characters[j]) {
          isValid = false;
          break;
        }
      }
      if (isValid) {
        getRaceConfig()->mMenuScenario.playerAt(i).mCharacterId =
            static_cast< ::System::CharacterId>(characters[i]);
        weightCounts[weightClass]++;
        break;
      } else {
        characters[i] = random.nextU32(MII_S_A_MALE);
      }
    }
  }
}

static inline u16 getCPUCount(const ::System::RawCompetitionFile* file) {
  return file->rkco.cpuCount < 11 ? file->rkco.cpuCount : static_cast<u16>(11);
}

//! Returns 0xff for a random character.
static inline s32 getCPUCharacter(const ::System::RawCompetitionFile* file,
                                  s32 idx) {
  return reinterpret_cast<const u8&>(file->rkco.cpuCombos[idx].characterId);
}

void CharacterSelect::setCompetitionCPUCharacters() {
  ::System::CompetitionWrapper competition;
  ::System::ptr_Nwc24Manager->getCompetition(&competition);
  randomizeCPUCharacters();
  for (s32 i = 0; i < getCPUCount(competition.fileRaw); i++) {
    if (getCPUCharacter(competition.fileRaw, i) != 0xff) {
      getRaceConfig()->mMenuScenario.playerAt(i + 1).mCharacterId =
          static_cast< ::System::CharacterId>(
              getCPUCharacter(competition.fileRaw, i));
    }
  }
}

void CharacterSelect::onResume() {
  MiiSelect* miiSelect = MiiSelect::getPageById();
  mMiiSelect = nullptr;
  s32 miiId = miiSelect->mClickedButtonId;
  if (miiId != -1) {
    s32 hudSlotId = miiSelect->mActiveHudSlotId;
    mPlayerMiis->copyMiiFrom(*miiSelect->mPlayerMiis, miiId, hudSlotId);
    mCtrlMenuCharSelect.onMultiplayerMiiSelected(
        hudSlotId, mPlayerMiis->getMii(hudSlotId));
  }
}

void CharacterSelect::onDispose() {
  getSectionParams()->copyMiisToRaceConfig();
}

void CharacterSelect::beforeEntranceAnimations() {
  s32 playerCount = GetLocalPlayerCount();
  for (s32 i = 0; i < playerCount; i++) {
    if (mAnimDirection == ANIM_NEXT) {
      mModels[i].setAnimationType(mPrevPageId);
    } else {
      mModels[i].setAnimationType(getNextPage());
    }
  }
}

void CharacterSelect::beforeExitAnimations() {
  s32 playerCount = GetLocalPlayerCount();
  for (s32 i = 0; i < playerCount; i++) {
    if (mAnimDirection == ANIM_NEXT) {
      mModels[i].setAnimationType(getNextPage());
    } else {
      mModels[i].setAnimationType(mPrevPageId);
    }
  }
}

} // namespace Pages

static inline nw4r::lyt::Pane* getPane(MainLayout& layout, const char* name) {
  return layout.getPaneByName(name);
}

void CharaName::initSelf() {
  GXColorS10 first;
  GXColorS10 second;
  getHudSlotColor(mHudSlotId, first, second);
  GXColorS10 color;
  color.r = (first.r + second.r) * 0.5f;
  color.g = (first.g + second.g) * 0.5f;
  color.b = (first.b + second.b) * 0.5f;
  color.a = (first.a + second.a) * 0.5f;
  getPane(mLayout, "black_parts_t_00")->GetMaterial()->SetTevColor(0, color);
  getPane(mLayout, "black_parts_t_00")->GetMaterial()->SetTevColor(1, color);
  getPane(mLayout, "black_parts_t_01")->GetMaterial()->SetTevColor(0, color);
  getPane(mLayout, "black_parts_t_01")->GetMaterial()->SetTevColor(1, color);
}

namespace Pages {

int CharacterSelect::getPlayerBitfield() const { return mPlayerBitfield; }

int CharacterSelect::getActivePlayerBitfield() const {
  return mActivePlayerBitfield;
}

void CharacterSelect::setButtonHandlers(PushButton& button) {
  button.setOnClickHandler(mOnButtonClickHandler, false);
  button.setOnSelectHandler(mOnButtonSelectHandler);
  button.setOnDeselectHandler(mOnButtonDeselectHandler);
}

CharacterSelect::~CharacterSelect() {}

} // namespace Pages
} // namespace UI
