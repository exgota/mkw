#pragma once

#include <ui/UITypes.hpp>
#include <system/MissionTable.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/Menu/CtrlMenuMission.hpp>

// Menu pages of the unused mission mode.

namespace UI {

namespace Pages {

class MissionLevelSelect : public Menu {
public:
    static const PageId id = PAGE_MISSION_LEVEL_SELECT_UNUSED;
    MissionLevelSelect()
        : Menu(0, 2, 3700, 2), mControlCount(0),
          mOnButtonClickHandler(this, &MissionLevelSelect::onButtonClick),
          mOnButtonSelectHandler(this, &MissionLevelSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &MissionLevelSelect::onButtonDeselect),
          mOnBackPressHandler(this, &MissionLevelSelect::onBackPress),
          mOnStartPressHandler(this, &MissionLevelSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } // 80629f30
    ~MissionLevelSelect() override; // 80843bdc vtable 808d96b8
    void onInit() override; // 808438c4
    void onActivate() override; // 80843998
    void onDeactivate() override; // 80843a74
    void beforeEntranceAnimations() override; // 80843ac0
    void beforeExitAnimations() override; // 80843b14
    void afterControlUpdate() override; // 808439e0
    NW4R_UT_RTTI_DECL(MissionLevelSelect);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; // 80843a60
    int getActivePlayerBitfield() const override; // 80843b70
    int getPlayerBitfield() const override; // 80843b68
    ManipulatorManager& getManipulatorManager() override; // 80843bd4
    UIControl* createExternalControl(u32 externControlId) override; // 808438fc
    UIControl* createControl(u32 controlId) override; // 80843904
    void setButtonHandlers(PushButton& button) override; // 80843b78

    void onButtonClick(PushButton& button, u32 hudSlotId); // 80843a4c
    void onButtonDeselect(PushButton& button, u32 hudSlotId); // 80843a64
    void onBackPress(u32 hudSlotId); // 80843a68
    void updateStageList(CtrlMenuMRLevelSelectLevel& levelSelect, PushButton& button, u32 hudSlotId); // 808439e4
    void loadNextPage(CtrlMenuMRLevelSelectLevel& levelSelect, PushButton& button, u32 hudSlotId); // 808439f0
    static MissionLevelSelect* getPageById(PageId pageId = PAGE_MISSION_LEVEL_SELECT_UNUSED); // 808437b4

    ControlsManipulatorManager mControlsManipulatorManager; // 0x430
    u32 mControlCount; // 0x654
    PtmfHolder_2A<MissionLevelSelect, void, PushButton&, u32> mOnButtonClickHandler; // 0x658
    PtmfHolder_2A<MissionLevelSelect, void, PushButton&, u32> mOnButtonSelectHandler; // 0x66c
    PtmfHolder_2A<MissionLevelSelect, void, PushButton&, u32> mOnButtonDeselectHandler; // 0x680
    PtmfHolder_1A<MissionLevelSelect, void, u32> mOnBackPressHandler; // 0x694
    PtmfHolder_1A<MissionLevelSelect, void, u32> mOnStartPressHandler; // 0x6a8
    u32 mActivePlayerBitfield; // 0x6bc
    u32 mPlayerBitfield; // 0x6c0
    CtrlMenuMRLevelSelectLevel mLevelSelect; // 0x6c4
    CtrlMenuMRLevelSelectStage mStageList; // 0x1c94
};
static_assert(sizeof(MissionLevelSelect) == 0x29ac);

class MissionSelectSub : public Menu {
public:
    static const PageId id = PAGE_MISSION_SELECT_SUB;
    MissionSelectSub()
        : Menu(0, 2, 3701, 2), mControlCount(0),
          mOnButtonClickHandler(this, &MissionSelectSub::onButtonClick),
          mOnButtonSelectHandler(this, &MissionSelectSub::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &MissionSelectSub::onButtonDeselect),
          mOnBackPressHandler(this, &MissionSelectSub::onBackPress),
          mOnStartPressHandler(this, &MissionSelectSub::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } // 8062a3e8
    ~MissionSelectSub() override; // 808446c0 vtable 808d97e8
    void onInit() override; // 808443c8
    void onDeactivate() override; // 80844608
    void beforeEntranceAnimations() override; // 8084447c
    void beforeExitAnimations() override; // 808445b4
    void afterControlUpdate() override; // 8084449c
    NW4R_UT_RTTI_DECL(MissionSelectSub);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; // 8084455c
    int getActivePlayerBitfield() const override; // 8084465c
    int getPlayerBitfield() const override; // 80844654
    ManipulatorManager& getManipulatorManager() override { return mControlsManipulatorManager; } // 807e73a0
    UIControl* createExternalControl(u32 externControlId) override; // 808443dc
    UIControl* createControl(u32 controlId) override; // 808443e4
    void setButtonHandlers(PushButton& button) override; // 80844664

