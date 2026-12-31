#include <ui/page/Menu/MultiPlayerTeamSelect.hpp>

#include <sound/DriverSoundManager.hpp>
#include <system/MenuModelMgr.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/page/Other/ModelRenderer.hpp>

//! Returns the number of local players.
extern "C" u8 GetLocalPlayerCount();
//! Returns whether the menus are set to a battle.
extern "C" bool IsBattle();

namespace UI {
namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(MultiTeamSelect, Menu);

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

static inline void setKartTeam(u32 hudSlotId, ::System::BattleTeam team) {
  if (IsBattle() && MenuModelMgr::sInstance &&
      MenuModelMgr::sInstance->mKartModels) {
    MenuModelMgr::sInstance->mKartModels->mPlayers[static_cast<u8>(hudSlotId)]
        .mTeam = team;
    if (getSection()->mPages[PAGE_MODEL_RENDERER]) {
      castPage<ModelRenderer>(getSection()->mPages[PAGE_MODEL_RENDERER])
          ->loadKartModelsByCharacter(
              hudSlotId, static_cast<CharacterId>(
                             getRaceConfig()
                                 ->mMenuScenario.playerAt(hudSlotId)
                                 .mCharacterId));
    }
  }
}

static inline MessageBoxTransparent* getMessageBox() {
  return castPage<MessageBoxTransparent>(
      getSection()->mPages[PAGE_MESSAGE_BOX_TRANSPARENT]);
}

Page* MultiTeamSelect::getPageById(PageId id) {
  return dynamicCast<MultiTeamSelect>(
      dynamicCast<Menu>(getSection()->mPages[id]));
}

void MultiTeamSelect::onInit() {
  s32 playerCount = GetLocalPlayerCount();
  mExtraControlype = 0;
  s32 modelCount = ModelRenderer::getModelCount(getSectionId());
  mInternControlCount = playerCount;
  mExternControlCount = playerCount * 2;
  initControlGroup((playerCount + mHasBackButton) + (modelCount + 2));
  mKartBoxes = new MultiKartBox[playerCount];

  mActivePlayerBitfield = 0;
  for (s32 i = 0; i < playerCount; i++) {
    mActivePlayerBitfield |= 1 << i;
  }
  mPlayerBitfield = mActivePlayerBitfield;
  getManipulatorManager().activate(getActivePlayerBitfield(),
                                   getPlayerBitfield(), isMultiplayer());
  static_cast<ControlsManipulatorManager&>(getManipulatorManager())
      .setDistanceFunc(2);

  for (s32 i = 0; i < static_cast<s32>(mInternControlCount); i++) {
    createControl(i);
  }
  mExternControls = new PushButton*[mExternControlCount];
  for (s32 i = 0; i < static_cast<s32>(mExternControlCount); i++) {
    mExternControls[i] = static_cast<PushButton*>(createExternalControl(i));
    mExternControls[i]->mButtonId = i;
    setButtonHandlers(*mExternControls[i]);
  }

  if (modelCount > 0) {
    mDriverModelControls = new DriverModelControl[modelCount];
    for (s32 i = 0; i < modelCount; i++) {
      addControl(mControlCount++, &mDriverModelControls[i], 0);
      mDriverModelControls[i].load("PadEasyModel", i);
      mDriverModelControls[i].mDrawPriority = -100.0f;
    }
  }

  if (mHasBackButton) {
    addControl(mControlCount++, &mBackButton, 0);
    mBackButton.load("button", "Back", "ButtonBack", getActivePlayerBitfield(),
                     false, true);
    mBackButton.mButtonId = BUTTON_BACK;
    mBackButton.mDrawPriority = 400.0f;
    setButtonHandlers(mBackButton);
  }

  mTitleText = new CtrlMenuPageTitleText;
  addControl(mControlCount++, mTitleText, 0);
  mTitleText->load(0);

  mBottomText = new CtrlMenuInstructionText;
  addControl(mControlCount++, mBottomText, 0);
  mBottomText->load();
  mBottomText->mIsHidden = true;

  onControlsInitialized();
}

ManipulatorManager& MultiTeamSelect::getManipulatorManager() {
  return mControlsManipulatorManager;
}

int MultiTeamSelect::getActivePlayerBitfield() const {
  return mActivePlayerBitfield;
}

int MultiTeamSelect::getPlayerBitfield() const { return mPlayerBitfield; }

void MultiTeamSelect::setButtonHandlers(PushButton& button) {
  button.setOnClickHandler(mOnButtonClickHandler, false);
  button.setOnSelectHandler(mOnButtonSelectHandler);
  button.setOnDeselectHandler(mOnButtonDeselectHandler);
}

void MultiTeamSelect::onControlsInitialized() {}

void MultiTeamSelect::beforeEntranceAnimations() {
  s32 playerCount = GetLocalPlayerCount();
  for (s32 i = 0; i < playerCount; i++) {
    if (mAnimDirection == 0) {
      mDriverModelControls[i].setAnimationType(mPrevPageId);
    } else {
      mDriverModelControls[i].setAnimationType(getNextPage());
    }
  }
}

void MultiTeamSelect::beforeExitAnimations() {
  s32 playerCount = GetLocalPlayerCount();
  for (s32 i = 0; i < playerCount; i++) {
    if (mAnimDirection == 0) {
      mDriverModelControls[i].setAnimationType(getNextPage());
    } else {
      mDriverModelControls[i].setAnimationType(mPrevPageId);
    }
  }
}

UIControl* MultiTeamSelect::createExternalControl(u32 externControlId) {
  s32 playerCount = GetLocalPlayerCount();
  s32 index = externControlId;
  if (index < playerCount * 2) {
    PushButton* button = new PushButton;
    s32 team = index % 2;
    s32 playerId = index / 2;
    mKartBoxes[playerId].addControl(team, button);
    button->load("button", playerCount <= 2 ? "TeamSelect_2" : "TeamSelect_4",
                 team == 0 ? "ButtonRed" : "ButtonBlue", 1 << playerId, false,
                 false);
    button->selectInitial(playerId);
    button->setTextBoxMessage("text", team == 1 ? 0xdb2 : 0xdb3);
    button->setPicturePane("flag_set_p", team == 1 ? "flag_blue" : "flag_red");
    return button;
  }
  return nullptr;
}

UIControl* MultiTeamSelect::createControl(u32 controlId) {
  s32 playerCount = GetLocalPlayerCount();
  addControl(mControlCount++, &mKartBoxes[controlId], 0);
  mKartBoxes[controlId].load(playerCount, controlId);
  mKartBoxes[controlId].initControlGroup(2);
  return &mKartBoxes[controlId];
}

void MultiTeamSelect::onActivate() {
  Menu::onActivate();

  s32 playerCount = GetLocalPlayerCount();
  for (int i = playerCount; i < 12; i++) {
    getRaceConfig()->mMenuScenario.playerAt(i).mTeam =
        ::System::BATTLE_TEAM_NONE;
  }
  for (int i = 0; i < playerCount; i++) {
    int team = getRaceConfig()->mMenuScenario.playerAt(i).mTeam;
    if (team == ::System::BATTLE_TEAM_NONE) {
      team = getSectionParams()->mTeams[i];
    }
    mExternControls[i * 2 + (team == ::System::BATTLE_TEAM_RED ? 0 : 1)]
        ->selectInitial(i);
  }
  for (int i = 0; i < static_cast<s32>(mExternControlCount); i++) {
    mExternControls[i]->mIsHidden = false;
  }
  for (int i = 0; i < playerCount; i++) {
    setDriverState(i, MenuDriverModel::STATE_IDLE);
  }
  mBackButton.setPlayerBitfield(1);
}

void MultiTeamSelect::afterControlUpdate() {}

void MultiTeamSelect::onButtonClick(PushButton& button, u32 hudSlotId) {
  if (button.mButtonId == BUTTON_BACK) {
    if (hudSlotId == 0) {
      loadPrevPage(button);
    }
  } else {
    static_cast<ControlsManipulatorManager&>(getManipulatorManager())
        .initHolders(hudSlotId, false);
    int buttonId = button.mButtonId;
    u8 playerId = buttonId / 2;
    int team = buttonId % 2;
    if (team == 0) {
      getRaceConfig()->mMenuScenario.playerAt(playerId).mTeam =
          ::System::BATTLE_TEAM_RED;
      getButton(buttonId + 1)->mIsHidden = true;
      setKartTeam(hudSlotId, ::System::BATTLE_TEAM_RED);
      getSectionParams()->mTeams[hudSlotId] = ::System::BATTLE_TEAM_RED;
      Sound::DriverSoundManager::sInstance->playTeamSound(
          hudSlotId, ::System::BATTLE_TEAM_RED);
    } else if (team == 1) {
      getRaceConfig()->mMenuScenario.playerAt(playerId).mTeam =
          ::System::BATTLE_TEAM_BLUE;
      getButton(buttonId - 1)->mIsHidden = true;
      setKartTeam(hudSlotId, ::System::BATTLE_TEAM_BLUE);
      getSectionParams()->mTeams[hudSlotId] = ::System::BATTLE_TEAM_BLUE;
      Sound::DriverSoundManager::sInstance->playTeamSound(
          hudSlotId, ::System::BATTLE_TEAM_BLUE);
    } else {
      getRaceConfig()->mMenuScenario.playerAt(playerId).mTeam =
          ::System::BATTLE_TEAM_NONE;
      Sound::DriverSoundManager::sInstance->playSelectSound(hudSlotId, -1);
    }
    setDriverState(hudSlotId, MenuDriverModel::STATE_SELECTED);
  }

  if (areAllPlayersActive()) {
    assignCPUTeams();
    if (isEveryoneInOneTeam()) {
      getMessageBox()->setMessageWindowText(0xdb4);
      addPageLayer(PAGE_MESSAGE_BOX_TRANSPARENT, 0);
      button.setClickSoundId(0);
    } else {
      s32 delay = button.getAnimationFrameSize();
      if (MenuModelMgr::sInstance && MenuModelMgr::sInstance->mDriverModels &&
          delay < MenuModelMgr::sInstance->mDriverModels->mLongestAnimation) {
        delay = MenuModelMgr::sInstance->mDriverModels->mLongestAnimation;
      }
      loadNextPageWithDelayById(PAGE_VS_TEAMS_VIEW, delay);
    }
  }
}

void MultiTeamSelect::onExternalButtonSelect(PushButton& button,
                                             u32 hudSlotId) {}

void MultiTeamSelect::onButtonDeselect(PushButton& button, u32 hudSlotId) {}

void MultiTeamSelect::onBackPress(u32 hudSlotId) {
  if (!static_cast<ControlsManipulatorManager&>(getManipulatorManager())
           .mHolders[hudSlotId]
           .mInfo.mEnabled) {
    setDriverState(hudSlotId, MenuDriverModel::STATE_IDLE);
    static_cast<ControlsManipulatorManager&>(getManipulatorManager())
        .initHolders(hudSlotId, true);
    getTeamButton(hudSlotId, 0)->mIsHidden = false;
    getTeamButton(hudSlotId, 1)->mIsHidden = false;
    playSound(6, -1);
  } else if (hudSlotId == 0) {
    loadPrevPageWithDelay(0.0f);
  }
}

void MultiTeamSelect::onResume() {
  s32 playerCount = GetLocalPlayerCount();
  for (u8 i = 0; i < playerCount; i++) {
    static_cast<ControlsManipulatorManager&>(getManipulatorManager())
        .initHolders(i, true);
    getRaceConfig()->mMenuScenario.playerAt(i).mTeam =
        ::System::BATTLE_TEAM_NONE;
    setDriverState(i, MenuDriverModel::STATE_IDLE);
  }
  for (int i = 0; i < static_cast<s32>(mExternControlCount); i++) {
    mExternControls[i]->mIsHidden = false;
  }
}

void MultiTeamSelect::assignCPUTeams() {
  s32 redCount = 0;
  s32 blueCount = 0;
  u8 playerCount = GetLocalPlayerCount();
  ::System::RaceConfig::Player* player;
  for (int i = 0; i < playerCount; i++) {
    player = getRaceConfig()->mMenuScenario.mPlayers;
    player += static_cast<u8>(i);
    ::System::BattleTeam team = player->mTeam;
    if (team == ::System::BATTLE_TEAM_BLUE) {
      blueCount++;
    } else if (team == ::System::BATTLE_TEAM_RED) {
      redCount++;
    }
  }

  if (redCount == blueCount) {
    for (u32 i = playerCount; i < 12; i++) {
      ::System::RaceConfig& raceConfig = *getRaceConfig();
      if (raceConfig.mMenuScenario.playerAt(i).mPlayerType ==
          ::System::RaceConfig::Player::TYPE_CPU) {
        raceConfig.mMenuScenario.playerAt(i).mTeam =
            static_cast<u8>(i) % 2 != 0 ? ::System::BATTLE_TEAM_BLUE
                                       : ::System::BATTLE_TEAM_RED;
      }
    }
  } else if (redCount < blueCount) {
    for (u32 i = playerCount; i < 12; i++) {
      ::System::RaceConfig& raceConfig = *getRaceConfig();
      if (raceConfig.mMenuScenario.playerAt(i).mPlayerType ==
          ::System::RaceConfig::Player::TYPE_CPU) {
        if (redCount < blueCount) {
          raceConfig.mMenuScenario.playerAt(i).mTeam =
              ::System::BATTLE_TEAM_RED;
          redCount++;
        } else {
          raceConfig.mMenuScenario.playerAt(i).mTeam =
              static_cast<u8>(i) % 2 != 0 ? ::System::BATTLE_TEAM_BLUE
                                         : ::System::BATTLE_TEAM_RED;
        }
      }
    }
  } else if (redCount > blueCount) {
    for (u32 i = playerCount; i < 12; i++) {
      ::System::RaceConfig& raceConfig = *getRaceConfig();
      if (raceConfig.mMenuScenario.playerAt(i).mPlayerType ==
          ::System::RaceConfig::Player::TYPE_CPU) {
        if (redCount > blueCount) {
          raceConfig.mMenuScenario.playerAt(i).mTeam =
              ::System::BATTLE_TEAM_BLUE;
          blueCount++;
        } else {
          raceConfig.mMenuScenario.playerAt(i).mTeam =
              static_cast<u8>(i) % 2 != 0 ? ::System::BATTLE_TEAM_BLUE
                                         : ::System::BATTLE_TEAM_RED;
        }
      }
    }
  }
}

bool MultiTeamSelect::isEveryoneInOneTeam() {
  ::System::BattleTeam firstTeam =
      getRaceConfig()->mMenuScenario.playerAt(0).mTeam;
  for (int i = 1; i < 12; i++) {
    if (getRaceConfig()->mMenuScenario.playerAt(i).mTeam !=
            ::System::BATTLE_TEAM_RED &&
        getRaceConfig()->mMenuScenario.playerAt(i).mTeam !=
            ::System::BATTLE_TEAM_BLUE) {
      continue;
    }
    if (firstTeam != getRaceConfig()->mMenuScenario.playerAt(i).mTeam) {
      return false;
    }
  }
  return true;
}

MultiTeamSelect::~MultiTeamSelect() {}

} // namespace Pages
} // namespace UI
