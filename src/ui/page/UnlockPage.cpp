#include <system/RaceConfig.hpp>
#include <ui/RuntimeTypeInfo.hpp>

namespace UI {
struct AnimationGroup;

namespace Text {
struct Info {
    Info();
    s32 values[9];

    u32 messageIds[10]; // 0x24
    u8 pad4c[0x78];
}; // 0xc4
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
        s32 titleNumbers[9];
        u32 titleMessages[10];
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

struct UnlockPage : MenuPage {
    LayoutUIControl messageWindow;  // 0x6c4
    LayoutUIControl characterModel; // 0x838
    u8 pad9ac[0x14];
    LayoutUIControl vehicleModel;   // 0x9c0
    u8 padb34[0x10];
    s32 vehicle;                    // 0xb44
    s32 character;                  // 0xb48
    LayoutUIControl icon;           // 0xb4c
};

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
    u8 pad228[0x10];
    u8 miis[4];        // 0x238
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
    u8 registeredPads[0x5c]; // 0x34
    void* saveGhostManager;  // 0x90
    u8 pad94[4];
    SectionParams* params;   // 0x98

    Page* getPage(s32 id) const { return curSection->pages[id]; }
    Page* getActivePage(s32 id) const { return (*(Section* const volatile*)&curSection)->pages[id]; }
};

struct License {
    u8 pad0000[0x8ff8];
    u8 unlockFlags[0x3f8]; // 0x8ff8
}; // 0x93f0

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

struct MenuCharacterModel {
    u8 pad00[0x14];
    s32 vehicle; // 0x14
};

struct MenuCharacters {
    u8 pad00[0x18];
    MenuCharacterModel* model; // 0x18
};

struct MenuVehicleLoader {
    u8 pad00[0x11];
    u8 isReady; // 0x11
};

struct MenuModelManager {
    u8 pad00[0x14];
    MenuCharacters* characters;       // 0x14
    MenuVehicleLoader* vehicleLoader; // 0x18
};

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu; // MenuPage
RuntimeTypeInfo typeInfo__Q32UI5Pages6Unlock(&typeInfo__Q32UI5Pages4Menu);
extern RuntimeTypeInfo typeInfo__Q32UI5Pages13ModelRenderer; // menu model page
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
extern MenuModelManager* sInstance__12MenuModelMgr;
extern void* sInstance__Q25Sound18DriverSoundManager;
void Unlock_setTitleBMG(UnlockPage* self, s32 unlock);
void Unlock_prepareControls(UnlockPage* self, s32 unlock);
void fn_1_3446CC(UnlockPage* self, s32 unlock);
void fn_1_34472C(UnlockPage* self, s32 flag);
void Unlock_setModels(UnlockPage* self, s32 character, s32 vehicle);
void Unlock_setMessageWindowMessage(UnlockPage* self, s32 character, s32 vehicle);
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void __dt__Q22UI4PageFv(void*, s32);
void __dt__Q22UI10PushButtonFv(void*, s32);
void* __ct__Q22UI10PushButtonFv(void*);
void load__Q22UI10PushButtonFPCcPCcPCcUlbb(void*, const char*, const char*, const char*, s32, s32, s32);
f32 getAnimationFrameSize__Q22UI10PushButtonCFv(void*);
void PushButton_setFrontHandler(void*, void*, s32);
void PushButton_setSelectHandler(void*, void*);
void PushButton_setDeselectHandler(void*, void*);
void __dt__Q22UI26ControlsManipulatorManagerFv(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void onInit__Q32UI5Pages4MenuFv(MenuPage*);
void onActivate__Q32UI5Pages4MenuFv(MenuPage*);
s32 isUnlockConditionMet(s32 unlock);
s32 isRequiredRaceCountReached(s32 flag);
u32 getRequiredRaceCount(s32 flag);
u32 getUnlockFlagOfCondition(s32 unlock);
void set__Q26System11UnlockFlagsFi(void*, u32);
void requestSaveLicense__Q22UI14RKSYSRequesterFv(void*);
void load__Q22UI20MessageWindowControlFPCcPCcPCc(void*, const char*, const char*, const char*);
void __dt__Q22UI20MessageWindowControlFv(void*, s32);
void load__Q22UI18DriverModelControlFPCcl(void*, const char*, u32);
void load__Q22UI19VehicleModelControlFPCcUc(void*, const char*, u32);
void fn_1_E532C(Page*, u32, s32);
void loadKartModelsByCharacter__Q32UI5Pages13ModelRendererFUlQ22UI11CharacterId(Page*, u32, s32);
void fn_1_E55A4(Page*, u32, s32);
void switchState__15MenuDriverModelFlQ215MenuDriverModel5State(void*, u8, s32);
u32 GetCupNameMsgId(s32 cup);
void Menu_changeSectionWithDelayById(MenuPage*, s32, f32);
const char* GetCupIconPaneName(s32 cup);
s32 isMii(s32 character);
void* getMii__Q22UI8MiiGroupFl(void*, s32);
void fn_1_358A78(void*, void*);
void fn_1_3589A0(void*, s32);
s32 getCharacterOfCondition(s32 unlock);
s32 getVehicleOfCondition(s32 unlock);
s32 getCharacterOfUnlockFlag(s32 flag);
s32 getVehicleOfUnlockFlag(s32 flag);
s32 isMiiOutfitA(s32 character);
s32 isMiiOutfitB(s32 character);
u32 fn_1_32312C(s32 vehicle);
u32 fn_1_3233C0(s32 character, s32);
s32 getVehicleWeightClass(s32 vehicle);
void __dt__Q22UI19VehicleModelControlFv(void*, s32);
void __dt__Q22UI18DriverModelControlFv(void*, s32);
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q32UI5Pages4MenuCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void onDeactivate__Q22UI4PageFv();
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

static inline s32 findUnlock() {
    for (s32 i = 0; i < 0x3d; i++) {
        if (isUnlockConditionMet(i) != 0) {
            return i;
        }
    }
    return -1;
}

static inline s32 findFlag() {
    for (s32 i = 0; i < 0x3a; i++) {
        if (isRequiredRaceCountReached(i) != 0) {
            return i;
        }
    }
    return 0x3a;
}

static inline s32 getNextSection() {
    s32 unlock = findUnlock();
    switch (unlock) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
    case 16:
        return 0x93;
    case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24:
    case 25: case 26: case 27: case 28: case 29: case 30: case 31:
    case 35: case 36:
        return 0x90;
    case 32: case 33: case 34:
        return 0x92;
    case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44:
    case 45: case 46: case 47: case 48: case 49: case 50: case 51: case 52:
    case 53: case 54: case 55: case 56: case 57: case 58: case 59: case 60:
        return 0x91;
    }
    s32 flag = findFlag();
    switch (flag) {
    case 52:
        return 0x93;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11:
        return 0x90;
    case 12: case 13:
        return 0x92;
    case 34: case 35: case 36: case 37: case 38: case 39: case 40: case 41:
    case 42: case 43: case 44: case 45: case 46: case 47: case 48: case 49:
    case 50: case 51:
        return 0x91;
    default:
        return -1;
    }
}

extern "C" {

Page* Unlock_getPageById(s32 id) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Menu>(getPage(id));
    return dynamicCast<Page, &typeInfo__Q32UI5Pages6Unlock>(page);
}

s32 fn_1_343A14() {
    for (s32 i = 0; i < 0x3d; i++) {
        if (isUnlockConditionMet(i) != 0) {
            return i;
        }
    }
    return -1;
}

void Unlock_onInit(UnlockPage* self) {
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode = System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX;
    self->hasBackButton = false;
    onInit__Q32UI5Pages4MenuFv(self);
}

PushButton* Unlock_createExternalControl(UnlockPage* self) {
    PushButton* button = (PushButton*)::operator new(sizeof(PushButton));
    if (button != 0) {
        button = (PushButton*)__ct__Q22UI10PushButtonFv(button);
    }
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, button, 0);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(button, "common", "NextButton", "Next", self->activePlayerBitfield, 0, 0);
    return button;
}

