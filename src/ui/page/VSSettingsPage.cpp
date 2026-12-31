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
    u8 registeredPads[0x5c]; // 0x34
    void* saveGhostManager;  // 0x90
    u8 pad94[4];
    SectionParams* params; // 0x98

    Page* getPage(s32 id) const { return curSection->pages[id]; }
    Page* getActivePage(s32 id) const { return (*(Section* const volatile*)&curSection)->pages[id]; }
};

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu; // MenuPage
RuntimeTypeInfo typeInfo__Q32UI5Pages10VSSettings(&typeInfo__Q32UI5Pages4Menu);
void __destroy_arr(void*, void (*)(void*, s32), u32, u32);
void __dt__Q22UI4PageFv(void*, s32);
void __dt__Q22UI10PushButtonFv(void*, s32);
void* __ct__Q22UI10PushButtonFv(void*);
void load__Q22UI10PushButtonFPCcPCcPCcUlbb(void*, const char*, const char*, const char*, s32, s32, s32);
void PushButton_setFrontHandler(void*, void*, s32);
void PushButton_setSelectHandler(void*, void*);
void PushButton_setDeselectHandler(void*, void*);
void __dt__Q22UI26ControlsManipulatorManagerFv(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void setTransitionSound__Q22UI4PageFUlUl(Page*, u32, u32);
void onInit__Q32UI5Pages4MenuFv(MenuPage*);
void onActivate__Q32UI5Pages4MenuFv(MenuPage*);
void setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(LayoutUIControl*, s32, const void*);
u8 GetLocalPlayerCount();
void loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(MenuPage*, void*);
s32 fn_1_350674();
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q32UI5Pages4MenuCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl();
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
    Handler(void* table, void* page, MethodPointer function) : vtable(table), subject(page), method(function) {}
}; // 0x14

struct Subject2 {
    void method(void* control, u32 value);
};

struct Handler2 {
    virtual void invoke();
    Subject2* subject;
    void (Subject2::*function)(void* control, u32 value);
};

struct Subject3 {
    void method(void* control, u32 player, u32 value);
};

struct Handler3 {
    virtual void invoke();
    Subject3* subject;
    void (Subject3::*function)(void* control, u32 player, u32 value);
};

struct Messages {
    u32 ids[5][4];
};

struct Handler;
struct RadioButtonControl; struct UpDownControl; struct UpDownText;
extern "C" {
void load__Q22UI18RadioButtonControlFllPCcPCcPCcPCcPPCcUlbb(RadioButtonControl*, s32 count, s32 selected, const char*, const char*, const char*, const char*, char** options, s32, s32, s32);
void setOnClickHandler__Q22UI18RadioButtonControlFRCQ32UI18RadioButtonControl13ButtonHandler(RadioButtonControl*, Handler*);
void setOnChangeHandler__Q22UI18RadioButtonControlFRCQ32UI18RadioButtonControl13ButtonHandler(RadioButtonControl*, Handler*);
void UpDownControl_load(UpDownControl*, s32 count, s32 selected, const char*, const char*, const char*, const char*, const char*, const char*, const char*, void*, s32, s32, s32, s32, s32);
void UpDownControl_setOnChangeHandler(UpDownControl*, Handler*);
void UpDownControl_setOnClickHandler(UpDownControl*, Handler*);
void UpDownControl_setOnElementSelectHandler(UpDownControl*, Handler*);
void TextUpDownValueControl_load(UpDownText*, const char*, const char*, const char*, const char*, const char*);
void TextUpDownValueControl_setOnTextChangeHandler(UpDownText*, Handler*);
}
struct RadioButtonControl : LayoutUIControl {
    s32 getId() const { return id; }
    void setFrontHandler(Handler* handler) { setOnClickHandler__Q22UI18RadioButtonControlFRCQ32UI18RadioButtonControl13ButtonHandler(this, handler); }
    void setSelectHandler(Handler* handler) { setOnChangeHandler__Q22UI18RadioButtonControlFRCQ32UI18RadioButtonControl13ButtonHandler(this, handler); }

