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
    u8 pad04[0x94];
    SectionParams* params; // 0x98

    Page* getPage(s32 id) const { return curSection->pages[id]; }
    Page* getActivePage(s32 id) const { return (*(Section* const volatile*)&curSection)->pages[id]; }
};

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu; // MenuPage
extern RuntimeTypeInfo typeInfo__Q22UI10PushButton; // PushButton
extern RuntimeTypeInfo typeInfo__Q32UI5Pages13ModelRenderer;
RuntimeTypeInfo typeInfo__Q32UI5Pages16BattleKartSelect(&typeInfo__Q32UI5Pages4Menu);
extern RuntimeTypeInfo typeInfo__Q22UI15LayoutUIControl;
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void __dt__Q22UI4PageFv(void*, s32);
void __dt__Q22UI10PushButtonFv(void*, s32);
void* __ct__Q22UI10PushButtonFv(void*);
void load__Q22UI10PushButtonFPCcPCcPCcUlbb(void*, const char*, const char*, const char*, s32, s32, s32);
void PushButton_setFrontHandler(void*, void*, s32);
void PushButton_setSelectHandler(void*, void*);
void setPlayerBitfield__Q22UI10PushButtonFUl(void*, s32);
void PushButton_setDeselectHandler(void*, void*);
void __dt__Q22UI26ControlsManipulatorManagerFv(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void onInit__Q32UI5Pages4MenuFv(MenuPage*);
void onActivate__Q32UI5Pages4MenuFv(MenuPage*);
s32 IsOnlineSection(s32 section);
u8 GetLocalPlayerCount();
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
void onDeactivate__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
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

struct Timer {
    f32 remaining;
    bool isExpired() const { return remaining <= 0.0f; }
};

struct ControllerPage : Page {
    u8 pad44[0x18];
    struct {
        bool isReady;
        u8 pad01[0xb];
    } states[4]; // 0x5c

    bool isReady(s32 player) const {
        s32 index = player;
        return states[index++].isReady;
    }
};

struct KartName : LayoutUIControl {
    s32 unk174;
}; // 0x178

struct KartModel : UIControl {
    u8 pad98[0x184 - 0x98];
};

struct BattleKartSelect : MenuPage {
    virtual void v7c(); virtual void v80(); virtual void v84(); virtual void v88();
    virtual void setHandlers(PushButton* button); // 0x8c

    s32 selectedSection;       // 0x6c4
    Timer* timer;              // 0x6c8
    s32 selectedIndex;         // 0x6cc
    KartModel kartModel;       // 0x6d0
    KartName kartName;         // 0x854
    LayoutUIControl kartStats; // 0x9cc
};

struct NetManager {
    struct Handlers {
        u8 pad00[0x18];
        struct {
            void* unk00;
            u8 pad04[8];
        } entries[2]; // 0x18
    };

    u8 pad00[0x14];
    Handlers* unk14;
    void* unk18;
};

namespace Util {
struct Random {
    Random();
    ~Random();
    u32 nextU32(u32 max);
    u8 data[0x18];
};
}

enum Vehicle {
    STANDARD_KART_S = 0,
    STANDARD_KART_M = 1,
    STANDARD_KART_L = 2,
    STANDARD_BIKE_S = 18,
    STANDARD_BIKE_M = 19,
    STANDARD_BIKE_L = 20,
};

extern "C" {
extern NetManager* sInstance__12MenuModelMgr;
extern void* sInstance__Q25Sound18DriverSoundManager;
int snprintf(char* buffer, u32 size, const char* format, ...);
void setPaneVisibility__Q22UI15LayoutUIControlFPCcb(LayoutUIControl*, const char*, bool);
void setPicturePane__Q22UI15LayoutUIControlFPCcPCc(LayoutUIControl*, const char*, const char*);
void setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(LayoutUIControl*, u32, const void*);
void resetMsg__Q22UI15LayoutUIControlFv(LayoutUIControl*);
UIControl* at__Q22UI12ControlGroupFi(void* group, s32 index);
s32 getCharacterWeightClass(s32 character);
void selectFocus__Q22UI10PushButtonFv(PushButton*);
void __dt__Q22UI19VehicleModelControlFv(void*, s32);
void load__Q22UI19VehicleModelControlFPCcUc(void*, const char*, s32);
void setAnimationType__Q22UI19VehicleModelControlFQ22UI6PageId(void*, s32);
void requestModel__Q22UI19VehicleModelControlFQ22UI6KartId(void*, s32);
void load__Q22UI20CtrlMenuMachineGraphFlUli(LayoutUIControl*, s32, s32, s32);
void showStats__Q22UI20CtrlMenuMachineGraphFll(LayoutUIControl*, s32 character, s32 vehicle);
void switchState__15MenuDriverModelFlQ215MenuDriverModel5State(void*, u8, s32);
void reset__16MenuKartModelMgrFv(void*);
u32 fn_1_32315C(s32 vehicle, s32 team);
const char* fn_1_35083C(s32 vehicle, s32 team);
u8 GetActiveRacedataPlayers();
void playVehicleSound__Q25Sound18DriverSoundManagerFl(void*, s32 player);
void onButtonClick__Q32UI5Pages16BattleKartSelectFRQ22UI10PushButtonUl(BattleKartSelect* self, PushButton* button, s32 player);
void fn_1_32A9A0();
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

static inline Page* castPage(Page* page, const RuntimeTypeInfo* info) {
    if (page == 0) {
        return 0;
    }
    const RuntimeTypeInfo* type = info;
    if (page && page->getRuntimeTypeInfo()->IsDerivedFrom(type)) {
        return page;
    }
    return 0;
}

static inline UIControl* castControl(UIControl* control, const RuntimeTypeInfo* info) {
    if (control == 0) {
        return 0;
    }
    const RuntimeTypeInfo* type = info;
    if (control && control->getRuntimeTypeInfo()->IsDerivedFrom(type)) {
        return control;
    }
    return 0;
}

static inline PushButton* getButton(BattleKartSelect* self, s32 index) {
    UIControl* control = at__Q22UI12ControlGroupFi(self->pad24, index);
    control = castControl(control, &typeInfo__Q22UI15LayoutUIControl);
    return (PushButton*)castControl(control, &typeInfo__Q22UI10PushButton);
}

static inline ControllerPage* getControllerPage() {
    return (ControllerPage*)castPage(getPage(0x7f), &typeInfo__Q32UI5Pages13ModelRenderer);
}

static inline void setPicture(PushButton* button, const char* picture) {
    resetMsg__Q22UI15LayoutUIControlFv(button);
    setPicturePane__Q22UI15LayoutUIControlFPCcPCc(button, "chara", picture);
    setPicturePane__Q22UI15LayoutUIControlFPCcPCc(button, "chara_shadow", picture);
    setPicturePane__Q22UI15LayoutUIControlFPCcPCc(button, "chara_c_down", picture);
    setPicturePane__Q22UI15LayoutUIControlFPCcPCc(button, "chara_light_01", picture);
    setPicturePane__Q22UI15LayoutUIControlFPCcPCc(button, "chara_light_02", picture);
}

extern "C" {

Page* BattleKartSelect_getPageById(s32 id) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Menu>(getPage(id));
    return dynamicCast<Page, &typeInfo__Q32UI5Pages16BattleKartSelect>(page);
}

void BattleKartSelect_onInit(BattleKartSelect* self) {
    self->selectedSection = -1;
    self->hasBackButton = true;
    onInit__Q32UI5Pages4MenuFv(self);
}

PushButton* BattleKartSelect_createExternalControl(BattleKartSelect* self, s32 index) {
    PushButton* button = (PushButton*)::operator new(sizeof(PushButton));
    if (button != 0) {
        button = (PushButton*)__ct__Q22UI10PushButtonFv(button);
    }
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, button, 0);
    char variant[20];
    snprintf(variant, sizeof(variant), "Button%d", index);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(button, "button", "MachineSelectBattleSingle", variant, self->activePlayerBitfield, 0, 0);
    setPaneVisibility__Q22UI15LayoutUIControlFPCcb(button, "hatena", false);
    self->setHandlers(button);
    return button;
}

void BattleKartSelect_setButtonHandlers(MenuPage* self, PushButton* button) {
    PushButton_setFrontHandler(button, self->frontHandler, 0);
    PushButton_setSelectHandler(button, self->selectHandler);
    PushButton_setDeselectHandler(button, self->deselectHandler);
}

UIControl* BattleKartSelect_createControl(BattleKartSelect* self, s32 index) {
    self->timer = 0;
    if (index == 0) {
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->kartName, 0);
        self->kartName.unk174 = 0;
        UI::ControlLoader loader(&self->kartName);
        loader.load("control", "MachineSelectName", "MachineSelectName", 0);
        return &self->kartName;
    }
    if (index == 1) {
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->kartModel, 0);
        load__Q22UI19VehicleModelControlFPCcUc(&self->kartModel, "MachineSelectModel", 0);
        return &self->kartModel;
    }
    if (index == 2) {
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->kartStats, 0);
        load__Q22UI20CtrlMenuMachineGraphFlUli(&self->kartStats, 7, 0, 0);
        return &self->kartStats;
    }
    return 0;
}

