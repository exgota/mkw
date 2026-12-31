// Class names adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Leaderboard/).
// MIT License, Copyright (c) 2023 MelgMKW

#include <ui/RuntimeTypeInfo.hpp>

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned long u32;
typedef long s32;
typedef float f32;

namespace System {
// The fields of a time, without the destructor that Time has.
struct TimeValue {
    void* vtbl; // 0x00
    u16 min;    // 0x04
    u8 sec;     // 0x06
    u8 pad07;
    u16 ms;     // 0x08
    u8 valid;   // 0x0a
    u8 pad0b;

    TimeValue() {}
    inline TimeValue(const TimeValue& other);
    inline TimeValue(u16 min, u8 sec, u16 ms, bool valid);
    void operator=(const TimeValue& other) {
        min = other.min;
        sec = other.sec;
        ms = other.ms;
        valid = other.valid;
    }
    bool operator<(const TimeValue& other) const {
        if (!valid) {
            return false;
        }
        if (!other.valid) {
            return true;
        }
        if (min < other.min) {
            return true;
        }
        if (min == other.min) {
            if (sec < other.sec) {
                return true;
            }
            if (sec == other.sec && ms < other.ms) {
                return true;
            }
        }
        return false;
    }
    bool operator==(const TimeValue& other) const {
        if (!other.valid || !valid) {
            return false;
        }
        return ms == other.ms && sec == other.sec && min == other.min;
    }
}; // 0x0c

struct Time : TimeValue {
    inline Time();
    inline Time(const TimeValue& other) : TimeValue(other) {}
    ~Time() {
        u8 i;
    }
    void operator=(const TimeValue& other) {
        TimeValue::operator=(other);
    }
}; // 0x0c

struct RawGhostFile;

struct GhostFile {
    bool isValid; // 0x00
    u8 pad01[0x67];
    u8 lapTimes[0x3c]; // 0x68
    Time raceTime;     // 0xa4
    u8 padb0[0x24];
    void* inputs;      // 0xd4

    GhostFile();
    inline ~GhostFile();
    void init(u8 player);
    bool read(const RawGhostFile& file);
    bool hasInputs() const {
        return isValid && inputs != 0;
    }
}; // 0xd8

struct MiiData {
    u32 words[0x13];
}; // 0x4c

struct LeaderboardEntry {
    MiiData mii;    // 0x00
    TimeValue time; // 0x4c
    s32 character;  // 0x58
    s32 vehicle;    // 0x5c
    s32 controller; // 0x60

    LeaderboardEntry() : time(0, 0, 0, false) {}
    LeaderboardEntry(const TimeValue& time) : time(time) {}
}; // 0x64
}
using System::GhostFile;
using System::LeaderboardEntry;
using System::MiiData;
using System::Time;
using System::TimeValue;

namespace UI {
namespace Text {
struct Info {
    Info();
    s32 values[0x31];
}; // 0xc4
}

struct UIControl {
    virtual void v08();
    virtual void init(); // 0x0c
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x28

    u8 pad04[0x7c];
    bool isHidden; // 0x80
    u8 pad81[0x17];
}; // 0x98

struct LayoutUIControl : UIControl {
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    u8 pad98[0x174 - 0x98];
}; // 0x174

struct ControlLoader {
    ControlLoader(LayoutUIControl* control);
    ~ControlLoader();
    void load(const char* folder, const char* control, const char* variant, const char** animations);
    u8 data[0x24];
};
}
using UI::LayoutUIControl;

struct Page {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x60

    s32 pageId;     // 0x04
    u8 pad08[0x3c];
}; // 0x44

extern "C" {
extern void* __vt__Q22UI14CtrlRaceResult[]; // function table of CtrlRaceResult
void* __nw__FUl(u32);
void* __nwa__FUl(u32);
void __ct__Q22UI15LayoutUIControlFv(void*);
}

struct CtrlRaceResult {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void load();       // 0x3c
    virtual bool isCounting(); // 0x40

    u8 pad04[0x7c];
    bool isHidden; // 0x80
    u8 pad81[0xf3];
    u8 row;        // 0x174
    u8 pad175[7];
    bool hasSound; // 0x17c
    u8 pad17d[3];
    f32 remaining; // 0x180
    u8 pad184[0x10];
    s32 unk194;    // 0x194

    static inline CtrlRaceResult* create(u8 row);
}; // 0x198

struct RaceManager {
    struct Player {
        u8 pad00[0x20];
        u8 position;     // 0x20
        u8 pad21;
        u16 battleScore; // 0x22
        u16 getBattleScore() const {
            return battleScore;
        }
        u8 pad24[0x1c];
        Time* raceTime;  // 0x40
    };

    u8 pad00[0xc];
    Player** players;  // 0x0c
    u8 pad10[8];
    u8* playerAtPosition; // 0x18

    Player* getPlayer(u8 id) const {
        return players[id];
    }
    u8 getPlayerAt(u8 position) const {
        return playerAtPosition[position - 1];
    }
};

struct ResultLeaderboard : Page {
    virtual s32 hasRunningAnimation(); // 0x64
    virtual void fillRows();           // 0x68
    virtual void updateRecord();       // 0x6c
    virtual u8 getRowCount();          // 0x70

    struct Entry {
        s32 score;   // 0x00
        s32 gained;  // 0x04
        u8 playerId; // 0x08
        inline void init(u8 id);
    }; // 0x0c

    u32 duration;             // 0x44
    u8 handler[0x14];         // 0x48
    u8 inputManager[0x144];   // 0x5c
    CtrlRaceResult** results; // 0x1a0
    Entry* entries;           // 0x1a4
}; // 0x1a8

struct TTLeaderboard : ResultLeaderboard {
    Time bestLap;                 // 0x1a8
    s32 staffGhostState;          // 0x1b4
    LayoutUIControl ghostMessage; // 0x1b8
}; // 0x32c

enum GameMode {
    MODE_GRAND_PRIX = 0,
    MODE_VS = 1,
    MODE_BATTLE = 3,
    MODE_GHOST_RACE = 5,
    MODE_PRIVATE_VS = 7,
    MODE_PUBLIC_VS = 8,
    MODE_PUBLIC_BATTLE = 9,
    MODE_PRIVATE_BATTLE = 10,
};

