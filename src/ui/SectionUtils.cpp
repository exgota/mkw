#include <rk_types.h>
#include <system/RaceConfig.hpp>

struct RacePauseMgr {
    void** vtable;
    int pauseRequests;
};

struct Section {
    int id;
    u8 pad[0x385];
    bool paused;
};

struct Settings {
    u8 data[16];
};

struct Context {
    Settings settings[6];
    u8 pad60[0x18];
    int tracks[32];
    int trackCount;
    int arenas[10];
    int playerCount;
    u8 pad128[0x3c8 - 0x128];
    int ghostCourse;
};

struct SectionMgr {
    Section* current;
    u8 pad04[0x94];
    Context* context;
};

struct Disposable {
    virtual void destroy(int) = 0;
};

extern "C" {
RacePauseMgr* lbl_1_bss_7050;
extern void* lbl_1_data_287A0[];
extern SectionMgr* sInstance__Q22UI10SectionMgr;

RacePauseMgr* RacePauseMgr_construct(RacePauseMgr* self);

RacePauseMgr* RacePauseMgr_createInstance() {
    if (!lbl_1_bss_7050) {
        RacePauseMgr* mgr = (RacePauseMgr*)::operator new(sizeof(RacePauseMgr));
        if (mgr)
            RacePauseMgr_construct(mgr);
        lbl_1_bss_7050 = mgr;
    }
    return lbl_1_bss_7050;
}

RacePauseMgr* RacePauseMgr_construct(RacePauseMgr* self) {
    self->vtable = lbl_1_data_287A0;
    self->pauseRequests = 0;
    return self;
}

void RacePauseMgr_destroyInstance() {
    if (lbl_1_bss_7050) {
        if (lbl_1_bss_7050)
            ((Disposable*)lbl_1_bss_7050)->destroy(1);
        lbl_1_bss_7050 = 0;
    }
}

RacePauseMgr* RacePauseMgr_destroy(RacePauseMgr* self, int deleting) {
    if (self && deleting > 0)
        ::operator delete(self);
    return self;
}

void RacePauseMgr_requestPause(RacePauseMgr* self) {
    sInstance__Q22UI10SectionMgr->current->paused = true;
    ++self->pauseRequests;
}

void RacePauseMgr_requestUnpause(RacePauseMgr* self) {
    sInstance__Q22UI10SectionMgr->current->paused = false;
    --self->pauseRequests;
}

int fn_1_34FD70() {
    switch (sInstance__Q22UI10SectionMgr->current->id) {
    case 0x19:
    case 0x1e:
    case 0x2e:
        return 0x1e;
    case 0x1a:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
        if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
            System::RaceConfig::Settings::MODE_FLAG_TEAMS) {
            switch (System::RaceConfig::spInstance->mRaceScenario.mLocalPlayerCount) {
            case 0: case 1: return 0x24;
            case 2: return 0x25;
            case 3: return 0x26;
            case 4: return 0x27;
            }
        } else {
            switch (System::RaceConfig::spInstance->mRaceScenario.mLocalPlayerCount) {
            case 0: case 1: return 0x20;
            case 2: return 0x21;
            case 3: return 0x22;
            case 4: return 0x23;
            }
        }
        break;
    case 0x1b:
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2b:
        switch (System::RaceConfig::spInstance->mRaceScenario.mLocalPlayerCount) {
        case 0: case 1: return 0x28;
        case 2: return 0x29;
        case 3: return 0x2a;
        case 4: return 0x2b;
        }
        break;
    case 0x1f:
    case 0x2f:
        return 0x1f;
    case 0x1c:
    case 0x2c:
        return 0x2c;
    case 0x1d:
    case 0x2d:
        return 0x2d;
    default: return -1;
    }
    return -1;
}

int fn_1_34FEC8() {
    switch (sInstance__Q22UI10SectionMgr->current->id) {
    case 0x1e:
        return 0xc;
    case 0x1f:
        return 0xd;
    case 0x20:
        return 0xe;
    case 0x21:
        return 0xf;
    case 0x22:
        return 0x10;
    case 0x23:
        return 0x11;
    case 0x24:
        return 0xe;
    case 0x25:
        return 0xf;
    case 0x26:
        return 0x10;
    case 0x27:
        return 0x11;
    case 0x28:
        return 0x12;
    case 0x29:
        return 0x13;
    case 0x2a:
        return 0x14;
    case 0x2b:
        return 0x15;
    case 0x68:
        return 0x40;
    case 0x6a:
        return 0x40;
    case 0x6b:
        return 0x41;
    case 0x69:
        return 0x41;
    case 0x70:
        return 0x42;
    case 0x71:
        return 0x42;
    default: return -1;
    }
}

