// Class layout adapted from Pulsar (GameSource/MarioKartWii/UI/Page/Menu/MainMenu.hpp).
// MIT License, Copyright (c) 2023 MelgMKW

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
    void resetMsg();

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
    virtual void v7c(); virtual void v80(); virtual void v84(); virtual void v88();
    virtual void setButtonHandlers(PushButton* button);        // 0x8c

    void* miis;                   // 0x44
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
    s32 unk60;          // 0x60
    u8 pad64[0x10];
    s32 battleVehicles; // 0x74
    u8 pad78[0xac];
    s32 localPlayerCount; // 0x124
    s32 lastTopMenuButton; // 0x128
    s32 characters[4];  // 0x12c
    s32 vehicles[4];    // 0x13c
    u8 pad14c[0x39c];
    u8 currentMii;      // 0x4e8
};

struct Section {
    s32 id;             // 0x00
    u8 pad04[4];
    Page* pages[0xfe];  // 0x08
    void* movieManager; // 0x400
};

struct SaveGhostManager {
    u8 pad00[0x14];
    bool isLoading; // 0x14
};

struct SectionMgr {
    Section* curSection;   // 0x00
    u8 pad04[0xc];
    s32 lastSectionId;     // 0x10
    u8 pad14[0x20];
    u8 registeredPads[0x5c]; // 0x34
    SaveGhostManager* saveGhostManager; // 0x90
    u8 pad94[4];
    SectionParams* params; // 0x98

    SectionParams* getParams() const { return params; }
    Page* getPage(s32 id) const { return curSection->pages[id]; }
    Page* getActivePage(s32 id) const { return (*(Section* const volatile*)&curSection)->pages[id]; }
};

struct MessageBoxPage : Page {
    virtual void reset();                          // 0x64
    virtual void setText(s32 message, const void* info); // 0x68
};

struct MainMenuPage : MenuPage {
    LayoutUIControl titles[4]; // 0x6c4
    PushButton* buttons[7];    // 0xc94
    PushButton* fileAdminCopy; // 0xcb0
    PushButton* fileAdmin;     // 0xcb4
}; // 0xcb8

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu; // MenuPage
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
    u32 magic;        // 0x00
    u8 pad04[0x12];
    u8 miiId[8];      // 0x16
    u8 pad1e[0x93f0 - 0x1e];

    static const u32 MAGIC = 0x524b5044;
}; // 0x93f0

struct RawLicense {
    u32 magic; // 0x00
    u8 pad04[0x8cc0 - 4];
}; // 0x8cc0

struct RawSave {
    u8 pad00[8];
    RawLicense licenses[4]; // 0x08
};

struct SaveDataManager {
    u8 pad00[0x14];
    RawSave* raw;        // 0x14
    u8 pad18[0x20];
    License licenses[4]; // 0x38
};

struct MiiGroup;

struct AnimationTransform {
    void* transform;
    u8 pad04[0xc];
}; // 0x10

struct AnimationGroup {
    AnimationTransform* transforms; // 0x00
    u8 pad04[0x34];
    s32 state;    // 0x38
    f32 curFrame; // 0x3c
};