LayoutUIControl* Unlock_createControl(UnlockPage* self, s32 index) {
    switch (index) {
    case 0:
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->messageWindow, 0);
        switch (sInstance__Q22UI10SectionMgr->curSection->id) {
        case 0x93:
            load__Q22UI20MessageWindowControlFPCcPCcPCc(&self->messageWindow, "control", "Course_MessageWindowHalf", "MessageWindowHalf");
            break;
        case 0x90:
            load__Q22UI20MessageWindowControlFPCcPCcPCc(&self->messageWindow, "control", "Driver_MessageWindowHalf", "MessageWindowHalf");
            break;
        case 0x92:
            load__Q22UI20MessageWindowControlFPCcPCcPCc(&self->messageWindow, "control", "Mii_MessageWindowHalf", "MessageWindowHalf");
            break;
        case 0x91:
            load__Q22UI20MessageWindowControlFPCcPCcPCc(&self->messageWindow, "control", "Vehicle_MessageWindowHalf", "MessageWindowHalf");
            break;
        }
        self->messageWindow.setMessage(0, 0);
        self->messageWindow.zIdx = -100.0f;
        return &self->messageWindow;
    case 1:
        switch (sInstance__Q22UI10SectionMgr->curSection->id) {
        case 0x92:
        case 0x90:
            addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->characterModel, 0);
            load__Q22UI18DriverModelControlFPCcl(&self->characterModel, "CharacterSelectModel", 0);
            self->characterModel.isHidden = 1;
            return &self->characterModel;
        case 0x91:
            addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->vehicleModel, 0);
            load__Q22UI19VehicleModelControlFPCcUc(&self->vehicleModel, "MachineSelectModel", 0);
            self->vehicleModel.isHidden = 1;
            return &self->vehicleModel;
        case 0x93: {
            addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->icon, 0);
            UI::ControlLoader loader(&self->icon);
            loader.load("control", "CupIcon", "CupIcon", 0);
            self->icon.isHidden = 1;
            return &self->icon;
        }
        }
        break;
    }
    return 0;
}

