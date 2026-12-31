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

// Downloading ghosts from the Mario Kart Channel, and the pages that show and erase the downloaded ones.
// Class layouts adapted from Pulsar (MIT)
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

struct TextInfo {
    s32 numbers[2];
    u8 pad08[0xbc];
    inline TextInfo();
};

struct Page {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18();
    virtual void changeSection(s32 sectionId, s32 animationDirection, f32 delay); // 0x1c
    virtual void v20();
    virtual Page* addPageLayer(s32 pageId, s32 animationDirection); // 0x24
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x60
    virtual void reset();                                      // 0x64
    virtual void setMessage(s32 messageId, const TextInfo* info); // 0x68

    s32 id;
    s32 pageState; // 0x08
    u8 pad0C[0x38];
};

struct ManipulatorManager {
    virtual void v08();
    virtual void v0C();
    virtual void init(s32 playerFlags, bool isDistanceIgnored); // 0x10
};

// a pointer to a member function, as the compiler stores it
struct MemberFunction {
    s32 thisOffset;
    s32 vtableOffset;
    void* function;
};

struct Handler {
    void* vtable;
    void* owner;
    MemberFunction method;
    inline void set(void* handlerVtable, void* page, MemberFunction function);
};

namespace System {
struct Time {
#pragma warn_unusedvar off
    virtual ~Time() { u8 unused; }
#pragma warn_unusedvar on
    virtual void notHere(); // keeps the function table out of this file, it belongs to another one
    u16 minutes;      // 0x04
    u8 seconds;       // 0x06
    u16 milliseconds; // 0x08
    bool isValid;     // 0x0a

    Time() : minutes(0), seconds(0), milliseconds(0), isValid(false) {}
    Time& operator=(const Time& other) {
        minutes = other.minutes;
        seconds = other.seconds;
        milliseconds = other.milliseconds;
        isValid = other.isValid;
        return *this;
    }
    bool getIsValid() const { return isValid; }
    bool operator<(const Time& other) const {
        if (!isValid) return false;
        if (!other.isValid) return true;
        if (minutes < other.minutes) return true;
        if (minutes == other.minutes) {
            if (seconds < other.seconds) return true;
            if (seconds == other.seconds) {
                if (milliseconds < other.milliseconds) return true;
            }
        }
        return false;
    }
};

struct RawGhostFile {
    u8 data[0x2800];
};
}
using System::Time;
using System::RawGhostFile;

struct MiiData {
    u32 data[19];
};

namespace System {
struct GhostFile {
    GhostFile(const RawGhostFile& raw);
    ~GhostFile() {}

    u8 pad00[0x18];
    MiiData mii;      // 0x18
    u8 pad64[4];
    Time lapTimes[5]; // 0x68
    Time raceTime;    // 0xa4
    s32 vehicle;      // 0xb0
    s32 character;    // 0xb4
    s32 courseId;     // 0xb8
    s32 controller;   // 0xbc
    u8 padC0[4];
    s32 type;         // 0xc4, a friend's ghost from 7 on
    u8 padC8[0x10];
};
}
using System::GhostFile;

namespace System {
struct License {
    struct LeaderboardEntry {
        MiiData mii;
        Time time;      // 0x4c
        s32 vehicle;    // 0x58
        s32 character;  // 0x5c
        s32 controller; // 0x60
    };

    u8 pad0000[0x92a8];
    u32 downloadedGhostCount; // 0x92a8
    u8 pad92AC[0x144];

    void addDownloadedGhost() {
        if (downloadedGhostCount < 99999) downloadedGhostCount++;
    }
};
}
using System::License;
typedef License::LeaderboardEntry LeaderboardEntry;

struct GhostList {
    u8 pad00[0x260];
    s32 count; // 0x260
};

// loads, saves and erases ghosts
struct GhostManagerPage : Page {
    u8 pad44[0x50];
    s32 request;     // 0x94, 0 when idle
    u8 pad98[8];
    GhostList ghosts; // 0xa0
};

struct MessagePage : Page {
    u8 pad44[0x144];
    Handler* onClose; // 0x188
    u8 pad18C[0x478];
    s32 unk604;       // 0x604
};

// downloads new ghosts before the list is shown
struct DownloadedGhostManager : Page {
    u8 manipulatorManager[0x10]; // 0x44
    s32 state;                   // 0x54
    s32 nextPage;                // 0x58
    Handler onMessageClose;      // 0x5c
    bool hasNewGhost;            // 0x70
    u8 pad71[3];
    RawGhostFile ghost;          // 0x74
    u8 isFull;                   // 0x2874
    u8 isLicenseFull[4];         // 0x2875
    s32 downloadedCount;         // 0x287c
};

struct DownloadedGhostSelect : Page {
    u8 title[0x174];               // 0x44
    u8 ghostInfo[2][0x24c];        // 0x1b8
    u8 arrows[0x538];              // 0x650
    u8 pageNumber[0x174];          // 0xb88
    u8 startButton[0x254];         // 0xcfc
    u8 watchButton[0x254];         // 0xf50
    u8 eraseButton[0x254];         // 0x11a4
    u8 backButton[0x264];          // 0x13f8
    u8 manipulatorManager[0x224];  // 0x165c
    void* shownInfo;               // 0x1880
    void* hiddenInfo;              // 0x1884
    Handler onRight;               // 0x1888
    Handler onLeft;                // 0x189c
    Handler onStart;               // 0x18b0
    Handler onWatch;               // 0x18c4
    Handler onErase;               // 0x18d8
    Handler onBackButton;          // 0x18ec
    Handler onBack;                // 0x1900
    GhostList* ghosts;             // 0x1914
    s32 current;                   // 0x1918
    s32 nextPage;                  // 0x191c
    s32 state;                     // 0x1920
};

struct DownloadedGhostErase : Page {
    Handler onYes;                // 0x44
    Handler onNo;                 // 0x58
    u8 manipulatorManager[0x224]; // 0x6c
    u8 messageWindow[0x174];      // 0x290
    u8 blackBack[0x174];          // 0x404
    u8 ghostInfo[0x24c];          // 0x578
    u8 yesButton[0x254];          // 0x7c4
    u8 noButton[0x254];           // 0xa18
    s32 choice;                   // 0xc6c
};

struct Section {
    s32 id;
    u8 pad004[0x138];
    Page* messagePopup; // 0x13c
    u8 pad140[4];
    Page* waitPage; // 0x144
    u8 pad148[4];
    Page* messagePage; // 0x14c
    u8 pad150[0x154];
    Page* ghostManagerPage; // 0x2a4
    u8 pad2A8[0x2c];
    Page* downloadedGhostManager; // 0x2d4
    u8 pad2D8[4];
    Page* downloadedGhostErase; // 0x2dc
    u8 pad2E0[0x124];
    void* friendList; // 0x404
};

struct SaveFlags {
    u8 pad00[0x4c0];
    u8 isGhostListFull[4]; // 0x4c0, for each license
};

struct SectionMgr {
    Section* section;
    u8 pad04[0x8c];
    void* saveGhostManager; // 0x90
    u8 pad94[4];
    SaveFlags* flags; // 0x98
};

