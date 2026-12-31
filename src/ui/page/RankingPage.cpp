// UI::ControlsManipulatorManager::setGlobalHandler by its real name
namespace UI {
enum Action { ACTION_NONE = -1 };
template <typename R, typename A> class PtmfHolderBase_1A;
class ControlsManipulatorManager {
public:
    void setGlobalHandler(Action action, const PtmfHolderBase_1A<void, unsigned long>& handler, bool repeats, bool noPointer);
};
} // namespace UI
static inline void MultiControlInputManager_setHandler(void* manager, int action, const void* handler, bool repeats, bool noPointer) {
    ((UI::ControlsManipulatorManager*)manager)->setGlobalHandler((UI::Action)action, *(const UI::PtmfHolderBase_1A<void, unsigned long>*)handler, repeats, noPointer);
}

// The ranking pages of the Mario Kart Channel: the crowd of Miis, ordered by time, for a course or a competition, and the
// page behind it.
// Class layouts and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;

struct RuntimeTypeInfo;
struct Page;
struct SaveRequester;
struct SectionParams;
struct SectionMgr;

extern "C" {
void __ct__Q32UI4Text4InfoFv(void*);
extern SectionMgr* sInstance__Q22UI10SectionMgr;
}

struct RuntimeTypeInfo {
    const RuntimeTypeInfo* parent;
    RuntimeTypeInfo(const RuntimeTypeInfo* parent) : parent(parent) {}
    bool IsDerivedFrom(const RuntimeTypeInfo* info) const {
        for (const RuntimeTypeInfo* it = this; it != 0; it = it->parent) {
            if (it == info) {
                return true;
            }
        }
        return false;
    }
};

// Pointer to a member function, as the compiler stores it.
struct MemberPointer {
    s32 adjust;
    s32 tableOffset;
    void* function;
};

// Calls a member function of a page when something happens, for example a button press.
struct Handler {
    void* vtable;
    void* subject;
    MemberPointer method;
};

// The class behind a handler with one argument.
struct Handler1 {
    struct Subject {};
    typedef void (Subject::*Method)(void*);
    virtual void operator()(void* argument);
    Subject* subject;
    Method method;
};

// The class behind a handler with two arguments.
struct Handler2 {
    struct Subject {};
    typedef void (Subject::*Method)(void*, void*);
    virtual void operator()(void* argument, void* argument2);
    Subject* subject;
    Method method;
};

// Values that are filled into a message.
struct TextInfo {
    u32 mIntValues[9];  // 0x00
    u32 mMessageIds[9]; // 0x24
    void* mMiis[9];     // 0x48
    u8 mLicenseIds[12]; // 0x6c
    s32 mPlayerIds[9];  // 0x78
    const wchar_t* mStrings[9]; // 0x9c
    bool mIsMultiplayer; // 0xc0
    TextInfo() { __ct__Q32UI4Text4InfoFv(this); }
};

struct ControlGroup {
    u8 data[0x14];
};

namespace UI {
// Base of everything that is drawn on a page.
struct LayoutUIControl {
    void* vtable;       // 0x000
    u8 pad04[0x78];
    f32 mDrawPriority;  // 0x07c
    u8 mIsHidden;       // 0x080
    u8 pad81[0x17];
    u8 mAnimator[0x10]; // 0x098
    u8 mLayout[0xcc];   // 0x0a8
}; // 0x174
}
using UI::LayoutUIControl;

namespace UI {
// Loads a layout archive into a control and finishes the control when it goes out of scope.
struct ControlLoader {
    ControlLoader(LayoutUIControl* control);
    ~ControlLoader();
    void load(const char* folder, const char* name, const char* variant, const char** animations);
    u64 data[5];
};
}
using UI::ControlLoader;

struct PushButton : LayoutUIControl {
    u8 pad174[0xc0];
    void* mOnClick;     // 0x234
    void* mOnSelect;    // 0x238
    void* mOnDeselect;  // 0x23c
    s32 mButtonId;      // 0x240
    u32 mPlayerFlags;   // 0x244
    u8 pad248[8];
    u32 mClickSoundId;  // 0x250
}; // 0x254

struct CtrlMenuBackButton : PushButton {
    u32 mMessageId;     // 0x254
    u32 unk258;
    f32 mAlpha;         // 0x25c
    void* mPane;        // 0x260
}; // 0x264

// Turns controller input into actions of a page. The first kind only knows the page itself.
struct ManipulatorManager {
    virtual void v08();
    virtual void v0c();
    virtual void init(u32 playerFlags, bool isMultiplayer); // 0x10
    virtual void v14();
    virtual void v18();
    virtual void activate(u32 playerFlags, u32 playerFlags2, bool isMultiplayer); // 0x1c
    virtual void deactivate(bool isMultiplayer);
    virtual void reset(); // 0x24
    u32 mActivePlayerFlags; // 0x4
    u32 mPlayerFlags;       // 0x8
    bool mIsInaccessible;   // 0xc
    bool mIsMultiplayer;    // 0xd
}; // 0x10

struct ControlsManipulatorManager : ManipulatorManager {
    u8 data[0x214];
}; // 0x224

// Base class of every menu page.
struct Page {
    virtual void dt();                            // 0x08
    virtual const char* getClassName();
    virtual s32 getNextPage();                    // 0x10
    virtual s32 isHomeMenuWorking();
    virtual bool isDvdEnabled();
    virtual void changeSectionBySceneChange(s32 section, s32 direction, f32 delay); // 0x1c
    virtual void changeSectionByReinit(s32 section, s32 direction, f32 delay);      // 0x20
    virtual Page* addPageLayer(s32 page, u32 direction);                           // 0x24
    virtual void onInit();
    virtual void onDispose();
    virtual void onActivate();                    // 0x30
    virtual void onDeactivate();
    virtual void beforeEntranceAnimations();
    virtual void afterEntranceAnimations();
    virtual void beforeExitAnimations();          // 0x40
    virtual void afterExitAnimations();
    virtual void beforeControlUpdate();
    virtual void afterControlUpdate();
    virtual void onUpdate();                      // 0x50
    virtual void onResume();
    virtual void onSectionChange();
    virtual void v5c();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x60
    s32 mPageId;          // 0x04
    s32 mState;           // 0x08
    bool mUpdateState;    // 0x0c
    u32 mAnimDirection;   // 0x10
    f32 mAnimationDelay;  // 0x14
    f32 mExitDelay;       // 0x18
    s32 mStateDuration;   // 0x1c
    s32 mDuration;        // 0x20
    ControlGroup mControlGroup; // 0x24
    void* mManipulatorManager;  // 0x38
    u32 mEntranceSoundId; // 0x3c
    u32 mExitSoundId;     // 0x40
}; // 0x44

