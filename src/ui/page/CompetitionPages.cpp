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

// The three menu pages of a competition: the explanation at the start, the page that sets up the race, and the page that
// waits for the result to be sent to the server.
#include <rk_types.h>
#include <system/RaceConfig.hpp>
#include <ui/RuntimeTypeInfo.hpp>

namespace UI {
namespace Text {
struct Info {
    int numbers[9];
    u32 messages[9];
    void* miis[9];
    u8 licenseIds[12];
    u32 playerIds[9];
    const wchar_t* strings[9];
    bool useColoredBorder;
    Info();
};
}
}

// Functions that every page has, by their offset in the function table
struct PageBase {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14(); virtual void v18();
    virtual void changeSection(int section, int animation, float delay);
    virtual void v20();
    virtual void addPageLayer(int page, int animation);
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C();
    virtual const RuntimeTypeInfo* getTypeInfo() const;
    virtual void reset();
    virtual void setWindowMessage(int message, void* info);
    int pageId;
    int state;
    int unk0C;
    int animationDirection;
    int unk14, unk18;
    int framesInState;
    u8 pad20[0x24];
};
enum { ANIMATION_FORWARD = 0, ANIMATION_BACK = 1, PAGE_STATE_ACTIVE = 4 };

struct InputManager {
    virtual void v08();
    virtual void v0C();
    virtual void init(int controllers, int isMultiPlayer);
    u8 pad04[0xC];
};
struct MultiInputManager {
    virtual void v08();
    virtual void v0C();
    virtual void init(int controllers, int isMultiPlayer);
    u8 pad04[0x220];
};

// A pointer to a member function, and an event handler that calls it on a page
struct MemberPointer {
    int thisOffset;
    int tableOffset; // -1: not virtual
    void* function;
};
struct Handler {
    const void* functions;
    void* page;
    MemberPointer function;
    void set(const void* table, void* target, MemberPointer pointer) {
        functions = table;
        page = target;
        function = pointer;
    }
};
struct HandlerTarget;
struct HandlerCall {
    const void* functions;
    HandlerTarget* page;
    void (HandlerTarget::*function)(void*, u32);
};
struct ShortHandlerCall {
    const void* functions;
    HandlerTarget* page;
    void (HandlerTarget::*function)(u32);
};

struct Control { u8 data[0x174]; };
struct PushButton {
    u8 pad000[0x80];
    bool isHidden;
    u8 pad081[0x1BF];
    int id;
    u8 pad244[0x10];
};
struct BackButton : PushButton {
    u32 instructionMessage;
    u32 unk258;
    float unk25C;
    u32 unk260;
};

struct ExplanationPage : PageBase {
    Handler buttonHandler;
    Handler backHandler;
    MultiInputManager input;
    Control title;
    Control window;
    PushButton nextButton;
    BackButton backButton;
    UI::Text::Info titleInfo;
    UI::Text::Info windowInfo;
};
struct StartPage : PageBase {
    InputManager input;
    int unk54;
};
struct ResultPage : PageBase {
    Handler doneHandler;
    Handler errorHandler;
    InputManager input;
    Control busySymbol;
    Control title;
    Control window;
    Control globe;
    bool showsRanking;
    UI::Text::Info timeInfo;
    UI::Text::Info errorInfo;
};
struct MessagePage : PageBase {
    u8 pad44[0x144];
    Handler* closeHandler;
};
struct ModelPage : PageBase {
    u8 pad44[0x684];
    int nextSection;
};

// The description of a competition that the server sent
struct CompetitionData {
    u8 pad00[0x14];
    u16 type;
    u8 course;
    u8 engineClass;
    u8 lapCount;
    u8 pad19;
    u16 driftSetting;
    u8 pad1C[0xA];
    u16 computerPlayerCount;
    u8 pad28[0x16];
    u8 unk3E;
    u8 pad3F[5];
    u8 isBossBattle;
};
struct Competition {
    bool isValid;
    const CompetitionData* data;
    int id;
    int status; // 1: running
    const wchar_t* title;
    int titleLength;
    bool isNew;
};