struct SaveDataManager {
    u8 pad00[0x36];
    short currentLicense; // 0x36
    License licenses[4];  // 0x38

    License* getLicense(u8 index) { return &licenses[index]; }
    License* getCurrentLicense() { return currentLicense >= 0 ? getLicense(currentLicense) : 0; }
};

struct RaceConfigPlayer {
    u8 pad00[0x10];
    s32 type; // 0x10
    u8 pad14[0xdc];
    void setPlayerType(s32 value) { type = value; }
};

struct RaceConfig {
    u8 pad0000[0xc18];
    RaceConfigPlayer players[12]; // 0xc18
    u8 pad1758[4];
    s32 engineClass; // 0x175c
    s32 gameMode;    // 0x1760
    s32 cameraMode;  // 0x1764
    u8 pad1768[0x18];
    u32 modeFlags; // 0x1780

    RaceConfigPlayer& getMenuPlayer(u8 index) { return players[index]; }
};

namespace UI {
class LayoutUIControl;
class ControlLoader {
public:
    ControlLoader(LayoutUIControl* control);
    ~ControlLoader();
    void load(const char* folder, const char* layout, const char* variant, const char** animations);

private:
    u8 mData[0x28];
};
}

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
extern RaceConfig* spInstance__Q26System10RaceConfig;
extern void* ptr_Nwc24Manager__6System;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages10AutoEnding; // type info of the wait page
extern RuntimeTypeInfo typeInfo__Q22UI4Page;
RuntimeTypeInfo lbl_1_bss_44C8(&typeInfo__Q22UI4Page); // type info of DownloadedGhostManager
RuntimeTypeInfo lbl_1_bss_44CC(&typeInfo__Q22UI4Page); // type info of DownloadedGhostSelect
RuntimeTypeInfo lbl_1_bss_44D0(&typeInfo__Q22UI4Page); // type info of DownloadedGhostErase
extern RuntimeTypeInfo typeInfo__Q32UI5Pages12GhostManager; // type info of GhostManagerPage
extern RuntimeTypeInfo typeInfo__Q32UI5Pages21MessageBoxTransparent; // type info of the message popup
extern RuntimeTypeInfo typeInfo__Q32UI5Pages10MessageBox; // type info of MessagePage
extern void* __vt__Q22UI21CtrlMenuPageTitleText[];       // vtable of the page title
extern void* __vt__Q22UI18CtrlMenuBackButton[];       // vtable of the back button

void* __ct__Q22UI4PageFv(void*);
void __dt__Q22UI4PageFv(void*, int);
void __dl__FPv(void*);
void setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(void*, void*);
void initControlGroup__Q22UI4PageFl(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void setTransitionSound__Q22UI4PageFUlUl(void*, u32, u32);
void endState__Q22UI4PageFv(void*);
void endExitState__Q22UI4PageFv(void*);
void endStateAnimated__Q22UI4PageFlf(void*, s32, f32);
void __ct__Q22UI18ManipulatorManagerFv(void*);
void __dt__Q22UI18ManipulatorManagerFv(void*, int);
void __ct__Q22UI26ControlsManipulatorManagerFv(void*);
void __dt__Q22UI26ControlsManipulatorManagerFv(void*, int);
void setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(void*, s32);

void __ct__Q22UI15LayoutUIControlFv(void*);
void __dt__Q22UI15LayoutUIControlFv(void*, int);
void __ct__Q22UI10PushButtonFv(void*);
void __dt__Q22UI10PushButtonFv(void*, int);
void load__Q22UI10PushButtonFPCcPCcPCcUlbb(void*, const char*, const char*, const char*, u32, s32, s32);
void PushButton_setFrontHandler(void*, void*, s32);
void selectInitial__Q22UI10PushButtonFUl(void*, s32);
f32 getAnimationFrameSize__Q22UI10PushButtonCFv(void*);
void __ct__Q22UI18SheetSelectControlFv(void*);
void __dt__Q22UI18SheetSelectControlFv(void*, int);
void load__Q22UI18SheetSelectControlFPCcPCcPCcPCcPCcUlbb(void*, const char*, const char*, const char*, const char*, const char*, s32, s32, s32);
void SheetSelectControl_setRightHandler(void*, void*);
void SheetSelectControl_setLeftHandler(void*, void*);
void setArrowsEnabled__Q22UI18SheetSelectControlFbb(void*, s32, s32);
void load__Q22UI21CtrlMenuPageTitleTextFl(void*, s32);
void setMessage__Q22UI21CtrlMenuPageTitleTextFlPCQ32UI4Text4Info(void*, s32, const TextInfo*);
void setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(void*, u32, const TextInfo*);
void __ct__Q32UI4Text4InfoFv(TextInfo*);
void __ct__Q22UI26BlackBackControlForMessageFv(void*); // message window: constructor
void __dt__Q22UI26BlackBackControlForMessageFv(void*, int);
void load__Q22UI26BlackBackControlForMessageFPCcPCcPCc(void*, const char*, const char*, const char*);
void requestEnd__Q32UI5Pages10ActionLessFv(void*); // closes the wait page
void setTitleText__Q32UI5Pages10AutoEndingFUlPCQ32UI4Text4Info(void*, s32, const TextInfo*);  // wait page: title
void setTitleText__Q32UI5Pages10MessageBoxFUlPCQ32UI4Text4Info(void*, s32, const TextInfo*);  // message page: title
void createFriendList__Q22UI7SectionFv(void*);
void showMemoryError__Q22UI14RKSYSRequesterFv(void*);
void notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(void*);
void reset__Q26System12RawGhostFileFv(void*);
void clear__Q26System10RaceConfigFv(void*);
void setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(void*, s32, u32);
void requestSceneChange__Q22UI10SectionMgrFlUl(void*, s32, u32);

void __ct__Q22UI16GhostInfoControlFv(void*);
void __dt__Q22UI16GhostInfoControlFv(void*, int);
void load__Q22UI16GhostInfoControlFPCc(void*, const char*);
void updateInfo__Q22UI16GhostInfoControlFRCQ26System9GhostFileb(void*, GhostFile*, bool);        // shows a ghost
void slideIn__Q22UI16GhostInfoControlFRCQ26System9GhostFilebb(void*, GhostFile*, bool, s32);   // shows a ghost and slides in
void slideOut__Q22UI16GhostInfoControlFb(void*, s32);                     // slides out
void playDelete__Q22UI16GhostInfoControlFv(void*);                          // disappears after erasing
void show__Q22UI16GhostInfoControlFv(void*);
void hide__Q22UI16GhostInfoControlFv(void*);
s32 isShown__Q22UI16GhostInfoControlCFv(void*);
s32 isHidden__Q22UI16GhostInfoControlCFv(void*);

void fillWithDownloadedGhosts__Q22UI9GhostListFv(GhostList*); // updates the list
s32 hasNewGhost__Q22UI9GhostListCFv(GhostList*);
void setSectionParamsGhostValues__Q22UI9GhostListCFl(GhostList*, s32); // selects a ghost
void eraseEntry__Q22UI9GhostListFl(GhostList*, s32); // erases a ghost
GhostFile* getGhostData__Q22UI9GhostListCFl(GhostList*, s32);
bool isNew__Q22UI9GhostListCFl(GhostList*, s32);
s32 areDownloadSlotsFull__Q32UI5Pages12GhostManagerCFv(void*);
void prepareReplayState__Q32UI5Pages12GhostManagerFv(void*);
void setRawGhost__Q32UI5Pages12GhostManagerFRQ26System12RawGhostFileb(void*, RawGhostFile*, s32); // saves a downloaded ghost

s32 ServerMgr_getServerState(void*);
s32 ServerMgr_getState(void*);
s32 fn_1_158C00(void*);
s32 ServerMgr_getError(void*);
s32 fn_1_15E490(void*, bool*, RawGhostFile*); // starts downloading a ghost
s32 fn_1_15E6CC(void*, u8*);

void* getFriend__Q22UI10FriendListCFUl(void*, s32);                  // the friend in a slot of the friend list
void getCourseTime__Q26System6FriendCFPQ36System7License16LeaderboardEntryQ26System8CourseId(void*, LeaderboardEntry*, s32); // reads a friend's best time
void setCourseTime__Q26System6FriendFRCQ36System7License16LeaderboardEntryQ26System8CourseId(void*, LeaderboardEntry*, s32); // stores a friend's best time
void saveToRKSYS__Q22UI10FriendListFv(void*);
s32 getCupForCourseId(s32);
bool IsCupUnlocked(s32, s32, s32, s32); // is a cup unlocked

void fn_1_B6474(DownloadedGhostManager*); void fn_1_B6694(DownloadedGhostManager*);
void fn_1_B6854(DownloadedGhostManager*);
void fn_1_B7470(DownloadedGhostSelect*); void fn_1_B7554(DownloadedGhostSelect*); void fn_1_B7634(DownloadedGhostSelect*, void*);
void fn_1_B7800(DownloadedGhostSelect*, void*); void fn_1_B7B58(DownloadedGhostSelect*); void fn_1_B7C54(DownloadedGhostSelect*, void*);
void fn_1_B7CEC(DownloadedGhostSelect*);
void fn_1_B8438(DownloadedGhostErase*, void*); void fn_1_B847C(DownloadedGhostErase*, void*);

extern void* lbl_1_data_549C[]; // vtable of DownloadedGhostManager
extern void* lbl_1_data_53F0[]; // vtable of DownloadedGhostSelect
extern void* lbl_1_data_5380[]; // vtable of DownloadedGhostErase
extern void* lbl_1_data_5500[]; // vtables of the handlers
extern void* lbl_1_data_5484[];
extern void* lbl_1_data_546C[];
extern void* lbl_1_data_5454[];
extern void* lbl_1_data_53E4[];
}