enum SectionId {
    SECTION_NONE = -1,
};

struct Section {
    SectionId mId;        // 0x000
    u32 mAnimDirection;   // 0x004
    Page* mPages[0xd2];   // 0x008
    Page* mActivePages[11]; // 0x350
    u32 mLayerCount;      // 0x37c
    u8 pad380[8];
    bool mIsPointerHidden;  // 0x388
    bool mIsPaused;         // 0x389
    bool mIsPausedForPad;   // 0x38a: a controller is missing
    u8 pad38b[0x75];
    void* mMoviePlayer;   // 0x400
    void* mFriendList;    // 0x404
};

struct SectionPad {
    u8 data[0x5c];
};

struct SectionMgr {
    Section* curSection;  // 0x00
    s32 mBootSectionId;   // 0x04
    s32 unk08;
    s32 mNextSectionId;   // 0x0c
    s32 mPrevSectionId;   // 0x10
    u8 pad14[0x1c];
    s32 mFadeSceneAction; // 0x30: 1 restarts the scene after the fade, 2 changes it
    SectionPad mPads;     // 0x34
    SaveRequester* mSaveRequester; // 0x90
    void* mSystemMessages;         // 0x94
    SectionParams* mParams;        // 0x98
};

struct SaveRequester {
    u8 pad00[0xc];
    s32 mError;     // 0x0c
    u32 mErrorFlags; // 0x10
    bool mIsDisabled; // 0x14
    u8 pad15[0x37];
};

struct SectionParams {
    u8 pad000[0x3bc];
    s32 mCourseId;         // 0x3bc
    s32 unk3c0;
    s32 mGhostType;        // 0x3c4: which group of ghosts is open, 7 and up are the friends
    s32 mGhostCourseId;    // 0x3c8
    s32 mGhostLicenseId;   // 0x3cc
    u8 pad3d0[0xe8];
    s64 mLastGhostCheck;   // 0x4b8: when the page behind the main menu last looked for new ghosts
    u8 mGhostCheckResult[4]; // 0x4c0
    s32 mConnectionState;  // 0x4c4: 0 unknown, 1 set up, 2 no connection settings
};

static inline void setVtable(void* object, void** vtable) {
    *(void***)object = vtable;
}

// The page with this number, when the open section has one of the right class.
template <class T, const RuntimeTypeInfo* Info>
static inline T* derivedCast(Page* page) {
    const RuntimeTypeInfo* info = Info;
    if (page && page->getRuntimeTypeInfo()->IsDerivedFrom(info)) {
        return (T*)page;
    }
    return 0;
}

template <class T, const RuntimeTypeInfo* Info>
static inline T* dynamicCast(Page* page) {
    if (page == 0) {
        return 0;
    }
    return derivedCast<T, Info>(page);
}

static inline Page* getAnyPage(Section* section, u32 pageId) {
    return section->mPages[pageId];
}

template <class T, const RuntimeTypeInfo* Info>
static inline T* getPage(u32 pageId) {
    return dynamicCast<T, Info>(getAnyPage(sInstance__Q22UI10SectionMgr->curSection, pageId));
}

// The Miis that a page shows.
struct MiiGroup {
    u8 data[0x98];
};