void Unlock_onActivate(UnlockPage* self) {
    self->character = -1;
    self->vehicle = -1;
    s32 unlock = findUnlock();
    if (unlock != -1) {
        u32 flag = getUnlockFlagOfCondition(unlock);
        set__Q26System11UnlockFlagsFi(spInstance__Q26System15SaveDataManager->getCurrentLicense()->unlockFlags, flag);
        Unlock_setTitleBMG(self, unlock);
        Unlock_prepareControls(self, unlock);
        fn_1_3446CC(self, unlock);
    } else {
        s32 flag = findFlag();
        set__Q26System11UnlockFlagsFi(spInstance__Q26System15SaveDataManager->getCurrentLicense()->unlockFlags, flag);
        self->titleNumbers[0] = getRequiredRaceCount(flag);
        self->titleMessageId = 0x1fe4;
        if (flag == 0x34) {
            self->messageWindow.setMessage(0x1f41, 0);
            self->icon.setPicturePane("cup_icon_set_p", "icon_12_mirror");
            self->icon.isHidden = 0;
        } else {
            s32 character = getCharacterOfUnlockFlag(flag);
            s32 vehicle = getVehicleOfUnlockFlag(flag);
            Unlock_setMessageWindowMessage(self, character, vehicle);
        }
        fn_1_34472C(self, flag);
    }
    requestSaveLicense__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager);
    onActivate__Q32UI5Pages4MenuFv(self);
}

void Unlock_afterControlUpdate(UnlockPage* self) {
    if (self->vehicle != -1) {
        if (sInstance__12MenuModelMgr->vehicleLoader->isReady != 0) {
            self->vehicleModel.isHidden = 0;
            Page* models = dynamicCast<Page, &typeInfo__Q32UI5Pages13ModelRenderer>(getPage(0x7f));
            fn_1_E55A4(models, 0, self->vehicle);
            if (sInstance__12MenuModelMgr != 0 && sInstance__12MenuModelMgr->characters != 0) {
                MenuCharacters* characters = sInstance__12MenuModelMgr->characters;
                MenuCharacterModel* model = characters->model;
                s32 vehicle = self->vehicle;
                if (model != 0) {
                    if (vehicle != -1) {
                        model->vehicle = vehicle;
                    }
                    switchState__15MenuDriverModelFlQ215MenuDriverModel5State(characters->model, 0, 2);
                }
            }
        } else {
            self->vehicleModel.isHidden = 1;
            MenuCharacterModel* model = sInstance__12MenuModelMgr->characters->model;
            if (model != 0) {
                switchState__15MenuDriverModelFlQ215MenuDriverModel5State(model, 0, 0);
            }
        }
    }
}