struct RaceConfig {
    struct Player {
        u8 pad00[8];
        s32 vehicle;        // 0x08
        s32 character;      // 0x0c
        s32 type;           // 0x10
        u8 pad14[0xb8];
        s32 team;           // 0xcc
        s32 getTeam() const {
            return team;
        }
        u8 padd0[8];
        u16 previousScore;  // 0xd8
        u16 score;          // 0xda
        u8 paddc[4];
        u8 finishPosition;  // 0xe0
        u8 pade1[7];
        u16 rating;         // 0xe8
        u8 padea[6];
    }; // 0xf0

    struct Scenario {
        u8 pad00[4];
        u8 playerCount;       // 0x04
        u8 pad05;
        u8 localPlayerCount;  // 0x06
        u8 pad07;
        Player players[12];   // 0x08
        s32 course;           // 0xb48
        s32 engineClass;      // 0xb4c
        int gameMode;         // 0xb50
        s32 cameraMode;       // 0xb54
        s32 battleType;       // 0xb58
        u8 padb5c[0x90];
        System::RawGhostFile* ghost; // 0xbec

        s32 getTeamOf(u8 id) const {
            return players[id].team;
        }
        const Player& getPlayer(u8 id) const {
            return players[id];
        }
        GameMode getGameMode() const {
            return (GameMode)gameMode;
        }
    }; // 0xbf0

    u8 pad00[0x20];
    Scenario race; // 0x20
    Scenario menu; // 0xc10

    s32 getGained(u8 i) const {
        return menu.players[i].score - race.players[i].previousScore;
    }
    bool isBattle() const {
        return race.gameMode == MODE_BATTLE || race.gameMode == MODE_PUBLIC_BATTLE || race.gameMode == MODE_PRIVATE_BATTLE;
    }
    bool isOnline() const {
        bool result = false;
        if (race.gameMode >= MODE_PRIVATE_VS && MODE_PRIVATE_BATTLE >= race.gameMode) {
            result = true;
        }
        return result;
    }
    bool isOnlineVersus() const {
        return race.gameMode == MODE_PRIVATE_VS || race.gameMode == MODE_PUBLIC_VS;
    }
};

struct License {
    u8 pad0000[0x926c];
    u32 vsWins;        // 0x926c
    u32 vsLosses;      // 0x9270
    u8 pad9274[8];
    u32 onlineWins;    // 0x927c
    u32 onlineLosses;  // 0x9280
    u8 pad9284[0x34];
    u32 firstPlaces;   // 0x92b8
    u8 pad92bc[0x134];
}; // 0x93f0

struct SaveDataManager {
    u8 pad00[0x36];
    s16 currentLicense;  // 0x36
    License licenses[4]; // 0x38

    License* getCurrentLicense() {
        return currentLicense >= 0 ? &licenses[(u8)currentLicense] : 0;
    }
};

struct SectionParams {
    u8 pad000[0x70];
    s32 winningTeam;   // 0x70
    u8 pad074[0x114];
    u8 miis[0x23c];    // 0x188
    s32 openedRecord;  // 0x3c4
    u8 pad3c8[0xec];
    s32 leaderboardPosition; // 0x4b4
};

struct Section {
    s32 id; // 0x00
    u8 pad04[4];
    Page* pages[0xfe]; // 0x08
};

struct SectionMgr {
    Section* curSection;     // 0x00
    u8 pad04[0x30];
    u8 registeredPads[0x5c]; // 0x34
    void* saveManager;       // 0x90
    u8 pad94[4];
    SectionParams* params;   // 0x98
};

struct NetManager {
    u8 pad0000[0x2920];
    u8 consoleIds[12]; // 0x2920

    bool differs(s32 a, s32 b) const {
        u8 x = getConsoleId(a);
        return x != getConsoleId(b);
    }
    u8 getConsoleId(s32 player) const {
        return (u32)player <= 11 ? consoleIds[player] : (u8)0xff;
    }
};

