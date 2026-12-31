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
};

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu; // MenuPage
extern RuntimeTypeInfo typeInfo__Q32UI5Pages12RankingGraph;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Vote;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages5YesNo;
RuntimeTypeInfo typeInfo__Q32UI5Pages9CupSelect(&typeInfo__Q32UI5Pages4Menu);
void __destroy_arr(void*, void (*)(void*, s32), u32, u32);
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void __dt__Q22UI4PageFv(void*, s32);
void __dt__Q22UI10PushButtonFv(void*, s32);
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
void onInit__Q32UI5Pages4MenuFv(MenuPage*);
void onActivate__Q32UI5Pages4MenuFv(MenuPage*);
void MenuPage_requestChangeSection(MenuPage*, s32, void*);
void setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(LayoutUIControl*, s32, const void*);
void createMoviePlayer__Q22UI7SectionFv(Section*);
s32 IsOnlineSection(s32 section);
void Menu_loadMovies(MenuPage*, const char* const*, s32);
void Menu_unloadMovies(MenuPage*);
void loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(MenuPage*, s32, void*);
void loadPrevPageWithDelay__Q32UI5Pages4MenuFf(MenuPage*, f32);
void onResume__Q32UI5Pages4MenuFv(MenuPage*);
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

struct DialogPage : Page {
    virtual void reset(); // 0x64

    u8 pad44[0x270 - 0x44];
    s32 choice;     // 0x270
    u8 pad274[8];
    s32 backChoice; // 0x27c
};

struct CourseVotePage : Page {
    u8 pad44[0x1b78 - 0x44];
    s32 selectedCourse; // 0x1b78
};

struct CupButtons : LayoutUIControl {
    PushButton buttons[8]; // 0x174
    u8 pad1414[0x28];
    s32 selected;          // 0x143c
    u8 pad1440[0x18c];
}; // 0x15cc

struct CupSelectPage : MenuPage {
    CupButtons cups;         // 0x6c4
    LayoutUIControl courses; // 0x1c90
    u8 pad1e04[0x5d0];
    s32 selectedCup;         // 0x23d4
    Page* dialog;            // 0x23d8
    f32* timer;              // 0x23dc
};

struct CupRecord {
    u8 pad00[0x56];
    bool isValid; // 0x56
    u8 pad57[9];
    s32 trophies; // 0x60
    s32 rank;     // 0x64
    u8 pad68[8];
}; // 0x70

struct License {
    u8 pad00[0x20];
    CupRecord cups[4][8]; // 0x20
    u8 padE20[0x85d0];
}; // 0x93f0

struct SaveDataManager {
    u8 pad00[0x36];
    s16 currentLicense;  // 0x36
    License licenses[4]; // 0x38
};

struct TextInfo {
    s32 intVals[9]; // 0x00
    s32 msgIds[4];  // 0x24
    u8 pad34[0x90];
}; // 0xc4

