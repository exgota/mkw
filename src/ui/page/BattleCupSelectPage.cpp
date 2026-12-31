// UI::Pages::YesNo::prepareButton by its real name
namespace UI {
class PushButton;
template <typename R, typename A, typename B> class PtmfHolderBase_2A;
namespace Text {
struct Info;
}
namespace Pages {
class YesNo {
public:
    void prepareButton(unsigned long button, unsigned long message, Text::Info* text, unsigned long direction, PtmfHolderBase_2A<void, long, PushButton&>* onClick);
};
} // namespace Pages
} // namespace UI
static inline void fn_1_142250(void* page, unsigned long button, unsigned long message, const void* text, unsigned long direction, const void* onClick) {
    ((UI::Pages::YesNo*)page)->prepareButton(button, message, (UI::Text::Info*)text, direction, (UI::PtmfHolderBase_2A<void, long, UI::PushButton&>*)onClick);
}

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

    Page* getPage(s32 id) const { return curSection->pages[id]; }
    Page* getActivePage(s32 id) const { return (*(Section* const volatile*)&curSection)->pages[id]; }
};

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu; // MenuPage
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Vote;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages14SELECTStageMgr;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages5YesNo;
RuntimeTypeInfo typeInfo__Q32UI5Pages15BattleCupSelect(&typeInfo__Q32UI5Pages4Menu);
void __destroy_arr(void*, void (*)(void*, s32), u32, u32);
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void __dt__Q22UI4PageFv(void*, s32);
void __dt__Q22UI10PushButtonFv(void*, s32);
void PushButton_setFrontHandler(void*, void*, s32);
void PushButton_setSelectHandler(void*, void*);
void PushButton_setDeselectHandler(void*, void*);
void __dt__Q22UI26ControlsManipulatorManagerFv(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void endState__Q22UI4PageFv(Page*);
void endExitState__Q22UI4PageFv(Page*);
void endStateAnimated__Q22UI4PageFlf(Page*, s32, f32);
void onInit__Q32UI5Pages4MenuFv(MenuPage*);
void onActivate__Q32UI5Pages4MenuFv(MenuPage*);
void setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(LayoutUIControl*, s32, const void*);
void createMoviePlayer__Q22UI7SectionFv(Section*);
s32 IsOnlineSection(s32 section);
void Menu_loadMovies(MenuPage*, const char* const*, s32);
void Menu_unloadMovies(MenuPage*);
void loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(MenuPage*, s32, void*);
void loadPrevPageWithDelay__Q32UI5Pages4MenuFf(MenuPage*, f32);
void forceChangeSectionWithDelayById__Q32UI5Pages4MenuFQ22UI9SectionIdf(MenuPage*, s32, f32);
void beforeEntranceAnimations__Q32UI5Pages4MenuFv(MenuPage*);
void beforeExitAnimations__Q32UI5Pages4MenuFv(MenuPage*);
void* getSoundId__Q22UI7SectionFQ22UI9SectionId(s32);
void prepareSound__Q25Audio12SinglePlayerFUlb(void*, void*, s32);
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

struct DialogPage : Page {
    virtual void reset(); // 0x64

    u8 pad44[0x270 - 0x44];
    s32 choice;     // 0x270
    u8 pad274[8];
    s32 backChoice; // 0x27c
};

struct CupButtons : LayoutUIControl {
    PushButton buttons[2]; // 0x174
    u8 pad61c[0x28];
    s32 selected;          // 0x644
    u8 pad648[0x18c];
}; // 0x7d4

struct BattleCupSelect : MenuPage {
    CupButtons cups;        // 0x6c4
    LayoutUIControl stages; // 0xe98
    u8 pad100c[0x744];
    s32 selectedCup;        // 0x1750
    Page* dialog;           // 0x1754
    Timer* timer;           // 0x1758
};

extern "C" {
extern void* sInstance__Q25Audio12SinglePlayer;
void load__Q22UI26CtrlMenuBattleCupSelectCupFUlb(CupButtons*, s32, s32);
void load__Q22UI28CtrlMenuBattleCupSelectStageFv(LayoutUIControl*);
void updateStageList__Q22UI28CtrlMenuBattleCupSelectStageFl(LayoutUIControl*, s32);
s32 SectionParams_arenaIdToCupIdx(s32 stage);
s32 getInstructionBmgId__Q32UI5Pages14SELECTStageMgrCFv(Page*);
void setVotedCourseId__Q32UI5Pages4VoteFQ22UI8CourseId(Page*, s32);
void setMessageBoxMsg__Q32UI5Pages5YesNoFUlPQ32UI4Text4Info(DialogPage*, s32, s32);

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

template <s32 Unused>
static inline Page* castChecked(Page* page, const RuntimeTypeInfo* info) {
    if (page == 0) {
        return 0;
    }
    const RuntimeTypeInfo* type = info;
    if (page && page->getRuntimeTypeInfo()->IsDerivedFrom(type)) {
        return page;
    }
    return 0;
}

static inline Page* castPage(Page* page, const RuntimeTypeInfo* info) {
    return castChecked<0>(page, info);
}

static inline s32 getMovieTime(BattleCupSelect* self) {
    if (self->unk424 == -1) {
        return -1;
    }
    return self->unk20 - self->unk424;
}

static inline void openDialog(BattleCupSelect* self, s32 message, s32 first, s32 second, s32 backChoice) {
    DialogPage* dialog = (DialogPage*)castPage(sInstance__Q22UI10SectionMgr->getActivePage(0x4e), &typeInfo__Q32UI5Pages5YesNo);
    dialog->reset();
    setMessageBoxMsg__Q32UI5Pages5YesNoFUlPQ32UI4Text4Info(dialog, message, 0);
    fn_1_142250(dialog, 0, first, 0, -1, 0);
    fn_1_142250(dialog, 1, second, 0, -1, 0);
    dialog->backChoice = backChoice;
    self->dialog = self->addPageLayer(0x4e, 0);
}

extern "C" {

struct Cup {
    s32 stages[5];
};

static const Cup sCups[2] = {
    {0x21, 0x20, 0x23, 0x22, 0x24},
    {0x27, 0x28, 0x29, 0x25, 0x26},
};

Page* getPageById__Q32UI5Pages15BattleCupSelectFQ22UI6PageId(s32 id) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Menu>(getPage(id));
    return dynamicCast<Page, &typeInfo__Q32UI5Pages15BattleCupSelect>(page);
}

void BattleCupSelect_onInit(BattleCupSelect* self) {
    self->hasBackButton = true;
    self->extraControlType = 1;
    onInit__Q32UI5Pages4MenuFv(self);
    createMoviePlayer__Q22UI7SectionFv(sInstance__Q22UI10SectionMgr->curSection);
    if (sInstance__Q22UI10SectionMgr->curSection->id == 0x4c) {
        void* sound = sInstance__Q25Audio12SinglePlayer;
        prepareSound__Q25Audio12SinglePlayerFUlb(sound, getSoundId__Q22UI7SectionFQ22UI9SectionId(0x1b), 0);
    }
}

PushButton* BattleCupSelect_createExternalControl() {
    return 0;
}

UIControl* BattleCupSelect_createControl(BattleCupSelect* self, s32 index) {
    if (index == 0) {
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->cups, 0);
        load__Q22UI26CtrlMenuBattleCupSelectCupFUlb(&self->cups, 1, 0);
        return &self->cups;
    }
    if (index == 1) {
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->stages, 0);
        load__Q22UI28CtrlMenuBattleCupSelectStageFv(&self->stages);
        return &self->stages;
    }
    return 0;
}

