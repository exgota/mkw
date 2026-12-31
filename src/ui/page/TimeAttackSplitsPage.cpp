#include <ui/RuntimeTypeInfo.hpp>

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned long u32;
typedef long s32;
typedef float f32;

namespace UI {
struct AnimationGroup;

namespace Text {
struct Info {
    Info();
    s32 values[9];

    u32 messageIds[10]; // 0x24
    u8 pad4c[0x84];
}; // 0xd0
}

struct UIAnimator {
    void* groups;
    u8 pad04[0xc];
};

struct UIControl {
    virtual void v08();
    virtual void init(); // 0x0c
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x28

    u8 pad04[0x78];
    f32 zIdx;           // 0x7c
    u8 isHidden;        // 0x80
    u8 pad81[0x17];
}; // 0x98

struct LayoutUIControl : UIControl {
    void cropMovie(const char* pane, f32 left, f32 right, f32 top, f32 bottom);
    void setPicturePane(const char* pane, const char* picture);
    void setMessage(u32 messageId, const Text::Info* info);

    UIAnimator animator; // 0x98
    u8 padA8[0x174 - 0xa8];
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
    s32 buttonId; // 0x240
    u8 pad244[0x10];
}; // 0x254

struct Page {
    virtual void v08(); virtual void v0c();
    virtual s32 getReplacement(); // 0x10
    virtual void v14(); virtual void v18();
    virtual void changeSection(s32 id, s32 direction, f32 delay); // 0x1c
    virtual void v20();
    virtual Page* addPageLayer(s32 id, s32 direction); // 0x24
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3c(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4c(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5c();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x60

    s32 pageId;    // 0x04
    s32 state;     // 0x08
    s32 unk0c;     // 0x0c
    s32 direction; // 0x10
    u8 pad14[8];
    u32 stateFrames; // 0x1c
    s32 unk20;     // 0x20
    u8 pad24[0x20];
}; // 0x44

struct MenuPage : Page {
    virtual void selectButton(PushButton* button, s32 player); // 0x64
    virtual s32 getActivePlayerBitfield();                     // 0x68
    virtual s32 getPlayerBitfield();                           // 0x6c
    virtual void* getManipulatorManager();                     // 0x70
    virtual void selectButtonById(s32 id);                     // 0x74
    virtual void setSelection(PushButton* button);             // 0x78

    s32 unk44;
    PushButton** externControls;  // 0x48
    s32 externControlCount;       // 0x4c
    PushButton* curSelection;     // 0x50
    u8 backButton[0x264];         // 0x54
    LayoutUIControl* titleText;   // 0x2b8
    LayoutUIControl* bottomText;  // 0x2bc
    UIControl* animatedControls[20]; // 0x2c0
    s32 animatedControlCount;     // 0x310
    union {
        u8 titleInfo[0xc4];       // 0x314
        s32 titleNumbers[2];
    };
    s32 internControlCount;       // 0x3d8
    bool hasBackButton;           // 0x3dc
    u8 extraControlType;          // 0x3dd
    u8 pad3de[2];
    void* models;                 // 0x3e0
    s32 titleMessageId;           // 0x3e4
    s32 nextPageId;               // 0x3e8
    s32 prevPageId;               // 0x3ec
    s32 confirmedSection;         // 0x3f0
    s32 pendingSection;           // 0x3f4
    s32 controlSources;           // 0x3f8
    u8 confirmHandler[0x14];      // 0x3fc
    u8 movieHandler[0x14];        // 0x410
    s32 unk424;                   // 0x424
    s32 modelCount;               // 0x428
    bool isLeaving;               // 0x42c
    u8 pad42d[3];
    u8 inputManager[0x224];       // 0x430
    s32 nextControlId;            // 0x654
    u8 frontHandler[0x14];        // 0x658
    u8 selectHandler[0x14];       // 0x66c
    u8 deselectHandler[0x14];     // 0x680
    u8 pad694[0x28];
    s32 activePlayerBitfield;     // 0x6bc
    s32 playerBitfield;           // 0x6c0
}; // 0x6c4

struct SectionParams {
    u8 pad00[0x60];
    s32 unk60;       // 0x60
    s32 raceCount;   // 0x64
    u8 pad68[0xc];
    s32 battleVehicles; // 0x74
    u8 pad78[0xb4];
    s32 characters[4]; // 0x12c
    s32 lastVehicle; // 0x13c
    u8 pad140[0xc];
    s32 lastCourse;  // 0x14c
    s32 lastStage;   // 0x150
    u8 pad154[0x34];
    u8 playerMiis[0x248]; // 0x188
    u8 canSendRecord;    // 0x3d0
    u8 pad3d1[3];
    s32 bestLap;         // 0x3d4
    u8 isNewRecord;      // 0x3d8
    u8 pad3d9[0xdb];
    s32 leaderboardSlot; // 0x4b4
};

struct Section {
    s32 id;             // 0x00
    u8 pad04[4];
    Page* pages[0xe0];  // 0x08
    u8 pad388[3];
    u8 isPaused;        // 0x38b
    u8 pad38c[0x74];
    void* movieManager; // 0x400
};

struct SectionMgr {
    Section* curSection;   // 0x00
    u8 pad04[0x30];
    u8 registeredPads[0x5c]; // 0x34
    void* saveManager;     // 0x90
    u8 pad94[4];
    SectionParams* params; // 0x98

    Page* getPage(s32 id) const { return curSection->pages[id]; }
};

struct RacePlayer;
struct RaceManager;
struct License;

namespace System {
struct TimeValue {
    void* vtable;     // 0x00
    u16 minutes;      // 0x04
    u8 seconds;       // 0x06
    u16 milliseconds; // 0x08
    bool isValid;     // 0x0a

    inline TimeValue();
    inline TimeValue(const TimeValue& other);
    u16 getClampedMinutes() const { return minutes > 99 ? 99 : minutes; }
    void operator=(const TimeValue& other) {
        minutes = other.minutes;
        seconds = other.seconds;
        milliseconds = other.milliseconds;
        isValid = other.isValid;
    }
    bool getIsValid() const { return isValid; }
    bool operator<(const TimeValue& other) const {
        if (!isValid) {
            return false;
        }
        if (!other.isValid) {
            return true;
        }
        if (minutes < other.minutes) {
            return true;
        }
        if (minutes == other.minutes) {
            if (seconds < other.seconds) {
                return true;
            }
            if (seconds == other.seconds && milliseconds < other.milliseconds) {
                return true;
            }
        }
        return false;
    }
}; // 0x0c

struct Time : TimeValue {
    Time() {}
    Time(const TimeValue& other) : TimeValue(other) {}
    ~Time() { u8 i; }
    void operator=(const TimeValue& other) { TimeValue::operator=(other); }
}; // 0x0c

struct GhostFile {
    bool isValid;      // 0x00
    u8 pad01[0x67];
    u8 lapTimes[0x3c]; // 0x68
    u8 pada4[0x30];
    void* inputs;      // 0xd4
    u8 padd8[8];

    GhostFile();
    inline ~GhostFile();
    bool hasInputs() const { return isValid && inputs != 0; }
};
}

struct RacePlayer {
    u8 pad00[0x40];
    System::Time* raceTime; // 0x40
};

struct RaceManager {
    u8 pad00[0xc];
    RacePlayer** players; // 0x0c
};

struct RaceConfigPlayer {
    u8 pad00[8];
    u32 vehicle;    // 0x08
    u32 character;  // 0x0c
    u8 pad10[0xe0];
    u32 getVehicle() const { return vehicle; }
    u32 getCharacter() const { return character; }
}; // 0xf0

struct RaceScenario {
    u8 pad00[6];
    u8 localPlayerCount;          // 0x06
    u8 pad07;
    RaceConfigPlayer players[12]; // 0x08
    u32 course;                   // 0xb48
    RaceConfigPlayer& getPlayer(u8 i) { return players[i]; }
    const RaceConfigPlayer& getPlayer2(s32 i) const { return players[i]; }
    u32 getCourse() const { return course; }
};

struct RaceConfig {
    u8 pad00[0x20];
    RaceScenario scenario; // 0x20
    RaceScenario& getScenario() { return scenario; }
    const RaceScenario& getScenario2() const { return scenario; }
    RaceConfigPlayer& getPlayer(u8 i) { return scenario.players[i]; }
};

struct InputDevice {
    u8 pad00[0x14];
    s32 type; // 0x14
};

struct KPadDirector {
    u8 pad00[0xec];
    InputDevice* device; // 0xec
};

struct License {
    u8 data[0x93f0];
};

struct SaveDataManager {
    u8 pad00[0x36];
    s16 currentLicense;  // 0x36
    License licenses[4]; // 0x38

    License* getCurrentLicense() {
        if (currentLicense >= 0) {
            return &licenses[(u8)currentLicense];
        }
        return 0;
    }
};

struct MiiData {
    u32 words[0x13];
}; // 0x4c

struct LeaderboardEntry {
    MiiData mii;       // 0x00
    System::TimeValue time; // 0x4c
    u32 character;     // 0x58
    u32 vehicle;       // 0x5c
    u32 controller;    // 0x60
}; // 0x64

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu; // MenuPage
extern RuntimeTypeInfo typeInfo__Q22UI4Page;
RuntimeTypeInfo typeInfo__Q32UI5Pages16TimeAttackSplits(&typeInfo__Q22UI4Page);
extern void* __vt__Q26System4Time[];
extern void* __vt__Q22UI13CtrlRaceCount[];
extern RaceConfig* spInstance__Q26System10RaceConfig;
extern RaceManager* spInstance__Q26System11RaceManager;
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
extern KPadDirector* spInstance__Q26System12KPadDirector;
MiiData getStoreData__Q26System10MiiManagerFP12RFLStoreDataPC11RFLCreateID(const void*);
void __dt__Q22UI22PageManipulatorManagerFv(void*, s32);
void __ct__Q26System9GhostFileFv(void*);
void __destroy_arr(void*, void (*)(void*, s32), u32, u32);
LayoutUIControl* __ct__Q22UI15LayoutUIControlFv(void*);
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void __dt__Q22UI4PageFv(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void endStateAnimated__Q22UI4PageFlf(Page*, s32, f32);
void playSound__Q22UI4PageFUlUl(Page*, u32, u32);
Page* __ct__Q22UI4PageFv(void*);
void __ct__Q22UI22PageManipulatorManagerFv(void*);
void __construct_array(void*, void (*)(void*), void (*)(void*, s32), u32, u32);
void __ct__Q26System4TimeFv(void*);
void __dt__Q26System4TimeFv(void*, s32);
void updatePlayerBitfield2__Q22UI18ManipulatorManagerFUl(void*, s32);
void PageInputManager_setHandler(void*, s32, void*, s32);
void setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(Page*, void*);
void initControlGroup__Q22UI4PageFl(Page*, s32 count);
u8 getLapCount__Q26System11RaceManagerFv(RaceManager*);
s32 snprintf(char*, u32, const char*, ...);
void getLapSplit__Q26System17RaceManagerPlayerCFUcPQ26System4Time(const RacePlayer*, u8, System::Time*);
s32 getLeaderboardRank__Q26System7LicenseCFRCQ26System4TimeQ26System8CourseId(License*, const System::Time*, u32 course);
u32 getCurrentID__Q22UI10SectionPadCFUl(void*, u32);
u32 getType__Q22UI10SectionPadFUl(u32 flags);
void* getMii__Q22UI8MiiGroupFl(void*, s32);
void insertLeaderboardEntry__Q26System7LicenseFRCQ36System7License16LeaderboardEntryiQ26System8CourseId(License*, const LeaderboardEntry*, s32 slot, u32 course);
LeaderboardEntry* getCourseLeaderboardEntry__Q26System7LicenseFUlQ26System8CourseId(License*, s32 slot, u32 course);
void replaceLeaderboardEntry__Q26System7LicenseFRCQ36System7License16LeaderboardEntryiQ26System8CourseId(License*, const LeaderboardEntry*, s32 slot, u32 course);
void init__Q26System9GhostFileFUc(void*, u8);
void requestSaveGhost__Q22UI14RKSYSRequesterFQ22UI14GhostGroupTypeUcPCQ26System9GhostFile(void*, s32, u8, void*);
void notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(void*);
void getTypeName__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void onActivate__Q22UI4PageFv();
void onDeactivate__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
}

namespace UI {
struct CtrlRaceTime : LayoutUIControl {
    CtrlRaceTime(u8 index, s32 digits);
    virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void show(); // 0x50
    virtual void hide(); // 0x54
    void load(const char* control, u8 player);
    void setTimer(const System::Time& time);
    void enableFlashingAnimation();
    u8 pad174[0x50];
}; // 0x1c4
}
struct TimeAttackSplitsPage;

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
        vtable = table;
        subject = page;
        method = function;
    }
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
    virtual void init(s32 playerFlags, bool isMultiplayer);
    u8 pad04[0x140];
}; // 0x144

struct NewRecordControl : LayoutUIControl {
    virtual void v2c(); virtual void v30(); virtual void v34(); virtual void v38();
    virtual void v3c(); virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4c();
    virtual void load(const char* control, const char* variant, u8 player); // 0x50
    virtual void hide(); // 0x54
    u8 pad174[0x24];
}; // 0x198

struct TimeAttackSplitsPage : Page {
    UI::CtrlRaceTime** times;     // 0x44
    u8 timeCount;                // 0x48
    u8 pad49[3];
    u32 maxFrames;               // 0x4c
    Handler onFront;             // 0x50
    InputManager inputManager;   // 0x64
    System::Time splitTimes[4];  // 0x1a8
    NewRecordControl newRecord;  // 0x1d8
    LayoutUIControl ghostMessage; // 0x370
};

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

static inline Page* getPage(s32 id) {
    return sInstance__Q22UI10SectionMgr->curSection->pages[id];
}

enum TimeKind { TIME_KIND_TOTAL = 4, TIME_KIND_LAP = 5 };

static inline TimeKind getTimeKind(bool isTotal) {
    if (isTotal) {
        return TIME_KIND_TOTAL;
    }
    return TIME_KIND_LAP;
}

enum SectionId {
    SECTION_TIME_ATTACK = 0x1e,
    SECTION_GHOST_RACE = 0x1f,
    SECTION_CHANNEL_GHOST_RACE_1 = 0x30,
    SECTION_CHANNEL_GHOST_RACE_2 = 0x31
};

static inline SectionId getSectionId() {
    return (SectionId)sInstance__Q22UI10SectionMgr->curSection->id;
}
inline System::TimeValue::TimeValue() : vtable(__vt__Q26System4Time) {
    minutes = 0;
    seconds = 0;
    milliseconds = 0;
    isValid = false;
}

inline System::TimeValue::TimeValue(const TimeValue& other) : vtable(__vt__Q26System4Time) {
    *this = other;
}

inline System::GhostFile::~GhostFile() {
    __destroy_arr(lapTimes, __dt__Q26System4TimeFv, sizeof(Time), 5);
}

enum CourseId { COURSE_NONE = 0 };

static inline CourseId getCourse() {
    return (CourseId)static_cast<const RaceConfig*>(spInstance__Q26System10RaceConfig)->scenario.course;
}

extern "C" {

// A page method wrapped for the input manager.
void TimeAttackSplitsPage_onFront(TimeAttackSplitsPage* self);
void TTSplitsPage_triggerAction(BoundHandler* handler, u32 player);
void* TTSplitsPage_destroy(TimeAttackSplitsPage* self, s32 type);
void TTSplitsPage_onInit(TimeAttackSplitsPage* self);
void fn_1_345728(TimeAttackSplitsPage* self);
void TTSplitsPage_beforeEntranceAnimations(TimeAttackSplitsPage* self);
void TTSplitsPage_beforeExitAnimations(TimeAttackSplitsPage* self);
s32 TTSplitsPage_getNextPage();
RuntimeTypeInfo* TTSplitsPage_GetRuntimeTypeInfo();
__declspec(weak) MethodPointer lbl_1_data_27A00 = {0, 0xffffffff, (void*)TimeAttackSplitsPage_onFront};
__declspec(weak) void* lbl_1_data_27A0C[] = {
    0, 0, (void*)TTSplitsPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)TTSplitsPage_getNextPage, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)TTSplitsPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)onActivate__Q22UI4PageFv, (void*)onDeactivate__Q22UI4PageFv, (void*)TTSplitsPage_beforeEntranceAnimations, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)TTSplitsPage_beforeExitAnimations, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)fn_1_345728,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)TTSplitsPage_GetRuntimeTypeInfo,
};
__declspec(weak) void* lbl_1_data_27A70[4] = {0, 0, (void*)TTSplitsPage_triggerAction, 0};

