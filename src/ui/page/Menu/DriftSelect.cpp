#include <rk_types.h>
#include <system/RaceConfig.hpp>
#include <ui/RuntimeTypeInfo.hpp>

struct PushButton {
    u8 pad00[0x240];
    s32 id;          // 0x240
};

struct Page {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x60
    virtual void v64(PushButton*, s32); // 0x64
    virtual void v68(); virtual void v6C();
    virtual void* getInputManager(); // 0x70
    virtual void endStateAnimated(s32, f32); // 0x74
    virtual void selectButton(PushButton*); // 0x78

    s32 pageId;      // 0x04
    s32 state;       // 0x08
};

struct DriftSelectPage : Page {
    u8 pad0C[0x3C];
    PushButton** btns;      // 0x48
    s32 numBtns;            // 0x4C
    u8 pad50[0x26C];
    u32 instrText;          // 0x2BC
    u8 pad2C0[0x11D];
    u8 b3DD;                // 0x3DD
    u8 pad3DE[0xA];
    s32 unk3E8;             // 0x3E8
    s32 unk3EC;             // 0x3EC
    u8 pad3F0[0x40];
    u8 manipMgr[0x224];     // 0x430
    s32 curCtrlIdx;         // 0x654
    u8 frontHandler[0x14];  // 0x658
    u8 selectHandler[0x14]; // 0x66C
    u8 handler680[0x3C];    // 0x680
    u32 activePlayers;      // 0x6BC
    u32 playerBitfield;     // 0x6C0
    f32* timer;             // 0x6C4
    s32 unk6C8;             // 0x6C8
};

enum SectionId { SECTION_ID_MAX = 0xFF };

struct Section {
    SectionId sectionId;   // 0x00
    SectionId getSectionId() const { return sectionId; }
    u8 pad04[0x1F4];
    u32 unk1F8;      // 0x1F8
};

struct SectionParams {
    u8 pad00[0x78];
    s32 unk78;       // 0x78
    u8 pad7C[0x80];
    s32 unkFC;       // 0xFC
};

struct SectionMgr {
    Section* curSection;    // 0x00
    u8 pad04[0x30];
    u8 field34[0x5C];       // 0x34
    void* saveGhostMgr;     // 0x90
    u8 pad94[4];
    SectionParams* params;  // 0x98
};

enum DriftMode { DRIFT_AUTO = 1, DRIFT_MANUAL = 2 };

struct SaveData {
    u8 pad00[0x9124];
    DriftMode driftMode;    // 0x9124
    DriftMode getDriftMode() const { return driftMode; }
    u8 pad9128[0x30];
    s32 flags9158[4];       // 0x9158
    s32 getFlag(s32 index) const { return flags9158[index]; }
    u8 pad9168[0x288];      // total 0x93F0
};

struct SaveDataManager {
    u8 pad00[0x36];
    s16 curLicense;         // 0x36
    SaveData licenses[4];   // 0x38 (stride 0x93F0)
};

struct MovieButtonBase {
    void* vtable;           // 0x00
    u8 pad04[8];
    u8 b0C;                 // 0x0C
    u8 pad0D[3];
    u32 unk10;              // 0x10
    u8 pad14[4];
};

struct MoviePushButton : MovieButtonBase {
    PushButton button;      // 0x18
};

inline PushButton* asPushButton(MoviePushButton* movie) {
    PushButton* button = (PushButton*)movie;
    if (movie != 0) {
        button = &movie->button;
    }
    return button;
}

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern SaveDataManager* spInstance__Q26System15SaveDataManager;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu;
RuntimeTypeInfo typeInfo__Q32UI5Pages11DriftSelect(&typeInfo__Q32UI5Pages4Menu);
extern u8 __vt__Q22UI19CtrlMenuMovieButton[];
extern u8 __vt__Q22UI20CtrlMenuMovieHandler[];

