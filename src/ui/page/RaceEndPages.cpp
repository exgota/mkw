// UI::ControlsManipulatorManager::setGlobalHandler by its real name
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

// Pages at the end of an online race: countdown, continue menu, quit confirmation and the wait for the next race.
// Class layouts adapted from Pulsar (MIT License, Copyright (c) 2023 MelgMKW)

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned long u32;
typedef long s32;
typedef float f32;

struct TypeInfo {
    TypeInfo(const TypeInfo* parentType) : parent(parentType) {}

    const TypeInfo* parent;

    bool isDerivedFrom(const TypeInfo* other) const {
        for (const TypeInfo* type = this; type != 0; type = type->parent) {
            if (type == other) {
                return true;
            }
        }
        return false;
    }
};
typedef signed char s8;
typedef long long s64;

#define OS_BUS_CLOCK (*(u32*)0x800000f8)
#define OS_TIMER_CLOCK (OS_BUS_CLOCK / 4)

namespace System {

struct Rating {
    Rating(u16 points) : points(points) { clamp(); }
    virtual void v08();

    void clamp() {
        if (points > 9999) {
            points = 9999;
        }
        if (points < 1) {
            points = 1;
        }
    }

    u16 points; // 0x04
}; // 0x08

struct License {
    void setRaceRating(const Rating& rating) { raceRating = rating; }
    void setBattleRating(const Rating& rating) { battleRating = rating; }

    u8 pad0000[0x9014];
    Rating raceRating;   // 0x9014
    Rating battleRating; // 0x901c
    u8 pad9024[0x3cc];
}; // 0x93f0

struct SaveDataManager {
    License* getCurrentLicense() {
        if (currentLicense >= 0) {
            return &licenses[(u8)currentLicense];
        }
        return 0;
    }

    u8 pad00[0x36];
    s16 currentLicense;  // 0x36
    License licenses[4]; // 0x38

    static SaveDataManager* spInstance;
};

struct RacePlayer {
    u8 pad00[0xcc];
    s32 team;          // 0xcc
    u8 padd0[8];
    u16 previousScore; // 0xd8
    u16 score;         // 0xda
    u8 paddc[0xc];
    u16 rating;        // 0xe8
    u8 padea[6];
}; // 0xf0

struct RaceScenario {
    u8 pad000[8];
    RacePlayer players[12]; // 0x008
    u8 padb48[0xa8];
}; // 0xbf0

struct RaceConfig {
    void update();

    u8 pad00[0x20];
    RaceScenario race; // 0x0020
    RaceScenario menu; // 0x0c10

    static RaceConfig* spInstance;
};

} // namespace System

namespace Net {

struct RoomInfo {
    u8 pad00[8];
    u32 connectedConsoles; // 0x08
    u32 playerCount;       // 0x0c
    u32 connectedAids;     // 0x10
    u8 pad14[4];
    u32 hostId;            // 0x18
    u8 pad1c[6];
    bool isClosing;        // 0x22
    u8 pad23[0x30];
    bool isNextRaceReady;  // 0x53
    u8 pad54[4];
}; // 0x58

struct FriendStatus {
    u32 hostId; // 0x00
    u8 pad04[8];
}; // 0x0c

struct NetManager {
    const RoomInfo& getRoom() const { return rooms[currentRoom]; }
    void resetRH1andROOM();
    bool isConnectionStateIdle() const;
    s32 getLocalPlayerId(u32 hudSlotId) const;

    u8 pad0000[0x38];
    RoomInfo rooms[2];        // 0x0038
    u8 pad00e8[0x2504];
    FriendStatus friends[30]; // 0x25ec
    u8 pad2754[0x1c8];
    s32 currentRoom;          // 0x291c

    static NetManager* spInstance;
};

} // namespace Net

namespace UI {

namespace Text {
struct Info {
    Info();

    u32 numbers[9];  // 0x00
    u32 messages[9]; // 0x24
    void* miis[9];   // 0x48
    u8 licenses[9];  // 0x6c
    u8 pad75[3];
    u32 players[9];  // 0x78
    const u16* strings[9]; // 0x9c
    bool useColoredBorder; // 0xc0
    u8 padc1[3];
}; // 0xc4
} // namespace Text

struct Page;

struct ControlGroup {
    u8 pad00[0xc];
    Page* page; // 0x0c
};

struct AnimationGroup {
    void playAnimationAtFrame(u32 animation, f32 frame);

    u8 pad00[0x38];
    s32 currentAnimation; // 0x38
};

struct UIAnimator {
    AnimationGroup* getAnimationGroupById(u32 id);

    u8 pad00[0x10];
}; // 0x10

struct MiiGroup {
    u8 pad00[0x98];
};

struct UIControl {
    void holdSound(u32 sound, u32 player);

    void* vtable;  // 0x00
    u8 pad04[0x60];
    ControlGroup* group; // 0x64
    u8 pad68[0x14];
    f32 depth;     // 0x7c
    bool isHidden; // 0x80
    u8 pad81[0x17];
}; // 0x98

struct LayoutUIControl : UIControl {
    void setMessage(u32 message, const Text::Info* info);
    void setTextBoxMessage(const char* pane, u32 message, const Text::Info* info);
    void setMiiPane(const char* pane, const MiiGroup& group, u8 index, u8 type);
    void setPaneVisibility(const char* pane, bool isVisible);
    void resetMsg();

    UIAnimator animator; // 0x98
    u8 pada8[0xcc];
}; // 0x174

struct PushButton : LayoutUIControl {
    void setClickSoundId(u32 sound);
    void setPlayerBitfield(u32 players);

    u8 pad174[0xcc];
    s32 buttonId; // 0x240
    u8 pad244[0x10];
}; // 0x254

struct ControlLoader {
    ControlLoader(LayoutUIControl* control);
    ~ControlLoader();
    void load(const char* folder, const char* file, const char* variant, const char** animations);

    double align;
    u8 pad08[0x20];
}; // 0x28

struct ManipulatorManager {
    virtual void v08();
    virtual void v0c();
    virtual void setGlobalHandlers(s32 arg0, s32 arg1);

    u8 pad04[0xc];
}; // 0x10

enum SectionId { SECTION_NONE = -1 };

struct Page {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void changeSectionBySceneChange(s32 section, s32 animation, f32 delay);
    virtual void v20();
    virtual void addPageLayer(s32 page, u32 flags);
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
    virtual const TypeInfo* getTypeInfo() const;

    void initControlGroup(s32 count);
    void addControl(s32 index, UIControl* control, u32 flags);
    void setManipulatorManager(ManipulatorManager* manager);
    void setTransitionSound(u32 entrance, u32 exit);
    void playSound(u32 sound, u32 player);
    void endState();
    void endExitState();
    void endStateAnimated(s32 direction, f32 delay);