void onButtonClick__Q32UI5Pages6UnlockFRQ22UI10PushButtonUl(UnlockPage* self, PushButton* button, s32 player) {
    if (self->vehicle != -1) {
        if (sInstance__12MenuModelMgr != 0 && sInstance__12MenuModelMgr->characters != 0 && sInstance__12MenuModelMgr->characters->model != 0) {
            switchState__15MenuDriverModelFlQ215MenuDriverModel5State(sInstance__12MenuModelMgr->characters->model, 0, 3);
        }
    } else if (self->character != -1) {
        if (sInstance__12MenuModelMgr != 0 && sInstance__12MenuModelMgr->characters != 0 && sInstance__12MenuModelMgr->characters->model != 0) {
            switchState__15MenuDriverModelFlQ215MenuDriverModel5State(sInstance__12MenuModelMgr->characters->model, 0, 1);
        }
        if (isMii(self->character) != 0) {
            self->miis = sInstance__Q22UI10SectionMgr->params->miis;
            if (self->miis != 0 && getMii__Q22UI8MiiGroupFl(self->miis, player) != 0) {
                void* sounds = sInstance__Q25Sound18DriverSoundManager;
                fn_1_358A78(sounds, getMii__Q22UI8MiiGroupFl(self->miis, player));
            }
        } else {
            fn_1_3589A0(sInstance__Q25Sound18DriverSoundManager, self->character);
        }
    }

    s32 delay = (s32)getAnimationFrameSize__Q22UI10PushButtonCFv(button);
    if (self->character != -1 || self->vehicle != -1) {
        delay = 90;
    }

    s32 section = getNextSection();
    if (section == -1) {
        Menu_changeSectionWithDelayById(self, 0x41, (f32)delay);
    } else {
        Menu_changeSectionWithDelayById(self, section, (f32)delay);
    }
    self->vehicle = -1;
    self->character = -1;
}

void Unlock_onExternalButtonSelect() {
}

void onButtonDeselect__Q32UI5Pages6UnlockFRQ22UI10PushButtonUl() {
}

void onBackPress__Q32UI5Pages6UnlockFUl() {
}

void Unlock_setTitleBMG(UnlockPage* self, s32 unlock) {
    switch (unlock) {
    case 0: case 1: case 2: case 3:
        self->titleMessages[9] = unlock + 0xd53;
        self->titleMessageId = 0x1fa4;
        break;
    case 4: case 5: case 6: case 7:
        self->titleMessages[9] = unlock + 0xd4f;
        self->titleMessageId = 0x1fa5;
        break;
    case 8: case 9: case 10: case 11:
        self->titleMessages[9] = unlock + 0xd4b;
        self->titleMessageId = 0x1fa6;
        break;
    case 12: case 13: case 14: case 15:
        self->titleMessages[9] = unlock + 0xd47;
        self->titleMessageId = 0x1fa7;
        break;
    case 16:
        self->titleMessageId = 0x1fa8;
        break;
    default:
        if ((s32)(u32)unlock >= 17 && (s32)(u32)unlock <= 36) {
            self->titleMessageId = unlock + 0x1f9d;
        } else {
            self->titleMessageId = unlock + 0x1fa7;
        }
        break;
    }
}