    u8 pad174[0x98];
    s32 id;          // 0x20c
    u8 pad210[0x88];
}; // 0x298

struct UpDownControl : LayoutUIControl {
    void setChangeHandler(Handler* handler) { UpDownControl_setOnChangeHandler(this, handler); }
    void setClickHandler(Handler* handler) { UpDownControl_setOnClickHandler(this, handler); }
    void setSelectHandler(Handler* handler) { UpDownControl_setOnElementSelectHandler(this, handler); }

    u8 pad174[0x98];
    s32 id;           // 0x20c
    u8 pad210[0x3b8];
}; // 0x5c8

struct UpDownText : LayoutUIControl {
    void setHandler(Handler* handler) { TextUpDownValueControl_setOnTextChangeHandler(this, handler); }

    u8 value[0x300]; // 0x174
}; // 0x474

struct VSSettings : MenuPage {
    RadioButtonControl radios[5]; // 0x6c4
    UpDownControl upDowns[1];     // 0x13bc
    UpDownText texts[1];          // 0x1984
    Handler* onRadioClick;        // 0x1df8
    Handler* onRadioChange;       // 0x1dfc
    Handler* onUpDownChange;      // 0x1e00
    Handler* onUpDownClick;       // 0x1e04
    Handler* onUpDownSelect;      // 0x1e08
    Handler* onTextChange;        // 0x1e0c
};

struct License {
    u8 pad0000[0x8ff8];
    u8 unlockFlags[0x130]; // 0x8ff8
    s32 classRule[4];     // 0x9128
    s32 getClassRule(s32 mode) const { return classRule[mode]; }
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
int snprintf(char* buffer, u32 size, const char* format, ...);
void selectInitial__Q22UI18RadioButtonControlFUl(RadioButtonControl*, s32 player);
void select__Q22UI18RadioButtonControlFUl(RadioButtonControl*, s32 player);
void load__Q22UI18RadioButtonControlFllPCcPCcPCcPCcPPCcUlbb(RadioButtonControl*, s32 count, s32 selected, const char*, const char*, const char*, const char*, char** options, s32, s32, s32);
void setOnClickHandler__Q22UI18RadioButtonControlFRCQ32UI18RadioButtonControl13ButtonHandler(RadioButtonControl*, Handler*);
void setOnChangeHandler__Q22UI18RadioButtonControlFRCQ32UI18RadioButtonControl13ButtonHandler(RadioButtonControl*, Handler*);
void __dt__Q22UI18RadioButtonControlFv(void*, s32);
void __dt__Q22UI13UpDownControlFv(void*, s32);
void select__Q22UI10PushButtonFUl(PushButton*, s32 player);
void setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(LayoutUIControl*, u32, const void*);
void UpDownControl_load(UpDownControl*, s32 count, s32 selected, const char*, const char*, const char*, const char*, const char*, const char*, const char*, void*, s32, s32, s32, s32, s32);
void UpDownControl_setOnChangeHandler(UpDownControl*, Handler*);
void UpDownControl_setOnClickHandler(UpDownControl*, Handler*);
void UpDownControl_setOnElementSelectHandler(UpDownControl*, Handler*);
void fn_1_12ECF8(UpDownControl*, s32 player);
void __dt__Q22UI22TextUpDownValueControlFv(void*, s32);
void TextUpDownValueControl_load(UpDownText*, const char*, const char*, const char*, const char*, const char*);
void TextUpDownValueControl_setOnTextChangeHandler(UpDownText*, Handler*);
void selectFocus__Q22UI10PushButtonFv(PushButton*);
void notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(void*);
s32 get__Q26System11UnlockFlagsCFi(void*, s32 flag);
void VSSettingsPage_onRadioClick(VSSettings* self, RadioButtonControl* radio, s32 player, s32 value);
void VsSettingsPage_onRuleSelect(VSSettings* self, RadioButtonControl* radio, s32 player, s32 value);
void VSSettingsPage_onUpDownClick(VSSettings* self);
void VSSettingsPage_onUpDownSelect(VSSettings* self);
void VSSettingsPage_onUpDownChange(VSSettings* self, UpDownControl* control, s32 player, s32 value);
void VSSettingsPage_onTextChange(VSSettings* self, LayoutUIControl* text, s32 index);
void VSSettingsPage_triggerUpDown3APtmf(Handler3& handler, void* control, u32 player, u32 value);
void VSSettingsPage_triggerRadioPtmf(Handler3& handler, void* control, u32 player, u32 value);
void VSSettingsPage_triggerTextPtmf(Handler2& handler, void* control, u32 value);
void VSSettingsPage_triggerUpDown2APtmf(Handler2& handler, void* control, u32 value);
}

