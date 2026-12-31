#include <rk_types.h>
#include <system/RaceConfig.hpp>
#include <system/RaceManager.hpp>
#include <ui/RuntimeTypeInfo.hpp>

namespace UI {
namespace Text {
struct Info;
}

struct UIControl {
    virtual void v08();
    virtual void init(); // 0x0c
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x28

    u8 pad04[0x7c];
    bool isHidden; // 0x80
    u8 pad81[0x17];
}; // 0x98

struct LayoutUIControl : UIControl {
    LayoutUIControl();
    virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38();
    void setMessage(u32 id, const Text::Info* info);
    void resetMsg();
    u8 pad98[0x174 - 0x98];
}; // 0x174

// Shows the winning team in the middle of the screen.
struct CtrlRaceCount : LayoutUIControl {
    virtual void v08();
    virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void load(const char* control, const char* variant, u32 localPlayers); // 0x50
    virtual void start(); // 0x54
    u8 pad174[0x24];
}; // 0x198

struct CtrlRaceResultTeam {
    bool isAnimating();
    u8 pad000[0xb90];
}; // 0xb90
}
using UI::LayoutUIControl;
using UI::CtrlRaceCount;
using UI::CtrlRaceResultTeam;

struct Page {
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5c();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x60

    s32 pageId;     // 0x04
    u8 pad08[0x18];
    s32 stateFrames; // 0x20
    u8 pad24[0x20];
}; // 0x44

struct TeamLeaderboard : Page {
    u32 duration;                // 0x44
    u8 handler[0x14];            // 0x48
    u8 inputManager[0x144];      // 0x5c
    CtrlRaceResultTeam teams[2]; // 0x1a0
    CtrlRaceCount* winner;       // 0x18c0

    CtrlRaceResultTeam* getTeam(u8 i) { return &teams[i]; }
}; // 0x18c4

enum GameMode {
    MODE_BATTLE = 3,
    MODE_PRIVATE_VS = 7,
    MODE_PUBLIC_VS = 8,
    MODE_PUBLIC_BATTLE = 9,
    MODE_PRIVATE_BATTLE = 10
};

enum Team {
    TEAM_RED = 0,
    TEAM_BLUE = 1,
    TEAM_NONE = 2
};

namespace System {
struct License {
    u8 pad0000[0x9274];
    u32 battleWins;         // 0x9274
    u32 battleLosses;       // 0x9278
    u8 pad927c[8];
    u32 onlineBattleWins;   // 0x9284
    u32 onlineBattleLosses; // 0x9288
    u8 pad928c[0x164];

    inline void addBattle(u16 wins, u16 losses);
    inline void addOnlineBattle(u16 wins, u16 losses);
}; // 0x93f0

struct SaveDataManager {
    License* getCurrentLicense() { return currentLicense >= 0 ? &licenses[(u8)currentLicense] : 0; }

    static SaveDataManager* spInstance;

    u8 pad00[0x36];
    s16 currentLicense;  // 0x36
    License licenses[4]; // 0x38
};
}
using System::RaceConfig;
using System::RaceManager;
using System::License;
using System::SaveDataManager;

struct SectionParams {
    u8 pad00[0x68];
    s32 redWins;     // 0x68
    s32 blueWins;    // 0x6c
    s32 winningTeam; // 0x70
};

enum SectionId {
    SECTION_ONLINE_VS_1 = 0x6c,
    SECTION_ONLINE_VS_2 = 0x6d,
    SECTION_LAST = 0x100
};

struct Section {
    SectionId id; // 0x00
};

struct SectionMgr {
    Section* curSection;   // 0x00
    u8 pad04[0x8c];
    void* saveManager;     // 0x90
    u8 pad94[4];
    SectionParams* params; // 0x98
};

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages11Leaderboard;
RuntimeTypeInfo typeInfo__Q32UI5Pages21TeamVSLeaderboardBase(&typeInfo__Q32UI5Pages11Leaderboard);
bool isTeamPointLeadKnown; // whether the difference is known
s32 teamPointLead;  // points of the red team minus points of the blue team
RuntimeTypeInfo typeInfo__Q32UI5Pages22TeamVSLeaderboardTotal(&typeInfo__Q32UI5Pages21TeamVSLeaderboardBase);
RuntimeTypeInfo typeInfo__Q32UI5Pages23BattleLeaderboardUpdate(&typeInfo__Q32UI5Pages21TeamVSLeaderboardBase);
RuntimeTypeInfo typeInfo__Q32UI5Pages22BattleLeaderboardTotal(&typeInfo__Q32UI5Pages21TeamVSLeaderboardBase);
void __dl__FPv(void*);
void __destroy_arr(void*, void (*)(void*, s32), u32, u32);
void __dt__Q22UI4PageFv(void*, s32);
void __dt__Q22UI22PageManipulatorManagerFv(void*, s32);
void __dt__Q22UI18CtrlRaceResultTeamFv(void*, s32); // destructor of CtrlRaceResultTeam
void load__Q22UI18CtrlRaceResultTeamFl(CtrlRaceResultTeam*, u8 team);
void initControlGroup__Q22UI4PageFl(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void LeaderboardPage_afterControlUpdate(TeamLeaderboard*);
s32 isFinalRace__Q32UI5Pages8RaceMenuFv(Section*);
void notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(void*);
void getTypeName__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void LeaderboardPage_onActivate();
void onDeactivate__Q22UI4PageFv();
void beforeEntranceAnimations__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
void __dt__Q32UI5Pages19TeamLeaderboardBaseFv();
}

