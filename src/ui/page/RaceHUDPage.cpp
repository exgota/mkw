#include <ui/RuntimeTypeInfo.hpp>

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned long u32;
typedef long s32;
typedef float f32;

namespace nw4r {
namespace snd {
struct SoundHandle {
    void* mSound;
    SoundHandle() : mSound(0) {}
    void DetachSound();
};
}
}

namespace System {
struct Time {
    void* vtbl; // 0x00
    u16 min;    // 0x04
    u8 sec;     // 0x06
    u8 pad07;
    u16 ms;     // 0x08
    u8 valid;   // 0x0a
    u8 pad0b;
    inline Time();
    inline Time(bool isValid);
    ~Time() { u8 i; }
    void operator=(const Time& other) {
        min = other.min;
        sec = other.sec;
        ms = other.ms;
        valid = other.valid;
    }
    bool operator<(const Time& other) const {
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
}; // 0x0c

struct Rating {
    void* vtbl;  // 0x00
    u16 points;  // 0x04
    inline Rating(const u16& value);
    ~Rating() { u8 i; }
    void add(s32 change) {
        s32 value = change + points;
        if (value < 1) {
            value = 1;
        } else if (value > 9999) {
            value = 9999;
        }
        points = value;
    }
}; // 0x08

struct RawGhostFile;

struct GhostFile {
    bool isValid;     // 0x00
    u8 pad01[0x67];
    u8 lapTimes[0x3c]; // 0x68
    Time raceTime;    // 0xa4
    u8 padb0[0x24];
    void* inputs;     // 0xd4

    GhostFile();
    inline ~GhostFile();
    bool read(const RawGhostFile& file);
    bool hasInputs() const { return isValid && inputs != 0; }
}; // 0xd8

struct RaceConfigPlayer {
    u8 pad00[0x10];
    s32 type; // 0x10
    u8 pad14[0xdc];
}; // 0xf0

struct RaceScenario {
    u8 pad00[4];
    u8 playerCount;               // 0x04
    u8 pad05;
    u8 localPlayerCount;          // 0x06
    u8 pad07;
    RaceConfigPlayer players[12]; // 0x08
    s32 course;                   // 0xb48
    u32 engineClass;              // 0xb4c
    s32 gameMode;                 // 0xb50
    s32 cameraMode;               // 0xb54
    u8 padb58[0x18];
    u32 modeFlags;                // 0xb70
    u8 padb74[8];
    u16 padb7c;
    u16 competitionType;          // 0xb7e
    u8 padb80[0x6c];
    RawGhostFile* ghost;          // 0xbec

    bool isOnline() const {
        bool result = false;
        if (gameMode >= 7 && 10 >= gameMode) {
            result = true;
        }
        return result;
    }
    const RaceConfigPlayer& getPlayer(u8 index) const { return players[index]; }
}; // 0xbf0

struct RaceConfig {
    u8 pad0000[0x20];
    RaceScenario race; // 0x20
    RaceScenario menu; // 0xc10

    bool isOnline() const {
        bool result = false;
        if (race.gameMode >= 7 && 10 >= race.gameMode) {
            result = true;
        }
        return result;
    }

    s16 updateRating(u8 player);
    u8 getHudPlayerId(u8 player);
    static RaceConfig* spInstance;
};

struct RaceManagerPlayer {
    u8 pad00[0x38];
    u32 flags;      // 0x38
    u8 pad3c[4];
    Time* raceTime; // 0x40
};

struct RaceManager {
    u8 pad00[0xc];
    RaceManagerPlayer** players; // 0x0c
    u8 pad10[0x10];
    u32 mTimer20; // 0x20
    u8 pad24[4];
    s32 stage;    // 0x28
    void getTime(Time*) const;
    static RaceManager* spInstance;
};

struct License {
    u8 pad0000[0x9018];
    u16 vsRating;      // 0x9018
    u8 pad901a[6];
    u16 battleRating;  // 0x9020
    u8 pad9022[0x26a];
    u32 ghostRaceWins; // 0x928c
    u32 ghostRaceLosses; // 0x9290
    u8 pad9294[0x156];
    u8 disconnects;    // 0x93ea
    u8 pad93eb[5];

    static u32 limit(u32 value) {
        if (value > 99999) {
            value = 99999;
        }
        return value;
    }
};

struct SaveDataManager {
    u8 pad00[0x36];
    s16 mCurLicense36; // 0x36
    License mLicenses[4]; // 0x38
    License* getCurrentLicense() {
        if (mCurLicense36 >= 0) {
            return &mLicenses[(u8)mCurLicense36];
        }
        return 0;
    }
    static SaveDataManager* spInstance;
};

struct KPadSub {
    u8 pad00[0x14];
    s32 type14; // 0x14
};

struct Controller {
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20();
    virtual f32 getReplayProgress(); // 0x24
};

struct KPadDirector {
    u8 pad00[8];
    Controller* controller; // 0x08
    u8 pad0c[0xe0];
    KPadSub* pEC; // 0xec
    static KPadDirector* spInstance;
};

extern void* ptr_Nwc24Manager;
}

namespace Kart {
struct KartObjectProxy {
    void* kartPhysicsEngine();
};
struct KartObjectManager {
    KartObjectProxy* getObject(s32 idx);
    static KartObjectManager* spInstance;
};
}

struct PausePage;

namespace UI {
namespace Text {
struct Info;
}

struct UIControl {
    void* vtbl;    // 0x00
    u8 pad04[0x7c];
    u8 hidden80;   // 0x80
    u8 pad81[0x17];
}; // 0x98

struct LayoutUIControl : UIControl {
    LayoutUIControl();
    u8 pad98[0x174 - 0x98];
    void setMessage(u32 bmgId, const Text::Info* info);
}; // 0x174

struct ControlLoader {
    ControlLoader(LayoutUIControl* ctrl);
    ~ControlLoader();
    void load(const char* dir, const char* name, const char* variant, const char** anims);
    double align8;
    u8 pad[0x20];
};

struct CtrlRaceRankNum : LayoutUIControl {
    u8 pad174[0x1a4 - 0x174];
    void load(const char*, u8);
};
struct CtrlRaceLap : LayoutUIControl {
    u8 pad174[0x19c - 0x174];
    void load(const char*, u8);
};
struct CtrlRaceItemWindow : LayoutUIControl {
    u8 pad174[0x1bc - 0x174];
};
struct CtrlRacePoint : LayoutUIControl {
    u8 pad174[0x19c - 0x174];
};
struct CtrlRaceBattleAddPoint : LayoutUIControl {
    u8 pad174[0x208 - 0x174];
};
struct CtrlRaceBattleTotalPoint : LayoutUIControl {
    u8 pad174[0x1b8 - 0x174];
};
struct CtrlRaceTime : LayoutUIControl {
    CtrlRaceTime(u8, s32);
    u8 pad174[0x1c4 - 0x174];
    void load(const char*, u8);
};
struct CtrlRace2DMap : LayoutUIControl {
    u8 pad174[0x1a4 - 0x174];
};
struct CtrlRaceGhostDiffTime : LayoutUIControl {
    u8 pad174[0x28c - 0x174];
    void load(const char*);
};
struct CtrlRaceLive : LayoutUIControl {
    u8 pad174[0x198 - 0x174];
};
struct CtrlRaceLiveMessage : LayoutUIControl {
    u8 pad174[0x1a0 - 0x174];
};
struct CtrlRaceScore : LayoutUIControl {
    u8 pad174[0x1a4 - 0x174];
    void load();
};
struct CtrlRaceWifiStartMessage : LayoutUIControl {
    u8 pad174[0x19c - 0x174];
};
struct CtrlRaceWifiFinishMessage : LayoutUIControl {
    u8 pad174[0x1a0 - 0x174];
    void load(u32, u8);
};
struct CtrlRaceWaitSymbol : LayoutUIControl {
    u8 pad174[0x19c - 0x174];
    void load(u32, u8);
};

struct Page {
    void addControl(s32 idx, UIControl* ctrl, u32 flags);
    void endStateAnimated(s32 dir, f32 delay);
    void playSound(u32 id, u32 a);
};

struct Section {
    s32 id;                 // 0x00
    u8 pad04[4];
    ::PausePage* pages[0xe0]; // 0x08
    u8 pad388[3];
    bool isPaused;          // 0x38b
};

struct GlobalContext {
    u8 pad00[0x3c4];
    s32 unk3c4; // 0x3c4
    u8 pad3c8[4];
    s32 ghostLicense; // 0x3cc
};

struct SectionMgr {
    Section* curSection;      // 0x00
    u8 pad04[8];
    s32 nextSectionId0c;      // 0x0c
    u8 pad10[0x80];
    void* saveGhostMgr90;     // 0x90
    u32 pad94;
    GlobalContext* globalCtx; // 0x98
    static SectionMgr* sInstance;
};

} // namespace UI

struct BalloonManager {
    u8 pad[0xc4];
};

struct CtrlRaceNameBalloon : UI::LayoutUIControl {
    bool isShown;  // 0x174
    s32 player;    // 0x178
    s32 unk17c;    // 0x17c
    u8 pad180[8];
}; // 0x188

struct CtrlRaceItemBalloon : UI::LayoutUIControl {
    bool isShown;  // 0x174
    s32 player;    // 0x178
    u8 pad17c[0xc];
    s32 unk188;    // 0x188
    u8 pad18c[0xc];
}; // 0x198

struct CountCtrl {
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c();
    virtual void v50(const char*, const char*, u8); // 0x50
    virtual void v54(); // 0x54
    virtual bool v58(); // 0x58
    u8 pad04[0x194];
}; // 0x198

struct LiveCtrlBase {
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c();
    virtual void load(); // 0x50
};

struct SoundActor {
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5c(); virtual void v60(); virtual void v64();
    virtual void v68(); virtual void v6c(); virtual void v70(); virtual void v74();
    virtual void v78(); virtual void v7c(); virtual void v80(); virtual void v84();
    virtual void v88(); virtual void v8c(); virtual void v90(); virtual void v94();
    virtual void v98(); virtual void v9c(); virtual void va0(); virtual void va4();
    virtual void va8(); virtual void vac();
    virtual void vb0(nw4r::snd::SoundHandle*, u32); // 0xb0
};

struct RacePage;

struct PausePage {
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5c();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x60

