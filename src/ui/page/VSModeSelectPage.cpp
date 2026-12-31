#include <rk_types.h>
#include <system/RaceConfig.hpp>
#include <ui/RuntimeTypeInfo.hpp>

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
    u8 data[0x24];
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
    u8 pad14[0xc];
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
    u8 pad154[0xd0];
    s32 onlineVehicle; // 0x224
};

struct Section {
    s32 id;             // 0x00
    u8 pad04[4];
    Page* pages[0xfe];  // 0x08
    void* movieManager; // 0x400
};

struct SectionMgr {
    Section* curSection;   // 0x00
    u8 pad04[0x30];
    u8 registeredPads[0x64]; // 0x34
    SectionParams* params; // 0x98

    Page* getPage(s32 id) const { return curSection->pages[id]; }
    Page* getActivePage(s32 id) const { return (*(Section* const volatile*)&curSection)->pages[id]; }
};

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu; // MenuPage
RuntimeTypeInfo typeInfo__Q32UI5Pages12VSModeSelect(&typeInfo__Q32UI5Pages4Menu);
void* __ct__Q22UI10PushButtonFv(void*);
void load__Q22UI10PushButtonFPCcPCcPCcUlbb(void*, const char*, const char*, const char*, s32, s32, s32);
void __dt__Q22UI4PageFv(void*, s32);
void __dt__Q22UI10PushButtonFv(void*, s32);
void PushButton_setFrontHandler(void*, void*, s32);
void PushButton_setSelectHandler(void*, void*);
void PushButton_setDeselectHandler(void*, void*);
void __dt__Q22UI26ControlsManipulatorManagerFv(void*, s32);
void setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void cropMovie__Q22UI15LayoutUIControlFPCcffff(void*, const char*, f32, f32, f32, f32);
void onInit__Q32UI5Pages4MenuFv(MenuPage*);
void onActivate__Q32UI5Pages4MenuFv(MenuPage*);
void setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(LayoutUIControl*, s32, const void*);
s32 IsOnlineSection(s32 section);
u8 GetLocalPlayerCount();
void Menu_loadMovies(MenuPage*, const char* const*, s32);
void Menu_unloadMovies(MenuPage*);
void loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(MenuPage*, s32, void*);
void loadPrevPageWithDelay__Q32UI5Pages4MenuFf(MenuPage*, f32);
void loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(MenuPage*, void*);
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q32UI5Pages4MenuCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void beforeEntranceAnimations__Q32UI5Pages4MenuFv();
void afterEntranceAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q32UI5Pages4MenuFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onResume__Q32UI5Pages4MenuFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
void selectExternObject__Q32UI5Pages4MenuFUl();
void selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton();
void onStartPress__Q32UI5Pages4MenuFUl();
void onControlsInitialized__Q32UI5Pages4MenuFv();
void getTextInfo__Q32UI5Pages4MenuFv();
void onMoviesActivate__Q32UI5Pages4MenuFUl();
}

struct License {
    u8 pad0000[0x9128];
    s32 classRule[4];     // 0x9128
    s32 cpuRule[4];       // 0x9138
    s32 vehicleRule[4];   // 0x9148
    s32 courseRule[4];    // 0x9158
    s32 itemRule[4];      // 0x9168
    s32 raceCountRule[4]; // 0x9178
    u8 pad9188[0x268];
}; // 0x93f0

struct SaveDataManager {
    u8 pad00[0x36];
    s16 currentLicense;  // 0x36
    License licenses[4]; // 0x38
};

extern "C" {
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
extern u8 __vt__Q22UI19CtrlMenuMovieButton[]; // function table of MovieButton
extern u8 __vt__Q22UI20CtrlMenuMovieHandler[]; // function table of MovieButtonBase
}

struct MovieButtonBase {
    void* vtable; // 0x00
    u8 pad04[8];
    u8 unk0c;     // 0x0c
    u8 pad0d[3];
    u32 unk10;    // 0x10
    u32 pad14;
    MovieButtonBase() {
        vtable = __vt__Q22UI20CtrlMenuMovieHandler;
        unk0c = 0;
        unk10 = 0;
    }
}; // 0x18

struct Button {
    void* vtable;
    u8 pad04[0x250];
    Button() { __ct__Q22UI10PushButtonFv(this); }
}; // 0x254

struct MovieButton : MovieButtonBase, Button {
    MovieButton() {
        MovieButtonBase::vtable = __vt__Q22UI19CtrlMenuMovieButton;
        Button::vtable = __vt__Q22UI19CtrlMenuMovieButton + 0x18;
    }
}; // 0x26c