extern "C" {
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
extern void* sInstance__Q25Audio12SinglePlayer;
void setVotedCourseId__Q32UI5Pages4VoteFQ22UI8CourseId(Page*, s32);
void __ct__Q32UI4Text4InfoFv(TextInfo*);
s32 getCupForCourseId(s32 course);
LayoutUIControl* __ct__Q22UI26BlackBackControlForMessageFv(void*);
void load__Q22UI26BlackBackControlForMessageFPCcPCcPCc(LayoutUIControl*, const char*, const char*, const char*);
void setMessageBoxMsg__Q32UI5Pages5YesNoFUlPQ32UI4Text4Info(DialogPage*, s32, s32);

void load__Q22UI20CtrlMenuCupSelectCupFUlb(CupButtons*, s32, s32);
s32 isCupUnlocked__Q22UI20CtrlMenuCupSelectCupFl(s32);
void load__Q22UI23CtrlMenuCupSelectCourseFv(LayoutUIControl*);
void updateTrackList__Q22UI23CtrlMenuCupSelectCourseFl(LayoutUIControl*, s32);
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

inline Page* castPage(Page* p, const RuntimeTypeInfo* info) {
    if (p == 0) {
        return 0;
    }
    const RuntimeTypeInfo* t = info;
    if (p && p->getRuntimeTypeInfo()->IsDerivedFrom(t)) {
        return p;
    }
    return 0;
}

inline bool isTimerExpired(CupSelectPage* self) {
    return *self->timer <= 0.0f;
}

inline void openDialog(CupSelectPage* self, s32 msgId, s32 b0, s32 b1, s32 mode) {
    Page* raw = getPage(0x4e);
    DialogPage* p = (DialogPage*)castPage(raw, &typeInfo__Q32UI5Pages5YesNo);
    p->reset();
    setMessageBoxMsg__Q32UI5Pages5YesNoFUlPQ32UI4Text4Info(p, msgId, 0);
    fn_1_142250(p, 0, b0, 0, -1, 0);
    fn_1_142250(p, 1, b1, 0, -1, 0);
    p->backChoice = mode;
    self->dialog = self->addPageLayer(0x4E, 0);
}


extern "C" {

static const s32 sCourses[8][4] = {
    {0x08, 0x01, 0x02, 0x04},
    {0x00, 0x05, 0x06, 0x07},
    {0x09, 0x0f, 0x0b, 0x03},
    {0x0e, 0x0a, 0x0c, 0x0d},
    {0x10, 0x14, 0x19, 0x1a},
    {0x1b, 0x1f, 0x17, 0x12},
    {0x15, 0x1e, 0x1d, 0x11},
    {0x18, 0x16, 0x13, 0x1c},
};

Page* getPageById__Q32UI5Pages9CupSelectFQ22UI6PageId(s32 id) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Menu>(getPage(id));
    return dynamicCast<Page, &typeInfo__Q32UI5Pages9CupSelect>(page);
}

void RaceCupSelectPage_onInit(CupSelectPage* self) {
    self->selectedCup = 0;
    s32 sec = sInstance__Q22UI10SectionMgr->curSection->id;
    if (sec == 0xA1 || sec == 0x7D) {
        u32 v = self->internControlCount + 1;
        self->extraControlType = 0;
        self->internControlCount = v;
        self->hasBackButton = false;
    } else {
        self->extraControlType = 1;
        self->hasBackButton = true;
        createMoviePlayer__Q22UI7SectionFv(sInstance__Q22UI10SectionMgr->curSection);
    }
    switch (sInstance__Q22UI10SectionMgr->curSection->id) {
    case 0x4A:
        self->prevPageId = 0x6D;
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode =
            System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL;
        break;
    case 0x4B: {
        void* m = sInstance__Q25Audio12SinglePlayer;
        prepareSound__Q25Audio12SinglePlayerFUlb(m, getSoundId__Q22UI7SectionFQ22UI9SectionId(0x1A), 0);
        break;
    }
    }
    onInit__Q32UI5Pages4MenuFv(self);
    setTransitionSound__Q22UI4PageFUlUl(self, 0, 6);
}

PushButton* CupSelect_createExternalControl() {
    return 0;
}

void* CupSelect_createControl(CupSelectPage* self, s32 idx) {
    if (idx == 0) {
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->cups, 0);
        load__Q22UI20CtrlMenuCupSelectCupFUlb(&self->cups, 1, 0);
        return &self->cups;
    }
    if (idx == 1) {
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->nextControlId++, &self->courses, 0);
        load__Q22UI23CtrlMenuCupSelectCourseFv(&self->courses);
        return &self->courses;
    }
    if (idx == 2) {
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

void CupSelectPage_onActivate(CupSelectPage* self) {
    if (System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode ==
        System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX) {
        self->titleMessageId = 0xD4C;
    } else {
        self->titleMessageId = 0xD4D;
    }
    if (self->direction == 0) {
        self->selectedCup = getCupForCourseId(sInstance__Q22UI10SectionMgr->params->lastCourse);
        s32 sec = sInstance__Q22UI10SectionMgr->curSection->id;
        if (sec == 0x7D || sec == 0xA1) {
            Page* raw = getPage(0xa8);
            CourseVotePage* p = (CourseVotePage*)castPage(raw, &typeInfo__Q32UI5Pages12RankingGraph);
            if (p != 0) {
                self->selectedCup = getCupForCourseId(p->selectedCourse);
            }
        }
        if (isCupUnlocked__Q22UI20CtrlMenuCupSelectCupFl(self->selectedCup) == 0) {
            self->selectedCup = 0;
        }
    }
    onActivate__Q32UI5Pages4MenuFv(self);
    setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(self->getManipulatorManager(), 0);
    self->cups.init();

    const char* movies[1] = {"thp/course/cup_select.thp"};
    s32 sec = sInstance__Q22UI10SectionMgr->curSection->id;
    if (sec != 0xA1 && !IsOnlineSection(sec) && sInstance__Q22UI10SectionMgr->curSection->id != 0x7D) {
        Menu_loadMovies(self, movies, 1);
    }
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id) && self->direction == 1) {
        Menu_loadMovies(self, movies, 1);
    }
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id) && self->direction == 0) {
        openDialog(self, 0x10FE, 0x10FF, 0x1100, 0);
    }

    setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, 0, 0);
    TextInfo info;
    __ct__Q32UI4Text4InfoFv(&info);
    switch (System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode) {
    case System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL:
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, 0xD21, 0);
        break;
    case System::RaceConfig::Settings::GAMEMODE_VS_RACE: {
        s32 bmg = System::RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass + 0xD53;
        info.msgIds[0] = bmg;
        if (System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
            System::RaceConfig::Settings::MODE_FLAG_MIRROR) {
            info.msgIds[0] = bmg + 1;
        }
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(
            self->bottomText,
            (System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
             System::RaceConfig::Settings::MODE_FLAG_TEAMS) ? 0xD26 : 0xD23,
            &info
        );
        break;
    }
    }
}

