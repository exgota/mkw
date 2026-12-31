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
extern RuntimeTypeInfo typeInfo__Q32UI5Pages12RankingGraph;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Vote;
RuntimeTypeInfo typeInfo__Q32UI5Pages12CourseSelect(&typeInfo__Q32UI5Pages4Menu);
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
void createMoviePlayer__Q22UI7SectionFv(Section*);
s32 IsOnlineSection(s32 section);
void Menu_loadMovies(MenuPage*, const char* const*, s32);
void Menu_unloadMovies(MenuPage*);
void loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(MenuPage*, s32, void*);
void beforeEntranceAnimations__Q32UI5Pages4MenuFv(MenuPage*);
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
void getManipulatorManager__Q32UI5Pages12CourseSelectFv();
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

struct CupButtons : LayoutUIControl {
    SlideControl buttons[8]; // 0x174
    void hide(f32 offset) {
        for (s32 i = 0; i < 8; i++) {
            buttons[i].slide(offset);
        }
    }
}; // 0xdd4

struct CourseButtons : LayoutUIControl {
    u8 buttons[4][0x26c]; // 0x174
    u8 text[0x174];       // 0xb24
    u8 padc98[0x28];
}; // 0xcc0

struct CourseSelectPage : MenuPage {
    Timer* timer;          // 0x6c4
    CupButtons cups;       // 0x6c8
    CourseButtons courses; // 0x149c
    bool isCourseChosen;   // 0x215c
};

struct CupSelectPage : MenuPage {
    u8 pad6c4[0x23d4 - 0x6c4];
    s32 selectedCup; // 0x23d4
};

struct License {
    u8 pad00[0x93f0];
};

struct SaveDataManager {
    u8 pad00[0x36];
    s16 currentLicense;  // 0x36
    License licenses[4]; // 0x38
};

struct TimeRecord {
    u8 pad00[0x50];
    u16 minutes;      // 0x50
    u8 seconds;       // 0x52
    u8 pad53;
    u16 milliseconds; // 0x54
    u8 isValid;       // 0x56
};

struct TextInfo {
    s32 intVals[9]; // 0x00
    s32 msgIds[4];  // 0x24
    u8 pad34[0x90];
}; // 0xc4

extern "C" {
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
void __ct__Q32UI4Text4InfoFv(TextInfo*);
TimeRecord* getCourseLeaderboardEntry__Q26System7LicenseFUlQ26System8CourseId(License*, s32, s32);
void SectionParams_setVStracks(SectionParams*, s32);
LayoutUIControl* __ct__Q22UI26BlackBackControlForMessageFv(void*);
void load__Q22UI26BlackBackControlForMessageFPCcPCcPCc(LayoutUIControl*, const char*, const char*, const char*);
void fn_1_106184(Page*, s32);
void setVotedCourseId__Q32UI5Pages4VoteFQ22UI8CourseId(Page*, s32);
void __dt__Q22UI26CtrlMenuCourseSelectCupSubFv(void*, s32); // destroys a SlideControl
void __dt__Q22UI12CourseButtonFv(void*, s32); // destroys a movie button
void load__Q22UI23CtrlMenuCourseSelectCupFv(CupButtons*);
void load__Q22UI26CtrlMenuCourseSelectCourseFUlb(CourseButtons*, s32, s32);
CupSelectPage* getPageById__Q32UI5Pages9CupSelectFQ22UI6PageId(s32);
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

extern "C" {

static const char sMovieKinoko[] __attribute__((aligned(4))) = "thp/course/kinoko.thp";
static const char sMovieFlower[] __attribute__((aligned(4))) = "thp/course/flower.thp";
static const char sMovieStar[] __attribute__((aligned(4))) = "thp/course/star.thp";
static const char sMovieSpecial[] __attribute__((aligned(4))) = "thp/course/special.thp";
static const char sMovieKoura[] __attribute__((aligned(4))) = "thp/course/koura.thp";
static const char sMovieBanana[] __attribute__((aligned(4))) = "thp/course/banana.thp";
static const char sMovieKonoha[] __attribute__((aligned(4))) = "thp/course/konoha.thp";
static const char sMovieThunder[] __attribute__((aligned(4))) = "thp/course/thunder.thp";

const char* lbl_1_data_26860[] = {
    sMovieKinoko,
    sMovieFlower,
    sMovieStar,
    sMovieSpecial,
    sMovieKoura,
    sMovieBanana,
    sMovieKonoha,
    sMovieThunder,
};

Page* getPageById__Q32UI5Pages12CourseSelectFQ22UI6PageId(s32 id) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Menu>(getPage(id));
    return dynamicCast<Page, &typeInfo__Q32UI5Pages12CourseSelect>(page);
}

void CourseSelectPage_onInit(CourseSelectPage* self) {
    s32 section = sInstance__Q22UI10SectionMgr->curSection->id;
    if (section == 0xa1 || section == 0x7d) {
        s32 count = self->internControlCount + 1;
        self->extraControlType = 0;
        self->internControlCount = count;
        self->hasBackButton = false;
    } else {
        self->extraControlType = 1;
        self->hasBackButton = true;
        createMoviePlayer__Q22UI7SectionFv(sInstance__Q22UI10SectionMgr->curSection);
    }
    self->isCourseChosen = false;
    onInit__Q32UI5Pages4MenuFv(self);
    setTransitionSound__Q22UI4PageFUlUl(self, 0, 0);
}

PushButton* CourseSelect_createExternalControl() {
    return 0;
}

UIControl* CourseSelect_createControl(CourseSelectPage* self, s32 index) {
    if (index == 0) {
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->cups, 0);
        load__Q22UI23CtrlMenuCourseSelectCupFv(&self->cups);
        return &self->cups;
    }
    if (index == 1) {
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->courses, 0);
        load__Q22UI26CtrlMenuCourseSelectCourseFUlb(&self->courses, 1, 0);
        return &self->courses;
    }
    if (index == 2) {
        LayoutUIControl* back = (LayoutUIControl*)::operator new(sizeof(LayoutUIControl));
        if (back != 0) {
            back = __ct__Q22UI26BlackBackControlForMessageFv(back);
        }
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, back, 0);
        load__Q22UI26BlackBackControlForMessageFPCcPCcPCc(back, "control", "RankingBlackBack", "RankingBlackBack");
        back->zIdx = -100.0f;
        return back;
    }
    return 0;
}

