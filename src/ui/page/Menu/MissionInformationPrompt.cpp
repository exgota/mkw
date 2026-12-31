#include <ui/page/Menu/Mission.hpp>

#include <system/RaceConfig.hpp>
#include <system/ResourceManager.hpp>
#include <ui/ctrl/CtrlRace/RaceAccess.hpp>
#include <ui/page/Menu/MissionTutorial.hpp>

class GameScene;
extern "C" GameScene* getGameScene();
//! Returns the page that asks for the drift type before a mission.
extern "C" UI::Pages::MissionDriftSelect* fn_1_33393C(UI::PageId id);
//! Returns the page with the tutorial of a mission.
extern "C" UI::Pages::MissionTutorial* fn_1_341998(UI::PageId id);

namespace UI {
namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(MissionInformationPrompt, Menu);

enum {
  LEVEL_COUNT = 8,
  MISSIONS_PER_LEVEL = 8,
};

enum {
  BUTTON_OK,
  BUTTON_TUTORIAL,

  BUTTON_BACK = -100,
};

static const char* BUTTON_NAMES[] = {"ButtonOK", "ButtonTutorial"};

MissionInformationPrompt* MissionInformationPrompt::getPageById(PageId pageId) {
  return dynamicCast<MissionInformationPrompt>(
      dynamicCast<Menu>(getSection()->mPages[pageId]));
}

inline s32 countRecords(const ::System::MissionFile* file) {
  return file ? file->mRecordCount : 0;
}

inline const ::System::MissionRecord&
getRecord(const ::System::MissionFile* file, u16 index) {
  return file->mRecords[index];
}

inline u16 getRunFile(const ::System::CompetitionSettings& settings) {
  return settings.mrFile;
}

void MissionInformationPrompt::onInit() {
  MissionMenuEntry* entries = static_cast<MissionMenuEntry*>(
      ::System::ResourceManager::getInstance()->getFile(
          2, "parameter/mission_ui_single.bin", nullptr));
  mLevels = new MissionMenuEntry*[LEVEL_COUNT];
  for (s32 i = 0; i < LEVEL_COUNT; i++) {
    mLevels[i] = &entries[i * MISSIONS_PER_LEVEL];
  }
  mHasBackButton = true;

  mMissionTable = new ::System::MissionTable;
  mMissionTable->load(
      reinterpret_cast<EGG::Heap**>(getGameScene())[0xc98 / 4]);

  ::System::CompetitionSettings current =
      getRaceConfig()->mRaceScenario.mCompetitionSettings;
  mMissionId = 0;
  mLevelId = 0;
  for (s32 level = 0; level < LEVEL_COUNT; level++) {
    for (s32 mission = 0; mission < MISSIONS_PER_LEVEL; mission++) {
      s32 index = mLevels[level][mission].mMissionIndex;
      if (index >= 0 && index < countRecords(mMissionTable->mFile) &&
          getRecord(mMissionTable->mFile, index).mMissionRunFile ==
              getRunFile(current)) {
        mMissionId = mission;
        mLevelId = level;
        break;
      }
    }
  }

  Menu::onInit();
}

UIControl* MissionInformationPrompt::createExternalControl(
    u32 externControlId) {
  PushButton* button =
      externControlId == BUTTON_OK ? &mOkButton : &mCancelButton;
  addControl(mControlCount++, button, 0);
  button->load("button", "MissionInstruction", BUTTON_NAMES[externControlId],
               mActivePlayerBitfield, false, false);
  return button;
}

UIControl* MissionInformationPrompt::createControl(u32 controlId) {
  addControl(mControlCount++, &mMessageWindow, 0);
  mMessageWindow.load("message_window", "MessageWindowHalf",
                      "MessageWindowHalfMR");
  mMessageWindow.setMessage(0);
  return &mMessageWindow;
}

void MissionInformationPrompt::onActivate() {
  selectButton(mOkButton);

  const MissionMenuEntry& entry = mLevels[mLevelId][mMissionId];
  mText.mIntToPass[0] = mLevelId + 1;
  mText.mIntToPass[1] = mMissionId + 1;
  mTitleBmg = entry.mTitleMessageId;
  mMessageWindow.setMessage(entry.mInstructionMessageId, &mText);

  if (entry.mTutorialMessageId == -1) {
    mCancelButton.setPlayerBitfield(0);
    mCancelButton.mIsHidden = true;
  } else {
    mCancelButton.setPlayerBitfield(getActivePlayerBitfield());
    mCancelButton.mIsHidden = false;
    mCancelButton.setMessage(entry.mTutorialMessageId, &mText);
  }

  Menu::onActivate();
}

int MissionInformationPrompt::getActivePlayerBitfield() const {
  return mActivePlayerBitfield;
}

void MissionInformationPrompt::afterControlUpdate() {}

// The records are copied with two-byte alignment here.
#pragma push
#pragma legacy_struct_alignment on

//! A mission record as plain words, so that it is copied as one block.
struct MissionBlock {
  u32 words[sizeof(::System::MissionRecord) / sizeof(u32)];
};

inline void applyMission(const MissionBlock& block,
                         const ::System::MissionRecord& record) {
  const ::System::CompetitionSettings& settings =
      reinterpret_cast<const ::System::CompetitionSettings&>(block);
  getRaceConfig()->mMenuScenario.mSettings.mEngineClass = settings.engineClass;
  getRaceConfig()->mMenuScenario.mSettings.mCourseId =
      static_cast< ::System::CourseId>(settings.courseId);
  getRaceConfig()->mMenuScenario.playerAt(0).mCharacterId =
      static_cast< ::System::CharacterId>(settings.characterId);
  getRaceConfig()->mMenuScenario.playerAt(0).mVehicleId =
      static_cast< ::System::VehicleId>(settings.vehicleId);
  reinterpret_cast<MissionBlock&>(
      getRaceConfig()->mMenuScenario.mCompetitionSettings) =
      reinterpret_cast<const MissionBlock&>(record);
}

void MissionInformationPrompt::onButtonClick(PushButton& button,
                                             u32 hudSlotId) {
  const MissionMenuEntry& entry = mLevels[mLevelId][mMissionId];
  switch (button.mButtonId) {
  case BUTTON_BACK:
    loadPrevPage(button);
    break;
  case BUTTON_OK: {
    const ::System::MissionRecord& record =
        mMissionTable->getRecord(static_cast<u8>(entry.mMissionIndex));
    MissionBlock block = reinterpret_cast<const MissionBlock&>(record);
    applyMission(block, record);
    s32 driftOption = entry.mDriftOption;
    switch (driftOption) {
    case 1:
    case 2:
      fn_1_33393C(PAGE_DRIFT_SELECT_WITH_ONE_OPTION)->mDriftOption =
          driftOption;
      loadNextPageById(PAGE_DRIFT_SELECT_WITH_ONE_OPTION, button);
      break;
    case 0:
      loadNextPageById(PAGE_DRIFT_SELECT, button);
      break;
    }
    break;
  }
  case BUTTON_TUTORIAL: {
    s32 messageId = entry.mTutorialMessageId;
    fn_1_341998(PAGE_MISSION_TUTORIAL)->mMessageId = messageId;
    loadNextPageWithDelayById(PAGE_MISSION_TUTORIAL, 0.0f);
    break;
  }
  }
}

void MissionInformationPrompt::onExternalButtonSelect(PushButton& button,
                                                      u32 hudSlotId) {
  if (button.mButtonId == BUTTON_BACK) {
    loadPrevPage(button);
  }
}

void MissionInformationPrompt::onButtonDeselect(PushButton& button,
                                                u32 hudSlotId) {}

void MissionInformationPrompt::onBackPress(u32 hudSlotId) {
  loadPrevPageWithDelay(0.0f);
}

void MissionInformationPrompt::setMission(s32 missionIndex) {
  MissionBlock block;
  const ::System::MissionRecord& record =
      mMissionTable->getRecord(missionIndex);
  block = reinterpret_cast<const MissionBlock&>(record);
  applyMission(block, record);
}

#pragma pop

int MissionInformationPrompt::getPlayerBitfield() const {
  return mPlayerBitfield;
}

void MissionInformationPrompt::setButtonHandlers(PushButton& button) {
  button.setOnClickHandler(mOnButtonClickHandler, false);
  button.setOnSelectHandler(mOnButtonSelectHandler);
  button.setOnDeselectHandler(mOnButtonDeselectHandler);
}

ManipulatorManager& MissionInformationPrompt::getManipulatorManager() {
  return mControlsManipulatorManager;
}

MissionInformationPrompt::~MissionInformationPrompt() {}

} // namespace Pages
} // namespace UI