void* __ct__Q22UI10PushButtonFv(void*);
void load__Q22UI10PushButtonFPCcPCcPCcUlbb(void*, const char*, const char*, const char*, u32, s32, s32);
void PushButton_setFrontHandler(u32, u32, u32);
void PushButton_setSelectHandler(u32, u32);
f32 getAnimationFrameSize__Q22UI10PushButtonCFv(void*);
void PushButton_setDeselectHandler(u32, u32);
void selectFocus__Q22UI10PushButtonFv(void*);
s32 isSelected__Q22UI10PushButtonCFv(void*);
void setClickSoundId__Q22UI10PushButtonFUl(void*, s32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void cropMovie__Q22UI15LayoutUIControlFPCcffff(void*, const char*, f32, f32, f32, f32);
void setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(u32, u32, u32);
void setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(void*, s32);
void __dt__Q22UI26ControlsManipulatorManagerFv(u32, s32);
void __dt__Q22UI10PushButtonFv(u32, u32);
void __dt__Q22UI4PageFv(u32, u32);
void endStateAnimated__Q22UI4PageFlf(void*, s32, f32);
void onInit__Q32UI5Pages4MenuFv(void*);
void onActivate__Q32UI5Pages4MenuFv(void*);
void MenuPage_requestChangeSection(void*, s32, void*);
void notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(void*);
s32 getSceneId__Q22UI7SectionFQ22UI9SectionId(s32);
void SectionParams_randomizeVSTracks(void*);
void SectionParams_randomizeBattleArenas(void*);
void SectionPad_setDriftType(void*, s32, u32);
void createMoviePlayer__Q22UI7SectionFv(void*);
void loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(void*, s32, void*);
void loadPrevPageWithDelay__Q32UI5Pages4MenuFf(u32, f32);
void loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(void*, void*);
void Menu_changeSectionWithDelayById(void*, s32, f32);
void Menu_loadMessageBoxTransparentPage(void*, s32, s32);
void Menu_loadMovies(void*, const char* const*, s32);
void Menu_unloadMovies(u32);
void* getPageById__Q32UI5Pages24MissionInformationPromptFQ22UI6PageId(s32);
s32 IsOnlineSection(s32);
s32 fn_1_350674();
}

static const char sButtonNormal[] __attribute__((aligned(4))) = "ButtonNormal";
static const char sButtonEasy[] __attribute__((aligned(4))) = "ButtonEasy";
static const char sDriftHelp[] __attribute__((aligned(4))) = "DriftHelp";
extern "C" const char* lbl_1_data_271D0[] = { sButtonNormal, sButtonEasy, sDriftHelp, 0 };

static const u32 sMessageIds[3] = { 0xD17, 0xD16, 0xCEE };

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

inline SaveData* getCurLicense() {
    SaveDataManager* mgr = spInstance__Q26System15SaveDataManager;
    s16 idx = mgr->curLicense;
    if (idx >= 0) {
        return &mgr->licenses[(u8)idx];
    }
    return 0;
}

extern "C" {

// 0x8084dcec (0x110B) | Pages::DriftSelect::GetPageById
Page* DriftSelectPage_GetPageById(s32 id) {
    Page* p = *(Page**)((u8*)sInstance__Q22UI10SectionMgr->curSection + id * 4 + 8);
    p = castPage(p, &typeInfo__Q32UI5Pages4Menu);
    return castPage(p, &typeInfo__Q32UI5Pages11DriftSelect);
}

// 0x8084ddfc (0xE4B) | Pages::DriftSelect::OnInit
void DriftSelectPage_onInit(DriftSelectPage* self) {
    self->timer = 0;
    self->activePlayers = 1;
    self->playerBitfield = 1;
    self->b3DD = 1;
    self->unk6C8 = -1;
    if (getSceneId__Q22UI7SectionFQ22UI9SectionId(sInstance__Q22UI10SectionMgr->curSection->sectionId) != 4) {
        createMoviePlayer__Q22UI7SectionFv(sInstance__Q22UI10SectionMgr->curSection);
    }
    if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->sectionId) != 0) {
        self->numBtns -= 1;
    }
    if (sInstance__Q22UI10SectionMgr->curSection->sectionId == 0x4A) {
        self->unk3EC = 0x6C;
    }
    setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(self->getInputManager(), 2);
    onInit__Q32UI5Pages4MenuFv(self);
}

// 0x8084dee0 (0x8B) | Pages::DriftSelect::GetManipulatorManager
u32 DriftSelectPage_getManipulatorManager(u32 self) {
    return self + 0x430;
}