extern "C" {
extern RuntimeTypeInfo typeInfo__Q32UI5Pages11Leaderboard;
RuntimeTypeInfo lbl_1_bss_7018(&typeInfo__Q32UI5Pages11Leaderboard); // ResultLeaderboard
RuntimeTypeInfo lbl_1_bss_701C(&lbl_1_bss_7018); // GPVSLeaderboardUpdate
RuntimeTypeInfo lbl_1_bss_7020(&lbl_1_bss_7018); // GPVSLeaderboardTotal
RuntimeTypeInfo lbl_1_bss_7024(&lbl_1_bss_7018); // WWLeaderboardUpdate
RuntimeTypeInfo lbl_1_bss_7028(&lbl_1_bss_7018); // TTLeaderboard
RuntimeTypeInfo lbl_1_bss_702C(&lbl_1_bss_7018); // CompetitionLeaderboard
extern RuntimeTypeInfo typeInfo__Q32UI5Pages13WWRaceEndWait;
extern void* __vt__Q26System4Time[];
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern RaceConfig* spInstance__Q26System10RaceConfig;
extern RaceManager* spInstance__Q26System11RaceManager;
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
extern NetManager* spInstance__Q23Net10NetManager;
extern void* ptr_Nwc24Manager__6System;
void __dl__FPv(void*);
void __dt__Q22UI4PageFv(void*, s32);
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void __dt__Q22UI22PageManipulatorManagerFv(void*, s32);
void __destroy_arr(void*, void*, u32, u32);
void __dt__Q26System4TimeFv(void*, s32);
void initControlGroup__Q22UI4PageFl(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(void*, u32, const void*);
void setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(void*, const char*, u32, const void*);
void resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(void*, const char*);
void updatePoints__Q36System10RaceConfig8ScenarioFv(void*);
u8 getHudPlayerId__Q26System10RaceConfigFUc(void*, u8);
void notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(void*);
void requestSaveGhost__Q22UI14RKSYSRequesterFQ22UI14GhostGroupTypeUcPCQ26System9GhostFile(void*, s32, s32, const void*);
void qsort(void*, u32, u32, s32 (*)(const void*, const void*));
void fillCharacter__Q22UI14CtrlRaceResultFUc(void*, s32);
void fillName__Q22UI14CtrlRaceResultFUc(void*, u8 player);
void setCharacter__Q22UI14CtrlRaceResultFl(void*, s32 character);
void fillScore__Q22UI14CtrlRaceResultFlUl(void*, s32 score, u32 message);
void addPoints__Q22UI14CtrlRaceResultFlb(void*, s32 points, bool hasSound);
void fillFinishTime__Q22UI14CtrlRaceResultFUc(void*, u8 player);
void highlightLocalPlayer__Q22UI14CtrlRaceResultFUl(void*, s32);
void showOtherPlayer__Q22UI14CtrlRaceResultFUl(void*, s32);
void fill__Q22UI14CtrlRaceResultFUcUc(void*, u8 position, u8 player);
u32 GetPositionBMGId(u8 position);
u32 fn_1_32312C(s32 vehicle);
LeaderboardEntry* getCourseLeaderboardEntry__Q26System7LicenseFUlQ26System8CourseId(License*, u8 slot, s32 course);
s32 isFastStaffGhostUnlocked(s32 course);
void fn_1_34BDB8();
void fn_1_13F2A8(Page*);
void fn_1_166300(void*, u8 slot, LeaderboardEntry*);
s32 fn_1_166194(void*, const Time*);
s32 fn_1_1664AC(void*);
void fn_1_1665DC(void*, const LeaderboardEntry*, s32 position);
s32 getCurrentID__Q22UI10SectionPadCFUl(void*, s32);
s32 getType__Q22UI10SectionPadFUl(s32);
u8* getMii__Q22UI8MiiGroupFl(void*, s32);
MiiData getStoreData__Q26System10MiiManagerFP12RFLStoreDataPC11RFLCreateID(const void*);
void __dt__Q32UI5Pages17ResultLeaderboardFv();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void afterEntranceAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void beforeEntranceAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q22UI4PageFv();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void LeaderboardPage_onActivate();
void LeaderboardPage_afterControlUpdate();
void getTypeName__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void onDeactivate__Q22UI4PageFv();
void onDispose__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
}

inline System::Time::Time() {
    vtbl = __vt__Q26System4Time;
    valid = false;
    min = 0;
    sec = 0;
    ms = 0;
}

inline System::TimeValue::TimeValue(u16 min, u8 sec, u16 ms, bool valid) {
    vtbl = __vt__Q26System4Time;
    this->min = min;
    this->sec = sec;
    this->ms = ms;
    this->valid = valid;
}

inline System::TimeValue::TimeValue(const TimeValue& other) {
    vtbl = __vt__Q26System4Time;
    min = other.min;
    sec = other.sec;
    ms = other.ms;
    valid = other.valid;
}

inline System::GhostFile::~GhostFile() {
    __destroy_arr(lapTimes, (void*)__dt__Q26System4TimeFv, sizeof(Time), 5);
}

inline CtrlRaceResult* CtrlRaceResult::create(u8 row) {
    CtrlRaceResult* result = (CtrlRaceResult*)__nw__FUl(sizeof(CtrlRaceResult));
    if (result != 0) {
        __ct__Q22UI15LayoutUIControlFv(result);
        *(void***)result = __vt__Q22UI14CtrlRaceResult;
        result->row = row;
        result->hasSound = false;
        result->remaining = 0.0f;
        result->unk194 = 0;
    }
    return result;
}

template <class To, const RuntimeTypeInfo* Type, class From>
static inline To* dynamicCast(From* object) {
    if (object == 0) {
        return 0;
    }
    const RuntimeTypeInfo* type = Type;
    if (object && object->getRuntimeTypeInfo()->IsDerivedFrom(type)) {
        return (To*)object;
    }
    return 0;
}

enum BattleType {
    BATTLE_BALLOON,
    BATTLE_COIN,
};

enum SectionId {
    SECTION_1E = 0x1e,
    SECTION_1F = 0x1f,
    SECTION_24 = 0x24,
    SECTION_25 = 0x25,
    SECTION_26 = 0x26,
    SECTION_27 = 0x27,
    SECTION_2D = 0x2d,
    SECTION_68 = 0x68,
    SECTION_69 = 0x69,
    SECTION_6C = 0x6c,
    SECTION_6D = 0x6d,
    SECTION_70 = 0x70,
    SECTION_71 = 0x71,
    SECTION_74 = 0x74,
    SECTION_75 = 0x75,
};

static inline s32 getGained(u8 i) {
    return spInstance__Q26System10RaceConfig->menu.players[i].score - spInstance__Q26System10RaceConfig->race.players[i].previousScore;
}

static inline s32 getTeam(u8 id) {
    return spInstance__Q26System10RaceConfig->race.players[id].team;
}

static inline s32 getWinningTeam() {
    return sInstance__Q22UI10SectionMgr->params->winningTeam;
}

static inline Page* getActivePage(s32 id) {
    return (*(SectionMgr* volatile*)&sInstance__Q22UI10SectionMgr)->curSection->pages[id];
}

static inline SectionId getSectionId() {
    return (SectionId)sInstance__Q22UI10SectionMgr->curSection->id;
}

static inline void initRows(ResultLeaderboard* self) {
    s32 count = self->getRowCount();
    initControlGroup__Q22UI4PageFl(self, count + (self->pageId == 0x2e ? 1 : 0));
    self->results = (CtrlRaceResult**)__nwa__FUl(count * sizeof(CtrlRaceResult*));
    for (u8 i = 0; i < count; i++) {
        CtrlRaceResult* result = CtrlRaceResult::create(i + 1);
        self->results[i] = result;
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, i, self->results[i], 0);
        self->results[i]->load();
    }
}

static inline void addCapped(u32& value, u16 change) {
    u32 sum = value + change;
    if (sum > 99999) {
        sum = 99999;
    }
    value = sum;
}