void* CupSelect_getManipulatorManager(MenuPage* self) {
    return self->inputManager;
}

void CupSelect_afterControlUpdate(CupSelectPage* self) {
    if (self->state != 4) {
        return;
    }
    if (self->dialog != 0 && self->dialog->state != 4) {
        return;
    }
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id) && isTimerExpired(self)) {
        Page* raw = getPage(0x92);
        Page* p = castPage(raw, &typeInfo__Q32UI5Pages4Vote);
        setVotedCourseId__Q32UI5Pages4VoteFQ22UI8CourseId(p, -1);
        if (self->dialog != 0 && self->dialog->state == 4) {
            endStateAnimated__Q22UI4PageFlf(self->dialog, -1, 0.0f);
        }
        self->nextPageId = -1;
        endStateAnimated__Q22UI4PageFlf(self, 0, 0.0f);
    }
}

void updateText__Q32UI5Pages9CupSelectFRQ22UI20CtrlMenuCupSelectCupRQ22UI10PushButtonUl(CupSelectPage* self, CupButtons* cups) {
    s32 cup = cups->selected;
    updateTrackList__Q22UI23CtrlMenuCupSelectCourseFl(&self->courses, cup);
    if (System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode !=
        System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX) {
        return;
    }
    SaveDataManager* saves = spInstance__Q26System15SaveDataManager;
    s16 lic = saves->currentLicense;
    License* l = (lic >= 0) ? &saves->licenses[(u8)lic] : 0;
    s32 cls;
    if (System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
        System::RaceConfig::Settings::MODE_FLAG_MIRROR) {
        cls = 3;
    } else {
        cls = System::RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass;
    }
    TextInfo info;
    __ct__Q32UI4Text4InfoFv(&info);
    CupRecord* rec = &l->cups[cls][cup];
    if (rec == 0 || rec->isValid == 0) {
        info.msgIds[0] = cls + 0xD53;
        info.msgIds[1] = 0xD36;
        info.msgIds[2] = 0xD36;
    } else {
        info.msgIds[0] = cls + 0xD53;
        s32 rank = rec->rank;
        info.msgIds[1] = (rank == 3) ? 0xD36 : (rank + 0xD2A);
        info.msgIds[2] = rec->trophies + 0xD2D;
    }
    setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->bottomText, 0xD20, &info);
}