static inline License* getLicense() {
    SaveDataManager* saves = spInstance__Q26System15SaveDataManager;
    return (saves->currentLicense >= 0) ? &saves->licenses[(u8)saves->currentLicense] : 0;
}

static inline s32 getSavedMode() {
    System::RaceConfig::Settings::GameMode savedMode =
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode;
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode =
        System::RaceConfig::Settings::GAMEMODE_VS_RACE;
    s32 mode = fn_1_350674();
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode = savedMode;
    return mode;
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

static MethodPointer sOnRadioClick = {0, 0xffffffff, (void*)VSSettingsPage_onRadioClick};
static MethodPointer sOnRadioChange = {0, 0xffffffff, (void*)VsSettingsPage_onRuleSelect};
static MethodPointer sOnUpDownChange = {0, 0xffffffff, (void*)VSSettingsPage_onUpDownChange};
static MethodPointer sOnTextChange = {0, 0xffffffff, (void*)VSSettingsPage_onTextChange};
static MethodPointer sOnUpDownClick = {0, 0xffffffff, (void*)VSSettingsPage_onUpDownClick};
static MethodPointer sOnUpDownSelect = {0, 0xffffffff, (void*)VSSettingsPage_onUpDownSelect};

__declspec(weak) Messages lbl_1_data_27748 = {{
    {0xd57, 0xd58, 0xd59, 0xd5a},
    {0xd61, 0xd62, 0xd63, 0xd64},
    {0xd6c, 0xd6a, 0xd6b, 0},
    {0xd74, 0xd75, 0xd76, 0},
    {0xd9d, 0xd9e, 0xd9f, 0xda0},
}};

__declspec(weak) void* lbl_1_data_27798[6] = {0, 0, (void*)VSSettingsPage_triggerUpDown2APtmf, 0, 0, 0};
__declspec(weak) void* lbl_1_data_277B0[6] = {0, 0, (void*)VSSettingsPage_triggerTextPtmf, 0, 0, 0};
__declspec(weak) void* lbl_1_data_277C8[6] = {0, 0, (void*)VSSettingsPage_triggerUpDown3APtmf, 0, 0, 0};
__declspec(weak) void* lbl_1_data_277E0[6] = {0, 0, (void*)VSSettingsPage_triggerRadioPtmf, 0, 0, 0};

static const s32 sRaceCounts[9] = {2, 3, 4, 5, 8, 10, 12, 16, 32};

Page* VSSettingsPage_getPageById(s32 id) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Menu>(getPage(id));
    return dynamicCast<Page, &typeInfo__Q32UI5Pages10VSSettings>(page);
}