static inline void setTimeInfo(UI::Text::Info& info, const TimeValue& time) {
    u16 milliseconds;
    u8 seconds;
    u8 minutes;
    if (time.min >= 999 || time.min > 99) {
        minutes = 99;
        seconds = 59;
        milliseconds = 999;
    } else {
        minutes = (u8)time.min;
        seconds = time.sec;
        milliseconds = time.ms;
    }
    info.values[0] = minutes;
    info.values[1] = seconds;
    info.values[2] = milliseconds;
}

static inline bool differs(u8 player) {
    u8 a = spInstance__Q23Net10NetManager->getConsoleId(player);
    u8 b = spInstance__Q23Net10NetManager->getConsoleId(player - 1);
    return a != b;
}

static inline s32 getPosition(u8 id) {
    return (*(RaceManager* volatile*)&spInstance__Q26System11RaceManager)->players[id]->position;
}

static inline s32 getPositionOf(s32 id) {
    return (*(RaceManager* volatile*)&spInstance__Q26System11RaceManager)->players[id]->position;
}

static inline s32 getStoredPosition(u8 id) {
    s32 position = spInstance__Q26System11RaceManager->players[id]->position;
    return position;
}

static inline LeaderboardEntry* getEntry(u8 i, License* license, LeaderboardEntry& ranked) {
    if (sInstance__Q22UI10SectionMgr->curSection->id == 0x2d) {
        fn_1_166300(ptr_Nwc24Manager__6System, i, &ranked);
        return &ranked;
    }
    return getCourseLeaderboardEntry__Q26System7LicenseFUlQ26System8CourseId(license, i, spInstance__Q26System10RaceConfig->race.course);
}

inline void ResultLeaderboard::Entry::init(u8 id) {
    playerId = id;
    score = spInstance__Q26System11RaceManager->getPlayer(id)->battleScore;
    gained = 0;
}

static inline s32 getBattleBonus(BattleType battleType) {
    return battleType == BATTLE_BALLOON ? 3 : 5;
}

static inline RaceManager::Player** getPlayers(RaceManager* raceManager) {
    return raceManager->players;
}

static inline RaceManager::Player* getPlayer(RaceManager::Player** players, u8 playerId) {
    return players[playerId];
}

static inline s32 getBattleScore(RaceManager* raceManager, const u8 playerId) {
    return getPlayer(getPlayers(raceManager), playerId)->battleScore;
}

extern "C" {

s32 GPVSLeaderboardTotalPage_comparePlayers(const void* first, const void* second);

void GPVSLeaderboardUpdatePage_onInit(ResultLeaderboard* self) {
    s32 count = self->getRowCount();
    initControlGroup__Q22UI4PageFl(self, count + (self->pageId == 0x2e ? 1 : 0));
    self->results = (CtrlRaceResult**)__nwa__FUl(count * sizeof(CtrlRaceResult*));
    for (u8 i = 0; i < count; i++) {
        self->results[i] = CtrlRaceResult::create(i + 1);
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, i, self->results[i], 0);
        self->results[i]->load();
    }
}

u8 GPVSLeaderboardUpdatePage_getRowCount() {
    return spInstance__Q26System10RaceConfig->race.playerCount;
}

bool GPVSLeaderboardUpdatePage_canEnd(ResultLeaderboard* self) {
    s32 count = self->getRowCount();
    for (s32 i = 0; i < count; i++) {
        if (self->results[i]->isCounting()) {
            return true;
        }
    }
    return false;
}

void GPVSLeaderboardUpdatePage_func_0x6c(ResultLeaderboard* self) {
    switch (getSectionId()) {
    case SECTION_1F:
    case SECTION_2D:
        return;
    }
    {
        License* license = spInstance__Q26System15SaveDataManager->getCurrentLicense();
        switch (spInstance__Q26System10RaceConfig->race.getGameMode()) {
        case MODE_GRAND_PRIX:
        case MODE_VS:
        case MODE_PRIVATE_VS:
        case MODE_PUBLIC_VS: {
            if (spInstance__Q26System11RaceManager->getPlayer(getHudPlayerId__Q26System10RaceConfigFUc(spInstance__Q26System10RaceConfig, 0))->position == 1) {
                if (license->firstPlaces < 99999) {
                    license->firstPlaces++;
                }
                notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveManager);
            }
            u8 player = getHudPlayerId__Q26System10RaceConfigFUc(spInstance__Q26System10RaceConfig, 0);
            s32 position = getStoredPosition(player);
            s32 wins = spInstance__Q26System10RaceConfig->race.playerCount - position;
            s32 losses = position - 1;
            if (spInstance__Q26System10RaceConfig->isOnline() && spInstance__Q26System10RaceConfig->race.localPlayerCount == 2) {
                u8 guest = getHudPlayerId__Q26System10RaceConfigFUc(spInstance__Q26System10RaceConfig, 1);
                if (position < getPosition(guest)) {
                    wins--;
                }
                if (position >= getPositionOf(guest)) {
                    losses--;
                }
            }
            addCapped(license->vsWins, wins);
            addCapped(license->vsLosses, losses);
            if (spInstance__Q26System10RaceConfig->isOnlineVersus()) {
                addCapped(license->onlineWins, wins);
                addCapped(license->onlineLosses, losses);
            }
            break;
        }
        }
        notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveManager);
    }
}

void GPVSLeaderboardUpdatePage_fillRows(ResultLeaderboard* self) {
    updatePoints__Q36System10RaceConfig8ScenarioFv(&spInstance__Q26System10RaceConfig->menu);
    s32 count = self->getRowCount();
    for (s32 i = 0; i < count; i++) {
        u8 player = spInstance__Q26System11RaceManager->getPlayerAt(i + 1);
        CtrlRaceResult* result = self->results[i];
        fill__Q22UI14CtrlRaceResultFUcUc(result, i + 1, player);
        u16 previousScore = spInstance__Q26System10RaceConfig->race.players[player].previousScore;
        fillScore__Q22UI14CtrlRaceResultFlUl(result, previousScore, 0x521);
        addPoints__Q22UI14CtrlRaceResultFlb(result, spInstance__Q26System10RaceConfig->menu.players[player].score - previousScore, i == 0);
        if (spInstance__Q26System10RaceConfig->race.gameMode == MODE_GRAND_PRIX) {
            fillFinishTime__Q22UI14CtrlRaceResultFUc(result, player);
        } else {
            fillName__Q22UI14CtrlRaceResultFUc(result, player);
        }
    }
    self->updateRecord();
}