// 0x8084dee8 (0x24CB) | Pages::DriftSelect::CreateExternalControl
void* DriftSelectPage_createExternalControl(DriftSelectPage* self, s32 idx) {
    if (idx == 2) {
        void* btn = ::operator new(0x254);
        if (btn != 0) {
            btn = __ct__Q22UI10PushButtonFv(btn);
        }
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, idx, btn, 0);
        self->curCtrlIdx++;
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(
            btn,
            "button",
            "DriftHelp",
            "DriftHelp",
            self->activePlayers,
            0,
            0
        );
        return btn;
    }
    if (getSceneId__Q22UI7SectionFQ22UI9SectionId(sInstance__Q22UI10SectionMgr->curSection->sectionId) == 4) {
        void* btn = ::operator new(0x254);
        if (btn != 0) {
            btn = __ct__Q22UI10PushButtonFv(btn);
        }
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, idx, btn, 0);
        self->curCtrlIdx++;
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(
            btn,
            "button",
            "GlobePadEasy",
            lbl_1_data_271D0[idx],
            self->activePlayers,
            0,
            0
        );
        return btn;
    }
    u8* obj = (u8*)::operator new(0x26C);
    if (obj != 0) {
        *(void**)obj = __vt__Q22UI20CtrlMenuMovieHandler;
        obj[0xC] = 0;
        *(u32*)(obj + 0x10) = 0;
        __ct__Q22UI10PushButtonFv(obj + 0x18);
        *(u8**)obj = __vt__Q22UI19CtrlMenuMovieButton;
        *(u8**)(obj + 0x18) = __vt__Q22UI19CtrlMenuMovieButton + 0x18;
    }
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, idx, asPushButton((MoviePushButton*)obj), 0);
    self->curCtrlIdx++;
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(
        obj + 0x18,
        "button",
        "PadEasy",
        lbl_1_data_271D0[idx],
        self->activePlayers,
        0,
        0
    );
    cropMovie__Q22UI15LayoutUIControlFPCcffff(
        obj + 0x18,
        "black_base",
        0.5f * (f32)idx,
        0.5f * (f32)(idx + 1),
        0.0f,
        1.0f
    );
    return asPushButton((MoviePushButton*)obj);
}

// 0x8084e134 (0x8B) | Pages::DriftSelect::CreateControl
u32 DriftSelectPage_createControl() {
    return 0;
}

// 0x8084e13c (0x120B) | Pages::DriftSelect::OnActivate
void DriftSelectPage_onActivate(DriftSelectPage* self) {
    onActivate__Q32UI5Pages4MenuFv(self);
    if (getSceneId__Q22UI7SectionFQ22UI9SectionId(sInstance__Q22UI10SectionMgr->curSection->sectionId) != 4) {
        const char* movies[1] = { "thp/button/drift_select.thp" };
        Menu_loadMovies(self, movies, 1);
    }
    SaveData* sd = getCurLicense();
    for (s32 i = 0; i < 5; i++) {
        if (self->activePlayers & (1 << i)) {
            if (sd->driftMode == 1) {
                self->selectButton(self->btns[0]);
            } else {
                self->selectButton(self->btns[1]);
            }
        }
    }
}

void onButtonClick__Q32UI5Pages11DriftSelectFRQ22UI10PushButtonUl(DriftSelectPage* self, PushButton* btn, s32 player);

// The button for the drift type the license used last.
inline PushButton* getDefaultButton(DriftSelectPage* self) {
    DriftMode mode = getCurLicense()->getDriftMode();
    s32 index = mode == DRIFT_MANUAL;
    return self->btns[index];
}

// 0x8084e25c (0x12CB) | Pages::DriftSelect::BeforeControlUpdate
void DriftSelectPage_afterControlUpdate(DriftSelectPage* self) {
    if (self->state == 4 && self->timer != 0) {
        bool done = (*self->timer <= 0.0f);
        if (done) {
            PushButton* btn;
            if (isSelected__Q22UI10PushButtonCFv(self->btns[0]) != 0) {
                btn = self->btns[0];
            } else if (isSelected__Q22UI10PushButtonCFv(self->btns[1]) != 0) {
                btn = self->btns[1];
            } else {
                btn = getDefaultButton(self);
            }
            self->v64(btn, 0);
            selectFocus__Q22UI10PushButtonFv(btn);
            onButtonClick__Q32UI5Pages11DriftSelectFRQ22UI10PushButtonUl(self, btn, 0);
        }
    }
}