void BattleKartSelect_onActivate(BattleKartSelect* self) {
    s32 team = 0;
    if (!IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id)) {
        team = System::RaceConfig::spInstance->mMenuScenario.mPlayers[0].mTeam;
    }
    s32 weight = getCharacterWeightClass(sInstance__Q22UI10SectionMgr->params->characters[0]);
    if (sInstance__12MenuModelMgr != 0 && sInstance__12MenuModelMgr->unk18 != 0) {
        reset__16MenuKartModelMgrFv(sInstance__12MenuModelMgr->unk18);
    }

    s32 kart = -1;
    PushButton* kartButton = self->externControls[0];
    switch (weight) {
    case 0: kart = 0; break;
    case 1: kart = 1; break;
    case 2: kart = 2; break;
    }
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(kartButton, fn_1_32315C(kart, team), 0);
    setPlayerBitfield__Q22UI10PushButtonFUl(kartButton, self->activePlayerBitfield);
    kartButton->buttonId = kart;
    const char* kartPicture = fn_1_35083C(kart, team);
    setPicture(kartButton, kartPicture);
    self->setSelection(kartButton);
    self->selectButton(kartButton, 0);

    s32 bike = -1;
    PushButton* bikeButton = self->externControls[1];
    switch (weight) {
    case 0: bike = 18; break;
    case 1: bike = 19; break;
    case 2: bike = 20; break;
    }
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(bikeButton, fn_1_32315C(bike, team), 0);
    setPlayerBitfield__Q22UI10PushButtonFUl(bikeButton, self->activePlayerBitfield);
    bikeButton->buttonId = bike;
    const char* bikePicture = fn_1_35083C(bike, team);
    setPicture(bikeButton, bikePicture);
    if (bike == sInstance__Q22UI10SectionMgr->params->lastVehicle) {
        self->setSelection(bikeButton);
        self->selectButton(bikeButton, 0);
    }

    onActivate__Q32UI5Pages4MenuFv(self);

    for (s32 i = 0; i < 2; i++) {
        s32 vehicle = self->externControls[i]->buttonId;
        if (vehicle == sInstance__Q22UI10SectionMgr->params->lastVehicle) {
            self->setSelection(self->externControls[i]);
            self->selectButton(self->externControls[i], 0);
        }
    }
}