s32 GPVSLeaderboardUpdatePage_getNextPage() {
    s32 page = 0x30;
    switch (getSectionId()) {
    case SECTION_24:
    case SECTION_25:
    case SECTION_26:
    case SECTION_27:
    case SECTION_71:
    case SECTION_75:
        page = 0x32;
        break;
    }
    return page;
}

void GPVSLeaderboardTotalPage_onInit(ResultLeaderboard* self) {
    self->entries = (ResultLeaderboard::Entry*)__nwa__FUl(self->getRowCount() * sizeof(ResultLeaderboard::Entry));
    initRows(self);
}

void GPVSLeaderboardTotalPage_fillRows(ResultLeaderboard* self) {
    s32 count = self->getRowCount();
    for (u8 i = 0; i < spInstance__Q26System10RaceConfig->race.playerCount; i++) {
        self->entries[i].playerId = i;
        self->entries[i].score = spInstance__Q26System10RaceConfig->menu.getPlayer(i).score;
        self->entries[i].gained = spInstance__Q26System10RaceConfig->menu.getPlayer(i).score - spInstance__Q26System10RaceConfig->race.getPlayer(i).previousScore;
    }
    qsort(self->entries, count, sizeof(ResultLeaderboard::Entry), GPVSLeaderboardTotalPage_comparePlayers);
    for (s32 i = 0; i < count; i++) {
        u8 position = i + 1;
        u8 player = self->entries[i].playerId;
        CtrlRaceResult* result = self->results[i];
        fill__Q22UI14CtrlRaceResultFUcUc(result, position, player);
        fillScore__Q22UI14CtrlRaceResultFlUl(result, self->entries[i].score, 0x521);
        resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(result, "get_point");
        fillName__Q22UI14CtrlRaceResultFUc(result, player);
        spInstance__Q26System10RaceConfig->menu.players[player].finishPosition = position;
    }
}

s32 GPVSLeaderboardTotalPage_getNextPage() {
    switch (getSectionId()) {
    case SECTION_70:
    case SECTION_74:
        return 0x44;
    case SECTION_1E:
        return 0x20;
    default:
        return 0x22;
    }
}

s32 GPVSLeaderboardTotalPage_comparePlayers(const void* first, const void* second) {
    const ResultLeaderboard::Entry* a = (const ResultLeaderboard::Entry*)first;
    const ResultLeaderboard::Entry* b = (const ResultLeaderboard::Entry*)second;
    s32 scoreA = a->score;
    s32 scoreB = b->score;
    if (scoreB != scoreA) {
        return scoreB - scoreA;
    }
    if (spInstance__Q26System10RaceConfig->race.getPlayer(a->playerId).type == 0) {
        scoreA++;
    }
    if (spInstance__Q26System10RaceConfig->race.getPlayer(b->playerId).type == 0) {
        scoreB++;
    }
    if (scoreB != scoreA) {
        return scoreB - scoreA;
    }
    scoreA += a->gained;
    scoreB += b->gained;
    return scoreB != scoreA ? scoreB - scoreA : 0;
}

void WWLeaderboardUpdatePage_onInit(ResultLeaderboard* self) {
    if (spInstance__Q26System10RaceConfig->isBattle()) {
        self->entries = (ResultLeaderboard::Entry*)__nwa__FUl(self->getRowCount() * sizeof(ResultLeaderboard::Entry));
    }
    initRows(self);
}

void WWLeaderboardUpdatePage_fillRows(ResultLeaderboard* self) {
    fn_1_34BDB8();
    if (spInstance__Q26System10RaceConfig->isBattle()) {
        for (s32 i = 0; i < spInstance__Q26System10RaceConfig->race.playerCount; i++) {
            if (spInstance__Q26System10RaceConfig->race.getTeamOf(i) == getWinningTeam()) {
                s32 bonus = getBattleBonus((BattleType)spInstance__Q26System10RaceConfig->race.battleType);
                RaceManager* const raceManager = spInstance__Q26System11RaceManager;
                s32 score = getBattleScore(raceManager, i) + bonus;
                RaceManager::Player* player = raceManager->players[(u8)i];
                if (getBattleScore(raceManager, i) + bonus < 0) {
                    score = 0;
                }
                player->battleScore = score;
            }
        }
    }
    updatePoints__Q36System10RaceConfig8ScenarioFv(&spInstance__Q26System10RaceConfig->menu);
    s32 count = self->getRowCount();
    if (spInstance__Q26System10RaceConfig->isBattle()) {
        for (s32 i = 0; i < count; i++) {
            self->entries[i].playerId = i;
            self->entries[i].score = spInstance__Q26System11RaceManager->getPlayer(i)->getBattleScore();
            self->entries[i].gained = 0;
        }
        qsort(self->entries, count, sizeof(ResultLeaderboard::Entry), GPVSLeaderboardTotalPage_comparePlayers);
    }
    for (s32 i = 0; i < count; i++) {
        u8 position = i + 1;
        u8 player = spInstance__Q26System10RaceConfig->isBattle() ? self->entries[i].playerId : spInstance__Q26System11RaceManager->getPlayerAt(position);
        CtrlRaceResult* result = self->results[i];
        fill__Q22UI14CtrlRaceResultFUcUc(self->results[i], position, player);
        if (spInstance__Q26System10RaceConfig->isBattle()) {
            if (self->entries[0].score == self->entries[i].score && self->entries[i].score != 0) {
                setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "position", 0x541, 0);
            } else {
                resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(result, "position");
            }
        }
        if (player < 1 || differs(player)) {
            u16 rating = spInstance__Q26System10RaceConfig->race.getPlayer(player).rating;
            fillScore__Q22UI14CtrlRaceResultFlUl(result, rating, spInstance__Q26System10RaceConfig->isBattle() ? 0x540 : 0x53f);
            addPoints__Q22UI14CtrlRaceResultFlb(result, spInstance__Q26System10RaceConfig->menu.getPlayer(player).rating - rating, i == 0);
        } else {
            setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "total_score", 0x25e7, 0);
            resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(result, "total_point");
            resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(result, "get_point");
        }
        fillName__Q22UI14CtrlRaceResultFUc(result, player);
    }
    switch (getSectionId()) {
    case SECTION_68:
    case SECTION_69:
    case SECTION_6C:
    case SECTION_6D:
        fn_1_13F2A8(dynamicCast<Page, &typeInfo__Q32UI5Pages13WWRaceEndWait>(getActivePage(0x48)));
        break;
    }
    self->updateRecord();
    notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveManager);
}