extern "C" {
void __ct__Q22UI4PageFv(void*);
void __dt__Q22UI4PageFv(void*, int);
void setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(void*, void*);
void initControlGroup__Q22UI4PageFl(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void endStateAnimated__Q22UI4PageFlf(void*, s32, f32);
void setTransitionSound__Q22UI4PageFUlUl(void*, u32, u32);
void __ct__Q22UI18ManipulatorManagerFv(void*);
void __dt__Q22UI18ManipulatorManagerFv(void*, int);
void __ct__Q22UI26ControlsManipulatorManagerFv(void*);
void __dt__Q22UI26ControlsManipulatorManagerFv(void*, int);
void __ct__Q22UI15LayoutUIControlFv(void*);
void __dt__Q22UI15LayoutUIControlFv(void*, int);
void __dl__FPv(void*);
void setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(void*, u32, const void*);
void* getAnimationGroupById__Q22UI10UIAnimatorFUl(void*, u32);
void playAnimationAtFrame__Q22UI14AnimationGroupFUlf(void*, u32, f32);
extern void* __vt__Q22UI23CtrlMenuInstructionText[]; // CtrlMenuInstructionText
void __ct__Q22UI10PushButtonFv(void*);
void __dt__Q22UI10PushButtonFv(void*, int);
void load__Q22UI10PushButtonFPCcPCcPCcUlbb(void*, const char*, const char*, const char*, u32, u32, u32);
void PushButton_setFrontHandler(void*, void*, u32);
f32 getAnimationFrameSize__Q22UI10PushButtonCFv(void*);
extern void* ptr_Nwc24Manager__6System;
void* getMii__Q22UI8MiiGroupFl(MiiGroup*, u32 index);
extern void* __vt__Q22UI18CtrlMenuBackButton[]; // CtrlMenuBackButton
void load__Q22UI23CtrlMenuInstructionTextFv(void*);
void setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(void*, s32, const void*);
void setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(void*, u32);

}

struct RankingBack : Page {
    ManipulatorManager mManipulator; // 0x044
    LayoutUIControl mBackground;     // 0x054
    LayoutUIControl mGrid;           // 0x1c8
}; // 0x33c

// The class behind a handler with three arguments.
struct Handler3 {
    struct Subject {};
    typedef void (Subject::*Method)(void*, void*, void*);
    virtual void operator()(void* argument, void* argument2, void* argument3);
    Subject* subject;
    Method method;
};

// A value with an arrow on each side.
struct UpDownControl : LayoutUIControl {
    u8 pad174[0x90];
    s32 mSelected; // 0x204
    s32 mCount;    // 0x208
    u8 pad20c[0x3bc];
}; // 0x5c8

struct UpDownText {
    void* vtable;
};

// The text between the arrows.
struct TextUpDownControl : LayoutUIControl {
    UpDownText mText; // 0x174
    u8 pad178[0x2fc];
}; // 0x474

// The crowd of Miis.
struct RankingGraph {
    virtual void destroy(int type); // 0x08
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void load(); // 0x3c
    u8 pad004[0x78];
    f32 mDrawPriority;   // 0x07c
    u8 pad080[0xf4];
    MiiGroup mMiis;      // 0x174
};

enum Area {
    AREA_REGION,
    AREA_CONTINENT,
    AREA_WORLD,
};

enum PageId {
    PAGE_NONE = -1,
    PAGE_GLOBE = 0x95,
    PAGE_COURSE_RANKING = 0xa8,
    PAGE_COMPETITION_RANKING = 0xa9,
    PAGE_GHOST_MANAGER = 0xac,
    PAGE_RANKING_DETAIL = 0xae,
};

struct RankingPage : Page {
    Handler mOnCourseChange;          // 0x044
    Handler mOnCourseClick;           // 0x058
    Handler mOnCourseText;            // 0x06c
    Handler mOnCompetitionChange;     // 0x080
    Handler mOnCompetitionText;       // 0x094
    Handler mOnAreaChange;            // 0x0a8
    Handler mOnAreaText;              // 0x0bc
    Handler mOnBackClick;             // 0x0d0
    Handler mOnBackPress;             // 0x0e4
    ControlsManipulatorManager mManipulator; // 0x0f8
    UpDownControl mTarget;            // 0x031c: the course or the competition
    TextUpDownControl mTargetText;    // 0x08e4
    UpDownControl mAreaControl;       // 0x0d58
    TextUpDownControl mAreaText;      // 0x1320
    RankingGraph* mGraph;             // 0x1794
    CtrlMenuBackButton mBackButton;   // 0x1798
    LayoutUIControl mInstruction;     // 0x19fc
    s32 mNextPage;                    // 0x1b70
    s32 mArea;                        // 0x1b74
    s32 mSelectedId;                  // 0x1b78: the open course or competition
    s32 mCourseIds[32];               // 0x1b7c
    s32 mCompetitionIds[10];          // 0x1bfc
    bool mIsListOutdated;             // 0x1c24
    bool mIsReady;                    // 0x1c25
}; // 0x1c28

struct CompetitionData {
    u8 pad00[0x16];
    u8 mPicture; // 0x16
};

struct Competition {
    Competition() : mHasData(false), mData(0) {}
    bool mHasData;
    CompetitionData* mData; // 0x04
    s32 mId;                // 0x08
    u32 unk0c;
    const wchar_t* mTitle;  // 0x10
    u32 unk14;
    bool mHasStarted;       // 0x18
}; // 0x1c

struct CompetitionPicture {
    s32 mId;
    s32 unk4;
};

namespace UI {
namespace Pages {
class Globe {
public:
    static const RuntimeTypeInfo typeInfo;
};
} // namespace Pages
} // namespace UI

struct GlobePage;
struct GhostManagerPage;
struct RankingDetailPage;

extern "C" {
void __ct__Q22UI13UpDownControlFv(UpDownControl*);
void __dt__Q22UI13UpDownControlFv(UpDownControl*, int);
void UpDownControl_load(UpDownControl*, u32 count, u32 selected, const char* folder, const char* name, const char* variant,
    const char* rightName, const char* rightVariant, const char* leftName, const char* leftVariant, UpDownText* text,
    u32 playerFlags, u32, bool, bool isLooped, bool); // UpDownControl::load
void UpDownControl_setOnChangeHandler(UpDownControl*, Handler* handler);   // UpDownControl::setChangeHandler
void UpDownControl_setOnClickHandler(UpDownControl*, Handler* handler);   // UpDownControl::setClickHandler
void fn_1_12EC8C(UpDownControl*, u32 player);         // UpDownControl::selectDefault
void UpDownControl_selectInitial_count_initial_(UpDownControl*, u32 count, u32 selected); // UpDownControl::setCount
void fn_1_12ED44(UpDownControl*, s32 selected, bool); // UpDownControl::setSelected
void __ct__Q22UI22TextUpDownValueControlFv(TextUpDownControl*);                 // TextUpDownControl::TextUpDownControl
void __dt__Q22UI22TextUpDownValueControlFv(TextUpDownControl*, int);            // TextUpDownControl::~TextUpDownControl
void TextUpDownValueControl_load(TextUpDownControl*, const char* folder, const char* name, const char* variant, const char* textName,
    const char* textVariant);                         // TextUpDownControl::load
void TextUpDownValueControl_setOnTextChangeHandler(TextUpDownControl*, Handler* handler); // TextUpDownControl::setTextHandler
void setPicturePane__Q22UI15LayoutUIControlFPCcPCc(void*, const char* pane, const char* picture);
bool picturePaneExists__Q22UI15LayoutUIControlFPCc(void*, const char* picture);
void setPaneVisibility__Q22UI15LayoutUIControlFPCcb(void*, const char* pane, bool isVisible);
void* __nw__FUl(u32);
RankingGraph* __ct__Q22UI29RankingGraphControlTimeAttackFv(void*); // RankingGraphControlTimeAttack
RankingGraph* __ct__Q22UI24RankingGraphControlEventFv(void*); // RankingGraphControlCompetition
s32 SectionParams_trackIdxToCourseId(s32 index);        // the course at this place of the list
s32 getCupForCourseId(s32 course);
bool IsCupUnlocked(s32 cup, s32 engineClass, bool isMirror, bool);
void getCompetitionWrapper(void* nwc24Manager, Competition*);
void fn_1_15BA28(void* nwc24Manager, s32* oldestId);
const wchar_t* fn_1_15BFDC(void* nwc24Manager, s32 id);
void fn_1_15BF34(void* nwc24Manager, s32 id, CompetitionPicture*);
void scheduleDisconnection__Q22UI7SectionFv(Section*); // Section: ends the connection
void getPageById__Q32UI5Pages9CupSelectFQ22UI6PageId(s32 page); // sets the page that the next page leads back to
void SaveDataManager_getLongitude(void* saveDataManager, u16* latitude);
void SaveDataManager_getLatitude(void* saveDataManager, u16* longitude);
void setView0__Q32UI5Pages5GlobeFv(GlobePage*);                                // shows the whole world
void setPosition5__Q32UI5Pages5GlobeFUsUs(GlobePage*, u16 latitude, u16 longitude);   // shows a continent
void setPosition6__Q32UI5Pages5GlobeFUsUs(GlobePage*, u16 latitude, u16 longitude);   // shows a country
void setFriendMii__Q32UI5Pages19ChannelGhostManagerFPQ26System3Mii(GhostManagerPage*, void* mii);
void setRanking__Q32UI5Pages21RankingTopTenDownloadFll(RankingDetailPage*, s32 course, s32 area);
int snprintf(char*, unsigned long, const char*, ...);
extern void* spInstance__Q26System15SaveDataManager;
extern const RuntimeTypeInfo typeInfo__Q32UI5Pages19ChannelGhostManager; // of ChannelGhostManager
extern const RuntimeTypeInfo typeInfo__Q32UI5Pages21RankingTopTenDownload; // of RankingDetail
extern const RuntimeTypeInfo typeInfo__Q22UI4Page;
extern const RuntimeTypeInfo typeInfo__Q22UI15LayoutUIControl;
extern const RuntimeTypeInfo lbl_1_bss_4690(&typeInfo__Q22UI4Page); // of RankingBack
extern const RuntimeTypeInfo lbl_1_bss_4694(&typeInfo__Q22UI15LayoutUIControl); // of the control behind the ranking
extern const RuntimeTypeInfo typeInfo__Q32UI5Pages12RankingGraph(&typeInfo__Q22UI4Page); // of RankingPage
extern void* lbl_1_data_8464[];
extern void* lbl_1_data_84C8[];
extern void* lbl_1_data_84D4[];
extern void* lbl_1_data_84E0[];
extern void* lbl_1_data_84F8[];
extern void* lbl_1_data_8510[];
extern void* lbl_1_data_8528[];
extern void* lbl_1_data_858C[];

static const char lbl_1_rodata_7CF8[8] = "Loop";
static const char lbl_1_rodata_7D00[8] = "Loop";

void fn_1_104F4C(LayoutUIControl*);
void fn_1_105A9C(RankingPage*);
void RankingGraphPage_onTAUpDownChange(RankingPage*, UpDownControl*, u32 player, s32 selected);
void RankingGraphPage_onTAUpDownClick(RankingPage*, UpDownControl*, u32 player);
void RankingGraphPage_onTATextChange(RankingPage*, LayoutUIControl*, s32 selected);
void RankingGraphPage_onCompetitionUpDownChange(RankingPage*, UpDownControl*, u32 player, s32 selected);
void RankingGraphPage_onCompetitionTextChange(RankingPage*, LayoutUIControl*, s32 selected);
void RankingGraphPage_onRankingTypeUpDownChange(RankingPage*, UpDownControl*, u32 player, s32 selected);
void RankingGraphPage_onRankingTypeTextChange(RankingPage*, LayoutUIControl*, s32 selected);
void RankingGraphPage_onBackButtonClick(RankingPage*, PushButton*, u32 player);
void RankingGraphPage_onBackPress(RankingPage*, u32 player);

// RankingBack::RankingBack
RankingBack* __ct__Q32UI5Pages17RankingBackgroundFv(RankingBack* self) {
    __ct__Q22UI4PageFv(self);
    setVtable(self, lbl_1_data_8528);
    __ct__Q22UI18ManipulatorManagerFv(&self->mManipulator);
    LayoutUIControl* background = &self->mBackground;
    __ct__Q22UI15LayoutUIControlFv(background);
    setVtable(background, lbl_1_data_858C);
    __ct__Q22UI15LayoutUIControlFv(&self->mGrid);
    return self;
}

// RankingBack::~RankingBack
RankingBack* RankingBackPage_destroy(RankingBack* self, int type) {
    if (self != 0) {
        __dt__Q22UI15LayoutUIControlFv(&self->mGrid, -1);
        if (&self->mBackground) {
            __dt__Q22UI15LayoutUIControlFv(&self->mBackground, 0);
        }
        __dt__Q22UI18ManipulatorManagerFv(&self->mManipulator, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// RankingBack::onInit
void RankingBackPage_init(RankingBack* self) {
    self->mManipulator.init(0, false);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, &self->mManipulator);
    initControlGroup__Q22UI4PageFl(self, 2);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 0, &self->mBackground, 0);
    fn_1_104F4C(&self->mBackground);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 1, &self->mGrid, 0);
    {
        ControlLoader loader(&self->mGrid);
        loader.load("ranking", "RankingGrid", "Grid", 0);
    }
    setTransitionSound__Q22UI4PageFUlUl(self, 0, 0);
}

// RankingBackControl::getClassName
const char* RankingBackControl_getTypeName() {
    return "RankingBackPage::RankingBackControl";
}

// RankingBackControl::RankingBackControl
LayoutUIControl* RankingBackControl_construct(LayoutUIControl* self) {
    __ct__Q22UI15LayoutUIControlFv(self);
    setVtable(self, lbl_1_data_858C);
    return self;
}

// RankingBackControl::~RankingBackControl
LayoutUIControl* RankingBackControl_destroy(LayoutUIControl* self, int type) {
    if (self != 0) {
        __dt__Q22UI15LayoutUIControlFv(self, 0);
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// RankingBackControl::load
void fn_1_104F4C(LayoutUIControl* self) {
    ControlLoader loader(self);
    const char* animations[4] = {lbl_1_rodata_7CF8, lbl_1_rodata_7D00, 0, 0};
    loader.load("ranking", "RankingBack", "RankingBack", animations);
}

// RankingBackControl::initSelf
void fn_1_104FC4(LayoutUIControl* self) {
    playAnimationAtFrame__Q22UI14AnimationGroupFUlf(getAnimationGroupById__Q22UI10UIAnimatorFUl(self->mAnimator, 0), 0, 0.0f);
}

void fn_1_104FFC() {}

MemberPointer lbl_1_data_83F8 = {0, -1, (void*)RankingGraphPage_onTAUpDownChange};
MemberPointer lbl_1_data_8404 = {0, -1, (void*)RankingGraphPage_onTAUpDownClick};
MemberPointer lbl_1_data_8410 = {0, -1, (void*)RankingGraphPage_onTATextChange};
MemberPointer lbl_1_data_841C = {0, -1, (void*)RankingGraphPage_onCompetitionUpDownChange};
MemberPointer lbl_1_data_8428 = {0, -1, (void*)RankingGraphPage_onCompetitionTextChange};
MemberPointer lbl_1_data_8434 = {0, -1, (void*)RankingGraphPage_onRankingTypeUpDownChange};
MemberPointer lbl_1_data_8440 = {0, -1, (void*)RankingGraphPage_onRankingTypeTextChange};
MemberPointer lbl_1_data_844C = {0, -1, (void*)RankingGraphPage_onBackButtonClick};
MemberPointer lbl_1_data_8458 = {0, -1, (void*)RankingGraphPage_onBackPress};

// Fills in a handler: which object it calls and which of its functions.
static inline void setHandler(Handler& handler, void* vtable, void* subject, MemberPointer method) {
    Handler* target = &handler;
    void* object = subject;
    target->vtable = vtable;
    target->subject = object;
    target->method = method;
}

// RankingPage::RankingPage
RankingPage* __ct__Q32UI5Pages12RankingGraphFv(RankingPage* self) {
    __ct__Q22UI4PageFv(self);
    RankingPage* page = self;
    setVtable(page, lbl_1_data_8464);
    setHandler(self->mOnCourseChange, lbl_1_data_8510, page, lbl_1_data_83F8);
    setHandler(self->mOnCourseClick, lbl_1_data_84F8, page, lbl_1_data_8404);
    setHandler(self->mOnCourseText, lbl_1_data_84E0, page, lbl_1_data_8410);
    setHandler(self->mOnCompetitionChange, lbl_1_data_8510, page, lbl_1_data_841C);
    setHandler(self->mOnCompetitionText, lbl_1_data_84E0, page, lbl_1_data_8428);
    setHandler(self->mOnAreaChange, lbl_1_data_8510, page, lbl_1_data_8434);
    setHandler(self->mOnAreaText, lbl_1_data_84E0, page, lbl_1_data_8440);
    setHandler(self->mOnBackClick, lbl_1_data_84D4, page, lbl_1_data_844C);
    setHandler(self->mOnBackPress, lbl_1_data_84C8, page, lbl_1_data_8458);
    __ct__Q22UI26ControlsManipulatorManagerFv(&self->mManipulator);
    __ct__Q22UI13UpDownControlFv(&self->mTarget);
    __ct__Q22UI22TextUpDownValueControlFv(&self->mTargetText);
    __ct__Q22UI13UpDownControlFv(&self->mAreaControl);
    __ct__Q22UI22TextUpDownValueControlFv(&self->mAreaText);
    CtrlMenuBackButton* button = &self->mBackButton;
    __ct__Q22UI10PushButtonFv(button);
    button->vtable = __vt__Q22UI18CtrlMenuBackButton;
    button->mMessageId = 0x7d1;
    button->unk258 = 0;
    button->mAlpha = 0.0f;
    LayoutUIControl* instruction = &self->mInstruction;
    __ct__Q22UI15LayoutUIControlFv(instruction);
    instruction->vtable = __vt__Q22UI23CtrlMenuInstructionText;
    self->mIsListOutdated = false;
    return self;
}

// RankingPage::~RankingPage
RankingPage* RankingGraphPage_destroy(RankingPage* self, int type) {
    if (self != 0) {
        setVtable(self, lbl_1_data_8464);
        if (self->mGraph) {
            self->mGraph->destroy(1);
        }
        if (&self->mInstruction) {
            __dt__Q22UI15LayoutUIControlFv(&self->mInstruction, 0);
        }
        if (&self->mBackButton) {
            __dt__Q22UI10PushButtonFv(&self->mBackButton, 0);
        }
        __dt__Q22UI22TextUpDownValueControlFv(&self->mAreaText, -1);
        __dt__Q22UI13UpDownControlFv(&self->mAreaControl, -1);
        __dt__Q22UI22TextUpDownValueControlFv(&self->mTargetText, -1);
        __dt__Q22UI13UpDownControlFv(&self->mTarget, -1);
        __dt__Q22UI26ControlsManipulatorManagerFv(&self->mManipulator, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (type > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

static inline SectionParams* getParams() {
    return sInstance__Q22UI10SectionMgr->mParams;
}

// RankingPage::onInit
void RankingPage_onInit(RankingPage* self) {
    bool isLooped;
    s32 selected;
    bool sendsToNext;
    s32 count;
    self->mSelectedId = -1;
    self->mManipulator.init(1, false);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, &self->mManipulator);
    setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(&self->mManipulator, 3);
    MultiControlInputManager_setHandler(&self->mManipulator, 1, &self->mOnBackPress, 0, 0);
    initControlGroup__Q22UI4PageFl(self, 5);
    switch (self->mPageId) {
    case PAGE_COURSE_RANKING:
        count = 0;
        selected = 0;
        for (s32 i = 0; i < 32; i++) {
            s32 course = SectionParams_trackIdxToCourseId(i);
            s32 cup = getCupForCourseId(course);
            if (IsCupUnlocked(cup, 0, 0, 0) || IsCupUnlocked(cup, 1, 0, 0) || IsCupUnlocked(cup, 2, 0, 0) || IsCupUnlocked(cup, 2, 1, 0)) {
                self->mCourseIds[count] = course;
                if (course == getParams()->mCourseId) {
                    selected = count;
                }
                count++;
            }
        }
        isLooped = true;
        sendsToNext = true;
        break;
    case PAGE_COMPETITION_RANKING: {
        Competition competition;
        getCompetitionWrapper(ptr_Nwc24Manager__6System, &competition);
        self->mCompetitionIds[0] = competition.mId;
        count = 1;
        selected = 0;
        isLooped = false;
        sendsToNext = false;
        self->mIsListOutdated = true;
        break;
    }
    }
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 1, &self->mTarget, 0);
    UpDownControl_load(&self->mTarget, count, selected, "ranking", "RankingTargetUpDownBase", "TargetUpDownBase",
        "RankingTargetUpDownButtonRight", "TargetRightButton", "RankingTargetUpDownButtonLeft", "TargetLeftButton",
        &self->mTargetText.mText, 1, 0, false, isLooped, sendsToNext);
    TextUpDownValueControl_load(&self->mTargetText, "ranking", "RankingTargetUpDownValue", "Value", "RankingTargetUpDownText", "Text");
    switch (self->mPageId) {
    case PAGE_COURSE_RANKING:
        UpDownControl_setOnChangeHandler(&self->mTarget, &self->mOnCourseChange);
        UpDownControl_setOnClickHandler(&self->mTarget, &self->mOnCourseClick);
        TextUpDownValueControl_setOnTextChangeHandler(&self->mTargetText, &self->mOnCourseText);
        break;
    case PAGE_COMPETITION_RANKING:
        UpDownControl_setOnChangeHandler(&self->mTarget, &self->mOnCompetitionChange);
        TextUpDownValueControl_setOnTextChangeHandler(&self->mTargetText, &self->mOnCompetitionText);
        break;
    }
    switch (getParams()->unk3c0) {
    case 0:
        self->mArea = AREA_REGION;
        break;
    case 1:
        self->mArea = AREA_CONTINENT;
        break;
    case 2:
        self->mArea = AREA_WORLD;
        break;
    }
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 2, &self->mAreaControl, 0);
    UpDownControl_load(&self->mAreaControl, 3, self->mArea, "ranking", "RankingAreaUpDownBase", "AreaUpDownBase",
        "RankingAreaUpDownButtonRight", "AreaRightButton", "RankingAreaUpDownButtonLeft", "AreaLeftButton",
        &self->mAreaText.mText, 1, 0, false, false, false);
    UpDownControl_setOnChangeHandler(&self->mAreaControl, &self->mOnAreaChange);
    TextUpDownValueControl_load(&self->mAreaText, "ranking", "RankingAreaUpDownValue", "Value", "RankingAreaUpDownText", "Text");
    TextUpDownValueControl_setOnTextChangeHandler(&self->mAreaText, &self->mOnAreaText);
    switch (self->mPageId) {
    case PAGE_COURSE_RANKING: {
        void* memory = __nw__FUl(0x1c684);
        if (memory) {
            memory = __ct__Q22UI29RankingGraphControlTimeAttackFv(memory);
        }
        self->mGraph = (RankingGraph*)memory;
        break;
    }
    case PAGE_COMPETITION_RANKING: {
        void* memory = __nw__FUl(0x1bdac);
        if (memory) {
            memory = __ct__Q22UI24RankingGraphControlEventFv(memory);
        }
        self->mGraph = (RankingGraph*)memory;
        break;
    }
    }
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 0, self->mGraph, 0);
    self->mGraph->load();
    self->mGraph->mDrawPriority = -1.0f;
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 3, &self->mBackButton, 0);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(&self->mBackButton, "button", "Back", "ButtonBack", 1, 0, 1);
    self->mBackButton.mButtonId = 3;
    PushButton_setFrontHandler(&self->mBackButton, &self->mOnBackClick, 0);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 4, &self->mInstruction, 0);
    load__Q22UI23CtrlMenuInstructionTextFv(&self->mInstruction);
    fn_1_12EC8C(&self->mTarget, 0);
    setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(&self->mInstruction, 0, 0);
}

// RankingPage::onDispose
void RankingGraphPage_onDispose(RankingPage* self) {
    scheduleDisconnection__Q22UI7SectionFv(sInstance__Q22UI10SectionMgr->curSection);
    if (self->mPageId == PAGE_COURSE_RANKING) {
        getParams()->mCourseId = self->mSelectedId;
        switch (self->mArea) {
        case AREA_WORLD:
            getParams()->unk3c0 = 2;
            break;
        case AREA_CONTINENT:
            getParams()->unk3c0 = 1;
            break;
        case AREA_REGION:
            getParams()->unk3c0 = 0;
            break;
        }
    }
}

// Turns the globe behind the ranking to the chosen part of the world.
static inline void showArea(RankingPage* self) {
    GlobePage* globe = getPage<GlobePage, &UI::Pages::Globe::typeInfo>(PAGE_GLOBE);
    u16 latitude;
    u16 longitude;
    SaveDataManager_getLongitude(spInstance__Q26System15SaveDataManager, &latitude);
    SaveDataManager_getLatitude(spInstance__Q26System15SaveDataManager, &longitude);
    switch (self->mArea) {
    case AREA_WORLD:
        setView0__Q32UI5Pages5GlobeFv(globe);
        break;
    case AREA_CONTINENT:
        setPosition5__Q32UI5Pages5GlobeFUsUs(globe, latitude, longitude);
        break;
    case AREA_REGION:
        setPosition6__Q32UI5Pages5GlobeFUsUs(globe, latitude, longitude);
        break;
    }
}

// RankingPage::onActivate
void RankingPage_onActivate(RankingPage* self) {
    if (self->mPageId == PAGE_COMPETITION_RANKING && self->mIsListOutdated) {
        fn_1_105A9C(self);
        self->mIsListOutdated = false;
    }
    fn_1_12EC8C(&self->mTarget, 0);
    setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(&self->mInstruction, 0, 0);
    switch (self->mPageId) {
    case PAGE_COURSE_RANKING:
        self->mSelectedId = self->mCourseIds[self->mTarget.mSelected];
        self->mIsReady = false;
        break;
    case PAGE_COMPETITION_RANKING:
        self->mSelectedId = self->mCompetitionIds[self->mTarget.mSelected];
        self->mIsReady = false;
        break;
    }
    self->mArea = self->mAreaControl.mSelected;
    showArea(self);
    self->mIsReady = false;
    self->mNextPage = PAGE_NONE;
    self->mIsReady = false;
}

// RankingPage::updateCompetitions: lists the open competition and those before it
void fn_1_105A9C(RankingPage* self) {
    Competition competition;
    s32 oldestId;
    getCompetitionWrapper(ptr_Nwc24Manager__6System, &competition);
    fn_1_15BA28(ptr_Nwc24Manager__6System, &oldestId);
    s32 count = 0;
    for (s32 i = 0; i < 10; i++) {
        s32 id = competition.mId + i - 9;
        if (id >= oldestId && (id < competition.mId || (id == competition.mId && !competition.mHasStarted))) {
            self->mCompetitionIds[count] = id;
            count++;
        }
    }
    UpDownControl_selectInitial_count_initial_(&self->mTarget, count, count - 1);
}

// RankingPage::onCourseChange
void RankingGraphPage_onTAUpDownChange(RankingPage* self, UpDownControl* control, u32 player, s32 selected) {
    self->mSelectedId = self->mCourseIds[selected];
    self->mIsReady = false;
}

// RankingPage::onCourseClick
void RankingGraphPage_onTAUpDownClick(RankingPage* self, UpDownControl* control, u32 player) {
    getPageById__Q32UI5Pages9CupSelectFQ22UI6PageId(0x6e);
    self->addPageLayer(0x6e, 0);
}

// RankingPage::onCourseText
void RankingGraphPage_onTATextChange(RankingPage* self, LayoutUIControl* text, s32 selected) {
    s32 course = self->mCourseIds[selected];
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(text, course + 0x2454, 0);
    char picture[15];
    snprintf(picture, sizeof(picture), "id%02d", course);
    setPicturePane__Q22UI15LayoutUIControlFPCcPCc(text, "course_bg", picture);
}

// RankingPage::onCompetitionChange
void RankingGraphPage_onCompetitionUpDownChange(RankingPage* self, UpDownControl* control, u32 player, s32 selected) {
    self->mSelectedId = self->mCompetitionIds[selected];
    self->mIsReady = false;
}

// RankingPage::onCompetitionText
void RankingGraphPage_onCompetitionTextChange(RankingPage* self, LayoutUIControl* text, s32 selected) {
    s32 id = self->mCompetitionIds[selected];
    Competition competition;
    getCompetitionWrapper(ptr_Nwc24Manager__6System, &competition);
    const wchar_t* title;
    CompetitionPicture competitionPicture;
    if (competition.mId == id) {
        title = competition.mTitle;
        competitionPicture.mId = competition.mData->mPicture;
    } else {
        title = fn_1_15BFDC(ptr_Nwc24Manager__6System, id);
        fn_1_15BF34(ptr_Nwc24Manager__6System, id, &competitionPicture);
    }
    TextInfo info;
    info.mStrings[0] = title;
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(text, 0x19ca, &info);
    char picture[15];
    snprintf(picture, sizeof(picture), "id%02d", competitionPicture.mId);
    if (picturePaneExists__Q22UI15LayoutUIControlFPCc(text, picture)) {
        setPicturePane__Q22UI15LayoutUIControlFPCcPCc(text, "course_bg", picture);
        setPaneVisibility__Q22UI15LayoutUIControlFPCcb(text, "course_bg", true);
    } else {
        setPaneVisibility__Q22UI15LayoutUIControlFPCcb(text, "course_bg", false);
    }
}

// RankingPage::onAreaChange
void RankingGraphPage_onRankingTypeUpDownChange(RankingPage* self, UpDownControl* control, u32 player, s32 selected) {
    self->mArea = selected;
    showArea(self);
    self->mIsReady = false;
}

// RankingPage::onAreaText
void RankingGraphPage_onRankingTypeTextChange(RankingPage* self, LayoutUIControl* text, s32 selected) {
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(text, selected + 0x1771, 0);
}

// RankingPage::onBackClick
void RankingGraphPage_onBackButtonClick(RankingPage* self, PushButton* button, u32 player) {
    f32 delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
    self->changeSectionBySceneChange(0x7b, 1, delay);
}

// RankingPage::onBackPress
void RankingGraphPage_onBackPress(RankingPage* self, u32 player) {
    self->changeSectionBySceneChange(0x7b, 1, 0.0f);
}

// RankingPage::setInstruction
void setInstruction__Q32UI5Pages12RankingGraphFlPCQ32UI4Text4Info(RankingPage* self, s32 messageId, const TextInfo* info) {
    setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(&self->mInstruction, messageId, info);
}

// RankingPage::openGhost
void openGhost__Q32UI5Pages12RankingGraphFlllf(RankingPage* self, s32 ghostType, s32 licenseId, s32 miiIndex, f32 delay) {
    getParams()->mGhostType = ghostType;
    getParams()->mGhostLicenseId = licenseId;
    getParams()->mGhostCourseId = self->mSelectedId;
    if (miiIndex >= 0) {
        GhostManagerPage* page = getPage<GhostManagerPage, &typeInfo__Q32UI5Pages19ChannelGhostManager>(PAGE_GHOST_MANAGER);
        setFriendMii__Q32UI5Pages19ChannelGhostManagerFPQ26System3Mii(page, getMii__Q22UI8MiiGroupFl(&self->mGraph->mMiis, miiIndex));
    }
    self->mNextPage = PAGE_GHOST_MANAGER;
    endStateAnimated__Q22UI4PageFlf(self, 0, delay);
    self->mIsReady = false;
}

// RankingPage::openDetail
void openDetail__Q32UI5Pages12RankingGraphFf(RankingPage* self, f32 delay) {
    RankingDetailPage* page = getPage<RankingDetailPage, &typeInfo__Q32UI5Pages21RankingTopTenDownload>(PAGE_RANKING_DETAIL);
    setRanking__Q32UI5Pages21RankingTopTenDownloadFll(page, self->mSelectedId, self->mArea);
    self->mNextPage = PAGE_RANKING_DETAIL;
    endStateAnimated__Q22UI4PageFlf(self, 0, delay);
}

// RankingPage::setCourse
void fn_1_106184(RankingPage* self, u32 course) {
    if (course <= 31) {
        s32 index = -1;
        for (s32 i = 0; i < self->mTarget.mCount; i++) {
            if ((s32)course == self->mCourseIds[i]) {
                index = i;
                break;
            }
        }
        fn_1_12ED44(&self->mTarget, index, true);
        self->mIsReady = false;
    }
}

// RankingPage::setSelectedCourse
void fn_1_106208(RankingPage* self, s32 course) {
    self->mSelectedId = course;
    self->mIsReady = false;
}

// RankingPage::setSelectedCompetition
void fn_1_106218(RankingPage* self, s32 competition) {
    self->mSelectedId = competition;
    self->mIsReady = false;
}

// RankingPage::setArea
void fn_1_106228(RankingPage* self, s32 area) {
    self->mArea = area;
    GlobePage* globe = getPage<GlobePage, &UI::Pages::Globe::typeInfo>(PAGE_GLOBE);
    u16 latitude;
    u16 longitude;
    SaveDataManager_getLongitude(spInstance__Q26System15SaveDataManager, &latitude);
    SaveDataManager_getLatitude(spInstance__Q26System15SaveDataManager, &longitude);
    switch (self->mArea) {
    case AREA_WORLD:
        setView0__Q32UI5Pages5GlobeFv(globe);
        break;
    case AREA_CONTINENT:
        setPosition5__Q32UI5Pages5GlobeFUsUs(globe, latitude, longitude);
        break;
    case AREA_REGION:
        setPosition6__Q32UI5Pages5GlobeFUsUs(globe, latitude, longitude);
        break;
    }
    self->mIsReady = false;
}

// RankingPage::getNextPage
s32 RankingGraphPage_getNextPage(RankingPage* self) {
    return self->mNextPage;
}

// RankingPage::getRuntimeTypeInfo
const RuntimeTypeInfo* RankingGraphPage_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages12RankingGraph;
}

// RankingBack::getRuntimeTypeInfo
const RuntimeTypeInfo* fn_1_106360() {
    return &lbl_1_bss_4690;
}

// RankingBackControl::getRuntimeTypeInfo
const RuntimeTypeInfo* RankingBackControl_getTypeInfo() {
    return &lbl_1_bss_4694;
}

// Handler3::operator()
void TriggerPtmf_8061672C(Handler3* handler, void* argument, void* argument2, void* argument3) {
    (handler->subject->*handler->method)(argument, argument2, argument3);
}

// Handler2::operator()
void TriggerPtmf_8061675C(Handler2* handler, void* argument, void* argument2) {
    (handler->subject->*handler->method)(argument, argument2);
}

// Handler2::operator()
void TriggerPtmf_8061678C(Handler2* handler, void* argument, void* argument2) {
    (handler->subject->*handler->method)(argument, argument2);
}

// Handler2::operator()
void TriggerPtmf_806167BC(Handler2* handler, void* argument, void* argument2) {
    (handler->subject->*handler->method)(argument, argument2);
}

// Handler1::operator()
void TriggerPtmf_806167EC(Handler1* handler, void* argument) {
    (handler->subject->*handler->method)(argument);
}
}