// 0x8084e388 (0x334B) | Pages::DriftSelect::OnButtonFront
void onButtonClick__Q32UI5Pages11DriftSelectFRQ22UI10PushButtonUl(DriftSelectPage* self, PushButton* btn, s32 player) {
    SectionPad_setDriftType(sInstance__Q22UI10SectionMgr->field34, 0, btn->id == 1);
    switch (btn->id) {
    case -100:
        loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(self, btn);
        return;
    case 2:
        Menu_loadMessageBoxTransparentPage(self, 0xCED, 0);
        setClickSoundId__Q22UI10PushButtonFUl(btn, 0);
        return;
    case 0:
    case 1: {
    SaveData* sd = getCurLicense();
    sd->driftMode = (btn->id == 1) ? DRIFT_MANUAL : DRIFT_AUTO;
    notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->saveGhostMgr);
    if (getSceneId__Q22UI7SectionFQ22UI9SectionId(sInstance__Q22UI10SectionMgr->curSection->sectionId) == 4) {
        if (self->unk6C8 == -1) {
            self->unk3E8 = -1;
            endStateAnimated__Q22UI4PageFlf(self, 0, getAnimationFrameSize__Q22UI10PushButtonCFv(btn));
        } else {
            MenuPage_requestChangeSection(self, self->unk6C8, btn);
        }
        return;
    }
    switch (sInstance__Q22UI10SectionMgr->curSection->getSectionId()) {
    case 0x4E:
    case 0x4F:
    case 0x50:
        MenuPage_requestChangeSection(self, 0x1F, btn);
        return;
    case 0x85:
    case 0x86:
        MenuPage_requestChangeSection(self, 0x2D, btn);
        return;
    }
    System::RaceConfig* rc = System::RaceConfig::spInstance;
    if ((rc->mMenuScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_VS_RACE ||
         rc->mMenuScenario.mSettings.mGameMode == System::RaceConfig::Settings::GAMEMODE_BATTLE) &&
        sd->getFlag(fn_1_350674()) == 1) {
        switch (System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode) {
        case System::RaceConfig::Settings::GAMEMODE_BATTLE:
            SectionParams_randomizeBattleArenas(sInstance__Q22UI10SectionMgr->params);
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId =
                static_cast<System::CourseId>(sInstance__Q22UI10SectionMgr->params->unkFC);
            MenuPage_requestChangeSection(self, 0x1B, btn);
            return;
        case System::RaceConfig::Settings::GAMEMODE_VS_RACE:
            SectionParams_randomizeVSTracks(sInstance__Q22UI10SectionMgr->params);
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId =
                static_cast<System::CourseId>(sInstance__Q22UI10SectionMgr->params->unk78);
            MenuPage_requestChangeSection(self, 0x1A, btn);
            return;
        }
    }
    if (System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode ==
        System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT) {
        s32 v = 0;
        if (sInstance__Q22UI10SectionMgr->curSection->unk1F8 != 0) {
            v = *(s32*)((u8*)getPageById__Q32UI5Pages24MissionInformationPromptFQ22UI6PageId(0x7C) + 0x83C);
        }
        if (v == 7) {
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode =
                System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO;
            MenuPage_requestChangeSection(self, 0x1C, btn);
        } else {
            Menu_changeSectionWithDelayById(self, 0x2C, 0.0f);
        }
        return;
    }
    if (System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode ==
        System::RaceConfig::Settings::GAMEMODE_BATTLE) {
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x78, btn);
    } else {
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x6E, btn);
    }
    }
    }
}

// 0x8084e6bc (0x38B) | Pages::DriftSelect::OnExternalButtonSelect
void DriftSelectPage_onExternalButtonSelect(u8* self, u8* arg) {
    s32 v = *(s32*)(arg + 0x240);
    if (v == -100)
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(*(u32*)(self + 0x2BC), 0, 0);
    else
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(*(u32*)(self + 0x2BC), sMessageIds[v], 0);
}

// 0x8084e6f4 (0x4B) | Pages::DriftSelect::OnButtonDeselect
void onButtonDeselect__Q32UI5Pages11DriftSelectFRQ22UI10PushButtonUl() {
}

// 0x8084e6f8 (0xCB) | Pages::DriftSelect::OnBackPress
void onBackPress__Q32UI5Pages11DriftSelectFUl(u32 self) {
    loadPrevPageWithDelay__Q32UI5Pages4MenuFf(self, 0.0f);
}

// 0x8084e704 (0x4CB) | Pages::DriftSelect::OnDeactivate
void DriftSelectPage_onDeactivate(u32 self) {
    if (getSceneId__Q22UI7SectionFQ22UI9SectionId(sInstance__Q22UI10SectionMgr->curSection->sectionId) != 4)
        Menu_unloadMovies(self);
}