struct License {
    u8 pad0000[0x5924];
    u16 minutes; // best time in the competition
    u8 seconds;
    u16 milliseconds;
    u8 pad592A[0x93F0 - 0x592A];
};
struct SaveDataManager {
    u8 pad00[0x36];
    s16 currentLicense;
    License licenses[4];
    License* getCurrentLicense() { return currentLicense >= 0 ? &licenses[(u8)currentLicense] : 0; }
};
struct GlobalContext {
    u8 pad00[0x74];
    int driftSetting;
    u8 pad78[0xAC];
    int localPlayerCount;
};
struct Section {
    u8 pad000[0x14C];
    PageBase* messagePage;
    u8 pad150[0x6C];
    PageBase* modelPage;
};
struct SectionManager {
    Section* section;
    u8 pad04[0x2C];
    u32 sceneChange;
    u8 pad34[0x64];
    GlobalContext* globalContext;
};

enum { BUTTON_NEXT = 2, BUTTON_BACK = 3, MAXIMUM_COMPUTER_PLAYERS = 11, MAXIMUM_LAPS = 9, RESULT_SUCCESS = 1 };
enum { SECTION_CHANNEL = 0x7A, SECTION_COMPETITION_RANKING = 0x7E, PAGE_MESSAGE = 0x51, PAGE_CHARACTER_SELECT = 0x6B, PAGE_VEHICLE_SELECT = 0x6C };

extern "C" {
extern RuntimeTypeInfo typeInfo__Q32UI5Pages10MessageBox; // type of the message page
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu; // type of the page that shows the player's model
extern RuntimeTypeInfo typeInfo__Q32UI5Pages11DriftSelect; // type of its version for a single player
extern RuntimeTypeInfo typeInfo__Q22UI4Page;
RuntimeTypeInfo lbl_1_bss_4A40(&typeInfo__Q22UI4Page); // type of the explanation page
RuntimeTypeInfo lbl_1_bss_4A44(&typeInfo__Q22UI4Page); // type of the start page
RuntimeTypeInfo lbl_1_bss_4A48(&typeInfo__Q22UI4Page); // type of the result page
extern SectionManager* sInstance__Q22UI10SectionMgr;
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
extern void* ptr_Nwc24Manager__6System;
extern void* spInstance__Q23Net10NetManager;
extern void* lbl_1_bss_4C4C; // sound manager

void __dl__FPv(void* block);
void __ct__Q22UI4PageFv(void* self);
void __dt__Q22UI4PageFv(void* self, int freeMemory);
void setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(void* self, void* input);
void initControlGroup__Q22UI4PageFl(void* self, int count);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void* self, int index, void* control, u32 drawPass);
void setTransitionSound__Q22UI4PageFUlUl(void* self, u32 in, u32 out);
void endState__Q22UI4PageFv(void* self);
void endExitState__Q22UI4PageFv(void* self);
void endStateAnimated__Q22UI4PageFlf(void* self, int animation, float delay);
void playSound__Q22UI4PageFUlUl(void* self, u32 sound, u32 player);
void __ct__Q22UI18ManipulatorManagerFv(InputManager* self);
void __dt__Q22UI18ManipulatorManagerFv(InputManager* self, int freeMemory);
void __ct__Q22UI26ControlsManipulatorManagerFv(MultiInputManager* self);
void __dt__Q22UI26ControlsManipulatorManagerFv(MultiInputManager* self, int freeMemory);
void setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(MultiInputManager* self, u32 mode);