    u32 pad04;
    enum PageState { PAGE_STATE_NONE = 0 };
    s32 state;    // 0x08
    PageState getState() const { return (PageState)state; }
    u8 pad0c[0x38];
    u32 player;   // 0x44
};

struct MethodPointer {
    s32 thisDelta;
    u32 vtableOffset;
    void* function;
};

// A page method bound to a page; the function table is given by hand.
struct Handler {
    void* vtable;
    void* subject;
    MethodPointer method;
    Handler(void* table, void* page, MethodPointer function) : vtable(table), subject(page), method(function) {}
}; // 0x14

struct Subject {
    void method(u32 player);
};

struct BoundHandler {
    void* vtable;
    Subject* subject;
    void (Subject::*function)(u32 player);
};

struct InputManager {
    virtual void v08();
    virtual void v0c();
    virtual void init(u32 playerFlags, bool isMultiplayer); // 0x10
    u8 pad04[0x140];
}; // 0x144

struct RacePage {
    virtual void v08(); virtual void v0c(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1c();
    virtual void v20(s32 section, s32 direction, f32 delay); // 0x20
    virtual PausePage* addPageLayer(s32 page, u32 direction); // 0x24
    virtual void v28(); virtual void v2c(); virtual void v30();
    virtual void v34(); virtual void v38(); virtual void v3c(); virtual void v40();
    virtual void v44(); virtual void v48(); virtual void v4c(); virtual void v50();
    virtual void v54(); virtual void v58(); virtual void v5c(); virtual void v60();
    virtual s32 getPausePageId();               // 0x64
    virtual u32 getEnabledCtrlRaceBases();      // 0x68
    virtual u8 getCtrlRaceNameBalloonCount();   // 0x6c
    virtual void onPause(u32 player);           // 0x70
    virtual bool hasPlayerRaceEnded(u8 player); // 0x74
    virtual bool hasRaceEnded();       // 0x78
    virtual bool hasRaceEndedReplay(); // 0x7c

    u32 pad04;
    s32 state08;                   // 0x08
    u8 pad0c[0x38];
    s32 exitReason;                // 0x44
    System::Time ghostTime;        // 0x48
    u8 mCountDown54;               // 0x54
    u8 pad55[3];
    CountCtrl* mCtrlRaceCount58;   // 0x58
    UI::LayoutUIControl* mGhostMsg5c; // 0x5c
    bool mHudHasPlayer60[4];       // 0x60
    s32 watchedPlayer;             // 0x64
    bool hasWatchedPlayerChanged;  // 0x68
    u8 pad69[3];
    u32 ghostRaceLosses;           // 0x6c
    UI::CtrlRaceWifiStartMessage** mWifiStart70;  // 0x70
    UI::CtrlRaceWifiFinishMessage** mWifiFinish74;// 0x74
    s32 mFramesAfterFinish78;      // 0x78
    PausePage* pausePage;          // 0x7c
    InputManager inputManager;     // 0x80
    Handler* onPauseHandler;       // 0x1c4
    Handler* onNextPlayer;         // 0x1c8
    Handler* onPreviousPlayer;     // 0x1cc
    CtrlRaceNameBalloon* mNameBalloons1d0; // 0x1d0
    BalloonManager* mBalloonMgr1d4;        // 0x1d4
    CtrlRaceItemBalloon* mItemBalloons1d8; // 0x1d8

    bool isPausePageActive() const {
        bool active = false;
        if (pausePage != 0 && pausePage->getState() >= 2) {
            active = true;
        }
        return active;
    }
};

struct MiscPacketHandler {
    u8 pad00[8];
    s32 unk08; // 0x08
};

extern "C" {
extern void* sInstance__Q25Audio12SinglePlayer;
extern SoundActor* sInstance__Q25Audio7Manager;
extern void* lbl_1_bss_51D8;
extern void* lbl_1_bss_5808;
extern void* __vt__Q26System4Time[];
extern void* __vt__Q26System6Rating[];
extern void* __vt__Q22UI13CtrlRaceCount[];
extern void* __vt__Q22UI19CtrlRaceNameBalloon[]; // CtrlRaceNameBalloon
extern void* __vt__Q22UI19CtrlRaceItemBalloon[]; // CtrlRaceItemBalloon
extern RuntimeTypeInfo typeInfo__Q22UI4Page;
extern RuntimeTypeInfo lbl_1_bss_6FA8; // PausePage
RuntimeTypeInfo typeInfo__Q32UI5Pages7RaceHUD(&typeInfo__Q22UI4Page);
RuntimeTypeInfo typeInfo__Q32UI5Pages11GPReplayHUD(&typeInfo__Q32UI5Pages7RaceHUD);
RuntimeTypeInfo typeInfo__Q32UI5Pages12GhostRaceHUD(&typeInfo__Q32UI5Pages7RaceHUD);
RuntimeTypeInfo typeInfo__Q32UI5Pages5TTHUD(&typeInfo__Q32UI5Pages7RaceHUD);
RuntimeTypeInfo typeInfo__Q32UI5Pages5GPHUD(&typeInfo__Q32UI5Pages7RaceHUD);
RuntimeTypeInfo typeInfo__Q32UI5Pages5VSHUD(&typeInfo__Q32UI5Pages7RaceHUD);
RuntimeTypeInfo typeInfo__Q32UI5Pages10VSMultiHUD(&typeInfo__Q32UI5Pages7RaceHUD);
RuntimeTypeInfo typeInfo__Q32UI5Pages9BattleHUD(&typeInfo__Q32UI5Pages7RaceHUD);
RuntimeTypeInfo typeInfo__Q32UI5Pages14BattleMultiHUD(&typeInfo__Q32UI5Pages7RaceHUD);
RuntimeTypeInfo typeInfo__Q32UI5Pages15WifiFriendVSHUD(&typeInfo__Q32UI5Pages7RaceHUD);
RuntimeTypeInfo typeInfo__Q32UI5Pages19WifiFriendTeamVSHUD(&typeInfo__Q32UI5Pages7RaceHUD);
RuntimeTypeInfo typeInfo__Q32UI5Pages9WifiVSHUD(&typeInfo__Q32UI5Pages7RaceHUD);
RuntimeTypeInfo typeInfo__Q32UI5Pages14WifiVSMultiHUD(&typeInfo__Q32UI5Pages7RaceHUD);
RuntimeTypeInfo typeInfo__Q32UI5Pages11LiveViewHUD(&typeInfo__Q32UI5Pages7RaceHUD);
RuntimeTypeInfo typeInfo__Q32UI5Pages17LiveBattleViewHUD(&typeInfo__Q32UI5Pages7RaceHUD);
RuntimeTypeInfo typeInfo__Q32UI5Pages13TournamentHUD(&typeInfo__Q32UI5Pages7RaceHUD);
RacePage* sInstance__Q32UI5Pages7RaceHUD; // the race page that is open
extern void* lbl_1_bss_7050;
extern MiscPacketHandler* spInstance__Q23Net17MiscPacketHandler;
extern void* __vt__Q22UI15CtrlRaceRankNum[];
extern void* __vt__Q22UI11CtrlRaceLap[];
extern void* __vt__Q22UI21CtrlRaceGhostDiffTime[];
extern void* __vt__Q22UI12CtrlRaceLive[];
extern void* __vt__Q22UI19CtrlRaceLiveMessage[];
extern void* __vt__Q22UI13CtrlRaceScore[];
extern void* __vt__Q22UI24CtrlRaceWifiStartMessage[];
extern void* __vt__Q22UI25CtrlRaceWifiFinishMessage[];
extern void* __vt__Q22UI18CtrlRaceWaitSymbol[];
extern void* __vt__Q22UI13CtrlRace2DMap[];
extern void* __vt__Q22UI24CtrlRaceBattleTotalPoint[];
extern void* __vt__Q22UI19CtrlRaceBattlePoint[];
extern void* __vt__Q22UI22CtrlRaceBattleAddPoint[];
extern void* __vt__Q22UI18CtrlRaceItemWindow[];

void __ct__Q26System9GhostFileFv(void*);
void __destroy_arr(void*, void (*)(void*, s32), u32, u32);
void __dt__Q26System4TimeFv(void*, s32);
void __dt__Q23EGG8Vector3fFv(void*, s32);
void __ct__Q22UI15LayoutUIControlFv(void*);
void __dt__Q22UI4PageFv(void*, s32);
void initControlGroup__Q22UI4PageFl(void*, s32);
void setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(void*, void*);
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf(void*, s32, s32, f32);
void __dt__Q22UI22PageManipulatorManagerFv(void*, s32);
void PageInputManager_setHandler(void*, s32, void*, s32);
void updatePlayerBitfield2__Q22UI18ManipulatorManagerFUl(void*, u32);
bool isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(System::RaceManager*, s32);
void requestEraseGhost__Q22UI14RKSYSRequesterFQ22UI14GhostGroupTypeUcQ22UI8CourseId(void*, s32, s32, s32 course);
void requestSaveLicense__Q22UI14RKSYSRequesterFv(void*);
s32 getLeaderboardRank__Q26System7LicenseCFRCQ26System4TimeQ26System8CourseId(System::License*, const System::Time*, s32 course);
void fn_1_166550(void*);
s32 fn_1_166194(void*, const System::Time*);
void RacePauseMgr_requestPause(void*);
void DriverMgr_changeFocusedPlayer(u8 player);
void changeFocusedCamera__13CameraManagerFUc(s32 player);
void RaceEndTallies_init(void*, u8 player);
void fn_1_27D10C(s32 result);
void onItemObjTargeting__Q22UI12RaceBalloonsFPQ24Item7ItemObj(void*, void*);
void update__Q22UI12RaceBalloonsFv(void*);
void* __nw__FUl(u32);
void* __nwa__FUl(u32);
void __dl__FPv(void*);
void* __construct_new_array(void*, void*, void*, u32, s32);
s32 snprintf(char*, u32, const char*, ...);

void resetItems__Q22UI12RaceBalloonsFv(void*);
void setFlag147__Q24Kart17KartPhysicsEngineFv(void*);
u32 getOrangeOverlayBmgId(u8);
u32 JugemManager_getCountdownStartFrame(void*, s32);
void JugemManager_startCountdownAnm(void*);
void fn_1_20E558(void* self, int frame);
f32 SinglePlayer_getFanfareLength(void*);
void RaceEndTallies_updateLicenseTallies(void*, void*);
void notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(void*);
void __dt__Q22UI13CtrlRaceCountFv(void*, s32);
void load__Q22UI18CtrlRaceItemWindowFPCcUc(void*, const char*, u8);
void load__Q22UI19CtrlRaceBattlePointFPCcUc(void*, const char*, u8);
void load__Q22UI22CtrlRaceBattleAddPointFPCcUc(void*, const char*, u8);
void load__Q22UI13CtrlRace2DMapFPCc(void*, const char*);
void __ct__Q22UI12RaceBalloonsFv(void*);
void init__Q22UI12RaceBalloonsFUc(void*, u8);
void __dt__Q22UI19CtrlRaceNameBalloonFv(void*, s32);
void addNameBalloon__Q22UI12RaceBalloonsFPQ22UI19CtrlRaceNameBalloon(void*, void*);
void load__Q22UI19CtrlRaceNameBalloonFUcUcPQ22UI12RaceBalloons(void*, u32, u8, void*);
void __dt__Q22UI19CtrlRaceItemBalloonFv(void*, s32);
void addItemBalloon__Q22UI12RaceBalloonsFPQ22UI19CtrlRaceItemBalloon(void*, void*);
void load__Q22UI19CtrlRaceItemBalloonFUcUcPQ22UI12RaceBalloons(void*, u32, u8, void*);
void load__Q22UI24CtrlRaceBattleTotalPointFv(void*);
s32 fn_1_1664AC(void*);
void load__Q22UI24CtrlRaceWifiStartMessageFUlUc(void*, u32, s32);
void load__Q22UI25CtrlRaceWifiFinishMessageFUlUc(void*, u32, s32);
}

// The stores are volatile so that they stay although the time is overwritten right after.
inline System::Time::Time(bool isValid) {
    *(void* volatile*)&vtbl = __vt__Q26System4Time;
    *(volatile u8*)&valid = isValid;
    *(volatile u16*)&min = 0;
    *(volatile u8*)&sec = 0;
    *(volatile u16*)&ms = 0;
}

inline System::GhostFile::~GhostFile() {
    __destroy_arr(lapTimes, __dt__Q26System4TimeFv, sizeof(Time), 5);
}

inline System::Rating::Rating(const u16& value) {
    vtbl = __vt__Q26System6Rating;
    points = value;
}

enum SectionId {
    SECTION_1F = 0x1f,
    SECTION_2D = 0x2d,
    SECTION_2E = 0x2e,
    SECTION_2F,
    SECTION_30,
    SECTION_31,
    SECTION_32,
    SECTION_33,
    SECTION_34,
    SECTION_68 = 0x68,
    SECTION_69,
    SECTION_6A,
    SECTION_6B,
    SECTION_6C,
    SECTION_6D,
    SECTION_6E,
    SECTION_6F
};

static inline SectionId getSectionId() {
    return (SectionId)UI::SectionMgr::sInstance->curSection->id;
}

static inline s32 getSectionNumber() { return UI::SectionMgr::sInstance->curSection->id; }
static inline PausePage* getPage(s32 id) { return UI::SectionMgr::sInstance->curSection->pages[id]; }
static inline PausePage* castPausePage(PausePage* page) {
    if (page == 0) {
        return 0;
    }
    const RuntimeTypeInfo* type = &lbl_1_bss_6FA8;
    if (page && page->getRuntimeTypeInfo()->IsDerivedFrom(type)) {
        return page;
    }
    return 0;
}

enum CompetitionType {
    COMPETITION_1 = 1,
    COMPETITION_2,
    COMPETITION_5 = 5,
    COMPETITION_6,
    COMPETITION_7
};

static inline CompetitionType getCompetitionType() {
    return (CompetitionType)System::RaceConfig::spInstance->race.competitionType;
}

inline System::Time::Time() {
    vtbl = __vt__Q26System4Time;
    valid = 0;
    min = 0;
    sec = 0;
    ms = 0;
}

static inline s32 getLocalCount() {
    s32 n = System::RaceConfig::spInstance->race.localPlayerCount;
    if (n < 1) return 1;
    return n;
}

static inline bool isOnlineGameMode() {
    bool ret = false;
    s32 m = System::RaceConfig::spInstance->race.gameMode;
    if (m >= 7 && 10 >= m) {
        ret = true;
    }
    return ret;
}

struct NewCtrlRankNum : UI::CtrlRaceRankNum {
    NewCtrlRankNum() { vtbl = __vt__Q22UI15CtrlRaceRankNum; }
};
struct NewCtrlLap : UI::CtrlRaceLap {
    NewCtrlLap() { vtbl = __vt__Q22UI11CtrlRaceLap; }
};
struct NewCtrlItemWin : UI::CtrlRaceItemWindow {
    NewCtrlItemWin() { vtbl = __vt__Q22UI18CtrlRaceItemWindow; }
};
struct NewCtrlPoint : UI::CtrlRacePoint {
    NewCtrlPoint() { vtbl = __vt__Q22UI19CtrlRaceBattlePoint; }
};
struct NewCtrlAddPoint : UI::CtrlRaceBattleAddPoint {
    NewCtrlAddPoint() { vtbl = __vt__Q22UI22CtrlRaceBattleAddPoint; }
};
struct NewCtrlTotalPoint : UI::CtrlRaceBattleTotalPoint {
    NewCtrlTotalPoint() { vtbl = __vt__Q22UI24CtrlRaceBattleTotalPoint; }
};
struct NewCtrl2DMap : UI::CtrlRace2DMap {
    NewCtrl2DMap() { vtbl = __vt__Q22UI13CtrlRace2DMap; }
};
struct NewCtrlGhostDiff : UI::CtrlRaceGhostDiffTime {
    NewCtrlGhostDiff() {
        vtbl = __vt__Q22UI21CtrlRaceGhostDiffTime;
        __ct__Q26System9GhostFileFv((u8*)this + 0x19c);
        System::Time* t1 = (System::Time*)((u8*)this + 0x274);
        t1->vtbl = __vt__Q26System4Time;
        t1->valid = 0; t1->min = 0; t1->sec = 0; t1->ms = 0;
        System::Time* t2 = (System::Time*)((u8*)this + 0x280);
        t2->vtbl = __vt__Q26System4Time;
        t2->valid = 0; t2->min = 0; t2->sec = 0; t2->ms = 0;
    }
};
struct NewCtrlLive : UI::CtrlRaceLive {
    NewCtrlLive() { vtbl = __vt__Q22UI12CtrlRaceLive; }
};
struct NewCtrlLiveMsg : UI::CtrlRaceLiveMessage {
    NewCtrlLiveMsg() { vtbl = __vt__Q22UI19CtrlRaceLiveMessage; }
};
struct NewCtrlScore : UI::CtrlRaceScore {
    NewCtrlScore() { vtbl = __vt__Q22UI13CtrlRaceScore; }
};
struct NewCtrlWifiStart : UI::CtrlRaceWifiStartMessage {
    NewCtrlWifiStart() { vtbl = __vt__Q22UI24CtrlRaceWifiStartMessage; }
};
struct NewCtrlWifiFinish : UI::CtrlRaceWifiFinishMessage {
    NewCtrlWifiFinish() { vtbl = __vt__Q22UI25CtrlRaceWifiFinishMessage; }
};
struct NewCtrlWaitSym : UI::CtrlRaceWaitSymbol {
    NewCtrlWaitSym() { vtbl = __vt__Q22UI18CtrlRaceWaitSymbol; }
};

extern "C" {
void RacePage_initInputs(RacePage* self);
s32 RacePage_getControlCount(RacePage* self, u32 bitField);
void RacePage_initControls(RacePage* self, u32 bitField);
void RacePage_changeWatchedPlayer(RacePage* self, u32 player, bool isPrevious);
void RaceHUD_onNextPlayerSwitch(RacePage* self, u32 player);
void RaceHUD_onPrevPlayerSwitch(RacePage* self, u32 player);
void TriggerPtmf_80858C1C(BoundHandler* handler, u32 player);
void* TournamentHUDPage_destroy(RacePage* self, s32 type);
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q32UI5Pages7RaceHUDCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q32UI5Pages7RaceHUDFQ22UI9SectionIdlf(RacePage* self, s32 section, s32 direction, f32 delay);
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onInit__Q32UI5Pages7RaceHUDFv(RacePage* self);
void onDispose__Q32UI5Pages7RaceHUDFv();
void onActivate__Q22UI4PageFv();
void onDeactivate__Q32UI5Pages7RaceHUDFv(RacePage* self);
void beforeEntranceAnimations__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q32UI5Pages7RaceHUDFv(RacePage* self);
void afterControlUpdate__Q32UI5Pages7RaceHUDFv(RacePage* self);
void onUpdate__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
RuntimeTypeInfo* TournamentHUDPage_GetRuntimeTypeInfo();
s32 TournamentHUDPage_getPausePageId();
u32 TournamentHUDPage_getEnabledCtrlRaceBases();
s32 TournamentHUDPage_getCtrlRaceNameBalloonCount();
void onPause__Q32UI5Pages7RaceHUDFUl(RacePage* self, u32 player);
bool hasPlayerRaceEnded__Q32UI5Pages7RaceHUDFUc(RacePage* self, u8 player);
bool hasRaceEnded__Q32UI5Pages7RaceHUDFv(RacePage* self);
bool hasRaceEndedReplay__Q32UI5Pages7RaceHUDFv(RacePage* self);
void __dt__Q32UI5Pages7RaceHUDFv();
RuntimeTypeInfo* RacePage_getTypeInfo();
void getCtrlRaceNameBalloonCount__Q32UI5Pages7RaceHUDCFv();
void* CtrlRaceCount_construct(void* self);
void* BalloonManager_dt(u8* self, s32 type);
CtrlRaceNameBalloon* CtrlRaceNameBalloon_construct(CtrlRaceNameBalloon* self);
CtrlRaceItemBalloon* CtrlRaceItemBalloon_construct(CtrlRaceItemBalloon* self);
static MethodPointer sOnPause = {0, 0x70, 0};
static MethodPointer sOnNextPlayer = {0, 0xffffffff, (void*)RaceHUD_onNextPlayerSwitch};
static MethodPointer sOnPreviousPlayer = {0, 0xffffffff, (void*)RaceHUD_onPrevPlayerSwitch};
__declspec(weak) void* lbl_1_data_27AA4[7] = {0, 0, (void*)TriggerPtmf_80858C1C, 0, 0, 0, 0};
void* __vt__Q32UI5Pages13TournamentHUD[] = {
    0, 0, (void*)TournamentHUDPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages7RaceHUDCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q32UI5Pages7RaceHUDFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)onInit__Q32UI5Pages7RaceHUDFv, (void*)onDispose__Q32UI5Pages7RaceHUDFv,
    (void*)onActivate__Q22UI4PageFv, (void*)onDeactivate__Q32UI5Pages7RaceHUDFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q32UI5Pages7RaceHUDFv, (void*)afterControlUpdate__Q32UI5Pages7RaceHUDFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)TournamentHUDPage_GetRuntimeTypeInfo, (void*)TournamentHUDPage_getPausePageId, (void*)TournamentHUDPage_getEnabledCtrlRaceBases, (void*)TournamentHUDPage_getCtrlRaceNameBalloonCount,
    (void*)onPause__Q32UI5Pages7RaceHUDFUl, (void*)hasPlayerRaceEnded__Q32UI5Pages7RaceHUDFUc, (void*)hasRaceEnded__Q32UI5Pages7RaceHUDFv, (void*)hasRaceEndedReplay__Q32UI5Pages7RaceHUDFv,
};
void* __vt__Q32UI5Pages7RaceHUD[] = {
    0, 0, (void*)__dt__Q32UI5Pages7RaceHUDFv, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages7RaceHUDCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q32UI5Pages7RaceHUDFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)onInit__Q32UI5Pages7RaceHUDFv, (void*)onDispose__Q32UI5Pages7RaceHUDFv,
    (void*)onActivate__Q22UI4PageFv, (void*)onDeactivate__Q32UI5Pages7RaceHUDFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q32UI5Pages7RaceHUDFv, (void*)afterControlUpdate__Q32UI5Pages7RaceHUDFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)RacePage_getTypeInfo, 0, 0, (void*)getCtrlRaceNameBalloonCount__Q32UI5Pages7RaceHUDCFv,
    (void*)onPause__Q32UI5Pages7RaceHUDFUl, (void*)hasPlayerRaceEnded__Q32UI5Pages7RaceHUDFUc, (void*)hasRaceEnded__Q32UI5Pages7RaceHUDFv, (void*)hasRaceEndedReplay__Q32UI5Pages7RaceHUDFv,
    0, 0, 0, 0,
    0, 0,
};

