// UI::ControlsManipulatorManager::setGlobalHandler by its real name
#include <ui/RuntimeTypeInfo.hpp>

namespace UI {
enum Action { ACTION_NONE = -1 };
template <typename R, typename A> class PtmfHolderBase_1A;
class ControlsManipulatorManager {
public:
    void setGlobalHandler(Action action, const PtmfHolderBase_1A<void, unsigned long>& handler, bool repeats, bool noPointer);
};
} // namespace UI
static inline void MultiControlInputManager_setHandler(void* manager, int action, const void* handler, bool repeats, bool noPointer) {
    ((UI::ControlsManipulatorManager*)manager)->setGlobalHandler((UI::Action)action, *(const UI::PtmfHolderBase_1A<void, unsigned long>*)handler, repeats, noPointer);
}

#pragma legacy_struct_alignment off

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned long u32;
typedef long s32;
typedef float f32;

namespace UI {
namespace Text {
struct Info {
    Info();
    s32 values[18];
    void* miis[31]; // 0x48
}; // 0xc4
}

struct UIControl {
    virtual void v08();
    virtual void init(); // 0x0c
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x28

    u8 pad04[0x94];
}; // 0x98

struct LayoutUIControl : UIControl {
    LayoutUIControl();
    void setMessage(u32 messageId, const Text::Info* info);
    void setTextBoxMessage(const char* pane, u32 messageId, const Text::Info* info);

    u8 pad98[0x174 - 0x98];
}; // 0x174

struct ControlLoader {
    ControlLoader(LayoutUIControl* control);
    ~ControlLoader();
    void load(const char* folder, const char* control, const char* variant, const char** animations);
    u8 data[0x28];
};
}
using UI::UIControl;
using UI::LayoutUIControl;

struct PushButton : LayoutUIControl {
    u8 pad174[0x240 - 0x174];
    u32 buttonId; // 0x240
    u8 pad244[0x10];
}; // 0x254

struct MessageWindow : LayoutUIControl {};

enum PageId {
    PAGE_NONE = -1,
    PAGE_RANKING_CHECK = 0x1d,
    PAGE_FRIEND_ROOM = 0x1e,
    PAGE_GHOST_PAUSE = 0x1f,
    PAGE_AFTER_CONFIRM = 0x21,
    PAGE_GHOST_RACE_END = 0x27,
    PAGE_FRIEND_GHOST_END = 0x28,
    PAGE_FRIEND_GHOST_RECEIVED = 0x29,
    PAGE_SEND_RECORD = 0x2a,
    PAGE_CHECK_RANKINGS = 0x2b,
    PAGE_QUIT_CONFIRMATION = 0x2c,
    PAGE_PAUSE_FIRST = 0x38,
    PAGE_PAUSE_LAST = 0x39,
    PAGE_GHOST_MANAGER = 0xa7
};

struct Page {
    virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18();
    virtual void changeSection(s32 id, s32 direction, f32 delay);  // 0x1c
    virtual void reloadSection(s32 id, s32 direction, f32 delay);  // 0x20
    virtual void v24(); virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5c();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x60

    PageId pageId; // 0x04
    s32 state;     // 0x08
    s32 unk0c;     // 0x0c
    s32 direction; // 0x10
    u8 pad14[0x30];
}; // 0x44

struct GhostManagerPage : Page {};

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
    void bind(void* table, void* page, MethodPointer function) {
        MethodPointer copy = function;
        vtable = table;
        subject = page;
        method = copy;
    }
}; // 0x14

struct Subject {
    void onStart(u32 player);
    void onButton(PushButton* button, u32 player);
};
struct StartHandler {
    void* vtable;
    Subject* subject;
    void (Subject::*function)(u32 player);
};
struct ButtonHandler {
    void* vtable;
    Subject* subject;
    void (Subject::*function)(PushButton* button, u32 player);
};

struct InputManager {
    virtual void v08(); virtual void v0c();
    virtual void init(s32 playerFlags, bool isMultiplayer); // 0x10
    virtual void v14(); virtual void v18();
    virtual void setPlayers(s32 activeFlags, s32 playerFlags, bool isMultiplayer); // 0x1c
    u8 pad04[0x220];
}; // 0x224

// The page behind every pause and result menu of a race.
struct RaceMenuPage : Page {
    virtual void setNextPage(s32 pageId);          // 0x64
    virtual s32 getMessageId() const;              // 0x68
    virtual s32 getButtonCount() const;            // 0x6c
    virtual const u32* getButtonVariants() const;  // 0x70
    virtual bool isPausePage() const;              // 0x74
    virtual const char* getControlName() const;    // 0x78

    u32 player;                // 0x44
    PushButton* buttons;       // 0x48
    LayoutUIControl* message;  // 0x4c
    PushButton* friendButton;  // 0x50
    s32 buttonCount;           // 0x54
    s32 previousPageId;        // 0x58
    u8 pad5c[0x94];
    s32 nextPageId;            // 0xf0
    Handler onFront;           // 0xf4
    Handler onStart;           // 0x108
    InputManager inputManager; // 0x11c
    s32 messageId;             // 0x340
}; // 0x344

enum GameMode {
    MODE_GRAND_PRIX = 0,
    MODE_VS = 1,
    MODE_BATTLE = 3,
    MODE_AWARDS = 11
};

enum GameType {
    GAME_TYPE_RACE = 0,
    GAME_TYPE_REPLAY = 1,
    GAME_TYPE_GRAND_PRIX_NEXT = 5,
    GAME_TYPE_GRAND_PRIX_WIN = 7,
    GAME_TYPE_VS_WIN = 8,
    GAME_TYPE_TEAM_VS_WIN = 9,
    GAME_TYPE_BATTLE_WIN = 10,
    GAME_TYPE_LOSS = 12
};

enum { COURSE_WINNING_RUN = 0x37, COURSE_LOSING_RUN = 0x38 };

enum PlayerType {
    PLAYER_LOCAL = 0,
    PLAYER_GHOST = 3,
    PLAYER_NONE = 5
};

namespace System {
struct TimeValue {
    void* vtable;     // 0x00
    u16 minutes;      // 0x04
    u8 seconds;       // 0x06
    u16 milliseconds; // 0x08
    bool isValid;     // 0x0a

    TimeValue() {}
    void operator=(const TimeValue& other) {
        minutes = other.minutes;
        seconds = other.seconds;
        milliseconds = other.milliseconds;
        isValid = other.isValid;
    }
}; // 0x0c

struct Time : TimeValue {
    inline Time();
    Time(const TimeValue& other) { TimeValue::operator=(other); }
    ~Time() { u8 i; }
    void operator=(const TimeValue& other) { TimeValue::operator=(other); }
}; // 0x0c

struct GhostFile {
    bool isValid;      // 0x00
    u8 pad01[0x67];
    u8 lapTimes[0x3c]; // 0x68
    u8 timeData[0xc];  // 0xa4
    u8 padb0[0x24];
    void* inputs;      // 0xd4

