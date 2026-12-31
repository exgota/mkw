#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/CharacterSelect.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/CountDown.hpp>
#include <ui/ctrl/ModelControl.hpp>
#include <ui/ctrl/Menu/CtrlMenuCharacterSelect.hpp>

namespace UI {

//_sinit_ for both classes below at
class CharaName :public LayoutUIControl {
public:
    CharaName() {} //8083d840
    ~CharaName() override {} //8062912c vtable 808d9358
    void initSelf() override; //0x18 8083f09c
    NW4R_UT_RTTI_DECL(CharaName);
    const char* getTypeName() const override; //0x2c 8083d440
    s32 mHudSlotId; //0x174
}; //total size 0x178
static_assert(sizeof(CharaName) == 0x178);

namespace Pages {
class MiiSelect;

class CharacterSelect : public Menu { //ID 0x6B
public:
    static const PageId id = PAGE_CHARACTER_SELECT;
    CharacterSelect()
        : Menu(0, 9, 3402, 2), mControlCount(0),
          mOnButtonClickHandler(this, &CharacterSelect::onButtonClick),
          mOnButtonSelectHandler(this, &CharacterSelect::onExternalButtonSelect),
          mOnButtonDeselectHandler(this, &CharacterSelect::onButtonDeselect),
          mOnBackPressHandler(this, &CharacterSelect::onBackPress),
          mOnStartPressHandler(this, &CharacterSelect::onStartPress), mActivePlayerBitfield(1),
          mPlayerBitfield(1) {
        mControlsManipulatorManager.init(1, false);
        setManipulatorManager(&mControlsManipulatorManager);
        mControlsManipulatorManager.setGlobalHandler(START_PRESS, mOnStartPressHandler, false, false);
        mControlsManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPressHandler, false, false);
    } //80626c10
    ~CharacterSelect() override; //8083f2cc vtable 808d92c0 
    void onInit() override; //0x28 8083d55c
    void onDispose() override; //0x2c 8083ef3c
    void onActivate() override; //0x30 8083da78
    void beforeEntranceAnimations() override; //0x38 8083ef4c
    void beforeExitAnimations() override; //0x40 8083eff4
    void afterControlUpdate() override; //0x4c 8083ddbc
    void onResume() override; //0x54 8083eebc
    NW4R_UT_RTTI_DECL(CharacterSelect);
    void onExternalButtonSelect(PushButton& button, u32 r5) override; //0x64 8083e8d8
    int getActivePlayerBitfield() const override; //0x68 8083f268
    int getPlayerBitfield() const override; //0x6c 8083f260
    ManipulatorManager& getManipulatorManager() override; //0x70 8083ddb4
    UIControl* createExternalControl(u32 id) override; //0x84 8083d87c
    UIControl* createControl(u32 id) override; //0x88 8083d884
    void setButtonHandlers(PushButton& pushButton) override; //0x8C 8083f270
    void onButtonDriverClick(PushButton* button, s32 buttonId, u32 hudSlotId); //8083dfa8
    void onButtonDriverSelect(PushButton* button, s32 buttonId, u32 hudSlotId); //8083e5f4
    void onButtonClick(PushButton& button, u32 hudSlotId); //8083e740 refers to back button
    void onButtonDeselect(PushButton& button, u32 hudSlotId); //8083e924
    void onBackPress(u32 hudSlotId); //8083e928
    static void randomizeCPUCharacters(); //8083ec28 mixes the weight classes evenly
    static void setCompetitionCPUCharacters(); //8083ee1c
    static CharacterSelect* getPageById(PageId id = PAGE_CHARACTER_SELECT); //80840dec only ever used with id = char select so it's here

    //here the button refers to the backbutton since the char buttons are handled via external controls
    //onButtonClick     vtable = 0x808bd1d4 function = 8083e740
    //onButtonSelect    vtable = 0x808bd1d4 offset   = 0x64 call is virtual
    //onButtonDeselect  vtable = 0x808bd1d4 function = 8083E924
    //onBackPress       vtable = 0x808BD1C8 function = 8083E928
    //onStartPress      vtable = 0x808bd1c8 offset   = 0x7c call is virtual Handler
    ControlsManipulatorManager mControlsManipulatorManager; //0x430
    u32 mControlCount; //0x654
    PtmfHolder_2A<CharacterSelect, void, PushButton&, u32> mOnButtonClickHandler; //0x658
    PtmfHolder_2A<CharacterSelect, void, PushButton&, u32> mOnButtonSelectHandler; //0x66C
    PtmfHolder_2A<CharacterSelect, void, PushButton&, u32> mOnButtonDeselectHandler; //0x680
    PtmfHolder_1A<CharacterSelect, void, u32> mOnBackPressHandler; //0x694
    PtmfHolder_1A<CharacterSelect, void, u32> mOnStartPressHandler; //0x6A8
    u32 mActivePlayerBitfield; //0x6bc bit i is set if local player i is active (7 = 2^0+2^1+2^2 in 3P for example)
    u32 mPlayerBitfield; //0x6c0

    CtrlMenuCharacterSelect mCtrlMenuCharSelect; //0x6C4
    ::System::Mii* mLocalPlayerMiis[4]; //0x8f4
    s32 mLocalPlayerCount; //0x904
    MiiSelect* mMiiSelect; //0x908
    CountDown* mTimer; //0x90c
    CharaName* mNames; //0x910 one per local player
    DriverModelControl* mModels; //0x914 one per local player
}; //Total Size 0x918
static_assert(sizeof(CharacterSelect) == 0x918);
bool isCharacterUnlocked(CharacterId character); //8081d020 belongs to another file but idk
}//namespace Pages
//807e2fcc select initial character

//808a7de0 buttonsId to characterId

} // namespace UI
