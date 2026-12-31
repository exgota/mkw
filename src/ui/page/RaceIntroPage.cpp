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
    u8 data[0x28];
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

struct InputManager {
    virtual void v08();
    virtual void v0c();
    virtual void init(s32 playerCount, s32 flags);
};

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu; // MenuPage
extern RuntimeTypeInfo typeInfo__Q22UI4Page;
RuntimeTypeInfo typeInfo__Q32UI5Pages9RaceIntro(&typeInfo__Q22UI4Page);
extern void* __vt__Q22UI22CtrlRaceBattleSetPoint; // function table of CtrlRaceBattleSetPoint
void load__Q22UI22CtrlRaceBattleSetPointFll(LayoutUIControl*, s32 team, s32 index);
LayoutUIControl* __ct__Q22UI15LayoutUIControlFv(void*);
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void __dt__Q22UI4PageFv(void*, s32);
void __dt__Q22UI18ManipulatorManagerFv(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
u32 getTrackBmgId(u32 course);
u32 GetCupNameMsgId(s32 cup);
s32 fn_1_350000(u32 course);
const char* GetCupIconPaneName(s32 cup);
void setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(Page*, void*);
void initControlGroup__Q22UI4PageFl(Page*, s32 count);
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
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
}

struct RaceIntro : Page {
    LayoutUIControl courseName; // 0x44
    LayoutUIControl cupName;    // 0x1b8
    InputManager inputManager;  // 0x32c
};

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

void DemoPage_onInit(RaceIntro* self) {
    self->inputManager.init(0, 0);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, &self->inputManager);
    s32 count = 2;
    if (sInstance__Q22UI10SectionMgr->curSection->id == 0x1b) {
        count = sInstance__Q22UI10SectionMgr->params->raceCount * 2 + 2;
    }
    initControlGroup__Q22UI4PageFl(self, count);
    s32 controlId = 0;

    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, controlId++, &self->courseName, 0);
    UI::ControlLoader courseLoader(&self->courseName);
    courseLoader.load("demo", "course_name", "course_name", 0);
    u32 course = System::RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId;
    self->courseName.setMessage(getTrackBmgId(course), 0);

    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, controlId++, &self->cupName, 0);
    UI::ControlLoader cupLoader(&self->cupName);
    cupLoader.load("demo", "cup_name", "cup_name", 0);

    u8 race = System::RaceConfig::spInstance->mRaceScenario.mSettings.mRaceNumber;
    UI::Text::Info info;
    switch (sInstance__Q22UI10SectionMgr->curSection->id) {
    case 0x19: {
        s32 cup = fn_1_350000(course);
        self->cupName.setPicturePane("cup_icon", GetCupIconPaneName(cup));
        if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
            System::RaceConfig::Settings::MODE_FLAG_MIRROR) {
            info.messageIds[0] = 0x58c;
        } else {
            info.messageIds[0] = System::RaceConfig::spInstance->mRaceScenario.mSettings.mEngineClass + 0x589;
        }
        info.messageIds[1] = GetCupNameMsgId(cup);
        self->cupName.setMessage(race + 0x582, &info);
        break;
    }
    case 0x1a: {
        self->cupName.setPicturePane("cup_icon", "icon_11_flag");
        if (System::RaceConfig::spInstance->mRaceScenario.mSettings.mModeFlags &
            System::RaceConfig::Settings::MODE_FLAG_MIRROR) {
            info.messageIds[0] = 0x58c;
        } else {
            info.messageIds[0] = System::RaceConfig::spInstance->mRaceScenario.mSettings.mEngineClass + 0x589;
        }
        sInstance__Q22UI10SectionMgr->params->unk60++;
        info.values[0] = sInstance__Q22UI10SectionMgr->params->unk60;
        info.values[1] = sInstance__Q22UI10SectionMgr->params->raceCount;
        u32 message = (System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                       System::RaceConfig::Settings::MODE_FLAG_TEAMS) ? 0x581 : 0x586;
        self->cupName.setMessage(message, &info);
        break;
    }
    case 0x1b: {
        sInstance__Q22UI10SectionMgr->params->unk60++;
        s32 battle = System::RaceConfig::spInstance->mRaceScenario.mSettings.mBattleType;
        if (battle == 0) {
            self->cupName.setPicturePane("cup_icon", "icon_09_balloon");
            self->cupName.setMessage(0x587, 0);
        } else if (battle == 1) {
            self->cupName.setPicturePane("cup_icon", "icon_10_coin");
            self->cupName.setMessage(0x588, 0);
        } else {
            self->cupName.setPicturePane("cup_icon", "icon_08_hatena");
            self->cupName.setMessage(0x270f, 0);
        }
        break;
    }
    case 0x1d:
        self->cupName.isHidden = 1;
        break;
    default:
        self->cupName.setMessage(GetCupNameMsgId(-1), 0);
        self->cupName.setPicturePane("cup_icon", GetCupIconPaneName(-1));
        break;
    }

    if (sInstance__Q22UI10SectionMgr->curSection->id == 0x1b) {
        for (s32 i = 0; i < sInstance__Q22UI10SectionMgr->params->raceCount; i++) {
            LayoutUIControl* point = (LayoutUIControl*)::operator new(0x180);
            if (point != 0) {
                __ct__Q22UI15LayoutUIControlFv(point);
                *(void**)point = &__vt__Q22UI22CtrlRaceBattleSetPoint;
            }
            addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, controlId++, point, 0);
            load__Q22UI22CtrlRaceBattleSetPointFll(point, 0, i);
        }
        for (s32 i = 0; i < sInstance__Q22UI10SectionMgr->params->raceCount; i++) {
            LayoutUIControl* point = (LayoutUIControl*)::operator new(0x180);
            if (point != 0) {
                __ct__Q22UI15LayoutUIControlFv(point);
                *(void**)point = &__vt__Q22UI22CtrlRaceBattleSetPoint;
            }
            addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, controlId++, point, 0);
            load__Q22UI22CtrlRaceBattleSetPointFll(point, 1, i);
        }
    }
}

void* RaceIntroPage_destroy(u8* self, s32 type) {
    if (self != 0) {
        __dt__Q22UI18ManipulatorManagerFv(self + 0x32c, -1);
        __dt__Q22UI15LayoutUIControlFv(self + 0x1b8, -1);
        __dt__Q22UI15LayoutUIControlFv(self + 0x44, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (type > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

RuntimeTypeInfo* RaceIntroPage_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages9RaceIntro;
}

void* __vt__Q32UI5Pages9RaceIntro[] = {
    0, 0, (void*)RaceIntroPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)DemoPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)onActivate__Q22UI4PageFv, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)RaceIntroPage_GetRuntimeTypeInfo, 0,
};
}
