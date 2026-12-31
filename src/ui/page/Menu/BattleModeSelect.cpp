#include <rk_types.h>
#include <system/RaceConfig.hpp>
#include <ui/RuntimeTypeInfo.hpp>

namespace UI {
struct AnimationGroup;

struct UIAnimator {
    void* groups;
    u8 pad04[0xc];
};

struct UIControl {
    virtual void v08();
    virtual void init(); // 0x0c

    u8 pad04[0x78];
    f32 zIdx;           // 0x7c
    u8 isHidden;        // 0x80
    u8 pad81[0x17];
}; // 0x98

struct LayoutUIControl : UIControl {
    void cropMovie(const char* pane, f32 left, f32 right, f32 top, f32 bottom);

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
    u8 titleInfo[0xc4];           // 0x314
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
    s32 unk74;       // 0x74
    u8 pad78[0xd4];
    s32 lastCourse;  // 0x14c
    s32 lastStage;   // 0x150
};

struct Section {
    s32 id;             // 0x00
    u8 pad04[4];
    Page* pages[0xfe];  // 0x08
    void* movieManager; // 0x400
};

struct SectionMgr {
    Section* curSection;   // 0x00
    u8 pad04[0x94];
    SectionParams* params; // 0x98
};

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu; // MenuPage
RuntimeTypeInfo typeInfo__Q32UI5Pages16BattleModeSelect(&typeInfo__Q32UI5Pages4Menu);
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
s32 fn_1_350674();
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
    u8 pad0000[0x9138];
    s32 cpuRule[4];       // 0x9138
    s32 itemRule[4];      // 0x9148
    u8 pad9158[0x10];
    s32 vehicleRule[4];   // 0x9168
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

static inline PushButton* newPushButton() {
    void* button = ::operator new(sizeof(PushButton));
    if (button != 0) {
        button = __ct__Q22UI10PushButtonFv(button);
    }
    return (PushButton*)button;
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

static inline Page* getPage(s32 id) {
    return sInstance__Q22UI10SectionMgr->curSection->pages[id];
}

extern "C" {

static const char sButtonBalloon[] __attribute__((aligned(4))) = "ButtonBalloon\0";
static const char sButtonCoin[] __attribute__((aligned(4))) = "ButtonCoin";
static const char sButtonRuleSetting[] __attribute__((aligned(4))) = "ButtonRuleSetting";

const char* lbl_1_data_26408[] = {
    sButtonBalloon,
    sButtonCoin,
    sButtonRuleSetting,
};

static const s32 sMessageIds[] = {0xcb2, 0xcb3, 0xd93};

Page* BattleModeSelect_getPageById(s32 id) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Menu>(getPage(id));
    return dynamicCast<Page, &typeInfo__Q32UI5Pages16BattleModeSelect>(page);
}

void BattleModeSelect_onInit(MenuPage* self) {
    self->activePlayerBitfield = 1;
    self->playerBitfield = 1;
    setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(self->getManipulatorManager(), 2);
    onInit__Q32UI5Pages4MenuFv(self);
}

void* BattleModeSelect_getManipulatorManager(MenuPage* self) {
    return self->inputManager;
}

PushButton* BattleModeSelect_createExternalControl(MenuPage* self, s32 index) {
    if (index == 2) {
        PushButton* button = newPushButton();
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, index, button, 0);
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(button, "button", "RuleSetting", lbl_1_data_26408[index], self->activePlayerBitfield, 0, 0);
        return button;
    } else {
        MovieButton* button = new MovieButton();
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, index, (Button*)button, 0);
        load__Q22UI10PushButtonFPCcPCcPCcUlbb((u8*)button + sizeof(MovieButtonBase), "button", "BattleSelect", lbl_1_data_26408[index], self->activePlayerBitfield, 0, 0);
        ((MovieButtonControls*)button)->cropMovie("black_base", (f32)index * 0.5f, (f32)(index + 1) * 0.5f, 0.0f, 1.0f);
        return (PushButton*)(Button*)button;
    }
}