static inline void addCapped(u32& value, u16 count) {
    u32 sum = value + count;
    if (sum > 99999) {
        sum = 99999;
    }
    value = sum;
}
inline void License::addBattle(u16 wins, u16 losses) {
    addCapped(battleWins, wins);
    addCapped(battleLosses, losses);
}
inline void License::addOnlineBattle(u16 wins, u16 losses) {
    addCapped(onlineBattleWins, wins);
    addCapped(onlineBattleLosses, losses);
}

extern "C" {

void TeamVSLeaderboardBasePage_onInit(TeamLeaderboard* self) {
    s32 count = 2;
    if (self->pageId == 0x33) {
        count = 3;
    }
    initControlGroup__Q22UI4PageFl(self, count);
    s32 id = 0;
    for (u32 i = 0; i < 2; i++) {
        CtrlRaceResultTeam* team = self->getTeam(i);
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, id++, team, 0);
        load__Q22UI18CtrlRaceResultTeamFl(team, i);
    }
    if (self->pageId == 0x33) {
        self->winner = new CtrlRaceCount;
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, id, self->winner, 0);
        self->winner->load("BattleWin", "BattleWin", 0);
        self->winner->resetMsg();
    }
    f32 delay = 0.0f; // unused, but the original file keeps its constant
    isTeamPointLeadKnown = false;
    teamPointLead = 0;
}

void TeamVSLeaderboardBasePage_afterControlUpdate(TeamLeaderboard* self) {
    if (self->winner != 0 && self->stateFrames == 20) {
        self->winner->start();
    }
    LeaderboardPage_afterControlUpdate(self);
}

bool TeamVSLeaderboardBasePage_canEnd(TeamLeaderboard* self) {
    for (s32 i = 0; i < 2; i++) {
        if (self->teams[i].isAnimating()) {
            return true;
        }
    }
    return false;
}

static inline bool isBattleMode(const RaceConfig* raceConfig) {
    RaceConfig::Settings::GameMode mode = raceConfig->mRaceScenario.mSettings.mGameMode;
    return mode == RaceConfig::Settings::GAMEMODE_BATTLE ||
           mode == RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE ||
           mode == RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE;
}

s32 TeamVSLeaderboardBasePage_calcTeamScoreDiff(TeamLeaderboard* self) {
    if (isTeamPointLeadKnown) {
        return teamPointLead;
    }
    const RaceConfig::Player* racePlayers;
    const RaceConfig::Player* menuPlayers;
    const RaceConfig* raceConfig;
    raceConfig = RaceConfig::spInstance;
    racePlayers = raceConfig->mRaceScenario.mPlayers;
    menuPlayers = raceConfig->mMenuScenario.mPlayers;
    s32 blue = 0;
    s32 red = 0;
    s32 mostGained = 0;
    for (u8 i = 0; i < raceConfig->mRaceScenario.mPlayerCount; i++) {
        if (racePlayers[i].mTeam == System::BATTLE_TEAM_BLUE) {
            if (isBattleMode(raceConfig)) {
                blue += RaceManager::spInstance->players[i]->battleScore;
            } else {
                s32 score = menuPlayers[i].mGpScore;
                s32 gained = score - racePlayers[i].mPreviousScore;
                blue += score;
                if (mostGained < gained) {
                    mostGained = gained;
                }
            }
        } else if (racePlayers[i].mTeam == System::BATTLE_TEAM_RED) {
            if (isBattleMode(raceConfig)) {
                red += RaceManager::spInstance->players[i]->battleScore;
            } else {
                s32 score = menuPlayers[i].mGpScore;
                s32 gained = score - racePlayers[i].mPreviousScore;
                red += score;
                if (mostGained < gained) {
                    mostGained = gained;
                }
            }
        }
    }
    isTeamPointLeadKnown = true;
    teamPointLead = red - blue;
    return teamPointLead;
}