    inline GhostFile();
    inline ~GhostFile();
    const TimeValue& getTime() const { return *(const TimeValue*)timeData; }
    bool hasInputs() const { return isValid && inputs != 0; }
}; // 0xd8

struct RaceConfig {
    struct Player {
        u8 pad00[8];
        s32 vehicle;       // 0x08
        s32 character;     // 0x0c
        s32 type;          // 0x10
        u8 pad14[0xb8];
        s32 team;          // 0xcc
        u8 padd0[8];
        u16 previousScore; // 0xd8
        u16 score;         // 0xda
        u8 paddc[4];
        u8 rank;           // 0xe0
        u8 pade1[0xf];
    }; // 0xf0

    struct Scenario {
        u8 pad00[4];
        u8 playerCount;      // 0x04
        u8 pad05;
        u8 localPlayerCount; // 0x06
        u8 pad07;
        Player players[12];  // 0x08
        s32 course;          // 0xb48
        s32 engineClass;     // 0xb4c
        s32 gameMode;        // 0xb50
        s32 gameType;        // 0xb54
        u8 padb58[0x14];
        u8 raceNumber;       // 0xb6c
        u8 padb6d[3];
        u32 flags;           // 0xb70
        u8 padb74[0x78];
        void* ghost;         // 0xbec

        Player& getPlayer(u8 id) { return players[id]; }
        const Player& getPlayer(u8 id) const { return players[id]; }
    }; // 0xbf0

    void update();

    u8 pad00[0x20];
    Scenario race; // 0x20
    Scenario menu; // 0xc10
};

struct RacePlayer {
    u8 pad00[0x40];
    TimeValue* raceTime; // 0x40
};

struct RaceManager {
    u8 pad00[0xc];
    RacePlayer** players; // 0x0c
};

struct License {
    u8 pad0000[0x9158];
    s32 raceCounts[4];   // 0x9158
    u8 pad9168[0x124];
    s32 ghostRaceWins;   // 0x928c
    s32 ghostRaceLosses; // 0x9290
    u8 pad9294[0x15c];
}; // 0x93f0

struct SaveDataManager {
    License* getCurrentLicense() { return currentLicense >= 0 ? &licenses[(u8)currentLicense] : 0; }

    u8 pad00[0x36];
    s16 currentLicense;  // 0x36
    License licenses[4]; // 0x38
};

struct PadSettings {
    u8 pad00[0x51];
    u8 isMirrored; // 0x51
};

struct KPadDirector {
    u8 pad00[8];
    PadSettings* settings; // 0x08
    bool isMirrored() const { return settings != 0 ? settings->isMirrored : 0; }
};
}
using System::RaceConfig;
using System::RaceManager;
using System::License;
using System::SaveDataManager;
using System::KPadDirector;

struct SectionParams {
    u8 pad00[0x60];
    s32 raceIndex;       // 0x60
    s32 raceCount;       // 0x64
    s32 teamWins[2];     // 0x68
    s32 winningTeam;     // 0x70
    u8 pad74[0xb8];
    s32 character;       // 0x12c
    u8 pad130[0xc];
    s32 vehicle;         // 0x13c
    u8 pad140[0x48];
    u8 miis[0x234];      // 0x188
    s32 rankingCourse;   // 0x3bc
    u8 pad3c0[4];
    s32 savedGhostKind;  // 0x3c4
    s32 savedGhostCourse; // 0x3c8
    s32 savedGhostLicense; // 0x3cc
    bool hasSavedGhost;  // 0x3d0
};

enum SectionId {
    SECTION_GRAND_PRIX = 0x1e,
    SECTION_TIME_ATTACK = 0x1f,
    SECTION_VS_1P = 0x20,
    SECTION_VS_2P = 0x21,
    SECTION_VS_3P = 0x22,
    SECTION_VS_4P = 0x23,
    SECTION_TEAM_VS_1P = 0x24,
    SECTION_TEAM_VS_2P = 0x25,
    SECTION_TEAM_VS_3P = 0x26,
    SECTION_TEAM_VS_4P = 0x27,
    SECTION_BATTLE_1P = 0x28,
    SECTION_BATTLE_2P = 0x29,
    SECTION_BATTLE_3P = 0x2a,
    SECTION_BATTLE_4P = 0x2b,
    SECTION_MISSION = 0x2c,
    SECTION_TOURNAMENT = 0x2d,
    SECTION_GRAND_PRIX_REPLAY = 0x2e,
    SECTION_TIME_ATTACK_REPLAY = 0x2f,
    SECTION_FRIEND_GHOST_1 = 0x30,
    SECTION_FRIEND_GHOST_2 = 0x31,
    SECTION_RANKING_GHOST = 0x32,
    SECTION_CHANNEL_GHOST = 0x33,
    SECTION_DOWNLOADED_GHOST = 0x34
};

struct Section {
    SectionId id;       // 0x00
    u8 pad04[4];
    Page* pages[0xe0];  // 0x08
    u8 pad388[3];
    bool isPaused;      // 0x38b
};

struct SectionMgr {
    Section* curSection;   // 0x00
    u8 pad04[0x30];
    u8 registeredPads[0x5c]; // 0x34
    void* saveManager;     // 0x90
    u8 pad94[4];
    SectionParams* params; // 0x98
};

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern RaceConfig* spInstance__Q26System10RaceConfig;
extern RaceManager* spInstance__Q26System11RaceManager;
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
extern KPadDirector* spInstance__Q26System12KPadDirector;
extern void* __vt__Q26System4Time[];
extern RuntimeTypeInfo typeInfo__Q32UI5Pages12GhostManager; // GhostManagerPage
extern RuntimeTypeInfo typeInfo__Q22UI26SimpleMessageWindowControl; // MessageWindow
extern RuntimeTypeInfo lbl_1_bss_6FA8; // RaceMenuPage
extern void* sInstance__Q25Audio12SinglePlayer;           // plays the music of a section
extern void* sInstance__Q25Audio14RaceRSARPlayer;           // holds the sounds of a race while it is paused
extern void* lbl_1_bss_7050;           // counts pauses

void __ct__Q22UI4PageFv(void*);
void __ct__Q22UI26ControlsManipulatorManagerFv(void*);

void setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(void*, s32);
void setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(Page*, void*);
void initControlGroup__Q22UI4PageFl(Page*, s32 count);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(Page*, s32, UIControl*, u32);
void endStateAnimated__Q22UI4PageFlf(Page*, s32, f32);
void playSound__Q22UI4PageFUlUl(Page*, u32, u32);
void setTransitionSound__Q22UI4PageFUlUl(Page*, u32, u32);
bool isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(RaceManager*, s32);
void* __nw__FUl(u32);
void* __nwa__FUl(u32);
void* __construct_new_array(void*, void*, void*, u32, s32);
void __destroy_arr(void*, void (*)(void*, s32), u32, u32);
void __dt__Q26System4TimeFv(void*, s32);
void __ct__Q22UI10PushButtonFv(void*);
void __dt__Q22UI10PushButtonFv(void*, s32);
void load__Q22UI10PushButtonFPCcPCcPCcUlbb(PushButton*, const char* folder, const char* control, const char* variant, u32 players, bool, bool);
void PushButton_setFrontHandler(PushButton*, void*, s32);
void selectInitial__Q22UI10PushButtonFUl(PushButton*, u32 player);
f32 getAnimationFrameSize__Q22UI10PushButtonCFv(PushButton*);
void setClickSoundId__Q22UI10PushButtonFUl(PushButton*, u32 sound);
PushButton* FriendStatusButtonRaceAfter_construct(void*);
void fn_1_13D848(PushButton*);
void FriendStatusButtonRaceAfter_updateStatus(PushButton*);
LayoutUIControl* __ct__Q22UI26SimpleMessageWindowControlFv(void*);
void load__Q22UI26SimpleMessageWindowControlFPCcPCcPCc(MessageWindow*, const char*, const char*, const char*);
u32 getCurrentID__Q22UI10SectionPadCFUl(void*, u32);
void fn_1_10B0BC(void*, s32);
void createFriendList__Q22UI7SectionFv(Section*);
void scheduleDisconnection__Q22UI7SectionFv(Section*);
s32 getSoundId__Q22UI7SectionFQ22UI9SectionId(s32 section);
void prepareSound__Q25Audio12SinglePlayerFUlb(void*, s32, s32);
void AudioRaceRSARPlayer_playEndRaceMenuButtonClickSound(void*);
void AudioRaceRSARPlayer_setFullVolume(void*);
void AudioRaceRSARPlayer_halveVolume(void*);
void RacePauseMgr_requestUnpause(void*);
s32 fn_1_34FFA4();
u8 GetLocalPlayerCount();
s32 GetNextVSTrack(s32);
s32 fn_1_35031C(s32);
void* getMii__Q22UI8MiiGroupFl(void*, s32);
void __ct__Q26System9GhostFileFv(void*);
void read__Q26System9GhostFileFRCQ26System12RawGhostFile(void*, void*);
void prepareRaceState__Q32UI5Pages12GhostManagerFbb(GhostManagerPage*, s32, s32);
void notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(void*);

void __dt__Q32UI5Pages8RaceMenuFv();
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q32UI5Pages8RaceMenuCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void afterEntranceAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
void setNextPage__Q32UI5Pages8RaceMenuFQ22UI6PageId();

RaceMenuPage* __ct__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self);
void onInit__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self);
void onActivate__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self);
void afterControlUpdate__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self);
void beforeEntranceAnimations__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self);
void beforeExitAnimations__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self);
void onDeactivate__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self);
void onDispose__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self);
void fn_1_349C88(RaceMenuPage* self);
void RaceMenu_onStartPress(RaceMenuPage* self);
void RaceMenuPage_onButtonFront(RaceMenuPage* self, PushButton* button, u32 player);
bool isFinalRace__Q32UI5Pages8RaceMenuFv();
s32 fn_1_34B904();
s32 fn_1_34B958();
RuntimeTypeInfo* RaceMenu_GetRuntimeTypeInfo();
void TriggerPtmf_8085BD64(ButtonHandler* handler, PushButton* button, u32 player);
void TriggerPtmf_8085BD94(StartHandler* handler, u32 player);
}

inline System::Time::Time() {
    vtable = __vt__Q26System4Time;
    minutes = 0;
    seconds = 0;
    milliseconds = 0;
    isValid = false;
}
inline System::GhostFile::GhostFile() {
    __ct__Q26System9GhostFileFv(this);
}
inline System::GhostFile::~GhostFile() {
    __destroy_arr(lapTimes, __dt__Q26System4TimeFv, 0xc, 5);
}

// An invalid time counts as slower than any valid one, and a tie is a win.
static inline bool isFaster(const System::TimeValue& time, const System::TimeValue& other) {
    u32 milliseconds;
    u32 seconds;
    u16 minutes = other.minutes;
    seconds = other.seconds;
    milliseconds = other.milliseconds;
    bool isValid = other.isValid;
    if (!time.isValid) {
        return false;
    }
    if (!isValid) {
        return true;
    }
    if (time.minutes < minutes) {
        return true;
    }
    if (time.minutes == minutes) {
        if (time.seconds < seconds) {
            return true;
        }
        if (time.seconds == seconds && time.milliseconds <= milliseconds) {
            return true;
        }
    }
    return false;
}

// The buttons of every page that uses this menu.
namespace UI {
namespace Pages {
struct TTPause { static const u32 sButtonVariants[5]; };
struct GPPause { static const u32 sButtonVariants[2]; };
struct VSPause { static const u32 sButtonVariants[2]; };
struct BattlePause { static const u32 sButtonVariants[2]; };
struct TTEnd { static const u32 sButtonVariants[6]; };
struct GPRaceEnd { static const u32 sButtonVariants[4]; };
struct VSRaceEnd { static const u32 sButtonVariants[2]; };
struct BattleEnd { static const u32 sButtonVariants[2]; };
struct BattleFinalRaceEnd { static const u32 sButtonVariants[1]; };
struct TTReplayPause { static const u32 sButtonVariants[3]; };
struct GPReplayPause { static const u32 sButtonVariants[4]; };
struct GhostRacePause { static const u32 sButtonVariants[3]; };
struct GhostRaceEnd { static const u32 sButtonVariants[2]; };
struct GhostReplayPause { static const u32 sButtonVariants[8]; };
struct MissionEnd { static const u32 sButtonVariants[4]; };
struct TTFriendGhostEnd { static const u32 sButtonVariants[2]; };
struct CheckRankings { static const u32 sButtonVariants[2]; };
struct QuitConfirmation { static const u32 sButtonVariants[2]; };
struct TournamentPause { static const u32 sButtonVariants[4]; };
struct TournamentEnd { static const u32 sButtonVariants[4]; };
struct SendTournamentRecord { static const u32 sButtonVariants[2]; };
struct GoToFriendRoster { static const u32 sButtonVariants[2]; };
struct GhostRaceAbandon { static const u32 sButtonVariants[2]; };
struct GhostRaceQuit { static const u32 sButtonVariants[2]; };
const u32 TTPause::sButtonVariants[] = {0, 2, 5, 6, 1};
const u32 GPPause::sButtonVariants[] = {0, 1};
const u32 VSPause::sButtonVariants[] = {0, 1};
const u32 BattlePause::sButtonVariants[] = {0, 1};
const u32 TTEnd::sButtonVariants[] = {3, 8, 5, 6, 4, 1};
const u32 GPRaceEnd::sButtonVariants[] = {7, 4, 1, 0};
const u32 VSRaceEnd::sButtonVariants[] = {7, 1};
const u32 BattleEnd::sButtonVariants[] = {7, 1};
const u32 BattleFinalRaceEnd::sButtonVariants[] = {7};
const u32 TTReplayPause::sButtonVariants[] = {9, 10, 11};
const u32 GPReplayPause::sButtonVariants[] = {9, 7, 10, 1};
const u32 GhostRacePause::sButtonVariants[] = {0, 31, 34};
const u32 GhostRaceEnd::sButtonVariants[] = {16, 17};
const u32 GhostReplayPause::sButtonVariants[] = {12, 15, 14, 13, 0, 2, 1, 1};
const u32 MissionEnd::sButtonVariants[] = {3, 18, 1, 0};
const u32 TTFriendGhostEnd::sButtonVariants[] = {19, 20};
const u32 CheckRankings::sButtonVariants[] = {21, 22};
const u32 QuitConfirmation::sButtonVariants[] = {23, 24};
const u32 TournamentPause::sButtonVariants[] = {0, 2, 6, 1};
const u32 TournamentEnd::sButtonVariants[] = {25, 3, 6, 1};
const u32 SendTournamentRecord::sButtonVariants[] = {26, 27};
const u32 GoToFriendRoster::sButtonVariants[] = {29, 30};
const u32 GhostRaceAbandon::sButtonVariants[] = {33, 32};
const u32 GhostRaceQuit::sButtonVariants[] = {36, 35};
}
}