extern "C" {
void getTypeName__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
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
void getNextPage__Q22UI4PageCFv();
void onDispose__Q22UI4PageFv();
void onActivate__Q22UI4PageFv();
void init__Q22UI15LayoutUIControlFv();
void update__Q22UI15LayoutUIControlFv();
void draw__Q22UI15LayoutUIControlFi();
void setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf();
void onPlayAnimSound__Q22UI9UIControlFUlUl();
void vf30__Q22UI15LayoutUIControlFv();
void vf34__Q22UI9UIControlFv();
void loadLayout__Q22UI15LayoutUIControlFPCcPCc();

// RankingPage
void* lbl_1_data_8464[] = {
    0, 0,
    (void*)RankingGraphPage_destroy,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)RankingGraphPage_getNextPage,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)RankingPage_onInit,
    (void*)RankingGraphPage_onDispose,
    (void*)RankingPage_onActivate,
    (void*)onDeactivate__Q22UI4PageFv,
    (void*)beforeEntranceAnimations__Q22UI4PageFv,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)RankingGraphPage_GetRuntimeTypeInfo,
};

// The handler of a press of B
void* lbl_1_data_84C8[] = {
    0, 0,
    (void*)TriggerPtmf_806167EC,
};

// The handler of a click
void* lbl_1_data_84D4[] = {
    0, 0,
    (void*)TriggerPtmf_8061675C,
};