void TeamVSLeaderboardTotalPage_fillRows(TeamLeaderboard* self) {
    s32 difference = TeamVSLeaderboardBasePage_calcTeamScoreDiff(self);
    if (difference > 0) {
        sInstance__Q22UI10SectionMgr->params->winningTeam = TEAM_RED;
    } else if (difference < 0) {
        sInstance__Q22UI10SectionMgr->params->winningTeam = TEAM_BLUE;
    } else {
        sInstance__Q22UI10SectionMgr->params->winningTeam = TEAM_NONE;
    }
}

void BattleLeaderboardTotalPage_fillRows() {
    RaceConfig::spInstance->mMenuScenario.updatePoints();
}

void BattleLeaderboardUpdatePage_fillRows(TeamLeaderboard* self) {
    s32 difference = TeamVSLeaderboardBasePage_calcTeamScoreDiff(self);
    if (difference > 0) {
        sInstance__Q22UI10SectionMgr->params->winningTeam = TEAM_RED;
        sInstance__Q22UI10SectionMgr->params->redWins++;
        self->winner->setMessage(0x4be, 0);
        self->winner->isHidden = false;
    } else if (difference < 0) {
        sInstance__Q22UI10SectionMgr->params->winningTeam = TEAM_BLUE;
        sInstance__Q22UI10SectionMgr->params->blueWins++;
        self->winner->setMessage(0x4bf, 0);
        self->winner->isHidden = false;
    } else {
        sInstance__Q22UI10SectionMgr->params->winningTeam = TEAM_NONE;
        self->winner->setMessage(0x4c2, 0);
        self->winner->isHidden = false;
    }
    if (RaceConfig::spInstance->mRaceScenario.mSettings.isOnline()) {
        License* license = SaveDataManager::spInstance->getCurrentLicense();
        const RaceConfig::Player* players;
        const RaceConfig* raceConfig;
        s32 redCount = 0;
        s32 blueCount = 0;
        u8 player = RaceConfig::spInstance->getHudPlayerId(0);
        raceConfig = RaceConfig::spInstance;
        players = raceConfig->mRaceScenario.mPlayers;
        for (s32 i = 0; i < raceConfig->mRaceScenario.mPlayerCount; i++) {
            if (!raceConfig->mRaceScenario.mSettings.isOnline() ||
                players[(u8)i].mPlayerType != RaceConfig::Player::TYPE_REAL_LOCAL) {
                if (players[(u8)i].mTeam == System::BATTLE_TEAM_BLUE) {
                    blueCount++;
                }
                if (players[(u8)i].mTeam != System::BATTLE_TEAM_BLUE) {
                    redCount++;
                }
            }
        }
        s32 wins = 0;
        s32 losses = 0;
        if (difference > 0) {
            if (raceConfig->mRaceScenario.mPlayers[player].mTeam == System::BATTLE_TEAM_RED) {
                wins = blueCount;
            } else {
                losses = redCount;
            }
        } else if (difference < 0) {
            if (raceConfig->mRaceScenario.mPlayers[player].mTeam == System::BATTLE_TEAM_BLUE) {
                wins = redCount;
            }
            if (raceConfig->mRaceScenario.mPlayers[player].mTeam != System::BATTLE_TEAM_BLUE) {
                losses = blueCount;
            }
        }
        license->addBattle(wins, losses);
        if (RaceConfig::spInstance->mRaceScenario.mSettings.isOnline()) {
            license->addOnlineBattle(wins, losses);
        }
        notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveManager);
    }
}

s32 TeamVSLeaderboardTotalPage_getNextPage() {
    s32 section = sInstance__Q22UI10SectionMgr->curSection->id;
    if (section == 0x71 || section == 0x75) {
        return 0x44;
    }
    return 0x22;
}

s32 BattleLeaderboardUpdatePage_getNextPage() {
    SectionId section = sInstance__Q22UI10SectionMgr->curSection->id;
    if (section >= SECTION_ONLINE_VS_1 && SECTION_ONLINE_VS_2 >= section) {
        return 0x31;
    }
    return 0x34;
}

