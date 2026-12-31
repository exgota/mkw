#include <rk_types.h>
#include <system/RaceConfig.hpp>
#include <ui/RuntimeTypeInfo.hpp>

namespace UI {
struct AnimationGroup;

namespace Text {
struct Info {
    Info();
    u8 pad00[0x24];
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
extern RuntimeTypeInfo typeInfo__Q22UI19CtrlMenuMovieButton; // MovieButton
RuntimeTypeInfo typeInfo__Q32UI5Pages13GPClassSelect(&typeInfo__Q32UI5Pages4Menu);
void* __ct__Q22UI10PushButtonFv(void*);
void load__Q22UI10PushButtonFPCcPCcPCcUlbb(void*, const char*, const char*, const char*, s32, s32, s32);
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void __dt__Q22UI4PageFv(void*, s32);
void __dt__Q22UI10PushButtonFv(void*, s32);
void PushButton_setFrontHandler(void*, void*, s32);
void PushButton_setSelectHandler(void*, void*);
void PushButton_setDeselectHandler(void*, void*);
void __dt__Q22UI26ControlsManipulatorManagerFv(void*, s32);
void setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void playSound__Q22UI4PageFUlUl(Page*, u32, u32);
void cropMovie__Q22UI15LayoutUIControlFPCcffff(void*, const char*, f32, f32, f32, f32);
void onInit__Q32UI5Pages4MenuFv(MenuPage*);
void onActivate__Q32UI5Pages4MenuFv(MenuPage*);
void setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(LayoutUIControl*, s32, const void*);
void createMoviePlayer__Q22UI7SectionFv(Section*);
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
void onControlsInitialized__Q32UI5Pages4MenuFv();
void getTextInfo__Q32UI5Pages4MenuFv();
void onMoviesActivate__Q32UI5Pages4MenuFUl();
}

struct GPClassSelect : MenuPage {
    bool isKartClass;            // 0x6c4
    LayoutUIControl classChange; // 0x6c8
};

struct UnlockFlags {
    u32 flags[2];
};

struct License {
    u8 pad0000[0x8ff8];
    UnlockFlags unlockFlags; // 0x8ff8
    u8 pad9000[0x3f0];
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
s32 get__Q26System11UnlockFlagsCFi(const UnlockFlags*, u32 flag);
u32 getCurrentID__Q22UI10SectionPadCFUl(void* registeredPads, u32 player);
s32 isSelected__Q22UI10PushButtonCFv(PushButton*);
void setPicturePane__Q22UI15LayoutUIControlFPCcPCc(void*, const char*, const char*);
void setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(void*, u32, const void*);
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

// The same button seen through its function tables.
struct MovieLayer {
    virtual void v08();
    virtual void setMovie(s32 layer, s32 movie); // 0x0c
    u8 pad04[0x14];
}; // 0x18

struct MovieControl : MovieLayer, PushButton {};

static inline License* getLicense() {
    SaveDataManager* saves = spInstance__Q26System15SaveDataManager;
    return (saves->currentLicense >= 0) ? &saves->licenses[(u8)saves->currentLicense] : 0;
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

static inline s32 getVehicleClass(GPClassSelect* self, s32 bike, s32 kart) {
    if (self->isKartClass) {
        bike = kart;
    }
    return bike;
}

static inline s32 getMovieTime(GPClassSelect* self) {
    if (self->unk424 == -1) {
        return -1;
    }
    return self->unk20 - self->unk424;
}

static inline MovieControl* castMovie(PushButton* button) {
    return dynamicCast<MovieControl, &typeInfo__Q22UI19CtrlMenuMovieButton>(button);
}

extern "C" {

Page* GPClassSelect_getPageById(s32 id) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Menu>(getPage(id));
    return dynamicCast<Page, &typeInfo__Q32UI5Pages13GPClassSelect>(page);
}

void GPClassSelect_onInit(GPClassSelect* self) {
    if (get__Q26System11UnlockFlagsCFi(&getLicense()->unlockFlags, 52)) {
        self->externControlCount = 4;
    } else {
        self->externControlCount = 3;
    }
    self->hasBackButton = true;
    onInit__Q32UI5Pages4MenuFv(self);
    createMoviePlayer__Q22UI7SectionFv(sInstance__Q22UI10SectionMgr->curSection);
    self->isKartClass = true;
    setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(self->getManipulatorManager(), 1);
}

void* GPClassSelect_getManipulatorManager(MenuPage* self) {
    return self->inputManager;
}

PushButton* GPClassSelect_createExternalControl(GPClassSelect* self, s32 index) {
    static const char sButton50cc[] __attribute__((aligned(4))) = "Button50cc";
    static const char sButton100cc[] __attribute__((aligned(4))) = "Button100cc";
    static const char sButton150cc[] __attribute__((aligned(4))) = "Button150cc";
    static const char sButtonMirror[] __attribute__((aligned(4))) = "ButtonMirror\0\0\0\0";
    const char* names[4] = {sButton50cc, sButton100cc, sButton150cc, sButtonMirror};
    static const char sKinoko1[] __attribute__((aligned(4))) = "kinoko_1";
    static const char sKinoko2[] __attribute__((aligned(4))) = "kinoko_2";
    static const char sKinoko3[] __attribute__((aligned(4))) = "kinoko_3";
    static const char sKinokom[] __attribute__((aligned(4))) = "kinoko_m";
    const char* pictures[4] = {sKinoko1, sKinoko2, sKinoko3, sKinokom};

    u8* button = (u8*)new MovieButton();
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, (Button*)(MovieButton*)button, 0);
    if (get__Q26System11UnlockFlagsCFi(&getLicense()->unlockFlags, 52)) {
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(button + sizeof(MovieButtonBase), "button", "ClassSelect2", names[index], self->activePlayerBitfield, 0, 0);
    } else {
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(button + sizeof(MovieButtonBase), "button", "ClassSelect", names[index], self->activePlayerBitfield, 0, 0);
    }
    cropMovie__Q22UI15LayoutUIControlFPCcffff(button + sizeof(MovieButtonBase), "black_base", 1.0f / 6.0f * (f32)index, 1.0f / 6.0f * (f32)(index + 1), 0.0f, 1.0f);
    setPicturePane__Q22UI15LayoutUIControlFPCcPCc(button + sizeof(MovieButtonBase), "kinoko_set_p", pictures[index]);
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(button + sizeof(MovieButtonBase), index + 3006, 0);
    if (button != 0) {
        button += sizeof(MovieButtonBase);
    }
    return (PushButton*)button;
}

UIControl* GPClassSelect_createControl(GPClassSelect* self, s32 index) {
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->classChange, 0);
    UI::ControlLoader loader(&self->classChange);
    const char* animations[2] = {0, 0};
    loader.load("control", "ClassChange", "ClassChange", animations);
    return &self->classChange;
}

void GPClassSelect_onActivate(GPClassSelect* self) {
    onActivate__Q32UI5Pages4MenuFv(self);
    const char* movies[1] = {"thp/button/class_top.thp"};
    Menu_loadMovies(self, movies, 1);
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
        static_cast<System::RaceConfig::Settings::ModeFlags>(
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
            ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
    License* license = getLicense();
    bool isHidden = false;
    if (!get__Q26System11UnlockFlagsCFi(&license->unlockFlags, 30) && !get__Q26System11UnlockFlagsCFi(&license->unlockFlags, 31)) {
        isHidden = true;
    }
    self->classChange.isHidden = isHidden;
}

void GPClassSelect_afterControlUpdate(GPClassSelect* self) {
    UI::Text::Info info;
    if ((s32)(getCurrentID__Q22UI10SectionPadCFUl(&sInstance__Q22UI10SectionMgr->registeredPads, 0) & 0xf) != 4) {
        info.messageIds[0] = 0x901;
    } else {
        info.messageIds[0] = 0x902;
    }
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(&self->classChange, 3012, &info);
}

void onButtonClick__Q32UI5Pages13GPClassSelectFRQ22UI10PushButtonUl(GPClassSelect* self, PushButton* button) {
    s32 vehicles[6] = {0, 1, 2, 2, 2, 2};
    bool isMirror[6] = {false, false, false, true, false, false};
    s32 engineClasses[6] = {0, 1, 2, 2, 0, 1};
    s32 cpuModes[6] = {0, 1, 2, 2, 0, 1};

    s32 id = button->buttonId;
    if (id == -100) {
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
        loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(self, button);
    } else {
        sInstance__Q22UI10SectionMgr->params->battleVehicles = vehicles[id];
        System::RaceConfig* config = System::RaceConfig::spInstance;
        if (isMirror[id]) {
            config->mMenuScenario.mSettings.mModeFlags =
                static_cast<System::RaceConfig::Settings::ModeFlags>(
                    config->mMenuScenario.mSettings.mModeFlags |
                    System::RaceConfig::Settings::MODE_FLAG_MIRROR);
        } else {
            config->mMenuScenario.mSettings.mModeFlags =
                static_cast<System::RaceConfig::Settings::ModeFlags>(
                    config->mMenuScenario.mSettings.mModeFlags &
                    ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
        }
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = engineClasses[id];
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mCpuMode = cpuModes[id];
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x6b, button);
    }
}

void GPClassSelect_onExternalButtonSelect(GPClassSelect* self, PushButton* button) {
    s32 id = button->buttonId;
    if (id == -100) {
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, 0, 0);
    } else {
        s32 messages[6] = {3060, 3061, 3062, 3063, 3064, 3065};
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, messages[id], 0);
    }
}

void onButtonDeselect__Q32UI5Pages13GPClassSelectFRQ22UI10PushButtonUl() {
}

void onBackPress__Q32UI5Pages13GPClassSelectFUl(GPClassSelect* self) {
    loadPrevPageWithDelay__Q32UI5Pages4MenuFf(self, 0.0f);
}

void GPClassSelect_onDeactivate(GPClassSelect* self) {
    Menu_unloadMovies(self);
}

void GPClassSelect_onStartPress(GPClassSelect* self, s32 player) {
    License* license = getLicense();
    if (!get__Q26System11UnlockFlagsCFi(&license->unlockFlags, 30) && !get__Q26System11UnlockFlagsCFi(&license->unlockFlags, 31)) {
        return;
    }
    self->isKartClass = !self->isKartClass;
    playSound__Q22UI4PageFUlUl(self, self->isKartClass ? 21 : 20, -1);

    if (get__Q26System11UnlockFlagsCFi(&license->unlockFlags, 30)) {
        s32 id = getVehicleClass(self, 4, 0);
        self->externControls[0]->buttonId = id;
        setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(self->externControls[0], id + 3006, 0);
        if (getMovieTime(self) >= 0) {
            self->externControls[0]->cropMovie("black_base", 1.0f / 6.0f * (f32)id, 1.0f / 6.0f * (f32)(id + 1), 0.0f, 1.0f);
            castMovie(self->externControls[0])->setMovie(0, 0);
            castMovie(self->externControls[0])->setMovie(1, 0);
        }
    }

    if (get__Q26System11UnlockFlagsCFi(&license->unlockFlags, 31)) {
        s32 id = self->isKartClass ? 1 : 5;
        self->externControls[1]->buttonId = id;
        setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(self->externControls[1], id + 3006, 0);
        if (getMovieTime(self) >= 0) {
            self->externControls[1]->cropMovie("black_base", 1.0f / 6.0f * (f32)id, 1.0f / 6.0f * (f32)(id + 1), 0.0f, 1.0f);
            castMovie(self->externControls[1])->setMovie(0, 0);
            castMovie(self->externControls[1])->setMovie(1, 0);
        }
    }

    for (s32 i = 0; i < self->externControlCount; i++) {
        if (isSelected__Q22UI10PushButtonCFv(self->externControls[i])) {
            self->selectButton(self->externControls[i], player);
        }
    }
}

s32 GPClassSelect_getPlayerBitfield(MenuPage* self) {
    return self->playerBitfield;
}

s32 GPClassSelect_getActivePlayerBitfield(MenuPage* self) {
    return self->activePlayerBitfield;
}

void GPClassSelect_setButtonHandlers(MenuPage* self, PushButton* button) {
    PushButton_setFrontHandler(button, self->frontHandler, 0);
    PushButton_setSelectHandler(button, self->selectHandler);
    PushButton_setDeselectHandler(button, self->deselectHandler);
}

void* GPClassSelect_destroy(u8* self, s32 type) {
    if (self != 0) {
        __dt__Q22UI15LayoutUIControlFv(self + 0x6c8, -1);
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

RuntimeTypeInfo* GPClassSelect_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages13GPClassSelect;
}

void* __vt__Q32UI5Pages13GPClassSelect[] = {
    0, 0, (void*)GPClassSelect_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)GPClassSelect_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)GPClassSelect_onActivate, (void*)GPClassSelect_onDeactivate, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)GPClassSelect_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)GPClassSelect_GetRuntimeTypeInfo, (void*)GPClassSelect_onExternalButtonSelect, (void*)GPClassSelect_getActivePlayerBitfield, (void*)GPClassSelect_getPlayerBitfield,
    (void*)GPClassSelect_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)GPClassSelect_onStartPress,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)GPClassSelect_createExternalControl, (void*)GPClassSelect_createControl, (void*)GPClassSelect_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