void __ct__Q22UI15LayoutUIControlFv(void* self);
void __dt__Q22UI15LayoutUIControlFv(void* self, int freeMemory);
void setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(void* self, u32 message, const void* info);
void load__Q22UI21CtrlMenuPageTitleTextFl(void* self, bool unk);
void __ct__Q22UI20MessageWindowControlFv(void* self);
void __dt__Q22UI20MessageWindowControlFv(void* self, int freeMemory);
void load__Q22UI20MessageWindowControlFPCcPCcPCc(void* self, const char* folder, const char* control, const char* variant);
void __ct__Q22UI10PushButtonFv(void* self);
void __dt__Q22UI10PushButtonFv(void* self, int freeMemory);
void load__Q22UI10PushButtonFPCcPCcPCcUlbb(void* self, const char* folder, const char* control, const char* variant, u32 controllers, u32 unk, bool noPointer);
void PushButton_setFrontHandler(void* self, const Handler* handler, u8 unk);
void selectInitial__Q22UI10PushButtonFUl(void* self, u32 player);
float getAnimationFrameSize__Q22UI10PushButtonCFv(const void* self);
void setTitleText__Q32UI5Pages10MessageBoxFUlPCQ32UI4Text4Info(void* messagePage, int message, void* info); // sets the title
void __ct__Q32UI4Text4InfoFv(void* self);
void __ct__Q22UI26SimpleMessageWindowControlFv(void* self);              // the turning globe
void __dt__Q22UI26SimpleMessageWindowControlFv(void* self, int freeMemory);
void load__Q22UI26SimpleMessageWindowControlFPCcPCcPCc(void* self, const char* folder, const char* control, const char* variant);
void __ct__Q22UI10BusySymbolFv(void* self);              // the "busy" symbol
void __dt__Q22UI10BusySymbolFv(void* self, int freeMemory);
void load__Q22UI10BusySymbolFPCcPCcPCc(void* self, const char* folder, const char* control, const char* variant);
void fn_1_1E9AC4(void* soundManager, int unk, int frames, float volume); // fades the music
u8* getPageById__Q32UI5Pages15CharacterSelectFQ22UI6PageId(int page);
u8* getPageById__Q32UI5Pages10KartSelectFQ22UI6PageId(int page);
void copyMiisToRaceConfig__Q22UI13SectionParamsFv(GlobalContext* self);
void setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(SectionManager* self, int section, u32 animation);
void requestSceneChange__Q22UI10SectionMgrFlUl(SectionManager* self, int delay, u32 color);
void scheduleShutdown__Q23Net10NetManagerFv(void* self);
int isTaskThreadIdle__Q23Net10NetManagerFv(void* self);
bool getCompetitionWrapper(void* manager, Competition* out);
const wchar_t* fn_1_15C6B0(void* manager, int* length); // the text of a competition
int ServerMgr_getState(void* manager);                         // result of the last request
int fn_1_158C1C(void* manager);                         // its error code

void fn_1_1555FC(ExplanationPage* self, PushButton* button);
void fn_1_155678(ExplanationPage* self);
void fn_1_155888(StartPage* self);
void fn_1_156230(ResultPage* self);
void fn_1_156298();

extern MemberPointer lbl_1_data_DDC8, lbl_1_data_DDD4, lbl_1_data_DDE0, lbl_1_data_DDEC;
extern void *lbl_1_data_DDF8[], *lbl_1_data_DE5C[], *lbl_1_data_DE68[], *lbl_1_data_DECC[], *lbl_1_data_DF30[], *lbl_1_data_DF3C[];
extern void *__vt__Q22UI21CtrlMenuPageTitleText[], *__vt__Q22UI18CtrlMenuBackButton[]; // tables of the page title and of the back button
}

template <typename T, const RuntimeTypeInfo* Type> static inline T* derivedCast(PageBase* page) {
    const RuntimeTypeInfo* type = Type;
    if (page && page->getTypeInfo()->IsDerivedFrom(type)) return (T*)page;
    return 0;
}
template <typename T, const RuntimeTypeInfo* Type> static inline T* dynamicCast(PageBase* page) {
    if (page == 0) return 0;
    return derivedCast<T, Type>(page);
}

