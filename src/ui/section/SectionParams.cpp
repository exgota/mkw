// SectionParams: what the menus remember from one section to the next, for example the chosen characters, the order of
// the courses in a series, and the Miis of the players.
// Class layout and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
enum SectionId {
    SECTION_NONE = -1,
    SECTION_MAIN_MENU = 0x3f,
    SECTION_MAIN_MENU_FROM_LICENSE = 0x40,
    SECTION_MAIN_MENU_FROM_MENU = 0x41,
    SECTION_MAIN_MENU_NEW_LICENSE = 0x42,
    SECTION_MAIN_MENU_NO_LICENSE = 0x43,
};

struct Section {
    SectionId mId;
};

struct SectionMgr {
    Section* curSection;
};

typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;

// The Miis that a page shows.
struct MiiGroup {
    u8 data[0x98];
};

extern "C" {
void __dl__FPv(void*);
extern SectionMgr* sInstance__Q22UI10SectionMgr;
void __ct__Q22UI8MiiGroupFv(MiiGroup*);
void __dt__Q22UI8MiiGroupFv(MiiGroup*, int);
void init__Q22UI8MiiGroupFllPQ23EGG4Heap(MiiGroup*, u32 count, u32, u32);
void* getMii__Q22UI8MiiGroupFl(MiiGroup*, u32 index);
}

struct Random {
    u64 data[3];
};

struct StoreData {
    u8 data[0x4c];
};

struct Color {
    u8 r, g, b, a;
};

struct AdditionalInfo {
    u32 data[15];
};

struct Mii {
    virtual ~Mii();
    s32 mType;             // 0x04
    u8 mOfficialId;        // 0x08
    u8 mPlayerId;          // 0x09
    s32 mSource;           // 0x0c
    StoreData mStoreData;  // 0x10
    void* mMiddleDatabase; // 0x5c
    Color mColor;          // 0x60
    s32 mFavoriteColor;    // 0x64
    AdditionalInfo mInfo;  // 0x68
    u8 mIsLoaded;          // 0xa4
    u8 mIsUserMii;         // 0xa5
    u8 unkA6;
    s32 mWeight;           // 0xa8
    u8 unkAC;
    u8 unkAD;
    u8 unkAE;
    u32 unkB0;
    u32 unkB4;
}; // 0xb8

struct RacePlayer {
    Mii mMii;
    u8 padb8[0x38];
}; // 0xf0

struct RaceConfig {
    u8 pad000[0xc2c];
    RacePlayer mPlayers[12]; // of the race that the menus prepare
    Mii& getMii(u8 playerId) { return mPlayers[playerId].mMii; }
};

struct License {
    u8 pad0000[0x9124];
    s32 mDriftType; // 0x9124
    u8 pad9128[0x2c8];
}; // 0x93f0

struct SaveDataManager {
    u8 pad00[0x36];
    s16 mLicenseId;       // 0x36: the open license, -1 before one is chosen
    License mLicenses[4]; // 0x38
    License* getLicense() {
        return mLicenseId >= 0 ? &mLicenses[(u8)mLicenseId] : 0;
    }
};

struct InitScene {
    u8 pad00[0x34];
    void* mHeap; // 0x34
};

namespace System {
struct Time {
    ~Time();
    u32 data[3];
};
}
using System::Time;

struct GhostFile {
    u8 pad00[0x68];
    Time mLapTimes[5]; // 0x68
    u8 padA4[0x34];
    ~GhostFile() {}
}; // 0xd8

struct Combo {
    s32 mCharacter; // 0x0
    s32 mVehicle;   // 0x4
    s8 mRank;       // 0x8
};

// The two local players of one team, or one entry of a list of players.
struct PlayerEntry {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 unkC;
    u8 unkD;
    u8 unkE;
}; // 0x10

struct OnlineParams {
    s32 mRaceNumber;    // 0x00
    s32 mEngineClass;   // 0x04
    s8 mFriendIds[12];  // 0x08
    s32 mTeams[12][2];  // 0x14
    u8 unk74[12][2];    // 0x74
    u32 mRankMessageIds[12]; // 0x8c
    s32 mRegions[12];   // 0xbc
}; // 0xec

