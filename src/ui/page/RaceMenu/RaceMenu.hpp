#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceMenu/RaceMenu.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/page/Other/WWRaceSupporting.hpp>

namespace UI {

namespace Pages {
class RaceMenu : public Page { //also used for end of races
public:
    RaceMenu(); //80858ca4
    ~RaceMenu() override {} //80624b38 vtable 808da928
    PageId getNextPage() const override { return mNextPage; } //0x10 80632414
    void onInit() override; //0x28 80858d60
    void onDispose() override; //0x2c 80859fa4 
    void onActivate() override; //0x30 80859a2c
    void onDeactivate() override; //0x34 80859fa0
    void beforeEntranceAnimations() override; //0x38 80859f30
    void beforeExitAnimations() override; //0x40 80859f34
    void afterControlUpdate() override; //0x4c 80859e98
    NW4R_UT_RTTI_DECL(RaceMenu);
    virtual void setNextPage(PageId pageId) { mNextPage = pageId; } //0x64 8063240c
    virtual int getMessageBMG() const = 0; //0x68
    virtual u32 getButtonCount() const = 0; //0x6c
    virtual const u32* getVariantsIdxArray() const = 0; //0x70 returns an array of indexes used in the static variant array
    virtual bool isPausePage() const = 0; //0x74
    virtual const char* getButtonsBRCTRName() const = 0; //0x78 depends on if isFinal for example

    void onButtonClick(PushButton& button, u32 hudSlotId); //8085a0f4
    void onStartPress(u32 hudSlotId); //8085a098
    static bool isFinalRace(); //8085bc10
    static char** mButtonVariants; //808da7a8

    u32 mHudSlotId; //0x44 master hudSlotId
    PushButton* mButtons; //0x48
    LayoutUIControl* mMessage; //0x4C sometimes a windowControl, can be stuff like Win-Losses in ghost races but also the controller with controls
    FriendStatusButtonRaceAfter* mFriendButton; //0x50
    u32 mButtonCount; //0x54
    u8 unk_0x58[0xF0 - 0x58];
    PageId mNextPage; //0xF0
    PtmfHolder_2A<RaceMenu, void, PushButton&, u32> mOnButtonClickHandler; //0xF4 8085a0f4
    PtmfHolder_1A<RaceMenu, void, u32> mOnStartHandler; //0x108 8085a098
    ControlsManipulatorManager mManipulatorManager; //0x11c
    u32 mMessageBMGId; //0x340, used for message control 
};//0x344
static_assert(sizeof(RaceMenu) == 0x344);

class RacePauseMgr {
public:
    static RacePauseMgr* sInstance; //809c4730
    static RacePauseMgr* createInstance(); //8085ffd4
    static void destroyInstance(); //8086004c
    RacePauseMgr(); //80860034
    virtual ~RacePauseMgr(); //8086009c vtable 808db730
    void requestPause(); //808600dc
    void requestUnpause(); //80860100

    u32 mPauseCount; //+1 when pause, -1 when unpause, idk how it can be anything but 0/1
}; //0x8

}//namespace Pages
//Also builds a layoutUIControl for controller

} // namespace UI