// 0x8084e750 (0x8B) | Pages::DriftSelect::GetPlayerBitfield
u32 DriftSelectPage_getPlayerBitfield(u8* self) {
    return *(u32*)(self + 0x6C0);
}

// 0x8084e758 (0x8B) | Pages::DriftSelect::GetActivePlayerBitfield
u32 DriftSelectPage_getActivePlayerBitfield(u8* self) {
    return *(u32*)(self + 0x6BC);
}

// 0x8084e760 (0x5CB) | Pages::DriftSelect::SetButtonHandlers
void DriftSelectPage_setButtonHandlers(u8* self, u32 button) {
    PushButton_setFrontHandler(button, (u32)(self + 0x658), 0);
    PushButton_setSelectHandler(button, (u32)(self + 0x66C));
    PushButton_setDeselectHandler(button, (u32)(self + 0x680));
}


// 0x8084e7bc (0x80B) | Pages::DriftSelect::__dt
u32 DriftSelectPage_destroy(u8* self, s32 flag) {
    if (self != 0) {
        __dt__Q22UI26ControlsManipulatorManagerFv((u32)(self + 0x430), -1);
        if (self != 0) {
            if ((u32)(self + 0x54) != 0)
                __dt__Q22UI10PushButtonFv((u32)(self + 0x54), 0);
            __dt__Q22UI4PageFv((u32)self, 0);
        }
        if (flag > 0)
            ::operator delete(self);
    }
    return (u32)self;
}

// 0x8084e83c (0xCB) | Pages::DriftSelect::GetRuntimeTypeInfo
u32 DriftSelectPage_GetRuntimeTypeInfo() {
    return (u32)&typeInfo__Q32UI5Pages11DriftSelect;
}

}

extern "C" {
u32 DriftSelectPage_destroy(u8* self, s32 flag); void getTypeName__Q22UI4PageCFv(); void getNextPage__Q32UI5Pages4MenuCFv(); void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv(); void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf(); void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf(); void addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl();
void DriftSelectPage_onInit(DriftSelectPage* self); void onDispose__Q22UI4PageFv(); void DriftSelectPage_onActivate(DriftSelectPage* self); void DriftSelectPage_onDeactivate(u32 self);
void beforeEntranceAnimations__Q32UI5Pages4MenuFv(); void afterEntranceAnimations__Q22UI4PageFv(); void beforeExitAnimations__Q32UI5Pages4MenuFv(); void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv(); void DriftSelectPage_afterControlUpdate(DriftSelectPage* self); void onUpdate__Q22UI4PageFv(); void onResume__Q32UI5Pages4MenuFv();
void onSectionChange__Q22UI4PageFv(); void vf5C__Q22UI4PageFv(); u32 DriftSelectPage_GetRuntimeTypeInfo(); void DriftSelectPage_onExternalButtonSelect(u8* self, u8* arg);
u32 DriftSelectPage_getActivePlayerBitfield(u8* self); u32 DriftSelectPage_getPlayerBitfield(u8* self); u32 DriftSelectPage_getManipulatorManager(u32 self); void selectExternObject__Q32UI5Pages4MenuFUl();
void selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton(); void onStartPress__Q32UI5Pages4MenuFUl(); void onControlsInitialized__Q32UI5Pages4MenuFv(); void* DriftSelectPage_createExternalControl(DriftSelectPage* self, s32 idx);
u32 DriftSelectPage_createControl(); void DriftSelectPage_setButtonHandlers(u8* self, u32 button); void getTextInfo__Q32UI5Pages4MenuFv(); void onMoviesActivate__Q32UI5Pages4MenuFUl();
void* __vt__Q32UI5Pages11DriftSelect[] = {
    0, 0, (void*)DriftSelectPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)DriftSelectPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)DriftSelectPage_onActivate, (void*)DriftSelectPage_onDeactivate, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)DriftSelectPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)DriftSelectPage_GetRuntimeTypeInfo, (void*)DriftSelectPage_onExternalButtonSelect, (void*)DriftSelectPage_getActivePlayerBitfield, (void*)DriftSelectPage_getPlayerBitfield,
    (void*)DriftSelectPage_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)DriftSelectPage_createExternalControl, (void*)DriftSelectPage_createControl, (void*)DriftSelectPage_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
