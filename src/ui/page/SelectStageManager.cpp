// Page without controls of its own that leads online players from one race to the next: it waits for everybody's
// selection data, opens the vote pages with a common countdown and sets up the next race.
// Class layouts adapted from Pulsar (MIT License, Copyright (c) 2023 MelgMKW)

#include <rk_types.h>
#include <system/RaceConfig.hpp>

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

namespace Util {

struct Random {
    Random();
    ~Random();
    u32 nextU32(u32 limit);

    u64 state; // 0x00
    u8 pad08[0x10];
}; // 0x18

} // namespace Util

namespace System {

struct License {
    u8 pad0000[0x9014];
    Rating raceRating;   // 0x9014
    Rating battleRating; // 0x901c
    u8 pad9024[0x3cc];
}; // 0x93f0

struct SaveDataManager {
    License* getLicense(u8 index) { return &licenses[index]; }
    License* getCurrentLicense() { return currentLicense >= 0 ? getLicense(currentLicense) : 0; }

    u8 pad00[0x36];
    s16 currentLicense;  // 0x36
    License licenses[4]; // 0x38

    static SaveDataManager* spInstance;
};

} // namespace System

namespace Net {

enum OnlineMode {
    ONLINE_MODE_PUBLIC_VS = 1,
    ONLINE_MODE_PUBLIC_BATTLE = 2,
    ONLINE_MODE_ROOM_VS = 3,
    ONLINE_MODE_ROOM_BATTLE = 4
};

struct ConsoleInfo {
    u8 playerCount; // 0x00
    u8 pad01[3];
}; // 0x04

struct MatchMakingInfo {
    u8 pad00[8];
    u32 connectedConsoleCount; // 0x08
    u32 playerCount;           // 0x0c
    u32 aidBitmap;             // 0x10
    u8 pad14[0xc];
    u8 localPlayerCount;       // 0x20
    u8 myAid;                  // 0x21
    u8 hostAid;                // 0x22
    ConsoleInfo consoles[12];  // 0x23
    u8 pad53[5];
}; // 0x58

struct NetManager {
    void resetRH1andROOM();
    void updateAidMapping();
    bool isConnectionStateIdle() const;

    const MatchMakingInfo& getInfo() const { return infos[currentInfo]; }
    bool hasNoHost() const {
        const MatchMakingInfo& info = getInfo();
        bool result = true;
        if (info.connectedConsoleCount > 1 && (info.aidBitmap & 1)) {
            result = false;
        }
        return result;
    }
    u8 getHostAid() const { return infos[currentInfo].hostAid; }
    bool isAlone() const { return getInfo().connectedConsoleCount <= 1; }
    bool isAidConnected(u8 aid) const { return (1 << aid) & getInfo().aidBitmap; }
    bool isLocalAid(u8 aid) const { return aid == getInfo().myAid; }
    u8 getPlayerCount(u8 aid) const { return isLocalAid(aid) ? getInfo().localPlayerCount : getInfo().consoles[aid].playerCount; }
    u8 getAid(s32 player) const {
        if (player >= 0 && player < 12) {
            return aids[player];
        }
        return 0xff;
    }

    u8 pad0000[0x38];
    MatchMakingInfo infos[2]; // 0x0038
    u8 pad00e8[0x291c - 0xe8];
    s32 currentInfo;          // 0x291c
    u8 aids[12];              // 0x2920

    static NetManager* spInstance;
};

struct SelectPlayerData {
    s16 gridPosition; // 0x00
    u16 score;        // 0x02
};

struct SELECTHandler {
    static void createInstance(OnlineMode mode);
    void initPackets();
    bool hasAllSELECTPackets() const;
    bool isPrepared() const;
    u32 getSelectId() const;
    s32 getWinningCourse() const;
    s32 getEngineClass() const;
    s32 getBattleType() const;
    s32 getTeam(u32 aid, u32 hudSlotId) const;
    u32 getCharacterId(u8 aid, u32 hudSlotId) const;
    u32 getKartId(u8 aid, u32 hudSlotId) const;
    const SelectPlayerData* getPlayerData(u8 aid, u32 hudSlotId) const;
    s32 getStarRank(u8 aid, u32 hudSlotId) const;

    static SELECTHandler* spInstance;
};

struct UserPacket {
    u64 friendKey; // 0x00
    u8 pad08[8];
    u16 vr;              // 0x10
    u16 br;              // 0x12
    u8 pad14;
    u8 country;          // 0x15
    u8 pad16[0xaa];
}; // 0xc0

struct USERHandler {
    bool areAllMiisReady() const;

    u8 pad000[0x170];
    UserPacket packets[12]; // 0x170

    static USERHandler* spInstance;
};

struct FriendStorage;

} // namespace Net

namespace UI {

namespace Text {
struct Info;
}

struct MiiGroup {
    u8 pad00[0x98];
}; // 0x98

struct UIControl {
    void* vtable; // 0x00
    u8 pad04[0x94];
}; // 0x98

struct LayoutUIControl : UIControl {
    u8 pad98[0xdc];
}; // 0x174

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
    Page* pages[0xfe]; // 0x008
    u8 pad400[4];
    void* friendList;  // 0x404
};

struct RaceSeries {
    s32 raceNumber;    // 0x00
    s32 engineClass;   // 0x04
    s8 friendIds[12];  // 0x08
    s32 teams[12][2];  // 0x14
};

struct GlobalContext {
    u8 pad000[0x188];
    MiiGroup raceMiis;   // 0x188
    u8 pad220[0x18];
    MiiGroup playerMiis; // 0x238
    RaceSeries series;   // 0x2d0
    u8 pad344[0x48];
    u32 countries[12];   // 0x38c
};