void VsSettingsPage_onInit(VSSettings* self) {
    self->onRadioClick = new Handler(lbl_1_data_277E0, self, sOnRadioClick);
    self->onRadioChange = new Handler(lbl_1_data_277E0, self, sOnRadioChange);
    self->onUpDownChange = new Handler(lbl_1_data_277C8, self, sOnUpDownChange);
    self->onTextChange = new Handler(lbl_1_data_277B0, self, sOnTextChange);
    self->onUpDownClick = new Handler(lbl_1_data_27798, self, sOnUpDownClick);
    self->onUpDownSelect = new Handler(lbl_1_data_27798, self, sOnUpDownSelect);
    self->hasBackButton = false;
    onInit__Q32UI5Pages4MenuFv(self);
    for (s32 i = 0; i < 5; i++) {
        if (self->activePlayerBitfield & (1 << i)) {
            selectInitial__Q22UI18RadioButtonControlFUl(&self->radios[0], i);
        }
        Messages messages = lbl_1_data_27748;
        s32 id = self->radios[0].id;
        if (id >= 0) {
            setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, messages.ids[id][0], 0);
        }
    }
    setTransitionSound__Q22UI4PageFUlUl(self, 0, 0);
}

PushButton* VSSettingsPage_createExternalControl(VSSettings* self) {
    PushButton* button = (PushButton*)::operator new(sizeof(PushButton));
    if (button != 0) {
        button = (PushButton*)__ct__Q22UI10PushButtonFv(button);
    }
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, button, 0);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(button, "button", "VSSetting", "ButtonOK", self->activePlayerBitfield, 0, 0);
    return button;
}

UIControl* VSSettingsPage_createControl(VSSettings* self, s32 index) {
    License* license = getLicense();
    s32 mode = getSavedMode();

    if (index < 5) {
        static const char sClass[] __attribute__((aligned(4))) = "Class";
        static const char sLevel[] __attribute__((aligned(4))) = "Level\0\0\0\0";
        static const char sMachine[] __attribute__((aligned(4))) = "Machine";
        static const char sCourse[] __attribute__((aligned(4))) = "Course";
        static const char sItem[] __attribute__((aligned(4))) = "Item";
        const char* names[5] = {sClass, sLevel, sMachine, sCourse, sItem};
        s32 counts[5] = {3, 3, 3, 3, 4};
        s32 count = counts[index];
        switch (index) {
        case 0:
            if (get__Q26System11UnlockFlagsCFi(license->unlockFlags, 52) != 0) {
                count = 4;
            }
            break;
        case 1:
            if (GetLocalPlayerCount() >= 2) {
                count = 4;
            }
            break;
        }
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->radios[index], 0);

        char variant[16];
        snprintf(variant, sizeof(variant), "Radio%s", names[index]);
        char optionNames[4][16];
        char* options[4] = {optionNames[0], optionNames[1], optionNames[2], optionNames[3]};
        for (s32 i = 0; i < count; i++) {
            snprintf(optionNames[i], sizeof(optionNames[i]), "Option%s%d", names[index], i);
        }

        s32 selected = 0;
        switch (index) {
        case 0:
            selected = license->classRule[mode];
            break;
        case 1:
            selected = license->cpuRule[mode];
            break;
        case 2:
            selected = license->vehicleRule[mode];
            break;
        case 3:
            selected = license->courseRule[mode];
            break;
        case 4:
            selected = license->itemRule[mode];
            break;
        }
        if (count <= selected) {
            selected = count - 1;
        }

        load__Q22UI18RadioButtonControlFllPCcPCcPCcPCcPPCcUlbb(&self->radios[index], count, selected, "control", "VSSettingRadioBase", variant, "VSSettingRadioOption", options, 1, 0, 0);
        self->radios[index].setFrontHandler(self->onRadioClick);
        self->radios[index].setSelectHandler(self->onRadioChange);
        self->radios[index].id = index;
        Messages messages = lbl_1_data_27748;
        if (self->radios[index].getId() >= 0 && selected >= 0) {
            setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, messages.ids[self->radios[index].getId()][selected], 0);
        }
        return &self->radios[index];
    } else if (index < 6) {
        s32 upDown = index - 5;
        static const char sRaceNum[] __attribute__((aligned(4))) = "RaceNum";
        const char* names[1] = {sRaceNum};
        const s32 counts[1] = {9};
        const s32 columns[1] = {9};
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->upDowns[upDown], 0);

        char variant[16];
        snprintf(variant, sizeof(variant), "UpDown%s", names[upDown]);
        s32 selected = 0;
        if (upDown == 0) {
            selected = license->raceCountRule[mode];
        }
        UpDownControl_load(&self->upDowns[upDown], 9, selected, "control", "VSSettingUpDownBase", variant, "VSSettingUpDownButtonR", "RightButton", "VSSettingUpDownButtonL", "LeftButton", self->texts[upDown].value, 1, 0, 0, 1, 1);
        self->upDowns[upDown].setChangeHandler(self->onUpDownChange);
        self->upDowns[upDown].setClickHandler(self->onUpDownClick);
        self->upDowns[upDown].setSelectHandler(self->onUpDownSelect);
        self->upDowns[upDown].id = upDown;
        TextUpDownValueControl_load(&self->texts[upDown], "control", "VSSettingUpDownValue", "Value", "VSSettingUpDownText", "Text");
        self->texts[upDown].setHandler(self->onTextChange);
        return &self->upDowns[upDown];
    }
    return 0;
}

