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
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Vote;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages14SELECTStageMgr;
RuntimeTypeInfo typeInfo__Q32UI5Pages17BattleStageSelect(&typeInfo__Q32UI5Pages4Menu);
void __destroy_arr(void*, void (*)(void*, s32), u32, u32);
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void __dt__Q22UI4PageFv(void*, s32);
void __dt__Q22UI10PushButtonFv(void*, s32);
f32 getAnimationFrameSize__Q22UI10PushButtonCFv(void*);
void PushButton_setFrontHandler(void*, void*, s32);
void PushButton_setSelectHandler(void*, void*);
void PushButton_setDeselectHandler(void*, void*);
void __dt__Q22UI26ControlsManipulatorManagerFv(void*, s32);
void setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void endState__Q22UI4PageFv(Page*);
void endExitState__Q22UI4PageFv(Page*);
void endStateAnimated__Q22UI4PageFlf(Page*, s32, f32);
void setTransitionSound__Q22UI4PageFUlUl(Page*, u32, u32);
void playSound__Q22UI4PageFUlUl(Page*, u32, u32);
void onInit__Q32UI5Pages4MenuFv(MenuPage*);
void onActivate__Q32UI5Pages4MenuFv(MenuPage*);
void MenuPage_requestChangeSection(MenuPage*, s32, void*);
void setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(LayoutUIControl*, s32, const void*);
s32 IsOnlineSection(s32 section);
void Menu_loadMovies(MenuPage*, const char* const*, s32);
void Menu_unloadMovies(MenuPage*);
void beforeExitAnimations__Q32UI5Pages4MenuFv(MenuPage*);
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q32UI5Pages4MenuCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onResume__Q32UI5Pages4MenuFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
void getManipulatorManager__Q32UI5Pages17BattleStageSelectFv();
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

struct SlideControl : LayoutUIControl {
    f32 slideOffset; // 0x174
    u8 pad178[0x11];
    u8 isSliding;    // 0x189
    u8 pad18a[2];
    void slide(f32 offset) {
        isSliding = 1;
        slideOffset = offset;
    }
}; // 0x18c

extern "C" {
void __dt__Q22UI31CtrlMenuBattleStageSelectCupSubFv(void*, s32); // destroys a SlideControl
void __dt__Q22UI11StageButtonFv(void*, s32); // destroys a movie button
}

struct CupButtons : LayoutUIControl {
    SlideControl buttons[2]; // 0x174
}; // 0x48c

struct StageButtons : LayoutUIControl {
    u8 buttons[5][0x26c]; // 0x174
    u8 text[0x174];       // 0xd90
    u8 padf04[0x28];
}; // 0xf2c

struct BattleStageSelect : MenuPage {
    Timer* timer;        // 0x6c4
    CupButtons cups;     // 0x6c8
    StageButtons stages; // 0xb54
    bool isStageChosen;  // 0x1a80
    void hideCups(f32 offset) {
        cups.buttons[0].slide(offset);
        cups.buttons[1].slide(offset);
    }
};

struct BattleCupSelect : MenuPage {
    u8 pad6c4[0x1750 - 0x6c4];
    s32 selectedCup; // 0x1750
};

extern "C" {
void load__Q22UI28CtrlMenuBattleStageSelectCupFv(CupButtons*);
void load__Q22UI30CtrlMenuBattleStageSelectStageFUlb(StageButtons*, s32, s32);
BattleCupSelect* getPageById__Q32UI5Pages15BattleCupSelectFQ22UI6PageId(s32);
s32 getInstructionBmgId__Q32UI5Pages14SELECTStageMgrCFv(Page*);
void setVotedCourseId__Q32UI5Pages4VoteFQ22UI8CourseId(Page*, s32);
void SectionParams_setBattleArenas(SectionParams*, s32);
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

static const char sMovieWii[] __attribute__((aligned(4))) = "thp/battle/battle_wii.thp";
static const char sMovieRetro[] __attribute__((aligned(4))) = "thp/battle/battle_retro.thp";

const char* lbl_1_data_26650[] = {
    sMovieWii,
    sMovieRetro,
};

Page* getPageById__Q32UI5Pages17BattleStageSelectFQ22UI6PageId(s32 id) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Menu>(getPage(id));
    return dynamicCast<Page, &typeInfo__Q32UI5Pages17BattleStageSelect>(page);
}

