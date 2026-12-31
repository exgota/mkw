#include <rk_types.h>
#include <system/RaceConfig.hpp>
#include <ui/RuntimeTypeInfo.hpp>

struct UIControl {
    u8 pad00[0x240];
    s32 f240;
};

struct PageBase {
    virtual void v08();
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
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const;
};

struct MultiPlayer : PageBase {
    u8 pad04[0x44];
    UIControl** controls; // 0x48
    s32 f4C;              // 0x4c
    u8 pad50[0x26c];
    u32 f2BC;             // 0x2bc
    u8 pad2C0[0x11c];
    u8 f3DC;              // 0x3dc
    u8 pad3DD[0x7];
    u32 f3E4;             // 0x3e4
    u8 pad3E8[0x26c];
    s32 f654;             // 0x654
    u8 f658[0x14];
    u8 f66C[0x14];
    u8 f680[0x3c];
    u32 f6BC;             // 0x6bc
    u32 f6C0;             // 0x6c0
};

struct Section {
    u32 f00;
    u8 pad04[0x4];
    PageBase* pages[44];
    u8 padB8[0xc0];
    PageBase* f178;
};

struct SectionParams {
    u8 pad00[0x74];
    u32 f74;
};

struct SectionMgr {
    Section* curSection;
    u8 pad04[0x94];
    SectionParams* params;
};

struct Msg1 { const char* path; };
struct PushButton { u8 pad[0x254]; };
struct CMB { u8 pad[0x18]; PushButton pb; };

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern const RuntimeTypeInfo typeInfo__Q32UI5Pages9BackModel;
extern u8 sInstance__Q25Audio12SinglePlayer[];
extern const RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu;
RuntimeTypeInfo typeInfo__Q32UI5Pages11MultiPlayer(&typeInfo__Q32UI5Pages4Menu);
extern void* __vt__Q22UI20CtrlMenuMovieHandler[];
extern void* __vt__Q22UI28CtrlMenuSingleTopMovieButton[];

extern u8 GetLocalPlayerCount();
extern void createMoviePlayer__Q22UI7SectionFv(u32);
extern void onInit__Q32UI5Pages4MenuFv(u32);
extern void onActivate__Q32UI5Pages4MenuFv(void*);
extern void Menu_loadMovies(void*, const char* const*, s32);
extern void __ct__Q22UI10PushButtonFv(void*);
extern void __dt__Q22UI10PushButtonFv(u32, u32);
extern void load__Q22UI10PushButtonFPCcPCcPCcUlbb(void*, const char*, const char*, const char*, u32, u32, u32);
extern void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
extern void cropMovie__Q22UI15LayoutUIControlFPCcffff(void*, const char*, f32, f32, f32, f32);
extern void setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(u32, u32, u32);
extern void requestModel__Q22UI22BackGroundModelControlFQ22UI13BackModelType(u8*, s32);
extern void loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(void*, s32, void*);
extern void loadPrevPageWithDelayById__Q32UI5Pages4MenuFQ22UI6PageIdf(u32, s32, f32);
extern void loadPrevPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(void*, s32, void*);
extern u32 getSoundId__Q22UI7SectionFQ22UI9SectionId(u32);
extern void prepareSound__Q25Audio12SinglePlayerFUlb(u32, u32, u32);
extern void Menu_unloadMovies(u32);
extern void PushButton_setFrontHandler(u32, u32, u32);
extern void PushButton_setSelectHandler(u32, u32);
extern void PushButton_setDeselectHandler(u32, u32);
extern void __dt__Q22UI26ControlsManipulatorManagerFv(u32, s32);
extern void __dt__Q22UI4PageFv(u32, u32);
}

static const char sButtonVS[] __attribute__((aligned(4))) = "ButtonVS";
static const char sButtonBT[] __attribute__((aligned(4))) = "ButtonBT";
static const char sButtonMR[] __attribute__((aligned(4))) = "ButtonMR";
extern "C" const char* lbl_1_data_27128[] = {sButtonVS, sButtonBT, sButtonMR, 0};
static const u32 sMsgs[3] = {0xBED, 0xBEF, 0xBF1};

static inline PageBase* getPage(s32 id) {
    return sInstance__Q22UI10SectionMgr->curSection->pages[id];
}

template <int N>
static inline PageBase* castByTypeT(PageBase* p, const RuntimeTypeInfo* type) {
    if (p == 0) return 0;
    const RuntimeTypeInfo* t = type;
    if (p && p->getRuntimeTypeInfo()->IsDerivedFrom(t)) return p;
    return 0;
}

static inline PushButton* toPB(CMB* p) {
    PushButton* r = (PushButton*)p;
    if (p != 0) r = &p->pb;
    return r;
}