    s32 pageId;     // 0x04
    s32 state;      // 0x08
    u8 pad0c[4];
    s32 direction;  // 0x10
    u8 pad14[8];
    s32 stateTimer; // 0x1c
    s32 totalTimer; // 0x20
    u8 pad24[0x20];
}; // 0x44
struct Section {
    s32 id;            // 0x000
    u8 pad004[4];
    Page* pages[0xff]; // 0x008
    void* friendList;  // 0x404
};

struct GlobalContext {
    u8 pad000[0x68];
    s32 redWins;             // 0x068
    s32 blueWins;            // 0x06c
    s32 winningTeam;         // 0x070
    u8 pad074[0x25c];
    s32 raceNumber;          // 0x2d0
    u8 pad2d4[4];
    s8 friendIndices[12];    // 0x2d8
};

struct SectionMgr {
    s32 getSectionId() const { return currentSection->id; }
    void setNextSection(SectionId section, u32 animation);
    void requestSceneChange(s32 delay, u32 colour);

    Section* currentSection;      // 0x00
    u8 pad04[0x8c];
    void* saveGhostManager;       // 0x90
    u8 pad94[4];
    GlobalContext* globalContext; // 0x98

    static SectionMgr* sInstance;
};

struct FriendsButton : PushButton {}; // 0x254

} // namespace UI

struct HandlerTarget {};

struct HandlerFunctionWords {
    s32 thisOffset;
    s32 vtableOffset;
    void* function;
};

struct Handler {
    void* vtable;
    void* subject;
    HandlerFunctionWords function;
}; // 0x14

typedef void (HandlerTarget::*PadFunction)(u32);

struct PadHandlerCall {
    void* vtable;
    HandlerTarget* subject;
    PadFunction function;
};

typedef void (HandlerTarget::*ButtonFunction)(void*, u32);

struct ButtonHandlerCall {
    void* vtable;
    HandlerTarget* subject;
    ButtonFunction function;
};
struct ButtonInputManager : UI::ManipulatorManager {
    u8 pad10[0x214];
}; // 0x224

struct CountDown {
    bool hasEnded() const { return seconds <= 0.0f; }

    f32 seconds;   // 0x00
    bool isActive; // 0x04
    u8 pad05[7];
}; // 0x0c

struct CountDownTimerControl : UI::LayoutUIControl {
    u8 pad174[8];
}; // 0x17c

struct RaceEndCountDownPage : UI::Page {
    UI::ManipulatorManager inputManager; // 0x044
    CountDownTimerControl timer;         // 0x054
    CountDown countDown;                 // 0x1d0
    s32 nextPage;                        // 0x1dc
}; // 0x1e0

struct RaceEndMenuPage : UI::Page {
    ButtonInputManager inputManager;    // 0x044
    UI::LayoutUIControl playerCount;    // 0x268
    UI::PushButton continueButton;      // 0x3dc
    UI::FriendsButton friendsButton;    // 0x630
    UI::PushButton quitButton;          // 0x884
    Handler onContinueClick;            // 0xad8
    Handler onFriendsClick;             // 0xaec
    Handler onQuitClick;                // 0xb00
    s32 nextPage;                       // 0xb14
    bool isDecided;                     // 0xb18
    u8 padb19[3];
    CountDown* countDown;               // 0xb1c
}; // 0xb20

struct RaceEndQuitPage : UI::Page {
    Handler onYesClick;              // 0x044
    Handler onNoClick;               // 0x058
    s32 reason;                      // 0x06c
    ButtonInputManager inputManager; // 0x070
    UI::LayoutUIControl message;     // 0x294
    UI::PushButton yesButton;        // 0x408
    UI::PushButton noButton;         // 0x65c
    s32 nextPage;                    // 0x8b0
    bool isDecided;                  // 0x8b4
    bool isLeaving;                  // 0x8b5
    u8 pad8b6[2];
    CountDown* countDown;            // 0x8b8
}; // 0x8bc

struct RaceEndWaitPage : UI::Page {
    UI::ManipulatorManager inputManager; // 0x044
    UI::LayoutUIControl message;         // 0x054
    s32 step;                            // 0x1c8
}; // 0x1cc

struct HomeButtonBlockPage : UI::Page {
    UI::ManipulatorManager inputManager; // 0x44
}; // 0x54

struct FriendRecord {
    u8 pad00[0x1e];
    u16 raceRating;   // 0x1e
    u16 battleRating; // 0x20
};