extern "C" {
void* __ct__Q32UI5Pages6PageB8Fv(ExplanationPage* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_DECC;
    self->buttonHandler.set(lbl_1_data_DF3C, self, lbl_1_data_DDC8);
    self->backHandler.set(lbl_1_data_DF30, self, lbl_1_data_DDD4);
    __ct__Q22UI26ControlsManipulatorManagerFv(&self->input);
    Control* title = &self->title;
    __ct__Q22UI15LayoutUIControlFv(title);
    *(void**)title = __vt__Q22UI21CtrlMenuPageTitleText;
    __ct__Q22UI20MessageWindowControlFv(&self->window);
    __ct__Q22UI10PushButtonFv(&self->nextButton);
    BackButton* back = &self->backButton;
    __ct__Q22UI10PushButtonFv(back);
    *(void**)back = __vt__Q22UI18CtrlMenuBackButton;
    back->instructionMessage = 2001;
    back->unk258 = 0;
    back->unk25C = 0.0f;
    __ct__Q32UI4Text4InfoFv(&self->titleInfo);
    __ct__Q32UI4Text4InfoFv(&self->windowInfo);
    return self;
}

void* fn_1_1552AC(ExplanationPage* self, int freeMemory) {
    if (self) {
        BackButton* back = &self->backButton;
        if (back) __dt__Q22UI10PushButtonFv(back, 0);
        __dt__Q22UI10PushButtonFv(&self->nextButton, -1);
        __dt__Q22UI20MessageWindowControlFv(&self->window, -1);
        Control* title = &self->title;
        if (title) __dt__Q22UI15LayoutUIControlFv(title, 0);
        __dt__Q22UI26ControlsManipulatorManagerFv(&self->input, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

void fn_1_15534C(ExplanationPage* self) {
    self->input.init(1, false);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, &self->input);
    setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(&self->input, 1);
    MultiControlInputManager_setHandler(&self->input, 1, &self->backHandler, false, false);
    initControlGroup__Q22UI4PageFl(self, 4);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 0, &self->title, 0);
    load__Q22UI21CtrlMenuPageTitleTextFl(&self->title, false);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 1, &self->window, 0);
    load__Q22UI20MessageWindowControlFPCcPCcPCc(&self->window, "control", "EventMessageWindow", "MessageWindow");
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 2, &self->nextButton, 0);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(&self->nextButton, "button", "EventExplanationButton", "Next", 1, 0, false);
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(&self->nextButton, 6604, 0);
    self->nextButton.id = BUTTON_NEXT;
    PushButton_setFrontHandler(&self->nextButton, &self->buttonHandler, 0);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 3, &self->backButton, 0);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(&self->backButton, "button", "Back", "ButtonBack", 1, 0, true);
    self->backButton.id = BUTTON_BACK;
    PushButton_setFrontHandler(&self->backButton, &self->buttonHandler, 0);
    selectInitial__Q22UI10PushButtonFUl(&self->nextButton, 0);
}

void fn_1_1554D8(ExplanationPage* self) {
    selectInitial__Q22UI10PushButtonFUl(&self->nextButton, 0);
    Competition competition;
    int length;
    competition.isValid = false;
    competition.data = 0;
    getCompetitionWrapper(ptr_Nwc24Manager__6System, &competition);
    self->titleInfo.strings[0] = competition.title;
    self->windowInfo.strings[0] = fn_1_15C6B0(ptr_Nwc24Manager__6System, &length);
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(&self->title, 6602, &self->titleInfo);
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(&self->window, 6603, &self->windowInfo);
}

void fn_1_155568(ExplanationPage* self) {
    if (self->animationDirection == ANIMATION_FORWARD) {
        playSound__Q22UI4PageFUlUl(self, 0x52, -1);
        fn_1_1E9AC4(lbl_1_bss_4C4C, 5, 30, 0.4f);
    }
}

void fn_1_1555B8(ExplanationPage* self) {
    if (self->animationDirection == ANIMATION_FORWARD) fn_1_1E9AC4(lbl_1_bss_4C4C, 5, 10, 1.0f);
}

int fn_1_1555E4(const ExplanationPage* self) {
    int page = -1;
    if (self->animationDirection == ANIMATION_FORWARD) page = 0xB7;
    return page;
}