struct SectionMgr {
    void setNextSection(SectionId section, u32 animation);
    void requestSceneChange(s32 delay, u32 colour);

    GlobalContext* getGlobalContext() const { return globalContext; }
    s32 getSectionId() const { return currentSection->id; }

    Section* currentSection;      // 0x00
    u8 pad04[0x94];
    GlobalContext* globalContext; // 0x98

    static SectionMgr* sInstance;
};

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

typedef void (HandlerTarget::*MessageBoxFunction)(void*);

struct MessageBoxHandlerCall {
    void* vtable;
    HandlerTarget* subject;
    MessageBoxFunction function;
};

struct CountDown {
    f32 remaining;  // 0x00
    bool isRunning; // 0x04
    u8 pad05[7];
}; // 0x0c

struct CountDownTimerControl : UI::LayoutUIControl {
    u8 pad174[8];
}; // 0x17c

struct PlayerInfo {
    u8 aid;       // 0x00
    u8 hudSlotId; // 0x01
    u8 pad02[2];
    s32 team;     // 0x04
    u16 vr;       // 0x08
    u16 br;       // 0x0a
}; // 0x0c

enum SelectState {
    SELECT_STATE_RECEIVE,
    SELECT_STATE_LOAD_MIIS,
    SELECT_STATE_SHOW_PLAYERS,
    SELECT_STATE_SELECT_KART,
    SELECT_STATE_SELECT_COURSE,
    SELECT_STATE_VOTES,
    SELECT_STATE_DISCONNECTED,
    SELECT_STATE_DISCONNECT,
    SELECT_STATE_MESSAGE
};

struct SelectStageManager : UI::Page {
    s32 getEngineClass() const {
        s32 section = UI::SectionMgr::sInstance->getSectionId();
        if ((section >= 0x60 && 0x61 >= section) || (section >= 0x64 && 0x65 >= section) || section == 0x58 || section == 0x5e) {
            return engineClass;
        }
        return 0;
    }
    s32 getBattleType() const {
        s32 section = UI::SectionMgr::sInstance->getSectionId();
        if ((section >= 0x62 && 0x63 >= section) || (section >= 0x66 && 0x67 >= section) || section == 0x59 || section == 0x5f) {
            return battleType;
        }
        return 2;
    }
    s32 getPlayerIndex(u32 aid, u32 hudSlotId) const {
        for (s32 i = 0; i < playerCount; i++) {
            if (aid == players[i].aid && hudSlotId == players[i].hudSlotId) {
                return i;
            }
        }
        return -1;
    }

    Handler onMessageBoxClick;           // 0x044
    UI::ManipulatorManager inputManager; // 0x058
    s32 selectState;                     // 0x068
    CountDown countDown;                 // 0x06c
    CountDownTimerControl timer;         // 0x078
    PlayerInfo players[12];              // 0x1f4
    s32 playerCount;                     // 0x284
    s32 engineClass;                     // 0x288
    s32 battleType;                      // 0x28c
    UI::MiiGroup miis;                   // 0x290
}; // 0x328

struct BusyPage : UI::Page {
    virtual void reset();
    virtual void setMessage(s32 message, const UI::Text::Info* info);
};

struct MessageBoxPage : UI::Page {
    virtual void reset();
    virtual void setMessage(s32 message, const UI::Text::Info* info);

    u8 pad044[0x144];
    Handler* clickHandler; // 0x188
};

struct RatingsPage : UI::Page {
    u8 pad0044[0x18e4];
    void setCountDown(CountDown* newCountDown) { countDown = newCountDown; }

    CountDown* countDown; // 0x1928
};

struct CupSelectPage : UI::Page {
    u8 pad0044[0x2398];
    void setCountDown(CountDown* newCountDown) { countDown = newCountDown; }

    CountDown* countDown; // 0x23dc
};

struct CourseSelectPage : UI::Page {
    u8 pad044[0x680];
    void setCountDown(CountDown* newCountDown) { countDown = newCountDown; }

    CountDown* countDown; // 0x6c4
};

struct BattleCupSelectPage : UI::Page {
    u8 pad0044[0x1714];
    void setCountDown(CountDown* newCountDown) { countDown = newCountDown; }

    CountDown* countDown; // 0x1758
};

struct PlayerListPage;