void Unlock_prepareControls(UnlockPage* self, s32 unlock) {
    self->icon.isHidden = 1;
    switch (unlock) {
    case 0: case 1: case 2: case 3:
    {
        UI::Text::Info info;
        info.messageIds[0] = unlock + 0xd53;
        info.messageIds[1] = GetCupNameMsgId(2);
        self->messageWindow.setMessage(0x1f40, &info);
        self->icon.setPicturePane("cup_icon_set_p", GetCupIconPaneName(2));
        self->icon.isHidden = 0;
        break;
    }
    case 4: case 5: case 6: case 7:
    {
        UI::Text::Info info;
        info.messageIds[0] = unlock + 0xd4f;
        info.messageIds[1] = GetCupNameMsgId(3);
        self->messageWindow.setMessage(0x1f40, &info);
        self->icon.setPicturePane("cup_icon_set_p", GetCupIconPaneName(3));
        self->icon.isHidden = 0;
        break;
    }
    case 8: case 9: case 10: case 11:
    {
        UI::Text::Info info;
        info.messageIds[0] = unlock + 0xd4b;
        info.messageIds[1] = GetCupNameMsgId(6);
        self->messageWindow.setMessage(0x1f40, &info);
        self->icon.setPicturePane("cup_icon_set_p", GetCupIconPaneName(6));
        self->icon.isHidden = 0;
        break;
    }
    case 12: case 13: case 14: case 15:
    {
        UI::Text::Info info;
        info.messageIds[0] = unlock + 0xd47;
        info.messageIds[1] = GetCupNameMsgId(7);
        self->messageWindow.setMessage(0x1f40, &info);
        self->icon.setPicturePane("cup_icon_set_p", GetCupIconPaneName(7));
        self->icon.isHidden = 0;
        break;
    }
    case 16:
        self->messageWindow.setMessage(0x1f41, 0);
        self->icon.setPicturePane("cup_icon_set_p", "icon_12_mirror");
        self->icon.isHidden = 0;
        break;
    case 58:
        self->messageWindow.setMessage(0x1f4a, 0);
        break;
    case 59:
        self->messageWindow.setMessage(0x1f4b, 0);
        break;
    default: {
        s32 character = getCharacterOfCondition(unlock);
        s32 vehicle = getVehicleOfCondition(unlock);
        Unlock_setMessageWindowMessage(self, character, vehicle);
        break;
    }
    }
}

void fn_1_3446CC(UnlockPage* self, s32 unlock) {
    s32 character = getCharacterOfCondition(unlock);
    s32 vehicle = getVehicleOfCondition(unlock);
    Unlock_setModels(self, character, vehicle);
}

void fn_1_34472C(UnlockPage* self, s32 flag) {
    s32 character = getCharacterOfUnlockFlag(flag);
    s32 vehicle = getVehicleOfUnlockFlag(flag);
    Unlock_setModels(self, character, vehicle);
}

void Unlock_setModels(UnlockPage* self, s32 character, s32 vehicle) {
    self->character = character;
    self->vehicle = vehicle;
    self->vehicleModel.isHidden = 1;
    self->characterModel.isHidden = 1;
    Page* models = dynamicCast<Page, &typeInfo__Q32UI5Pages13ModelRenderer>(getPage(0x7f));
    if (self->character != -1) {
        self->characterModel.isHidden = 0;
        fn_1_E532C(models, 0, self->character);
    } else if (self->vehicle != -1) {
        self->vehicleModel.isHidden = 0;
        switch (self->vehicle) {
        case 9: case 12: case 15: case 27: case 30: case 33:
            self->character = 6;
            break;
        case 10: case 16: case 28: case 31: case 34:
            self->character = 0;
            break;
        case 13:
            self->character = 0x10;
            break;
        case 11:
            self->character = 3;
            break;
        case 14:
            self->character = 9;
            break;
        case 17: case 29: case 32: case 35:
            self->character = 2;
            break;
        default:
            self->character = 0;
            break;
        }
        fn_1_E532C(models, 0, self->character);
        loadKartModelsByCharacter__Q32UI5Pages13ModelRendererFUlQ22UI11CharacterId(models, 0, self->character);
        fn_1_E55A4(models, 0, self->vehicle);
    }
}

s32 fn_1_344924() {
    for (s32 i = 0; i < 0x3a; i++) {
        if (isRequiredRaceCountReached(i) != 0) {
            return i;
        }
    }
    return 0x3a;
}

void fn_1_344974(UnlockPage* self, s32 flag) {
    self->titleNumbers[0] = getRequiredRaceCount(flag);
    self->titleMessageId = 0x1fe4;
}

void fn_1_3449B0(UnlockPage* self, s32 flag) {
    if (flag == 0x34) {
        self->messageWindow.setMessage(0x1f41, 0);
        self->icon.setPicturePane("cup_icon_set_p", "icon_12_mirror");
        self->icon.isHidden = 0;
    } else {
        s32 character = getCharacterOfUnlockFlag(flag);
        s32 vehicle = getVehicleOfUnlockFlag(flag);
        Unlock_setMessageWindowMessage(self, character, vehicle);
    }
}