s32 WWLeaderboardUpdatePage_getNextPage() {
    return 0x45;
}

void TTLeaderboardPage_onInit(TTLeaderboard* self) {
    License* license = spInstance__Q26System15SaveDataManager->getCurrentLicense();
    LeaderboardEntry* record = getCourseLeaderboardEntry__Q26System7LicenseFUlQ26System8CourseId(license, 5, spInstance__Q26System10RaceConfig->race.course);
    if (record != 0 && record->time.valid) {
        self->bestLap = record->time;
    }
    self->staffGhostState = isFastStaffGhostUnlocked(spInstance__Q26System10RaceConfig->race.course);
    initRows(self);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->getRowCount(), &self->ghostMessage, 0);
    UI::ControlLoader loader(&self->ghostMessage);
    loader.load("game_image", "GhostMessage", "GhostMessage", 0);
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(&self->ghostMessage, 0x461, 0);
    self->ghostMessage.isHidden = true;
}

s32 TTLeaderboardPage_getRowCount() {
    return 6;
}

void TTLeaderboardPage_fillRows(TTLeaderboard* self) {
    UI::Text::Info info;
    License* license = spInstance__Q26System15SaveDataManager->getCurrentLicense();
    Time raceTime;
    raceTime = *spInstance__Q26System11RaceManager->players[0]->raceTime;
    for (u32 i = 0; i < 5; i++) {
        CtrlRaceResult* result = self->results[(u8)i];
        setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "position", GetPositionBMGId(i + 1), 0);
        resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(result, "total_point");
        LeaderboardEntry rankedEntry;
        LeaderboardEntry* entry;
        entry = getEntry(i, license, rankedEntry);
        if (entry != 0) {
            if (entry->time.valid) {
                setTimeInfo(info, entry->time);
                setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "time", 0x578, &info);
                fillCharacter__Q22UI14CtrlRaceResultFUc(result, 0);
                setCharacter__Q22UI14CtrlRaceResultFl(result, entry->character);
                if ((u8)i == sInstance__Q22UI10SectionMgr->params->leaderboardPosition) {
                    highlightLocalPlayer__Q22UI14CtrlRaceResultFUl(result, 0);
                } else {
                    showOtherPlayer__Q22UI14CtrlRaceResultFUl(result, 0);
                }
                setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "player_name", fn_1_32312C(entry->vehicle), 0);
                if (entry->controller == 0) {
                    setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "handle_text", 0x25f2, 0);
                } else {
                    resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(result, "handle_text");
                }
            } else {
                setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "time", 0x579, 0);
                setCharacter__Q22UI14CtrlRaceResultFl(result, -1);
            }
        }
        resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(result, "total_score");
        resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(result, "get_point");
    }

    CtrlRaceResult* result = self->results[5];
    setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "position", 0x4bd, 0);
    LeaderboardEntry* record = getCourseLeaderboardEntry__Q26System7LicenseFUlQ26System8CourseId(license, 5, spInstance__Q26System10RaceConfig->race.course);
    if (record != 0) {
        const TimeValue& time = record->time;
        if (time.valid) {
            Time bestLap(time);
            setTimeInfo(info, bestLap);
            setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "time", 0x578, &info);
            if (!(self->bestLap == bestLap)) {
                highlightLocalPlayer__Q22UI14CtrlRaceResultFUl(result, 0);
            } else {
                showOtherPlayer__Q22UI14CtrlRaceResultFUl(result, 0);
            }
            setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "player_name", fn_1_32312C(record->vehicle), 0);
            if (record->controller == 0) {
                setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "handle_text", 0x25f2, 0);
            } else {
                resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(result, "handle_text");
            }
        } else {
            setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "time", 0x579, 0);
        }
        setCharacter__Q22UI14CtrlRaceResultFl(result, record->character);
    }
    resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(result, "total_score");
    resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(result, "get_point");
    s32 staffGhostState = isFastStaffGhostUnlocked(spInstance__Q26System10RaceConfig->race.course);
    self->ghostMessage.isHidden = !(staffGhostState != self->staffGhostState && staffGhostState == 2);
}

s32 TTLeaderboardPage_getNextPage(TTLeaderboard* self) {
    if (spInstance__Q26System10RaceConfig->race.gameMode == MODE_GHOST_RACE) {
        return 0x27;
    }
    s32 record = sInstance__Q22UI10SectionMgr->params->openedRecord;
    if (record >= 7 && 0x24 >= record && fn_1_1664AC(ptr_Nwc24Manager__6System) < 5) {
        GhostFile ghost;
        ghost.read(*spInstance__Q26System10RaceConfig->race.ghost);
        if (ghost.hasInputs()) {
            Time ghostTime(ghost.raceTime);
            Time raceTime;
            raceTime = *spInstance__Q26System11RaceManager->getPlayer(getHudPlayerId__Q26System10RaceConfigFUc(spInstance__Q26System10RaceConfig, 0))->raceTime;
            if (raceTime < ghostTime) {
                return 0x29;
            }
        }
    }
    return 0x21;
}