    void onButtonClick(PushButton& button, u32 hudSlotId); // 80844500
    void onButtonDeselect(PushButton& button, u32 hudSlotId); // 80844560
    void onBackPress(u32 hudSlotId); // 80844564
    void updateBottomText(CtrlMenuMRStageSelectStage& stageSelect, PushButton& button, u32 hudSlotId); // 808444a0
    void loadNextPage(CtrlMenuMRStageSelectStage& stageSelect, PushButton& button, u32 hudSlotId); // 808444a4
    static MissionSelectSub* getPageById(PageId pageId = PAGE_MISSION_SELECT_SUB); // 808442b8

    ControlsManipulatorManager mControlsManipulatorManager; // 0x430
    u32 mControlCount; // 0x654
    PtmfHolder_2A<MissionSelectSub, void, PushButton&, u32> mOnButtonClickHandler; // 0x658
    PtmfHolder_2A<MissionSelectSub, void, PushButton&, u32> mOnButtonSelectHandler; // 0x66c
    PtmfHolder_2A<MissionSelectSub, void, PushButton&, u32> mOnButtonDeselectHandler; // 0x680
    PtmfHolder_1A<MissionSelectSub, void, u32> mOnBackPressHandler; // 0x694
    PtmfHolder_1A<MissionSelectSub, void, u32> mOnStartPressHandler; // 0x6a8
    u32 mActivePlayerBitfield; // 0x6bc
    u32 mPlayerBitfield; // 0x6c0
    CtrlMenuMRStageSelectLevel mLevelSelect; // 0x6c4
    CtrlMenuMRStageSelectStage mStageSelect; // 0x149c
    u8 _2b10[0x2b14 - 0x2b10];
};
static_assert(sizeof(MissionSelectSub) == 0x2b14);

//! One mission of a level, as listed in mission_ui_single.bin.
struct MissionMenuEntry {
    s16 mMissionIndex; // 0x00, row in the mission table, negative without a mission
    s16 mTitleMessageId; // 0x02
    s16 mInstructionMessageId; // 0x04
    s16 mTutorialMessageId; // 0x06, -1 without a tutorial
    s16 mDriftOption; // 0x08, 0: the player picks the drift type, 1 or 2: it is fixed
};
static_assert(sizeof(MissionMenuEntry) == 0xa);

class MissionInformationPrompt : public Menu {
public:
    static const PageId id = PAGE_MISSION_INFORMATION_PROMPT;
    MissionInformationPrompt()
        : Menu(2, 1, 0, 2), mControlCount(0),
          mOnButtonClickHandler(this, &MissionInformationPrompt::onButtonClick),
          mOnButtonSelectHandler(this, &MissionInformationPrompt::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &MissionInformationPrompt::onButtonDeselect),
          mOnBackPressHandler(this, &MissionInformationPrompt::onBackPress),
          mOnStartPressHandler(this, &MissionInformationPrompt::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } // 8062a9c4
    ~MissionInformationPrompt() override; // 808436f0 vtable 808d9620
    void onInit() override; // 80842b88
    void onActivate() override; // 80842ec0
    void afterControlUpdate() override; // 80842fb4
    NW4R_UT_RTTI_DECL(MissionInformationPrompt);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; // 80843384
    int getActivePlayerBitfield() const override; // 80842fac
    int getPlayerBitfield() const override; // 80843684
    ManipulatorManager& getManipulatorManager() override; // 808436e8
    UIControl* createExternalControl(u32 externControlId) override; // 80842dac
    UIControl* createControl(u32 controlId) override; // 80842e50
    void setButtonHandlers(PushButton& button) override; // 8084368c