void onInit__Q32UI5Pages7RaceHUDFv(RacePage* self) {
    self->pausePage = 0;
    self->mBalloonMgr1d4 = 0;
    self->hasWatchedPlayerChanged = false;
    RacePage_initInputs(self);
    u32 bitField = self->getEnabledCtrlRaceBases();
    initControlGroup__Q22UI4PageFl(self, RacePage_getControlCount(self, bitField));
    RacePage_initControls(self, bitField);

    if ((!(System::RaceConfig::spInstance->race.modeFlags & 4) && System::RaceConfig::spInstance->race.gameMode == 2 && UI::SectionMgr::sInstance->globalCtx->unk3c4 != 0) || System::RaceConfig::spInstance->race.gameMode == 5) {
        System::GhostFile ghost;
        ghost.read(*System::RaceConfig::spInstance->race.ghost);
        if (ghost.hasInputs()) {
            self->ghostTime = ghost.raceTime;
        }
    }

    switch (getSectionId()) {
    case SECTION_30:
    case SECTION_31: {
        requestEraseGhost__Q22UI14RKSYSRequesterFQ22UI14GhostGroupTypeUcQ22UI8CourseId(UI::SectionMgr::sInstance->saveGhostMgr90, 4, 0, System::RaceConfig::spInstance->race.course);
        System::License* license = System::SaveDataManager::spInstance->getCurrentLicense();
        self->ghostRaceLosses = license->ghostRaceLosses;
        license->ghostRaceLosses = System::License::limit(license->ghostRaceLosses + 1);
        self->ghostRaceLosses = license->ghostRaceLosses - self->ghostRaceLosses;
        fn_1_166550(System::ptr_Nwc24Manager);
        requestSaveLicense__Q22UI14RKSYSRequesterFv(UI::SectionMgr::sInstance->saveGhostMgr90);
        break;
    }
    }

    if (System::RaceConfig::spInstance->isOnline()) {
        System::License* license = System::SaveDataManager::spInstance->getCurrentLicense();
        switch (getSectionId()) {
        case SECTION_68:
        case SECTION_69: {
System::Rating rating(license->vsRating);

            rating.add(System::RaceConfig::spInstance->updateRating(System::RaceConfig::spInstance->getHudPlayerId(0)));
            license->vsRating = rating.points;
            break;
        }
        case SECTION_6C:
        case SECTION_6D: {
System::Rating rating(license->battleRating);

            rating.add(System::RaceConfig::spInstance->updateRating(System::RaceConfig::spInstance->getHudPlayerId(0)));
            license->battleRating = rating.points;
            break;
        }
        }
        switch (getSectionId()) {
        case SECTION_68:
        case SECTION_69:
        case SECTION_6C:
        case SECTION_6D: {
            s32 disconnects = license->disconnects + 1;
            if (disconnects < 0x1f) {
                if (disconnects < 0) {
                    disconnects = 0;
                } else if (disconnects > 0x1f) {
                    disconnects = 0x1f;
                }
                license->disconnects = disconnects;
            }
            requestSaveLicense__Q22UI14RKSYSRequesterFv(UI::SectionMgr::sInstance->saveGhostMgr90);
            break;
        }
        }
    }
    sInstance__Q32UI5Pages7RaceHUD = self;
}