void BattleCupSelect_onActivate(BattleCupSelect* self) {
    s32 cup = SectionParams_arenaIdToCupIdx(sInstance__Q22UI10SectionMgr->params->lastStage);
    self->selectedCup = cup;
    if (cup < 0 || (cup > 1 ? 1 : 0)) {
        self->selectedCup = 0;
    }
    onActivate__Q32UI5Pages4MenuFv(self);
    self->cups.init();
    const char* movies[1] = {"thp/battle/battle_cup_select.thp"};
    if (!IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id)) {
        Menu_loadMovies(self, movies, 1);
    }
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id) && self->direction == 1) {
        Menu_loadMovies(self, movies, 1);
    }
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id) && self->direction == 0) {
        openDialog(self, 0x1104, 0x10ff, 0x1100, 0);
        Page* page = castPage(sInstance__Q22UI10SectionMgr->getPage(0x90), &typeInfo__Q32UI5Pages14SELECTStageMgr);
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, getInstructionBmgId__Q32UI5Pages14SELECTStageMgrCFv(page), 0);
    } else if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id)) {
        Page* page = castPage(sInstance__Q22UI10SectionMgr->getPage(0x90), &typeInfo__Q32UI5Pages14SELECTStageMgr);
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, getInstructionBmgId__Q32UI5Pages14SELECTStageMgrCFv(page), 0);
    } else {
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, System::RaceConfig::spInstance->mMenuScenario.mSettings.mBattleType == 0 ? 0xd24 : 0xd25, 0);
    }
}