s32 BattleModeSelect_createControl() {
    return 0;
}

void BattleModeSelect_onActivate(MenuPage* self) {
    onActivate__Q32UI5Pages4MenuFv(self);
    const char* movies[1] = {"thp/battle/battle_select.thp"};
    Menu_loadMovies(self, movies, 1);

    SaveDataManager* saves = spInstance__Q26System15SaveDataManager;
    License* license = (saves->currentLicense >= 0) ? &saves->licenses[(u8)saves->currentLicense] : (License*)0;
    s32 mode = fn_1_350674();

    switch (license->itemRule[mode]) {
    case 0:
        sInstance__Q22UI10SectionMgr->params->unk74 = 2;
        break;
    case 1:
        sInstance__Q22UI10SectionMgr->params->unk74 = 0;
        break;
    case 2:
        sInstance__Q22UI10SectionMgr->params->unk74 = 1;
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

    switch (license->vehicleRule[mode]) {
    case 1:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mItemMode = 1;
        break;
    case 2:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mItemMode = 2;
        break;
    case 0:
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

void BattleModeSelect_afterControlUpdate() {
}

void onButtonClick__Q32UI5Pages16BattleModeSelectFRQ22UI10PushButtonUl(MenuPage* self, PushButton* button) {
    switch (button->buttonId) {
    case -100:
        loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(self, button);
        return;
    case 1:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mBattleType = 1;
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x6b, button);
        break;
    case 0:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mBattleType = 0;
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x6b, button);
        break;
    case 2:
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x77, button);
        return;
    }
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
        static_cast<System::RaceConfig::Settings::ModeFlags>(
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags |
            System::RaceConfig::Settings::MODE_FLAG_TEAMS);
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = 0;
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
        static_cast<System::RaceConfig::Settings::ModeFlags>(
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
            ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
    sInstance__Q22UI10SectionMgr->params->unk60 = 0;
}

void BattleModeSelect_onExternalButtonSelect(MenuPage* self, PushButton* button) {
    s32 id = button->buttonId;
    if (id == -100) {
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, 0, 0);
    } else {
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, sMessageIds[id], 0);
    }
}

void onButtonDeselect__Q32UI5Pages16BattleModeSelectFRQ22UI10PushButtonUl() {
}

void onBackPress__Q32UI5Pages16BattleModeSelectFUl(MenuPage* self) {
    loadPrevPageWithDelay__Q32UI5Pages4MenuFf(self, 0.0f);
}

void BattleModeSelect_onDeactivate(MenuPage* self) {
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id) == 0) {
        Menu_unloadMovies(self);
    }
}

s32 BattleModeSelect_getPlayerBitfield(MenuPage* self) {
    return self->playerBitfield;
}

s32 BattleModeSelect_getActivePlayerBitfield(MenuPage* self) {
    return self->activePlayerBitfield;
}

void BattleModeSelect_setButtonHandlers(MenuPage* self, PushButton* button) {
    PushButton_setFrontHandler(button, self->frontHandler, 0);
    PushButton_setSelectHandler(button, self->selectHandler);
    PushButton_setDeselectHandler(button, self->deselectHandler);
}

void* BattleModeSelect_destroy(u8* self, s32 type) {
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

RuntimeTypeInfo* BattleModeSelect_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages16BattleModeSelect;
}

void* __vt__Q32UI5Pages16BattleModeSelect[] __attribute__((aligned(8))) = {
    0, 0, (void*)BattleModeSelect_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)BattleModeSelect_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)BattleModeSelect_onActivate, (void*)BattleModeSelect_onDeactivate, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)BattleModeSelect_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)BattleModeSelect_GetRuntimeTypeInfo, (void*)BattleModeSelect_onExternalButtonSelect, (void*)BattleModeSelect_getActivePlayerBitfield, (void*)BattleModeSelect_getPlayerBitfield,
    (void*)BattleModeSelect_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)BattleModeSelect_createExternalControl, (void*)BattleModeSelect_createControl, (void*)BattleModeSelect_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