void RacePage_initInputs(RacePage* self) {
    s32 playerFlags = 1;
    u8 count = System::RaceConfig::spInstance->race.localPlayerCount;
    for (s32 i = 0; i < count; i++) {
        u32 flag = 1 << i;
        playerFlags = playerFlags | flag;
    }

    self->inputManager.init(playerFlags, count >= 2);
    updatePlayerBitfield2__Q22UI18ManipulatorManagerFUl(&self->inputManager, playerFlags);

    if (!System::RaceConfig::spInstance->isOnline()) {
        self->onPauseHandler = new Handler(lbl_1_data_27AA4, self, sOnPause);
        switch (getSectionId()) {
        case SECTION_32:
        case SECTION_33:
        case SECTION_34:
        case SECTION_2E:
        case SECTION_2F:
            PageInputManager_setHandler(&self->inputManager, 2, self->onPauseHandler, 0);
            PageInputManager_setHandler(&self->inputManager, 0, self->onPauseHandler, 0);
            break;
        default:
            PageInputManager_setHandler(&self->inputManager, 2, self->onPauseHandler, 0);
            break;
        }
    }

    switch (getSectionId()) {
    case SECTION_6A:
    case SECTION_6B:
    case SECTION_6E:
    case SECTION_6F:
        self->onNextPlayer = new Handler(lbl_1_data_27AA4, self, sOnNextPlayer);
        self->onPreviousPlayer = new Handler(lbl_1_data_27AA4, self, sOnPreviousPlayer);
        PageInputManager_setHandler(&self->inputManager, 0, self->onNextPlayer, 0);
        PageInputManager_setHandler(&self->inputManager, 1, self->onPreviousPlayer, 0);
        break;
    }
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, &self->inputManager);
}