extern "C" {
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
RuntimeTypeInfo typeInfo__Q32UI5Pages8MainMenu(&typeInfo__Q32UI5Pages4Menu);
extern RuntimeTypeInfo typeInfo__Q32UI5Pages21MessageBoxTransparent; // MessageBox
extern u8 __vt__Q22UI19CtrlMenuMovieButton[]; // function table of MovieButton
extern u8 __vt__Q22UI20CtrlMenuMovieHandler[]; // function table of MovieButtonBase
void* __ct__Q22UI8MiiGroupFv(void*);
void init__Q22UI8MiiGroupFllPQ23EGG4Heap(void*, s32, s32, void*);
void loadMii__Q22UI8MiiGroupFlPC11RFLCreateID(void*, u32, const u8*);
void createMoviePlayer__Q22UI7SectionFv(Section*);
void setTransitionSound__Q22UI4PageFUlUl(void*, u32, u32);
void initControlGroup__Q22UI9UIControlFUl(void*, u32);
void addControl__Q22UI9UIControlFUlPQ22UI9UIControl(void*, u32, void*);
void resetMsg__Q22UI15LayoutUIControlFv(void*);
void setMiiPane__Q22UI15LayoutUIControlFPCcRCQ22UI8MiiGroupUlUl(void*, const char*, void*, u8, u8);
void __ct__Q22UI13ControlLoaderFPQ22UI15LayoutUIControl(void*, void*);
AnimationGroup* getAnimationGroupById__Q22UI10UIAnimatorFUl(void*, u32);
void playAnimationAtFrame__Q22UI14AnimationGroupFUlf(void*, u32, f32);
u16 GetFrameSize__Q34nw4r3lyt13AnimTransformCFv(void*);
void playAnimationAtPercent__Q22UI14AnimationGroupFUlf(void*, u32, f32);
void SectionParams_resetBattleParams(SectionParams*);
void SectionPad_resetPad(void*, s32);
s32 isCharacterAvailable(s32);
void loadPrevPageWithDelayById__Q32UI5Pages4MenuFQ22UI6PageIdf(MenuPage*, s32, f32);
void loadPrevPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(MenuPage*, s32, void*);
void MenuPage_requestChangeSection(MenuPage*, s32, void*);
void Menu_changeSectionWithDelayById(MenuPage*, s32, f32);
void setClickSoundId__Q22UI10PushButtonFUl(void*, s32);
void __destroy_arr(void*, void (*)(void*, s32), u32, u32);
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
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

struct MovieButtonControls : MovieButtonBase, PushButton {};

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

static const char sControl0[16] = "TopMenuSingle";
static const char sControl1[16] = "TopMenuMulti";
static const char sControl2[16] = "TopMenuMulti";
static const char sControl3[16] = "TopMenuMulti";
static const char sControl4[12] = "TopMenuWifi";
static const char sControl5[12] = "TopMenuWifi";
static const char sControl6[16] = "TopMenuChannel";
static const char sControl7[12] = "FileAdmin";
static const char sVariant0[16] = "ButtonSingle";
static const char sVariant1[16] = "ButtonMulti2P";
static const char sVariant2[16] = "ButtonMulti3P";
static const char sVariant3[16] = "ButtonMulti4P";
static const char sVariant4[16] = "ButtonWifi1P";
static const char sVariant5[16] = "ButtonWifi2P";
static const char sVariant6[20] = "ButtonChannel";
static const char sVariant7[16] = "ButtonFileAdmin";
static const char sTitle0[20] = "TopMenuSingleWaku";
static const char sTitle1[20] = "TopMenuMultiWaku";
static const char sTitle2[16] = "TopMenuWifiWaku";
static const char sTitle3[24] = "TopMenuChannelWaku";

static const s32 sMessageIds[] = {0x7e4, 0x7e5, 0x7e6, 0x7e7, 0x7e8, 0x7e9, 0x7ea, 0x7eb};

static const char sSelectGroup[8] = "Select";
static const char sSelectFree[8] = "Free";
static const char sSelectFreeToSelect[16] = "FreeToSelect";
static const char sSelectSelect[8] = "Select";
static const char sSelectSelectToFree[16] = "SelectToFree";

const char* lbl_1_data_27460[] = {sControl0, sControl1, sControl2, sControl3, sControl4, sControl5, sControl6, sControl7};
const char* lbl_1_data_27480[] = {sVariant0, sVariant1, sVariant2, sVariant3, sVariant4, sVariant5, sVariant6, sVariant7};
const char* sTitles[] = {sTitle0, sTitle1, sTitle2, sTitle3};
const char* sAnimations[8] = {sSelectGroup, sSelectFree, sSelectFreeToSelect, sSelectSelect, sSelectSelectToFree, 0};

void MainMenuPage_initRaceConfig(MainMenuPage* self, s32 count);

Page* MainMenuPage_getPageById(s32 id) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Menu>(getPage(id));
    return dynamicCast<Page, &typeInfo__Q32UI5Pages8MainMenu>(page);
}

void MainMenuPage_onInit(MainMenuPage* self) {
    self->activePlayerBitfield = 1;
    self->playerBitfield = 1;
    void* models = ::operator new(0x98);
    if (models != 0) {
        models = __ct__Q22UI8MiiGroupFv(models);
    }
    self->miis = models;
    init__Q22UI8MiiGroupFllPQ23EGG4Heap(models, 4, 4, 0);
    for (u32 i = 0; i < 4; i++) {
        u8 id = i;
        if (spInstance__Q26System15SaveDataManager->raw->licenses[id].magic == License::MAGIC) {
            loadMii__Q22UI8MiiGroupFlPC11RFLCreateID(self->miis, id, spInstance__Q26System15SaveDataManager->licenses[id].miiId);
        }
    }
    self->hasBackButton = true;
    onInit__Q32UI5Pages4MenuFv(self);
    setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(self->getManipulatorManager(), 2);
    createMoviePlayer__Q22UI7SectionFv(sInstance__Q22UI10SectionMgr->curSection);
    setTransitionSound__Q22UI4PageFUlUl(self, 0, 6);
}

