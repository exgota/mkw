#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Other/SELECTStageMgr.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/Page.hpp>
#include <ui/mii/MiiGroup.hpp>
#include <ui/ctrl/CountDown.hpp>
#include <ui/page/Other/Message.hpp>

namespace UI {

//Formerly CountdownTimer
//_sinit_ at 80651bec

//manages everything that happens when SELECT packets are being sent: creates SELECTHandler, fills player infos from packets, sets up the next race from packets etc...
struct PlayerInfo {
    u8 mAid; //shared by players on the same console
    u8 mHudSlotid; //0x2 0 for P1, 1 for P2 on the same console etc....
    u8 unk_0x2[2]; //never stored likely padding
    Team mTeam; //0x4
    u16 mVr; //0x8 806519c4, no idea, gets the current license then does a bunch of operations 0x1FC
    u16 mBr; //80651a20, very similar, but uses a different address to start the operations
};//total size 0xC

namespace Pages {
class SELECTStageMgr : public Page { //ID 0x90
public:
    enum Status {
        STATUS_WAITING = 0x2,
        STATUS_VR_PAGE,
        STATUS_CUP_SELECT,
        STATUS_VOTES_PAGE,
        STATUS_DISCONNECTED,
        STATUS_DISCONNECT_NO_MSG,
        STATUS_DISCONNECT_MSG = 0x8
    };
    static const PageId id = PAGE_SELECT_STAGE_MGR;
    SELECTStageMgr(); //8064fbdc 
    ~SELECTStageMgr() override; //8064fc70 vtable 808c069c
    int isHomeMenuWorking() const override; //0x14 80651ba8 return 3, so home is disabled
    void onInit() override; //0x28 8064fcfc
    void onDispose() override; //0x2c 8064fe30
    void onActivate() override; //0x30 8064fe34   
    void onDeactivate() override; //0x34 80650214
    void beforeControlUpdate() override; //0x48 80650218
    void afterControlUpdate() override; //0x4c 80650274
    void onResume() override; //0x54 806507a0
    NW4R_UT_RTTI_DECL(SELECTStageMgr);
    int getOnlineMode() const;
    bool isTeamMode() const; //80650af4 whether the section votes for a race or battle between two teams
    u32 getPlayerId(u8 aid, u8 hudSlotId); //80650ddc
    u32 getInstructionBmgId() const; //80650be0
    s32 getEngineClass() const; //80650b40
    u32 getBattleType() const; //80650b90
    void prepareRace(); //80650e24 using RKNetSelect, sets stuff like racedata etc..
    void updateOnlineParams(); //806515cc
    void onDisconnect(MessageBox& messageBox); //806517b0
    void setModeTypes(); //80651854 from RKNetSELECT
    static void triggerPtmf(PtmfHolder_1A<SELECTStageMgr, void, MessageBox&>, MessageBox&); //80651bbc
    bool hasPlayer(s32 playerId) const { return playerId >= 0 && playerId < mPlayerCount; }
    u8 getAid(s32 playerId) const { return mInfos[playerId].mAid; }
    u8 getHudSlotId(s32 playerId) const { return mInfos[playerId].mHudSlotid; }

    PtmfHolder_1A<SELECTStageMgr, void, MessageBox&> mOnDisconnectHandler; //0x44, 0x806517b0, selects next page
    ManipulatorManager mManipulatorManager;
    Status mStatus; //0x68
    CountDown mCountdown; //0x6C
    CountDownTimerControl mTimerControl; //0x78
    PlayerInfo mInfos[12]; //0x1f4 large loop at 80651980, one per player it seems
    s32 mPlayerCount; //0x284
    u32 mEngineClass; //0x288
    u32 mBattleType; //0x28c init at 2 8064fe14
    MiiGroup mMiiGroup; //0x290
}; //total size 0x328

static_assert(sizeof(SELECTStageMgr) == 0x328);
}//namespace Pages

} // namespace UI
