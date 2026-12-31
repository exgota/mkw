#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/LicenseRecords.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>

namespace UI {

//_sinit_ at 8085ffc0
namespace Pages {

class LicenseRecords : public Menu { //ID 0xCE ID 0xD0 ID 0xD1 ID 0xD2
public:
    static const PageId id = PAGE_OVERALL_RECORDS;
    LicenseRecords()
        : Menu(1, 0, 0, 2), mControlCount(0),
          mOnButtonClickHandler(this, &LicenseRecords::onButtonClick),
          mOnButtonSelectHandler(this, &LicenseRecords::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &LicenseRecords::onButtonDeselect),
          mOnBackPressHandler(this, &LicenseRecords::onBackPress),
          mOnStartPressHandler(this, &LicenseRecords::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //8062c0f4
    ~LicenseRecords() override; //8085ff34 vtable 808daeb0
    void onInit() override; //0x28 8085f1bc
    void onActivate() override; //0x30 8085f470
    void afterControlUpdate() override; //0x4c 8085f4dc
    NW4R_UT_RTTI_DECL(LicenseRecords);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64 8085f5bc
    int getActivePlayerBitfield() const override; //0x68 8085fec8
    int getPlayerBitfield() const override; //0x6C 8085fec0
    ManipulatorManager& getManipulatorManager() override; //0x70 8085ff2c
    UIControl* createExternalControl(u32 externControlId); //0x84 8085f264
    UIControl* createControl(u32 controlId) override; //0x88 8085f310
    void setButtonHandlers(PushButton& button) override; //0x8C 8085fed0

    void onButtonClick(PushButton& button, u32 hudSlotId);
    void onButtonDeselect(PushButton& button, u32 hudSlotId);
    void onBackPress(u32 hudSlotId);
    static Page* getPageById(PageId id = PAGE_OVERALL_RECORDS); //8085f0ac
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<LicenseRecords, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<LicenseRecords, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<LicenseRecords, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<LicenseRecords, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<LicenseRecords, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0
}; //0x6c4
static_assert(sizeof(LicenseRecords) == 0x6c4);
}//namespace Pages

} // namespace UI