extern "C" {

// 0x8084d0f0 (0x110B) | Pages::MultiPlayer::GetPageById
PageBase* MultiPlayer_getPageById(s32 id) {
    PageBase* p = castByTypeT<0>(getPage(id), &typeInfo__Q32UI5Pages4Menu);
    return castByTypeT<1>(p, &typeInfo__Q32UI5Pages11MultiPlayer);
}

// 0x8084d200 (0x60B) | Pages::MultiPlayer::OnINit
void MultiPlayer_onINit(u8* self) {
    *(u8*)(self + 0x3DC) = 1;
    *(u32*)(self + 0x6BC) = 1;
    *(u32*)(self + 0x6C0) = 1;
    u32 n = GetLocalPlayerCount();
    *(u32*)(self + 0x3E4) = (n & 0xFF) + 0x7EC;
    u32 p = (u32)sInstance__Q22UI10SectionMgr->curSection;
    createMoviePlayer__Q22UI7SectionFv(p);
    onInit__Q32UI5Pages4MenuFv((u32)self);
}

// 0x8084d260 (0x148B) | Pages::MultiPlayer::CreateExternalControl
PushButton* MultiPlayer_createExternalControl(MultiPlayer* self, s32 idx) {
    CMB* btn = (CMB*)::operator new(0x26c);
    if (btn != 0) {
        *(void***)btn = __vt__Q22UI20CtrlMenuMovieHandler;
        ((u8*)btn)[0xc] = 0;
        *(u32*)((u8*)btn + 0x10) = 0;
        __ct__Q22UI10PushButtonFv(&btn->pb);
        void** vtbl = __vt__Q22UI28CtrlMenuSingleTopMovieButton;
        *(void***)btn = vtbl;
        *(void***)(&btn->pb) = vtbl + 6;
    }
    PushButton* pb = toPB(btn);
    s32 slot = self->f654;
    self->f654 = slot + 1;
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, slot, pb, 0);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(&btn->pb, "button", "MultiTop", lbl_1_data_27128[idx], self->f6BC, 0, 0);
    cropMovie__Q22UI15LayoutUIControlFPCcffff(
        &btn->pb, "black_base",
        0.2f * (f32)(idx + 2), 0.2f * (f32)(idx + 3), 0.0f, 1.0f);
    return toPB(btn);
}

// 0x8084d3a8 (0x8B) | Pages::MultiPlayer::CreateControl
u32 MultiPlayer_createControl() {
    return 0;
}

// 0x8084d3b0 (0x128B) | Pages::MultiPlayer::OnActivate
void MultiPlayer_onActivate(MultiPlayer* self) {
    sInstance__Q22UI10SectionMgr->params->f74 = 2;
    onActivate__Q32UI5Pages4MenuFv(self);
    const char* sThp[1] = {"thp/button/single_top.thp"};
    Menu_loadMovies(self, sThp, 1);
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
        static_cast<System::RaceConfig::Settings::ModeFlags>(
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
            ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
        static_cast<System::RaceConfig::Settings::ModeFlags>(
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
            ~System::RaceConfig::Settings::MODE_FLAG_TEAMS);
    for (s32 t = 0; t < 2; t++) {
        s32 s = (t << 1) + (t << 2);
        for (s32 i = 0; i < 6; i++) {
            System::RaceConfig::spInstance->mMenuScenario.mPlayers[s + i].mTeam =
                System::BATTLE_TEAM_NONE;
        }
    }
}

// 0x8084d4d8 (0x4B) | Pages::MultiPlayer::AfterControlUpdate
void MultiPlayer_afterControlUpdate() {
}

// 0x8084d4dc (0x220B) | Pages::MultiPlayer::OnButtonClick
void onButtonClick__Q32UI5Pages11MultiPlayerFRQ22UI10PushButtonUl(MultiPlayer* self, UIControl* btn) {
    switch (btn->f240) {
    case -100: {
        loadPrevPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x61, btn);
        u32 obj = *(u32*)sInstance__Q25Audio12SinglePlayer;
        u32 tmp = getSoundId__Q22UI7SectionFQ22UI9SectionId(0x41);
        prepareSound__Q25Audio12SinglePlayerFUlb(obj, tmp, 0);
        break;
    }
    case 0:
        for (u32 i = 0; i < 12; i++) {
            System::RaceConfig::Player::Type type =
                ((u8)i >= (u8)GetLocalPlayerCount()) ? System::RaceConfig::Player::TYPE_CPU
                                                     : System::RaceConfig::Player::TYPE_REAL_LOCAL;
            System::RaceConfig::spInstance->mMenuScenario.mPlayers[(u8)i].mPlayerType = type;
        }
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode =
            System::RaceConfig::Settings::GAMEMODE_VS_RACE;
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = 2;
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode =
            System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO;
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x72, btn);
        break;
    case 1:
        for (u32 i = 0; i < 12; i++) {
            System::RaceConfig::Player::Type type =
                ((u8)i >= (u8)GetLocalPlayerCount()) ? System::RaceConfig::Player::TYPE_CPU
                                                     : System::RaceConfig::Player::TYPE_REAL_LOCAL;
            System::RaceConfig::spInstance->mMenuScenario.mPlayers[(u8)i].mPlayerType = type;
        }
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode =
            System::RaceConfig::Settings::GAMEMODE_BATTLE;
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = 0;
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode =
            System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO;
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                ~System::RaceConfig::Settings::MODE_FLAG_TEAMS);
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x75, btn);
        break;
    case 2:
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode =
            System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT;
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = 1;
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode =
            System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO;
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
            static_cast<System::RaceConfig::Settings::ModeFlags>(
                System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
                ~System::RaceConfig::Settings::MODE_FLAG_TEAMS);
        loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x61, btn);
        break;
    }
}