extern "C" {
extern const TypeInfo typeInfo__Q22UI4Page;
extern const TypeInfo typeInfo__Q32UI5Pages10AutoEnding; // BusyPage
extern const TypeInfo typeInfo__Q32UI5Pages10MessageBox;
extern const TypeInfo typeInfo__Q32UI5Pages10AutoEnding; // BusyPage
extern const TypeInfo typeInfo__Q32UI5Pages13ModelRenderer; // PlayerListPage
extern const TypeInfo typeInfo__Q32UI5Pages2VR; // RatingsPage
extern TypeInfo typeInfo__Q32UI5Pages14SELECTStageMgr;       // SelectStageManager
extern const TypeInfo typeInfo__Q32UI5Pages4Menu; // MenuPage
extern const TypeInfo typeInfo__Q32UI5Pages12CourseSelect; // CourseSelectPage
extern const TypeInfo typeInfo__Q32UI5Pages9CupSelect; // CupSelectPage
extern Net::FriendStorage* lbl_1_bss_4A30;

extern void* lbl_1_data_DACC[];
extern void* lbl_1_data_DB30[];

void __ct__Q22UI4PageFv(void*);
void __dt__Q22UI4PageFv(void*, s32);
void __ct__Q22UI18ManipulatorManagerFv(void*);
void __dt__Q22UI18ManipulatorManagerFv(void*, s32);
UI::MiiGroup* __ct__Q22UI8MiiGroupFv(UI::MiiGroup*);
void __dt__Q22UI8MiiGroupFv(UI::MiiGroup*, s32);
void init__Q22UI8MiiGroupFllPQ23EGG4Heap(UI::MiiGroup*, u32 count, u32 bufferCount, void* heap);
void* getMii__Q22UI8MiiGroupFl(UI::MiiGroup*, u32 index);
void deleteMii__Q22UI8MiiGroupFl(UI::MiiGroup*, u32 index);
void loadDefaultMii__Q22UI8MiiGroupFlUs(UI::MiiGroup*, u32 index, u8 id);                                  // a random Mii of the console
void loadPlayerMii__Q22UI8MiiGroupFllUs(UI::MiiGroup*, u32 index, u8 aid, u32 hudSlotId);                        // the Mii an online player sent
void copyMiiFrom__Q22UI8MiiGroupFRCQ22UI8MiiGroupll(UI::MiiGroup*, UI::MiiGroup* source, u32 sourceIndex, u32 index);        // copy a Mii
void copyMiisToRaceConfig__Q22UI13SectionParamsFv(UI::GlobalContext*);
void setRankBMG__Q22UI12OnlineParamsFUcUc(UI::RaceSeries*, u8 player, u8 starRank);
void __ct__Q22UI21CountDownTimerControlFv(CountDownTimerControl*);
void __ct__Q22UI9CountDownFv(CountDown*);
void __dt__Q22UI9CountDownFv(CountDown*, s32);
void setInitial__Q22UI9CountDownFf(CountDown*, f32 seconds);
void update__Q22UI9CountDownFv(CountDown*);
void __dt__Q22UI21CountDownTimerControlFv(CountDownTimerControl*, s32);
void load__Q22UI21CountDownTimerControlFRQ22UI9CountDown(CountDownTimerControl*, CountDown*);
void fadeIn__Q22UI21CountDownTimerControlFv(CountDownTimerControl*); // flash during the last seconds
void fadeOut__Q22UI21CountDownTimerControlFv(CountDownTimerControl*);
void requestEnd__Q32UI5Pages10ActionLessFv(BusyPage*);              // close
void fn_1_E5404(PlayerListPage*);
void createFriendList__Q22UI7SectionFv(UI::Section*);
BattleCupSelectPage* getPageById__Q32UI5Pages15BattleCupSelectFQ22UI6PageId(s32 pageId);
CourseSelectPage* getPageById__Q32UI5Pages17BattleStageSelectFQ22UI6PageId(s32 pageId);
void saveToRKSYS__Q22UI10FriendListFv(void* friendList);
s32 FriendList_getFriendIdx(void* friendList, const u64* key); // index of a friend or -1
bool FriendList_isFriendStatusLessThan25(void* friendList, s32 index);
void updateFriendData__Q22UI10FriendListFUl(void* friendList, u8 aid);
bool FriendMgr_isBuddyFriend(Net::FriendStorage*, s32 index);

void SELECTStageMgr_onDisconnect(SelectStageManager* self, void* messageBox);
void SELECTStageMgr_setModeTypes(SelectStageManager* self);
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q22UI4PageCFv();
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

static inline void constructHandler(Handler* control, void* vtable, void* subject, HandlerFunctionWords function) {
    u32 address = (u32)control;
    Handler* handler = (Handler*)address;
    *(void**)address = vtable;
    handler->subject = subject;
    handler->function = function;
}

template <class T>
static inline T* castPageWith(UI::Page* page, const TypeInfo* wanted, const TypeInfo*& type) {
    if (page == 0) {
        return 0;
    }
    type = wanted;
    if (page && page->getTypeInfo()->isDerivedFrom(type)) {
        return (T*)page;
    }
    return 0;
}

template <class T>
static inline T* castMenuPage(UI::Page* page, const TypeInfo* wanted) {
    const TypeInfo* type;
    return castPageWith<T>(castPageWith<UI::Page>(page, &typeInfo__Q32UI5Pages4Menu, type), wanted, type);
}

static inline bool isCharacter(u32 character) {
    bool result = false;
    if (character <= 0x2f) {
        result = true;
    }
    return result;
}

static inline bool isVehicle(u32 vehicle) {
    bool result = false;
    if (vehicle <= 0x23) {
        result = true;
    }
    return result;
}

static inline void setMode(System::RaceConfig::Settings::GameMode gameMode) {
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode = gameMode;
}

static inline void setTeamRace(bool isTeamRace) {
    if (isTeamRace) {
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags |
                System::RaceConfig::Settings::MODE_FLAG_TEAMS);
    } else {
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                ~System::RaceConfig::Settings::MODE_FLAG_TEAMS);
    }
}

static inline void setMirror(bool isMirror) {
    if (isMirror) {
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags |
                System::RaceConfig::Settings::MODE_FLAG_MIRROR);
    } else {
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
    }
}

static inline void setEngineClass(s32 engineClass) {
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = engineClass;
}

static inline void setBattleType(s32 battleType) {
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mBattleType = battleType;
}

static inline bool isMiiLoaded(SelectStageManager* self, s32 player) {
    return getMii__Q22UI8MiiGroupFl(&self->miis, player) != 0;
}

static inline void disconnect(SelectStageManager* self) {
    self->selectState = SELECT_STATE_DISCONNECT;
    Net::NetManager::spInstance->resetRH1andROOM();
}

static inline bool isSelection(u32 character, u32 vehicle) {
    bool result = false;
    if (isCharacter(character) && isVehicle(vehicle)) {
        result = true;
    }
    return result;
}