inline TextInfo::TextInfo() { __ct__Q32UI4Text4InfoFv(this); }

inline void Handler::set(void* handlerVtable, void* page, MemberFunction function) {
    vtable = handlerVtable;
    owner = page;
    method = function;
}

// The same cast exists written out once and split in two. The original used both.
inline Page* castPage(Page* page, const RuntimeTypeInfo* info) {
    if (page == 0) return 0;
    const RuntimeTypeInfo* type = info;
    if (page && page->getRuntimeTypeInfo()->IsDerivedFrom(type)) return page;
    return 0;
}

template <class T, const RuntimeTypeInfo* Type>
inline T* derivedCast(Page* page) {
    const RuntimeTypeInfo* type = Type;
    if (page && page->getRuntimeTypeInfo()->IsDerivedFrom(type)) return (T*)page;
    return 0;
}

template <class T, const RuntimeTypeInfo* Type>
inline T* dynamicCast(Page* page) {
    if (page == 0) return 0;
    return derivedCast<T, Type>(page);
}

#define SECTION (sInstance__Q22UI10SectionMgr->section)

static inline void swapPointers(void*& a, void*& b) {
    void* old = a;
    a = b;
    b = old;
}

inline bool isCourseUnlocked(const GhostFile& file) {
    s32 cup = getCupForCourseId(file.courseId);
    return IsCupUnlocked(cup, 0, 0, 0) || IsCupUnlocked(cup, 1, 0, 0) || IsCupUnlocked(cup, 2, 0, 0) || IsCupUnlocked(cup, 2, 1, 0);
}

inline void showCourseLocked(Page* self) {
    Page* popup = castPage(SECTION->messagePopup, &typeInfo__Q32UI5Pages21MessageBoxTransparent);
    popup->reset();
    popup->setMessage(0x157f, 0);
    self->addPageLayer(0x4d, 0);
}

inline void prepareReplay() {
    Page* page = castPage(SECTION->ghostManagerPage, &typeInfo__Q32UI5Pages12GhostManager);
    prepareReplayState__Q32UI5Pages12GhostManagerFv(page);
    for (s32 i = 1; i < 12; i++) spInstance__Q26System10RaceConfig->getMenuPlayer(i).setPlayerType(5);
    spInstance__Q26System10RaceConfig->engineClass = 2;
    spInstance__Q26System10RaceConfig->modeFlags &= ~1;
    spInstance__Q26System10RaceConfig->cameraMode = 0;
    spInstance__Q26System10RaceConfig->gameMode = 2;
    spInstance__Q26System10RaceConfig->modeFlags &= ~2;
}

inline void finish(DownloadedGhostManager* self) {
    self->nextPage = 0xb4;
    endStateAnimated__Q22UI4PageFlf(self, -1, 0.0f);
}

static MemberFunction lbl_1_data_52E0 = { 0, -1, (void*)fn_1_B6854 }; // closes the message