void RaceHUD_onNextPlayerSwitch(RacePage* self, u32 player) {
    RacePage_changeWatchedPlayer(self, player, false);
}

void RaceHUD_onPrevPlayerSwitch(RacePage* self, u32 player) {
    RacePage_changeWatchedPlayer(self, player, true);
}

void onPause__Q32UI5Pages7RaceHUDFUl(RacePage* self, u32 player) {
    s32 pageId = self->getPausePageId();
    if (pageId == -1) {
        return;
    }
    if (self->isPausePageActive()) {
        return;
    }
    if (System::RaceManager::spInstance->stage != 2) {
        if (System::RaceConfig::spInstance->race.cameraMode != 1 && System::RaceConfig::spInstance->race.players[0].type != 3) {
            return;
        }
        if (isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(System::RaceManager::spInstance, 4)) {
            return;
        }
        if (self->hasRaceEndedReplay()) {
            return;
        }
    }
    PausePage* page = castPausePage(getPage(pageId));

    if (System::RaceConfig::spInstance->race.cameraMode == 0) {
        if (getSectionId() != SECTION_32 && getSectionNumber() != SECTION_33 && getSectionId() != SECTION_34) {
            RacePauseMgr_requestPause(lbl_1_bss_7050);
        }
    }
    page->player = player;
    self->pausePage = self->addPageLayer(pageId, 0);
}

void RacePage_changeWatchedPlayer(RacePage* self, u32, bool isPrevious) {
    s32 player = self->watchedPlayer;
    s32 step = isPrevious ? -1 : 1;
    s32 first = self->watchedPlayer;

    for (s32 i = 0; i < 12; i++) {
        player = (player + step + 12) % 12;

        if (player == first) {
            break;
        }
        if (System::RaceConfig::spInstance->race.getPlayer(player).type != 5 && !(System::RaceManager::spInstance->players[(u8)player]->flags & 0x10)) {
            self->hasWatchedPlayerChanged = true;
            DriverMgr_changeFocusedPlayer(player);
            self->watchedPlayer = player;
            break;
        }
    }
}

s32 RaceHUD_getLocalPlayerCount() {
    return getLocalCount();
}