void fn_1_1555FC(ExplanationPage* self, PushButton* button) {
    switch (button->id) {
    case BUTTON_NEXT: {
        float delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
        endStateAnimated__Q22UI4PageFlf(self, ANIMATION_FORWARD, delay);
        break;
    }
    case BUTTON_BACK: {
        float delay = getAnimationFrameSize__Q22UI10PushButtonCFv(button);
        self->changeSection(SECTION_CHANNEL, ANIMATION_BACK, delay);
        break;
    }
    }
}

void fn_1_155678(ExplanationPage* self) { self->changeSection(SECTION_CHANNEL, ANIMATION_BACK, 0.0f); }

void* __ct__Q32UI5Pages6PageB7Fv(StartPage* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_DE68;
    __ct__Q22UI18ManipulatorManagerFv(&self->input);
    return self;
}

void* fn_1_1556DC(StartPage* self, int freeMemory) {
    if (self) {
        __dt__Q22UI18ManipulatorManagerFv(&self->input, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

void fn_1_155744(StartPage* self) {
    self->input.init(0, false);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, &self->input);
    initControlGroup__Q22UI4PageFl(self, 0);
    setTransitionSound__Q22UI4PageFUlUl(self, 0, 0);
    self->unk54 = 0;
}

// Leaves the channel if the competition is over by now
void fn_1_1557B8(StartPage* self) {
    Competition competition;
    competition.isValid = false;
    competition.data = 0;
    if (getCompetitionWrapper(ptr_Nwc24Manager__6System, &competition) && competition.status == 1) {
        fn_1_155888(self);
    } else {
        setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, SECTION_CHANNEL, 1);
        requestSceneChange__Q22UI10SectionMgrFlUl(sInstance__Q22UI10SectionMgr, 0, 0xFF);
    }
}

void Page_endExitState_80665BF4(StartPage* self) { endState__Q22UI4PageFv(self); }

void fn_1_155844(StartPage* self) { endExitState__Q22UI4PageFv(self); }

void fn_1_155848(StartPage* self) {
    if (sInstance__Q22UI10SectionMgr->sceneChange == 0) endStateAnimated__Q22UI4PageFlf(self, ANIMATION_BACK, 0.0f);
}

int fn_1_155870(const StartPage* self) {
    if (self->animationDirection == ANIMATION_FORWARD) return -1;
    return 0xB8;
}

// Sets up the race that the competition describes and opens the character selection
void fn_1_155888(StartPage* self) {
    u8* characterPage = getPageById__Q32UI5Pages15CharacterSelectFQ22UI6PageId(PAGE_CHARACTER_SELECT);
    *(u32*)(characterPage + 0x90C) = 0;
    *(u32*)(characterPage + 0x848) = 0;
    u8* vehiclePage = getPageById__Q32UI5Pages10KartSelectFQ22UI6PageId(PAGE_VEHICLE_SELECT);
    *(u32*)(vehiclePage + 0x6F0) = 0;

    Competition competition;
    competition.isValid = false;
    competition.data = 0;
    getCompetitionWrapper(ptr_Nwc24Manager__6System, &competition);

    System::RaceConfig::spInstance->clear();
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = competition.data->engineClass;
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
        static_cast<System::RaceConfig::Settings::ModeFlags>(
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
            ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
        static_cast<System::RaceConfig::Settings::ModeFlags>(
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
            ~System::RaceConfig::Settings::MODE_FLAG_TEAMS);
    switch (competition.data->type) {
    case 0:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode =
            System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL;
        break;
    case 1:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode =
            System::RaceConfig::Settings::GAMEMODE_VS_RACE;
        break;
    default:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode =
            System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT;
        break;
    }
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
        static_cast<System::RaceConfig::Settings::ModeFlags>(
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags |
            System::RaceConfig::Settings::MODE_FLAG_COMPETITION);
    if (competition.data->isBossBattle == 0)
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode =
            System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_NO_INTRO;
    else
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode =
            System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO;
    u8 lapCount = competition.data->lapCount;
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mLapCount =
        lapCount < MAXIMUM_LAPS ? lapCount : MAXIMUM_LAPS;
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId =
        static_cast<System::CourseId>(competition.data->course);
    sInstance__Q22UI10SectionMgr->globalContext->localPlayerCount = 1;
    switch (competition.data->driftSetting) {
    case 0:
        sInstance__Q22UI10SectionMgr->globalContext->driftSetting = 0;
        break;
    case 1:
        sInstance__Q22UI10SectionMgr->globalContext->driftSetting = 1;
        break;
    case 2:
        sInstance__Q22UI10SectionMgr->globalContext->driftSetting = 2;
        break;
    }

    System::RaceConfig::spInstance->mMenuScenario.mPlayers[0].mPlayerType =
        System::RaceConfig::Player::TYPE_REAL_LOCAL;
    for (int i = 0; i < MAXIMUM_COMPUTER_PLAYERS; i++) {
        u16 count = competition.data->computerPlayerCount < MAXIMUM_COMPUTER_PLAYERS ? competition.data->computerPlayerCount : MAXIMUM_COMPUTER_PLAYERS;
        if (i < count)
            System::RaceConfig::spInstance->mMenuScenario.mPlayers[(u8)(i + 1)].mPlayerType =
                System::RaceConfig::Player::TYPE_CPU;
        else
            System::RaceConfig::spInstance->mMenuScenario.mPlayers[(u8)(i + 1)].mPlayerType =
                System::RaceConfig::Player::TYPE_NONE;
    }

    PageBase* modelPage = dynamicCast<PageBase, &typeInfo__Q32UI5Pages4Menu>(sInstance__Q22UI10SectionMgr->section->modelPage);
    ModelPage* page = dynamicCast<ModelPage, &typeInfo__Q32UI5Pages11DriftSelect>(modelPage);
    if ((int)competition.data->unk3E == 1) {
        if (competition.data->isBossBattle == 0) page->nextSection = 0x88;
        else page->nextSection = 0x89;
    } else {
        if (competition.data->isBossBattle == 0) page->nextSection = 0x2D;
        else page->nextSection = 0x1D;
    }
    copyMiisToRaceConfig__Q22UI13SectionParamsFv(sInstance__Q22UI10SectionMgr->globalContext);
    self->addPageLayer(PAGE_CHARACTER_SELECT, 0);
}

void* __ct__Q32UI5Pages6PageB9Fv(ResultPage* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_DDF8;
    self->doneHandler.set(lbl_1_data_DE5C, self, lbl_1_data_DDE0);
    self->errorHandler.set(lbl_1_data_DE5C, self, lbl_1_data_DDEC);
    __ct__Q22UI18ManipulatorManagerFv(&self->input);
    __ct__Q22UI10BusySymbolFv(&self->busySymbol);
    Control* title = &self->title;
    __ct__Q22UI15LayoutUIControlFv(title);
    *(void**)title = __vt__Q22UI21CtrlMenuPageTitleText;
    __ct__Q22UI20MessageWindowControlFv(&self->window);
    __ct__Q22UI26SimpleMessageWindowControlFv(&self->globe);
    __ct__Q32UI4Text4InfoFv(&self->timeInfo);
    __ct__Q32UI4Text4InfoFv(&self->errorInfo);
    return self;
}

void* fn_1_155D2C(ResultPage* self, int freeMemory) {
    if (self) {
        __dt__Q22UI26SimpleMessageWindowControlFv(&self->globe, -1);
        __dt__Q22UI20MessageWindowControlFv(&self->window, -1);
        if (&self->title) __dt__Q22UI15LayoutUIControlFv(&self->title, 0);
        __dt__Q22UI10BusySymbolFv(&self->busySymbol, -1);
        __dt__Q22UI18ManipulatorManagerFv(&self->input, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (freeMemory > 0) __dl__FPv(self);
    }
    return self;
}

void fn_1_155DC8(ResultPage* self) {
    self->input.init(0, false);
    setManipulatorManager__Q22UI4PageFPQ22UI18ManipulatorManager(self, &self->input);
    initControlGroup__Q22UI4PageFl(self, 4);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 0, &self->busySymbol, 0);
    load__Q22UI10BusySymbolFPCcPCcPCc(&self->busySymbol, "message_window", "BusySymbol", "BusySymbol");
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 1, &self->title, 0);
    load__Q22UI21CtrlMenuPageTitleTextFl(&self->title, false);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 3, &self->window, 0);
    load__Q22UI20MessageWindowControlFPCcPCcPCc(&self->window, "message_window", "EventMessageWindowQuarter", "MessageWindowQuarter");
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, 2, &self->globe, 0);
    load__Q22UI26SimpleMessageWindowControlFPCcPCcPCc(&self->globe, "globe", "EventSimpleMessageWindow", "SimpleMessageWindow");
    self->showsRanking = false;
}