int fn_1_34FFA4() {
    switch (sInstance__Q22UI10SectionMgr->current->id) {
    case 0x19:
    case 0x1e:
    case 0x2e:
        return 0x19;
    case 0x1a:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x26:
    case 0x27:
        return 0x1a;
    case 0x1b:
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2b:
        return 0x1b;
    case 0x2c:
        return 0x1c;
    default: return -1;
    }
}

int fn_1_350000(int id) {
    switch (id) {
    case 0x1:
    case 0x2:
    case 0x4:
    case 0x8:
        return 0x0;
    case 0x0:
    case 0x5:
    case 0x6:
    case 0x7:
        return 0x1;
    case 0x3:
    case 0x9:
    case 0xb:
    case 0xf:
        return 0x2;
    case 0xa:
    case 0xc:
    case 0xd:
    case 0xe:
        return 0x3;
    case 0x10:
    case 0x14:
    case 0x19:
    case 0x1a:
        return 0x4;
    case 0x12:
    case 0x17:
    case 0x1b:
    case 0x1f:
        return 0x5;
    case 0x11:
    case 0x15:
    case 0x1d:
    case 0x1e:
        return 0x6;
    case 0x13:
    case 0x16:
    case 0x18:
    case 0x1c:
        return 0x7;
    default: return -1;
    }
}

int fn_1_350068(int course) {
    switch (course) {
    case 0x20 ... 0x24: return 0;
    case 0x25 ... 0x29: return 1;
    default: return -1;
    }
}

int fn_1_35009C(int id) {
    switch (id) {
    case 0x1e:
    case 0x1f:
    case 0x20:
    case 0x24:
    case 0x28:
    case 0x2c:
    case 0x2d:
    case 0x2e:
    case 0x2f:
    case 0x30:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x48:
    case 0x49:
    case 0x4a:
    case 0x4e:
    case 0x4f:
    case 0x50:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
    case 0x68:
    case 0x6a:
    case 0x6c:
    case 0x6e:
    case 0x70:
    case 0x71:
    case 0x72:
    case 0x73:
    case 0x7f:
    case 0x80:
    case 0x81:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
        return 0x1;
    default: return 0;
    }
}

bool IsOnlineSection(int id) {
    if ((id >= 0x5b && id <= 0x67) || (id >= 0x55 && id <= 0x59) ||
           (id >= 0x83 && id <= 0x84) || id == 0xa5)
        return true;
    return false;
}

bool IsGhostRaceSection(int id) { return (u32)(id - 0x7f) <= 2; }
bool IsTournamentSection(int id) { return (u32)(id - 0x85) <= 1; }

u8 GetActiveRacedataPlayers() {
    System::RaceConfig::Player* players =
        System::RaceConfig::spInstance->mMenuScenario.mPlayers;
    u8 count = 0;
    for (u8 i = 0; i < 12; i++)
        if (players[i].mPlayerType != System::RaceConfig::Player::TYPE_NONE)
            ++count;
    return count;
}

u8 GetLocalPlayerCount() { return sInstance__Q22UI10SectionMgr->context->playerCount; }

Settings* fn_1_350260() {
    int index = 0;
    switch (System::RaceConfig::spInstance->mRaceScenario.mSettings.mGameMode) {
    case 0: index = 4; break;
    case 2: index = 5; break;
    case 1:
        index = 2;
        if (GetLocalPlayerCount() == 1)
            index = 0;
        break;
    }
    return &sInstance__Q22UI10SectionMgr->context->settings[index];
}

Settings* fn_1_3502D8(int index) {
    return &sInstance__Q22UI10SectionMgr->context->settings[index];
}

int GetNextVSTrack(int race) {
    Context* context = sInstance__Q22UI10SectionMgr->context;
    return context->tracks[race % context->trackCount];
}