void fn_1_34DA80(ResultLeaderboard* self) {
    UI::Text::Info info;
    License* license = spInstance__Q26System15SaveDataManager->getCurrentLicense();
    s32 character = spInstance__Q26System10RaceConfig->race.players[0].character;
    s32 vehicle = spInstance__Q26System10RaceConfig->race.players[0].vehicle;
    Time raceTime;
    raceTime = *spInstance__Q26System11RaceManager->players[0]->raceTime;
    sInstance__Q22UI10SectionMgr->params->leaderboardPosition = -1;
    if (raceTime.valid) {
        SectionParams* params = sInstance__Q22UI10SectionMgr->params;
        params->leaderboardPosition = fn_1_166194(ptr_Nwc24Manager__6System, &raceTime);
    }
    if (sInstance__Q22UI10SectionMgr->params->leaderboardPosition != -1) {
        LeaderboardEntry entry(raceTime);
        entry.character = spInstance__Q26System10RaceConfig->race.players[0].character;
        entry.vehicle = spInstance__Q26System10RaceConfig->race.players[0].vehicle;
        entry.controller = getType__Q22UI10SectionPadFUl(getCurrentID__Q22UI10SectionPadCFUl(sInstance__Q22UI10SectionMgr->registeredPads, 0));
        const MiiData& mii = getStoreData__Q26System10MiiManagerFP12RFLStoreDataPC11RFLCreateID(getMii__Q22UI8MiiGroupFl(sInstance__Q22UI10SectionMgr->params->miis, 0) + 0x94);
        entry.mii = mii;
        fn_1_1665DC(ptr_Nwc24Manager__6System, &entry, sInstance__Q22UI10SectionMgr->params->leaderboardPosition);
        notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveManager);
    }
    if (sInstance__Q22UI10SectionMgr->params->leaderboardPosition == 0) {
        GhostFile ghost;
        ghost.init(0);
        if (ghost.hasInputs()) {
            requestSaveGhost__Q22UI14RKSYSRequesterFQ22UI14GhostGroupTypeUcPCQ26System9GhostFile(sInstance__Q22UI10SectionMgr->saveManager, 5, 0, &ghost);
        }
    }
    for (u32 i = 0; i < 5; i++) {
        CtrlRaceResult* result = self->results[(u8)i];
        setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "position", GetPositionBMGId(i + 1), 0);
        resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(result, "total_point");
        LeaderboardEntry rankedEntry;
        LeaderboardEntry* entry;
        if (sInstance__Q22UI10SectionMgr->curSection->id == SECTION_2D) {
            fn_1_166300(ptr_Nwc24Manager__6System, i, &rankedEntry);
            entry = &rankedEntry;
        } else {
            entry = getCourseLeaderboardEntry__Q26System7LicenseFUlQ26System8CourseId(license, i, spInstance__Q26System10RaceConfig->race.course);
        }
        if (entry != 0) {
            if (entry->time.valid) {
                setTimeInfo(info, entry->time);
                setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "time", 0x578, &info);
                fillCharacter__Q22UI14CtrlRaceResultFUc(result, 0);
                setCharacter__Q22UI14CtrlRaceResultFl(result, entry->character);
                if ((u8)i == sInstance__Q22UI10SectionMgr->params->leaderboardPosition) {
                    highlightLocalPlayer__Q22UI14CtrlRaceResultFUl(result, 0);
                } else {
                    showOtherPlayer__Q22UI14CtrlRaceResultFUl(result, 0);
                }
                setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "player_name", fn_1_32312C(entry->vehicle), 0);
                if (entry->controller == 0) {
                    setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "handle_text", 0x25f2, 0);
                } else {
                    resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(result, "handle_text");
                }
            } else {
                setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "time", 0x579, 0);
                setCharacter__Q22UI14CtrlRaceResultFl(result, -1);
            }
        }
        resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(result, "total_score");
        resetTextBoxMessage__Q22UI15LayoutUIControlFPCc(result, "get_point");
    }

    CtrlRaceResult* result = self->results[5];
    if (sInstance__Q22UI10SectionMgr->params->leaderboardPosition != -1) {
        result->isHidden = true;
    } else {
        result->isHidden = false;
        setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "position", 0x4cb, 0);
        if (raceTime.valid) {
            setTimeInfo(info, raceTime);
            setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "time", 0x578, &info);
        } else {
            setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "time", 0x579, 0);
        }
        highlightLocalPlayer__Q22UI14CtrlRaceResultFUl(result, 0);
        setCharacter__Q22UI14CtrlRaceResultFl(result, character);
        setTextBoxMessage__Q22UI15LayoutUIControlFPCcUlPCQ32UI4Text4Info(result, "player_name", fn_1_32312C(vehicle), 0);
    }
}

s32 fn_1_34DFF8() {
    return 6;
}

s32 fn_1_34E000() {
    return 0x26;
}