struct CourseChoice {
    s32 mCourseId; // 0x0
    s32 unk4;
};

struct GhostChoice {
    s32 mGroup;     // 0x0: 7 and up are the friends
    s32 mCourseId;  // 0x4
    s32 mLicenseId; // 0x8
};

struct ChannelState {
    s64 mLastGhostCheck;     // 0x0: when the page behind the main menu last looked for new ghosts
    u8 mGhostCheckResult[4]; // 0x8
    s32 mConnectionState;    // 0xc: 0 unknown, 1 set up, 2 no connection settings
};

// What the title screen shows next: the film or a race of the computer.
struct TitleParams {
    bool mIsMovieNext;    // 0x00
    s32 mNextPlayerCount; // 0x04
    s32 mNextMode;        // 0x08
    s32 mNextBattleType;  // 0x0c
    s32 mLastPlayerCount; // 0x10
    s32 mCourseId;        // 0x14
    s32 mArenaId;         // 0x18
}; // 0x1c

struct FriendIds {
    u64 unk0;
    u64 unk8;
};

struct Pair {
    s32 unk0;
    s32 unk4;
};

struct SectionParams {
    PlayerEntry mEntries[6]; // 0x000
    s32 mRaceNumber;         // 0x060
    s32 mRaceCount;          // 0x064
    s32 mRedWins;            // 0x068
    s32 mBlueWins;           // 0x06c
    s32 mLastWinningTeam;    // 0x070
    s32 mVehicleRestriction; // 0x074
    s32 mCourses[32];        // 0x078: the order in a VS series
    s32 mCourseCount;        // 0x0f8
    s32 mArenas[10];         // 0x0fc
    s32 mLocalPlayerCount;   // 0x124
    s32 mMenuCategory;       // 0x128
    s32 mCharacters[4];      // 0x12c
    s32 mVehicles[4];        // 0x13c
    s32 mLastCourseId;       // 0x14c
    s32 mLastArenaId;        // 0x150
    s32 unk154[4];           // 0x154
    s32 mDriftTypes[4];      // 0x164
    s32 mIsOddPlayer[4];     // 0x174
    s32 unk184;
    MiiGroup mPlayerMiis;    // 0x188
    Combo mCombos[2];        // 0x220
    MiiGroup mLocalMiis;     // 0x238
    OnlineParams mOnline;    // 0x2d0
    CourseChoice mChoice;    // 0x3bc
    GhostChoice mGhost;      // 0x3c4
    bool mIsNewRecord;       // 0x3d0
    s32 mFastestLap;         // 0x3d4
    bool unk3d8;
    GhostFile mGhostFile;    // 0x3dc
    s32 mRankingPosition;    // 0x4b4
    ChannelState mChannel;   // 0x4b8
    s32 unk4c8;
    TitleParams mTitle;      // 0x4cc
    u8 mLicenseCount;        // 0x4e8
    FriendIds mFriendIds;    // 0x4f0
    Pair unk500;
    s32 mJoinedFriend;       // 0x508
}; // 0x510