static const char sButton00[] = "ButtonContinue";
static const char sButton01[] = "ButtonQuit";
static const char sButton02[] = "ButtonRestart";
static const char sButton03[] = "ButtonRestart";
static const char sButton04[] = "ButtonReplay";
static const char sButton05[] = "ButtonChangeCourse";
static const char sButton06[] = "ButtonChangeCharacter";
static const char sButton07[] = "ButtonNext";
static const char sButton08[] = "ButtonRanking";
static const char sButton09[] = "ButtonContinueReplay";
static const char sButton10[] = "ButtonRestartReplay";
static const char sButton11[] = "ButtonQuitReplay";
static const char sButton12[] = "ButtonContinue";
static const char sButton13[] = "ButtonQuit";
static const char sButton14[] = "ButtonBattleGhost";
static const char sButton15[] = "ButtonRestart";
static const char sButton16[] = "ButtonContinue";
static const char sButton17[] = "ButtonQuit";
static const char sButton18[] = "ButtonChangeMission";
static const char sButton19[] = "ButtonSend";
static const char sButton20[] = "ButtonNoSend";
static const char sButton21[] = "ButtonGoRanking";
static const char sButton22[] = "ButtonNotGoRanking";
static const char sButton23[] = "ButtonConfirmContinue";
static const char sButton24[] = "ButtonConfirmQuit";
static const char sButton25[] = "ButtonSendRecord";
static const char sButton26[] = "ButtonSend";
static const char sButton27[] = "ButtonNoSend";
static const char sButton28[] = "ButtonFriendGhostBattle";
static const char sButton29[] = "ButtonGoFriendRoom";
static const char sButton30[] = "ButtonNotGoFriendRoom";
static const char sButton31[] = "ButtonNextGhost";
static const char sButton32[] = "ButtonYes";
static const char sButton33[] = "ButtonNo";
static const char sButton34[] = "ButtonQuit";
static const char sButton35[] = "ButtonYes";
static const char sButton36[] = "ButtonNo";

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

template <class T>
static inline T* newArray(void* construct, void* destroy, s32 count) {
    return (T*)__construct_new_array(__nwa__FUl(count * sizeof(T) + 0x10), construct, destroy, sizeof(T), count);
}

static inline bool hasMessage(const RaceMenuPage* self) {
    return self->getMessageId() != 0;
}
static inline s32 getLicenseId() {
    return spInstance__Q26System15SaveDataManager->currentLicense;
}
static inline Section* getActiveSection(const SectionMgr* manager) {
    return manager->curSection;
}
static inline SectionId getSectionId() {
    return (*(SectionMgr* const*)&sInstance__Q22UI10SectionMgr)->curSection->id;
}
static inline bool isSection(SectionId id) {
    return sInstance__Q22UI10SectionMgr->curSection->id == id;
}
static inline Section* getSection() {
    return sInstance__Q22UI10SectionMgr->curSection;
}
static inline SectionParams* getParams() {
    return (*(SectionMgr* const*)&sInstance__Q22UI10SectionMgr)->params;
}
static inline RaceMenuPage* getRaceMenu(s32 id) {
    return dynamicCast<RaceMenuPage, &lbl_1_bss_6FA8>(getSection()->pages[id]);
}
static inline GhostManagerPage* getGhostManagerPage() {
    return dynamicCast<GhostManagerPage, &typeInfo__Q32UI5Pages12GhostManager>(getSection()->pages[PAGE_GHOST_MANAGER]);
}

static inline void playSectionMusic(s32 section) {
    void* player = sInstance__Q25Audio12SinglePlayer;
    prepareSound__Q25Audio12SinglePlayerFUlb(player, getSoundId__Q22UI7SectionFQ22UI9SectionId(section), 1);
}
static inline void stopRaceSounds() {
    AudioRaceRSARPlayer_playEndRaceMenuButtonClickSound(sInstance__Q25Audio14RaceRSARPlayer);
}

static inline bool isFinalRace() {
    switch (spInstance__Q26System10RaceConfig->race.gameMode) {
    case MODE_GRAND_PRIX:
        return spInstance__Q26System10RaceConfig->race.raceNumber == 3;
    case MODE_VS: {
        return getParams()->raceIndex == getParams()->raceCount;
    }
    case MODE_BATTLE: {
        for (s32 i = 0; i < 2; i++) {
            if (getParams()->raceCount <= getParams()->teamWins[i]) {
                return true;
            }
        }
        return false;
    }
    default:
        return false;
    }
}

static inline s32 getRaceSection() {
    switch (getSectionId()) {
    case SECTION_TIME_ATTACK:
    case SECTION_TIME_ATTACK_REPLAY:
        return SECTION_TIME_ATTACK;
    case SECTION_GRAND_PRIX:
    case SECTION_GRAND_PRIX_REPLAY:
        return SECTION_GRAND_PRIX;
    case SECTION_FRIEND_GHOST_1:
        return SECTION_FRIEND_GHOST_1;
    default:
        return getSectionId();
    }
}

static inline s32 getReplaySection() {
    s32 id = getSection()->id;
    switch (id) {
    case SECTION_TIME_ATTACK:
    case SECTION_TIME_ATTACK_REPLAY:
        return SECTION_TIME_ATTACK_REPLAY;
    case SECTION_GRAND_PRIX:
    case SECTION_GRAND_PRIX_REPLAY:
        return SECTION_GRAND_PRIX_REPLAY;
    default:
        return -1;
    }
}

static inline void resumeRace(RaceMenuPage* self) {
    self->setNextPage(PAGE_NONE);
    endStateAnimated__Q22UI4PageFlf(self, 1, 0.0f);
    RacePauseMgr_requestUnpause(lbl_1_bss_7050);
}