// 0x8084d6fc (0x480B) | Pages::MultiPlayer::OnExternalButtonSelect
void MultiPlayer_onExternalButtonSelect(MultiPlayer* self, UIControl* btn) {
    s32 id = btn->f240;
    if (id == -100) {
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->f2BC, 0, 0);
        return;
    }
    setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(self->f2BC, sMsgs[id], 0);
    for (s32 i = 0; i < self->f4C; i++) {
        cropMovie__Q22UI15LayoutUIControlFPCcffff(
            self->controls[i], "black_base",
            0.25f * (f32)i + 0.5f * (f32)((btn->f240 + 2) % 2),
            0.25f * (f32)(i + 1) + 0.5f * (f32)((btn->f240 + 2) % 2),
            0.5f * (f32)((btn->f240 + 2) / 2),
            0.5f * (0.25f + (f32)((btn->f240 + 2) / 2)));
        cropMovie__Q22UI15LayoutUIControlFPCcffff(
            self->controls[i], "black_base_00",
            0.25f * (f32)i + 0.5f * (f32)((btn->f240 + 2) % 2),
            0.25f * (f32)(i + 1) + 0.5f * (f32)((btn->f240 + 2) % 2),
            0.5f * (0.25f + (f32)((btn->f240 + 2) / 2)),
            0.5f * (0.5f + (f32)((btn->f240 + 2) / 2)));
        cropMovie__Q22UI15LayoutUIControlFPCcffff(
            self->controls[i], "black_base_01",
            0.25f * (f32)i + 0.5f * (f32)((btn->f240 + 2) % 2),
            0.25f * (f32)(i + 1) + 0.5f * (f32)((btn->f240 + 2) % 2),
            0.5f * (0.5f + (f32)((btn->f240 + 2) / 2)),
            0.5f * (0.75f + (f32)((btn->f240 + 2) / 2)));
        cropMovie__Q22UI15LayoutUIControlFPCcffff(
            self->controls[i], "black_base_02",
            0.25f * (f32)i + 0.5f * (f32)((btn->f240 + 2) % 2),
            0.25f * (f32)(i + 1) + 0.5f * (f32)((btn->f240 + 2) % 2),
            0.5f * (0.75f + (f32)((btn->f240 + 2) / 2)),
            0.5f * (1.0f + (f32)((btn->f240 + 2) / 2)));
    }
    PageBase* p = sInstance__Q22UI10SectionMgr->curSection->f178;
    PageBase* bg = castByTypeT<2>(p, &typeInfo__Q32UI5Pages9BackModel);
    switch (btn->f240) {
    case 0:
        requestModel__Q22UI22BackGroundModelControlFQ22UI13BackModelType((u8*)bg + 0x1c8, 2);
        break;
    case 1:
        requestModel__Q22UI22BackGroundModelControlFQ22UI13BackModelType((u8*)bg + 0x1c8, 3);
        break;
    }
}

// 0x8084db7c (0x4B) | Pages::MultiPlayer::OnButtonDeselect
void onButtonDeselect__Q32UI5Pages11MultiPlayerFRQ22UI10PushButtonUl() {
    // Never read; the original file has this one zero word between its numbers and its strings.
    static const s32 unused = 0;
}

