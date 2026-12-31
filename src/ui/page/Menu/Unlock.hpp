#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/Unlock.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>

namespace UI {

namespace Pages {

//_sinit_ at 808551ec
class Unlock : public Menu { //ID 0xCD
public:
    static const PageId id = PAGE_UNLOCK;
    Unlock()
        : Menu(1, 2, 0, 2), mControlCount(0),
          mOnButtonClickHandler(this, &Unlock::onButtonClick),
          mOnButtonSelectHandler(this, &Unlock::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &Unlock::onButtonDeselect),
          mOnBackPressHandler(this, &Unlock::onBackPress),
          mOnStartPressHandler(this, &Unlock::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //8062be24
    ~Unlock() override; //80855130 vtable 808da4d0
    void onInit() override; //0x28 80853e18
    void onActivate() override; //0x30 80854104
    void afterControlUpdate() override; //0x4c 80854320
    NW4R_UT_RTTI_DECL(Unlock);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64 80854748
    int getActivePlayerBitfield() const override; //0x68 808550c4
    int getPlayerBitfield() const override; //0x6C 808550bc
    ManipulatorManager& getManipulatorManager() override; //0x70 80855128
    UIControl* createExternalControl(u32 externControlId) override; //0x84 80853e30
    UIControl* createControl(u32 controlId) override; //0x88 80853ec0
    void setButtonHandlers(PushButton& button) override; //0x8C 808550cc

    void onButtonClick(PushButton& button, u32 hudSlotId); //8085447c
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //8085474c
    void onBackPress(u32 hudSlotId); //80854750
    void setTitleBMG(u32 unlockIdx); //80854754
    void prepareControls(u32 unlockIdx); //80854810
    void setMessageWindowMessage(CharacterId character, KartId kart); //80854e00 ids set to -1 if the other is unlocked
    void setModels(CharacterId character, KartId kart); //80854b40 same as above

    static Page* getPageById(PageId id = PAGE_UNLOCK); //80853cb8
    //onButtonClick     vtable = 0x808bcff4 function = 8085447c
    //onButtonSelect    vtable = 0x808bcff4 offset   = 0x64
    //onButtonDeselect  vtable = 0x808bcff4 function = 8085474c
    //onBackPress       vtable = 0x808bcfe8 function = 80854750
    //onStartPress      vtable = 0x808bcfe8 offset   = 0x7c
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<Unlock, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<Unlock, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<Unlock, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<Unlock, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<Unlock, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

    MessageWindowControl mMessageWindowControl; //0x6c4
    DriverModelControl mDriverModelControl; //0x838
    VehicleModelControl mVehicleModelControl; //0x9c0
    u8 unk_0xb44[8]; //0xb44
    LayoutUIControl mCupIcon; //0xb4c
};//total size 0xcc0
static_assert(sizeof(Unlock) == 0xcc0);

}//namespace Pages

} // namespace UI