void* MainMenuPage_getManipulatorManager(MainMenuPage* self) {
    return self->inputManager;
}

PushButton* MainMenuPage_createExternalControl(MainMenuPage* self) {
    void* button = ::operator new(sizeof(PushButton));
    if (button != 0) {
        button = __ct__Q22UI10PushButtonFv(button);
    }
    self->fileAdmin = (PushButton*)button;
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, button, 0);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(self->fileAdmin, "button", lbl_1_data_27460[7], lbl_1_data_27480[7], self->activePlayerBitfield, 0, 0);
    self->fileAdminCopy = self->fileAdmin;
    return self->fileAdmin;
}

static inline PushButton* getButton(u8* button) {
    if (button != 0) {
        button += sizeof(MovieButtonBase);
    }
    return (PushButton*)button;
}

LayoutUIControl* MainMenuPage_createControl(MainMenuPage* self, s32 index) {
    LayoutUIControl* title = &self->titles[index];
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, title, 0);
    UI::ControlLoader loader(title);
    loader.load("button", sTitles[index], sTitles[index], sAnimations);
    playAnimationAtFrame__Q22UI14AnimationGroupFUlf(getAnimationGroupById__Q22UI10UIAnimatorFUl(&title->animator, 0), 0, 0.0f);
    switch (index) {
    case 0: {
        initControlGroup__Q22UI9UIControlFUl(title, 1);
        u8* button = (u8*)new MovieButton();
        addControl__Q22UI9UIControlFUlPQ22UI9UIControl(title, 0, getButton(button));
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(button + sizeof(MovieButtonBase), "button", lbl_1_data_27460[0], lbl_1_data_27480[0], 1, 0, 0);
        self->setButtonHandlers(getButton(button));
        ((MovieButtonControls*)button)->buttonId = 0;
        cropMovie__Q22UI15LayoutUIControlFPCcffff(button + sizeof(MovieButtonBase), "black_base", 0.0f, 0.5f, 0.0f, 0.5f);
        self->buttons[0] = getButton(button);
        break;
    }
    case 1: {
        initControlGroup__Q22UI9UIControlFUl(title, 3);
        u8* button = (u8*)new MovieButton();
        addControl__Q22UI9UIControlFUlPQ22UI9UIControl(title, 0, getButton(button));
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(button + sizeof(MovieButtonBase), "button", lbl_1_data_27460[1], lbl_1_data_27480[1], 1, 0, 0);
        self->setButtonHandlers(getButton(button));
        ((MovieButtonControls*)button)->buttonId = 1;
        cropMovie__Q22UI15LayoutUIControlFPCcffff(button + sizeof(MovieButtonBase), "black_base", 0.0f, 0.5f, 0.5f, 0.6666667f);
        self->buttons[1] = getButton(button);
        button = (u8*)new MovieButton();
        addControl__Q22UI9UIControlFUlPQ22UI9UIControl(title, 1, getButton(button));
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(button + sizeof(MovieButtonBase), "button", lbl_1_data_27460[2], lbl_1_data_27480[2], 1, 0, 0);
        self->setButtonHandlers(getButton(button));
        ((MovieButtonControls*)button)->buttonId = 2;
        cropMovie__Q22UI15LayoutUIControlFPCcffff(button + sizeof(MovieButtonBase), "black_base", 0.0f, 0.5f, 0.6666667f, 0.8333333f);
        self->buttons[2] = getButton(button);
        button = (u8*)new MovieButton();
        addControl__Q22UI9UIControlFUlPQ22UI9UIControl(title, 2, getButton(button));
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(button + sizeof(MovieButtonBase), "button", lbl_1_data_27460[3], lbl_1_data_27480[3], 1, 0, 0);
        self->setButtonHandlers(getButton(button));
        ((MovieButtonControls*)button)->buttonId = 3;
        cropMovie__Q22UI15LayoutUIControlFPCcffff(button + sizeof(MovieButtonBase), "black_base", 0.0f, 0.5f, 0.8333333f, 1.0f);
        self->buttons[3] = getButton(button);
        break;
    }
    case 2: {
        initControlGroup__Q22UI9UIControlFUl(title, 2);
        u8* button = (u8*)new MovieButton();
        addControl__Q22UI9UIControlFUlPQ22UI9UIControl(title, 0, getButton(button));
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(button + sizeof(MovieButtonBase), "button", lbl_1_data_27460[4], lbl_1_data_27480[4], 1, 0, 0);
        self->setButtonHandlers(getButton(button));
        ((MovieButtonControls*)button)->buttonId = 4;
        cropMovie__Q22UI15LayoutUIControlFPCcffff(button + sizeof(MovieButtonBase), "black_base", 0.5f, 1.0f, 0.0f, 0.25f);
        self->buttons[4] = getButton(button);
        button = (u8*)new MovieButton();
        addControl__Q22UI9UIControlFUlPQ22UI9UIControl(title, 1, getButton(button));
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(button + sizeof(MovieButtonBase), "button", lbl_1_data_27460[5], lbl_1_data_27480[5], 1, 0, 0);
        self->setButtonHandlers(getButton(button));
        ((MovieButtonControls*)button)->buttonId = 5;
        cropMovie__Q22UI15LayoutUIControlFPCcffff(button + sizeof(MovieButtonBase), "black_base", 0.5f, 1.0f, 0.25f, 0.5f);
        self->buttons[5] = getButton(button);
        break;
    }
    case 3: {
        initControlGroup__Q22UI9UIControlFUl(title, 1);
        u8* button = (u8*)new MovieButton();
        addControl__Q22UI9UIControlFUlPQ22UI9UIControl(title, 0, getButton(button));
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(button + sizeof(MovieButtonBase), "button", lbl_1_data_27460[6], lbl_1_data_27480[6], 1, 0, 0);
        self->setButtonHandlers(getButton(button));
        ((MovieButtonControls*)button)->buttonId = 6;
        cropMovie__Q22UI15LayoutUIControlFPCcffff(button + sizeof(MovieButtonBase), "black_base", 0.5f, 1.0f, 0.5f, 1.0f);
        resetMsg__Q22UI15LayoutUIControlFv(button + sizeof(MovieButtonBase));
        self->buttons[6] = getButton(button);
        break;
    }
    }
    return title;
}