void loadNextPage__Q32UI5Pages9CupSelectFRQ22UI20CtrlMenuCupSelectCupRQ22UI10PushButtonUl(CupSelectPage* self, CupButtons* cups, PushButton* button) {
    if (self->state != 4) {
        return;
    }
    self->selectedCup = cups->selected;
    s32 cup = self->selectedCup;
    Section* cur = sInstance__Q22UI10SectionMgr->curSection;
    s32 sec = cur->id;
    if (sec != 0x7D && sec != 0xA1 && cup != getCupForCourseId(sInstance__Q22UI10SectionMgr->params->lastCourse)) {
        sInstance__Q22UI10SectionMgr->params->lastCourse = sCourses[cup][0];
    }
    s32 sec2 = sInstance__Q22UI10SectionMgr->curSection->id;
    if (sec2 == 0x7D || sec2 == 0xA1) {
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x6F, button);
    } else if (!IsOnlineSection(sec2)) {
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mCupId =
            static_cast<System::CupId>(self->selectedCup);
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId =
            static_cast<System::CourseId>(sCourses[self->selectedCup][0]);
        if (System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode ==
            System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX) {
            MenuPage_requestChangeSection(self, 0x19, button);
        } else {
            loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x6F, button);
        }
    } else {
        castPage(getPage(0x92), &typeInfo__Q32UI5Pages4Vote);
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x6F, button);
    }
}

void onButtonClick__Q32UI5Pages9CupSelectFRQ22UI10PushButtonUl(CupSelectPage* self) {
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id)) {
        openDialog(self, 0x10FE, 0x10FF, 0x1100, 0);
    } else if (sInstance__Q22UI10SectionMgr->curSection->id == 0x4B) {
        Page* raw = static_cast<const SectionMgr*>(sInstance__Q22UI10SectionMgr)->curSection->pages[0x4e];
        DialogPage* p = (DialogPage*)castPage(raw, &typeInfo__Q32UI5Pages5YesNo);
        p->reset();
        setMessageBoxMsg__Q32UI5Pages5YesNoFUlPQ32UI4Text4Info(p, 0xD8E, 0);
        fn_1_142250(p, 0, 0x7D2, 0, -1, 0);
        fn_1_142250(p, 1, 0x7D3, 0, -1, 0);
        p->backChoice = 1;
        self->dialog = self->addPageLayer(0x4E, 0);
    } else {
        loadPrevPageWithDelay__Q32UI5Pages4MenuFf(self, 0.0f);
    }
}

void CupSelect_onExternalButtonSelect() {
}

void onButtonDeselect__Q32UI5Pages9CupSelectFRQ22UI10PushButtonUl() {
}

void onBackPress__Q32UI5Pages9CupSelectFUl(CupSelectPage* self) {
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->id)) {
        Page* raw = getPage(0x4e);
        DialogPage* p = (DialogPage*)castPage(raw, &typeInfo__Q32UI5Pages5YesNo);
        p->reset();
        setMessageBoxMsg__Q32UI5Pages5YesNoFUlPQ32UI4Text4Info(p, 0x10FE, 0);
        fn_1_142250(p, 0, 0x10FF, 0, -1, 0);
        fn_1_142250(p, 1, 0x1100, 0, -1, 0);
        p->backChoice = 0;
        self->dialog = self->addPageLayer(0x4E, 0);
    } else {
        s32 sec = sInstance__Q22UI10SectionMgr->curSection->id;
        if (sec == 0xA1 || sec == 0x7D) {
            self->nextPageId = -1;
            endStateAnimated__Q22UI4PageFlf(self, 1, 0.0f);
        } else if (sec == 0x4B) {
            Page* raw = getPage(0x4e);
            DialogPage* p = (DialogPage*)castPage(raw, &typeInfo__Q32UI5Pages5YesNo);
            p->reset();
            setMessageBoxMsg__Q32UI5Pages5YesNoFUlPQ32UI4Text4Info(p, 0xD8E, 0);
            fn_1_142250(p, 0, 0x7D2, 0, -1, 0);
            fn_1_142250(p, 1, 0x7D3, 0, -1, 0);
            p->backChoice = 1;
            self->dialog = self->addPageLayer(0x4E, 0);
        } else {
            loadPrevPageWithDelay__Q32UI5Pages4MenuFf(self, 0.0f);
        }
    }
}