extern "C" {
extern const TypeInfo typeInfo__Q22UI4Page;
extern const TypeInfo typeInfo__Q22UI10PushButton;
extern TypeInfo lbl_1_bss_4828;       // RaceEndCountDownPage
extern TypeInfo lbl_1_bss_482C;       // FriendsButton
extern TypeInfo lbl_1_bss_4830;       // RaceEndMenuPage
extern TypeInfo lbl_1_bss_4834;       // RaceEndQuitPage
extern TypeInfo typeInfo__Q32UI5Pages13WWRaceEndWait;       // RaceEndWaitPage
extern TypeInfo lbl_1_bss_483C;       // HomeButtonBlockPage

extern void* lbl_1_data_D5CC[];
extern void* lbl_1_data_D630[];
extern void* lbl_1_data_D694[];
extern void* lbl_1_data_D6F8[];
extern void* lbl_1_data_D704[];
extern void* lbl_1_data_D768[];
extern void* lbl_1_data_D780[];
extern void* lbl_1_data_D7CC[];

void __ct__Q22UI15LayoutUIControlFv(void*);
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void __ct__Q22UI4PageFv(void*);
void __dt__Q22UI4PageFv(void*, s32);
void __ct__Q22UI18ManipulatorManagerFv(void*);
void __dt__Q22UI18ManipulatorManagerFv(void*, s32);

void __construct_array(void*, void*, void*, u32, u32);
void __destroy_arr(void*, void*, u32, u32);
void __ct__Q22UI26ControlsManipulatorManagerFv(void*);
void __dt__Q22UI26ControlsManipulatorManagerFv(void*, s32);
void setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(void*, s32 mode);

void __ct__Q22UI10PushButtonFv(void*);
void __dt__Q22UI10PushButtonFv(void*, s32);
void load__Q22UI10PushButtonFPCcPCcPCcUlbb(void*, const char* folder, const char* file, const char* variant, u32 localPlayers, u32 arg, bool isPointerOnly);
void PushButton_setFrontHandler(void*, Handler* handler, s32 arg);
void PushButton_setSelectHandler(void*, Handler* handler);
void selectInitial__Q22UI10PushButtonFUl(void*, s32 player);
f32 getAnimationFrameSize__Q22UI10PushButtonCFv(void*);
void OSSleepTicks(s64 ticks);
void __ct__Q22UI21CountDownTimerControlFv(void*);
void loadWithAnims__Q22UI10PushButtonFPPCcPCcPCcPCcUlb(void*, const char** animations, const char* folder, const char* file, const char* variant, u32 localPlayers, u32 arg);
void notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(void*);
void addLoss__Q26System6FriendFv(FriendRecord*); // add a loss
void addWin__Q26System6FriendFv(FriendRecord*); // add a win
bool isSelected__Q22UI10PushButtonCFv(void* button);
void __ct__Q22UI9CountDownFv(CountDown*);
void __dt__Q22UI9CountDownFv(CountDown*, s32);
void setInitial__Q22UI9CountDownFf(CountDown*, f32 seconds);
void update__Q22UI9CountDownFv(CountDown*);
void __dt__Q22UI21CountDownTimerControlFv(void*, s32);
void load__Q22UI21CountDownTimerControlFRQ22UI9CountDown(CountDownTimerControl*, CountDown* countDown);
void fadeIn__Q22UI21CountDownTimerControlFv(CountDownTimerControl*);
void fadeOut__Q22UI21CountDownTimerControlFv(CountDownTimerControl*);
void saveToRKSYS__Q22UI10FriendListFv(void* friendList);
s32 FriendList_getFriendStatus(void* friendList, s32 index);
FriendRecord* getFriend__Q22UI10FriendListCFUl(void* friendList, s32 index);
void FriendList_updateStatuses(void* friendList);
void __ct__Q22UI26SimpleMessageWindowControlFv(void*);
void __dt__Q22UI26SimpleMessageWindowControlFv(void*, s32);
void load__Q22UI26SimpleMessageWindowControlFPCcPCcPCc(UI::LayoutUIControl*, const char* folder, const char* file, const char* variant);
void createFriendList__Q22UI7SectionFv(UI::Section*);

void WWRaceEndPage_onContinueRaceClick(RaceEndMenuPage* self, UI::PushButton* button);
void WWRaceEndPage_onFriendButtonClick(RaceEndMenuPage* self, UI::PushButton* button);
void WWRaceEndPage_onQuitClick(RaceEndMenuPage* self, UI::PushButton* button);
void WWRaceEndQuitPage_onYesButtonClick(RaceEndQuitPage* self, UI::PushButton* button);
void WWRaceEndQuitPage_onNoButtonClick(RaceEndQuitPage* self, UI::PushButton* button);
void fn_1_13F2A8(RaceEndWaitPage* self);

void getTypeName__Q22UI4PageCFv();
void getNextPage__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void onActivate__Q22UI4PageFv();
void onDeactivate__Q22UI4PageFv();
void beforeEntranceAnimations__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void afterControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void init__Q22UI10PushButtonFv();
void update__Q22UI10PushButtonFv();
void draw__Q22UI15LayoutUIControlFi();
void setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf();
void onPlayAnimSound__Q22UI9UIControlFUlUl();
void vf30__Q22UI15LayoutUIControlFv();
void vf34__Q22UI9UIControlFv();
void loadLayout__Q22UI15LayoutUIControlFPCcPCc();
void onLoad__Q22UI10PushButtonFv();
void onSelect__Q22UI10PushButtonFUl();
void onDeselect__Q22UI10PushButtonFUl();
void onClick__Q22UI10PushButtonFUlUl();
}

template <class T>
static inline T* derivedCast(UI::Page* page, const TypeInfo* wanted) {
    const TypeInfo* type = wanted;
    if (page && page->getTypeInfo()->isDerivedFrom(type)) {
        return (T*)page;
    }
    return 0;
}

template <class T>
static inline T* castPage(UI::Page* page, const TypeInfo* wanted) {
    if (page == 0) {
        return 0;
    }
    return derivedCast<T>(page, wanted);
}

static inline void setHandler(Handler& handler, void* vtable, void* subject, HandlerFunctionWords function) {
    handler.vtable = vtable;
    handler.subject = subject;
    handler.function = function;
}
template <class T>
static inline T* castPageDirect(UI::Page* page, const TypeInfo* wanted) {
    if (page == 0) {
        return 0;
    }
    const TypeInfo* type = wanted;
    if (page && page->getTypeInfo()->isDerivedFrom(type)) {
        return (T*)page;
    }
    return 0;
}

static inline RaceEndCountDownPage* getCountDownPage() {
    return castPage<RaceEndCountDownPage>(UI::SectionMgr::sInstance->currentSection->pages[0x45], &lbl_1_bss_4828);
}

static inline RaceEndMenuPage* getMenuPage() {
    return castPage<RaceEndMenuPage>(UI::SectionMgr::sInstance->currentSection->pages[0x46], &lbl_1_bss_4830);
}

static inline RaceEndQuitPage* getQuitPage() {
    return castPage<RaceEndQuitPage>(UI::SectionMgr::sInstance->currentSection->pages[0x47], &lbl_1_bss_4834);
}

static inline const Net::FriendStatus& getFriend(u32 index) {
    return Net::NetManager::spInstance->friends[index];
}

static inline void stopCountDown(RaceEndCountDownPage* page) {
    page->countDown.isActive = false;
    fadeOut__Q22UI21CountDownTimerControlFv(&page->timer);
}

static inline bool hasTwoPlayers() {
    bool result = false;
    switch (UI::SectionMgr::sInstance->getSectionId()) {
    case 0x68:
    case 0x6c:
        result = false;
        break;
    case 0x69:
    case 0x6d:
        result = true;
        break;
    }
    return result;
}

static inline s32 getNextRaceSection() {
    s32 section = -1;
    switch (UI::SectionMgr::sInstance->getSectionId()) {
    case 0x68:
        section = 0x58;
        break;
    case 0x69:
        section = 0x5e;
        break;
    case 0x6c:
        section = 0x59;
        break;
    case 0x6d:
        section = 0x5f;
        break;
    }
    return section;
}