void* fn_1_34E008(ResultLeaderboard* self, s32 type) {
    if (self != 0) {
        if (self != 0) {
            if (self != 0) {
                __dt__Q22UI22PageManipulatorManagerFv(self->inputManager, -1);
                __dt__Q22UI4PageFv(self, 0);
            }
        }
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

const RuntimeTypeInfo* fn_1_34E078() {
    return &lbl_1_bss_702C;
}

void* TTLeaderboardPage_destroy(TTLeaderboard* self, s32 type) {
    if (self != 0) {
        __dt__Q22UI15LayoutUIControlFv(&self->ghostMessage, -1);
        if (self != 0) {
            if (self != 0) {
                __dt__Q22UI22PageManipulatorManagerFv(self->inputManager, -1);
                __dt__Q22UI4PageFv(self, 0);
            }
        }
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

const RuntimeTypeInfo* TTLeaderboardPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_7028;
}

void* WWLeaderboardUpdatePage_destroy(ResultLeaderboard* self, s32 type) {
    if (self != 0) {
        if (self != 0) {
            if (self != 0) {
                __dt__Q22UI22PageManipulatorManagerFv(self->inputManager, -1);
                __dt__Q22UI4PageFv(self, 0);
            }
        }
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

const RuntimeTypeInfo* WWLeaderboardUpdatePage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_7024;
}

void* GPVSLeaderboardTotalPage_destroy(ResultLeaderboard* self, s32 type) {
    if (self != 0) {
        if (self != 0) {
            if (self != 0) {
                __dt__Q22UI22PageManipulatorManagerFv(self->inputManager, -1);
                __dt__Q22UI4PageFv(self, 0);
            }
        }
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

const RuntimeTypeInfo* GPVSLeaderboardTotalPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_7020;
}

void* GPVSLeaderboardUpdatePage_destroy(ResultLeaderboard* self, s32 type) {
    if (self != 0) {
        if (self != 0) {
            if (self != 0) {
                __dt__Q22UI22PageManipulatorManagerFv(self->inputManager, -1);
                __dt__Q22UI4PageFv(self, 0);
            }
        }
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

const RuntimeTypeInfo* GPVSLeaderboardUpdatePage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_701C;
}

const RuntimeTypeInfo* fn_1_34E284() {
    return &lbl_1_bss_7018;
}

void* __vt__Q32UI5Pages22CompetitionLeaderboard[] = {
    0,
    0,
    (void*)fn_1_34E008,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)fn_1_34E000,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)GPVSLeaderboardUpdatePage_onInit,
    (void*)onDispose__Q22UI4PageFv,
    (void*)LeaderboardPage_onActivate,
    (void*)onDeactivate__Q22UI4PageFv,
    (void*)beforeEntranceAnimations__Q22UI4PageFv,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)LeaderboardPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)fn_1_34E078,
    (void*)GPVSLeaderboardUpdatePage_canEnd,
    (void*)fn_1_34DA80,
    (void*)GPVSLeaderboardUpdatePage_func_0x6c,
    (void*)fn_1_34DFF8,
};

void* __vt__Q32UI5Pages13TTLeaderboard[] = {
    0,
    0,
    (void*)TTLeaderboardPage_destroy,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)TTLeaderboardPage_getNextPage,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)TTLeaderboardPage_onInit,
    (void*)onDispose__Q22UI4PageFv,
    (void*)LeaderboardPage_onActivate,
    (void*)onDeactivate__Q22UI4PageFv,
    (void*)beforeEntranceAnimations__Q22UI4PageFv,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)LeaderboardPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)TTLeaderboardPage_GetRuntimeTypeInfo,
    (void*)GPVSLeaderboardUpdatePage_canEnd,
    (void*)TTLeaderboardPage_fillRows,
    (void*)GPVSLeaderboardUpdatePage_func_0x6c,
    (void*)TTLeaderboardPage_getRowCount,
};

void* __vt__Q32UI5Pages19WWLeaderboardUpdate[] = {
    0,
    0,
    (void*)WWLeaderboardUpdatePage_destroy,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)WWLeaderboardUpdatePage_getNextPage,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)WWLeaderboardUpdatePage_onInit,
    (void*)onDispose__Q22UI4PageFv,
    (void*)LeaderboardPage_onActivate,
    (void*)onDeactivate__Q22UI4PageFv,
    (void*)beforeEntranceAnimations__Q22UI4PageFv,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)LeaderboardPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)WWLeaderboardUpdatePage_GetRuntimeTypeInfo,
    (void*)GPVSLeaderboardUpdatePage_canEnd,
    (void*)WWLeaderboardUpdatePage_fillRows,
    (void*)GPVSLeaderboardUpdatePage_func_0x6c,
    (void*)GPVSLeaderboardUpdatePage_getRowCount,
};

void* __vt__Q32UI5Pages20GPVSLeaderboardTotal[] = {
    0,
    0,
    (void*)GPVSLeaderboardTotalPage_destroy,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)GPVSLeaderboardTotalPage_getNextPage,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)GPVSLeaderboardTotalPage_onInit,
    (void*)onDispose__Q22UI4PageFv,
    (void*)LeaderboardPage_onActivate,
    (void*)onDeactivate__Q22UI4PageFv,
    (void*)beforeEntranceAnimations__Q22UI4PageFv,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)LeaderboardPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)GPVSLeaderboardTotalPage_GetRuntimeTypeInfo,
    (void*)GPVSLeaderboardUpdatePage_canEnd,
    (void*)GPVSLeaderboardTotalPage_fillRows,
    (void*)GPVSLeaderboardUpdatePage_func_0x6c,
    (void*)GPVSLeaderboardUpdatePage_getRowCount,
};

void* __vt__Q32UI5Pages21GPVSLeaderboardUpdate[] = {
    0,
    0,
    (void*)GPVSLeaderboardUpdatePage_destroy,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)GPVSLeaderboardUpdatePage_getNextPage,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)GPVSLeaderboardUpdatePage_onInit,
    (void*)onDispose__Q22UI4PageFv,
    (void*)LeaderboardPage_onActivate,
    (void*)onDeactivate__Q22UI4PageFv,
    (void*)beforeEntranceAnimations__Q22UI4PageFv,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)LeaderboardPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)GPVSLeaderboardUpdatePage_GetRuntimeTypeInfo,
    (void*)GPVSLeaderboardUpdatePage_canEnd,
    (void*)GPVSLeaderboardUpdatePage_fillRows,
    (void*)GPVSLeaderboardUpdatePage_func_0x6c,
    (void*)GPVSLeaderboardUpdatePage_getRowCount,
};

void* __vt__Q32UI5Pages17ResultLeaderboard[] = {
    0,
    0,
    (void*)__dt__Q32UI5Pages17ResultLeaderboardFv,
    (void*)getTypeName__Q22UI4PageCFv,
    0,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)GPVSLeaderboardUpdatePage_onInit,
    (void*)onDispose__Q22UI4PageFv,
    (void*)LeaderboardPage_onActivate,
    (void*)onDeactivate__Q22UI4PageFv,
    (void*)beforeEntranceAnimations__Q22UI4PageFv,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)LeaderboardPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)fn_1_34E284,
    (void*)GPVSLeaderboardUpdatePage_canEnd,
    0,
    (void*)GPVSLeaderboardUpdatePage_func_0x6c,
    (void*)GPVSLeaderboardUpdatePage_getRowCount,
};
}