extern "C" {

/* __ct__Q32UI5Pages22DownloadedGhostManagerFv */
DownloadedGhostManager* __ct__Q32UI5Pages22DownloadedGhostManagerFv(DownloadedGhostManager* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_549C;
    __ct__Q22UI18ManipulatorManagerFv(self->manipulatorManager);
    self->onMessageClose.set(lbl_1_data_5500, self, lbl_1_data_52E0);
    reset__Q26System12RawGhostFileFv(&self->ghost);
    return self;
}

/* fn_1_B5480 */
DownloadedGhostManager* fn_1_B5480(DownloadedGhostManager* self, int flags) {
    if (self != 0) {
        __dt__Q22UI18ManipulatorManagerFv(self->manipulatorManager, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (flags > 0) __dl__FPv(self);
    }
    return self;
}

/* fn_1_B54E8 */
void fn_1_B54E8(DownloadedGhostManager* self) {
    ((ManipulatorManager*)self->manipulatorManager)->init(0, 0);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, self->manipulatorManager);
    initControlGroup__Q22UI4PageFl(self, 0);
    createFriendList__Q22UI7SectionFv(SECTION);
    setTransitionSound__Q22UI4PageFUlUl(self, 0, 0);
}

/* fn_1_B5564 */
void fn_1_B5564(DownloadedGhostManager* self) {
    self->isFull = sInstance__Q22UI10SectionMgr->flags->isGhostListFull[spInstance__Q26System15SaveDataManager->currentLicense];
    self->downloadedCount = 0;
    GhostManagerPage* manager = dynamicCast<GhostManagerPage, &typeInfo__Q32UI5Pages12GhostManager>(SECTION->ghostManagerPage);
    self->nextPage = 0xb4;
    if (manager->request != 0) {
        self->state = 0;
        Page* page = castPage(SECTION->waitPage, &typeInfo__Q32UI5Pages10AutoEnding);
        page->reset();
        setTitleText__Q32UI5Pages10AutoEndingFUlPCQ32UI4Text4Info(page, 0x1391, 0);
        page->setMessage(0x157c, 0);
        self->addPageLayer(0x4f, 0);
    }
}

/* Page_endExitState_805C5AD8 */
void Page_endExitState_805C5AD8(DownloadedGhostManager* self) { endState__Q22UI4PageFv(self); }

/* fn_1_B5728 */
void fn_1_B5728(DownloadedGhostManager* self) { endExitState__Q22UI4PageFv(self); }

/* fn_1_B572C */
void fn_1_B572C(DownloadedGhostManager* self) {
    if (self->pageState != 4) return;
    switch (self->state) {
        case 0: {
            GhostManagerPage* manager = dynamicCast<GhostManagerPage, &typeInfo__Q32UI5Pages12GhostManager>(SECTION->ghostManagerPage);
            if (manager->request == 0) fn_1_B6474(self);
            break;
        }
        case 1:
            if (ServerMgr_getServerState(ptr_Nwc24Manager__6System) == 1) break;
            if (ServerMgr_getState(ptr_Nwc24Manager__6System) == 1) {
                if (self->hasNewGhost) {
                    GhostFile file(self->ghost);
                    Page* manager = castPage(SECTION->ghostManagerPage, &typeInfo__Q32UI5Pages12GhostManager);
                    setRawGhost__Q32UI5Pages12GhostManagerFRQ26System12RawGhostFileb(manager, &self->ghost, 1);
                    self->state = 2;

                    void* friendData = getFriend__Q22UI10FriendListCFUl(SECTION->friendList, file.type - 7);
                    LeaderboardEntry best;
                    getCourseTime__Q26System6FriendCFPQ36System7License16LeaderboardEntryQ26System8CourseId(friendData, &best, file.courseId);
                    if (!best.time.getIsValid() || file.raceTime < best.time) {
                        LeaderboardEntry entry;
                        entry.mii = file.mii;
                        entry.time = file.raceTime;
                        entry.vehicle = file.vehicle;
                        entry.character = file.character;
                        entry.controller = file.controller;
                        setCourseTime__Q26System6FriendFRCQ36System7License16LeaderboardEntryQ26System8CourseId(friendData, &entry, file.courseId);
                        saveToRKSYS__Q22UI10FriendListFv(SECTION->friendList);
                    }
                    self->downloadedCount++;
                    spInstance__Q26System15SaveDataManager->getCurrentLicense()->addDownloadedGhost();
                    notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager);
                } else if (fn_1_15E6CC(ptr_Nwc24Manager__6System, self->isLicenseFull)) {
                    self->state = 3;
                } else {
                    Page* waitPage = castPage(SECTION->waitPage, &typeInfo__Q32UI5Pages10AutoEnding);
                    requestEnd__Q32UI5Pages10ActionLessFv(waitPage);
                    self->state = 4;
                }
            } else {
                Page* waitPage = castPage(SECTION->waitPage, &typeInfo__Q32UI5Pages10AutoEnding);
                requestEnd__Q32UI5Pages10ActionLessFv(waitPage);
                self->state = 4;
            }
            break;
        case 2: {
            GhostManagerPage* manager = (GhostManagerPage*)castPage(SECTION->ghostManagerPage, &typeInfo__Q32UI5Pages12GhostManager);
            if (manager->request == 0) fn_1_B6474(self);
            break;
        }
        case 3:
            if (ServerMgr_getServerState(ptr_Nwc24Manager__6System) == 1) break;
            if (ServerMgr_getState(ptr_Nwc24Manager__6System) == 1) {
                s32 license = spInstance__Q26System15SaveDataManager->currentLicense;
                sInstance__Q22UI10SectionMgr->flags->isGhostListFull[license] = self->isLicenseFull[license];
            }
            if (ServerMgr_getState(ptr_Nwc24Manager__6System) == 7) showMemoryError__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager);
            {
                Page* waitPage = castPage(SECTION->waitPage, &typeInfo__Q32UI5Pages10AutoEnding);
                requestEnd__Q32UI5Pages10ActionLessFv(waitPage);
                self->state = 4;
            }
            break;
    }
}

/* fn_1_B5DA4 */
void fn_1_B5DA4(DownloadedGhostManager* self) {
    GhostManagerPage* manager = dynamicCast<GhostManagerPage, &typeInfo__Q32UI5Pages12GhostManager>(SECTION->ghostManagerPage);
    switch (self->state) {
        case 4:
            fillWithDownloadedGhosts__Q22UI9GhostListFv(&manager->ghosts);
            if (self->isFull == 1 && !hasNewGhost__Q22UI9GhostListCFv(&manager->ghosts) && !areDownloadSlotsFull__Q32UI5Pages12GhostManagerCFv(manager) && self->downloadedCount < 10) {
                fn_1_B6694(self);
                self->state = 5;
            } else if (hasNewGhost__Q22UI9GhostListCFv(&manager->ghosts)) {
                MessagePage* page = (MessagePage*)castPage(SECTION->messagePage, &typeInfo__Q32UI5Pages10MessageBox);
                page->reset();
                setTitleText__Q32UI5Pages10MessageBoxFUlPCQ32UI4Text4Info(page, 0x1391, 0);
                page->setMessage(0x157d, 0);
                page->unk604 = -1;
                self->addPageLayer(0x51, 0);
                self->state = 6;
            } else if (areDownloadSlotsFull__Q32UI5Pages12GhostManagerCFv(manager)) {
                MessagePage* page = (MessagePage*)castPage(SECTION->messagePage, &typeInfo__Q32UI5Pages10MessageBox);
                page->reset();
                setTitleText__Q32UI5Pages10MessageBoxFUlPCQ32UI4Text4Info(page, 0x1391, 0);
                page->setMessage(0x157e, 0);
                page->unk604 = -1;
                self->addPageLayer(0x51, 0);
                self->state = 7;
            } else if (manager->ghosts.count > 0) {
                finish(self);
            } else {
                MessagePage* page = (MessagePage*)castPage(SECTION->messagePage, &typeInfo__Q32UI5Pages10MessageBox);
                page->reset();
                setTitleText__Q32UI5Pages10MessageBoxFUlPCQ32UI4Text4Info(page, 0x1391, 0);
                page->setMessage(0x17d6, 0);
                page->unk604 = -1;
                page->onClose = &self->onMessageClose;
                self->addPageLayer(0x51, 0);
                self->state = 8;
            }
            break;
        case 5:
            if (manager->ghosts.count > 0) {
                finish(self);
            } else {
                MessagePage* page = (MessagePage*)castPage(SECTION->messagePage, &typeInfo__Q32UI5Pages10MessageBox);
                page->reset();
                setTitleText__Q32UI5Pages10MessageBoxFUlPCQ32UI4Text4Info(page, 0x1391, 0);
                page->setMessage(0x17d6, 0);
                page->unk604 = -1;
                page->onClose = &self->onMessageClose;
                self->addPageLayer(0x51, 0);
                self->state = 8;
            }
            break;
        case 6:
            if (areDownloadSlotsFull__Q32UI5Pages12GhostManagerCFv(manager)) {
                MessagePage* page = (MessagePage*)castPage(SECTION->messagePage, &typeInfo__Q32UI5Pages10MessageBox);
                page->reset();
                setTitleText__Q32UI5Pages10MessageBoxFUlPCQ32UI4Text4Info(page, 0x1391, 0);
                page->setMessage(0x157e, 0);
                page->unk604 = -1;
                self->addPageLayer(0x51, 0);
                self->state = 7;
            } else {
                finish(self);
            }
            break;
        case 7:
            finish(self);
            break;
        case 8:
            self->nextPage = -1;
            endStateAnimated__Q22UI4PageFlf(self, -1, 0.0f);
            break;
    }
}