// 0x8084db80 (0x54B) | Pages::MultiPlayer::OnBackPress
void onBackPress__Q32UI5Pages11MultiPlayerFUl(u32 self) {
    loadPrevPageWithDelayById__Q32UI5Pages4MenuFQ22UI6PageIdf(self, 0x61, 0.0f);
    u32 obj = *(u32*)sInstance__Q25Audio12SinglePlayer;
    u32 tmp = getSoundId__Q22UI7SectionFQ22UI9SectionId(0x41);
    prepareSound__Q25Audio12SinglePlayerFUlb(obj, tmp, 0);
}

// 0x8084dbd4 (0x4B) | Pages::MultiPlayer::OnDeactivate
void MultiPlayer_onDeactivate(u32 self) {
    Menu_unloadMovies(self);
}

// 0x8084dbd8 (0x8B) | Pages::MultiPlayer::GetPlayerBifield
u32 MultiPlayer_getPlayerBifield(u8* self) {
    return *(u32*)(self + 0x6C0);
}

// 0x8084dbe0 (0x8B) | Pages::MultiPlayer::GetActivePlayerBitfield
u32 MultiPlayer_getActivePlayerBitfield(u8* self) {
    return *(u32*)(self + 0x6BC);
}

// 0x8084dbe8 (0x5CB) | Pages::MultiPlayer::SetButtonHandlers
void MultiPlayer_setButtonHandlers(u8* self, u32 button) {
    PushButton_setFrontHandler(button, (u32)(self + 0x658), 0);
    PushButton_setSelectHandler(button, (u32)(self + 0x66C));
    PushButton_setDeselectHandler(button, (u32)(self + 0x680));
}

// 0x8084dc44 (0x8B) | Pages::MultiPlayer::GetManipulatorManager
u32 MultiPlayer_getManipulatorManager(u32 self) {
    return self + 0x430;
}

// 0x8084dc4c (0x80B) | Pages::MultiPlayer::__dt
u32 MultiPlayer_destroy(u8* self, s32 flag) {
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

// 0x8084dccc (0xCB) | Pages::MultiPlayer::GetRuntimeTypeInfo
u32 MultiPlayer_GetRuntimeTypeInfo() {
    return (u32)&typeInfo__Q32UI5Pages11MultiPlayer;
}

}

extern "C" {
u32 MultiPlayer_destroy(u8* self, s32 flag); void getTypeName__Q22UI4PageCFv(); void getNextPage__Q32UI5Pages4MenuCFv(); void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv(); void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf(); void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf(); void addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl();
void MultiPlayer_onINit(u8* self); void onDispose__Q22UI4PageFv(); void MultiPlayer_onActivate(MultiPlayer* self); void MultiPlayer_onDeactivate(u32 self);
void beforeEntranceAnimations__Q32UI5Pages4MenuFv(); void afterEntranceAnimations__Q22UI4PageFv(); void beforeExitAnimations__Q32UI5Pages4MenuFv(); void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv(); void MultiPlayer_afterControlUpdate(); void onUpdate__Q22UI4PageFv(); void onResume__Q32UI5Pages4MenuFv();
void onSectionChange__Q22UI4PageFv(); void vf5C__Q22UI4PageFv(); u32 MultiPlayer_GetRuntimeTypeInfo(); void MultiPlayer_onExternalButtonSelect(MultiPlayer* self, UIControl* btn);
u32 MultiPlayer_getActivePlayerBitfield(u8* self); u32 MultiPlayer_getPlayerBifield(u8* self); u32 MultiPlayer_getManipulatorManager(u32 self); void selectExternObject__Q32UI5Pages4MenuFUl();
void selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton(); void onStartPress__Q32UI5Pages4MenuFUl(); void onControlsInitialized__Q32UI5Pages4MenuFv(); PushButton* MultiPlayer_createExternalControl(MultiPlayer* self, s32 idx);
u32 MultiPlayer_createControl(); void MultiPlayer_setButtonHandlers(u8* self, u32 button); void getTextInfo__Q32UI5Pages4MenuFv(); void onMoviesActivate__Q32UI5Pages4MenuFUl();
void* __vt__Q32UI5Pages11MultiPlayer[] = {
    0, 0, (void*)MultiPlayer_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)MultiPlayer_onINit, (void*)onDispose__Q22UI4PageFv,
    (void*)MultiPlayer_onActivate, (void*)MultiPlayer_onDeactivate, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)MultiPlayer_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)MultiPlayer_GetRuntimeTypeInfo, (void*)MultiPlayer_onExternalButtonSelect, (void*)MultiPlayer_getActivePlayerBitfield, (void*)MultiPlayer_getPlayerBifield,
    (void*)MultiPlayer_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)MultiPlayer_createExternalControl, (void*)MultiPlayer_createControl, (void*)MultiPlayer_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