void BattleStageSelect_onInit(BattleStageSelect* self) {
    self->hasBackButton = true;
    self->extraControlType = 1;
    self->isStageChosen = false;
    onInit__Q32UI5Pages4MenuFv(self);
    setTransitionSound__Q22UI4PageFUlUl(self, 0, 0);
}

PushButton* BattleStageSelect_createExternalControl() {
    return 0;
}

UIControl* BattleStageSelect_createControl(BattleStageSelect* self, s32 index) {
    if (index == 0) {
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->cups, 0);
        load__Q22UI28CtrlMenuBattleStageSelectCupFv(&self->cups);
        return &self->cups;
    }
    if (index == 1) {
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->stages, 0);
        load__Q22UI30CtrlMenuBattleStageSelectStageFUlb(&self->stages, 1, 0);
        return &self->stages;
    }
    return 0;
}

void BattleStageSelect_onActivate(BattleStageSelect* self) {
    BattleCupSelect* cupPage = getPageById__Q32UI5Pages15BattleCupSelectFQ22UI6PageId(0x78);
    Menu_loadMovies(self, &lbl_1_data_26650[cupPage->selectedCup], 1);
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id) == 0) {
        s32 message = (System::RaceConfig::spInstance->mMenuScenario.mSettings.mBattleType == 0) ? 0xd24 : 0xd25;
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, message, 0);
    } else {
        Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages14SELECTStageMgr>(getPage(0x90));
        s32 message = getInstructionBmgId__Q32UI5Pages14SELECTStageMgrCFv(page);
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, message, 0);
    }
    onActivate__Q32UI5Pages4MenuFv(self);
    setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(self->getManipulatorManager(), 1);
}

void fn_1_32CAF4(BattleStageSelect* self) {
    if (self->prevPageId != 0x78) {
        return;
    }
    if (self->direction != 0) {
        return;
    }
    endState__Q22UI4PageFv(self);
}

void BattleStageSelect_afterControlUpdate(BattleStageSelect* self) {
    if (self->state != 4) {
        return;
    }
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id) == 0) {
        return;
    }
    if (!self->timer->isExpired()) {
        return;
    }
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Vote>(getPage(0x92));
    setVotedCourseId__Q32UI5Pages4VoteFQ22UI8CourseId(page, -1);
    self->nextPageId = -1;
    endStateAnimated__Q22UI4PageFlf(self, 0, 0.0f);
}

void updateBottomText__Q32UI5Pages17BattleStageSelectFRQ22UI30CtrlMenuBattleStageSelectStageRQ22UI10PushButtonUl() {
}

void loadNextPage__Q32UI5Pages17BattleStageSelectFRQ22UI30CtrlMenuBattleStageSelectStageRQ22UI10PushButtonUl(BattleStageSelect* self, void* stages, PushButton* button) {
    if (self->state != 4) {
        return;
    }
    s32 stage = button->buttonId;
    sInstance__Q22UI10SectionMgr->params->lastStage = stage;
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id) != 0) {
        Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Vote>(getPage(0x92));
        setVotedCourseId__Q32UI5Pages4VoteFQ22UI8CourseId(page, stage);
        self->nextPageId = -1;
        endStateAnimated__Q22UI4PageFlf(self, 0, getAnimationFrameSize__Q22UI10PushButtonCFv(button));
    } else {
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId =
            static_cast<System::CourseId>(stage);
        MenuPage_requestChangeSection(self, 0x1b, button);
        SectionParams_setBattleArenas(sInstance__Q22UI10SectionMgr->params, stage);
    }
    self->isStageChosen = true;
}