void MainMenuPage_setButtonHandlers(MenuPage* self, PushButton* button) {
    PushButton_setFrontHandler(button, self->frontHandler, 0);
    PushButton_setSelectHandler(button, self->selectHandler);
    PushButton_setDeselectHandler(button, self->deselectHandler);
}

enum SectionId {
    SECTION_55 = 0x55,
    SECTION_56,
    SECTION_57,
    SECTION_5B = 0x5b,
    SECTION_5C,
    SECTION_5D,
    SECTION_7A = 0x7a,
    SECTION_7B,
    SECTION_7C
};

static inline SectionId getLastSectionId() {
    return (SectionId)sInstance__Q22UI10SectionMgr->lastSectionId;
}

void MainMenuPage_onActivate(MainMenuPage* self) {
    self->titleMessageId = 0x7e2;
    System::RaceConfig::spInstance->clear();
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
        static_cast<System::RaceConfig::Settings::ModeFlags>(
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
            ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
    sInstance__Q22UI10SectionMgr->params->localPlayerCount = 1;
    onActivate__Q32UI5Pages4MenuFv(self);
    self->externControls[0]->buttonId = 7;
    const char* movies[1] = {"thp/title/top_menu.thp"};
    Menu_loadMovies(self, movies, 1);
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
        static_cast<System::RaceConfig::Settings::ModeFlags>(
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
            ~System::RaceConfig::Settings::MODE_FLAG_TEAMS);
    for (u8 i = 0; i < 12; i++) {
        System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mPlayerType =
            System::RaceConfig::Player::TYPE_NONE;
        System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mCharacterId =
            static_cast<System::CharacterId>(-1);
        System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mVehicleId =
            static_cast<System::VehicleId>(-1);
        System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mTeam =
            System::BATTLE_TEAM_NONE;
    }
    setMiiPane__Q22UI15LayoutUIControlFPCcRCQ22UI8MiiGroupUlUl(self->fileAdmin, "mii", self->miis, sInstance__Q22UI10SectionMgr->params->currentMii, 2);
    sInstance__Q22UI10SectionMgr->params->unk60 = 0;
    SectionParams_resetBattleParams(sInstance__Q22UI10SectionMgr->params);
    sInstance__Q22UI10SectionMgr->params->battleVehicles = 2;
    if (self->direction == 0) {
        self->addPageLayer(0x55, 0);
    }
    s32 last = sInstance__Q22UI10SectionMgr->params->lastTopMenuButton;
    if (last >= 0 && 8 > last) {
        self->setSelection(self->buttons[last]);
        return;
    }
    switch (getLastSectionId()) {
    case SECTION_55:
    case SECTION_56:
    case SECTION_57:
        self->setSelection(self->buttons[4]);
        break;
    case SECTION_5B:
    case SECTION_5C:
    case SECTION_5D:
        self->setSelection(self->buttons[5]);
        break;
    case SECTION_7A:
    case SECTION_7B:
    case SECTION_7C:
        self->setSelection(self->buttons[6]);
        break;
    default:
        self->setSelection(self->buttons[0]);
        break;
    }
}

void MainMenuPage_afterControlUpdate() {
}

static inline void showMessageBox(MainMenuPage* self) {
    MessageBoxPage* page = dynamicCast<MessageBoxPage, &typeInfo__Q32UI5Pages21MessageBoxTransparent>(getPage(0x4d));
    page->reset();
    page->setText(0x816, 0);
    self->addPageLayer(0x4d, 0);
}

void onButtonClick__Q32UI5Pages8MainMenuFRQ22UI10PushButtonUl(MainMenuPage* self, PushButton* button) {
    if (button->buttonId != -100) {
        sInstance__Q22UI10SectionMgr->params->lastTopMenuButton = button->buttonId;
    }
    switch (button->buttonId) {
    case -100:
        loadPrevPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x65, button);
        break;
    case 0:
        MainMenuPage_initRaceConfig(self, 1);
        MenuPage_requestChangeSection(self, 0x48, button);
        break;
    case 1:
    case 2:
    case 3:
        MainMenuPage_initRaceConfig(self, button->buttonId + 1);
        MenuPage_requestChangeSection(self, 0x54, button);
        break;
    case 6:
        if (sInstance__Q22UI10SectionMgr->saveGhostManager->isLoading) {
            showMessageBox(self);
        } else {
            MainMenuPage_initRaceConfig(self, 1);
            MenuPage_requestChangeSection(self, 0x7a, button);
        }
        break;
    case 4:
        if (sInstance__Q22UI10SectionMgr->saveGhostManager->isLoading) {
            showMessageBox(self);
        } else {
            MainMenuPage_initRaceConfig(self, 1);
            MenuPage_requestChangeSection(self, 0x55, button);
        }
        break;
    case 5:
        if (sInstance__Q22UI10SectionMgr->saveGhostManager->isLoading) {
            showMessageBox(self);
        } else {
            MainMenuPage_initRaceConfig(self, 2);
            MenuPage_requestChangeSection(self, 0x5a, button);
        }
        break;
    case 7:
        MainMenuPage_initRaceConfig(self, 1);
        Menu_changeSectionWithDelayById(self, 0x47, 0.0f);
        break;
    }
    if (button->buttonId != -100 && button->buttonId != 7) {
        setClickSoundId__Q22UI10PushButtonFUl(button, 0xd0);
    }
}