void fn_1_155ED4(ResultPage* self) {
    if (ServerMgr_getState(ptr_Nwc24Manager__6System) == RESULT_SUCCESS) {
        Competition competition;
        competition.isValid = false;
        competition.data = 0;
        getCompetitionWrapper(ptr_Nwc24Manager__6System, &competition);
        if (!competition.isNew) self->showsRanking = true;
        else self->showsRanking = false;
    } else {
        self->showsRanking = false;
    }
    if (!self->showsRanking) scheduleShutdown__Q23Net10NetManagerFv(spInstance__Q23Net10NetManager);

    License* license = spInstance__Q26System15SaveDataManager->getCurrentLicense();
    Competition competition;
    competition.isValid = false;
    competition.data = 0;
    getCompetitionWrapper(ptr_Nwc24Manager__6System, &competition);
    self->timeInfo.strings[0] = competition.title;

    u16 minutes = license->minutes;
    self->timeInfo.numbers[0] = (u8)(minutes > 99 ? 99 : minutes);
    self->timeInfo.numbers[1] = license->minutes > 99 ? 59 : license->seconds;
    self->timeInfo.numbers[2] = license->minutes > 99 ? 999 : license->milliseconds;
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(&self->title, 6605, 0);
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(&self->globe, 6606, 0);
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(&self->window, 6607, &self->timeInfo);
}