void Unlock_setMessageWindowMessage(UnlockPage* self, s32 character, s32 vehicle) {
    UI::Text::Info info;
    if (character != -1) {
        if (isMiiOutfitA(character) != 0) {
            info.messageIds[0] = 0x235c;
            self->messageWindow.setMessage(0x1f43, &info);
        } else if (isMiiOutfitB(character) != 0) {
            info.messageIds[0] = 0x235d;
            self->messageWindow.setMessage(0x1f43, &info);
        } else {
            info.messageIds[0] = fn_1_3233C0(character, 1);
            self->messageWindow.setMessage(0x1f42, &info);
        }
    } else if (vehicle != -1) {
        info.messageIds[0] = fn_1_32312C(vehicle);
        if (vehicle < 18) {
            switch (getVehicleWeightClass(vehicle)) {
            case 0:
                self->messageWindow.setMessage(0x1f44, &info);
                break;
            case 1:
                self->messageWindow.setMessage(0x1f45, &info);
                break;
            case 2:
                self->messageWindow.setMessage(0x1f46, &info);
                break;
            }
        } else {
            switch (getVehicleWeightClass(vehicle)) {
            case 0:
                self->messageWindow.setMessage(0x1f47, &info);
                break;
            case 1:
                self->messageWindow.setMessage(0x1f48, &info);
                break;
            case 2:
                self->messageWindow.setMessage(0x1f49, &info);
                break;
            }
        }
    }
}

s32 fn_1_344BF0() {
    s32 unlock = findUnlock();
    switch (unlock) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15:
    case 16:
        return 0x93;
    case 17: case 18: case 19: case 20: case 21: case 22: case 23: case 24:
    case 25: case 26: case 27: case 28: case 29: case 30: case 31:
    case 35: case 36:
        return 0x90;
    case 32: case 33: case 34:
        return 0x92;
    case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44:
    case 45: case 46: case 47: case 48: case 49: case 50: case 51: case 52:
    case 53: case 54: case 55: case 56: case 57: case 58: case 59: case 60:
        return 0x91;
    }
    s32 flag = findFlag();
    switch (flag) {
    case 52:
        return 0x93;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 8: case 9: case 10: case 11:
        return 0x90;
    case 12: case 13:
        return 0x92;
    case 34: case 35: case 36: case 37: case 38: case 39: case 40: case 41:
    case 42: case 43: case 44: case 45: case 46: case 47: case 48: case 49:
    case 50: case 51:
        return 0x91;
    default:
        return -1;
    }
}

s32 Unlock_getPlayerBifield(MenuPage* self) {
    return self->playerBitfield;
}

s32 Unlock_getActivePlayerBitfield(MenuPage* self) {
    return self->activePlayerBitfield;
}

void Unlock_setButtonHandlers(MenuPage* self, PushButton* button) {
    PushButton_setFrontHandler(button, self->frontHandler, 0);
    PushButton_setSelectHandler(button, self->selectHandler);
    PushButton_setDeselectHandler(button, self->deselectHandler);
}

void* Unlock_getManipulatorManager(MenuPage* self) {
    return self->inputManager;
}

void* Unlock_destroy(u8* self, s32 type) {
    if (self != 0) {
        __dt__Q22UI15LayoutUIControlFv(self + 0xb4c, -1);
        __dt__Q22UI19VehicleModelControlFv(self + 0x9c0, -1);
        __dt__Q22UI18DriverModelControlFv(self + 0x838, -1);
        __dt__Q22UI20MessageWindowControlFv(self + 0x6c4, -1);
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

RuntimeTypeInfo* Unlock_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages6Unlock;
}

void* __vt__Q32UI5Pages6Unlock[] __attribute__((aligned(8))) = {
    0, 0, (void*)Unlock_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)Unlock_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)Unlock_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)Unlock_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)Unlock_GetRuntimeTypeInfo, (void*)Unlock_onExternalButtonSelect, (void*)Unlock_getActivePlayerBitfield, (void*)Unlock_getPlayerBifield,
    (void*)Unlock_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)Unlock_createExternalControl, (void*)Unlock_createControl, (void*)Unlock_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
