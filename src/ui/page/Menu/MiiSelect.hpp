#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/MiiSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/ctrl/SheetSelect.hpp>
#include <ui/ctrl/TabControl.hpp>

namespace UI {

//_sinit_ at 80849570
class MiiName : public LayoutUIControl {
public:
    ~MiiName() override {} //80626640 vtable 808d9a58
    void initSelf() override; //0x18 80849284
    NW4R_UT_RTTI_DECL(MiiName);
    const char* getTypeName() const override; //0x2c 80847e34

    s32 mHudSlotId; //0x174 the player whose color the name has
};
static_assert(sizeof(MiiName) == 0x178);

namespace Pages {
class MiiSelect : public Menu { //ID 0x60
public:
    static const PageId id = PAGE_MII_SELECT;
    MiiSelect()
        : Menu(10, 3, 2201, 2), mControlCount(0),
          mOnButtonClickHandler(this, &MiiSelect::onButtonClick),
          mOnButtonSelectHandler(this, &MiiSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &MiiSelect::onButtonDeselect),
          mOnBackPressHandler(this, &MiiSelect::onBackPress),
          mOnStartPressHandler(this, &MiiSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //8062635c
    ~MiiSelect() override; //80849450 vtable 808d99c0
    void onInit() override; //0x28 80847e40
    void onActivate() override; //0x30 80848568
    void onDeactivate() override; //0x34 80848bd4
    void afterControlUpdate() override; //0x4c 808487e8
    NW4R_UT_RTTI_DECL(MiiSelect);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64  80848ae8
    int getActivePlayerBitfield() const override; //0x68 808481cc
    int getPlayerBitfield() const override; //0x6C 80849448
    ManipulatorManager& getManipulatorManager() override; //0x70 80848044
    UIControl* createExternalControl(u32 externControlId) override; //0x84 8084804c
    UIControl* createControl(u32 controlId) override; //0x88 80848230
    void setButtonHandlers(PushButton& button) override; //0x8C 808481d4

    void onButtonClick(PushButton& button, u32 hudSlotId); //808487ec
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //80848b58
    void onBackPress(u32 hudSlotId); //80848b60
    void onRightArrowPress(SheetSelectControl& control, u32 hudSlotId); //80848be8
    void onLeftArrowPress(SheetSelectControl& control, u32 hudSlotId); //80848d40
    void onTabButtonClick(TabControl& control, u32 hudSlotId, u32 optionId); //80848e44
    static MiiSelect* getPageById(PageId id = PAGE_MII_SELECT); //80847d24

    void setMiiIcons(u8 firstMiiIdx); //80848f94
    int getCurTabMiiCount() const; //80849234 depends on current tab category
    //onButtonClick    vtable = 0x808bd06c function = 808487ec
    //onButtonSelect   vtable = 0x808bd06c offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd06c function = 80848b58
    //onBackPress      vtable = 0x808bd060 function = 80848b60
    //onStartPress     vtable = 0x808bd060 offset   = 0x7c call is virtual
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    s32 mControlCount; //0x654
    PtmfHolder_2A<MiiSelect, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<MiiSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<MiiSelect, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<MiiSelect, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<MiiSelect, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

    SheetSelectControl mSheetSelectControl; //0x6c4
    TabControl mTabControl; //0xbfc
    PtmfHolderBase_2A<void, SheetSelectControl&, u32>* mOnRightArrowPressHandler;  //0xd88 80848be8
    PtmfHolderBase_2A<void, SheetSelectControl&, u32>* mOnLeftArrowPressHandler;  //0xd8c 80848d40
    PtmfHolderBase_3A<void, TabControl&, u32, u32>* mOnTabButtonClick;  //0xd90 80848e44
    s32 mClickedButtonId; //0xD94 -1 without one
    s32 mFirstMiiIdx; //0xd98, +10 per page since 10 miis per page
    s32 mTabId; //0xD9C 0 for wii console, 1 for guest
    s32 mActiveHudSlotId; //0xda0 80847e6c
    s32 mLocalPlayerCount; //0xDA4
    MiiName mMiiName; //0xDA8
}; //0xf20
static_assert(sizeof(MiiSelect) == 0xf20);
}//namespace Pages

} // namespace UI