void beforeControlUpdate__Q32UI5Pages7RaceHUDFv(RacePage* self) {
    if (System::RaceConfig::spInstance->race.cameraMode == 1) {
        return;
    }
    switch (getSectionId()) {
    case SECTION_6A:
    case SECTION_6B:
    case SECTION_6E:
    case SECTION_6F:
        if (self->hasWatchedPlayerChanged && !(System::RaceManager::spInstance->players[(u8)self->watchedPlayer]->flags & 0x10)) {
            changeFocusedCamera__13CameraManagerFUc(self->watchedPlayer);
            self->hasWatchedPlayerChanged = false;
        }
        if (System::RaceManager::spInstance->players[(u8)self->watchedPlayer]->flags & 0x10) {
            RacePage_changeWatchedPlayer(self, 0, false);
        }
        break;
    }

    u8 localCount = getLocalCount();
    for (u8 i = 0; i < localCount; i++) {
        if (!self->mHudHasPlayer60[i]) {
            continue;
        }
        if (!self->hasPlayerRaceEnded(i) && !self->hasRaceEnded()) {
            continue;
        }
        switch (getSectionId()) {
        case SECTION_6A:
        case SECTION_6B:
        case SECTION_6E:
        case SECTION_6F:
            ((UI::Page*)self)->endStateAnimated(-1, 0.0f);
            self->mHudHasPlayer60[i] = false;
            continue;
        case SECTION_32:
        case SECTION_33:
        case SECTION_34:
            self->v20(getSectionId(), 0, 120.0f);
            self->mHudHasPlayer60[i] = false;
            continue;
        }

        self->mCountDown54 = 4;
        if (self->mCtrlRaceCount58[i * 2].v58() || self->mCtrlRaceCount58[i * 2 + 1].v58()) {
            continue;
        }
        u32 message = 0x4b5;
        RaceEndTallies_init(lbl_1_bss_5808, i);
        s32 result = 4;
        s32 rank = 5;
        switch (getSectionId()) {
        case SECTION_30:
        case SECTION_31:
        case SECTION_1F: {
            System::Time time;
            time = *System::RaceManager::spInstance->players[i]->raceTime;
            rank = getLeaderboardRank__Q26System7LicenseCFRCQ26System4TimeQ26System8CourseId(System::SaveDataManager::spInstance->getCurrentLicense(), &time, System::RaceConfig::spInstance->race.course);
            break;
        }
        case SECTION_2D: {
            System::Time time;
            time = *System::RaceManager::spInstance->players[i]->raceTime;
            rank = fn_1_166194(System::ptr_Nwc24Manager, &time);
            break;
        }
        }

        if ((!(System::RaceConfig::spInstance->race.modeFlags & 4) && System::RaceConfig::spInstance->race.gameMode == 2 && UI::SectionMgr::sInstance->globalCtx->unk3c4 != 0 && (UI::SectionMgr::sInstance->globalCtx->unk3c4 != 1 || UI::SectionMgr::sInstance->globalCtx->ghostLicense != System::SaveDataManager::spInstance->mCurLicense36)) || System::RaceConfig::spInstance->race.gameMode == 5) {
            System::RaceConfig* raceConfig = System::RaceConfig::spInstance;
            System::Time time(false);
            time = *System::RaceManager::spInstance->players[raceConfig->getHudPlayerId(i)]->raceTime;
            if (time < self->ghostTime) {
                message = 0x4b6;
                result = 0;
                switch (getSectionId()) {
                case SECTION_30:
                case SECTION_31: {
                    System::License* license = System::SaveDataManager::spInstance->getCurrentLicense();
                    license->ghostRaceWins = System::License::limit(license->ghostRaceWins + 1);
                    license->ghostRaceLosses = System::License::limit(license->ghostRaceLosses - self->ghostRaceLosses);
                    break;
                }
                }
            } else {
                message = 0x4b7;
                result = 2;
            }
        }

        if (result == 4) {
            switch (rank) {
            case 0:
                result = 0;
                break;
            case -1:
                if (System::RaceConfig::spInstance->race.modeFlags & 4) {
                    result = 3;
                } else {
                    result = 2;
                }
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                result = 1;
                break;
            }
        }
        if (result != 4) {
            fn_1_27D10C(result);
        }
        ((UI::LayoutUIControl*)&self->mCtrlRaceCount58[i * 2])->setMessage(message, 0);
        self->mCtrlRaceCount58[i * 2].v54();
        self->mHudHasPlayer60[i] = false;
    }
}

bool hasPlayerRaceEnded__Q32UI5Pages7RaceHUDFUc(RacePage* self, u8 player) {
    if (self->state08 != 4) {
        return false;
    }
    return (System::RaceManager::spInstance->players[System::RaceConfig::spInstance->getHudPlayerId(player)]->flags >> 1) & 1;
}

bool hasRaceEndedReplay__Q32UI5Pages7RaceHUDFv(RacePage* self) {
    if (System::RaceConfig::spInstance->race.cameraMode != 1 || !isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(System::RaceManager::spInstance, 2)) {
        return false;
    }
    return 0.95f < System::KPadDirector::spInstance->controller->getReplayProgress();
}

bool hasRaceEnded__Q32UI5Pages7RaceHUDFv(RacePage* self) {
    if (UI::SectionMgr::sInstance->curSection->isPaused) {
        return false;
    }
    if (self->state08 != 4) {
        return false;
    }
    if (isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(System::RaceManager::spInstance, 4)) {
        return true;
    }
    if ((getSectionId() == SECTION_6A || getSectionId() == SECTION_6B || getSectionId() == SECTION_6E || getSectionId() == SECTION_6F) && spInstance__Q23Net17MiscPacketHandler->unk08 != 0) {
        self->exitReason = 0x48;
        return true;
    }
    if (getSectionId() == SECTION_33 || getSectionNumber() == SECTION_32 || getSectionId() == SECTION_34) {
        return (System::RaceManager::spInstance->players[0]->flags >> 1) & 1;
    }
    return false;

}

void afterControlUpdate__Q32UI5Pages7RaceHUDFv(RacePage* self) {
    u8 localCount = getLocalCount();
    if (self->mBalloonMgr1d4 != 0) {
        for (u8 i = 0; i < localCount; i++) {
            resetItems__Q22UI12RaceBalloonsFv(&self->mBalloonMgr1d4[i]);
        }
    }

    switch (getSectionId()) {
    case SECTION_6A:
    case SECTION_6B:
    case SECTION_6E:
    case SECTION_6F:
        if (self->hasRaceEnded()) {
            switch (getSectionId()) {
            case SECTION_6E:
            case SECTION_6F:
                for (s32 i = 0; i < System::RaceConfig::spInstance->race.playerCount; i++) {
                    setFlag147__Q24Kart17KartPhysicsEngineFv(Kart::KartObjectManager::spInstance->getObject(i)->kartPhysicsEngine());
                }
                break;
            }
            ((UI::Page*)self)->endStateAnimated(-1, 0.0f);
        }
        return;
    case SECTION_32:
    case SECTION_33:
    case SECTION_34:
        if (self->hasRaceEnded()) {
            ((UI::Page*)self)->endStateAnimated(-1, 0.0f);
            return;
        }
        break;
    }

    if (self->state08 == 4 && !self->hasRaceEnded() && self->mCountDown54 < 4) {
        u32 targetTime = self->mCountDown54 * 60 + 51;
        if (targetTime == System::RaceManager::spInstance->mTimer20) {
            s32 base;
            u8 lc = getLocalCount();
            for (u8 i = 0; i < lc; i++) {
                base = i * 2;
                u32 msg = getOrangeOverlayBmgId(self->mCountDown54);
                ((UI::LayoutUIControl*)&self->mCtrlRaceCount58[(self->mCountDown54 % 2) + base])->setMessage(msg, 0);
                self->mCtrlRaceCount58[(self->mCountDown54 % 2) + base].v54();
            }
        }
        u32 timer = System::RaceManager::spInstance->mTimer20;
        if (timer == JugemManager_getCountdownStartFrame(lbl_1_bss_51D8, 60)) {
            JugemManager_startCountdownAnm(lbl_1_bss_51D8);
        }
        u32 endTime = (self->mCountDown54 + 1) * 60;
        if (endTime == System::RaceManager::spInstance->mTimer20) {
            fn_1_20E558(lbl_1_bss_51D8, self->mCountDown54);
            if (self->mCountDown54 == 3) {
                ((UI::Page*)self)->playSound(0xd7, -1);
                if (System::RaceConfig::spInstance->race.course == 0x1e) {
                    nw4r::snd::SoundHandle handle;
                    sInstance__Q25Audio7Manager->vb0(&handle, 0x33b);
                    handle.DetachSound();
                }
            } else {
                ((UI::Page*)self)->playSound(0xd6, -1);
            }
            self->mCountDown54++;
        }
    }

    if (self->hasRaceEnded() || self->hasRaceEndedReplay()) {
        if (System::RaceConfig::spInstance->race.cameraMode == 1 && UI::SectionMgr::sInstance->nextSectionId0c == -1) {
            f32 d = SinglePlayer_getFanfareLength(sInstance__Q25Audio12SinglePlayer);
            if (-1.0f != d) {
                System::RaceConfig::spInstance->menu.cameraMode = 1;
                self->v20(UI::SectionMgr::sInstance->curSection->id, 0, 60.0f * d);
                return;
            }
            if (self->hasRaceEndedReplay()) {
                self->v20(UI::SectionMgr::sInstance->curSection->id, 0, 0.0f);
            }
            return;
        }
        if (self->getEnabledCtrlRaceBases() & 4) {
            bool done = true;
            u8 lc = getLocalCount();
            for (u8 i = 0; i < lc; i++) {
                done = done && !self->mHudHasPlayer60[i] && !self->mCtrlRaceCount58[i * 2].v58();
            }
            if (done) {
                if (self->mFramesAfterFinish78++ > 120) {
                    System::SaveDataManager* sdm = System::SaveDataManager::spInstance;
                    s16 lic = sdm->mCurLicense36;
                    void* licPtr = (lic >= 0) ? (void*)&sdm->mLicenses[(u8)lic] : 0;
                    RaceEndTallies_updateLicenseTallies(lbl_1_bss_5808, licPtr);
                    notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(UI::SectionMgr::sInstance->saveGhostMgr90);
                    ((UI::Page*)self)->endStateAnimated(-1, 0.0f);
                }
            }
        }
    } else if (self->mGhostMsg5c != 0 && self->mGhostMsg5c->hidden80 != 0 && self->state08 == 4) {
        System::KPadDirector* kpd = System::KPadDirector::spInstance;
        System::Time t;
        System::RaceManager::spInstance->getTime(&t);
        bool hide = false;
        if (kpd->pEC->type14 != 3) {
            u8 mins = (t.min > 99) ? 99 : t.min;
            if (mins < 6) {
                hide = true;
            }
        }
        self->mGhostMsg5c->hidden80 = hide;
    }
}

