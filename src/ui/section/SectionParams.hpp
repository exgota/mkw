#pragma once

// Class layouts adapted from Pulsar (GameSource/MarioKartWii/UI/Section/SectionParams.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

#include <net/DisconnectInfo.hpp>
#include <ui/UITypes.hpp>
#include <ui/mii/MiiGroup.hpp>

namespace UI {

struct PlayerCombo {
    void reset(); //805e3b98
    CharacterId mSelCharacter;
    KartId mSelKart;
    s8 mRank; //as displayed on top of the player name
    u8 unk_0x9[0xC - 0x9]; //padding most likely
}; //total size 0xC

struct OnlineParams { //+0x2d0 for params offsets
    void reset(); //805e3ba8
    static u8 calcRank(s32 wheelType, s32 starRank); //805e3d38
    void setRankBMG(u8 playerId, u8 starRank); //805e3d48
    s32 mCurrentRaceNumber; //0x0
    u32 mEngineClass; //0x4 none, 100, 150, mirror same as SELECT
    u8 mFriendIdx[12]; //0x8 0xff if not a friend or playerId == one of local playerIds
    Team mTeam[12][2]; //0x14 aid, playerId
    u8 unk_0x74[0x8c - 0x74];
    u32 mRankBMG[12]; //0x8c
    u32 mRegionId[12]; //0xbc 0=NTSC-J, 1=NTSC-U, 2=PAL/EUR, 3=PAL/AUS, 4=Taiwan 5=South Korea F=None
};
static_assert(sizeof(OnlineParams) == 0xec);

struct TitleParams { //+0x4cc for params
    TitleParams(); //805e3dc8 inlined
    void reset(); //805e3dfc and changes the next
    void forceDemo(); //805e3fc
    bool mIsNextEventTitleTHP; //0
    u8 padding[3];
    GameType mNextDemoType; //0x4
    GameMode mNextDemoMode; //0x8 only works with vs and battle
    BattleType mNextDemoBattleType;
    GameType mPrevDemoType; //0x10
    CourseId mDemoCourse; //0x14
    CourseId mDemoArena; //0x18
}; //0x1c

class SectionParams {
public:

    SectionParams(); //805e2f60
    ~SectionParams(); //805e2ff8

    void reset(); //805e307c
    s32 getMiiIndex(s32 localPlayerId) { return mMiiIndices[localPlayerId]; }
    void resetMiisGhostsAndSub(); //805e3224
    void resetBattleParams(); //805e32ac
    void setVStracks(CourseId initial); //805e346c does NOT randomize them, rather puts them in order
    static bool isCourseUnlockedInOneCC(CourseId id); //805e372c
    static bool isCupUnlockedInOneCC(u32 cupIdx); //805e37b0

    void randomizeBattleArenas(); //805e32ec
    void setBattleArenas(CourseId initial); //805e38fc does NOT randomize them, rather puts them in order
    static CourseId trackIdxToCourseId(int idx); //805e3f68 not quite sure why we can't idxToCourseId[idx]
    static s32 courseIdToTrackIdx(CourseId id); //805e3fa0
    static u32 courseIdToCupIdx(CourseId id); //805e3ff8
    static u32 arenaIdToCupIdx(CourseId id); //805e3ff8

    void resetLicenseParams(); //805e40a8 character, kart, etc...
    static CourseId mIdxToCourseId[42]; //80895238

    void copyMiisToRaceConfig(); //805e39d8
    void randomizeVSTracks(); //805e32ec
    void changeLicense(); //805e40a8

    void setRank(s32 hudSlotId, s32 wheelType, s32 starRank) {
        mCombos[hudSlotId].mRank = OnlineParams::calcRank(wheelType, starRank);
    }

    u8 unk_0x0[0x60];
    u32 mVsRaceNumber; //0x60
    u32 mVsRaceCount;  //0x64
    s32 mBattleWins[2]; //0x68 red, blue
    Team mLastBattleWinningTeam; //0x70
    u32 mKartsDisplayType; //0x74 0 = only karts, 1 = only bikes, 2 = all
    CourseId mVsTracks[32]; //0x78 offline
    u32 mVsRaceLimit; //0xf8 based on unlocked cups
    CourseId mBattleArenas[10]; //0xfc offline
    u32 mLocalPlayerCount; //0x124
    u32 mCategory; //0x128, mainMenu's clicked buttonId, essentially indicated where in the game we are 
    CharacterId mCharacters[4]; //0x12c 
    KartId mKarts[4]; //0x13c
    u32 mLastSelectedCourse; //0x14c
    u32 mLastSelectedArena; //0x150
    s32 mMiiIndices[4]; //0x154 the Mii each local player chose, official ones first
    u32 mDriftType[4]; //0x164
    u32 mTeams[4]; //0x174 last team of each local player
    u8 unk_0x184[4];
    MiiGroup mPlayerMiis; //0x188
    PlayerCombo mCombos[2]; //0x220
    MiiGroup mLocalPlayerMiis; //0x238
    OnlineParams mOnlineParams; //0x2d0
    CourseId mRankingCourseId; //0x3bc
    u32 mRankingArea; //0x3c0 2 is the whole world
    GhostType mGhostType; //0x3c4
    CourseId mCourseId; //0x3c8
    u32 mLicenseId; //0x3cc
    bool mIsNewTime; //0x3d0
    u8 unk_0x3D1[3];
    u32 mFastestLapId; //0x3d4 simply which lap is the fastest
    bool unk_0x3D8; //0x3D8 unsure
    u8 unk_0x3D9[0x4B4 - 0x3d9];
    s32 mLeaderboardPosition; //0x4B4
    u8 unk_0x4B8[0x4c0 - 0x4B8];
    bool mHasNewFriendChallenge[4]; //0x4c0 one of each license
    s32 mNetworkStatus; //0x4c4
    s32 mPrevTitlePicture; //0x4c8 the picture that the title screen showed last
    TitleParams mTitleParams; //0x4cc
    u8 mLicenseNum; //0x4e8
    u8 unk_0x4e9[0x500 - 0x4E9];
    Net::DisconnectInfo mDisconnectInfo; //0x500 shown by the next section
    u32 mFriendIdxJoinedViaChannel; //0x508
    u8 unk_0x50c[4];
}; //Total Size 0x510
static_assert(sizeof(SectionParams) == 0x510);

} // namespace UI