// Shows the outcome after at least three seconds, once the network is closed
void fn_1_156054(ResultPage* self) {
    if (self->state == PAGE_STATE_ACTIVE && self->framesInState >= 180 &&
        (self->showsRanking || isTaskThreadIdle__Q23Net10NetManagerFv(spInstance__Q23Net10NetManager))) {
        MessagePage* page = dynamicCast<MessagePage, &typeInfo__Q32UI5Pages10MessageBox>(sInstance__Q22UI10SectionMgr->section->messagePage);
        page->reset();
        setTitleText__Q32UI5Pages10MessageBoxFUlPCQ32UI4Text4Info(page, 6605, 0);
        if (ServerMgr_getState(ptr_Nwc24Manager__6System) == RESULT_SUCCESS) {
            if (self->showsRanking) page->setWindowMessage(6708, 0);
            else page->setWindowMessage(6608, 0);
            page->closeHandler = &self->doneHandler;
            playSound__Q22UI4PageFUlUl(self, 0x50, -1);
        } else {
            self->errorInfo.numbers[0] = fn_1_158C1C(ptr_Nwc24Manager__6System);
            page->setWindowMessage(6609, &self->errorInfo);
            page->closeHandler = &self->errorHandler;
        }
        endStateAnimated__Q22UI4PageFlf(self, ANIMATION_FORWARD, 0.0f);
    }
}

int fn_1_156218(const ResultPage* self) {
    if (self->animationDirection == ANIMATION_FORWARD) return PAGE_MESSAGE;
    return -1;
}

void fn_1_156230(ResultPage* self) {
    if (self->showsRanking) setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, SECTION_COMPETITION_RANKING, 0);
    else setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, SECTION_CHANNEL, 0);
    requestSceneChange__Q22UI10SectionMgrFlUl(sInstance__Q22UI10SectionMgr, 0, 0xFF);
}