struct MovieButtonControls : MovieButtonBase, LayoutUIControl {};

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

extern "C" {

static const char sButtonIndividual[] __attribute__((aligned(4))) = "ButtonIndividual";
static const char sButtonTeam[] __attribute__((aligned(4))) = "ButtonTeam";
static const char sButtonRuleSetting[] __attribute__((aligned(4))) = "ButtonRuleSetting";

const char* lbl_1_data_27638[] = {
    sButtonIndividual,
    sButtonTeam,
    sButtonRuleSetting,
};

static const s32 sMessageIds[] = {0xd8c, 0xd8b, 0xd92};

Page* VSModeSelect_getPageById(s32 id) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Menu>(getPage(id));
    return dynamicCast<Page, &typeInfo__Q32UI5Pages12VSModeSelect>(page);
}

void VSModeSelect_onInit(MenuPage* self) {
    self->activePlayerBitfield = 1;
    self->playerBitfield = 1;
    setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(self->getManipulatorManager(), 2);
    onInit__Q32UI5Pages4MenuFv(self);
}

void* VSModeSelect_getManipulatorManager(MenuPage* self) {
    return self->inputManager;
}

PushButton* VSModeSelect_createExternalControl(MenuPage* self, s32 index) {
    u8* button;
    if (index != 2) {
        button = (u8*)new MovieButton();
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, index, (Button*)(MovieButton*)button, 0);
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(button + sizeof(MovieButtonBase), "button", "VSSelect", lbl_1_data_27638[index], self->activePlayerBitfield, 0, 0);
        cropMovie__Q22UI15LayoutUIControlFPCcffff(button + sizeof(MovieButtonBase), "black_base", 0.5f * (f32)index, 0.5f * (f32)(index + 1), 0.0f, 1.0f);
        if (button != 0) {
            button += sizeof(MovieButtonBase);
        }
        return (PushButton*)button;
    } else {
        void* memory = ::operator new(sizeof(PushButton));
        if (memory != 0) {
            memory = __ct__Q22UI10PushButtonFv(memory);
        }
        button = (u8*)memory;
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, index, button, 0);
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(button, "button", "RuleSetting", lbl_1_data_27638[index], self->activePlayerBitfield, 0, 0);
        return (PushButton*)button;
    }
}

s32 VSModeSelect_createControl() {
    return 0;
}

void VsMenuPage_onActivate(MenuPage* self) {
    onActivate__Q32UI5Pages4MenuFv(self);
    const char* movies[1] = {"thp/button/indiv_team.thp"};
    Menu_loadMovies(self, movies, 1);

    SaveDataManager* saves = spInstance__Q26System15SaveDataManager;
    License* license = (saves->currentLicense >= 0) ? &saves->licenses[(u8)saves->currentLicense] : (License*)0;
    s32 mode = 0;
    if (GetLocalPlayerCount() >= 2) {
        mode = 2;
    }

    switch (license->vehicleRule[mode]) {
    case 0:
        sInstance__Q22UI10SectionMgr->params->battleVehicles = 2;
        break;
    case 1:
        sInstance__Q22UI10SectionMgr->params->battleVehicles = 0;
        break;
    case 2:
        sInstance__Q22UI10SectionMgr->params->battleVehicles = 1;
        break;
    }

    switch (license->classRule[mode]) {
    case 0:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = 0;
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
        break;
    case 1:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = 1;
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
        break;
    case 2:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = 2;
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
        break;
    case 3:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = 2;
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags |
                System::RaceConfig::Settings::MODE_FLAG_MIRROR);
        break;
    }

    for (u8 i = GetLocalPlayerCount(); i < 12; i++) {
        System::RaceConfig::spInstance->mMenuScenario.mPlayers[i].mPlayerType =
            System::RaceConfig::Player::TYPE_CPU;
    }

    s32 cpuMode = 0;
    switch (license->cpuRule[mode]) {
    case 0:
        cpuMode = 0;
        break;
    case 1:
        cpuMode = 1;
        break;
    case 2:
        cpuMode = 2;
        break;
    default:
        for (u8 i = GetLocalPlayerCount(); i < 12; i++) {
            System::RaceConfig::spInstance->mMenuScenario.mPlayers[i].mPlayerType =
                System::RaceConfig::Player::TYPE_NONE;
        }
        break;
    }
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mCpuMode = cpuMode;

    switch (license->itemRule[mode]) {
    case 1:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mItemMode = 1;
        break;
    case 2:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mItemMode = 2;
        break;
    case 3:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mItemMode = 3;
        break;
    default:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mItemMode = 0;
        break;
    }

    switch (license->raceCountRule[mode]) {
    case 0:
        sInstance__Q22UI10SectionMgr->params->raceCount = 2;
        break;
    case 1:
        sInstance__Q22UI10SectionMgr->params->raceCount = 3;
        break;
    case 2:
        sInstance__Q22UI10SectionMgr->params->raceCount = 4;
        break;
    case 3:
        sInstance__Q22UI10SectionMgr->params->raceCount = 5;
        break;
    case 4:
        sInstance__Q22UI10SectionMgr->params->raceCount = 8;
        break;
    case 5:
        sInstance__Q22UI10SectionMgr->params->raceCount = 10;
        break;
    case 6:
        sInstance__Q22UI10SectionMgr->params->raceCount = 12;
        break;
    case 7:
        sInstance__Q22UI10SectionMgr->params->raceCount = 16;
        break;
    default:
        sInstance__Q22UI10SectionMgr->params->raceCount = 32;
        break;
    }
}