extern "C" {
HandlerFunctionWords lbl_1_data_D4D0 = {0, -1, (void*)WWRaceEndPage_onContinueRaceClick};
HandlerFunctionWords lbl_1_data_D4DC = {0, -1, (void*)WWRaceEndPage_onFriendButtonClick};
HandlerFunctionWords lbl_1_data_D4E8 = {0, -1, (void*)WWRaceEndPage_onQuitClick};
HandlerFunctionWords lbl_1_data_D4F4 = {0, -1, (void*)WWRaceEndQuitPage_onYesButtonClick};
HandlerFunctionWords lbl_1_data_D500 = {0, -1, (void*)WWRaceEndQuitPage_onNoButtonClick};

// RaceEndCountDownPage constructor
RaceEndCountDownPage* __ct__Q32UI5Pages18WWRaceEndCountDownFv(RaceEndCountDownPage* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_D7CC;
    __ct__Q22UI18ManipulatorManagerFv(&self->inputManager);
    __ct__Q22UI21CountDownTimerControlFv(&self->timer);
    __ct__Q22UI9CountDownFv(&self->countDown);
    return self;
}

// RaceEndCountDownPage destructor
RaceEndCountDownPage* WWRaceEndCountDownPage_destroy(RaceEndCountDownPage* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI9CountDownFv(&self->countDown, -1);
        __dt__Q22UI21CountDownTimerControlFv(&self->timer, -1);
        __dt__Q22UI18ManipulatorManagerFv(&self->inputManager, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// RaceEndCountDownPage::onInit
void WWRaceEndCountDownPage_onInit(RaceEndCountDownPage* self) {
    setInitial__Q22UI9CountDownFf(&self->countDown, 15.0f);
    self->inputManager.setGlobalHandlers(0, 0);
    self->setManipulatorManager(&self->inputManager);
    self->initControlGroup(1);
    self->addControl(0, &self->timer, 0);
    load__Q22UI21CountDownTimerControlFRQ22UI9CountDown(&self->timer, &self->countDown);
}

// RaceEndCountDownPage::onActivate
void WWRaceEndCountDownPage_onActivate(RaceEndCountDownPage* self) {
    self->nextPage = -1;
    setInitial__Q22UI9CountDownFf(&self->countDown, 15.0f);
    self->countDown.isActive = true;
    getMenuPage()->countDown = &self->countDown;
    castPageDirect<RaceEndQuitPage>(UI::SectionMgr::sInstance->currentSection->pages[0x47], &lbl_1_bss_4834)->countDown = &self->countDown;
    self->addPageLayer(0x46, 0);
}

// RaceEndCountDownPage::beforeCalc
void WWRaceEndCountDownPage_beforeControlUpdate(RaceEndCountDownPage* self) {
    update__Q22UI9CountDownFv(&self->countDown);
    if (self->countDown.seconds < 10.0f) {
        fadeIn__Q22UI21CountDownTimerControlFv(&self->timer);
    }
}

// RaceEndCountDownPage::stop
void FriendStatusButtonRaceAfter_getTypeName(RaceEndCountDownPage* self) {
    stopCountDown(self);
}

static const char stateGroup[] __attribute__((aligned(4))) = "State";
static const char offline[] __attribute__((aligned(4))) = "Offline";
static const char randomMatching[] __attribute__((aligned(4))) = "RandomMatching";
static const char friendParent[] __attribute__((aligned(4))) = "FriendParent";
static const char stateGroup2[] __attribute__((aligned(4))) = "State2";
static const char offline2[16] __attribute__((aligned(4))) = "Offline2";
static const char randomMatching2[] __attribute__((aligned(4))) = "RandomMatching2";
static const char friendParent2[] __attribute__((aligned(4))) = "FriendParent2";

static inline void setFriendsStatus(UI::FriendsButton* self, u32 animation) {
    self->animator.getAnimationGroupById(4)->playAnimationAtFrame(animation, 0.0f);
    self->animator.getAnimationGroupById(5)->playAnimationAtFrame(animation, 0.0f);
}

static inline void loadFriendsButton(UI::FriendsButton* self) {
    const char* animations[] = {
        stateGroup, offline, randomMatching, friendParent, 0,
        stateGroup2, offline2, randomMatching2, friendParent2, 0,
        0,
    };
    if (self->group->page->pageId == 0x27) {
        loadWithAnims__Q22UI10PushButtonFPPCcPCcPCcPCcUlb(self, animations, "button", "AfterMenuWifiFriendButton", "ButtonFriendGhostBattle", 1, 0);
        self->isHidden = true;
        self->setPlayerBitfield(0);
    } else {
        loadWithAnims__Q22UI10PushButtonFPPCcPCcPCcPCcUlb(self, animations, "button", "AfterMenuWifiFriendButton", "ButtonFriend", 1, 0);
    }
    setFriendsStatus(self, 0);
}

// FriendsButton::getClassName
const char* fn_1_13D7A8() {
    return "FriendStatusButtonRaceAfter";
}

// FriendsButton constructor
UI::FriendsButton* FriendStatusButtonRaceAfter_construct(UI::FriendsButton* self) {
    __ct__Q22UI10PushButtonFv(self);
    self->vtable = lbl_1_data_D780;
    return self;
}

// FriendsButton destructor
UI::FriendsButton* FriendStatusButtonRaceAfter_destroy(UI::FriendsButton* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI10PushButtonFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// FriendsButton::load
void fn_1_13D848(UI::FriendsButton* self) {
    loadFriendsButton(self);
}

// FriendsButton::initSelf
void FriendStatusButtonRaceAfter_onInit() {}

// FriendsButton::onUpdate
void FriendStatusButtonRaceAfter_onUpdate(UI::FriendsButton* self) {
    if (isSelected__Q22UI10PushButtonCFv(self) == true) {
        s32 status = self->animator.getAnimationGroupById(4)->currentAnimation;
        if (status == 1 || status == 2) {
            self->holdSound(0x40, -1);
        }
    }
}

// FriendsButton::updateStatus
void FriendStatusButtonRaceAfter_updateStatus(UI::FriendsButton* self) {
    FriendList_updateStatuses(UI::SectionMgr::sInstance->currentSection->friendList);
    s32 best = 0;
    for (s32 i = 0; i < 30; i++) {
        s32 status = 0;
        switch (FriendList_getFriendStatus(UI::SectionMgr::sInstance->currentSection->friendList, i)) {
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
            if (UI::SectionMgr::sInstance->getSectionId() == 0x31 || getFriend(i).hostId != Net::NetManager::spInstance->getRoom().hostId) {
                status = 1;
            }
            break;
        case 3:
            status = 2;
            break;
        }
        if (status > best) {
            best = status;
        }
    }
    setFriendsStatus(self, best);
    if (best == 0) {
        self->setPlayerBitfield(0);
        self->isHidden = true;
    } else {
        self->setPlayerBitfield(1);
        self->isHidden = false;
    }
}

// RaceEndMenuPage constructor
RaceEndMenuPage* __ct__Q32UI5Pages9WWRaceEndFv(RaceEndMenuPage* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_D704;
    __ct__Q22UI26ControlsManipulatorManagerFv(&self->inputManager);
    __ct__Q22UI15LayoutUIControlFv(&self->playerCount);
    __ct__Q22UI10PushButtonFv(&self->continueButton);
    u32 friendsButton = (u32)&self->friendsButton;
    __ct__Q22UI10PushButtonFv((void*)friendsButton);
    *(void**)friendsButton = lbl_1_data_D780;
    __ct__Q22UI10PushButtonFv(&self->quitButton);
    setHandler(self->onContinueClick, lbl_1_data_D768, self, lbl_1_data_D4D0);
    setHandler(self->onFriendsClick, lbl_1_data_D768, self, lbl_1_data_D4DC);
    setHandler(self->onQuitClick, lbl_1_data_D768, self, lbl_1_data_D4E8);
    self->nextPage = -1;
    return self;
}

// RaceEndMenuPage destructor
RaceEndMenuPage* WWRaceEndPage_destroy(RaceEndMenuPage* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI10PushButtonFv(&self->quitButton, -1);
        UI::FriendsButton* friendsButton = &self->friendsButton;
        if (friendsButton != 0) {
            __dt__Q22UI10PushButtonFv(friendsButton, 0);
        }
        __dt__Q22UI10PushButtonFv(&self->continueButton, -1);
        __dt__Q22UI15LayoutUIControlFv(&self->playerCount, -1);
        __dt__Q22UI26ControlsManipulatorManagerFv(&self->inputManager, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// RaceEndMenuPage::onInit
void WWRaceEndPage_onInit(RaceEndMenuPage* self) {
    createFriendList__Q22UI7SectionFv(UI::SectionMgr::sInstance->currentSection);
    bool isTwoPlayers = hasTwoPlayers();
    self->inputManager.setGlobalHandlers(1, isTwoPlayers);
    self->setManipulatorManager(&self->inputManager);
    self->initControlGroup(4);
    self->addControl(0, &self->playerCount, 0);
    {
        UI::ControlLoader loader(&self->playerCount);
        loader.load("control", "WifiConnectNum", "ConnectNum", 0);
    }
    self->addControl(1, &self->continueButton, 0);
    s32 section = UI::SectionMgr::sInstance->getSectionId();
    if (section >= 0x68 && 0x69 >= section) goto race;
    if (section >= 0x6c && 0x6d >= section) goto battle;
    goto continueLoaded;
race:
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(&self->continueButton, "button", "AfterMenuWifi", "ButtonContinueRace", 1, 0, false);
    goto continueLoaded;
battle:
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(&self->continueButton, "button", "AfterMenuWifi", "ButtonContinueBattle", 1, 0, false);
continueLoaded:
    PushButton_setFrontHandler(&self->continueButton, &self->onContinueClick, 0);
    self->addControl(2, &self->friendsButton, 0);
    loadFriendsButton(&self->friendsButton);
    PushButton_setFrontHandler(&self->friendsButton, &self->onFriendsClick, 0);
    self->addControl(3, &self->quitButton, 0);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(&self->quitButton, "button", "AfterMenuWifi", "ButtonQuit", 1, 0, false);
    PushButton_setFrontHandler(&self->quitButton, &self->onQuitClick, 0);
    selectInitial__Q22UI10PushButtonFUl(&self->continueButton, 0);
}

// RaceEndMenuPage::onActivate
void WWRaceEndPage_onActivate(RaceEndMenuPage* self) {
    if (self->direction != 0) {
        return;
    }
    s32 section = UI::SectionMgr::sInstance->getSectionId();
    if ((section >= 0x68 && 0x69 >= section) || (section >= 0x6c && 0x6d >= section)) {
        System::RaceConfig::spInstance->update();
        FriendStatusButtonRaceAfter_updateStatus(&self->friendsButton);
        if (self->friendsButton.isHidden) {
            setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(&self->inputManager, 2);
        } else {
            setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(&self->inputManager, 1);
        }
        if (Net::NetManager::spInstance->getRoom().connectedConsoles >= 2) {
            UI::Text::Info info;
            info.numbers[0] = Net::NetManager::spInstance->getRoom().playerCount;
            self->playerCount.setMessage(0x407, &info);
        } else {
            self->playerCount.resetMsg();
        }
    }
}

// RaceEndMenuPage::beforeEntranceAnimations
void WWRaceEndPage_beforeEntranceAnimations(RaceEndMenuPage* self) {
    self->nextPage = -1;
    self->isDecided = false;
}

// RaceEndMenuPage::afterCalc
void WWRaceEndPage_afterControlUpdate(RaceEndMenuPage* self) {
    if (self->state != 4) {
        return;
    }
    if (!self->countDown->hasEnded()) {
        return;
    }
    if (self->isDecided) {
        return;
    }
    if (Net::NetManager::spInstance->getRoom().isNextRaceReady) {
        self->nextPage = -1;
        self->changeSectionBySceneChange(getNextRaceSection(), 0, 0.0f);
    } else {
        self->endStateAnimated(0, 0.0f);
        self->nextPage = 0x48;
    }
    stopCountDown(getCountDownPage());
}

// RaceEndMenuPage::handleContinueClick
void WWRaceEndPage_onContinueRaceClick(RaceEndMenuPage* self, UI::PushButton* button) {
    if (Net::NetManager::spInstance->getRoom().isNextRaceReady) {
        self->nextPage = -1;
        s32 section = -1;
        switch (UI::SectionMgr::sInstance->getSectionId()) {
        case 0x68:
            section = 0x58;
            break;
        case 0x69:
            section = 0x5e;
            break;
        case 0x6c:
            section = 0x59;
            break;
        case 0x6d:
            section = 0x5f;
            break;
        }
        self->changeSectionBySceneChange(section, 0, getAnimationFrameSize__Q22UI10PushButtonCFv(button));
    } else {
        self->endStateAnimated(0, getAnimationFrameSize__Q22UI10PushButtonCFv(button));
        self->nextPage = 0x48;
    }
    self->isDecided = true;
    stopCountDown(getCountDownPage());
}

// RaceEndMenuPage::handleFriendsClick
void WWRaceEndPage_onFriendButtonClick(RaceEndMenuPage* self, UI::PushButton* button) {
    getQuitPage()->reason = 1;
    self->nextPage = 0x47;
    self->endStateAnimated(0, getAnimationFrameSize__Q22UI10PushButtonCFv(button));
    self->isDecided = true;
}

// RaceEndMenuPage::handleQuitClick
void WWRaceEndPage_onQuitClick(RaceEndMenuPage* self, UI::PushButton* button) {
    getQuitPage()->reason = 0;
    self->nextPage = 0x47;
    self->endStateAnimated(0, getAnimationFrameSize__Q22UI10PushButtonCFv(button));
    self->isDecided = true;
}

// RaceEndQuitPage constructor
RaceEndQuitPage* __ct__Q32UI5Pages13WWRaceEndQuitFv(RaceEndQuitPage* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_D694;
    setHandler(self->onYesClick, lbl_1_data_D6F8, self, lbl_1_data_D4F4);
    setHandler(self->onNoClick, lbl_1_data_D6F8, self, lbl_1_data_D500);
    __ct__Q22UI26ControlsManipulatorManagerFv(&self->inputManager);
    __ct__Q22UI15LayoutUIControlFv(&self->message);
    __ct__Q22UI10PushButtonFv(&self->yesButton);
    __ct__Q22UI10PushButtonFv(&self->noButton);
    return self;
}

// RaceEndQuitPage destructor
RaceEndQuitPage* WWRaceEndQuitPage_destroy(RaceEndQuitPage* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI10PushButtonFv(&self->noButton, -1);
        __dt__Q22UI10PushButtonFv(&self->yesButton, -1);
        __dt__Q22UI15LayoutUIControlFv(&self->message, -1);
        __dt__Q22UI26ControlsManipulatorManagerFv(&self->inputManager, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// RaceEndQuitPage::onInit
void WWRaceEndQuitPage_onInit(RaceEndQuitPage* self) {
    self->reason = -1;
    bool isTwoPlayers = hasTwoPlayers();
    self->inputManager.setGlobalHandlers(1, isTwoPlayers);
    setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(&self->inputManager, 2);
    self->setManipulatorManager(&self->inputManager);
    self->initControlGroup(3);
    self->addControl(0, &self->message, 0);
    {
        UI::ControlLoader loader(&self->message);
        loader.load("game_image", "RaceMessageWindow", "MessageWindow", 0);
    }
    self->addControl(1, &self->yesButton, 0);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(&self->yesButton, "button", "AfterMenuEndConfirm", "ButtonConfirmQuit", 1, 0, false);
    PushButton_setFrontHandler(&self->yesButton, &self->onYesClick, 0);
    self->addControl(2, &self->noButton, 0);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(&self->noButton, "button", "AfterMenuEndConfirm", "ButtonConfirmContinue", 1, 0, false);
    PushButton_setFrontHandler(&self->noButton, &self->onNoClick, 0);
    selectInitial__Q22UI10PushButtonFUl(&self->noButton, 0);
}

// RaceEndQuitPage::onFini
void WWRaceEndQuitPage_onDispose(RaceEndQuitPage* self) {
    if (self->isLeaving) {
        while (!Net::NetManager::spInstance->isConnectionStateIdle()) {
            OSSleepTicks((s64)(OS_TIMER_CLOCK / 1000) * 10);
        }
    }
}

// RaceEndQuitPage::onActivate
void WWRaceEndQuitPage_onActivate(RaceEndQuitPage* self) {
    self->nextPage = -1;
    self->isDecided = false;
    self->isLeaving = false;
    switch (self->reason) {
    case 0:
        self->message.setMessage(0x44d, 0);
        self->yesButton.setMessage(0x3ea, 0);
        self->noButton.setMessage(0x3e9, 0);
        break;
    case 1:
        self->message.setMessage(0x457, 0);
        self->yesButton.setMessage(0x454, 0);
        self->noButton.setMessage(0x455, 0);
        break;
    }
    selectInitial__Q22UI10PushButtonFUl(&self->noButton, 0);
}

// RaceEndQuitPage::onDeactivate
void WWRaceEndQuitPage_onDeactivate(RaceEndQuitPage* self) {
    self->reason = -1;
}

// RaceEndQuitPage::afterCalc
void WWRaceEndQuitPage_afterControlUpdate(RaceEndQuitPage* self) {
    if (self->state != 4) {
        return;
    }
    if (!self->countDown->hasEnded()) {
        return;
    }
    if (self->isDecided) {
        return;
    }
    if (Net::NetManager::spInstance->getRoom().isNextRaceReady) {
        self->nextPage = -1;
        self->changeSectionBySceneChange(getNextRaceSection(), 0, 0.0f);
    } else {
        self->endStateAnimated(0, 0.0f);
        self->nextPage = 0x48;
    }
    stopCountDown(getCountDownPage());
}

// RaceEndQuitPage::handleYesClick
void WWRaceEndQuitPage_onYesButtonClick(RaceEndQuitPage* self, UI::PushButton* button) {
    Net::NetManager::spInstance->resetRH1andROOM();
    s32 section = -1;
    switch (UI::SectionMgr::sInstance->getSectionId()) {
    case 0x68:
    case 0x6c:
        switch (self->reason) {
        case 0:
            section = 0x55;
            break;
        case 1:
            section = 0x57;
            break;
        }
        break;
    case 0x69:
    case 0x6d:
        switch (self->reason) {
        case 0:
            section = 0x5b;
            break;
        case 1:
            section = 0x5d;
            break;
        }
        break;
    }
    self->changeSectionBySceneChange(section, 0, getAnimationFrameSize__Q22UI10PushButtonCFv(button));
    self->isDecided = true;
    self->isLeaving = true;
    stopCountDown(getCountDownPage());
}

// RaceEndQuitPage::handleNoClick
void WWRaceEndQuitPage_onNoButtonClick(RaceEndQuitPage* self, UI::PushButton* button) {
    self->nextPage = 0x46;
    self->endStateAnimated(1, getAnimationFrameSize__Q22UI10PushButtonCFv(button));
}

// RaceEndWaitPage constructor
RaceEndWaitPage* __ct__Q32UI5Pages13WWRaceEndWaitFv(RaceEndWaitPage* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_D630;
    __ct__Q22UI18ManipulatorManagerFv(&self->inputManager);
    __ct__Q22UI26SimpleMessageWindowControlFv(&self->message);
    return self;
}

// RaceEndWaitPage destructor
RaceEndWaitPage* WWRaceEndWaitPage_destroy(RaceEndWaitPage* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI26SimpleMessageWindowControlFv(&self->message, -1);
        __dt__Q22UI18ManipulatorManagerFv(&self->inputManager, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// RaceEndWaitPage::onInit
void WWRaceEndWaitPage_onInit(RaceEndWaitPage* self) {
    switch (UI::SectionMgr::sInstance->getSectionId()) {
    case 0x68:
    case 0x6a:
    case 0x6c:
    case 0x6e:
    case 0x70:
    case 0x71:
    case 0x72:
    case 0x73:
        self->inputManager.setGlobalHandlers(1, 0);
        break;
    case 0x69:
    case 0x6b:
    case 0x6d:
    case 0x6f:
    case 0x74:
    case 0x75:
    case 0x76:
    case 0x77:
        self->inputManager.setGlobalHandlers(1, 1);
        break;
    }
    self->setManipulatorManager(&self->inputManager);
    self->initControlGroup(1);
    self->addControl(0, &self->message, 0);
    load__Q22UI26SimpleMessageWindowControlFPCcPCcPCc(&self->message, "control", "SimpleMessageWindow", "SimpleMessageWindow");
    self->message.setMessage(0x401, 0);
    createFriendList__Q22UI7SectionFv(UI::SectionMgr::sInstance->currentSection);
}

// RaceEndWaitPage::onActivate
void WWRaceEndWaitPage_onActivate(RaceEndWaitPage* self) {
    self->step = 0;
    s32 section = UI::SectionMgr::sInstance->getSectionId();
    if (section >= 0x70 && 0x77 >= section) {
        fn_1_13F2A8(self);
        System::RaceConfig::spInstance->update();
    }
}

static inline const System::RacePlayer& getPlayer(const System::RacePlayer* players, u8 index) {
    return players[index];
}

static inline s8 getFriendIndex(u8 player) {
    return UI::SectionMgr::sInstance->globalContext->friendIndices[player];
}

// RaceEndWaitPage::afterCalc
void WWRaceEndWaitPage_afterControlUpdate(RaceEndWaitPage* self) {
    switch (self->step) {
    case 0: {
        UI::SectionMgr* manager = UI::SectionMgr::sInstance;
        s32 section = manager->getSectionId();
        if (section >= 0x68 && 0x6f >= section) goto worldwide;
        if (section >= 0x70 && 0x77 >= section) goto friendRoom;
        break;
    worldwide:
        {
            const Net::RoomInfo& room = Net::NetManager::spInstance->getRoom();
            if (room.connectedConsoles <= 1 || room.isNextRaceReady) {
                s32 next = -1;
                switch (section) {
                case 0x68:
                case 0x6a:
                    next = 0x58;
                    break;
                case 0x69:
                case 0x6b:
                    next = 0x5e;
                    break;
                case 0x6c:
                case 0x6e:
                    next = 0x59;
                    break;
                case 0x6d:
                case 0x6f:
                    next = 0x5f;
                    break;
                }
                manager->setNextSection((UI::SectionId)next, 0);
                self->step = 1;
            }
            break;
        }
    friendRoom:
        {
            const Net::RoomInfo& room = Net::NetManager::spInstance->getRoom();
            if (room.connectedConsoles <= 1 || (room.connectedAids & 1) == 0 || room.isClosing) {
                if (section >= 0x70 && 0x73 >= section) goto onePlayerRoom;
                if (section >= 0x74 && 0x77 >= section) goto twoPlayerRoom;
                goto roomLeft;
            onePlayerRoom:
                manager->setNextSection((UI::SectionId)0x56, 0);
                goto roomLeft;
            twoPlayerRoom:
                manager->setNextSection((UI::SectionId)0x5c, 0);
            roomLeft:
                self->step = 1;
                break;
            }
            if (room.isNextRaceReady) {
                s32 next = -1;
                bool isLast = false;
                switch (section) {
                case 0x70:
                case 0x71:
                case 0x74:
                case 0x75:
                    isLast = manager->globalContext->raceNumber >= 3;
                    break;
                case 0x72:
                case 0x73:
                case 0x76:
                case 0x77:
                    // a room plays the best of three team races
                    isLast = true;
                    if (manager->globalContext->redWins < 2 && manager->globalContext->blueWins < 2) {
                        isLast = false;
                    }
                    break;
                }
                if (isLast) {
                    if (section >= 0x70 && 0x73 >= section) goto onePlayer;
                    if (section >= 0x74 && 0x77 >= section) goto twoPlayers;
                    goto nextKnown;
                onePlayer:
                    next = 0x56;
                    goto nextKnown;
                twoPlayers:
                    next = 0x5c;
                    goto nextKnown;
                }
                switch (section) {
                case 0x70:
                    next = 0x60;
                    break;
                case 0x71:
                    next = 0x61;
                    break;
                case 0x72:
                    next = 0x62;
                    break;
                case 0x73:
                    next = 0x63;
                    break;
                case 0x74:
                    next = 0x64;
                    break;
                case 0x75:
                    next = 0x65;
                    break;
                case 0x76:
                    next = 0x66;
                    break;
                case 0x77:
                    next = 0x67;
                    break;
                }
            nextKnown:
                manager->setNextSection((UI::SectionId)next, 0);
                self->step = 1;
            }
            break;
        }
        break;
    }
    case 1:
        if (self->state == 4 && self->stateTimer > 30) {
            self->endStateAnimated(0, 0.0f);
            UI::SectionMgr::sInstance->requestSceneChange(0, 0xff);
        }
        break;
    }
}

// RaceEndWaitPage::saveRatings
void fn_1_13F2A8(RaceEndWaitPage* self) {
    s32 localPlayer = Net::NetManager::spInstance->getLocalPlayerId(0);
    s32 section = UI::SectionMgr::sInstance->getSectionId();
    if (section >= 0x68 && 0x69 >= section) goto race;
    if (section >= 0x6c && 0x6d >= section) goto battle;
    goto licenseSaved;
race:
    {
        const System::Rating& rating = System::Rating(System::RaceConfig::spInstance->menu.players[(u8)localPlayer].rating);
        System::SaveDataManager::spInstance->getCurrentLicense()->setRaceRating(rating);
    }
    goto licenseSaved;
battle:
    {
        const System::Rating& rating = System::Rating(System::RaceConfig::spInstance->menu.players[(u8)localPlayer].rating);
        System::SaveDataManager::spInstance->getCurrentLicense()->setBattleRating(rating);
    }
licenseSaved:
    bool hasChanged = false;
    for (u32 i = 0; i < 12; i++) {
        if ((u8)i == localPlayer) {
            continue;
        }
        s8 friendIndex = getFriendIndex(i);
        if (friendIndex < 0) {
            continue;
        }
        FriendRecord* record = getFriend__Q22UI10FriendListCFUl(UI::SectionMgr::sInstance->currentSection->friendList, friendIndex);
        s32 id = UI::SectionMgr::sInstance->getSectionId();
        if (id >= 0x68 && 0x69 >= id) goto friendRace;
        if (id >= 0x6c && 0x6d >= id) goto friendBattle;
        goto friendSaved;
    friendRace:
        record->raceRating = System::Rating(System::RaceConfig::spInstance->menu.players[(u8)i].rating).points;
        goto friendSaved;
    friendBattle:
        record->battleRating = System::Rating(System::RaceConfig::spInstance->menu.players[(u8)i].rating).points;
    friendSaved:
        switch (UI::SectionMgr::sInstance->getSectionId()) {
        case 0x68:
        case 0x69:
        case 0x70:
        case 0x71:
        case 0x74:
        case 0x75: {
            s32 localScore = getPlayer(System::RaceConfig::spInstance->menu.players, localPlayer).score - getPlayer(System::RaceConfig::spInstance->race.players, localPlayer).previousScore;
            s32 friendScore = getPlayer(System::RaceConfig::spInstance->menu.players, i).score - getPlayer(System::RaceConfig::spInstance->race.players, i).previousScore;
            if (localScore > friendScore) {
                addWin__Q26System6FriendFv(record);
            } else if (localScore < friendScore) {
                addLoss__Q26System6FriendFv(record);
            }
            break;
        }
        case 0x6c:
        case 0x6d:
        case 0x72:
        case 0x73:
        case 0x76:
        case 0x77: {
            s32 localTeam = getPlayer(System::RaceConfig::spInstance->race.players, localPlayer).team;
            s32 friendTeam = getPlayer(System::RaceConfig::spInstance->race.players, i).team;
            if (localTeam != friendTeam) {
                const s32& winner = UI::SectionMgr::sInstance->globalContext->winningTeam;
                if (localTeam == winner) {
                    addWin__Q26System6FriendFv(record);
                } else if (friendTeam == winner) {
                    addLoss__Q26System6FriendFv(record);
                }
            }
            break;
        }
        }
        hasChanged = true;
    }
    if (hasChanged) {
        saveToRKSYS__Q22UI10FriendListFv(UI::SectionMgr::sInstance->currentSection->friendList);
    }
    notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(UI::SectionMgr::sInstance->saveGhostManager);
}

// HomeButtonBlockPage constructor
HomeButtonBlockPage* __ct__Q32UI5Pages17DisableHomeButtonFv(HomeButtonBlockPage* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_D5CC;
    __ct__Q22UI18ManipulatorManagerFv(&self->inputManager);
    return self;
}

// HomeButtonBlockPage destructor
HomeButtonBlockPage* DisableHomeButtonPage_destroy(HomeButtonBlockPage* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI18ManipulatorManagerFv(&self->inputManager, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// HomeButtonBlockPage::onInit
void DisableHomeButtonPage_onInit(HomeButtonBlockPage* self) {
    self->inputManager.setGlobalHandlers(0, 0);
    self->setManipulatorManager(&self->inputManager);
    self->initControlGroup(0);
}

// HomeButtonBlockPage::isHomeMenuWorking
s32 DisableHomeButtonPage_isHomeMenuWorking() {
    return 3;
}

// HomeButtonBlockPage::getTypeInfo
const void* DisableHomeButtonPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_483C;
}

// RaceEndWaitPage::getTypeInfo
const void* RaceEndWaitPage_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages13WWRaceEndWait;
}

// RaceEndQuitPage::getNextPage
s32 WWRaceEndQuitPage_getNextPage(RaceEndQuitPage* self) {
    return self->nextPage;
}

// RaceEndQuitPage::getTypeInfo
const void* WWRaceEndQuitPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_4834;
}

// RaceEndMenuPage::getNextPage
s32 WWRaceEndPage_getNextPage(RaceEndMenuPage* self) {
    return self->nextPage;
}

// RaceEndMenuPage::getTypeInfo
const void* WWRaceEndPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_4830;
}

// FriendsButton::getTypeInfo
const void* FriendStatusButtonRaceAfter_GetRuntimeTypeInfo() {
    return &lbl_1_bss_482C;
}

// RaceEndCountDownPage::getNextPage
s32 WWRaceEndCountDownPage_getNextPage(RaceEndCountDownPage* self) {
    return self->nextPage;
}

// RaceEndCountDownPage::getTypeInfo
const void* WWRaceEndCountDownPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_4828;
}

void TriggerPtmf_8064FB48(ButtonHandlerCall* self, void* button, u32 player) {
    (self->subject->*(self->function))(button, player);
}

void TriggerPtmf_8064FB78(ButtonHandlerCall* self, void* button, u32 player) {
    (self->subject->*(self->function))(button, player);
}

void* lbl_1_data_D5CC[] = {
    0, 0, (void*)DisableHomeButtonPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)DisableHomeButtonPage_isHomeMenuWorking, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)DisableHomeButtonPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)onActivate__Q22UI4PageFv, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)DisableHomeButtonPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_D630[] = {
    0, 0, (void*)WWRaceEndWaitPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)WWRaceEndWaitPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)WWRaceEndWaitPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)WWRaceEndWaitPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)RaceEndWaitPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_D694[] = {
    0, 0, (void*)WWRaceEndQuitPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)WWRaceEndQuitPage_getNextPage, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)WWRaceEndQuitPage_onInit, (void*)WWRaceEndQuitPage_onDispose,
    (void*)WWRaceEndQuitPage_onActivate, (void*)WWRaceEndQuitPage_onDeactivate, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)WWRaceEndQuitPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)WWRaceEndQuitPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_D6F8[] = {
    0, 0, (void*)TriggerPtmf_8064FB48,
};