void BattleCupSelect_afterControlUpdate(BattleCupSelect* self) {
    if (self->state != 4) {
        return;
    }
    if (self->dialog != 0 && self->dialog->state != 4) {
        return;
    }
    if (!IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id)) {
        return;
    }
    if (!self->timer->isExpired()) {
        return;
    }
    Page* page = castPage(sInstance__Q22UI10SectionMgr->getPage(0x92), &typeInfo__Q32UI5Pages4Vote);
    setVotedCourseId__Q32UI5Pages4VoteFQ22UI8CourseId(page, -1);
    if (self->dialog != 0 && self->dialog->state == 4) {
        endStateAnimated__Q22UI4PageFlf(self->dialog, -1, 0.0f);
    }
    self->nextPageId = -1;
    endStateAnimated__Q22UI4PageFlf(self, 0, 0.0f);
}

void updateText__Q32UI5Pages15BattleCupSelectFRQ22UI26CtrlMenuBattleCupSelectCupRQ22UI10PushButtonUl(BattleCupSelect* self, CupButtons* cups) {
    updateStageList__Q22UI28CtrlMenuBattleCupSelectStageFl(&self->stages, cups->selected);
}

void loadNextPage__Q32UI5Pages15BattleCupSelectFRQ22UI26CtrlMenuBattleCupSelectCupRQ22UI10PushButtonUl(BattleCupSelect* self, CupButtons* cups, PushButton* button) {
    if (self->state != 4) {
        return;
    }
    s32 cup = cups->selected;
    self->selectedCup = cup;
    if (cup != SectionParams_arenaIdToCupIdx(sInstance__Q22UI10SectionMgr->params->lastStage)) {
        sInstance__Q22UI10SectionMgr->params->lastStage = sCups[cup].stages[0];
    }
    if (!IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id)) {
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId =
            static_cast<System::CourseId>(sCups[self->selectedCup].stages[0]);
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x79, button);
    } else {
        // The original checks the page type here and ignores the answer.
        Page* page = sInstance__Q22UI10SectionMgr->getPage(0x92);
        if (page != 0) {
            const RuntimeTypeInfo* type = &typeInfo__Q32UI5Pages4Vote;
            if (page && page->getRuntimeTypeInfo()->IsDerivedFrom(type)) {
            }
        }
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x79, button);
    }
}

void onButtonClick__Q32UI5Pages15BattleCupSelectFRQ22UI10PushButtonUl(BattleCupSelect* self) {
    if (self->state != 4) {
        return;
    }
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id)) {
        openDialog(self, 0x1104, 0x10ff, 0x1100, 0);
    } else if (sInstance__Q22UI10SectionMgr->curSection->id == 0x4c) {
        openDialog(self, 0xd8f, 0x7d2, 0x7d3, 1);
    } else {
        loadPrevPageWithDelay__Q32UI5Pages4MenuFf(self, 0.0f);
    }
}

void BattleCupSelect_onExternalButtonSelect() {
}

void onButtonDeselect__Q32UI5Pages15BattleCupSelectFRQ22UI10PushButtonUl() {
}

void onBackPress__Q32UI5Pages15BattleCupSelectFUl(BattleCupSelect* self) {
    if (self->state != 4) {
        return;
    }
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id)) {
        openDialog(self, 0x1104, 0x10ff, 0x1100, 0);
    } else if (sInstance__Q22UI10SectionMgr->curSection->id == 0x4c) {
        openDialog(self, 0xd8f, 0x7d2, 0x7d3, 1);
    } else {
        loadPrevPageWithDelay__Q32UI5Pages4MenuFf(self, 0.0f);
    }
}