int fn_1_35031C(int race) {
    Context* context = sInstance__Q22UI10SectionMgr->context;
    race %= 10;
    return context->arenas[race];
}
struct SaveManager {
    u8 pad[0x18];
    System::RawGhostFile* ghost;
    u8 pad1C[0x36 - 0x1c];
    s16 license;
    u8 pad38[0x25000 - 0x38];
    bool busy;
    volatile int result;
};

extern SaveManager* spInstance__Q26System15SaveDataManager;
void VIWaitForRetrace();
void loadGhostAsync__Q26System15SaveDataManagerFUllUcl(SaveManager*, u32, int, u8, int);

static inline int waitForGhost(SaveManager* save) {
    while (save->busy)
        VIWaitForRetrace();
    return save->result;
}

static inline System::RawGhostFile* getGhost(SaveManager* save) {
    return save->ghost->isValid() ? save->ghost : 0;
}

bool fn_1_350358(unsigned course) {
    sInstance__Q22UI10SectionMgr->context->ghostCourse = course;
    SaveManager* save = spInstance__Q26System15SaveDataManager;
    loadGhostAsync__Q26System15SaveDataManagerFUllUcl(save, (u8)save->license, 0, 0, course);
    waitForGhost(spInstance__Q26System15SaveDataManager);
    if (spInstance__Q26System15SaveDataManager->ghost->isValidFor(course)) {
        System::RaceConfig::spInstance->mMenuScenario.mPlayers[1].mPlayerType =
            System::RaceConfig::Player::TYPE_GHOST;
        System::RaceConfig::spInstance->setGhost(
            getGhost(spInstance__Q26System15SaveDataManager));
        return true;
    }
    System::RaceConfig::spInstance->mMenuScenario.mPlayers[1].mPlayerType =
        System::RaceConfig::Player::TYPE_NONE;
    return false;
}

bool fn_1_350478(int index) {
    SaveManager* save = spInstance__Q26System15SaveDataManager;
    loadGhostAsync__Q26System15SaveDataManagerFUllUcl(save, (u8)save->license, 1, index, -1);
    waitForGhost(spInstance__Q26System15SaveDataManager);
    System::RaceConfig::spInstance->mMenuScenario.mPlayers[1].mPlayerType =
        System::RaceConfig::Player::TYPE_GHOST;
    System::RaceConfig::spInstance->setGhost(
        getGhost(spInstance__Q26System15SaveDataManager));
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId =
        static_cast<System::CourseId>(-1);
    return true;
}

struct Time {
    u32 pad;
    u16 minutes;
    u8 seconds;
    u16 milliseconds;
};

struct TextInfo {
    u8 pad[0x24];
    int messages[9];
};

void TimerToTextInfo__FRCQ26System4TimeRQ32UI4Text4Info(const Time& time, TextInfo& text) {
    int minutes, seconds, milliseconds;
    if (time.minutes > 99) {
        minutes = 99;
        seconds = 59;
        milliseconds = 999;
    } else {
        minutes = (u8)time.minutes;
        seconds = time.seconds;
        milliseconds = time.milliseconds;
    }
    text.messages[0] = 0x2580 + minutes / 10;
    text.messages[1] = 0x2580 + minutes % 10;
    text.messages[2] = 0x258a;
    text.messages[3] = 0x2580 + seconds / 10;
    text.messages[4] = 0x2580 + seconds % 10;
    text.messages[5] = 0x258b;
    text.messages[6] = 0x2580 + milliseconds / 100;
    text.messages[7] = 0x2580 + milliseconds / 10 % 10;
    text.messages[8] = 0x2580 + milliseconds % 10;
}

int getSceneId__Q22UI7SectionFQ22UI9SectionId(int);
bool isMenuScene(int id) {
    return getSceneId__Q22UI7SectionFQ22UI9SectionId(id) == 2;
}

int fn_1_350674() {
    int players = GetLocalPlayerCount();
    switch (System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode) {
    case 1: { int result = 2; if (players == 1) result = 0; return result; }
    case 3: return players == 1 ? 1 : 3;
    default: return -1;
    }
}

static inline bool isBattleMode(int mode) {
    bool battle = true;
    if (mode != 3 && mode != 9)
        battle = false;
    return battle;
}

bool IsBattle() {
    int mode = System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode;
    bool battle = true;
    if (!isBattleMode(mode) && mode != 10)
        battle = false;
    return battle;
}

void* lbl_1_data_287A0[] = {0, 0, (void*)RacePauseMgr_destroy, 0};
}