extern "C" {
void __ct__Q26System9GhostFileFv(void*);
void __ct__Q24Util6RandomFv(Random*);
void __dt__Q24Util6RandomFv(Random*, int);
u32 nextU32__Q24Util6RandomFUl(Random*, u32 end);
void* memset(void*, int, u32);
bool IsCupUnlocked(s32 cup, s32 engineClass, s32 isMirror, s32); // System::isCupUnlocked
extern InitScene* spInstance__Q26System9InitScene;
extern RaceConfig* spInstance__Q26System10RaceConfig;
extern SaveDataManager* spInstance__Q26System15SaveDataManager;

void SM98_reset(SectionParams*);
void changeLicense__Q22UI13SectionParamsFv(SectionParams*);
void SectionParams_setVStracks(SectionParams*, s32);
void SectionParams_setBattleArenas(SectionParams*, s32);

// The courses of every cup.
static const s32 lbl_1_rodata_5B18[8][4] = {
    {0x08, 0x01, 0x02, 0x04},
    {0x00, 0x05, 0x06, 0x07},
    {0x09, 0x0f, 0x0b, 0x03},
    {0x0e, 0x0a, 0x0c, 0x0d},
    {0x10, 0x14, 0x19, 0x1a},
    {0x1b, 0x1f, 0x17, 0x12},
    {0x15, 0x1e, 0x1d, 0x11},
    {0x18, 0x16, 0x13, 0x1c},
};

// The arenas of both battle cups.
static const s32 lbl_1_rodata_5B98[2][5] = {
    {0x21, 0x20, 0x23, 0x22, 0x24},
    {0x27, 0x28, 0x29, 0x25, 0x26},
};

static inline SectionId getSectionId(const Section* section) {
    return section->mId;
}

static inline void resetEntry(PlayerEntry* self) {
    self->unk0 = 0;
    self->unk4 = 2;
    self->unk8 = 0;
    self->unkC = 4;
    self->unkD = 0;
    self->unkE = 0;
}

static inline void resetCombo(Combo* self) {
    self->mCharacter = -1;
    self->mVehicle = -1;
}

static inline void resetChoice(CourseChoice* self) {
    self->mCourseId = 8;
    self->unk4 = 2;
}

static inline void resetGhostChoice(GhostChoice* self) {
    self->mGroup = 0;
    self->mCourseId = -1;
    self->mLicenseId = -1;
}

static inline void resetChannel(ChannelState* self) {
    self->mLastGhostCheck = 0;
    self->mGhostCheckResult[0] = 0;
    self->mGhostCheckResult[1] = 0;
    self->mGhostCheckResult[2] = 0;
    self->mGhostCheckResult[3] = 0;
    self->mConnectionState = 0;
}

static inline void resetTitle(TitleParams* self) {
    self->mIsMovieNext = true;
    self->mNextPlayerCount = 4;
    self->mNextMode = 3;
    self->mNextBattleType = 0;
    self->mLastPlayerCount = 4;
    self->mCourseId = -1;
    self->mArenaId = -1;
}

static inline void resetFriendIds(FriendIds* self) {
    memset(&self->unk0, 0, sizeof(self->unk0));
    memset(&self->unk8, 0, sizeof(self->unk8));
}

static inline void resetPair(Pair* self) {
    self->unk0 = 0;
    self->unk4 = 0;
}

static inline void resetBattle(SectionParams* self) {
    self->mLastWinningTeam = 2;
    self->mRedWins = 0;
    self->mBlueWins = 0;
}

static inline bool isCupUnlocked(s32 cup) {
    return IsCupUnlocked(cup, 0, 0, 0) || IsCupUnlocked(cup, 1, 0, 0) || IsCupUnlocked(cup, 2, 0, 0) || IsCupUnlocked(cup, 2, 1, 0);
}

static inline s32 getCup(s32 course) {
    for (s32 cup = 0; cup < 8; cup++) {
        for (s32 i = 0; i < 4; i++) {
            if (course == lbl_1_rodata_5B18[cup][i]) {
                return cup;
            }
        }
    }
    return -1;
}

// SectionParams::SectionParams
SectionParams* __ct__Q22UI13SectionParamsFv(SectionParams* self) {
    __ct__Q22UI8MiiGroupFv(&self->mPlayerMiis);
    __ct__Q22UI8MiiGroupFv(&self->mLocalMiis);
    __ct__Q26System9GhostFileFv(&self->mGhostFile);
    init__Q22UI8MiiGroupFllPQ23EGG4Heap(&self->mPlayerMiis, 12, 0x24, (u32)spInstance__Q26System9InitScene->mHeap);
    init__Q22UI8MiiGroupFllPQ23EGG4Heap(&self->mLocalMiis, 2, 0, (u32)spInstance__Q26System9InitScene->mHeap);
    self->unk184 = 0;
    SM98_reset(self);
    changeLicense__Q22UI13SectionParamsFv(self);
    return self;
}

// SectionParams::~SectionParams
SectionParams* __dt__Q22UI13SectionParamsFv(SectionParams* self, int type) {
    if (self) {
        self->mGhostFile.~GhostFile();
        __dt__Q22UI8MiiGroupFv(&self->mLocalMiis, -1);
        __dt__Q22UI8MiiGroupFv(&self->mPlayerMiis, -1);
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

void reset__Q22UI8MiiGroupFv(MiiGroup*);
void reset__Q22UI12OnlineParamsFv(OnlineParams*);

// SectionParams::reset
void SM98_reset(SectionParams* self) {
    for (s32 i = 0; i < 6; i++) {
        resetEntry(&self->mEntries[i]);
    }
    reset__Q22UI8MiiGroupFv(&self->mPlayerMiis);
    resetCombo(&self->mCombos[0]);
    resetCombo(&self->mCombos[1]);
    reset__Q22UI8MiiGroupFv(&self->mLocalMiis);
    reset__Q22UI12OnlineParamsFv(&self->mOnline);
    resetChoice(&self->mChoice);
    resetGhostChoice(&self->mGhost);
    resetChannel(&self->mChannel);
    self->unk4c8 = -1;
    resetTitle(&self->mTitle);
    self->mLicenseCount = 0;
    resetFriendIds(&self->mFriendIds);
    resetPair(&self->unk500);
    self->mJoinedFriend = -1;
    self->mIsNewRecord = false;
    self->unk3d8 = false;
    self->mFastestLap = 0;
    self->mRaceNumber = 0;
    self->mRaceCount = 4;
    self->mVehicleRestriction = 2;
    self->mLocalPlayerCount = 1;
    resetBattle(self);
}

// SectionParams::resetOnline
void resetMiisGhostsAndSub__Q22UI13SectionParamsFv(SectionParams* self) {
    reset__Q22UI8MiiGroupFv(&self->mPlayerMiis);
    resetCombo(&self->mCombos[0]);
    resetCombo(&self->mCombos[1]);
    reset__Q22UI8MiiGroupFv(&self->mLocalMiis);
    reset__Q22UI12OnlineParamsFv(&self->mOnline);
    resetChoice(&self->mChoice);
    resetGhostChoice(&self->mGhost);
    self->mLicenseCount = 0;
    resetPair(&self->unk500);
}

// SectionParams::resetBattle
void SectionParams_resetBattleParams(SectionParams* self) {
    resetBattle(self);
}

void fn_1_D2F10(PlayerEntry* self) {
    resetEntry(self);
}

// SectionParams::shuffleCourses
void SectionParams_randomizeVSTracks(SectionParams* self) {
    Random random;
    __ct__Q24Util6RandomFv(&random);
    s32 first;
    do {
        first = nextU32__Q24Util6RandomFUl(&random, 32);
    } while (!isCupUnlocked(getCup(first)));
    SectionParams_setVStracks(self, first);
    for (s32 i = 0; i < self->mCourseCount; i++) {
        u32 other = nextU32__Q24Util6RandomFUl(&random, self->mCourseCount);
        s32 course = self->mCourses[i];
        self->mCourses[i] = self->mCourses[other];
        self->mCourses[other] = course;
    }
    __dt__Q24Util6RandomFv(&random, -1);
}

// SectionParams::setCourses: all unlocked courses in the normal order, beginning with this one
void SectionParams_setVStracks(SectionParams* self, s32 first) {
    bool isFound;
    s32 i, j;
    s32 count, cup, index;
    index = 0;
    cup = 0;
    isFound = false;
    for (i = 0; !isFound && i < 8; i++) {
        for (j = 0; j < 4; j++) {
            if (first == lbl_1_rodata_5B18[i][j]) {
                index = j;
                cup = i;
                isFound = true;
                break;
            }
        }
    }
    self->mCourseCount = 0;
    for (i = 0; i < 8; i++) {
        if (isCupUnlocked(i)) {
            self->mCourseCount += 4;
        }
    }
    s32 next = index;
    count = 0;
    while (count < self->mCourseCount) {
        if (isCupUnlocked(cup)) {
            for (; count < self->mCourseCount && next < 4; next++, count++) {
                self->mCourses[count] = lbl_1_rodata_5B18[cup][next];
            }
            next = 0;
        }
        cup = (cup + 1) % 8;
    }
}

// SectionParams::isCourseUnlocked
bool SectionParams_isCourseUnlockedInOneCC(s32 course) {
    return isCupUnlocked(getCup(course));
}

// SectionParams::isCupUnlocked
bool SectionParams_isCupUnlockedInOneCC(s32 cup) {
    return isCupUnlocked(cup);
}

// SectionParams::shuffleArenas
void SectionParams_randomizeBattleArenas(SectionParams* self) {
    Random random;
    __ct__Q24Util6RandomFv(&random);
    SectionParams_setBattleArenas(self, nextU32__Q24Util6RandomFUl(&random, 10) + 0x20);
    for (s32 i = 0; i < 10; i++) {
        u32 other = nextU32__Q24Util6RandomFUl(&random, 10);
        s32 arena = self->mArenas[i];
        self->mArenas[i] = self->mArenas[other];
        self->mArenas[other] = arena;
    }
    __dt__Q24Util6RandomFv(&random, -1);
}

// SectionParams::setArenas: all arenas in the normal order, beginning with this one
void SectionParams_setBattleArenas(SectionParams* self, s32 first) {
    bool isFound;
    s32 i, j;
    s32 count, cup, index;
    index = 0;
    cup = 0;
    isFound = false;
    for (i = 0; !isFound && i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (first == lbl_1_rodata_5B98[i][j]) {
                index = j;
                cup = i;
                isFound = true;
                break;
            }
        }
    }
    count = 0;
    while (count < 10) {
        for (; count < 10 && index < 5; index++, count++) {
            self->mArenas[count] = lbl_1_rodata_5B98[cup][index];
        }
        index = 0;
        cup = (cup + 1) % 2;
    }
}

static inline bool hasMii(MiiGroup* group, u32 index) {
    return getMii__Q22UI8MiiGroupFl(group, index) != 0;
}

// SectionParams::copyMiisToRace
void copyMiisToRaceConfig__Q22UI13SectionParamsFv(SectionParams* self) {
    for (s32 i = 0; i < 12; i++) {
        if (hasMii(&self->mPlayerMiis, i)) {
            spInstance__Q26System10RaceConfig->getMii(i) = *(const Mii*)getMii__Q22UI8MiiGroupFl(&self->mPlayerMiis, i);
        }
    }
}

// OnlineParams::resetRace
void reset__Q22UI11PlayerComboFv(OnlineParams* self) {
    self->mRaceNumber = -1;
    self->mEngineClass = -1;
}

// OnlineParams::reset
void reset__Q22UI12OnlineParamsFv(OnlineParams* self) {
    self->mRaceNumber = -1;
    self->mEngineClass = 0;
    for (s32 i = 0; i < 12; i++) {
        self->mFriendIds[i] = -1;
        self->mRankMessageIds[i] = 0;
        self->mRegions[i] = 0xf;
    }
    for (s32 i = 0; i < 12; i++) {
        // This writes past the two players of a console; the last ones clear the first messages.
        for (s32 j = 0; j < 12; j++) {
            self->mTeams[i][j] = 2;
            self->unk74[i][j] = 0xff;
        }
    }
}

// OnlineParams::getRank
u8 calcRank__Q22UI12OnlineParamsFll(u32 wheel, u32 stars) {
    return stars + wheel * 4;
}

// OnlineParams::setRank
void setRankBMG__Q22UI12OnlineParamsFUcUc(OnlineParams* self, u8 playerId, u32 rank) {
    self->mRankMessageIds[playerId] = rank < 12 ? rank + 0x25ee : 0;
}

void fn_1_D39B8(CourseChoice* self) {
    resetChoice(self);
}

void fn_1_D39CC(GhostChoice* self) {
    resetGhostChoice(self);
}

void fn_1_D39E4(ChannelState* self) {
    resetChannel(self);
}

void fn_1_D3A08(s32* self) {
    *self = -1;
}

// TitleParams::TitleParams
TitleParams* TitleParams_construct(TitleParams* self) {
    resetTitle(self);
    return self;
}

// TitleParams::next: film, one race of every kind, film, ...
void reset__Q22UI11TitleParamsFv(TitleParams* self) {
    if (self->mIsMovieNext) {
        self->mIsMovieNext = false;
        switch (self->mNextMode) {
        case 1:
            switch (self->mNextPlayerCount) {
            case 2:
                self->mNextPlayerCount = 3;
                break;
            case 3:
                self->mNextPlayerCount = 4;
                break;
            case 4:
                self->mNextMode = 3;
                switch (self->mLastPlayerCount) {
                case 2:
                    self->mNextPlayerCount = 3;
                    break;
                case 3:
                    self->mNextPlayerCount = 4;
                    break;
                case 4:
                    self->mNextPlayerCount = 2;
                    break;
                }
                switch (self->mNextBattleType) {
                case 0:
                    self->mNextBattleType = 1;
                    break;
                case 1:
                    self->mNextBattleType = 0;
                    break;
                }
                break;
            }
            break;
        case 3:
            self->mLastPlayerCount = self->mNextPlayerCount;
            self->mNextMode = 1;
            self->mNextPlayerCount = 2;
            break;
        }
    } else {
        self->mIsMovieNext = true;
    }
}

// TitleParams::skipMovie
void TitleParams_forceDemo(TitleParams* self) {
    self->mIsMovieNext = false;
}

void fn_1_D3B54(FriendIds* self) {
    resetFriendIds(self);
}

void reset__Q23Net14DisconnectInfoFv(Pair* self) {
    resetPair(self);
}

void fn_1_D3BA8(s32* self) {
    *self = -1;
}

// SectionParams::getCourse: the course at this place of the normal order
s32 SectionParams_trackIdxToCourseId(s32 index) {
    return lbl_1_rodata_5B18[index / 4][index % 4];
}

// SectionParams::getCourseIndex
s32 courseIdToTrackIdx__Q22UI13SectionParamsFQ22UI8CourseId(s32 course) {
    for (s32 cup = 0; cup < 8; cup++) {
        for (s32 i = 0; i < 4; i++) {
            if (course == lbl_1_rodata_5B18[cup][i]) {
                return cup * 4 + i;
            }
        }
    }
    return -1;
}

// SectionParams::getCup
s32 getCupForCourseId(s32 course) {
    for (s32 cup = 0; cup < 8; cup++) {
        for (s32 i = 0; i < 4; i++) {
            if (course == lbl_1_rodata_5B18[cup][i]) {
                return cup;
            }
        }
    }
    return -1;
}

// SectionParams::getBattleCup
s32 SectionParams_arenaIdToCupIdx(s32 arena) {
    switch (arena) {
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
        return 0;
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
        return 1;
    }
    return -1;
}

// SectionParams::changeLicense: the choices of a player who has just opened a license
void changeLicense__Q22UI13SectionParamsFv(SectionParams* self) {
    Section* section = sInstance__Q22UI10SectionMgr->curSection;
    if (section) {
        switch (getSectionId(section)) {
        case SECTION_MAIN_MENU:
        case SECTION_MAIN_MENU_FROM_LICENSE:
        case SECTION_MAIN_MENU_FROM_MENU:
        case SECTION_MAIN_MENU_NEW_LICENSE:
        case SECTION_MAIN_MENU_NO_LICENSE:
            self->mMenuCategory = 0;
            break;
        default:
            self->mMenuCategory = -1;
            break;
        }
    } else {
        self->mMenuCategory = 0;
    }
    for (s32 i = 0; i < 4; i++) {
        self->mCharacters[i] = -1;
        self->mVehicles[i] = -1;
        self->unk154[i] = 0;
        License* license = spInstance__Q26System15SaveDataManager->getLicense();
        self->mDriftTypes[i] = license ? license->mDriftType : 2;
        self->mIsOddPlayer[i] = i % 2 ? 1 : 0;
    }
    self->mCharacters[0] = 0;
    self->mLastCourseId = 8;
    self->mLastArenaId = 0x21;
    self->mChoice.unk4 = 0;
    self->mChoice.mCourseId = 8;
}

}