void onButtonClick__Q32UI5Pages17BattleStageSelectFRQ22UI10PushButtonUl(BattleStageSelect* self, PushButton* button) {
    if (self->state != 4) {
        return;
    }
    if (button->buttonId != -100) {
        return;
    }
    self->hideCups(300.0f);
}

void BattleStageSelect_onExternalButtonSelect() {
}

void onButtonDeselect__Q32UI5Pages17BattleStageSelectFRQ22UI10PushButtonUl() {
}

void onBackPress__Q32UI5Pages17BattleStageSelectFUl(BattleStageSelect* self) {
    if (self->state != 4) {
        return;
    }
    self->hideCups(300.0f);
    playSound__Q22UI4PageFUlUl(self, 6, -1);
}

void BattleStageSelect_beforeExitAnimations(BattleStageSelect* self) {
    if (self->getReplacement() == 0x78 && self->direction == 1) {
        endExitState__Q22UI4PageFv(self);
    }
    beforeExitAnimations__Q32UI5Pages4MenuFv(self);
}

void BattleStageSelect_onDeactivate(BattleStageSelect* self) {
    Menu_unloadMovies(self);
}

void BattleStageSelect_onTimeout(BattleStageSelect* self) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Vote>(getPage(0x92));
    setVotedCourseId__Q32UI5Pages4VoteFQ22UI8CourseId(page, -1);
    self->nextPageId = -1;
    endStateAnimated__Q22UI4PageFlf(self, 0, 0.0f);
}

s32 BattleStageSelect_getPlayerBitfield(MenuPage* self) {
    return self->playerBitfield;
}

s32 BattleStageSelect_getActivePlayerBitfield(MenuPage* self) {
    return self->activePlayerBitfield;
}

void BattleStageSelect_setButtonHandlers(MenuPage* self, PushButton* button) {
    PushButton_setFrontHandler(button, self->frontHandler, 0);
    PushButton_setSelectHandler(button, self->selectHandler);
    PushButton_setDeselectHandler(button, self->deselectHandler);
}

void* BattleStageSelect_destroy(u8* self, s32 type) {
    if (self != 0) {
        u8* stages = self + 0xb54;
        if (stages != 0) {
            __dt__Q22UI15LayoutUIControlFv(stages + 0xd90, -1);
            __destroy_arr(stages + 0x174, __dt__Q22UI11StageButtonFv, 0x26c, 5);
            __dt__Q22UI15LayoutUIControlFv(stages, 0);
        }
        u8* cups = self + 0x6c8;
        if (cups != 0) {
            __destroy_arr(cups + 0x174, __dt__Q22UI31CtrlMenuBattleStageSelectCupSubFv, 0x18c, 2);
            __dt__Q22UI15LayoutUIControlFv(cups, 0);
        }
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

RuntimeTypeInfo* BattleStageSelect_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages17BattleStageSelect;
}

void* __vt__Q32UI5Pages17BattleStageSelect[] = {
    0, 0, (void*)BattleStageSelect_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)BattleStageSelect_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)BattleStageSelect_onActivate, (void*)BattleStageSelect_onDeactivate, (void*)fn_1_32CAF4, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)BattleStageSelect_beforeExitAnimations, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)BattleStageSelect_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)BattleStageSelect_GetRuntimeTypeInfo, (void*)BattleStageSelect_onExternalButtonSelect, (void*)BattleStageSelect_getActivePlayerBitfield, (void*)BattleStageSelect_getPlayerBitfield,
    (void*)getManipulatorManager__Q32UI5Pages17BattleStageSelectFv, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)BattleStageSelect_createExternalControl, (void*)BattleStageSelect_createControl, (void*)BattleStageSelect_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
