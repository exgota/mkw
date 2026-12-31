// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/KartSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/page/Menu/KartSelect.hpp>

#include <stdio.h>
#include <model/TextureHolder.hpp>
#include <sound/DriverSoundManager.hpp>
#include <system/MenuModelMgr.hpp>
#include <system/Nwc24Manager.hpp>
#include <system/WeightClass.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/page/Menu/CharacterSelect.hpp>
#include <ui/page/Other/ModelRenderer.hpp>
#include <util/Random.hpp>

extern "C" {
//! Returns the message with a vehicle's name.
u32 fn_1_32312C(s32 vehicleId);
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
}

namespace UI {

NW4R_UT_RTTI_DEF_DERIVED(Pages::KartSelect, Pages::Menu);
NW4R_UT_RTTI_DEF_DERIVED(ButtonMachine, PushButton);

namespace Pages {

enum { BUTTON_BACK = -100, BUTTON_NONE = -1 };

//! The vehicles of each weight class, first the karts and then the bikes.
static const u32 sVehicles[3][2][6] = {
    {{0, 3, 6, 9, 12, 15}, {18, 21, 24, 27, 30, 33}},
    {{1, 4, 7, 10, 13, 16}, {19, 22, 25, 28, 31, 34}},
    {{2, 5, 8, 11, 14, 17}, {20, 23, 26, 29, 32, 35}},
};

KartSelect* KartSelect::getPageById(PageId pageId) {
  return dynamicCast<KartSelect>(
      dynamicCast<Menu>(getSection()->mPages[pageId]));
}

} // namespace Pages

const char* ButtonMachine::getTypeName() const { return "ButtonMachine"; }

namespace Pages {

s32 KartSelect::getVehicleId(s32 weightClass, KartsDisplayType type, s32 row) {
  s32 count = 0;
  for (s32 i = 0; i < 6; i++) {
    if (mIsUnlocked[weightClass][type][i] && row == count) {
      return sVehicles[weightClass][type][i];
    }
    if (mIsUnlocked[weightClass][type][i]) {
      count++;
    }
  }
  return BUTTON_NONE;
}

s32 KartSelect::getUnlockedVehicleCount(s32 weightClass, s32 isBike) {
  s32 count = 0;
  for (s32 i = 0; i < 6; i++) {
    if (mIsUnlocked[weightClass][isBike][i]) {
      count++;
    }
  }
  return count;
}

s32 KartSelect::getRowCount(s32 weightClass) {
  s32 kartCount = getUnlockedVehicleCount(weightClass, 0);
  s32 bikeCount = getUnlockedVehicleCount(weightClass, 1);
  return kartCount > bikeCount ? kartCount : bikeCount;
}

s32 KartSelect::getMaxRowCount() {
  s32 light = getRowCount(WEIGHT_CLASS_LIGHT);
  s32 medium = getRowCount(WEIGHT_CLASS_MEDIUM);
  s32 heavy = getRowCount(WEIGHT_CLASS_HEAVY);
  if (light > medium) {
    return light > heavy ? light : heavy;
  } else {
    return medium > heavy ? medium : heavy;
  }
}

void KartSelect::onInit() {
  mTimer = nullptr;
  mUnknwown_0x6C4 = -1;
  mKartsDisplayType = DISPLAY_ALL;
  if (getSectionId() == SECTION_SINGLE_P_TT_CHANGE_COURSE) {
    mPrevPageId = PAGE_CHARACTER_SELECT;
  }
  for (s32 weightClass = 0; weightClass < 3; weightClass++) {
    for (s32 isBike = 0; isBike < 2; isBike++) {
      for (s32 i = 0; i < 6; i++) {
        mIsUnlocked[weightClass][isBike][i] =
            isVehicleAvailable(sVehicles[weightClass][isBike][i], isBike);
      }
    }
  }
  mRowCount = getMaxRowCount();
  mButtonSize.x = 142.0f;
  switch (mRowCount) {
  case 3:
    mButtonSize.y = 96.0f;
    break;
  case 4:
    mButtonSize.y = 72.0f;
    break;
  case 5:
    mButtonSize.y = 60.0f;
    break;
  default:
    mButtonSize.y = 44.0f;
    break;
  }
  mHasBackButton = true;
  Menu::onInit();
}

UIControl* KartSelect::createExternalControl(u32 id) { return nullptr; }

UIControl* KartSelect::createControl(u32 id) {
  if (id == 0) {
    CharaName* name = new CharaName;
    name->mHudSlotId = 0;
    addControl(mControlCount++, name, 0);
    ControlLoader loader(name);
    loader.load("control", "MachineSelectName", "MachineSelectName", nullptr);
    return name;
  }
  if (id == 1 || id == 2) {
    char ctrName[0x14];
    char variant[0x14];
    snprintf(ctrName, sizeof(ctrName), "MachineSelectNULL%d", mRowCount);
    snprintf(variant, sizeof(variant), "MachineSelectNULL");
    LayoutUIControl* rows = new LayoutUIControl;
    addControl(mControlCount++, rows, 0);
    ControlLoader rowsLoader(rows);
    rowsLoader.load("control", ctrName, variant, nullptr);
    rows->initControlGroup(mRowCount);
    for (s32 i = 0; i < mRowCount; i++) {
      LayoutUIControl* row = new LayoutUIControl;
      rows->addControl(i, row);
      snprintf(ctrName, sizeof(ctrName), "MachineSelectNULL%d", mRowCount);
      snprintf(variant, sizeof(variant), "MachineSelectNULL%d", i);
      ControlLoader rowLoader(row);
      rowLoader.load("control", ctrName, variant, nullptr);
      row->initControlGroup(id);
      for (s32 j = 0; j < static_cast<s32>(id); j++) {
        ButtonMachine* button = new ButtonMachine;
        row->addControl(j, button);
        snprintf(variant, sizeof(variant), "Button%d", j);
        snprintf(ctrName, sizeof(ctrName), "MachineSelect%d_%d", id,
                 mRowCount);
        button->load("button", ctrName, variant, mActivePlayerBitfield, false,
                     false);
        setButtonHandlers(*button);
      }
    }
    return nullptr;
  }
  if (static_cast<s32>(id) == 3) {
    addControl(mControlCount++, &mVehicleModel, 0);
    mVehicleModel.load("MachineSelectModel", 0);
    return &mVehicleModel;
  }
  if (static_cast<s32>(id) == 4) {
    addControl(mControlCount++, &mCtrlMenuMachineGraph, 0);
    mCtrlMenuMachineGraph.load(MachineStats::COUNT, 0, false);
    return &mCtrlMenuMachineGraph;
  }
  return nullptr;
}

void KartSelect::setButtonHandlers(PushButton& button) {
  button.setOnClickHandler(mOnButtonClickHandler, false);
  button.setOnSelectHandler(mOnButtonSelectHandler);
  button.setOnDeselectHandler(mOnButtonDeselectHandler);
}

void KartSelect::onActivate() {
  Menu::onActivate();
  static_cast<ControlsManipulatorManager&>(getManipulatorManager())
      .setDistanceFunc(1);
  if ((getSection()->getSectionId() == SECTION_SINGLE_P_FROM_MENU ||
       getSection()->getSectionId() == SECTION_SINGLE_P_TT_CHANGE_CHARA ||
       getSection()->getSectionId() == SECTION_SINGLE_P_TT_CHANGE_COURSE) &&
          getRaceConfig()->mMenuScenario.mSettings.mGameMode ==
              ::System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX ||
      getRaceConfig()->mMenuScenario.mSettings.mModeFlags &
          ::System::RaceConfig::Settings::MODE_FLAG_COMPETITION) {
    mKartsDisplayType = static_cast<KartsDisplayType>(getSectionParams()->mKartsDisplayType);
  } else {
    mKartsDisplayType = DISPLAY_ALL;
  }
  s32 weightClass = getCharacterWeightClass(getSectionParams()->mCharacters[0]);
  if (MenuModelMgr::sInstance && MenuModelMgr::sInstance->mKartModels) {
    MenuModelMgr::sInstance->mKartModels->reset();
  }

  switch (mKartsDisplayType) {
  case DISPLAY_KARTS:
  case DISPLAY_BIKES: {
    getRows(1)->mIsHidden = false;
    getRows(2)->mIsHidden = true;
    for (s32 i = 0; i < mRowCount; i++) {
      PushButton* button = getExternalControl(DISPLAY_KARTS, i, 0);
      button->setPlayerBitfield(getActivePlayerBitfield());
      s32 vehicleId = getVehicleId(weightClass, mKartsDisplayType, i);
      initButtonMachine(button, vehicleId);
      if (i == 0) {
        selectButton(*button);
        onExternalButtonSelect(*button, 0);
      }
      if (!IsOnlineSection(getSection()->getSectionId()) &&
          vehicleId == getSectionParams()->mKarts[0] &&
          vehicleId != BUTTON_NONE) {
        selectButton(*button);
        onExternalButtonSelect(*button, 0);
      }
    }
    for (s32 i = 0; i < mRowCount; i++) {
      getExternalControl(DISPLAY_ALL, i, 0)->setPlayerBitfield(0);
      getExternalControl(DISPLAY_ALL, i, 1)->setPlayerBitfield(0);
      if (getVehicleId(weightClass, mKartsDisplayType, i) == BUTTON_NONE) {
        getExternalControl(mKartsDisplayType, i, 0)->setPlayerBitfield(0);
      }
    }
    break;
  }
  case DISPLAY_ALL: {
    getRows(1)->mIsHidden = true;
    getRows(2)->mIsHidden = false;
    for (s32 i = 0; i < mRowCount; i++) {
      PushButton* kart = getExternalControl(DISPLAY_ALL, i, 0);
      PushButton* bike = getExternalControl(DISPLAY_ALL, i, 1);
      kart->setPlayerBitfield(getActivePlayerBitfield());
      bike->setPlayerBitfield(getActivePlayerBitfield());
      s32 kartId = getVehicleId(weightClass, DISPLAY_KARTS, i);
      s32 bikeId = getVehicleId(weightClass, DISPLAY_BIKES, i);
      initButtonMachine(kart, kartId);
      initButtonMachine(bike, bikeId);
      if (i == 0) {
        selectButton(*kart);
        onExternalButtonSelect(*kart, 0);
      }
      if (kartId == getSectionParams()->mKarts[0] && kartId != BUTTON_NONE) {
        selectButton(*kart);
        onExternalButtonSelect(*kart, 0);
      }
      if (bikeId == getSectionParams()->mKarts[0] && bikeId != BUTTON_NONE) {
        selectButton(*bike);
        onExternalButtonSelect(*bike, 0);
      }
    }
    for (s32 i = 0; i < mRowCount; i++) {
      getExternalControl(DISPLAY_BIKES, i, 0)->setPlayerBitfield(0);
      getExternalControl(DISPLAY_BIKES, i, 0)->setPlayerBitfield(0);
      if (getVehicleId(weightClass, DISPLAY_KARTS, i) == BUTTON_NONE) {
        getExternalControl(DISPLAY_ALL, i, 0)->setPlayerBitfield(0);
      }
      if (getVehicleId(weightClass, DISPLAY_BIKES, i) == BUTTON_NONE) {
        getExternalControl(DISPLAY_ALL, i, 1)->setPlayerBitfield(0);
      }
    }
    break;
  }
  }
}

ManipulatorManager& KartSelect::getManipulatorManager() {
  return mControlsManipulatorManager;
}

int KartSelect::getActivePlayerBitfield() const {
  return mActivePlayerBitfield;
}

void KartSelect::afterControlUpdate() {
  if (mCurrentState == STATE_ACTIVE && mTimer && mTimer->isFinished()) {
    PushButton* button = getButtonMachineById(mCurButtonId);
    onExternalButtonSelect(*button, 0);
    button->selectFocus();
    onButtonClick(*button, 0);
  }
}

static inline ModelRenderer* getModelRenderer() {
  return dynamicCast<ModelRenderer>(getSection()->mPages[PAGE_MODEL_RENDERER]);
}

static inline bool isModelVisible(ModelRenderer* modelRenderer) {
  s32 hudSlotId = 0;
  return modelRenderer->mParams[hudSlotId++].mIsVisible;
}

static inline void putDriverOnKart(u8 playerId) {
  if (MenuModelMgr::sInstance && MenuModelMgr::sInstance->mDriverModels) {
    MenuDriverModel* model =
        MenuModelMgr::sInstance->mDriverModels->mPlayers[playerId].mModel;
    if (model) {
      model->switchState(playerId, static_cast<MenuDriverModel::State>(3));
    }
  }
}

void KartSelect::onButtonClick(PushButton& button, u32 hudSlotId) {
  s32 buttonId = button.mButtonId;
  switch (buttonId) {
  case BUTTON_BACK: {
    ModelRenderer* modelRenderer = getModelRenderer();
    if (isModelVisible(modelRenderer)) {
      loadPrevPage(button);
    }
    break;
  }
  case BUTTON_NONE:
    break;
  default:
    getSectionParams()->mKarts[0] = static_cast<KartId>(buttonId);
    if (IsOnlineSection(getSectionId())) {
      getSectionParams()->mCombos[0].mSelKart = static_cast<KartId>(buttonId);
      loadNextPageById(PAGE_DRIFT_SELECT, button);
    } else if (IsGhostRaceSection(getSectionId())) {
      getRaceConfig()->mMenuScenario.playerAt(0).mVehicleId =
          static_cast< ::System::VehicleId>(buttonId);
      loadNextPageById(PAGE_DRIFT_SELECT, button);
    } else if (IsTournamentSection(getSectionId())) {
      getRaceConfig()->mMenuScenario.playerAt(0).mVehicleId =
          static_cast< ::System::VehicleId>(buttonId);
      setCompetitionCPUVehicles();
      loadNextPageById(PAGE_DRIFT_SELECT, button);
    } else {
      getRaceConfig()->mMenuScenario.playerAt(0).mVehicleId =
          static_cast< ::System::VehicleId>(buttonId);
      randomizeCPUVehicles();
      loadNextPageById(PAGE_DRIFT_SELECT, button);
    }
    Sound::DriverSoundManager::sInstance->playVehicleSound(hudSlotId);
    putDriverOnKart(hudSlotId);
    break;
  }
}

void KartSelect::onExternalButtonSelect(PushButton& button, u32 hudSlotId) {
  s32 buttonId = button.mButtonId;
  if (buttonId == BUTTON_BACK) {
    return;
  }
  mCurButtonId = buttonId;
  LayoutUIControl* name = dynamicCast<LayoutUIControl>(mControlGroup.at(0));
  name->setMessage(fn_1_32312C(mCurButtonId), nullptr);
  if (mCurrentState > STATE_DEACTIVATED) {
    mVehicleModel.requestModel(static_cast<KartId>(mCurButtonId));
    mCtrlMenuMachineGraph.showStats(getSectionParams()->mCharacters[hudSlotId],
                                    mCurButtonId);
  }
}

void KartSelect::onButtonDeselect(PushButton& button, u32 hudSlotId) {}

void KartSelect::onBackPress(u32 hudSlotId) {
  ModelRenderer* modelRenderer = getModelRenderer();
  if (isModelVisible(modelRenderer)) {
    loadPrevPageWithDelay(0.0f);
  }
}

PushButton* KartSelect::getExternalControl(KartsDisplayType type, s32 row, s32 column) {
  return dynamicCast<PushButton>(
      dynamicCast<LayoutUIControl>(getButtonControl(type, row, column)));
}

PushButton* KartSelect::getButtonMachineById(s32 buttonId) {
  // The comparison comes first here, so the loop only ends when it finds the button.
  for (s32 i = 0; i < mKartsDisplayType ? 2 : 1; i++) {
    for (s32 j = 0; j < mRowCount; j++) {
      PushButton* button = getExternalControl(mKartsDisplayType, j, i);
      if (buttonId == button->mButtonId) {
        return button;
      }
    }
  }
  return nullptr;
}

void KartSelect::initButtonMachine(PushButton* button, s32 vehicleId) {
  button->mButtonId = vehicleId;
  if (vehicleId == BUTTON_NONE) {
    button->resetMsg();
    button->setPaneVisibility("chara", false);
    button->setPaneVisibility("chara_shadow", false);
    button->setPaneVisibility("chara_c_down", false);
    button->setPaneVisibility("chara_light_01", false);
    button->setPaneVisibility("chara_light_02", false);
  } else {
    button->resetMsg();
    button->setPaneVisibility("chara", true);
    button->setPaneVisibility("chara_shadow", true);
    button->setPaneVisibility("chara_c_down", true);
    button->setPaneVisibility("chara_light_01", true);
    button->setPaneVisibility("chara_light_02", true);
    button->setPlayerBitfield(mActivePlayerBitfield);
  }
}

void KartSelect::randomizeCPUVehicles() {
  u8 playerCount = GetLocalPlayerCount();
  s32 cpuCount = GetActiveRacedataPlayers() - playerCount;
  Util::Random random;
  s32 restriction = VEHICLE_RESTRICTION_NONE;
  switch (getSectionId()) {
  case SECTION_SINGLE_P_FROM_MENU:
  case SECTION_SINGLE_P_TT_CHANGE_CHARA:
  case SECTION_SINGLE_P_TT_CHANGE_COURSE:
  case SECTION_LOCAL_MULTIPLAYER:
    restriction = getSectionParams()->mKartsDisplayType;
    break;
  }
  for (u8 i = playerCount; i < static_cast<u8>(cpuCount + playerCount); i++) {
    if (getRaceConfig()->mMenuScenario.playerAt(i).mPlayerType ==
        ::System::RaceConfig::Player::TYPE_CPU) {
      s32 weightClass = getCharacterWeightClass(
          getRaceConfig()->mMenuScenario.playerAt(i).mCharacterId);
      u32 vehicleCount = getVehicleCount(weightClass);
      s32 vehicleId = getVehicles(weightClass)[random.nextU32(vehicleCount)];
      while (true) {
        if (isVehicleAvailable(vehicleId, restriction)) {
          break;
        }
        vehicleId = getVehicles(weightClass)[random.nextU32(vehicleCount)];
      }
      getRaceConfig()->mMenuScenario.playerAt(i).mVehicleId =
          static_cast< ::System::VehicleId>(vehicleId);
    }
  }
}

static inline u16 getCPUCount(const ::System::RawCompetitionFile* file) {
  return file->rkco.cpuCount < 11 ? file->rkco.cpuCount : static_cast<u16>(11);
}

//! Returns 0xff for a random vehicle.
static inline s32 getCPUVehicle(const ::System::RawCompetitionFile* file,
                                s32 idx) {
  return reinterpret_cast<const u8&>(file->rkco.cpuCombos[idx].vehicleId);
}

void KartSelect::setCompetitionCPUVehicles() {
  ::System::CompetitionWrapper competition;
  ::System::ptr_Nwc24Manager->getCompetition(&competition);
  randomizeCPUVehicles();
  for (s32 i = 0; i < getCPUCount(competition.fileRaw); i++) {
    if (getCPUVehicle(competition.fileRaw, i) != 0xff) {
      getRaceConfig()->mMenuScenario.playerAt(i + 1).mVehicleId =
          static_cast< ::System::VehicleId>(
              getCPUVehicle(competition.fileRaw, i));
    }
  }
}

void KartSelect::beforeEntranceAnimations() {
  if (mAnimDirection == ANIM_NEXT) {
    mVehicleModel.setAnimationType(mPrevPageId);
  } else {
    mVehicleModel.setAnimationType(getNextPage());
  }
}

void KartSelect::beforeExitAnimations() {
  if (mAnimDirection == ANIM_NEXT) {
    mVehicleModel.setAnimationType(getNextPage());
  } else {
    mVehicleModel.setAnimationType(mPrevPageId);
  }
}

} // namespace Pages

void ButtonMachine::onUpdate() {
  Pages::ModelRenderer* modelRenderer = Pages::getModelRenderer();
  if (mHasPicture) {
    modelRenderer->setModelVisibility(0, true, true);
  } else if (Pages::isModelVisible(modelRenderer)) {
    mHasPicture = showPicture();
    modelRenderer->setModelVisibility(0, true, true);
  } else {
    modelRenderer->setModelVisibility(0, false, false);
  }
}

void ButtonMachine::initSelf() {
  mHasPicture = false;
  if (mLayout.getPaneByName("hatena")) {
    setPaneVisibility("hatena", true);
  }
  const char* panes[] = {
      "chara",        "chara_00",       "chara_01",       "chara_shadow",
      "chara_c_down", "chara_light_01", "chara_light_02",
  };
  for (s32 i = 0; i < 7; i++) {
    if (mLayout.getPaneByName(panes[i])) {
      setPaneVisibility(panes[i], false);
    }
  }
}

static inline s32 getButtonId(const PushButton* button) {
  return button->mButtonId;
}

bool ButtonMachine::showPicture() {
  s32 characterId = getSectionParams()->mCharacters[0];
  if (mLayout.getPaneByName("hatena")) {
    setPaneVisibility("hatena", true);
  }
  s32 modelIdx = -1;
  for (s32 i = 0; i < 12; i++) {
    if (getButtonId(this) == getVehicleForCharacter(characterId, i) &&
        MenuModelMgr::sInstance->mKartModels->getModel(0, static_cast<u8>(i))
                ->mFlags &
            MenuKartModel::FLAG_LOCKED) {
      modelIdx = i;
      break;
    }
  }
  const char* panes[] = {
      "chara",        "chara_00",       "chara_01",       "chara_shadow",
      "chara_c_down", "chara_light_01", "chara_light_02",
  };
  if (modelIdx == -1) {
    for (s32 i = 0; i < 7; i++) {
      if (mLayout.getPaneByName(panes[i])) {
        setPaneVisibility(panes[i], false);
      }
    }
    return false;
  }
  const GXTexObj* texObj = MenuModelMgr::sInstance
                                ->getKartTexture(0, static_cast<u8>(modelIdx))
                                ->getTextureObject();
  if (texObj) {
    nw4r::lyt::TexMap texMap;
    texMap.Set(*texObj);
    texMap.SetPalette(nullptr);
    for (s32 i = 0; i < 7; i++) {
      if (mLayout.getPaneByName(panes[i])) {
        setPaneVisibility(panes[i], true);
        mPicture = dynamicCast<nw4r::lyt::Picture>(
            mLayout.getPaneByName(panes[i]));
        mPicture->GetMaterial()->SetTexMap(0, texMap);
      }
    }
    if (mLayout.getPaneByName("hatena")) {
      setPaneVisibility("hatena", false);
    }
  }
  return true;
}

namespace Pages {

int KartSelect::getPlayerBitfield() const { return mPlayerBitfield; }

KartSelect::~KartSelect() {}

} // namespace Pages
} // namespace UI