TimeAttackSplitsPage* __ct__Q32UI5Pages8TTSplitsFv(TimeAttackSplitsPage* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_27A0C;
    self->maxFrames = 600;
    self->onFront.bind(lbl_1_data_27A70, self, lbl_1_data_27A00);
    __ct__Q22UI22PageManipulatorManagerFv(&self->inputManager);
    __construct_array(self->splitTimes, __ct__Q26System4TimeFv, __dt__Q26System4TimeFv, sizeof(System::Time), 4);
    NewRecordControl* newRecord = &self->newRecord;
    __ct__Q22UI15LayoutUIControlFv(newRecord);
    *(void**)newRecord = __vt__Q22UI13CtrlRaceCount;
    __ct__Q22UI15LayoutUIControlFv(&self->ghostMessage);
    self->inputManager.init(1, spInstance__Q26System10RaceConfig->scenario.localPlayerCount >= 2);
    updatePlayerBitfield2__Q22UI18ManipulatorManagerFUl(&self->inputManager, 0);
    PageInputManager_setHandler(&self->inputManager, 2, &self->onFront, 0);
    PageInputManager_setHandler(&self->inputManager, 0, &self->onFront, 0);
    PageInputManager_setHandler(&self->inputManager, 1, &self->onFront, 0);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, &self->inputManager);
    sInstance__Q22UI10SectionMgr->params->canSendRecord = 0;
    return self;
}