/* fn_1_B643C */
s32 fn_1_B643C(DownloadedGhostManager* self) {
    switch (self->state) {
        case 0: case 1: case 2: case 3: case 4:
            return 3;
        case 5: case 6: case 7: case 8:
            return 0;
        default:
            return 3;
    }
}

/* fn_1_B6474 */
void fn_1_B6474(DownloadedGhostManager* self) {
    Page* manager = dynamicCast<Page, &typeInfo__Q32UI5Pages12GhostManager>(SECTION->ghostManagerPage);
    if (areDownloadSlotsFull__Q32UI5Pages12GhostManagerCFv(manager) || self->downloadedCount >= 10) {
        if (fn_1_15E6CC(ptr_Nwc24Manager__6System, self->isLicenseFull)) {
            self->state = 3;
        } else {
            Page* waitPage = castPage(SECTION->waitPage, &typeInfo__Q32UI5Pages10AutoEnding);
            requestEnd__Q32UI5Pages10ActionLessFv(waitPage);
            self->state = 4;
        }
    } else if (fn_1_15E490(ptr_Nwc24Manager__6System, &self->hasNewGhost, &self->ghost)) {
        self->state = 1;
    } else {
        Page* waitPage = castPage(SECTION->waitPage, &typeInfo__Q32UI5Pages10AutoEnding);
        requestEnd__Q32UI5Pages10ActionLessFv(waitPage);
        self->state = 4;
    }
}

/* fn_1_B6694 */
void fn_1_B6694(DownloadedGhostManager* self) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages10MessageBox>(SECTION->messagePage);
    page->reset();
    s32 messageId = 0;
    switch (ServerMgr_getError(ptr_Nwc24Manager__6System)) {
        case 0: messageId = 0x1580; break;
        case 1: messageId = 0x18a6; break;
        case 2: messageId = 0x18a7; break;
        case 3: messageId = 0x18a8; break;
        case 4: messageId = 0x18a9; break;
        case 5: messageId = 0x18aa; break;
        case 6: messageId = 0x18ab; break;
        case 8: messageId = 0x18ad; break;
        case 9: messageId = 0x815; break;
        case 7:
            showMemoryError__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager);
            endStateAnimated__Q22UI4PageFlf(self, -1, 0.0f);
            return;
    }
    TextInfo info;
    info.numbers[0] = fn_1_158C00(ptr_Nwc24Manager__6System);
    setTitleText__Q32UI5Pages10MessageBoxFUlPCQ32UI4Text4Info(page, 0x1391, 0);
    page->setMessage(messageId, &info);
    self->addPageLayer(0x51, 0);
}

/* fn_1_B6854 */
void fn_1_B6854(DownloadedGhostManager* self) {
    switch (SECTION->id) {
        case 0x82:
            setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, 0x7c, 0);
            break;
        case 0xa4:
            setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, 0xa0, 0);
            break;
    }
    requestSceneChange__Q22UI10SectionMgrFlUl(sInstance__Q22UI10SectionMgr, 0, 0xff);
}

static MemberFunction right = { 0, -1, (void*)fn_1_B7470 };
static MemberFunction left = { 0, -1, (void*)fn_1_B7554 };
static MemberFunction start = { 0, -1, (void*)fn_1_B7634 };
static MemberFunction watch = { 0, -1, (void*)fn_1_B7800 };
static MemberFunction erase = { 0, -1, (void*)fn_1_B7B58 };
static MemberFunction backButton = { 0, -1, (void*)fn_1_B7C54 };
static MemberFunction back = { 0, -1, (void*)fn_1_B7CEC };

/* __ct__Q32UI5Pages21DownloadedGhostSelectFv */
DownloadedGhostSelect* __ct__Q32UI5Pages21DownloadedGhostSelectFv(DownloadedGhostSelect* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_53F0;
    u8* title = self->title;
    __ct__Q22UI15LayoutUIControlFv(title);
    *(void**)title = __vt__Q22UI21CtrlMenuPageTitleText;
    __ct__Q22UI16GhostInfoControlFv(self->ghostInfo[0]);
    __ct__Q22UI16GhostInfoControlFv(self->ghostInfo[1]);
    __ct__Q22UI18SheetSelectControlFv(self->arrows);
    __ct__Q22UI15LayoutUIControlFv(self->pageNumber);
    __ct__Q22UI10PushButtonFv(self->startButton);
    __ct__Q22UI10PushButtonFv(self->watchButton);
    __ct__Q22UI10PushButtonFv(self->eraseButton);
    u8* button = self->backButton;
    __ct__Q22UI10PushButtonFv(button);
    *(void**)button = __vt__Q22UI18CtrlMenuBackButton;
    *(s32*)(button + 0x254) = 0x7d1;
    *(s32*)(button + 0x258) = 0;
    *(f32*)(button + 0x25c) = 0.0f;
    __ct__Q22UI26ControlsManipulatorManagerFv(self->manipulatorManager);
    self->onRight.set(lbl_1_data_5484, self, right);
    self->onLeft.set(lbl_1_data_5484, self, left);
    self->onStart.set(lbl_1_data_546C, self, start);
    self->onWatch.set(lbl_1_data_546C, self, watch);
    self->onErase.set(lbl_1_data_546C, self, erase);
    self->onBackButton.set(lbl_1_data_546C, self, backButton);
    self->onBack.set(lbl_1_data_5454, self, back);
    return self;
}