void* lbl_1_data_D704[] = {
    0, 0, (void*)WWRaceEndPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)WWRaceEndPage_getNextPage, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)WWRaceEndPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)WWRaceEndPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)WWRaceEndPage_beforeEntranceAnimations, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)WWRaceEndPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)WWRaceEndPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_D768[] = {
    0, 0, (void*)TriggerPtmf_8064FB78, 0,
    0, 0,
};

void* lbl_1_data_D780[] = {
    0, 0, (void*)FriendStatusButtonRaceAfter_destroy, (void*)init__Q22UI10PushButtonFv,
    (void*)update__Q22UI10PushButtonFv, (void*)draw__Q22UI15LayoutUIControlFi, (void*)FriendStatusButtonRaceAfter_onInit, (void*)FriendStatusButtonRaceAfter_onUpdate,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf, (void*)onPlayAnimSound__Q22UI9UIControlFUlUl, (void*)FriendStatusButtonRaceAfter_GetRuntimeTypeInfo, (void*)fn_1_13D7A8,
    (void*)vf30__Q22UI15LayoutUIControlFv, (void*)vf34__Q22UI9UIControlFv, (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc, (void*)onLoad__Q22UI10PushButtonFv,
    (void*)onSelect__Q22UI10PushButtonFUl, (void*)onDeselect__Q22UI10PushButtonFUl, (void*)onClick__Q22UI10PushButtonFUlUl,
};

void* lbl_1_data_D7CC[] = {
    0, 0, (void*)WWRaceEndCountDownPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)WWRaceEndCountDownPage_getNextPage, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)WWRaceEndCountDownPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)WWRaceEndCountDownPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)WWRaceEndCountDownPage_beforeControlUpdate, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)WWRaceEndCountDownPage_GetRuntimeTypeInfo, 0, 0, 0,
    0,
};

TypeInfo lbl_1_bss_4828(&typeInfo__Q22UI4Page);
TypeInfo lbl_1_bss_482C(&typeInfo__Q22UI10PushButton);
TypeInfo lbl_1_bss_4830(&typeInfo__Q22UI4Page);
TypeInfo lbl_1_bss_4834(&typeInfo__Q22UI4Page);
TypeInfo typeInfo__Q32UI5Pages13WWRaceEndWait(&typeInfo__Q22UI4Page);
TypeInfo lbl_1_bss_483C(&typeInfo__Q22UI4Page);
}