void* fn_1_347714(void* self, s32 dt) {
    if (self != 0 && dt > 0) {
        __dl__FPv(self);
    }
    return self;
}

s32 RacePage_getControlCount(RacePage* self, u32 bitField) {
    u8 count = 0;
    u8 localCount = getLocalCount();
    if (bitField & 0x10) {
        count += localCount;
    }
    if (bitField & 0x20) {
        count += localCount;
    }
    if (bitField & 0x40) {
        count += localCount;
    }
    if (bitField & 0x80) {
        count += localCount * 2 + 1;
    }
    if (bitField & 0x02) {
        count += 1;
    }
    if (bitField & 0x08) {
        count += 1;
    }
    count += self->getCtrlRaceNameBalloonCount();
    if (self->getCtrlRaceNameBalloonCount() != 0 && (bitField & 0x800)) {
        count += localCount;
    }
    if (bitField & 0x04) {
        count += localCount * 2;
    }
    if (bitField & 0x100) {
        count += 1;
    }
    if (bitField & 0x1000) {
        count += 1;
    }
    if (bitField & 0x200) {
        count += 2;
    }
    if (bitField & 0x400) {
        count += 1;
    }
    if (bitField & 0x2000) {
        count += 1;
    }
    if (System::RaceConfig::spInstance->isOnline()) {
        count += localCount * 2;
        count += 1;
    }
    return count;
}

void RacePage_initControls(RacePage* self, u32 bitField) {
    u8 localCount = getLocalCount();
    s32 count2 = localCount * 2;
    u8 idx = 0;
    void* rawCnt = __nwa__FUl(count2 * 0x198 + 0x10);
    self->mCtrlRaceCount58 = (CountCtrl*)__construct_new_array(rawCnt, (void*)CtrlRaceCount_construct, (void*)__dt__Q22UI13CtrlRaceCountFv, 0x198, count2);

    char variant[0x20];
    for (u8 i = 0; i < localCount; i++) {
        if (bitField & 0x10) {
            UI::CtrlRaceRankNum* c = new NewCtrlRankNum();
            ((UI::Page*)self)->addControl(idx++, c, 0);
            snprintf(variant, 0x20, "CtrlRaceRankNum_%d_%d", (localCount == 3) ? 4 : localCount, i);
            c->load(variant, i);
        }
        if (bitField & 0x20) {
            UI::CtrlRaceLap* c = new NewCtrlLap();
            ((UI::Page*)self)->addControl(idx++, c, 0);
            snprintf(variant, 0x20, "CtrlRaceLap_%d_%d", (localCount == 3) ? 4 : localCount, i);
            c->load(variant, i);
        }
        if (bitField & 0x40) {
            UI::CtrlRaceItemWindow* c = new NewCtrlItemWin();
            ((UI::Page*)self)->addControl(idx++, c, 0);
            snprintf(variant, 0x20, "CtrlRaceItemWindow_%d_%d", (localCount == 3) ? 4 : localCount, i);
            load__Q22UI18CtrlRaceItemWindowFPCcUc(c, variant, i);
        }
        if (bitField & 0x80) {
            UI::CtrlRacePoint* c1 = new NewCtrlPoint();
            ((UI::Page*)self)->addControl(idx++, c1, 0);
            snprintf(variant, 0x20, "CtrlRacePoint_%d_%d", (localCount == 3) ? 4 : localCount, i);
            load__Q22UI19CtrlRaceBattlePointFPCcUc(c1, variant, i);

            UI::CtrlRaceBattleAddPoint* c2 = new NewCtrlAddPoint();
            ((UI::Page*)self)->addControl(idx++, c2, 0);
            snprintf(variant, 0x20, "BattleAddPoint_%d_%d", (localCount == 3) ? 4 : localCount, i);
            load__Q22UI22CtrlRaceBattleAddPointFPCcUc(c2, variant, i);
        }
        if (bitField & 0x04) {
            snprintf(variant, 0x20, "CountGO_%d_%d", (localCount == 3) ? 4 : localCount, i);
            ((UI::Page*)self)->addControl(idx++, (UI::UIControl*)&self->mCtrlRaceCount58[i * 2], 0);
            self->mCtrlRaceCount58[i * 2].v50((localCount <= 2) ? "count" : "count_4", variant, i);
            ((UI::Page*)self)->addControl(idx++, (UI::UIControl*)&self->mCtrlRaceCount58[i * 2 + 1], 0);
            self->mCtrlRaceCount58[i * 2 + 1].v50((localCount <= 2) ? "count" : "count_4", variant, i);
            self->mHudHasPlayer60[i] = true;
        }
    }

    if (bitField & 0x2000) {
        UI::CtrlRaceBattleAddPoint* c = new NewCtrlAddPoint();
        ((UI::Page*)self)->addControl(idx++, c, 0);
        load__Q22UI22CtrlRaceBattleAddPointFPCcUc(c, "BattleAddPoint_1_0", 0);
    }
    if (bitField & 0x02) {
        UI::CtrlRaceTime* c = new UI::CtrlRaceTime(0, 0);
        ((UI::Page*)self)->addControl(idx++, c, 0);
        snprintf(variant, 0x20, "CtrlRaceTime_%d", (localCount == 3) ? 4 : localCount);
        c->load(variant, 0);
    }
    if (bitField & 0x08) {
        UI::CtrlRace2DMap* c = new NewCtrl2DMap();
        ((UI::Page*)self)->addControl(idx++, c, 0);
        snprintf(variant, 0x20, "map_%d", (localCount == 3) ? 4 : localCount);
        load__Q22UI13CtrlRace2DMapFPCc(c, variant);
    }
    if (self->getCtrlRaceNameBalloonCount() != 0) {
        void* rawBM = __nwa__FUl(localCount * 0xc4 + 0x10);
        self->mBalloonMgr1d4 = (BalloonManager*)__construct_new_array(rawBM, (void*)__ct__Q22UI12RaceBalloonsFv, (void*)BalloonManager_dt, 0xc4, localCount);
        for (u8 i = 0; i < localCount; i++) {
            init__Q22UI12RaceBalloonsFUc(&self->mBalloonMgr1d4[i], i);
        }
        s32 nbCount = self->getCtrlRaceNameBalloonCount();
        void* rawNB = __nwa__FUl(nbCount * 0x188 + 0x10);
        self->mNameBalloons1d0 = (CtrlRaceNameBalloon*)__construct_new_array(rawNB, (void*)CtrlRaceNameBalloon_construct, (void*)__dt__Q22UI19CtrlRaceNameBalloonFv, 0x188, nbCount);
        for (u8 i = 0; i < self->getCtrlRaceNameBalloonCount(); i++) {
            s32 hud = i % localCount;
            addNameBalloon__Q22UI12RaceBalloonsFPQ22UI19CtrlRaceNameBalloon(&self->mBalloonMgr1d4[hud], &self->mNameBalloons1d0[i]);
            ((UI::Page*)self)->addControl(idx++, (UI::UIControl*)&self->mNameBalloons1d0[i], hud + 2);
            load__Q22UI19CtrlRaceNameBalloonFUcUcPQ22UI12RaceBalloons(&self->mNameBalloons1d0[i], localCount, (u8)hud, &self->mBalloonMgr1d4[hud]);
        }
        if (bitField & 0x800) {
            void* rawIB = __nwa__FUl(localCount * 0x198 + 0x10);
            self->mItemBalloons1d8 = (CtrlRaceItemBalloon*)__construct_new_array(rawIB, (void*)CtrlRaceItemBalloon_construct, (void*)__dt__Q22UI19CtrlRaceItemBalloonFv, 0x198, localCount);
            for (s32 i = 0; i < localCount; i++) {
                addItemBalloon__Q22UI12RaceBalloonsFPQ22UI19CtrlRaceItemBalloon(&self->mBalloonMgr1d4[i], &self->mItemBalloons1d8[i]);
                ((UI::Page*)self)->addControl(idx++, (UI::UIControl*)&self->mItemBalloons1d8[i], i + 2);
                load__Q22UI19CtrlRaceItemBalloonFUcUcPQ22UI12RaceBalloons(&self->mItemBalloons1d8[i], localCount, i, &self->mBalloonMgr1d4[i]);
            }
        }
    }
    if (bitField & 0x80) {
        UI::CtrlRaceBattleTotalPoint* c = new NewCtrlTotalPoint();
        ((UI::Page*)self)->addControl(idx++, c, 0);
        load__Q22UI24CtrlRaceBattleTotalPointFv(c);
    }
    if (bitField & 0x100) {
        UI::CtrlRaceGhostDiffTime* c = new NewCtrlGhostDiff();
        ((UI::Page*)self)->addControl(idx++, c, 0);
        c->load("TimeDiffGhost");
    }
    if (bitField & 0x1000) {
        self->mGhostMsg5c = new UI::LayoutUIControl();
        ((UI::Page*)self)->addControl(idx++, self->mGhostMsg5c, 0);
        UI::ControlLoader loader(self->mGhostMsg5c);
        loader.load("game_image", "GhostMessage", "GhostMessage", 0);
        s32 u = UI::SectionMgr::sInstance->globalCtx->unk3c4;
        if (u >= 7 && 0x24 >= u && fn_1_1664AC(System::ptr_Nwc24Manager) >= 5) {
            self->mGhostMsg5c->setMessage(0x45d, 0);
            self->mGhostMsg5c->hidden80 = 0;
        } else {
            self->mGhostMsg5c->setMessage(0x45f, 0);
            self->mGhostMsg5c->hidden80 = 1;
        }
    }
    if (bitField & 0x200) {
        UI::CtrlRaceLive* c1 = new NewCtrlLive();
        ((UI::Page*)self)->addControl(idx++, c1, 0);
        ((LiveCtrlBase*)c1)->load();
        UI::CtrlRaceLiveMessage* c2 = new NewCtrlLiveMsg();
        ((UI::Page*)self)->addControl(idx++, c2, 0);
        ((LiveCtrlBase*)c2)->load();
    }
    if (bitField & 0x400) {
        UI::CtrlRaceScore* c = new NewCtrlScore();
        ((UI::Page*)self)->addControl(idx++, c, 0);
        c->load();
    }
    if (System::RaceConfig::spInstance->isOnline()) {
        self->mWifiStart70 = (UI::CtrlRaceWifiStartMessage**)__nwa__FUl(localCount * 4);
        self->mWifiFinish74 = (UI::CtrlRaceWifiFinishMessage**)__nwa__FUl(localCount * 4);
        for (s32 i = 0; i < localCount; i++) {
            self->mWifiStart70[i] = new NewCtrlWifiStart();
            ((UI::Page*)self)->addControl(idx++, self->mWifiStart70[i], 0);
            load__Q22UI24CtrlRaceWifiStartMessageFUlUc(self->mWifiStart70[i], localCount, i);

            self->mWifiFinish74[i] = new NewCtrlWifiFinish();
            ((UI::Page*)self)->addControl(idx++, self->mWifiFinish74[i], 0);
            load__Q22UI25CtrlRaceWifiFinishMessageFUlUc(self->mWifiFinish74[i], localCount, i);
        }
        UI::CtrlRaceWaitSymbol* c = new NewCtrlWaitSym();
        ((UI::Page*)self)->addControl(idx++, c, 0);
        c->load(1, 0);
    }
}