extern "C" {
HandlerFunctionWords lbl_1_data_D840 = {0, -1, (void*)SELECTStageMgr_onDisconnect};

// SelectStageManager constructor
SelectStageManager* __ct__Q32UI5Pages14SELECTStageMgrFv(SelectStageManager* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_DACC;
    constructHandler(&self->onMessageBoxClick, lbl_1_data_DB30, self, lbl_1_data_D840);
    __ct__Q22UI18ManipulatorManagerFv(&self->inputManager);
    __ct__Q22UI9CountDownFv(&self->countDown);
    __ct__Q22UI21CountDownTimerControlFv(&self->timer);
    __ct__Q22UI8MiiGroupFv(&self->miis);
    return self;
}

// SelectStageManager destructor
SelectStageManager* SELECTStageMgr_destroy(SelectStageManager* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI8MiiGroupFv(&self->miis, -1);
        __dt__Q22UI21CountDownTimerControlFv(&self->timer, -1);
        __dt__Q22UI9CountDownFv(&self->countDown, -1);
        __dt__Q22UI18ManipulatorManagerFv(&self->inputManager, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// SelectStageManager::onInit
void SELECTStageMgr_onInit(SelectStageManager* self) {
    UI::SectionMgr::sInstance->getGlobalContext()->series.raceNumber++;
    switch (UI::SectionMgr::sInstance->getSectionId()) {
    case 0x58: case 0x5e:
        Net::SELECTHandler::createInstance(Net::ONLINE_MODE_PUBLIC_VS);
        break;
    case 0x60: case 0x61: case 0x64: case 0x65:
        Net::SELECTHandler::createInstance(Net::ONLINE_MODE_ROOM_VS);
        break;
    case 0x59: case 0x5f:
        Net::SELECTHandler::createInstance(Net::ONLINE_MODE_PUBLIC_BATTLE);
        break;
    case 0x62: case 0x63: case 0x66: case 0x67:
        Net::SELECTHandler::createInstance(Net::ONLINE_MODE_ROOM_BATTLE);
        break;
    }
    Net::SELECTHandler::spInstance->initPackets();
    createFriendList__Q22UI7SectionFv(UI::SectionMgr::sInstance->currentSection);
    self->inputManager.setGlobalHandlers(0, 0);
    self->setManipulatorManager(&self->inputManager);
    self->initControlGroup(1);
    self->addControl(0, &self->timer, 0);
    load__Q22UI21CountDownTimerControlFRQ22UI9CountDown(&self->timer, &self->countDown);
    init__Q22UI8MiiGroupFllPQ23EGG4Heap(&self->miis, 12, 4, 0);
    self->playerCount = 0;
    self->engineClass = 0;
    self->battleType = 2;
}

// SelectStageManager::onDispose
void SELECTStageMgr_onDispose(SelectStageManager* self) {
}

// SelectStageManager::onActivate
void SELECTStageMgr_onActivate(SelectStageManager* self) {
    BusyPage* busyPage = castPage<BusyPage>(UI::SectionMgr::sInstance->currentSection->pages[0x50], &typeInfo__Q32UI5Pages10AutoEnding);
    busyPage->reset();
    switch (UI::SectionMgr::sInstance->getSectionId()) {
    case 0x58: case 0x5e: case 0x60: case 0x61: case 0x64: case 0x65:
        busyPage->setMessage(0x1105, 0);
        break;
    case 0x59: case 0x5f: case 0x62: case 0x63: case 0x66: case 0x67:
        busyPage->setMessage(0x1106, 0);
        break;
    }
    self->addPageLayer(0x50, 0);
    self->selectState = SELECT_STATE_RECEIVE;
    castPageDirect<RatingsPage>(UI::SectionMgr::sInstance->currentSection->pages[0x91], &typeInfo__Q32UI5Pages2VR)->setCountDown(&self->countDown);
    switch (UI::SectionMgr::sInstance->getSectionId()) {
    case 0x58: case 0x5e: case 0x60: case 0x61: case 0x64: case 0x65:
        castMenuPage<CupSelectPage>(UI::SectionMgr::sInstance->currentSection->pages[0x6e], &typeInfo__Q32UI5Pages9CupSelect)->setCountDown(&self->countDown);
        castMenuPage<CourseSelectPage>(UI::SectionMgr::sInstance->currentSection->pages[0x6f], &typeInfo__Q32UI5Pages12CourseSelect)->setCountDown(&self->countDown);
        break;
    case 0x59: case 0x5f: case 0x62: case 0x63: case 0x66: case 0x67:
        getPageById__Q32UI5Pages15BattleCupSelectFQ22UI6PageId(0x78)->setCountDown(&self->countDown);
        getPageById__Q32UI5Pages17BattleStageSelectFQ22UI6PageId(0x79)->setCountDown(&self->countDown);
        break;
    }
}

// SelectStageManager::onDeactivate
void SELECTStageMgr_onDeactivate(SelectStageManager* self) {
}

// SelectStageManager::beforeCalc
void SELECTStageMgr_beforeControlUpdate(SelectStageManager* self) {
    switch (self->selectState) {
    case SELECT_STATE_SELECT_KART:
    case SELECT_STATE_SELECT_COURSE:
        update__Q22UI9CountDownFv(&self->countDown);
        if (self->countDown.remaining < 10.0f) {
            fadeIn__Q22UI21CountDownTimerControlFv(&self->timer);
        }
        break;
    }
}

// SelectStageManager::afterCalc
void SELECTStageMgr_afterControlUpdate(SelectStageManager* self) {
    switch (self->selectState) {
    case SELECT_STATE_RECEIVE: {
        if (self->totalTimer == 600) {
            castPage<BusyPage>(UI::SectionMgr::sInstance->currentSection->pages[0x50], &typeInfo__Q32UI5Pages10AutoEnding)->setMessage(0x106c, 0);
        }
        s32 section = UI::SectionMgr::sInstance->getSectionId();
        bool isLost = false;
        if (!(section >= 0x60 && 0x67 >= section)) {
            if ((section >= 0x58 && 0x59 >= section) || (section >= 0x5e && 0x5f >= section)) {
                isLost = Net::NetManager::spInstance->isAlone();
            }
        } else {
            isLost = true;
            bool hasNoHost = Net::NetManager::spInstance->hasNoHost();
            if (!hasNoHost && Net::NetManager::spInstance->getHostAid() == 0) {
                isLost = false;
            }
        }
        bool isTimeOver = self->totalTimer >= 10800;
        if (isLost || isTimeOver) {
            disconnect(self);
        } else if (Net::SELECTHandler::spInstance->hasAllSELECTPackets() && Net::USERHandler::spInstance->areAllMiisReady() && Net::SELECTHandler::spInstance->isPrepared()) {
            SELECTStageMgr_setModeTypes(self);
            s32 raceSection = UI::SectionMgr::sInstance->getSectionId();
            bool isTeamMissing = false;
            if ((raceSection >= 0x61 && 0x63 >= raceSection) || (raceSection >= 0x65 && 0x67 >= raceSection)) {
                bool hasRed = false;
                bool hasBlue = false;
                for (s32 i = 0; i < self->playerCount; i++) {
                    if (Net::NetManager::spInstance->isAidConnected(self->players[i].aid)) {
                        if (self->players[i].team == 0) {
                            hasRed = true;
                        } else if (self->players[i].team == 1) {
                            hasBlue = true;
                        }
                    }
                }
                isTeamMissing = !(hasRed && hasBlue);
            }
            if (isTeamMissing) {
                disconnect(self);
            } else {
                self->selectState = SELECT_STATE_LOAD_MIIS;
            }
        }
        break;
    }
    case SELECT_STATE_LOAD_MIIS: {
        if (self->totalTimer == 600) {
            castPageDirect<BusyPage>(UI::SectionMgr::sInstance->currentSection->pages[0x50], &typeInfo__Q32UI5Pages10AutoEnding)->setMessage(0x106c, 0);
        }
        bool isLoaded = true;
        for (s32 i = 0; i < self->playerCount; i++) {
            if (!isMiiLoaded(self, i)) {
                isLoaded = false;
                break;
            }
        }
        if (isLoaded) {
            requestEnd__Q32UI5Pages10ActionLessFv(castPageDirect<BusyPage>(UI::SectionMgr::sInstance->currentSection->pages[0x50], &typeInfo__Q32UI5Pages10AutoEnding));
            self->selectState = SELECT_STATE_SHOW_PLAYERS;
        }
        break;
    }
    case SELECT_STATE_DISCONNECT:
        if (Net::NetManager::spInstance->isConnectionStateIdle() == true) {
            requestEnd__Q32UI5Pages10ActionLessFv(castPageDirect<BusyPage>(UI::SectionMgr::sInstance->currentSection->pages[0x50], &typeInfo__Q32UI5Pages10AutoEnding));
            self->selectState = SELECT_STATE_DISCONNECTED;
        }
        break;
    }
}

// SelectStageManager::onRefocus
void SELECTStageMgr_onResume(SelectStageManager* self) {
    switch (self->selectState) {
    case SELECT_STATE_SHOW_PLAYERS: {
        fn_1_E5404(castPage<PlayerListPage>(UI::SectionMgr::sInstance->currentSection->pages[0x7f], &typeInfo__Q32UI5Pages13ModelRenderer));
        s32 section = UI::SectionMgr::sInstance->getSectionId();
        if (!(section >= 0x60 && 0x67 >= section)) {
            if ((section >= 0x58 && 0x59 >= section) || (section >= 0x5e && 0x5f >= section)) {
                self->addPageLayer(0x91, 0);
                self->selectState = SELECT_STATE_SELECT_KART;
            }
        } else if (UI::SectionMgr::sInstance->globalContext->series.raceNumber == 0) {
            self->addPageLayer(0x91, 0);
            self->selectState = SELECT_STATE_SELECT_KART;
        } else {
            s32 page;
            switch (UI::SectionMgr::sInstance->getSectionId()) {
            case 0x60: case 0x61: case 0x64: case 0x65:
                page = 0x6e;
                break;
            case 0x62: case 0x63: case 0x66: case 0x67:
                page = 0x78;
                break;
            }
            self->addPageLayer(page, 0);
            self->selectState = SELECT_STATE_SELECT_COURSE;
        }
        setInitial__Q22UI9CountDownFf(&self->countDown, 30.0f);
        self->countDown.isRunning = true;
        break;
    }
    case SELECT_STATE_SELECT_KART: {
        self->selectState = SELECT_STATE_SELECT_COURSE;
        s32 page;
        switch (UI::SectionMgr::sInstance->getSectionId()) {
        case 0x58: case 0x5e: case 0x60: case 0x61: case 0x64: case 0x65:
            page = 0x6e;
            break;
        case 0x59: case 0x5f: case 0x62: case 0x63: case 0x66: case 0x67:
            page = 0x78;
            break;
        }
        self->addPageLayer(page, 0);
        break;
    }
    case SELECT_STATE_SELECT_COURSE:
        fadeOut__Q22UI21CountDownTimerControlFv(&self->timer);
        self->selectState = SELECT_STATE_VOTES;
        self->addPageLayer(0x92, 0);
        break;
    case SELECT_STATE_DISCONNECTED: {
        MessageBoxPage* messageBox = castPageDirect<MessageBoxPage>(UI::SectionMgr::sInstance->currentSection->pages[0x51], &typeInfo__Q32UI5Pages10MessageBox);
        messageBox->reset();
        messageBox->setMessage(0xfb2, 0);
        messageBox->clickHandler = &self->onMessageBoxClick;
        self->addPageLayer(0x51, 0);
        self->selectState = SELECT_STATE_MESSAGE;
        break;
    }
    }
}

// SelectStageManager::hasTeams
s32 isTeamMode__Q32UI5Pages14SELECTStageMgrCFv(SelectStageManager* self) {
    switch (UI::SectionMgr::sInstance->getSectionId()) {
    case 0x58: case 0x5e: case 0x60: case 0x64:
        return 0;
    case 0x59: case 0x5f: case 0x61: case 0x62: case 0x63: case 0x65: case 0x66: case 0x67:
        return 1;
    }
    return 0;
}

// SelectStageManager::getEngineClass
s32 getEngineClass__Q32UI5Pages14SELECTStageMgrCFv(SelectStageManager* self) {
    return self->getEngineClass();
}

// SelectStageManager::getBattleType
s32 SELECTStageMgr_getBattleType(SelectStageManager* self) {
    return self->getBattleType();
}

// Message id of the rules of the next race.
u32 getInstructionBmgId__Q32UI5Pages14SELECTStageMgrCFv(SelectStageManager* self) {
    switch (UI::SectionMgr::sInstance->getSectionId()) {
    case 0x58: case 0x5e:
        switch (self->getEngineClass()) {
        case 1:
            return 0x10e0;
        case 2:
            return 0x10e1;
        case 3:
            return 0x10e2;
        }
        break;
    case 0x59: case 0x5f:
        switch (self->getBattleType()) {
        case 0:
            return 0x10e3;
        case 1:
            return 0x10e4;
        }
        break;
    case 0x60: case 0x64:
        switch (self->getEngineClass()) {
        case 1:
            return 0x10e5;
        case 2:
            return 0x10e6;
        case 3:
            return 0x10e7;
        }
        break;
    case 0x61: case 0x65:
        switch (self->getEngineClass()) {
        case 1:
            return 0x10e8;
        case 2:
            return 0x10e9;
        case 3:
            return 0x10ea;
        }
        break;
    case 0x62: case 0x66:
        return 0x10e3;
    case 0x63: case 0x67:
        return 0x10e4;
    }
    return 0;
}

// SelectStageManager::getPlayerIndex
s32 getPlayerId__Q32UI5Pages14SELECTStageMgrFUcUc(SelectStageManager* self, u32 aid, u32 hudSlotId) {
    for (s32 i = 0; i < self->playerCount; i++) {
        if (aid == self->players[i].aid && hudSlotId == self->players[i].hudSlotId) {
            return i;
        }
    }
    return -1;
}

// SelectStageManager::prepareRace
void prepareRace__Q32UI5Pages14SELECTStageMgrFv(SelectStageManager* self) {
    Util::Random random;
    Net::NetManager::spInstance->updateAidMapping();
    if (UI::SectionMgr::sInstance->globalContext->series.raceNumber > 0) {
        System::RaceConfig::spInstance->update();
    } else {
        System::RaceConfig::spInstance->clear();
    }
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mSeed1 = Net::SELECTHandler::spInstance->getSelectId();
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode =
        System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_NO_INTRO;
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId =
        static_cast<System::CourseId>(Net::SELECTHandler::spInstance->getWinningCourse());
    switch (UI::SectionMgr::sInstance->getSectionId()) {
    case 0x58: case 0x5e:
        setMode(System::RaceConfig::Settings::GAMEMODE_PUBLIC_VS);
        setTeamRace(false);
        break;
    case 0x60: case 0x64:
        setMode(System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS);
        setTeamRace(false);
        break;
    case 0x61: case 0x65:
        setMode(System::RaceConfig::Settings::GAMEMODE_PRIVATE_VS);
        setTeamRace(true);
        break;
    case 0x59: case 0x5f:
        setMode(System::RaceConfig::Settings::GAMEMODE_PUBLIC_BATTLE);
        setTeamRace(true);
        break;
    case 0x62: case 0x63: case 0x66: case 0x67:
        setMode(System::RaceConfig::Settings::GAMEMODE_PRIVATE_BATTLE);
        setTeamRace(true);
        break;
    }
    switch (UI::SectionMgr::sInstance->getSectionId()) {
    case 0x58: case 0x5e: case 0x60: case 0x61: case 0x64: case 0x65:
        switch (self->getEngineClass()) {
        case 1:
            setEngineClass(1);
            setMirror(false);
            break;
        case 2:
            setEngineClass(2);
            setMirror(false);
            break;
        case 3:
            setEngineClass(2);
            setMirror(true);
            break;
        }
        break;
    case 0x59: case 0x5f:
        setEngineClass(0);
        setMirror(false);
        setBattleType(self->getBattleType());
        break;
    case 0x62: case 0x66:
        setEngineClass(0);
        setMirror(false);
        setBattleType(0);
        break;
    case 0x63: case 0x67:
        setEngineClass(0);
        setMirror(false);
        setBattleType(1);
        break;
    }
    for (s32 i = 0; i < 12; i++) {
        u8 aid = Net::NetManager::spInstance->getAid(i);
        if (aid < 12) {
            u32 character = Net::SELECTHandler::spInstance->getCharacterId(aid, 0);
            u32 vehicle = Net::SELECTHandler::spInstance->getKartId(aid, 0);
            bool isValid = isSelection(character, vehicle);
            u32 hudSlotId;
            // Two players of one console follow each other in the player list.
            if (i > 0 && aid == Net::NetManager::spInstance->getAid(i - 1)) {
                hudSlotId = 1;
            } else {
                hudSlotId = 0;
            }
            s32 index = self->getPlayerIndex(aid, hudSlotId);
            if (isValid) {
                if (Net::NetManager::spInstance->isLocalAid(aid)) {
                    System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mPlayerType =
                        System::RaceConfig::Player::TYPE_REAL_LOCAL;
                    copyMiiFrom__Q22UI8MiiGroupFRCQ22UI8MiiGroupll(&UI::SectionMgr::sInstance->globalContext->raceMiis, &UI::SectionMgr::sInstance->globalContext->playerMiis, hudSlotId, i);
                } else {
                    System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mPlayerType =
                        System::RaceConfig::Player::TYPE_REAL_ONLINE;
                    loadPlayerMii__Q22UI8MiiGroupFllUs(&UI::SectionMgr::sInstance->globalContext->raceMiis, i, aid, hudSlotId);
                }
                u32 playerCharacter = Net::SELECTHandler::spInstance->getCharacterId(aid, hudSlotId);
                if (playerCharacter > 0x2f) {
                    playerCharacter = 0;
                }
                System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mCharacterId =
                    static_cast<System::CharacterId>(playerCharacter);
                u32 playerVehicle = Net::SELECTHandler::spInstance->getKartId(aid, hudSlotId);
                if (playerVehicle > 0x23) {
                    playerVehicle = 1;
                }
                System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mVehicleId =
                    static_cast<System::VehicleId>(playerVehicle);
                const Net::SelectPlayerData* data = Net::SELECTHandler::spInstance->getPlayerData(aid, hudSlotId);
                System::RaceConfig::Player& player = System::RaceConfig::spInstance->mMenuScenario.playerAt(i);
                player.mPrevFinishPos = data->gridPosition;
                player.mPreviousScore = data->score;
                s32 starRank = Net::SELECTHandler::spInstance->getStarRank(aid, hudSlotId);
                setRankBMG__Q22UI12OnlineParamsFUcUc(&UI::SectionMgr::sInstance->getGlobalContext()->series, i, starRank);
                u32 country = Net::NetManager::spInstance->isLocalAid(aid) ? System::SystemManager::sInstance->mMatchingArea : Net::USERHandler::spInstance->packets[aid].country;
                if (country <= 6) {
                    UI::SectionMgr::sInstance->globalContext->countries[i] = country;
                } else {
                    UI::SectionMgr::sInstance->globalContext->countries[i] = 0xf;
                }
            } else {
                System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mPlayerType =
                    System::RaceConfig::Player::TYPE_REAL_ONLINE;
                u32 miiId = random.nextU32(6);
                loadDefaultMii__Q22UI8MiiGroupFlUs(&UI::SectionMgr::sInstance->getGlobalContext()->raceMiis, i, miiId);
                System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mCharacterId =
                    static_cast<System::CharacterId>(0);
                System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mVehicleId =
                    static_cast<System::VehicleId>(1);
                System::RaceConfig::Player& player = System::RaceConfig::spInstance->mMenuScenario.playerAt(i);
                player.mPrevFinishPos = 0;
                player.mPreviousScore = 0;
                setRankBMG__Q22UI12OnlineParamsFUcUc(&UI::SectionMgr::sInstance->getGlobalContext()->series, i, 0);
                UI::SectionMgr::sInstance->globalContext->countries[i] = 0xf;
            }
            if (hudSlotId == 0) {
                switch (UI::SectionMgr::sInstance->getSectionId()) {
                case 0x58: case 0x5e:
                    System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mRating.setPoints(self->players[index].vr);
                    break;
                case 0x59: case 0x5f:
                    System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mRating.setPoints(self->players[index].br);
                    break;
                }
            } else {
                System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mRating.setPoints(5000);
            }
            if (System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                System::RaceConfig::Settings::MODE_FLAG_TEAMS) {
                System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mTeam =
                    static_cast<System::BattleTeam>(self->players[index].team);
            } else {
                System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mTeam =
                    System::BATTLE_TEAM_NONE;
            }
        } else {
            System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mPlayerType =
                System::RaceConfig::Player::TYPE_NONE;
            deleteMii__Q22UI8MiiGroupFl(&UI::SectionMgr::sInstance->globalContext->raceMiis, i);
            UI::SectionMgr::sInstance->globalContext->countries[i] = 0xf;
        }
    }
    copyMiisToRaceConfig__Q22UI13SectionParamsFv(UI::SectionMgr::sInstance->globalContext);
}

// SelectStageManager::updateFriends
void updateOnlineParams__Q32UI5Pages14SELECTStageMgrFv(SelectStageManager* self) {
    void* friendList = UI::SectionMgr::sInstance->currentSection->friendList;
    for (s32 i = 0; i < 12; i++) {
        UI::SectionMgr::sInstance->getGlobalContext()->series.friendIds[i] = -1;
    }
    for (s32 i = 0; i < 12; i++) {
        u8 aid = Net::NetManager::spInstance->getAid(i);
        if (aid < 12 && Net::NetManager::spInstance->isAidConnected(aid) && !Net::NetManager::spInstance->isLocalAid(aid) && !(i > 0 && aid == Net::NetManager::spInstance->getAid(i - 1))) {
            updateFriendData__Q22UI10FriendListFUl(friendList, aid);
            u64 key = Net::USERHandler::spInstance->packets[aid].friendKey;
            s32 friendIndex = FriendList_getFriendIdx(friendList, &key);
            if (friendIndex >= 0 && FriendList_isFriendStatusLessThan25(friendList, friendIndex) && FriendMgr_isBuddyFriend(lbl_1_bss_4A30, friendIndex)) {
                UI::SectionMgr::sInstance->globalContext->series.friendIds[i] = friendIndex;
            }
        }
    }
    saveToRKSYS__Q22UI10FriendListFv(friendList);
}

// SelectStageManager::handleMessageBoxClick
void SELECTStageMgr_onDisconnect(SelectStageManager* self, void* messageBox) {
    switch (UI::SectionMgr::sInstance->getSectionId()) {
    case 0x58: case 0x59: case 0x60: case 0x61: case 0x62: case 0x63:
        UI::SectionMgr::sInstance->setNextSection((UI::SectionId)0x55, 0);
        break;
    case 0x5e: case 0x5f: case 0x64: case 0x65: case 0x66: case 0x67:
        UI::SectionMgr::sInstance->setNextSection((UI::SectionId)0x5b, 0);
        break;
    }
    UI::SectionMgr::sInstance->requestSceneChange(0, 0xff);
}

// SelectStageManager::updatePlayers
void SELECTStageMgr_setModeTypes(SelectStageManager* self) {
    switch (UI::SectionMgr::sInstance->getSectionId()) {
    case 0x58: case 0x5e:
        self->engineClass = Net::SELECTHandler::spInstance->getEngineClass();
        break;
    case 0x59: case 0x5f:
        self->battleType = Net::SELECTHandler::spInstance->getBattleType();
        break;
    case 0x60: case 0x61: case 0x64: case 0x65:
        if (UI::SectionMgr::sInstance->getGlobalContext()->series.raceNumber > 0) {
            self->engineClass = UI::SectionMgr::sInstance->getGlobalContext()->series.engineClass;
        } else {
            self->engineClass = Net::SELECTHandler::spInstance->getEngineClass();
            UI::SectionMgr::sInstance->getGlobalContext()->series.engineClass = self->engineClass;
        }
        break;
    case 0x62: case 0x66:
        self->battleType = 0;
        break;
    case 0x63: case 0x67:
        self->battleType = 1;
        break;
    }
    s32 count = 0;
    for (u32 aid = 0; aid < 12; aid++) {
        u8 playerCount = Net::NetManager::spInstance->getPlayerCount(aid);
        for (u8 hudSlotId = 0; hudSlotId < playerCount; hudSlotId++) {
            self->players[count].aid = aid;
            self->players[count].hudSlotId = hudSlotId;
            if (hudSlotId == 0) {
                if (Net::NetManager::spInstance->isLocalAid(aid)) {
                    self->players[count].vr = System::SaveDataManager::spInstance->getCurrentLicense()->raceRating.getPoints();
                    self->players[count].br = System::SaveDataManager::spInstance->getCurrentLicense()->battleRating.getPoints();
                } else {
                    self->players[count].vr = Net::USERHandler::spInstance->packets[(u8)aid].vr;
                    self->players[count].br = Net::USERHandler::spInstance->packets[(u8)aid].br;
                }
            } else {
                self->players[count].vr = 0xffff;
                self->players[count].br = 0xffff;
            }
            switch (UI::SectionMgr::sInstance->getSectionId()) {
            case 0x58: case 0x5e: case 0x60: case 0x64:
                self->players[count].team = 2;
                break;
            case 0x59: case 0x5f:
                UI::SectionMgr::sInstance->getGlobalContext()->series.teams[(u8)aid][hudSlotId] = Net::SELECTHandler::spInstance->getTeam((u8)aid, hudSlotId);
                self->players[count].team = UI::SectionMgr::sInstance->getGlobalContext()->series.teams[(u8)aid][hudSlotId];
                break;
            case 0x61: case 0x62: case 0x63: case 0x65: case 0x66: case 0x67:
                if (UI::SectionMgr::sInstance->getGlobalContext()->series.raceNumber == 0) {
                    UI::SectionMgr::sInstance->getGlobalContext()->series.teams[(u8)aid][hudSlotId] = Net::SELECTHandler::spInstance->getTeam((u8)aid, hudSlotId);
                }
                self->players[count].team = UI::SectionMgr::sInstance->getGlobalContext()->series.teams[(u8)aid][hudSlotId];
                break;
            }
            if (Net::NetManager::spInstance->isLocalAid(aid)) {
                copyMiiFrom__Q22UI8MiiGroupFRCQ22UI8MiiGroupll(&self->miis, &UI::SectionMgr::sInstance->getGlobalContext()->playerMiis, hudSlotId, count);
            } else {
                loadPlayerMii__Q22UI8MiiGroupFllUs(&self->miis, count, aid, hudSlotId);
            }
            count++;
        }
    }
    self->playerCount = count;
}

// SelectStageManager::getHomeButtonState
s32 SELECTStageMgr_isHomeMenuWorking() {
    return 3;
}

// SelectStageManager::getTypeInfo
const void* SELECTStageMgr_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages14SELECTStageMgr;
}

void SELECTStageMgr_triggerPtmf(MessageBoxHandlerCall* self, void* messageBox) {
    (self->subject->*(self->function))(messageBox);
}

void* lbl_1_data_DACC[] = {
    0, 0, (void*)SELECTStageMgr_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)SELECTStageMgr_isHomeMenuWorking, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)SELECTStageMgr_onInit, (void*)SELECTStageMgr_onDispose,
    (void*)SELECTStageMgr_onActivate, (void*)SELECTStageMgr_onDeactivate, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)SELECTStageMgr_beforeControlUpdate, (void*)SELECTStageMgr_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)SELECTStageMgr_onResume, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)SELECTStageMgr_GetRuntimeTypeInfo,
};

void* lbl_1_data_DB30[] = {
    0, 0, (void*)SELECTStageMgr_triggerPtmf, 0,
};

TypeInfo typeInfo__Q32UI5Pages14SELECTStageMgr(&typeInfo__Q22UI4Page);
}