void BattleKartSelect_afterControlUpdate(BattleKartSelect* self) {
    if (self->state == 4 && IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id) && self->timer->isExpired()) {
        PushButton* button = getButton(self, self->selectedIndex);
        self->selectButton(button, 0);
        selectFocus__Q22UI10PushButtonFv(button);
        onButtonClick__Q32UI5Pages16BattleKartSelectFRQ22UI10PushButtonUl(self, button, 0);
    }
}

void onButtonClick__Q32UI5Pages16BattleKartSelectFRQ22UI10PushButtonUl(BattleKartSelect* self, PushButton* button, s32 player) {
    s32 vehicle = button->buttonId;
    if (vehicle == -100) {
        if (getControllerPage()->isReady(0)) {
            loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(self, button);
        }
        return;
    }
    sInstance__Q22UI10SectionMgr->params->lastVehicle = vehicle;
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id)) {
        sInstance__Q22UI10SectionMgr->params->onlineVehicle = vehicle;
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x6d, button);
    } else {
        System::RaceConfig::spInstance->mMenuScenario.mPlayers[0].mVehicleId =
            static_cast<System::VehicleId>(vehicle);
        fn_1_32A9A0();
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x6d, button);
    }
    playVehicleSound__Q25Sound18DriverSoundManagerFl(sInstance__Q25Sound18DriverSoundManager, player);
    if (sInstance__12MenuModelMgr != 0 && sInstance__12MenuModelMgr->unk14 != 0) {
        void* unk = sInstance__12MenuModelMgr->unk14->entries[(u8)player].unk00;
        if (unk != 0) {
            switchState__15MenuDriverModelFlQ215MenuDriverModel5State(unk, (u8)player, 3);
        }
    }
}