    void onButtonClick(PushButton& button, u32 hudSlotId); // 80842fb8
    void onButtonDeselect(PushButton& button, u32 hudSlotId); // 80843398
    void onBackPress(u32 hudSlotId); // 8084339c
    void setMission(s32 missionIndex); // 808433a8
    static MissionInformationPrompt* getPageById(PageId pageId = PAGE_MISSION_INFORMATION_PROMPT); // 80842a78

    ControlsManipulatorManager mControlsManipulatorManager; // 0x430
    u32 mControlCount; // 0x654
    PtmfHolder_2A<MissionInformationPrompt, void, PushButton&, u32> mOnButtonClickHandler; // 0x658
    PtmfHolder_2A<MissionInformationPrompt, void, PushButton&, u32> mOnButtonSelectHandler; // 0x66c
    PtmfHolder_2A<MissionInformationPrompt, void, PushButton&, u32> mOnButtonDeselectHandler; // 0x680
    PtmfHolder_1A<MissionInformationPrompt, void, u32> mOnBackPressHandler; // 0x694
    PtmfHolder_1A<MissionInformationPrompt, void, u32> mOnStartPressHandler; // 0x6a8
    u32 mActivePlayerBitfield; // 0x6bc
    u32 mPlayerBitfield; // 0x6c0
    MissionMenuEntry** mLevels; // 0x6c4
    MessageWindowControl mMessageWindow; // 0x6c8
    s32 mMissionId; // 0x83c
    s32 mLevelId; // 0x840
    PushButton mOkButton; // 0x844
    PushButton mCancelButton; // 0xa98
    ::System::MissionTable* mMissionTable; // 0xcec
    ::System::MissionRecord mMission; // 0xcf0
};
static_assert(sizeof(MissionInformationPrompt) == 0xd60);

class MissionDriftSelect : public Menu {
public:
    static const PageId id = PAGE_DRIFT_SELECT_WITH_ONE_OPTION;
    MissionDriftSelect()
        : Menu(1, 1, 3305, 2), mControlCount(0),
          mOnButtonClickHandler(this, &MissionDriftSelect::onButtonClick),
          mOnButtonSelectHandler(this, &MissionDriftSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &MissionDriftSelect::onButtonDeselect),
          mOnBackPressHandler(this, &MissionDriftSelect::onBackPress),
          mOnStartPressHandler(this, &MissionDriftSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } // 8062ac9c
    ~MissionDriftSelect() override; // 808441f8 vtable 808d9750
    void onInit() override; // 80843e00
    void onActivate() override; // 80843f6c
    void onDeactivate() override; // 80844180
    void afterControlUpdate() override; // 80844050
    NW4R_UT_RTTI_DECL(MissionDriftSelect);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; // 80844138
    int getActivePlayerBitfield() const override; // 8084418c
    int getPlayerBitfield() const override; // 80844184
    ManipulatorManager& getManipulatorManager() override; // 808441f0
    UIControl* createExternalControl(u32 externControlId) override; // 80843e70
    UIControl* createControl(u32 controlId) override; // 80843efc
    void setButtonHandlers(PushButton& button) override; // 80844194

    void onButtonClick(PushButton& button, u32 hudSlotId); // 80844054
    void onButtonDeselect(PushButton& button, u32 hudSlotId); // 80844170
    void onBackPress(u32 hudSlotId); // 80844174

    ControlsManipulatorManager mControlsManipulatorManager; // 0x430
    u32 mControlCount; // 0x654
    PtmfHolder_2A<MissionDriftSelect, void, PushButton&, u32> mOnButtonClickHandler; // 0x658
    PtmfHolder_2A<MissionDriftSelect, void, PushButton&, u32> mOnButtonSelectHandler; // 0x66c
    PtmfHolder_2A<MissionDriftSelect, void, PushButton&, u32> mOnButtonDeselectHandler; // 0x680
    PtmfHolder_1A<MissionDriftSelect, void, u32> mOnBackPressHandler; // 0x694
    PtmfHolder_1A<MissionDriftSelect, void, u32> mOnStartPressHandler; // 0x6a8
    u32 mActivePlayerBitfield; // 0x6bc
    u32 mPlayerBitfield; // 0x6c0
    CtrlMenuMovieButton mDriftButton; // 0x6c4 (automatic only)
    s32 mDriftOption; // 0x930
    MessageWindowControl mMessageWindow; // 0x934
};
static_assert(sizeof(MissionDriftSelect) == 0xaa8);

} // namespace Pages

} // namespace UI