// The handler of a text
void* lbl_1_data_84E0[] __attribute__((aligned(8))) = {
    0, 0,
    (void*)TriggerPtmf_8061678C,
    0,
    0,
    0,
};

// The handler of a click on the course
void* lbl_1_data_84F8[] __attribute__((aligned(8))) = {
    0, 0,
    (void*)TriggerPtmf_806167BC,
    0,
    0,
    0,
};

// The handler of a change
void* lbl_1_data_8510[] __attribute__((aligned(8))) = {
    0, 0,
    (void*)TriggerPtmf_8061672C,
    0,
    0,
    0,
};

// RankingBack
void* lbl_1_data_8528[] = {
    0, 0,
    (void*)RankingBackPage_destroy,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)RankingBackPage_init,
    (void*)onDispose__Q22UI4PageFv,
    (void*)onActivate__Q22UI4PageFv,
    (void*)onDeactivate__Q22UI4PageFv,
    (void*)beforeEntranceAnimations__Q22UI4PageFv,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv,
    (void*)afterExitAnimations__Q22UI4PageFv,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)fn_1_106360,
};

// RankingBackControl
void* lbl_1_data_858C[] = {
    0, 0,
    (void*)RankingBackControl_destroy,
    (void*)init__Q22UI15LayoutUIControlFv,
    (void*)update__Q22UI15LayoutUIControlFv,
    (void*)draw__Q22UI15LayoutUIControlFi,
    (void*)fn_1_104FC4,
    (void*)fn_1_104FFC,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf,
    (void*)onPlayAnimSound__Q22UI9UIControlFUlUl,
    (void*)RankingBackControl_getTypeInfo,
    (void*)RankingBackControl_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv,
    (void*)vf34__Q22UI9UIControlFv,
    (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc,
    // Two shared handler tables stood here. The linker kept the copies of another file.
    0, 0, 0, 0, 0, 0,
};
}