void VSModeSelect_afterControlUpdate() {
}

void onButtonClick__Q32UI5Pages12VSModeSelectFRQ22UI10PushButtonUl(MenuPage* self, PushButton* button) {
    switch (button->buttonId) {
    case -100:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                ~System::RaceConfig::Settings::MODE_FLAG_TEAMS);
        loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(self, button);
        return;
    case 1:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags |
                System::RaceConfig::Settings::MODE_FLAG_TEAMS);
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x6b, button);
        break;
    case 0:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                ~System::RaceConfig::Settings::MODE_FLAG_TEAMS);
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x6b, button);
        break;
    case 2:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                ~System::RaceConfig::Settings::MODE_FLAG_TEAMS);
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x73, button);
        return;
    }
    sInstance__Q22UI10SectionMgr->params->unk60 = 0;
}

void VSModeSelect_onExternalButtonSelect(MenuPage* self, PushButton* button) {
    s32 id = button->buttonId;
    if (id == -100) {
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, 0, 0);
    } else {
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, sMessageIds[id], 0);
    }
}

void onButtonDeselect__Q32UI5Pages12VSModeSelectFRQ22UI10PushButtonUl() {
}

void onBackPress__Q32UI5Pages12VSModeSelectFUl(MenuPage* self) {
    loadPrevPageWithDelay__Q32UI5Pages4MenuFf(self, 0.0f);
}

void VSModeSelect_onDeactivate(MenuPage* self) {
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id) == 0) {
        Menu_unloadMovies(self);
    }
}

s32 VSModeSelect_getPlayerBitfield(MenuPage* self) {
    return self->playerBitfield;
}

s32 VSModeSelect_getActivePlayerBitfield(MenuPage* self) {
    return self->activePlayerBitfield;
}

void VSModeSelect_setButtonHandlers(MenuPage* self, PushButton* button) {
    PushButton_setFrontHandler(button, self->frontHandler, 0);
    PushButton_setSelectHandler(button, self->selectHandler);
    PushButton_setDeselectHandler(button, self->deselectHandler);
}

void* VSModeSelect_destroy(u8* self, s32 type) {
    if (self != 0) {
        __dt__Q22UI26ControlsManipulatorManagerFv(self + 0x430, -1);
        if (self != 0) {
            u8* backButton = self + 0x54;
            if (backButton != 0) {
                __dt__Q22UI10PushButtonFv(backButton, 0);
            }
            __dt__Q22UI4PageFv(self, 0);
        }
        if (type > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

RuntimeTypeInfo* VSModeSelect_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages12VSModeSelect;
}

void* __vt__Q32UI5Pages12VSModeSelect[] __attribute__((aligned(8))) = {
    0, 0, (void*)VSModeSelect_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)VSModeSelect_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)VsMenuPage_onActivate, (void*)VSModeSelect_onDeactivate, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)VSModeSelect_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)VSModeSelect_GetRuntimeTypeInfo, (void*)VSModeSelect_onExternalButtonSelect, (void*)VSModeSelect_getActivePlayerBitfield, (void*)VSModeSelect_getPlayerBitfield,
    (void*)VSModeSelect_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)VSModeSelect_createExternalControl, (void*)VSModeSelect_createControl, (void*)VSModeSelect_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