void BattleCupSelect_onResume(BattleCupSelect* self) {
    if (self->state != 4) {
        return;
    }
    s32 section = sInstance__Q22UI10SectionMgr->curSection->id;
    if (section == 0x4c) {
        DialogPage* dialog = (DialogPage*)castPage(self->dialog, &typeInfo__Q32UI5Pages5YesNo);
        if (dialog->choice == 0) {
            forceChangeSectionWithDelayById__Q32UI5Pages4MenuFQ22UI9SectionIdf(self, 0x41, 0.0f);
        }
        return;
    }
    if (!IsOnlineSection(section)) {
        return;
    }
    if (self->timer != 0 && self->timer->isExpired()) {
        self->dialog = 0;
        return;
    }
    DialogPage* dialog = (DialogPage*)castPage(self->dialog, &typeInfo__Q32UI5Pages5YesNo);
    switch (dialog->choice) {
    case 0:
        if (getMovieTime(self) == -1) {
            const char* movies[1] = {"thp/battle/battle_cup_select.thp"};
            Menu_loadMovies(self, movies, 1);
        }
        break;
    case 1:
        self->nextPageId = -1;
        endStateAnimated__Q22UI4PageFlf(self, 0, 0.0f);
        break;
    }
    self->dialog = 0;
}

void BattleCupSelect_onDeactivate(BattleCupSelect* self) {
    Menu_unloadMovies(self);
}

void BattleCupSelect_beforeEntranceAnimations(BattleCupSelect* self) {
    if (self->getReplacement() == 0x79 && self->direction == 1) {
        endState__Q22UI4PageFv(self);
    }
    beforeEntranceAnimations__Q32UI5Pages4MenuFv(self);
}

void BattleCupSelect_beforeExitAnimations(BattleCupSelect* self) {
    if (self->getReplacement() == 0x79 && self->direction == 0) {
        endExitState__Q22UI4PageFv(self);
    }
    beforeExitAnimations__Q32UI5Pages4MenuFv(self);
}

void BattleCupSelect_onTimeout(BattleCupSelect* self) {
    Page* page = castPage(sInstance__Q22UI10SectionMgr->getPage(0x92), &typeInfo__Q32UI5Pages4Vote);
    setVotedCourseId__Q32UI5Pages4VoteFQ22UI8CourseId(page, -1);
    if (self->dialog != 0 && self->dialog->state == 4) {
        endStateAnimated__Q22UI4PageFlf(self->dialog, -1, 0.0f);
    }
    self->nextPageId = -1;
    endStateAnimated__Q22UI4PageFlf(self, 0, 0.0f);
}

s32 BattleCupSelect_getPlayerBitfield(MenuPage* self) {
    return self->playerBitfield;
}

s32 BattleCupSelect_getActivePlayerBitfield(MenuPage* self) {
    return self->activePlayerBitfield;
}

void BattleCupSelect_setButtonHandlers(MenuPage* self, PushButton* button) {
    PushButton_setFrontHandler(button, self->frontHandler, 0);
    PushButton_setSelectHandler(button, self->selectHandler);
    PushButton_setDeselectHandler(button, self->deselectHandler);
}

void* BattleCupSelect_getManipulatorManager(MenuPage* self) {
    return self->inputManager;
}

void* BattleCupSelect_destroy(u8* self, s32 type) {
    if (self != 0) {
        u8* stages = self + 0xe98;
        if (stages != 0) {
            __destroy_arr(stages + 0x174, __dt__Q22UI15LayoutUIControlFv, 0x174, 5);
            __dt__Q22UI15LayoutUIControlFv(stages, 0);
        }
        u8* cups = self + 0x6c4;
        if (cups != 0) {
            u8* extra = cups + 0x648;
            if (extra != 0) {
                __dt__Q22UI15LayoutUIControlFv(extra + 0x18, 0);
            }
            __destroy_arr(cups + 0x174, __dt__Q22UI10PushButtonFv, 0x254, 2);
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

RuntimeTypeInfo* BattleCupSelect_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages15BattleCupSelect;
}

void* __vt__Q32UI5Pages15BattleCupSelect[] = {
    0, 0, (void*)BattleCupSelect_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)BattleCupSelect_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)BattleCupSelect_onActivate, (void*)BattleCupSelect_onDeactivate, (void*)BattleCupSelect_beforeEntranceAnimations, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)BattleCupSelect_beforeExitAnimations, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)BattleCupSelect_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)BattleCupSelect_onResume, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)BattleCupSelect_GetRuntimeTypeInfo, (void*)BattleCupSelect_onExternalButtonSelect, (void*)BattleCupSelect_getActivePlayerBitfield, (void*)BattleCupSelect_getPlayerBitfield,
    (void*)BattleCupSelect_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)BattleCupSelect_createExternalControl, (void*)BattleCupSelect_createControl, (void*)BattleCupSelect_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
