#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/GPClassSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/page/Menu/Menu.hpp>

namespace UI {

//_sinit_ at 808401d0
namespace Pages {
class GPClassSelect : public Menu { //ID 0x6a
public:
    static const PageId id = PAGE_GP_CLASS_SELECT;
    GPClassSelect()
        : Menu(4, 1, 3401, 2), mControlCount(0),
          mOnButtonClickHandler(this, &GPClassSelect::onButtonClick),
          mOnButtonSelectHandler(this, &GPClassSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &GPClassSelect::onButtonDeselect),
          mOnBackPressHandler(this, &GPClassSelect::onBackPress),
          mOnStartPressHandler(this, &GPClassSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //80626950
    ~GPClassSelect() override; //80840138 vtable 808d9398
    void onInit() override; //0x28 8083f4a8
    void onActivate() override; //0x30 8083f838
    void onDeactivate() override; //0x34 8083fbc4
    void afterControlUpdate() override; //0x4c 8083f914
    NW4R_UT_RTTI_DECL(GPClassSelect);
    void onExternalButtonSelect(PushButton& button, u32 hudSlotId) override; //0x64  8083fb2c
    int getActivePlayerBitfield() const override; //0x68 808400d4
    int getPlayerBitfield() const override; //0x6C 808400cc
    ManipulatorManager& getManipulatorManager() override; //0x70 8083f578
    void onStartPress(u32 hudSlotId) override; //0x7C 8083fbc8
    UIControl* createExternalControl(u32 externControlId) override; //0x84 8083f580
    UIControl* createControl(u32 controlId) override; //0x88 8083f7b0
    void setButtonHandlers(PushButton& button) override; //0x8C 808400dc

    void onButtonClick(PushButton& button, u32 hudSlotId); //8083f988
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //8083fbb4
    void onBackPress(u32 hudSlotId); //8083fbb8

    static Page* getPageById(PageId id = PAGE_GP_CLASS_SELECT);

    //onButtonClick    vtable = 0x808bd1ec function = 8083f988
    //onButtonSelect   vtable = 0x808bd1ec offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd1ec function = 8083fbb4
    //onBackPress      vtable = 0x808bd1e0 function = 8083fbb8
    //onStartPress     vtable = 0x808bd1e0 offset   = 0x7c call is virtual
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<GPClassSelect, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<GPClassSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<GPClassSelect, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<GPClassSelect, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<GPClassSelect, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

    bool mIsLimitedKarts; //0x6c4 when you press start, the bool flips
    u8 padding[3];
    LayoutUIControl mSwitchImage; //0x6c8
}; //total size 0x83c
static_assert(sizeof(GPClassSelect) == 0x83c);
}//namespace Pages

} // namespace UI
