#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/RaceHUD/RaceHUD.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceBase.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceCount.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceWifi.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceNameBalloon.hpp>

namespace UI {

class Pause;
namespace Item {
class Obj;
}//namespace Item

namespace Pages {
class RaceHUD : public Page {
public:
    RaceHUD() : mCountDown(0), mFocusedPlayerIdx(0) {}
    static RaceHUD* sInstance; //809c4680
    ~RaceHUD() override {} //80624764 vtable 808da710
    PageId getNextPage() const override { return mNextPageId; } //80633510
    void changeSectionByReinit(SectionId sectionId, s32 animDirection, f32 delay) override; //0x20 80858a34
    void onInit() override; //80856278
    void onDispose() override; //80858a24
    void onDeactivate() override; //80858a18
    void beforeControlUpdate() override; //0x48 80856cec extensively patched in advanced watch replay
    void afterControlUpdate() override; //0x4c 808574b8 also patched in advanced watch replay
    NW4R_UT_RTTI_DECL(RaceHUD);
    virtual PageId getPausePageId() const = 0; //0x64
    virtual int getEnabledCtrlRaceBases() const = 0; //0x68, used for initctrlracebase
    virtual int getCtrlRaceNameBalloonCount() const { return 0; } //0x6c 80633d44, returns 0, 3 (as 0 counts) in vs mode, 1 in TTracepage etc...
    virtual void onPause(u32 hudSlotId); //0x70 808569bc
    virtual void hasPlayerRaceEnded(u8 id); //0x74 808572d4 based on raceinfoplayer stateflags
    virtual bool hasRaceEnded(); //0x78 808573ac also if online, changes next page to 0x48
    virtual bool hasRaceEndedReplay(); //0x7c 8085732c only if gametype == replay
    int getCtrlRaceBaseCount() const; //80857b08 returns how page elements there should be
    void initCtrlRaceBase(u32 bitField); //80857cc0 inits all of the page elements 
    void initActions(); //80856664, sets up the handlers and then stores the page input controller
    void changeFocusedPlayer(u32 hudSlotId, u8 direction); //80856b74 direction = 0 -> next, direction = 1 -> prev
    void onNextPlayerSwitch(u32 hudSlotId); //808569ac
    void onPrevPlayerSwitch(u32 hudSlotId); //808569b4
    void onItemObjTargeting(const Item::Obj& objTargeting); //80858a50 calls RaceBalloons::OnObjTargeting
    static void updateRaceBalloons(); //80858ae4
    static int getLocalPlayerCount(); //80856ccc
    PageId mNextPageId; //0x44
    Timer mTimer; //0x48
    u8 mCountDown; //0x54 0 1 2 3 4, 4 at GO
    u8 unk_0x55[3]; //probs padding
    CtrlRaceCount* mCtrlRaceCountArray;  //0x58, 2 elements per hudSlot
    LayoutUIControl* mGhostMessage; //GHOST CANNOT BE SAVED //0x5C
    bool mHudHasPlayer[4]; //is true if there's a player 0x60
    u32 mFocusedPlayerIdx; //0x64
    bool mHasChangePlayerRequest; //0x68 8085629c
    u8 unk_0x69[0x70 - 0x69];
    CtrlRaceWifiStartMessage** mCtrlRaceWifiStartMessageArray; //0x70 one per hud slot only online
    CtrlRaceWifiFinishMessage** mCtrlRaceWifiFinishMessageArray; //0x74 one per hud slot
    u32 mFramesAfterFinish; //0x78, interface fades at 120 frames
    Pause* mPausePage; //0x7C, only set when in an actual pause, as an added page layer
    PageManipulatorManager mManipulatorManager;
    PtmfHolderBase_1A<void, u32>* mOnPauseHandler; //0x1c4
    PtmfHolderBase_1A<void, u32>* mOnNextPlayerSwitchHandler; //0x1c8 camera
    PtmfHolderBase_1A<void, u32>* mOnPrevPlayerSwitchHandler; //0x1cc
    CtrlRaceNameBalloon* mCtrlRaceNameBalloonArray; //0x1d0 as many as GetCtrlRaceNameBalloonCount, 3 names max?
    RaceBalloons* mBalloonClassArray; //0x1D4 one per hudslot
    CtrlRaceItemBalloon* mCtrlRaceItemBalloon; //0x1d8 one per hudslot
}; //Total Size 0x1DC
static_assert(sizeof(RaceHUD) == 0x1DC);
}//namespace Pages

} // namespace UI