void MainMenuPage_onExternalButtonSelect(MainMenuPage* self, PushButton* button) {
    int id = button->buttonId;
    if (id == -100) {
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, 0, 0);
    } else {
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, sMessageIds[id], 0);
    }
    if (id == 1 || id == 2 || id == 3) {
        return;
    }
    if (id == 4 || id == 5) {
        return;
    }
    if (id == 0) {
        return;
    }
    if (id == 6) {
        return;
    }
}

void onButtonDeselect__Q32UI5Pages8MainMenuFRQ22UI10PushButtonUl(MainMenuPage* self, PushButton* button) {
    s32 index;
    switch (button->buttonId) {
    case 0:
        index = 0;
        break;
    case 1:
    case 2:
    case 3:
        index = 1;
        break;
    case 4:
    case 5:
        index = 2;
        break;
    case 6:
        index = 3;
        break;
    default:
        return;
    }
    AnimationGroup* group = getAnimationGroupById__Q22UI10UIAnimatorFUl(&self->titles[index].animator, 0);
    s32 state = group->state;
    switch (state) {
    case 1: {
        u16 frames = GetFrameSize__Q34nw4r3lyt13AnimTransformCFv(group->transforms[state].transform);
        f32 frame = 1.0f - (group->curFrame / (f32)frames);
        playAnimationAtPercent__Q22UI14AnimationGroupFUlf(group, 3, frame);
        break;
    }
    case 2:
        playAnimationAtFrame__Q22UI14AnimationGroupFUlf(group, 3, 0.0f);
        break;
    }
}