void BattleKartSelect_onExternalButtonSelect(BattleKartSelect* self, PushButton* button, s32 player) {
    s32 vehicle = button->buttonId;
    if (vehicle != -100 && self->state > 1) {
        switch (vehicle) {
        case 0:
        case 1:
        case 2:
            self->selectedIndex = 0;
            break;
        case 18:
        case 19:
        case 20:
            self->selectedIndex = 1;
            break;
        }
        setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(&self->kartName, fn_1_32315C(vehicle, System::RaceConfig::spInstance->mMenuScenario.mPlayers[0].mTeam), 0);
        requestModel__Q22UI19VehicleModelControlFQ22UI6KartId(&self->kartModel, vehicle);
        showStats__Q22UI20CtrlMenuMachineGraphFll(&self->kartStats, sInstance__Q22UI10SectionMgr->params->characters[player], vehicle);
    }
}

void onButtonDeselect__Q32UI5Pages16BattleKartSelectFRQ22UI10PushButtonUl(BattleKartSelect* self) {
    resetMsg__Q22UI15LayoutUIControlFv(&self->kartName);
}

void onBackPress__Q32UI5Pages16BattleKartSelectFUl(BattleKartSelect* self) {
    if (getControllerPage()->isReady(0)) {
        loadPrevPageWithDelay__Q32UI5Pages4MenuFf(self, 0.0f);
    }
}

PushButton* fn_1_32A8A0(BattleKartSelect* self, s32 index) {
    return getButton(self, index);
}