void VsSettingsPage_onActivate(VSSettings* self) {
    onActivate__Q32UI5Pages4MenuFv(self);
    License* license = getLicense();
    s32 column = license->getClassRule(fn_1_350674());
    for (s32 i = 0; i < 5; i++) {
        if (self->activePlayerBitfield & (1 << i)) {
            selectInitial__Q22UI18RadioButtonControlFUl(&self->radios[0], i);
        }
        Messages messages = lbl_1_data_27748;
        s32 id = self->radios[0].id;
        if (id >= 0 && column >= 0) {
            setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, messages.ids[id][column], 0);
        }
    }
}

void VSSettingsPage_afterControlUpdate() {
}

void onButtonClick__Q32UI5Pages10VSSettingsFRQ22UI10PushButtonUl(VSSettings* self, PushButton* button) {
    loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(self, button);
    notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager);
}

void VSSettingsPage_onExternalButtonSelect(VSSettings* self, PushButton* button) {
    if (button->buttonId == -100) {
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, 0, 0);
    } else {
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, 0xd90, 0);
    }
}

void onButtonDeselect__Q32UI5Pages10VSSettingsFRQ22UI10PushButtonUl() {
}

void onBackPress__Q32UI5Pages10VSSettingsFUl(VSSettings* self) {
    selectFocus__Q22UI10PushButtonFv(self->externControls[0]);
    loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(self, self->externControls[0]);
    notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager);
    notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager);
}

void VSSettingsPage_onRadioClick(VSSettings* self, RadioButtonControl* radio, s32 player, s32 value) {
    s32 id = radio->id;
    License* license = getLicense();
    s32 mode = fn_1_350674();
    switch (id) {
    case 0:
        license->classRule[mode] = value;
        break;
    case 1:
        license->cpuRule[mode] = value;
        break;
    case 2:
        license->vehicleRule[mode] = value;
        break;
    case 3:
        license->courseRule[mode] = value;
        break;
    case 4:
        license->itemRule[mode] = value;
        break;
    }
    if (id >= 4) {
        for (s32 i = 0; i < 5; i++) {
            if (self->activePlayerBitfield & (1 << i)) {
                fn_1_12ECF8(&self->upDowns[0], i);
            }
        }
    } else {
        RadioButtonControl* next = &self->radios[id + 1];
        for (s32 i = 0; i < 5; i++) {
            if (self->activePlayerBitfield & (1 << i)) {
                select__Q22UI18RadioButtonControlFUl(next, i);
            }
        }
    }
}

