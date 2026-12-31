#pragma once

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/Menu/CtrlMenuMission.hpp>

// Menu pages of the unused mission mode.

namespace UI {
namespace Pages {

class MissionTutorial : public Menu {
public:
    static const PageId id = PAGE_MISSION_TUTORIAL;
    MissionTutorial()
        : Menu(0, 2, 0, 2), mControlCount(0),
          mOnButtonClickHandler(this, &MissionTutorial::onButtonClick),
          mOnButtonSelectHandler(this, &MissionTutorial::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &MissionTutorial::onButtonDeselect),
          mOnBackPressHandler(this, &MissionTutorial::onBackPress),
          mOnStartPressHandler(this, &MissionTutorial::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } // 8062af88
    ~MissionTutorial() override; // vtable 808da170
    NW4R_UT_RTTI_DECL(MissionTutorial);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override;
    int getActivePlayerBitfield() const override;
    int getPlayerBitfield() const override;
    ManipulatorManager& getManipulatorManager() override;
    UIControl* createControl(u32 controlId) override;
    void setButtonHandlers(PushButton& button) override;

    void onButtonClick(PushButton& button, u32 hudSlotId); // 80851fe0
    void onButtonDeselect(PushButton& button, u32 hudSlotId); // 80851ff8
    void onBackPress(u32 hudSlotId); // 80851ffc

    ControlsManipulatorManager mControlsManipulatorManager; // 0x430
    u32 mControlCount; // 0x654
    PtmfHolder_2A<MissionTutorial, void, PushButton&, u32> mOnButtonClickHandler; // 0x658
    PtmfHolder_2A<MissionTutorial, void, PushButton&, u32> mOnButtonSelectHandler; // 0x66c
    PtmfHolder_2A<MissionTutorial, void, PushButton&, u32> mOnButtonDeselectHandler; // 0x680
    PtmfHolder_1A<MissionTutorial, void, u32> mOnBackPressHandler; // 0x694
    PtmfHolder_1A<MissionTutorial, void, u32> mOnStartPressHandler; // 0x6a8
    u32 mActivePlayerBitfield; // 0x6bc
    u32 mPlayerBitfield; // 0x6c0
    s32 mMessageId; // 0x6c4
    MessageWindowControl mMessageWindow; // 0x6c8
};
static_assert(sizeof(MissionTutorial) == 0x83c);

} // namespace Pages
} // namespace UI