void CupSelect_onResume(CupSelectPage* self) {
    Page* dlg = self->dialog;
    if (dlg == 0) {
        onResume__Q32UI5Pages4MenuFv(self);
        return;
    }
    s32 sec = sInstance__Q22UI10SectionMgr->curSection->id;
    if (sec == 0x4B) {
        DialogPage* p = (DialogPage*)castPage(dlg, &typeInfo__Q32UI5Pages5YesNo);
        if (p->choice == 0) {
            forceChangeSectionWithDelayById__Q32UI5Pages4MenuFQ22UI9SectionIdf(self, 0x41, 0.0f);
        }
    } else if (IsOnlineSection(sec)) {
        if (self->timer != 0 && isTimerExpired(self)) {
            self->dialog = 0;
            return;
        }
        Page* raw = self->dialog;
        DialogPage* p = (DialogPage*)castPage(raw, &typeInfo__Q32UI5Pages5YesNo);
        switch (p->choice) {
        case 0:
            if (((self->unk424 == -1) ? -1 : (self->unk20 - self->unk424)) == -1) {
                const char* movies[1] = {"thp/course/cup_select.thp"};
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
}

void fn_1_331C44(CupSelectPage* self) {
    s32 section = sInstance__Q22UI10SectionMgr->curSection->id;
    if (section == 0xa1) {
        return;
    }
    if (section == 0x7d) {
        return;
    }
    Menu_unloadMovies(self);
}

void CupSelect_beforeEntranceAnimations(CupSelectPage* self) {
    if (self->getReplacement() == 0x6f && self->direction == 1) {
        endState__Q22UI4PageFv(self);
    }
    beforeEntranceAnimations__Q32UI5Pages4MenuFv(self);
}

void CupSelect_beforeExitAnimations(CupSelectPage* self) {
    if (self->getReplacement() == 0x6f && self->direction == 0) {
        endExitState__Q22UI4PageFv(self);
    }
    beforeExitAnimations__Q32UI5Pages4MenuFv(self);
}

void CupSelect_onTimeout(CupSelectPage* self) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Vote>(getPage(0x92));
    setVotedCourseId__Q32UI5Pages4VoteFQ22UI8CourseId(page, -1);
    if (self->dialog != 0 && self->dialog->state == 4) {
        endStateAnimated__Q22UI4PageFlf(self->dialog, -1, 0.0f);
    }
    self->nextPageId = -1;
    endStateAnimated__Q22UI4PageFlf(self, 0, 0.0f);
}

s32 CupSelect_getPlayerBitfield(MenuPage* self) {
    return self->playerBitfield;
}

s32 CupSelect_getActivePlayerBitfield(MenuPage* self) {
    return self->activePlayerBitfield;
}

void CupSelect_setButtonHandlers(MenuPage* self, PushButton* button) {
    PushButton_setFrontHandler(button, self->frontHandler, 0);
    PushButton_setSelectHandler(button, self->selectHandler);
    PushButton_setDeselectHandler(button, self->deselectHandler);
}

void* CupSelect_destroy(u8* self, s32 type) {
    if (self != 0) {
        u8* courses = self + 0x1c90;
        if (courses != 0) {
            __destroy_arr(courses + 0x174, __dt__Q22UI15LayoutUIControlFv, 0x174, 4);
            __dt__Q22UI15LayoutUIControlFv(courses, 0);
        }
        u8* cups = self + 0x6c4;
        if (cups != 0) {
            u8* extra = cups + 0x1440;
            if (extra != 0) {
                __dt__Q22UI15LayoutUIControlFv(extra + 0x18, 0);
            }
            __destroy_arr(cups + 0x174, __dt__Q22UI10PushButtonFv, 0x254, 8);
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

RuntimeTypeInfo* CupSelect_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages9CupSelect;
}

void* __vt__Q32UI5Pages9CupSelect[] = {
    0, 0, (void*)CupSelect_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)RaceCupSelectPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)CupSelectPage_onActivate, (void*)fn_1_331C44, (void*)CupSelect_beforeEntranceAnimations, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)CupSelect_beforeExitAnimations, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)CupSelect_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)CupSelect_onResume, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)CupSelect_GetRuntimeTypeInfo, (void*)CupSelect_onExternalButtonSelect, (void*)CupSelect_getActivePlayerBitfield, (void*)CupSelect_getPlayerBitfield,
    (void*)CupSelect_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)CupSelect_createExternalControl, (void*)CupSelect_createControl, (void*)CupSelect_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