/* fn_1_B6B04 */
DownloadedGhostSelect* fn_1_B6B04(DownloadedGhostSelect* self, int flags) {
    if (self != 0) {
        __dt__Q22UI26ControlsManipulatorManagerFv(self->manipulatorManager, -1);
        u32 button = (u32)self->backButton;
        if (button != 0) __dt__Q22UI10PushButtonFv((void*)button, 0);
        __dt__Q22UI10PushButtonFv(self->eraseButton, -1);
        __dt__Q22UI10PushButtonFv(self->watchButton, -1);
        __dt__Q22UI10PushButtonFv(self->startButton, -1);
        __dt__Q22UI15LayoutUIControlFv(self->pageNumber, -1);
        __dt__Q22UI18SheetSelectControlFv(self->arrows, -1);
        __dt__Q22UI16GhostInfoControlFv(self->ghostInfo[1], -1);
        __dt__Q22UI16GhostInfoControlFv(self->ghostInfo[0], -1);
        u32 title = (u32)self->title;
        if (title != 0) __dt__Q22UI15LayoutUIControlFv((void*)title, 0);
        __dt__Q22UI4PageFv(self, 0);
        if (flags > 0) __dl__FPv(self);
    }
    return self;
}

/* fn_1_B6BE0 */
void fn_1_B6BE0(DownloadedGhostSelect* self) {
    ((ManipulatorManager*)self->manipulatorManager)->init(1, 0);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, self->manipulatorManager);
    setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(self->manipulatorManager, 1);
    initControlGroup__Q22UI4PageFl(self, 9);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 0, self->title, 0);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 1, self->ghostInfo[0], 0);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 2, self->ghostInfo[1], 0);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 3, self->arrows, 0);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 4, self->pageNumber, 0);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 5, self->startButton, 0);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 6, self->watchButton, 0);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 7, self->eraseButton, 0);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 8, self->backButton, 0);
    load__Q22UI21CtrlMenuPageTitleTextFl(self->title, 0);
    setMessage__Q22UI21CtrlMenuPageTitleTextFlPCQ32UI4Text4Info(self->title, 0x1391, 0);
    load__Q22UI16GhostInfoControlFPCc(self->ghostInfo[0], "DownloadGhostList");
    load__Q22UI16GhostInfoControlFPCc(self->ghostInfo[1], "DownloadGhostList");
    load__Q22UI18SheetSelectControlFPCcPCcPCcPCcPCcUlbb(self->arrows, "button", "DownloadGhostListArrowRight", "ButtonArrowRight",
        "DownloadGhostListArrowLeft", "ButtonArrowLeft", 1, 0, 0);
    {
        UI::ControlLoader loader((UI::LayoutUIControl*)self->pageNumber);
        loader.load("control", "DownloadGhostListPageNum", "DownloadGhostListPageNum", 0);
    }
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(self->startButton, "button", "DownloadGhostList", "Run", 1, 0, 0);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(self->watchButton, "button", "DownloadGhostList", "Watch", 1, 0, 0);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(self->eraseButton, "button", "DownloadGhostList", "Delete", 1, 0, 0);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(self->backButton, "button", "Back", "ButtonBack", 1, 0, 1);
    SheetSelectControl_setRightHandler(self->arrows, &self->onRight);
    SheetSelectControl_setLeftHandler(self->arrows, &self->onLeft);
    PushButton_setFrontHandler(self->startButton, &self->onStart, 0);
    PushButton_setFrontHandler(self->watchButton, &self->onWatch, 0);
    PushButton_setFrontHandler(self->eraseButton, &self->onErase, 0);
    PushButton_setFrontHandler(self->backButton, &self->onBackButton, 0);
    MultiControlInputManager_setHandler(self->manipulatorManager, 1, &self->onBack, 0, 0);
    selectInitial__Q22UI10PushButtonFUl(self->startButton, 0);
    self->shownInfo = self->ghostInfo[0];
    self->hiddenInfo = self->ghostInfo[1];
    clear__Q26System10RaceConfigFv(spInstance__Q26System10RaceConfig);
}

/* fn_1_B6EB4 */
void fn_1_B6EB4(DownloadedGhostSelect* self) {
    self->nextPage = -1;
    self->ghosts = &dynamicCast<GhostManagerPage, &typeInfo__Q32UI5Pages12GhostManager>(SECTION->ghostManagerPage)->ghosts;
    if (self->ghosts->count > 1) {
        setArrowsEnabled__Q22UI18SheetSelectControlFbb(self->arrows, 1, 1);
    } else {
        setArrowsEnabled__Q22UI18SheetSelectControlFbb(self->arrows, 0, 0);
    }
    self->current = 0;
    updateInfo__Q22UI16GhostInfoControlFRCQ26System9GhostFileb(self->shownInfo, getGhostData__Q22UI9GhostListCFl(self->ghosts, self->current), isNew__Q22UI9GhostListCFl(self->ghosts, 0));
    TextInfo info;
    info.numbers[0] = self->current + 1;
    info.numbers[1] = self->ghosts->count;
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(self->pageNumber, 0x7d9, &info);
}

/* fn_1_B7004 */
void fn_1_B7004(DownloadedGhostSelect* self) {
    show__Q22UI16GhostInfoControlFv(self->shownInfo);
    hide__Q22UI16GhostInfoControlFv(self->hiddenInfo);
    self->state = 0;
}

/* fn_1_B7044 */
void fn_1_B7044(DownloadedGhostSelect* self) {
    if (self->pageState == 4) {
        switch (self->state) {
            case 1:
                if (isShown__Q22UI16GhostInfoControlCFv(self->shownInfo) != 0 && isHidden__Q22UI16GhostInfoControlCFv(self->hiddenInfo) != 0) self->state = 0;
                break;
            case 3: {
                GhostManagerPage* manager = dynamicCast<GhostManagerPage, &typeInfo__Q32UI5Pages12GhostManager>(SECTION->ghostManagerPage);
                if (manager->request == 0 && isHidden__Q22UI16GhostInfoControlCFv(self->shownInfo) != 0) {
                    if (self->ghosts->count >= 1) {
                        self->current %= self->ghosts->count;
                        swapPointers(self->shownInfo, self->hiddenInfo);
                        slideIn__Q22UI16GhostInfoControlFRCQ26System9GhostFilebb(self->shownInfo, getGhostData__Q22UI9GhostListCFl(self->ghosts, self->current), isNew__Q22UI9GhostListCFl(self->ghosts, self->current), 1);
                        self->state = 1;
                        if (self->ghosts->count <= 1) setArrowsEnabled__Q22UI18SheetSelectControlFbb(self->arrows, 0, 0);
                    } else {
                        MessagePage* page = (MessagePage*)castPage(SECTION->messagePage, &typeInfo__Q32UI5Pages10MessageBox);
                        page->reset();
                        page->setMessage(0x17d6, 0);
                        page->onClose = &dynamicCast<DownloadedGhostManager, &lbl_1_bss_44C8>(SECTION->downloadedGhostManager)->onMessageClose;
                        self->nextPage = 0x51;
                        endStateAnimated__Q22UI4PageFlf(self, 0, 0.0f);
                    }
                    TextInfo info;
                    info.numbers[0] = self->ghosts->count > 0 ? self->current + 1 : 0;
                    info.numbers[1] = self->ghosts->count;
                    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(self->pageNumber, 0x7d9, &info);
                }
                break;
            }
        }
    }
    // the player cannot choose anything while a ghost slides in
    *(bool*)(self->manipulatorManager + 0xc) = self->state != 0;
}