s32 BattleLeaderboardTotalPage_getNextPage() {
    switch (sInstance__Q22UI10SectionMgr->curSection->id) {
    case 0x72:
    case 0x73:
    case 0x76:
    case 0x77:
        return 0x44;
    case 0x6e:
    case 0x6f:
        return 0x48;
    case 0x6c:
    case 0x6d:
        return 0x45;
    default: {
        s32 isOnline = isFinalRace__Q32UI5Pages8RaceMenuFv(sInstance__Q22UI10SectionMgr->curSection);
        s32 page = 0x23;
        if (isOnline != 0) {
            page = 0x24;
        }
        return page;
    }
    }
}

void* BattleLeaderboardTotalPage_destroy(u8* self, s32 type) {
    if (self != 0) {
        if (self != 0) {
            __destroy_arr(self + 0x1a0, __dt__Q22UI18CtrlRaceResultTeamFv, sizeof(CtrlRaceResultTeam), 2);
            if (self != 0) {
                __dt__Q22UI22PageManipulatorManagerFv(self + 0x5c, -1);
                __dt__Q22UI4PageFv(self, 0);
            }
        }
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

RuntimeTypeInfo* BattleLeaderboardTotalPage_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages22BattleLeaderboardTotal;
}

void* BattleLeaderboardUpdatePage_destroy(u8* self, s32 type) {
    if (self != 0) {
        if (self != 0) {
            __destroy_arr(self + 0x1a0, __dt__Q22UI18CtrlRaceResultTeamFv, sizeof(CtrlRaceResultTeam), 2);
            if (self != 0) {
                __dt__Q22UI22PageManipulatorManagerFv(self + 0x5c, -1);
                __dt__Q22UI4PageFv(self, 0);
            }
        }
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

RuntimeTypeInfo* BattleLeaderboardUpdatePage_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages23BattleLeaderboardUpdate;
}

void* TeamVSLeaderboardTotalPage_destroy(u8* self, s32 type) {
    if (self != 0) {
        if (self != 0) {
            __destroy_arr(self + 0x1a0, __dt__Q22UI18CtrlRaceResultTeamFv, sizeof(CtrlRaceResultTeam), 2);
            if (self != 0) {
                __dt__Q22UI22PageManipulatorManagerFv(self + 0x5c, -1);
                __dt__Q22UI4PageFv(self, 0);
            }
        }
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

RuntimeTypeInfo* TeamVSLeaderboardTotalPage_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages22TeamVSLeaderboardTotal;
}

RuntimeTypeInfo* TeamVSLeaderboardBasePage_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages21TeamVSLeaderboardBase;
}

void* __vt__Q32UI5Pages22BattleLeaderboardTotal[] = {
    0, 0, (void*)BattleLeaderboardTotalPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)BattleLeaderboardTotalPage_getNextPage, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)TeamVSLeaderboardBasePage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)LeaderboardPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)TeamVSLeaderboardBasePage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)BattleLeaderboardTotalPage_GetRuntimeTypeInfo, (void*)TeamVSLeaderboardBasePage_canEnd, (void*)BattleLeaderboardTotalPage_fillRows,
};

void* __vt__Q32UI5Pages23BattleLeaderboardUpdate[] = {
    0, 0, (void*)BattleLeaderboardUpdatePage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)BattleLeaderboardUpdatePage_getNextPage, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)TeamVSLeaderboardBasePage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)LeaderboardPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)TeamVSLeaderboardBasePage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)BattleLeaderboardUpdatePage_GetRuntimeTypeInfo, (void*)TeamVSLeaderboardBasePage_canEnd, (void*)BattleLeaderboardUpdatePage_fillRows,
};

void* __vt__Q32UI5Pages22TeamVSLeaderboardTotal[] = {
    0, 0, (void*)TeamVSLeaderboardTotalPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)TeamVSLeaderboardTotalPage_getNextPage, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)TeamVSLeaderboardBasePage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)LeaderboardPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)TeamVSLeaderboardBasePage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)TeamVSLeaderboardTotalPage_GetRuntimeTypeInfo, (void*)TeamVSLeaderboardBasePage_canEnd, (void*)TeamVSLeaderboardTotalPage_fillRows,
};

void* __vt__Q32UI5Pages19TeamLeaderboardBase[] = {
    0, 0, (void*)__dt__Q32UI5Pages19TeamLeaderboardBaseFv, (void*)getTypeName__Q22UI4PageCFv,
    0, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)TeamVSLeaderboardBasePage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)LeaderboardPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)TeamVSLeaderboardBasePage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)TeamVSLeaderboardBasePage_GetRuntimeTypeInfo, (void*)TeamVSLeaderboardBasePage_canEnd, 0,
};
}