extern "C" {

__declspec(weak) const char* lbl_1_data_27BD8[37] = {
    sButton00, sButton01, sButton02, sButton03, sButton04, sButton05,
    sButton06, sButton07, sButton08, sButton09, sButton10, sButton11,
    sButton12, sButton13, sButton14, sButton15, sButton16, sButton17,
    sButton18, sButton19, sButton20, sButton21, sButton22, sButton23,
    sButton24, sButton25, sButton26, sButton27, sButton28, sButton29,
    sButton30, sButton31, sButton32, sButton33, sButton34, sButton35,
    sButton36,
};
__declspec(weak) MethodPointer lbl_1_data_27C6C = {0, 0xffffffff, (void*)RaceMenuPage_onButtonFront};
__declspec(weak) MethodPointer lbl_1_data_27C78 = {0, 0xffffffff, (void*)RaceMenu_onStartPress};
extern void* lbl_1_data_27D58[];
extern void* lbl_1_data_27DD4[];
extern void* lbl_1_data_27DE0[];

RaceMenuPage* __ct__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_27D58;
    self->nextPageId = PAGE_NONE;
    self->onFront.bind(lbl_1_data_27DE0, self, lbl_1_data_27C6C);
    self->onStart.bind(lbl_1_data_27DD4, self, lbl_1_data_27C78);
    __ct__Q22UI26ControlsManipulatorManagerFv(&self->inputManager);
    return self;
}

#pragma legacy_struct_alignment on
void onInit__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self) {
    s32 nextId = 0;
    self->inputManager.init(1, false);
    if (self->isPausePage()) {
        MultiControlInputManager_setHandler(&self->inputManager, 2, &self->onStart, 0, 0);
    }
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, &self->inputManager);
    self->buttonCount = self->getButtonCount();
    bool showsPad = self->isPausePage() && (isSection(SECTION_GRAND_PRIX) || isSection(SECTION_VS_1P) || isSection(SECTION_TEAM_VS_1P) || isSection(SECTION_BATTLE_1P));
    s32 messageCount = hasMessage(self);
    s32 padCount = showsPad;
    s32 buttonCount = self->buttonCount;
    initControlGroup__Q22UI4PageFl(self, messageCount + padCount + buttonCount + (self->pageId == PAGE_GHOST_RACE_END));
    self->buttons = newArray<PushButton>((void*)__ct__Q22UI10PushButtonFv, (void*)__dt__Q22UI10PushButtonFv, self->buttonCount);
    for (s32 i = 0; i < self->buttonCount; i++) {
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, nextId++, &self->buttons[i], 0);
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(&self->buttons[i], "button", self->getControlName(), lbl_1_data_27BD8[self->getButtonVariants()[i]], 0x1f, false, false);
        self->buttons[i].buttonId = self->getButtonVariants()[i];
        PushButton_setFrontHandler(&self->buttons[i], &self->onFront, 0);
    }
    if (self->pageId == PAGE_GHOST_RACE_END) {
        PushButton* friendButton = (PushButton*)__nw__FUl(sizeof(PushButton));
        if (friendButton != 0) {
            friendButton = FriendStatusButtonRaceAfter_construct(friendButton);
        }
        self->friendButton = friendButton;
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, nextId++, self->friendButton, 0);
        fn_1_13D848(self->friendButton);
        self->friendButton->buttonId = 0x1c;
        PushButton_setFrontHandler(self->friendButton, &self->onFront, 0);
    }
    if (self->isPausePage() && (getSection()->id == SECTION_GRAND_PRIX || getSection()->id == SECTION_VS_1P || getSection()->id == SECTION_TEAM_VS_1P || getSection()->id == SECTION_BATTLE_1P)) {
        LayoutUIControl* pad = new LayoutUIControl;
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, nextId++, pad, 0);
        char core[0x20] = "PadInfoCore";
        char freeStyle[0x20] = "PadInfoFreeStyle";
        char classic[0x20] = "PadInfoClassic";
        char dolphin[0x20] = "PadInfoDolphin";
        const char* name;
        switch ((u8)getCurrentID__Q22UI10SectionPadCFUl(sInstance__Q22UI10SectionMgr->registeredPads, 0)) {
        case 0x11:
            name = core;
            break;
        case 0x12:
            name = freeStyle;
            break;
        case 0x13:
            name = classic;
            break;
        case 0x24:
            name = dolphin;
            break;
        default:
            name = core;
            break;
        }
        UI::ControlLoader loader(pad);
        loader.load("game_image", name, name, 0);
        pad->setTextBoxMessage("item", 0x5dc, 0);
        pad->setTextBoxMessage("handle", 0x5dd, 0);
        pad->setTextBoxMessage("accel", 0x5de, 0);
        if (spInstance__Q26System12KPadDirector->isMirrored()) {
            pad->setTextBoxMessage("brake", 0x5e0, 0);
        } else {
            pad->setTextBoxMessage("brake", 0x5df, 0);
        }
    }
    if (self->getMessageId() != 0) {
        if (self->pageId == PAGE_GHOST_RACE_END) {
            LayoutUIControl* message = (LayoutUIControl*)__nw__FUl(sizeof(MessageWindow));
            if (message != 0) {
                message = __ct__Q22UI26SimpleMessageWindowControlFv(message);
            }
            self->message = message;
            addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, nextId, self->message, 0);
            LayoutUIControl* window = self->message;
            load__Q22UI26SimpleMessageWindowControlFPCcPCcPCc(dynamicCast<MessageWindow, &typeInfo__Q22UI26SimpleMessageWindowControl>(window), "control", "SimpleMessageWindow", "GhostBattle");
        } else {
            self->message = new LayoutUIControl;
            addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, nextId, self->message, 0);
            UI::ControlLoader loader(self->message);
            loader.load("game_image", "RaceMessageWindow", "MessageWindow", 0);
        }
        self->message->setMessage(self->getMessageId(), 0);
    }
    selectInitial__Q22UI10PushButtonFUl(self->buttons, 0);
    if (sInstance__Q22UI10SectionMgr->curSection->id == SECTION_FRIEND_GHOST_2) {
        createFriendList__Q22UI7SectionFv(getActiveSection(sInstance__Q22UI10SectionMgr));
    }
    setTransitionSound__Q22UI4PageFUlUl(self, 0, 0);
}

#pragma legacy_struct_alignment off
void onActivate__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self) {
    if (self->direction == 0 && ((self->pageId >= PAGE_PAUSE_FIRST && PAGE_PAUSE_LAST >= self->pageId) || self->pageId == PAGE_GHOST_PAUSE)) {
        AudioRaceRSARPlayer_setFullVolume(sInstance__Q25Audio14RaceRSARPlayer);
        playSound__Q22UI4PageFUlUl(self, 0xd3, 0xffffffff);
    }
    s32 players = 1;
    u8 count = spInstance__Q26System10RaceConfig->race.localPlayerCount;
    for (s32 i = 0; i < count; i++) {
        u32 flag = 1 << i;
        players = players | flag;
    }
    self->inputManager.setPlayers(1 << self->player, players, count >= 2);
    if (self->buttonCount <= 2) {
        setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(&self->inputManager, 2);
    } else {
        setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(&self->inputManager, 1);
    }
    selectInitial__Q22UI10PushButtonFUl(self->buttons, self->player);
    if (self->pageId == PAGE_FRIEND_GHOST_RECEIVED) {
        self->previousPageId = PAGE_AFTER_CONFIRM;
    }
    if (self->pageId == PAGE_GHOST_RACE_END && getSection()->id == SECTION_FRIEND_GHOST_2) {
        FriendStatusButtonRaceAfter_updateStatus(self->friendButton);
    }
    if (self->getMessageId() != 0) {
        UI::Text::Info info;
        switch (self->pageId) {
        case PAGE_GHOST_RACE_END: {
            System::Time raceTime;
            raceTime = *spInstance__Q26System11RaceManager->players[0]->raceTime;
            System::GhostFile ghost;
            read__Q26System9GhostFileFRCQ26System12RawGhostFile(&ghost, spInstance__Q26System10RaceConfig->race.ghost);
            self->messageId = isFaster(raceTime, ghost.getTime()) ? 0x532 : 0x533;
            info.values[0] = spInstance__Q26System15SaveDataManager->getCurrentLicense()->ghostRaceWins;
            info.values[1] = spInstance__Q26System15SaveDataManager->getCurrentLicense()->ghostRaceLosses;
            break;
        }
        case PAGE_FRIEND_GHOST_RECEIVED:
            self->messageId = 0x451;
            info.miis[0] = getMii__Q22UI8MiiGroupFl(getParams()->miis, 1);
            break;
        case PAGE_QUIT_CONFIRMATION:
            if (getSection()->id == SECTION_DOWNLOADED_GHOST) {
                self->messageId = 0x45e;
                self->buttons[0].setMessage(0x455, 0);
                self->buttons[1].setMessage(0x454, 0);
            }
            break;
        }
        self->message->setMessage(self->getMessageId(), &info);
    }
}