void fn_1_32A9A0() {
    u8 start = GetLocalPlayerCount();
    u32 count = (u8)GetActiveRacedataPlayers() - (u8)start;
    Util::Random random;
    s32 vehicles = sInstance__Q22UI10SectionMgr->params->battleVehicles;
    for (u8 i = start; i < (u8)(count + start); i++) {
        s32 weight = getCharacterWeightClass(System::RaceConfig::spInstance->mMenuScenario.mPlayers[i].mCharacterId);
        u32 choice = random.nextU32(2);
        switch (vehicles) {
        case 0:
            switch (weight) {
            case 0: System::RaceConfig::spInstance->mMenuScenario.mPlayers[i].mVehicleId = System::STANDARD_KART_S; break;
            case 1: System::RaceConfig::spInstance->mMenuScenario.mPlayers[i].mVehicleId = System::STANDARD_KART_M; break;
            case 2: System::RaceConfig::spInstance->mMenuScenario.mPlayers[i].mVehicleId = System::STANDARD_KART_L; break;
            }
            break;
        case 1:
            switch (weight) {
            case 0: System::RaceConfig::spInstance->mMenuScenario.mPlayers[i].mVehicleId = System::STANDARD_BIKE_S; break;
            case 1: System::RaceConfig::spInstance->mMenuScenario.mPlayers[i].mVehicleId = System::STANDARD_BIKE_M; break;
            case 2: System::RaceConfig::spInstance->mMenuScenario.mPlayers[i].mVehicleId = System::STANDARD_BIKE_L; break;
            }
            break;
        default:
            switch (weight) {
            case 0: { System::VehicleId* vehicle = &System::RaceConfig::spInstance->mMenuScenario.mPlayers[i].mVehicleId; *vehicle = choice == 0 ? System::STANDARD_KART_S : System::STANDARD_BIKE_S; } break;
            case 1: { System::VehicleId* vehicle = &System::RaceConfig::spInstance->mMenuScenario.mPlayers[i].mVehicleId; *vehicle = choice == 0 ? System::STANDARD_KART_M : System::STANDARD_BIKE_M; } break;
            case 2: { System::VehicleId* vehicle = &System::RaceConfig::spInstance->mMenuScenario.mPlayers[i].mVehicleId; *vehicle = choice == 0 ? System::STANDARD_KART_L : System::STANDARD_BIKE_L; } break;
            }
            break;
        }
    }
}

void BattleKartSelect_beforeEntranceAnimations(BattleKartSelect* self) {
    if (self->direction == 0) {
        setAnimationType__Q22UI19VehicleModelControlFQ22UI6PageId(&self->kartModel, self->prevPageId);
    } else {
        setAnimationType__Q22UI19VehicleModelControlFQ22UI6PageId(&self->kartModel, self->getReplacement());
    }
}

void BattleKartSelect_beforeExitAnimations(BattleKartSelect* self) {
    if (self->direction == 0) {
        setAnimationType__Q22UI19VehicleModelControlFQ22UI6PageId(&self->kartModel, self->getReplacement());
    } else {
        setAnimationType__Q22UI19VehicleModelControlFQ22UI6PageId(&self->kartModel, self->prevPageId);
    }
}

s32 BattleKartSelect_getPlayerBitfield(MenuPage* self) {
    return self->playerBitfield;
}

s32 BattleKartSelect_getLocalPlayerCount(MenuPage* self) {
    return self->activePlayerBitfield;
}

void* BattleKartSelect_getManipulatorManager(MenuPage* self) {
    return self->inputManager;
}

void* BattleKartSelect_destroy(u8* self, s32 type) {
    if (self != 0) {
        u8* kartStats = self + 0x9cc;
        if (kartStats != 0) {
            __dt__Q22UI15LayoutUIControlFv(kartStats, 0);
        }
        u8* kartName = self + 0x854;
        if (kartName != 0) {
            __dt__Q22UI15LayoutUIControlFv(kartName, 0);
        }
        __dt__Q22UI19VehicleModelControlFv(self + 0x6d0, -1);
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

RuntimeTypeInfo* BattleKartSelect_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages16BattleKartSelect;
}

void* __vt__Q32UI5Pages16BattleKartSelect[] = {
    0, 0, (void*)BattleKartSelect_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)BattleKartSelect_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)BattleKartSelect_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)BattleKartSelect_beforeEntranceAnimations, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)BattleKartSelect_beforeExitAnimations, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)BattleKartSelect_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)BattleKartSelect_GetRuntimeTypeInfo, (void*)BattleKartSelect_onExternalButtonSelect, (void*)BattleKartSelect_getLocalPlayerCount, (void*)BattleKartSelect_getPlayerBitfield,
    (void*)BattleKartSelect_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)BattleKartSelect_createExternalControl, (void*)BattleKartSelect_createControl, (void*)BattleKartSelect_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
