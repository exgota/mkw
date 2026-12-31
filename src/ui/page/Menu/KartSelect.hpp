#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/KartSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/Menu/CtrlMenuMachineGraph.hpp>
#include <ui/ctrl/ModelControl.hpp>
#include <ui/ctrl/CountDown.hpp>

namespace UI {

//_sinit_ at 80847d00
enum KartUIOrder {
    UIORDER_STANDARD_KART_S,
    UIORDER_BABY_BOOSTER,
    UIORDER_MINI_BEAST,
    UIORDER_CHEEP_CHARGER,
    UIORDER_RALLY_ROMPER,
    UIORDER_BLUE_FALCON,
    UIORDER_STANDARD_BIKE_S,
    UIORDER_BULLET_BIKE,
    UIORDER_BIT_BIKE,
    UIORDER_QUACKER,
    UIORDER_MAGIKRUISER,
    UIORDER_JET_BUBBLE,

    UIORDER_STANDARD_KART_M,
    UIORDER_CLASSIC_DRAGSTER,
    UIORDER_WILD_WING,
    UIORDER_SUPER_BLOOPER,
    UIORDER_ROYAL_RACER,
    UIORDER_SPRINTER,
    UIORDER_STANDARD_BIKE_M,
    UIORDER_MACH_BIKE,
    UIORDER_BON_BON,
    UIORDER_RAPIDE,
    UIORDER_NITROCYCLE,
    UIORDER_DOLPHIN_DASHER,

    UIORDER_STANDARD_KART_L,
    UIORDER_OFFROADER,
    UIORDER_FLAME_FLYER,
    UIORDER_PIRANHA_PROWLER,
    UIORDER_JETSETTER,
    UIORDER_HONEYCOUPE,
    UIORDER_STANDARD_BIKE_L,
    UIORDER_BOWSER_BIKE,
    UIORDER_WARIO_BIKE,
    UIORDER_SHOOTING_STAR,
    UIORDER_SPEAR,
    UIORDER_PHANTOM
};

enum KartUIStats {
    UISTATS_SPEED,
    UISTATS_WEIGHT,
    UISTATS_ACCELERATION,
    UISTATS_HANDLING,
    UISTATS_DRIFT,
    UISTATS_OFFROAD,
    UISTATS_MT
};

class ButtonMachine : public PushButton {
public:
    //ctor inline
    ~ButtonMachine() override {} //80847ca8 vtable 808d9918
    void initSelf() override; //0x18 80847810
    void onUpdate() override; //0x1c 808476f0
    NW4R_UT_RTTI_DECL(ButtonMachine);
    const char* getTypeName() const override; //0x2c 808448dc
    //! Shows the picture of the vehicle if its model is ready. Returns whether it is.
    bool showPicture(); //808478f4
    nw4r::lyt::Picture* mPicture; //0x254
    u8 unk_0x258[0x25c - 0x258];
    bool mHasPicture; //0x25c
}; //total size 0x260

//_sinit_ at 80847d00
namespace Pages {
enum KartsDisplayType {
    DISPLAY_KARTS,
    DISPLAY_BIKES,
    DISPLAY_ALL,
};

class KartSelect : public Menu { //ID 0x6C
public:
    static const PageId id = PAGE_KART_SELECT;
    KartSelect()
        : Menu(0, 5, 3403, 2), mControlCount(0),
          mOnButtonClickHandler(this, &KartSelect::onButtonClick),
          mOnButtonSelectHandler(this, &KartSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &KartSelect::onButtonDeselect),
          mOnBackPressHandler(this, &KartSelect::onBackPress),
          mOnStartPressHandler(this, &KartSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //80627060
    ~KartSelect() override; //80847bf4 vtable 808d9880
    void onInit() override; //0x28 80844d68
    void onActivate() override; //0x30 80845510
    void beforeEntranceAnimations() override; //0x38 80847630
    void beforeExitAnimations() override; //0x44 80847690
    void afterControlUpdate() override; //0x4c 80846a2c
    NW4R_UT_RTTI_DECL(KartSelect);
    void onExternalButtonSelect(PushButton& button, u32 r5) override; //0x64 80846ea4
    int getActivePlayerBitfield() const override; //0x68 80846a24
    int getPlayerBitfield() const override; //0x6c 80847bec
    ManipulatorManager& getManipulatorManager() override; //0x70 80846a1c
    UIControl* createExternalControl(u32 id) override; //0x84 80845148
    UIControl* createControl(u32 id) override; //0x88 80845150
    void setButtonHandlers(PushButton& pushButton) override; //0x8C 808454b4

    //! Returns one of the controls createControl() made, by its order on the page.
    UIControl* getControl(s32 index) { return mControlGroup.at(index); }
    //! Returns the parent of all rows, 1 for one vehicle per row and 2 for a kart and a bike.
    LayoutUIControl* getRows(s32 index) {
        return dynamicCast<LayoutUIControl>(getControl(index));
    }
    UIControl* getButtonControl(KartsDisplayType type, s32 row, s32 column) {
        return mControlGroup.at((type == DISPLAY_ALL) + 1)
            ->mChildrenGroup.at(row)
            ->mChildrenGroup.at(column);
    }
    //! Type 2 has a kart and a bike in each row, the other types only one vehicle.
    PushButton* getExternalControl(KartsDisplayType type, s32 row, s32 column); //80847094
    PushButton* getButtonMachineById(s32 buttonId); //808471c4
    void initButtonMachine(PushButton* button, s32 vehicleId); //80847344
    //! Returns the unlocked vehicle in the given row, or -1.
    s32 getVehicleId(s32 weightClass, KartsDisplayType type, s32 row); //808448e8
    s32 getUnlockedVehicleCount(s32 weightClass, s32 isBike); //80844960
    s32 getRowCount(s32 weightClass); //808449dc
    s32 getMaxRowCount(); //80844abc
    static void randomizeCPUVehicles(); //8084745c
    static void setCompetitionCPUVehicles(); //80847590
    static KartSelect* getPageById(PageId id = PAGE_KART_SELECT); //808447cc

    void onButtonClick(PushButton& button, u32 hudSlotId); //80846c1c
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //80846fbc
    void onBackPress(u32 hudSlotId); //80846fc0

    //onButtonClick    vtable = 0x808bd06c function = 80846c1c
    //onButtonSelect   vtable = 0x808bd06c offset   = 0x64 call is virtual
    //onButtonDeselect vtable = 0x808bd06c function = 80846fbc
    //onBackPress      vtable = 0x808bd060 function = 80846fc0
    //onStartPress     vtable = 0x808bd060 offset   = 0x7c call is virtual
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<KartSelect, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<KartSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<KartSelect, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<KartSelect, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<KartSelect, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

    u32 mUnknwown_0x6C4; //init at -1
    bool mIsUnlocked[3][2][6]; //0x6c8 by weight class, kart or bike and row
    KartsDisplayType mKartsDisplayType; //0x6ec 0 = only karts, 1 = only bikes, 2 = all
    CountDown* mTimer; //0x6f0
    s32 mCurButtonId; //0x6f4 matches kart IDs
    VehicleModelControl mVehicleModel; //0x6f8
    CtrlMenuMachineGraph mCtrlMenuMachineGraph; //0x87c 808d3420 inherited from LayoutUIControl,
    EGG::Vector2f mButtonSize; //0xA00 depends on the number of rows
    s32 mRowCount; //0xA08 of the weight class with the most vehicles
}; //Total Size 0xA0C
static_assert(sizeof(KartSelect) == 0xA0C);
}//namespace Pages
extern KartId kartsSortedByWeight[3][12]; //808ab770

} // namespace UI