/* fn_1_B7384 */
void fn_1_B7384(DownloadedGhostSelect* self) {
    if (self->state == 2) {
        DownloadedGhostErase* page = dynamicCast<DownloadedGhostErase, &lbl_1_bss_44D0>(SECTION->downloadedGhostErase);
        if (page->choice == 0) {
            eraseEntry__Q22UI9GhostListFl(self->ghosts, self->current);
            playDelete__Q22UI16GhostInfoControlFv(self->shownInfo);
            self->state = 3;
        } else {
            self->state = 0;
        }
    }
}

/* fn_1_B7470 */
void fn_1_B7470(DownloadedGhostSelect* self) {
    if (self->state == 0) {
        self->current++;
        if (self->current >= self->ghosts->count) self->current = 0;
        slideOut__Q22UI16GhostInfoControlFb(self->shownInfo, 1);
        void* old = self->shownInfo;
        self->shownInfo = self->hiddenInfo;
        self->hiddenInfo = old;
        bool isNew = isNew__Q22UI9GhostListCFl(self->ghosts, self->current);
        GhostFile* file = getGhostData__Q22UI9GhostListCFl(self->ghosts, self->current);
        slideIn__Q22UI16GhostInfoControlFRCQ26System9GhostFilebb(self->shownInfo, file, isNew, 1);
        TextInfo info;
        info.numbers[0] = self->current + 1;
        info.numbers[1] = self->ghosts->count;
        setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(self->pageNumber, 0x7d9, &info);
        self->state = 1;
    }
}

/* fn_1_B7554 */
void fn_1_B7554(DownloadedGhostSelect* self) {
    if (self->state == 0) {
        self->current--;
        if (self->current < 0) self->current = self->ghosts->count - 1;
        slideOut__Q22UI16GhostInfoControlFb(self->shownInfo, 0);
        void* old = self->shownInfo;
        self->shownInfo = self->hiddenInfo;
        self->hiddenInfo = old;
        bool isNew = isNew__Q22UI9GhostListCFl(self->ghosts, self->current);
        GhostFile* file = getGhostData__Q22UI9GhostListCFl(self->ghosts, self->current);
        slideIn__Q22UI16GhostInfoControlFRCQ26System9GhostFilebb(self->shownInfo, file, isNew, 0);
        TextInfo info;
        info.numbers[0] = self->current + 1;
        info.numbers[1] = self->ghosts->count;
        setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(self->pageNumber, 0x7d9, &info);
        self->state = 1;
    }
}

/* fn_1_B7634 */
void fn_1_B7634(DownloadedGhostSelect* self, void* button) {
    s32 cup = getCupForCourseId(getGhostData__Q22UI9GhostListCFl(self->ghosts, self->current)->courseId);
    bool isUnlocked = IsCupUnlocked(cup, 0, 0, 0) || IsCupUnlocked(cup, 1, 0, 0) || IsCupUnlocked(cup, 2, 0, 0) || IsCupUnlocked(cup, 2, 1, 0);
    if (!isUnlocked) {
        Page* popup = castPage(SECTION->messagePopup, &typeInfo__Q32UI5Pages21MessageBoxTransparent);
        popup->reset();
        popup->setMessage(0x157f, 0);
        self->addPageLayer(0x4d, 0);
    } else {
        setSectionParamsGhostValues__Q22UI9GhostListCFl(self->ghosts, self->current);
        f32 delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
        self->changeSection(0x50, 0, delay);
    }
}

/* fn_1_B7800 */
void fn_1_B7800(DownloadedGhostSelect* self, void* button) {
    if (!isCourseUnlocked(*getGhostData__Q22UI9GhostListCFl(self->ghosts, self->current))) {
        showCourseLocked(self);
    } else {
        setSectionParamsGhostValues__Q22UI9GhostListCFl(self->ghosts, self->current);
        self->nextPage = -1;
        prepareReplay();
        f32 delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
        self->changeSection(0x33, 0, delay);
    }
}

/* fn_1_B7B58 */
void fn_1_B7B58(DownloadedGhostSelect* self) {
    DownloadedGhostErase* page = dynamicCast<DownloadedGhostErase, &lbl_1_bss_44D0>(SECTION->downloadedGhostErase);
    bool isNew = isNew__Q22UI9GhostListCFl(self->ghosts, self->current);
    GhostFile* file = getGhostData__Q22UI9GhostListCFl(self->ghosts, self->current);
    updateInfo__Q22UI16GhostInfoControlFRCQ26System9GhostFileb(page->ghostInfo, file, isNew);
    self->addPageLayer(0xb5, 0);
    self->state = 2;
}

/* fn_1_B7C54 */
void fn_1_B7C54(DownloadedGhostSelect* self, void* button) {
    switch (SECTION->id) {
        case 0x82: {
            f32 delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
            self->changeSection(0x7c, 1, delay);
            break;
        }
        case 0xa4: {
            f32 delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
            self->changeSection(0xa0, 1, delay);
            break;
        }
    }
}

/* fn_1_B7CEC */
void fn_1_B7CEC(DownloadedGhostSelect* self) {
    switch (SECTION->id) {
        case 0x82:
            self->changeSection(0x7c, 1, 0.0f);
            break;
        case 0xa4:
            self->changeSection(0xa0, 1, 0.0f);
            break;
    }
}

/* fn_1_B7D54 */
bool fn_1_B7D54(DownloadedGhostSelect* self) { return self->state == 0; }

/* fn_1_B7D64 */
void fn_1_B7D64() { prepareReplay(); }

/* fn_1_B7F34 */
bool fn_1_B7F34(DownloadedGhostSelect* self, const GhostFile& file) { return isCourseUnlocked(file); }

/* fn_1_B7FE4 */
void fn_1_B7FE4(DownloadedGhostSelect* self) { showCourseLocked(self); }

static MemberFunction lbl_1_data_5368 = { 0, -1, (void*)fn_1_B8438 }; // the button "yes"
static MemberFunction lbl_1_data_5374 = { 0, -1, (void*)fn_1_B847C }; // the button "no"

/* __ct__Q32UI5Pages20DownloadedGhostEraseFv */
DownloadedGhostErase* __ct__Q32UI5Pages20DownloadedGhostEraseFv(DownloadedGhostErase* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_5380;
    self->onYes.set(lbl_1_data_53E4, self, lbl_1_data_5368);
    self->onNo.set(lbl_1_data_53E4, self, lbl_1_data_5374);
    __ct__Q22UI26ControlsManipulatorManagerFv(self->manipulatorManager);
    __ct__Q22UI26BlackBackControlForMessageFv(self->messageWindow);
    __ct__Q22UI15LayoutUIControlFv(self->blackBack);
    __ct__Q22UI16GhostInfoControlFv(self->ghostInfo);
    __ct__Q22UI10PushButtonFv(self->yesButton);
    __ct__Q22UI10PushButtonFv(self->noButton);
    return self;
}

