#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Ctrl/CtrlRace/CtrlRaceResultTeam.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/UITypes.hpp>
#include <ui/ctrl/CtrlRace/CtrlRaceBase.hpp>

namespace UI {

class CtrlResultAddPoint;

//! One team's column on the results board: up to six players and a total.
class CtrlRaceResultTeam : public LayoutUIControl {
public:
    enum { ROW_COUNT = 6 };

    struct Player {
        s32 mScore; //0x0
        f32 mDisplayedScore; //0x4
        s32 mPreviousScore; //0x8
        s32 mPlayerId; //0xc, -1 if the row is empty
        u32 unk_0x10;
    };
    static_assert(sizeof(Player) == 0x14);

    CtrlRaceResultTeam() {} //80625388
    NW4R_UT_RTTI_DECL(CtrlRaceResultTeam); //807f7660
    ~CtrlRaceResultTeam() {} //806253ec vtable 808d3f80
    void initSelf() override; //0x18 807f69e4
    void onUpdate() override; //0x1c 807f6fb8
    const char* getTypeName() const override; //0x2c 807f6510

    void load(s32 team); //807f651c
    bool isAnimating(); //807f7224
    static int comparePlayers(const void* first, const void* second); //807f73c0, for qsort

    Player mPlayers[ROW_COUNT]; //0x174
    s32 mTeam; //0x1ec
    LayoutUIControl mRows[ROW_COUNT]; //0x1f0
    LayoutUIControl* mTotal; //0xaa8, the battle totals page shows CtrlRaceBattleSetPoints instead
    Text::Info mTextInfo; //0xaac
    f32 mDisplayedTeamScore; //0xb70, counts up to mTeamScore
    s32 mTeamScore; //0xb74
    CtrlResultAddPoint* mAddPoints[ROW_COUNT]; //0xb78, online battles only
};
static_assert(sizeof(CtrlRaceResultTeam) == 0xb90);

//! The "+5" that pops up for a player of the winning team in online battles.
class CtrlResultAddPoint : public CtrlRaceBase {
public:
    NW4R_UT_RTTI_DECL(CtrlResultAddPoint); //807f7654
    // vtable 808d3f30, destructor 807f766c
    void initSelf() override; //0x18 807f7590
    void onUpdate() override; //0x1c 807f75e4
    const char* getTypeName() const override; //0x2c 807f7458

    void load(s32 team, u32 row); //807f7468
    void start(s32 scoreDifference); //807f75f4
    bool isAnimating(); //807f7600

    bool mHasStarted; //0x198
    s32 mPoints; //0x19c
};
static_assert(sizeof(CtrlResultAddPoint) == 0x1a0);

} // namespace UI