void CourseSelectPage_onActivate(CourseSelectPage* self) {
    s32 cup = getPageById__Q32UI5Pages9CupSelectFQ22UI6PageId(0x6e)->selectedCup;
    s32 section = sInstance__Q22UI10SectionMgr->curSection->id;
    if (section != 0xa1 && section != 0x7d) {
        Menu_loadMovies(self, &lbl_1_data_26860[cup], 1);
    }
    setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, 0, 0);
    setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(self->getManipulatorManager(), 1);
    onActivate__Q32UI5Pages4MenuFv(self);

    TextInfo info;
    __ct__Q32UI4Text4InfoFv(&info);
    switch (System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode) {
    case System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL:
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, 0xd21, 0);
        break;
    case System::RaceConfig::Settings::GAMEMODE_VS_RACE: {
        s32 message = System::RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass + 0xd53;
        info.msgIds[0] = message;
        if (System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
            System::RaceConfig::Settings::MODE_FLAG_MIRROR) {
            info.msgIds[0] = message + 1;
        }
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(
            self->bottomText,
            (System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
             System::RaceConfig::Settings::MODE_FLAG_TEAMS) ? 0xd26 : 0xd23,
            &info);
        break;
    }
    }
}

void CourseSelect_beforeEntranceAnimations(CourseSelectPage* self) {
    if (self->prevPageId == 0x6e && self->direction == 0) {
        endState__Q22UI4PageFv(self);
    }
    beforeEntranceAnimations__Q32UI5Pages4MenuFv(self);
}

void CourseSelect_afterControlUpdate(CourseSelectPage* self) {
    if (self->state == 4 && IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id) && self->timer->isExpired()) {
        Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Vote>(getPage(0x92));
        setVotedCourseId__Q32UI5Pages4VoteFQ22UI8CourseId(page, -1);
        self->nextPageId = -1;
        endStateAnimated__Q22UI4PageFlf(self, 0, 0.0f);
    }
}

void updateBottomText__Q32UI5Pages12CourseSelectFRQ22UI26CtrlMenuCourseSelectCourseRQ22UI10PushButtonUl(CourseSelectPage* self, void* courses, PushButton* button) {
    s32 course = button->buttonId;
    if (System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode !=
        System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL) {
        return;
    }
    SaveDataManager* saves = spInstance__Q26System15SaveDataManager;
    s16 current = saves->currentLicense;
    License* license = (current >= 0) ? &saves->licenses[(u8)current] : 0;
    TextInfo info;
    __ct__Q32UI4Text4InfoFv(&info);
    TimeRecord* record = getCourseLeaderboardEntry__Q26System7LicenseFUlQ26System8CourseId(license, 0, course);
    if (record == 0 || !record->isValid) {
        info.msgIds[0] = 0x17a5;
    } else {
        u32 minutes, seconds, milliseconds;
        if (record->minutes > 99) {
            minutes = 99;
            seconds = 59;
            milliseconds = 999;
        } else {
            minutes = (u8)record->minutes;
            seconds = record->seconds;
            milliseconds = record->milliseconds;
        }
        info.intVals[0] = minutes;
        info.intVals[1] = seconds;
        info.intVals[2] = milliseconds;
        info.msgIds[0] = 0x17a4;
    }
    setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, 0xd22, &info);
}