void VsSettingsPage_onRuleSelect(VSSettings* self, RadioButtonControl* radio, s32 player, s32 value) {
    Messages messages = lbl_1_data_27748;
    s32 id = radio->id;
    if (id < 0 || value < 0) {
        return;
    }
    setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, messages.ids[id][value], 0);
}

void VSSettingsPage_onUpDownClick(VSSettings* self) {
    for (s32 i = 0; i < 5; i++) {
        if (self->activePlayerBitfield & (1 << i)) {
            select__Q22UI10PushButtonFUl(self->externControls[0], i);
        }
    }
}

void VSSettingsPage_onUpDownSelect(VSSettings* self) {
    setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, 0xd89, 0);
}

void VSSettingsPage_onUpDownChange(VSSettings* self, UpDownControl* control, s32 player, s32 value) {
    License* license = getLicense();
    s32 mode = fn_1_350674();
    license->raceCountRule[mode] = value;
}

void VSSettingsPage_onTextChange(VSSettings* self, LayoutUIControl* text, s32 index) {
    UI::Text::Info info;
    s32 count = sRaceCounts[index];
    info.values[0] = count;
    if (count == -1) {
        setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(text, 0xd88, 0);
    } else {
        setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(text, 0xd7b, &info);
    }
}

void VsSettingsPage_onDeinit() {
    notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostManager);
}

s32 VSSettingsPage_getPlayerBitfield(MenuPage* self) {
    return self->playerBitfield;
}

s32 VSSettingsPage_getLocalPlayerCount(MenuPage* self) {
    return self->activePlayerBitfield;
}

void VSSettingsPage_setButtonHandlers(MenuPage* self, PushButton* button) {
    PushButton_setFrontHandler(button, self->frontHandler, 0);
    PushButton_setSelectHandler(button, self->selectHandler);
    PushButton_setDeselectHandler(button, self->deselectHandler);
}

void* VSSettingsPage_getManipulatorManager(MenuPage* self) {
    return self->inputManager;
}

void* VSSettingsPage_destroy(u8* self, s32 type) {
    if (self != 0) {
        __destroy_arr(self + 0x1984, __dt__Q22UI22TextUpDownValueControlFv, 0x474, 1);
        __destroy_arr(self + 0x13bc, __dt__Q22UI13UpDownControlFv, 0x5c8, 1);
        __destroy_arr(self + 0x6c4, __dt__Q22UI18RadioButtonControlFv, 0x298, 5);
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

RuntimeTypeInfo* VSSettingsPage_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages10VSSettings;
}

void VSSettingsPage_triggerUpDown3APtmf(Handler3& handler, void* control, u32 player, u32 value) {
    (handler.subject->*handler.function)(control, player, value);
}

void VSSettingsPage_triggerRadioPtmf(Handler3& handler, void* control, u32 player, u32 value) {
    (handler.subject->*handler.function)(control, player, value);
}

void VSSettingsPage_triggerTextPtmf(Handler2& handler, void* control, u32 value) {
    (handler.subject->*handler.function)(control, value);
}

void VSSettingsPage_triggerUpDown2APtmf(Handler2& handler, void* control, u32 value) {
    (handler.subject->*handler.function)(control, value);
}

void* __vt__Q32UI5Pages10VSSettings[] = {
    0, 0, (void*)VSSettingsPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)VsSettingsPage_onInit, (void*)VsSettingsPage_onDeinit,
    (void*)VsSettingsPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)VSSettingsPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)VSSettingsPage_GetRuntimeTypeInfo, (void*)VSSettingsPage_onExternalButtonSelect, (void*)VSSettingsPage_getLocalPlayerCount, (void*)VSSettingsPage_getPlayerBitfield,
    (void*)VSSettingsPage_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)VSSettingsPage_createExternalControl, (void*)VSSettingsPage_createControl, (void*)VSSettingsPage_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