void* CtrlRaceCount_construct(void* self) {
    __ct__Q22UI15LayoutUIControlFv(self);
    *(void**)self = __vt__Q22UI13CtrlRaceCount;
    return self;
}

void* BalloonManager_dt(u8* self, s32 type) {
    if (self != 0) {
        __destroy_arr(self + 0x20, __dt__Q23EGG8Vector3fFv, 0xc, 0xc);
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

CtrlRaceNameBalloon* CtrlRaceNameBalloon_construct(CtrlRaceNameBalloon* self) {
    __ct__Q22UI15LayoutUIControlFv(self);
    *(void**)self = __vt__Q22UI19CtrlRaceNameBalloon;
    self->isShown = false;
    self->player = -1;
    self->unk17c = 0;
    return self;
}

CtrlRaceItemBalloon* CtrlRaceItemBalloon_construct(CtrlRaceItemBalloon* self) {
    __ct__Q22UI15LayoutUIControlFv(self);
    *(void**)self = __vt__Q22UI19CtrlRaceItemBalloon;
    self->isShown = false;
    self->player = -1;
    self->unk188 = 0;
    return self;
}

u32 TournamentHUDPage_getEnabledCtrlRaceBases() {
    if (System::RaceConfig::spInstance->race.modeFlags & 4) {
        switch (System::RaceConfig::spInstance->race.gameMode) {
        case 1:
            return 0x87e;
        case 2:
            return 0x86e;
        }
        switch (getCompetitionType()) {
        case COMPETITION_1:
            return 0x86e;
        case COMPETITION_2:
            return 0x87e;
        case COMPETITION_5:
        case COMPETITION_6:
        case COMPETITION_7:
            return 0x2c4e;
        default:
            return 0xc4e;
        }
    }
    u32 bitField = 0x84e;
    switch (getCompetitionType()) {
    case COMPETITION_1:
    case COMPETITION_2:
        bitField |= 0x30;
        break;
    default:
        bitField |= 0x400;
        break;
    }
    return bitField;
}

void onDeactivate__Q32UI5Pages7RaceHUDFv(RacePage* self) {
    self->mFramesAfterFinish78 = 0;
}

void onDispose__Q32UI5Pages7RaceHUDFv() {
    sInstance__Q32UI5Pages7RaceHUD = 0;
}

void changeSectionByReinit__Q32UI5Pages7RaceHUDFQ22UI9SectionIdlf(RacePage* self, s32 section, s32 direction, f32 delay) {
    if (UI::SectionMgr::sInstance->nextSectionId0c == -1) {
        changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf(self, section, direction, delay);
    }
}

void RaceHUD_onItemObjTargeting(void* object) {
    if (sInstance__Q32UI5Pages7RaceHUD != 0 && sInstance__Q32UI5Pages7RaceHUD->mBalloonMgr1d4 != 0) {
        s32 count = getLocalCount();
        for (s32 i = 0; i < count; i++) {
            onItemObjTargeting__Q22UI12RaceBalloonsFPQ24Item7ItemObj(&sInstance__Q32UI5Pages7RaceHUD->mBalloonMgr1d4[i], object);
        }
    }
}

void RaceHUD_updateRaceBalloons() {
    if (sInstance__Q32UI5Pages7RaceHUD != 0 && sInstance__Q32UI5Pages7RaceHUD->mBalloonMgr1d4 != 0) {
        s32 count = getLocalCount();
        for (s32 i = 0; i < count; i++) {
            update__Q22UI12RaceBalloonsFv(&sInstance__Q32UI5Pages7RaceHUD->mBalloonMgr1d4[i]);
        }
    }
}

s32 TournamentHUDPage_getCtrlRaceNameBalloonCount() {
    return 3;
}

s32 TournamentHUDPage_getPausePageId() {
    return 0x1b;
}

void* TournamentHUDPage_destroy(RacePage* self, s32 type) {
    if (self != 0) {
        if (self != 0) {
            __dt__Q22UI22PageManipulatorManagerFv(&self->inputManager, -1);
            __dt__Q22UI4PageFv(self, 0);
        }
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

RuntimeTypeInfo* TournamentHUDPage_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages13TournamentHUD;
}

RuntimeTypeInfo* RacePage_getTypeInfo() {
    return &typeInfo__Q32UI5Pages7RaceHUD;
}

void TriggerPtmf_80858C1C(BoundHandler* handler, u32 player) {
    (handler->subject->*(handler->function))(player);
}

}