void onBackPress__Q32UI5Pages8MainMenuFUl(MainMenuPage* self) {
    loadPrevPageWithDelayById__Q32UI5Pages4MenuFQ22UI6PageIdf(self, 0x65, 0.0f);
}

void MainMenuPage_initRaceConfig(MainMenuPage* self, s32 count) {
    sInstance__Q22UI10SectionMgr->params->localPlayerCount = count;
    u32 maxCpu = 12;
    if (count == 3) {
        maxCpu = 12;
    }
    if (count == 4) {
        maxCpu = 12;
    }
    for (s32 i = 0; i < 12; i++) {
        if ((u8)i < count) {
            System::RaceConfig::spInstance->mMenuScenario.mPlayers[(u8)i].mPlayerType =
                System::RaceConfig::Player::TYPE_REAL_LOCAL;
        } else if ((u8)i < maxCpu) {
            System::RaceConfig::spInstance->mMenuScenario.mPlayers[(u8)i].mPlayerType =
                System::RaceConfig::Player::TYPE_CPU;
        } else {
            System::RaceConfig::spInstance->mMenuScenario.mPlayers[(u8)i].mPlayerType =
                System::RaceConfig::Player::TYPE_NONE;
        }
    }
    for (s32 i = count; i <= 3; i++) {
        SectionPad_resetPad(sInstance__Q22UI10SectionMgr->registeredPads, i);
    }
    s32 pool[4] = {0, 7, 10, 16};
    for (s32 i = 0; i < count; i++) {
        if (sInstance__Q22UI10SectionMgr->params->characters[i] != -1 && isCharacterAvailable(sInstance__Q22UI10SectionMgr->params->characters[i]) == 0) {
            sInstance__Q22UI10SectionMgr->params->characters[i] = -1;
        }
        SectionParams* params = sInstance__Q22UI10SectionMgr->params;
        for (s32 j = 0; j < 4; j++) {
            if (pool[j] == params->characters[i]) {
                pool[j] = -1;
            }
        }
    }
    for (s32 i = 0; i < count; i++) {
        if (sInstance__Q22UI10SectionMgr->getParams()->characters[i] == -1) {
            for (s32 j = 0; j < 4; j++) {
                if (pool[j] != -1) {
                    sInstance__Q22UI10SectionMgr->getParams()->characters[i] = pool[j];
                    pool[j] = -1;
                    break;
                }
            }
        }
    }
    for (s32 i = count; i < 4; i++) {
        sInstance__Q22UI10SectionMgr->getParams()->characters[i] = -1;
        sInstance__Q22UI10SectionMgr->getParams()->vehicles[i] = -1;
    }
}

extern const s32 MainMenuPage_characterCount[2] = {4, 0};

void MainMenuPage_onDeactivate(MainMenuPage* self) {
    Menu_unloadMovies(self);
}

void MainMenuPage_showMessageBox(MainMenuPage* self) {
    showMessageBox(self);
}

s32 MainMenuPage_getPlayerBitfield(MenuPage* self) {
    return self->playerBitfield;
}

s32 MainMenuPage_getActivePlayerBitfield(MenuPage* self) {
    return self->activePlayerBitfield;
}

void* MainMenuPage_dt(u8* self, s32 type) {
    if (self != 0) {
        __destroy_arr(self + 0x6c4, __dt__Q22UI15LayoutUIControlFv, sizeof(LayoutUIControl), 4);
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

RuntimeTypeInfo* MainMenuPage_getTypeInfo() {
    return &typeInfo__Q32UI5Pages8MainMenu;
}

void* __vt__Q32UI5Pages8MainMenu[] __attribute__((aligned(8))) = {
    0, 0, (void*)MainMenuPage_dt, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)MainMenuPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)MainMenuPage_onActivate, (void*)MainMenuPage_onDeactivate, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)MainMenuPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)MainMenuPage_getTypeInfo, (void*)MainMenuPage_onExternalButtonSelect, (void*)MainMenuPage_getActivePlayerBitfield, (void*)MainMenuPage_getPlayerBitfield,
    (void*)MainMenuPage_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)MainMenuPage_createExternalControl, (void*)MainMenuPage_createControl, (void*)MainMenuPage_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