/* fn_1_B81B0 */
DownloadedGhostErase* fn_1_B81B0(DownloadedGhostErase* self, int flags) {
    if (self != 0) {
        __dt__Q22UI10PushButtonFv(self->noButton, -1);
        __dt__Q22UI10PushButtonFv(self->yesButton, -1);
        __dt__Q22UI16GhostInfoControlFv(self->ghostInfo, -1);
        __dt__Q22UI15LayoutUIControlFv(self->blackBack, -1);
        __dt__Q22UI26BlackBackControlForMessageFv(self->messageWindow, -1);
        __dt__Q22UI26ControlsManipulatorManagerFv(self->manipulatorManager, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (flags > 0) __dl__FPv(self);
    }
    return self;
}

/* fn_1_B8254 */
void fn_1_B8254(DownloadedGhostErase* self) {
    ((ManipulatorManager*)self->manipulatorManager)->init(1, 0);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, self->manipulatorManager);
    initControlGroup__Q22UI4PageFl(self, 5);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 0, self->messageWindow, 0);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 1, self->blackBack, 0);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 2, self->ghostInfo, 0);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 3, self->yesButton, 0);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 4, self->noButton, 0);
    load__Q22UI26BlackBackControlForMessageFPCcPCcPCc(self->messageWindow, "message_window", "BlackBack", "BlackBack");
    *(f32*)(self->messageWindow + 0x7c) = -1.0f; // draw priority
    {
        UI::ControlLoader loader((UI::LayoutUIControl*)self->blackBack);
        loader.load("control", "GhostDeleteConfirmBack", "GhostDeleteConfirmBack", 0);
    }
    load__Q22UI16GhostInfoControlFPCc(self->ghostInfo, "GhostDeleteConfirm");
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(self->yesButton, "button", "GhostDeleteConfirm", "DeleteYes", 1, 0, 0);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(self->noButton, "button", "GhostDeleteConfirm", "DeleteNo", 1, 0, 0);
    PushButton_setFrontHandler(self->yesButton, &self->onYes, 0);
    PushButton_setFrontHandler(self->noButton, &self->onNo, 0);
    selectInitial__Q22UI10PushButtonFUl(self->noButton, 0);
    self->choice = -1;
}

/* fn_1_B83F4 */
void fn_1_B83F4(DownloadedGhostErase* self) {
    selectInitial__Q22UI10PushButtonFUl(self->noButton, 0);
    self->choice = -1;
}

/* fn_1_B8430 */
void fn_1_B8430(DownloadedGhostErase* self, GhostFile* file, bool isNew) { updateInfo__Q22UI16GhostInfoControlFRCQ26System9GhostFileb(self->ghostInfo, file, isNew); }

/* fn_1_B8438 */
void fn_1_B8438(DownloadedGhostErase* self, void* button) {
    self->choice = 0;
    f32 delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
    endStateAnimated__Q22UI4PageFlf(self, 0, delay);
}

/* fn_1_B847C */
void fn_1_B847C(DownloadedGhostErase* self, void* button) {
    self->choice = 1;
    f32 delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
    endStateAnimated__Q22UI4PageFlf(self, 0, delay);
}

/* fn_1_B84C0 */
const RuntimeTypeInfo* fn_1_B84C0(DownloadedGhostErase* self) { return &lbl_1_bss_44D0; }

/* fn_1_B84CC */
s32 fn_1_B84CC(DownloadedGhostSelect* self) { return self->nextPage; }

/* fn_1_B84D4 */
const RuntimeTypeInfo* fn_1_B84D4(DownloadedGhostSelect* self) { return &lbl_1_bss_44CC; }

/* fn_1_B84E0 */
s32 fn_1_B84E0(DownloadedGhostManager* self) { return self->nextPage; }

/* fn_1_B84E8 */
const RuntimeTypeInfo* fn_1_B84E8(DownloadedGhostManager* self) { return &lbl_1_bss_44C8; }

struct Owner;
struct HandlerCall1 {
    void* vtable;
    Owner* owner;
    void (Owner::*method)(u32);
};
struct HandlerCall2 {
    void* vtable;
    Owner* owner;
    void (Owner::*method)(u32, u32);
};

/* TriggerPtmf_805C88A8 */
void TriggerPtmf_805C88A8(HandlerCall2* self, u32 button, u32 player) { (self->owner->*self->method)(button, player); }
/* TriggerPtmf_805C88D8 */
void TriggerPtmf_805C88D8(HandlerCall2* self, u32 button, u32 player) { (self->owner->*self->method)(button, player); }
/* TriggerPtmf_805C8908 */
void TriggerPtmf_805C8908(HandlerCall2* self, u32 button, u32 player) { (self->owner->*self->method)(button, player); }
/* TriggerPtmf_805C8938 */
void TriggerPtmf_805C8938(HandlerCall1* self, u32 player) { (self->owner->*self->method)(player); }
/* TriggerPtmf_805C8968 */
void TriggerPtmf_805C8968(HandlerCall1* self, u32 page) { (self->owner->*self->method)(page); }

// functions of Page that the pages keep
void afterControlUpdate__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q22UI4PageCFv();
void onDeactivate__Q22UI4PageFv();
void onDispose__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void vf5C__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void beforeEntranceAnimations__Q22UI4PageFv();

void* lbl_1_data_5380[] = {
    0, 0, (void*)fn_1_B81B0, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)fn_1_B8254, (void*)onDispose__Q22UI4PageFv,
    (void*)fn_1_B83F4, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)fn_1_B84C0
};
void* lbl_1_data_53E4[] = {
    0, 0, (void*)TriggerPtmf_805C88A8
};
void* lbl_1_data_53F0[] = {
    0, 0, (void*)fn_1_B6B04, (void*)getTypeName__Q22UI4PageCFv,
    (void*)fn_1_B84CC, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)fn_1_B6BE0, (void*)onDispose__Q22UI4PageFv,
    (void*)fn_1_B6EB4, (void*)onDeactivate__Q22UI4PageFv, (void*)fn_1_B7004, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)fn_1_B7044,
    (void*)onUpdate__Q22UI4PageFv, (void*)fn_1_B7384, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)fn_1_B84D4
};
void* lbl_1_data_5454[] = {
    0, 0, (void*)TriggerPtmf_805C8938, 0,
    0, 0
};
void* lbl_1_data_546C[] = {
    0, 0, (void*)TriggerPtmf_805C88D8, 0,
    0, 0
};
void* lbl_1_data_5484[] = {
    0, 0, (void*)TriggerPtmf_805C8908, 0,
    0, 0
};
void* lbl_1_data_549C[] = {
    0, 0, (void*)fn_1_B5480, (void*)getTypeName__Q22UI4PageCFv,
    (void*)fn_1_B84E0, (void*)fn_1_B643C, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)fn_1_B54E8, (void*)onDispose__Q22UI4PageFv,
    (void*)fn_1_B5564, (void*)onDeactivate__Q22UI4PageFv, (void*)Page_endExitState_805C5AD8, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)fn_1_B5728, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)fn_1_B572C,
    (void*)onUpdate__Q22UI4PageFv, (void*)fn_1_B5DA4, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)fn_1_B84E8
};
void* lbl_1_data_5500[] = {
    0, 0, (void*)TriggerPtmf_805C8968, 0,
    0, 0, 0, 0,
    0
};
}