void afterControlUpdate__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self) {
    if (self->state != 4) {
        return;
    }
    if (spInstance__Q26System10RaceConfig->race.gameType != GAME_TYPE_REPLAY && spInstance__Q26System10RaceConfig->race.players[0].type != PLAYER_GHOST) {
        return;
    }
    if (isAtLeastStage__Q26System11RaceManagerFQ26System9RaceStage(spInstance__Q26System11RaceManager, 4)) {
        self->setNextPage(PAGE_NONE);
        endStateAnimated__Q22UI4PageFlf(self, 1, 0.0f);
    }
}

void beforeEntranceAnimations__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self) {}

void beforeExitAnimations__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self) {
    if (self->direction == 1 && ((self->pageId >= PAGE_PAUSE_FIRST && PAGE_PAUSE_LAST >= self->pageId) || self->pageId == PAGE_GHOST_PAUSE)) {
        AudioRaceRSARPlayer_halveVolume(sInstance__Q25Audio14RaceRSARPlayer);
        playSound__Q22UI4PageFUlUl(self, 0xd4, 0xffffffff);
    }
}

void onDeactivate__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self) {}

void onDispose__Q32UI5Pages8RaceMenuFv(RaceMenuPage* self) {
    u8 count = spInstance__Q26System10RaceConfig->race.localPlayerCount;
    if (spInstance__Q26System10RaceConfig->race.localPlayerCount == 0) {
        count = 1;
    }
    if (spInstance__Q26System10RaceConfig->menu.gameType != GAME_TYPE_REPLAY) {
        for (s32 i = 0; i < count; i++) {
            fn_1_10B0BC(sInstance__Q22UI10SectionMgr->registeredPads, i);
        }
        getParams()->hasSavedGhost = false;
    }
}

void fn_1_349C88(RaceMenuPage* self) {
    resumeRace(self);
}

void RaceMenu_onStartPress(RaceMenuPage* self) {
    resumeRace(self);
}