void loadNextPage__Q32UI5Pages12CourseSelectFRQ22UI26CtrlMenuCourseSelectCourseRQ22UI10PushButtonUl(CourseSelectPage* self, void* courses, PushButton* button) {
    if (self->state != 4) {
        return;
    }
    s32 course = button->buttonId;
    Section* current = sInstance__Q22UI10SectionMgr->curSection;
    s32 section = current->id;
    if (section == 0xa1 || section == 0x7d) {
        Page* votes = current->pages[0xa8];
        Page* page = castPage(votes, &typeInfo__Q32UI5Pages12RankingGraph);
        fn_1_106184(page, course);
        self->nextPageId = -1;
        endStateAnimated__Q22UI4PageFlf(self, 1, getAnimationFrameSize__Q22UI10PushButtonCFv(button));
    } else if (IsOnlineSection(section)) {
        sInstance__Q22UI10SectionMgr->params->lastCourse = course;
        Page* selection = getPage(0x92);
        Page* page = castPage(selection, &typeInfo__Q32UI5Pages4Vote);
        setVotedCourseId__Q32UI5Pages4VoteFQ22UI8CourseId(page, course);
        self->nextPageId = -1;
        endStateAnimated__Q22UI4PageFlf(self, 0, getAnimationFrameSize__Q22UI10PushButtonCFv(button));
    } else {
        sInstance__Q22UI10SectionMgr->params->lastCourse = course;
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId =
            static_cast<System::CourseId>(course);
        switch (System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode) {
        case System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL:
            loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x70, button);
            break;
        case System::RaceConfig::Settings::GAMEMODE_VS_RACE:
            MenuPage_requestChangeSection(self, 0x1a, button);
            SectionParams_setVStracks(sInstance__Q22UI10SectionMgr->params, course);
            break;
        }
    }
    self->isCourseChosen = true;
}

void onButtonClick__Q32UI5Pages12CourseSelectFRQ22UI10PushButtonUl(CourseSelectPage* self, PushButton* button) {
    if (self->state != 4) {
        return;
    }
    if (button->buttonId != -100) {
        return;
    }
    self->cups.hide(300.0f);
}

void CourseSelect_onExternalButtonSelect() {
}

void onButtonDeselect__Q32UI5Pages12CourseSelectFRQ22UI10PushButtonUl() {
}

void onBackPress__Q32UI5Pages12CourseSelectFUl(CourseSelectPage* self) {
    if (self->state != 4) {
        return;
    }
    self->cups.hide(300.0f);
    playSound__Q22UI4PageFUlUl(self, 6, -1);
}

void CourseSelect_beforeExitAnimations(CourseSelectPage* self) {
    beforeExitAnimations__Q32UI5Pages4MenuFv(self);
    if (self->getReplacement() == 0x6e && self->direction == 1) {
        endExitState__Q22UI4PageFv(self);
    }
}

void fn_1_3307C4(CourseSelectPage* self) {
    s32 section = sInstance__Q22UI10SectionMgr->curSection->id;
    if (section == 0xa1) {
        return;
    }
    if (section == 0x7d) {
        return;
    }
    Menu_unloadMovies(self);
}

void CourseSelect_onTimeout(CourseSelectPage* self) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Vote>(getPage(0x92));
    setVotedCourseId__Q32UI5Pages4VoteFQ22UI8CourseId(page, -1);
    self->nextPageId = -1;
    endStateAnimated__Q22UI4PageFlf(self, 0, 0.0f);
}

s32 CourseSelect_getPlayerBitfield(MenuPage* self) {
    return self->playerBitfield;
}

s32 CourseSelect_getActivePlayerBitfield(MenuPage* self) {
    return self->activePlayerBitfield;
}

void CourseSelect_setButtonHandlers(MenuPage* self, PushButton* button) {
    PushButton_setFrontHandler(button, self->frontHandler, 0);
    PushButton_setSelectHandler(button, self->selectHandler);
    PushButton_setDeselectHandler(button, self->deselectHandler);
}

void* CourseSelect_destroy(u8* self, s32 type) {
    if (self != 0) {
        u8* courses = self + 0x149c;
        if (courses != 0) {
            __dt__Q22UI15LayoutUIControlFv(courses + 0xb24, -1);
            __destroy_arr(courses + 0x174, __dt__Q22UI12CourseButtonFv, 0x26c, 4);
            __dt__Q22UI15LayoutUIControlFv(courses, 0);
        }
        u8* cups = self + 0x6c8;
        if (cups != 0) {
            __destroy_arr(cups + 0x174, __dt__Q22UI26CtrlMenuCourseSelectCupSubFv, 0x18c, 8);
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

RuntimeTypeInfo* CourseSelect_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages12CourseSelect;
}

void* __vt__Q32UI5Pages12CourseSelect[] = {
    0, 0, (void*)CourseSelect_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)CourseSelectPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)CourseSelectPage_onActivate, (void*)fn_1_3307C4, (void*)CourseSelect_beforeEntranceAnimations, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)CourseSelect_beforeExitAnimations, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)CourseSelect_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)CourseSelect_GetRuntimeTypeInfo, (void*)CourseSelect_onExternalButtonSelect, (void*)CourseSelect_getActivePlayerBitfield, (void*)CourseSelect_getPlayerBitfield,
    (void*)getManipulatorManager__Q32UI5Pages12CourseSelectFv, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)CourseSelect_createExternalControl, (void*)CourseSelect_createControl, (void*)CourseSelect_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