void TimeAttackSplitsPage_onFront(TimeAttackSplitsPage* self) {
    endStateAnimated__Q22UI4PageFlf(self, -1, 0.0f);
}

void* TTSplitsPage_destroy(TimeAttackSplitsPage* self, s32 type) {
    if (self != 0) {
        void* times = self->times;
        *(void**)self = lbl_1_data_27A0C;
        if (times != 0) {
            ::operator delete[](times);
        }
        __dt__Q22UI15LayoutUIControlFv(&self->ghostMessage, -1);
        NewRecordControl* newRecord = &self->newRecord;
        if (newRecord != 0) {
            if (newRecord != 0) {
                __dt__Q22UI15LayoutUIControlFv(newRecord, 0);
            }
        }
        __destroy_arr(self->splitTimes, __dt__Q26System4TimeFv, sizeof(System::Time), 4);
        __dt__Q22UI22PageManipulatorManagerFv(&self->inputManager, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (type > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

void TTSplitsPage_onInit(TimeAttackSplitsPage* self) {
    self->timeCount = getLapCount__Q26System11RaceManagerFv(spInstance__Q26System11RaceManager) + 1;
    initControlGroup__Q22UI4PageFl(self, self->timeCount + 2);
    self->times = (UI::CtrlRaceTime**)::operator new[](self->timeCount * sizeof(UI::CtrlRaceTime*));
    for (u8 i = 0; i < self->timeCount; i++) {
        self->times[i] = new UI::CtrlRaceTime(i, getTimeKind(i == 0));
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, i, self->times[i], 0);
        if (i == 0) {
            self->times[i]->load("CtrlRaceTime_1", 0);
        } else {
            char name[0x20];
            snprintf(name, sizeof(name), "CtrlRaceTimeLap%d", i);
            self->times[i]->load(name, 0);
        }
    }
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->timeCount, &self->newRecord, 0);
    self->newRecord.load("newrecord", "NewRecord", 0);
    self->newRecord.setMessage(0x4bb, 0);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->timeCount + 1, &self->ghostMessage, 0);
    UI::ControlLoader loader(&self->ghostMessage);
    loader.load("game_image", "GhostMessage", "GhostMessage", 0);
    self->ghostMessage.setMessage(0x45c, 0);
}

void fn_1_345728(TimeAttackSplitsPage* self) {
    if (sInstance__Q22UI10SectionMgr->curSection->isPaused) {
        self->maxFrames++;
    }
    if (self->state == 4 && self->maxFrames == self->stateFrames) {
        endStateAnimated__Q22UI4PageFlf(self, -1, 0.0f);
    }
}

void TTSplitsPage_beforeEntranceAnimations(TimeAttackSplitsPage* self) {
    sInstance__Q22UI10SectionMgr->params->canSendRecord = 0;
    sInstance__Q22UI10SectionMgr->params->isNewRecord = 0;
    sInstance__Q22UI10SectionMgr->params->bestLap = -1;
    for (u8 i = 0; i < self->timeCount; i++) {
        if (i == 0) {
            self->splitTimes[i] = *spInstance__Q26System11RaceManager->players[0]->raceTime;
        } else {
            getLapSplit__Q26System17RaceManagerPlayerCFUcPQ26System4Time(spInstance__Q26System11RaceManager->players[0], i, &self->splitTimes[i]);
        }
        self->times[i]->setTimer(self->splitTimes[i]);
        self->times[i]->show();
    }

    License* license = spInstance__Q26System15SaveDataManager->getCurrentLicense();
    s32 slot = getLeaderboardRank__Q26System7LicenseCFRCQ26System4TimeQ26System8CourseId(license, &self->splitTimes[0], spInstance__Q26System10RaceConfig->scenario.course);
    sInstance__Q22UI10SectionMgr->params->leaderboardSlot = slot;
    if (slot != -1) {
        LeaderboardEntry entry;
        entry.time = self->splitTimes[0];
        entry.character = spInstance__Q26System10RaceConfig->getPlayer(0).character;
        entry.vehicle = spInstance__Q26System10RaceConfig->getPlayer(0).vehicle;
        entry.controller = getType__Q22UI10SectionPadFUl(getCurrentID__Q22UI10SectionPadCFUl(sInstance__Q22UI10SectionMgr->registeredPads, 0));
        const MiiData& mii = getStoreData__Q26System10MiiManagerFP12RFLStoreDataPC11RFLCreateID((u8*)getMii__Q22UI8MiiGroupFl(sInstance__Q22UI10SectionMgr->params->playerMiis, 0) + 0x94);
        entry.mii = mii;
        insertLeaderboardEntry__Q26System7LicenseFRCQ36System7License16LeaderboardEntryiQ26System8CourseId(license, &entry, slot, spInstance__Q26System10RaceConfig->scenario.course);
    }

    if (slot == 0) {
        self->newRecord.hide();
        self->newRecord.isHidden = 0;
        sInstance__Q22UI10SectionMgr->params->isNewRecord = 1;
        bool canSend = false;
        if (spInstance__Q26System12KPadDirector->device->type != 3 && (u8)self->splitTimes[0].getClampedMinutes() < 6) {
            canSend = true;
        }
        sInstance__Q22UI10SectionMgr->params->canSendRecord = canSend;
        self->times[0]->enableFlashingAnimation();
        playSound__Q22UI4PageFUlUl(self, 0xdd, -1);
    } else {
        self->newRecord.isHidden = 1;
        sInstance__Q22UI10SectionMgr->params->isNewRecord = 0;
        sInstance__Q22UI10SectionMgr->params->canSendRecord = 0;
    }

    System::Time best(self->splitTimes[1]);
    s32 bestLap = 1;
    for (s32 i = 2; i < self->timeCount; i++) {
        if (self->splitTimes[i] < best) {
            best = self->splitTimes[i];
            bestLap = i;
        }
    }

    LeaderboardEntry* record = getCourseLeaderboardEntry__Q26System7LicenseFUlQ26System8CourseId(license, 5, spInstance__Q26System10RaceConfig->scenario.course);
    if (record == 0 || !record->time.getIsValid() || !record->time.getIsValid() || (record->time.getIsValid() && best < record->time)) {
        LeaderboardEntry entry;
        entry.time = self->splitTimes[bestLap];
        entry.character = spInstance__Q26System10RaceConfig->getPlayer(0).character;
        entry.vehicle = spInstance__Q26System10RaceConfig->getPlayer(0).vehicle;
        entry.controller = getType__Q22UI10SectionPadFUl(getCurrentID__Q22UI10SectionPadCFUl(sInstance__Q22UI10SectionMgr->registeredPads, 0));
        replaceLeaderboardEntry__Q26System7LicenseFRCQ36System7License16LeaderboardEntryiQ26System8CourseId(license, &entry, 5, spInstance__Q26System10RaceConfig->scenario.course);
        sInstance__Q22UI10SectionMgr->params->bestLap = bestLap;
        self->times[bestLap]->enableFlashingAnimation();
    } else {
        sInstance__Q22UI10SectionMgr->params->bestLap = -1;
    }

    if (sInstance__Q22UI10SectionMgr->params->canSendRecord) {
        System::GhostFile ghost;
        init__Q26System9GhostFileFUc(&ghost, 0);
        if (ghost.hasInputs()) {
            void* saveManager;
            CourseId course = getCourse();
            saveManager = sInstance__Q22UI10SectionMgr->saveManager;
            requestSaveGhost__Q22UI14RKSYSRequesterFQ22UI14GhostGroupTypeUcPCQ26System9GhostFile(saveManager, 0, course, &ghost);
            self->ghostMessage.setMessage(0x45b, 0);
        }
    }
    notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveManager);
}

void TTSplitsPage_beforeExitAnimations(TimeAttackSplitsPage* self) {
    for (s32 i = 0; i < self->timeCount; i++) {
        self->times[i]->hide();
    }
}

s32 TTSplitsPage_getNextPage() {
    switch (getSectionId()) {
    case SECTION_CHANNEL_GHOST_RACE_1:
    case SECTION_CHANNEL_GHOST_RACE_2:
    case SECTION_GHOST_RACE:
        return 0x2e;
    case SECTION_TIME_ATTACK:
        return 0x2f;
    }
    return -1;
}

RuntimeTypeInfo* TTSplitsPage_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages16TimeAttackSplits;
}

void TTSplitsPage_triggerAction(BoundHandler* handler, u32 player) {
    (handler->subject->*(handler->function))(player);
}

}