void RaceMenuPage_onButtonFront(RaceMenuPage* self, PushButton* button, u32 player) {
    f32 delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
    GhostManagerPage* ghostPage = getGhostManagerPage();
    switch (button->buttonId) {
    case 0x00:
    case 0x09:
    case 0x0c:
        setClickSoundId__Q22UI10PushButtonFUl(button, 0);
        resumeRace(self);
        break;
    case 0x17:
        setClickSoundId__Q22UI10PushButtonFUl(button, 6);
        if (getSection()->isPaused) {
            resumeRace(self);
        } else {
            self->setNextPage(self->previousPageId);
            endStateAnimated__Q22UI4PageFlf(self, 1, 0.0f);
        }
        break;
    case 0x01:
    case 0x0d:
    case 0x18:
        scheduleDisconnection__Q22UI7SectionFv(getSection());
        if (getSection()->pages[PAGE_QUIT_CONFIRMATION] == 0 || (s32)button->buttonId == 0x18) {
            stopRaceSounds();
            spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_RACE;
            spInstance__Q26System10RaceConfig->menu.flags &= ~1;
            switch (getSectionId()) {
            case SECTION_CHANNEL_GHOST:
                playSectionMusic(0x82);
                self->changeSection(0x82, 0, delay);
                break;
            case SECTION_RANKING_GHOST:
                playSectionMusic(0x7d);
                getParams()->rankingCourse = spInstance__Q26System10RaceConfig->race.course;
                self->changeSection(0x7d, 0, delay);
                break;
            case SECTION_DOWNLOADED_GHOST:
                playSectionMusic(0x4a);
                spInstance__Q26System10RaceConfig->menu.players[0].type = PLAYER_LOCAL;
                spInstance__Q26System10RaceConfig->menu.players[0].character = getParams()->character;
                spInstance__Q26System10RaceConfig->menu.players[0].vehicle = getParams()->vehicle;
                self->changeSection(0x4a, 0, delay);
                break;
            default:
                playSectionMusic(0x41);
                self->changeSection(0x41, 0, delay);
                break;
            }
        } else {
            getRaceMenu(PAGE_QUIT_CONFIRMATION)->previousPageId = self->pageId;
            getRaceMenu(PAGE_QUIT_CONFIRMATION)->player = player;
            self->setNextPage(PAGE_QUIT_CONFIRMATION);
            endStateAnimated__Q22UI4PageFlf(self, 0, delay);
        }
        break;
    case 0x05:
        stopRaceSounds();
        playSectionMusic(0x1f);
        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_RACE;
        self->changeSection(0x4a, 0, delay);
        break;
    case 0x06:
        stopRaceSounds();
        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_RACE;
        if (getSection()->id == SECTION_TOURNAMENT) {
            self->changeSection(0x86, 0, delay);
        } else {
            self->changeSection(0x49, 0, delay);
        }
        playSectionMusic(0x1f);
        break;
    case 0x12:
        stopRaceSounds();
        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_RACE;
        self->changeSection(0x4d, 0, delay);
        playSectionMusic(0x2c);
        break;
    case 0x07: {
        spInstance__Q26System10RaceConfig->update();
        stopRaceSounds();
        s32 section;
        switch (getSectionId()) {
        case SECTION_TIME_ATTACK:
        case SECTION_TIME_ATTACK_REPLAY:
            section = SECTION_TIME_ATTACK;
            break;
        case SECTION_GRAND_PRIX:
        case SECTION_GRAND_PRIX_REPLAY:
            section = SECTION_GRAND_PRIX;
            break;
        case SECTION_FRIEND_GHOST_1:
            section = SECTION_FRIEND_GHOST_1;
            break;
        default:
            section = getSectionId();
            break;
        }
        if (isFinalRace()) {
            switch (getSectionId()) {
            case SECTION_GRAND_PRIX:
            case SECTION_VS_1P:
            case SECTION_VS_2P:
            case SECTION_VS_3P:
            case SECTION_VS_4P:
            case SECTION_GRAND_PRIX_REPLAY: {
                bool isPodium = false;
                for (u8 i = 0; i < 12; i++) {
                    if (spInstance__Q26System10RaceConfig->race.getPlayer(i).type == PLAYER_LOCAL && spInstance__Q26System10RaceConfig->menu.getPlayer(i).rank <= 3) {
                        isPodium = true;
                        break;
                    }
                }
                if (isPodium) {
                    switch (getSectionId()) {
                    case SECTION_GRAND_PRIX:
                    case SECTION_GRAND_PRIX_REPLAY:
                        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_GRAND_PRIX_WIN;
                        break;
                    case SECTION_VS_1P:
                    case SECTION_VS_2P:
                    case SECTION_VS_3P:
                    case SECTION_VS_4P:
                        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_VS_WIN;
                        break;
                    }
                    spInstance__Q26System10RaceConfig->menu.course = COURSE_WINNING_RUN;
                } else {
                    spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_LOSS;
                    spInstance__Q26System10RaceConfig->menu.course = COURSE_LOSING_RUN;
                }
                spInstance__Q26System10RaceConfig->menu.gameMode = MODE_AWARDS;
                switch (getSectionId()) {
                case SECTION_GRAND_PRIX:
                case SECTION_GRAND_PRIX_REPLAY:
                    section = 0x35;
                    break;
                case SECTION_VS_1P:
                case SECTION_VS_2P:
                case SECTION_VS_3P:
                case SECTION_VS_4P:
                    section = 0x36;
                    break;
                }
                break;
            }
            case SECTION_TEAM_VS_1P:
            case SECTION_TEAM_VS_2P:
            case SECTION_TEAM_VS_3P:
            case SECTION_TEAM_VS_4P: {
                s32 red = 0;
                s32 blue = 0;
                s32 mostGained = 0;
                for (u8 i = 0; i < 12; i++) {
                    const RaceConfig::Player& racePlayer = spInstance__Q26System10RaceConfig->race.getPlayer(i);
                    if (racePlayer.type != PLAYER_NONE) {
                        if (racePlayer.team == 0) {
                            red += spInstance__Q26System10RaceConfig->menu.getPlayer(i).score;
                        }
                        if (racePlayer.team != 0) {
                            blue += spInstance__Q26System10RaceConfig->menu.getPlayer(i).score;
                        }
                    }
                    s32 gained = spInstance__Q26System10RaceConfig->menu.getPlayer(i).score - spInstance__Q26System10RaceConfig->race.getPlayer(i).previousScore;
                    if (gained > mostGained) {
                        mostGained = gained;
                    }
                }
                s32 team;
                if (red > blue) {
                    team = 0;
                } else {
                    team = 2;
                    if (red < blue) {
                        team = 1;
                    }
                }
                getParams()->winningTeam = team;
                bool hasWon = false;
                for (u8 i = 0; i < 12; i++) {
                    if (spInstance__Q26System10RaceConfig->race.getPlayer(i).type == PLAYER_LOCAL && team == spInstance__Q26System10RaceConfig->race.getPlayer(i).team) {
                        hasWon = true;
                        break;
                    }
                }
                if (hasWon) {
                    spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_TEAM_VS_WIN;
                    spInstance__Q26System10RaceConfig->menu.course = COURSE_WINNING_RUN;
                } else {
                    spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_LOSS;
                    spInstance__Q26System10RaceConfig->menu.course = COURSE_LOSING_RUN;
                }
                spInstance__Q26System10RaceConfig->menu.gameMode = MODE_AWARDS;
                section = 0x37;
                break;
            }
            case SECTION_BATTLE_1P:
            case SECTION_BATTLE_2P:
            case SECTION_BATTLE_3P:
            case SECTION_BATTLE_4P: {
                s32 team = getParams()->winningTeam;
                bool hasWon = false;
                for (u8 i = 0; i < 12; i++) {
                    if (spInstance__Q26System10RaceConfig->race.getPlayer(i).type == PLAYER_LOCAL && team == spInstance__Q26System10RaceConfig->race.getPlayer(i).team) {
                        hasWon = true;
                        break;
                    }
                }
                if (hasWon) {
                    spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_BATTLE_WIN;
                    spInstance__Q26System10RaceConfig->menu.course = COURSE_WINNING_RUN;
                } else {
                    spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_LOSS;
                    spInstance__Q26System10RaceConfig->menu.course = COURSE_LOSING_RUN;
                }
                spInstance__Q26System10RaceConfig->menu.gameMode = MODE_AWARDS;
                section = 0x38;
                break;
            }
            default:
                spInstance__Q26System10RaceConfig->menu.flags &= ~1;
                section = 0x41;
                break;
            }
        } else if (spInstance__Q26System10RaceConfig->race.gameMode == MODE_VS) {
            License* license = spInstance__Q26System15SaveDataManager->getCurrentLicense();
            s32 kind = 0;
            if (GetLocalPlayerCount() >= 2) {
                kind = 2;
            }
            if (license->raceCounts[kind] == 0) {
                section = 0x4b;
            } else {
                spInstance__Q26System10RaceConfig->menu.course = GetNextVSTrack(getParams()->raceIndex);
                section = fn_1_34FFA4();
            }
            spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_GRAND_PRIX_NEXT;
        } else if (spInstance__Q26System10RaceConfig->race.gameMode == MODE_BATTLE) {
            License* license = spInstance__Q26System15SaveDataManager->getCurrentLicense();
            s32 kind = 1;
            if (GetLocalPlayerCount() >= 2) {
                kind = 3;
            }
            if (license->raceCounts[kind] == 0) {
                section = 0x4c;
            } else {
                spInstance__Q26System10RaceConfig->menu.course = fn_1_35031C(getParams()->raceIndex);
                section = fn_1_34FFA4();
            }
            spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_GRAND_PRIX_NEXT;
        } else {
            section = fn_1_34FFA4();
            if (section != -1) {
                spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_GRAND_PRIX_NEXT;
            } else {
                section = getRaceSection();
                spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_RACE;
            }
        }
        self->changeSection(section, 0, delay);
        playSectionMusic(section);
        break;
    }
    case 0x02:
        stopRaceSounds();
        playSectionMusic(getSection()->id);
        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_RACE;
        self->reloadSection(getRaceSection(), 0, delay);
        break;
    case 0x0f:
        stopRaceSounds();
        playSectionMusic(getSection()->id);
        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_RACE;
        self->reloadSection(getRaceSection(), 0, delay);
        break;
    case 0x03: {
        bool hasGhost = false;
        if (spInstance__Q26System10RaceConfig->race.players[1].type != PLAYER_GHOST) {
            hasGhost = getParams()->hasSavedGhost;
            if (hasGhost) {
                getParams()->savedGhostKind = 1;
                getParams()->savedGhostCourse = spInstance__Q26System10RaceConfig->race.course;
                getParams()->savedGhostLicense = spInstance__Q26System15SaveDataManager->currentLicense;
            }
        } else {
            System::GhostFile ghost;
            read__Q26System9GhostFileFRCQ26System12RawGhostFile(&ghost, spInstance__Q26System10RaceConfig->race.ghost);
            if (ghost.hasInputs() && getParams()->savedGhostLicense == getLicenseId() && getParams()->savedGhostKind == 1) {
                hasGhost = getParams()->hasSavedGhost;
            }
        }
        if (ghostPage != 0 && hasGhost) {
            prepareRaceState__Q32UI5Pages12GhostManagerFbb(ghostPage, 1, 0);
        }
        spInstance__Q26System10RaceConfig->menu.gameType = getRaceSection() == SECTION_GRAND_PRIX ? GAME_TYPE_GRAND_PRIX_NEXT : GAME_TYPE_RACE;
        spInstance__Q26System10RaceConfig->menu.course = spInstance__Q26System10RaceConfig->race.course;
        stopRaceSounds();
        playSectionMusic(getSection()->id);
        self->changeSection(getRaceSection(), 0, delay);
        break;
    }
    case 0x04:
    case 0x0a:
        stopRaceSounds();
        playSectionMusic(getSection()->id);
        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_REPLAY;
        self->reloadSection(getReplaySection(), 0, delay);
        break;
    case 0x0b:
        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_RACE;
        if (getSection()->id == SECTION_TIME_ATTACK_REPLAY) {
            self->setNextPage(PAGE_AFTER_CONFIRM);
        }
        endStateAnimated__Q22UI4PageFlf(self, 0, delay);
        break;
    case 0x08: {
        RaceMenuPage* page = getRaceMenu(PAGE_CHECK_RANKINGS);
        page->previousPageId = self->pageId;
        page->player = player;
        self->setNextPage(PAGE_CHECK_RANKINGS);
        endStateAnimated__Q22UI4PageFlf(self, 0, delay);
        break;
    }
    case 0x15:
        spInstance__Q26System10RaceConfig->menu.players[0].type = PLAYER_LOCAL;
        getParams()->rankingCourse = spInstance__Q26System10RaceConfig->race.course;
        stopRaceSounds();
        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_RACE;
        playSectionMusic(0x7d);
        self->changeSection(0x7d, 0, delay);
        break;
    case 0x0e:
        spInstance__Q26System10RaceConfig->menu.players[0].type = PLAYER_LOCAL;
        stopRaceSounds();
        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_RACE;
        switch (getSectionId()) {
        case SECTION_CHANNEL_GHOST:
            self->changeSection(0x50, 0, delay);
            break;
        case SECTION_RANKING_GHOST:
            self->changeSection(0x4e, 0, delay);
            break;
        case SECTION_DOWNLOADED_GHOST:
            spInstance__Q26System10RaceConfig->menu.players[0].character = getParams()->character;
            spInstance__Q26System10RaceConfig->menu.players[0].vehicle = getParams()->vehicle;
            prepareRaceState__Q32UI5Pages12GhostManagerFbb(ghostPage, 1, 1);
            self->changeSection(0x1f, 0, delay);
            break;
        }
        break;
    case 0x10:
    case 0x20:
        stopRaceSounds();
        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_RACE;
        self->changeSection(0x81, 0, getAnimationFrameSize__Q22UI10PushButtonCFv(button));
        playSectionMusic(0x81);
        break;
    case 0x11:
    case 0x23:
        stopRaceSounds();
        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_RACE;
        if (sInstance__Q22UI10SectionMgr->curSection->id == SECTION_FRIEND_GHOST_2) {
            scheduleDisconnection__Q22UI7SectionFv(getActiveSection(sInstance__Q22UI10SectionMgr));
        }
        playSectionMusic(0x41);
        self->changeSection(0x41, 0, delay);
        break;
    case 0x13:
        stopRaceSounds();
        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_RACE;
        playSectionMusic(0x51);
        self->changeSection(0x51, 0, delay);
        break;
    case 0x19: {
        RaceMenuPage* page = getRaceMenu(PAGE_SEND_RECORD);
        page->previousPageId = self->pageId;
        page->player = player;
        self->setNextPage(PAGE_SEND_RECORD);
        endStateAnimated__Q22UI4PageFlf(self, 0, delay);
        break;
    }
    case 0x1a:
        spInstance__Q26System10RaceConfig->menu.players[0].type = PLAYER_LOCAL;
        stopRaceSounds();
        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_RACE;
        playSectionMusic(0x87);
        self->changeSection(0x87, 0, delay);
        break;
    case 0x1c: {
        RaceMenuPage* page = getRaceMenu(PAGE_FRIEND_GHOST_END);
        page->previousPageId = self->pageId;
        page->player = player;
        self->setNextPage(PAGE_FRIEND_GHOST_END);
        endStateAnimated__Q22UI4PageFlf(self, 0, delay);
        break;
    }
    case 0x1d:
        spInstance__Q26System10RaceConfig->menu.players[0].type = PLAYER_LOCAL;
        stopRaceSounds();
        spInstance__Q26System10RaceConfig->menu.gameType = GAME_TYPE_RACE;
        playSectionMusic(0x57);
        self->changeSection(0x57, 0, delay);
        break;
    case 0x1f: {
        RaceMenuPage* page = getRaceMenu(PAGE_RANKING_CHECK);
        page->previousPageId = self->pageId;
        page->player = player;
        self->setNextPage(PAGE_RANKING_CHECK);
        endStateAnimated__Q22UI4PageFlf(self, 0, delay);
        break;
    }
    case 0x22: {
        RaceMenuPage* page = getRaceMenu(PAGE_FRIEND_ROOM);
        page->previousPageId = self->pageId;
        page->player = player;
        self->setNextPage(PAGE_FRIEND_ROOM);
        endStateAnimated__Q22UI4PageFlf(self, 0, delay);
        break;
    }
    default:
        if ((s32)button->buttonId == 0x16) {
            setClickSoundId__Q22UI10PushButtonFUl(button, 6);
        }
        if (self->previousPageId != 0) {
            self->setNextPage(self->previousPageId);
        }
        endStateAnimated__Q22UI4PageFlf(self, 1, delay);
        break;
    }
    notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveManager);
}

__declspec(weak) void* lbl_1_data_27D58[] = {
    0, 0, (void*)__dt__Q32UI5Pages8RaceMenuFv, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages8RaceMenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)onInit__Q32UI5Pages8RaceMenuFv, (void*)onDispose__Q32UI5Pages8RaceMenuFv,
    (void*)onActivate__Q32UI5Pages8RaceMenuFv, (void*)onDeactivate__Q32UI5Pages8RaceMenuFv, (void*)beforeEntranceAnimations__Q32UI5Pages8RaceMenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages8RaceMenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q32UI5Pages8RaceMenuFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)RaceMenu_GetRuntimeTypeInfo, (void*)setNextPage__Q32UI5Pages8RaceMenuFQ22UI6PageId, 0, 0, 0, 0, 0,
};
__declspec(weak) void* lbl_1_data_27DD4[3] = {0, 0, (void*)TriggerPtmf_8085BD94};
__declspec(weak) void* lbl_1_data_27DE0[4] = {0, 0, (void*)TriggerPtmf_8085BD64, 0};

}