void fn_1_156298() {
    setNextSection__Q22UI10SectionMgrFQ22UI9SectionIdUl(sInstance__Q22UI10SectionMgr, SECTION_CHANNEL, 0);
    requestSceneChange__Q22UI10SectionMgrFlUl(sInstance__Q22UI10SectionMgr, 0, 0xFF);
}

const RuntimeTypeInfo* fn_1_1562E0() { return &lbl_1_bss_4A48; }
const RuntimeTypeInfo* fn_1_1562EC() { return &lbl_1_bss_4A44; }
const RuntimeTypeInfo* fn_1_1562F8() { return &lbl_1_bss_4A40; }

void fn_1_156304(HandlerCall* self, void* sender, u32 player) { (self->page->*self->function)(sender, player); }
void fn_1_156334(ShortHandlerCall* self, u32 player) { (self->page->*self->function)(player); }
void fn_1_156364(ShortHandlerCall* self, u32 player) { (self->page->*self->function)(player); }

MemberPointer lbl_1_data_DDC8 = {0, -1, (void*)fn_1_1555FC};
MemberPointer lbl_1_data_DDD4 = {0, -1, (void*)fn_1_155678};
MemberPointer lbl_1_data_DDE0 = {0, -1, (void*)fn_1_156230};
MemberPointer lbl_1_data_DDEC = {0, -1, (void*)fn_1_156298};

// The function tables of the pages and handlers
void getTypeName__Q22UI4PageCFv(); void isHomeMenuWorking__Q22UI4PageCFv(); void isDVDEnabled__Q22UI4PageFv(); void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf(); void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv(); void onDeactivate__Q22UI4PageFv(); void beforeEntranceAnimations__Q22UI4PageFv(); void afterEntranceAnimations__Q22UI4PageFv(); void beforeExitAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv(); void beforeControlUpdate__Q22UI4PageFv(); void onUpdate__Q22UI4PageFv(); void onResume__Q22UI4PageFv(); void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv(); void afterControlUpdate__Q22UI4PageFv();
void* lbl_1_data_DDF8[] = {
    0, 0, (void*)fn_1_155D2C, (void*)getTypeName__Q22UI4PageCFv, (void*)fn_1_156218, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)fn_1_155DC8, (void*)onDispose__Q22UI4PageFv, (void*)fn_1_155ED4, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv,
    (void*)afterEntranceAnimations__Q22UI4PageFv, (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)fn_1_156054,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv, (void*)fn_1_1562E0
};
void* lbl_1_data_DE5C[] = {
    0, 0, (void*)fn_1_156334
};
void* lbl_1_data_DE68[] = {
    0, 0, (void*)fn_1_1556DC, (void*)getTypeName__Q22UI4PageCFv, (void*)fn_1_155870, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)fn_1_155744, (void*)onDispose__Q22UI4PageFv, (void*)fn_1_1557B8, (void*)onDeactivate__Q22UI4PageFv, (void*)Page_endExitState_80665BF4,
    (void*)afterEntranceAnimations__Q22UI4PageFv, (void*)fn_1_155844, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)fn_1_155848, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv, (void*)fn_1_1562EC
};
void* lbl_1_data_DECC[] = {
    0, 0, (void*)fn_1_1552AC, (void*)getTypeName__Q22UI4PageCFv, (void*)fn_1_1555E4, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)fn_1_15534C, (void*)onDispose__Q22UI4PageFv, (void*)fn_1_1554D8, (void*)onDeactivate__Q22UI4PageFv, (void*)fn_1_155568,
    (void*)afterEntranceAnimations__Q22UI4PageFv, (void*)beforeExitAnimations__Q22UI4PageFv, (void*)fn_1_1555B8, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv, (void*)fn_1_1562F8
};
void* lbl_1_data_DF30[] = {
    0, 0, (void*)fn_1_156364
};
void* lbl_1_data_DF3C[] = {
    0, 0, (void*)fn_1_156304
};
}
