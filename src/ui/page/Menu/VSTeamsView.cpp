#include <rk_types.h>
#include <system/RaceConfig.hpp>
#include <ui/RuntimeTypeInfo.hpp>

struct Page {
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x60
};

struct PushButton {
    u8 pad00[0x240];
    s32 id;          // 0x240
};

struct Section {
    s32 sectionId;   // 0x00
};

struct SectionMgr {
    Section* curSection; // 0x00
};

struct NetMgr {
    u8 pad00[0x18];
    u8* unk18;       // 0x18
};

struct TeamViewCtrl {
    u8 data[0xA30];
};

struct VSTeamsViewPage {
    u8 pad00[0x2BC];
    u32 instrText;          // 0x2BC
    u8 pad2C0[0x170];
    u8 manipMgr[0x224];     // 0x430
    s32 curCtrlIdx;         // 0x654
    u8 frontHandler[0x14];  // 0x658
    u8 selectHandler[0x14]; // 0x66C
    u8 handler680[0x3C];    // 0x680
    u32 activePlayers;      // 0x6BC
    u32 playerBitfield;     // 0x6C0
    s32 teamCount[2];       // 0x6C4
    TeamViewCtrl ctrls[2];  // 0x6CC
};

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern NetMgr* sInstance__12MenuModelMgr;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu;
RuntimeTypeInfo typeInfo__Q32UI5Pages11VSTeamsView(&typeInfo__Q32UI5Pages4Menu);

void __ct__Q24Util6RandomFv(void*);
void __dt__Q24Util6RandomFv(void*, s32);
u32 nextU32__Q24Util6RandomFUl(void*, u32);
void onInit__Q32UI5Pages4MenuFv(u32);
void onActivate__Q32UI5Pages4MenuFv(u32);
void __dt__Q22UI23CtrlMenuTeamConfirmTeamFv(u32, u32);
void __destroy_arr(u32, u32, u32, u32);
void __dt__Q22UI26ControlsManipulatorManagerFv(u32, s32);
void __dt__Q22UI10PushButtonFv(u32, u32);
void __dt__Q22UI4PageFv(u32, u32);
u32 __ct__Q22UI10PushButtonFv(void*);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
void load__Q22UI10PushButtonFPCcPCcPCcUlbb(u32, const char*, const char*, const char*, u32, s32, s32);
void load__Q22UI23CtrlMenuTeamConfirmTeamFl(void*, s32);
void setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(u32, u32, u32);
void loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(void*, s32, void*);
void loadPrevPageWithDelay__Q32UI5Pages4MenuFf(u32, f32);
void loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(void*, void*);
void randomizeCPUCharacters__Q32UI5Pages15CharacterSelectFv();
void randomizeCPUVehicles__Q32UI5Pages10KartSelectFv();
s32 fn_1_35009C(s32);
u8 GetActiveRacedataPlayers();
u8 GetLocalPlayerCount();
void PushButton_setFrontHandler(u32, u32, u32);
void PushButton_setSelectHandler(u32, u32);
void PushButton_setDeselectHandler(u32, u32);
}

static const u32 sMessageIds[1] = { 0xDB0 };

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

extern "C" {

// 0x8084fc9c (0x110B) | Pages::VSTeamsView::GetPageById
Page* VSTeamsView_getPageById(s32 id) {
    Page* p = *(Page**)((u8*)sInstance__Q22UI10SectionMgr->curSection + id * 4 + 8);
    p = castPage(p, &typeInfo__Q32UI5Pages4Menu);
    return castPage(p, &typeInfo__Q32UI5Pages11VSTeamsView);
}

// 0x8084fdac (0x4B) | Pages::VSTeamsView::OnInit
void VSTeamsView_onInit(u32 self) {
    onInit__Q32UI5Pages4MenuFv(self);
}

// 0x8084fdb0 (0x90B) | Pages::VSTeamsView::CreateExternalControl
u32 VSTeamsView_createExternalControl(VSTeamsViewPage* self) {
    u32 btn = (u32)::operator new(0x254);
    u32 b = btn;
    if (btn != 0)
        b = __ct__Q22UI10PushButtonFv((void*)btn);
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->curCtrlIdx++, (void*)b, 0);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb(
        b,
        "button",
        "TeamConfirmOK",
        "ButtonOK",
        self->activePlayers,
        0,
        0
    );
    return b;
}

// 0x8084fe40 (0x68B) | Pages::VSTeamsView::CreateControl
void* VSTeamsView_createControl(VSTeamsViewPage* self, s32 idx) {
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->curCtrlIdx++, &self->ctrls[idx], 0);
    load__Q22UI23CtrlMenuTeamConfirmTeamFl(&self->ctrls[idx], idx);
    return &self->ctrls[idx];
}

// 0x8084fea8 (0x4B) | Pages::VSTeamsView::OnActivate
void VSTeamsView_onActivate(u32 self) {
    onActivate__Q32UI5Pages4MenuFv(self);
}

// 0x8084feac (0x4B) | Pages::VSTeamsView::AfterControlUpdate
void VSTeamsView_afterControlUpdate() {
}

// 0x8084feb0 (0xD0B) | Pages::VSTeamsView::OnButtonClick
void onButtonClick__Q32UI5Pages11VSTeamsViewFRQ22UI10PushButtonUl(VSTeamsViewPage* self, PushButton* btn) {
    if (btn->id == -100) {
        loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(self, btn);
        return;
    }
    s32 mode = System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode;
    if (mode == 3 || mode == 9) {
        if (GetLocalPlayerCount() <= 1) {
            loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x76, btn);
        } else {
            loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x81, btn);
        }
    } else {
        if (GetLocalPlayerCount() <= 1) {
            loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x6C, btn);
        } else {
            loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x81, btn);
        }
    }
}

// 0x8084ff80 (0x38B) | Pages::VSTeamsView::OnExternalButtonSelect
void VSTeamsView_onExternalButtonSelect(u8* self, u8* arg) {
    s32 v = *(s32*)(arg + 0x240);
    if (v == -100)
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(*(u32*)(self + 0x2BC), 0, 0);
    else
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(*(u32*)(self + 0x2BC), sMessageIds[v], 0);
}

// 0x8084ffb8 (0x4B) | Pages::VSTeamsView::OnButtonDeselect
void onButtonDeselect__Q32UI5Pages11VSTeamsViewFRQ22UI10PushButtonUl() {
}

// 0x8084ffbc (0xCB) | Pages::VSTeamsView::OnBackPress
void onBackPress__Q32UI5Pages11VSTeamsViewFUl(u32 self) {
    loadPrevPageWithDelay__Q32UI5Pages4MenuFf(self, 0.0f);
}

// 0x8084ffc8 (0x1D8B) | Pages::VSTeamsView::AssignTeams
void VSTeamsView_assignTeams(VSTeamsViewPage* self) {
    u8 rnd[0x20];
    __ct__Q24Util6RandomFv(rnd);
    u8 numPlayers = GetLocalPlayerCount();
    u8 totalPlayers = GetActiveRacedataPlayers();
    randomizeCPUCharacters__Q32UI5Pages15CharacterSelectFv();
    randomizeCPUVehicles__Q32UI5Pages10KartSelectFv();
    self->teamCount[0] = 0;
    self->teamCount[1] = 0;
    if (fn_1_35009C(sInstance__Q22UI10SectionMgr->curSection->sectionId) != 0) {
        u32 t = nextU32__Q24Util6RandomFUl(rnd, 2);
        System::RaceConfig::spInstance->mMenuScenario.mPlayers[0].mTeam =
            static_cast<System::BattleTeam>(t);
        self->teamCount[t]++;
        if (sInstance__12MenuModelMgr != 0 && sInstance__12MenuModelMgr->unk18 != 0) {
            *(u32*)(sInstance__12MenuModelMgr->unk18 + 0x14) = t;
        }
    } else {
        for (u8 i = 0; i < GetLocalPlayerCount(); i++) {
            self->teamCount[System::RaceConfig::spInstance->mMenuScenario.mPlayers[i].mTeam]++;
        }
    }
    s32 team = 0;
    s32 maxCnt = 0;
    for (s32 i = 0; i < 2; i++) {
        if (self->teamCount[i] > maxCnt) {
            maxCnt = self->teamCount[i];
            team = i;
        }
    }
    team = (team + 1) % 2;
    for (s32 i = totalPlayers - 1; i >= numPlayers; i--) {
        System::RaceConfig::spInstance->mMenuScenario.mPlayers[(u8)i].mTeam =
            static_cast<System::BattleTeam>(team);
        self->teamCount[team]++;
        do {
            team = (team + 1) % 2;
        } while (self->teamCount[team] > totalPlayers / 2);
    }
    __dt__Q24Util6RandomFv(rnd, -1);
}

// 0x808501a0 (0x8B) | Pages::VSTeamsView::GetPlayerBitfield
u32 VSTeamsView_getPlayerBitfield(u8* self) {
    return *(u32*)(self + 0x6C0);
}

// 0x808501a8 (0x8B) | Pages::VSTeamsView::GetActivePlayerBitfield
u32 VSTeamsView_getActivePlayerBitfield(u8* self) {
    return *(u32*)(self + 0x6BC);
}

// 0x808501b0 (0x5CB) | Pages::VSTeamsView::SetButtonHandlers
void VSTeamsView_setButtonHandlers(u8* self, u32 button) {
    PushButton_setFrontHandler(button, (u32)(self + 0x658), 0);
    PushButton_setSelectHandler(button, (u32)(self + 0x66C));
    PushButton_setDeselectHandler(button, (u32)(self + 0x680));
}

// 0x8085020c (0x8B) | Pages::VSTeamsView::GetManipulatorManager
u32 VSTeamsView_getManipulatorManager(u32 self) {
    return self + 0x430;
}


// 0x80850214 (0x98B) | Pages::VSTeamsView::__dt
u32 VSTeamsView_destroy(u8* self, s32 flag) {
    if (self != 0) {
        __destroy_arr((u32)(self + 0x6CC), (u32)__dt__Q22UI23CtrlMenuTeamConfirmTeamFv, 0xA30, 2);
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

// 0x808502ac (0xCB) | Pages::VSTeamsView::GetRuntimeTypeInfo
u32 VSTeamsView_GetRuntimeTypeInfo() {
    return (u32)&typeInfo__Q32UI5Pages11VSTeamsView;
}

}

extern "C" {
u32 VSTeamsView_destroy(u8* self, s32 flag); void getTypeName__Q22UI4PageCFv(); void getNextPage__Q32UI5Pages4MenuCFv(); void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv(); void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf(); void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf(); void addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl();
void VSTeamsView_onInit(u32 self); void onDispose__Q22UI4PageFv(); void VSTeamsView_onActivate(u32 self); void onDeactivate__Q22UI4PageFv();
void beforeEntranceAnimations__Q32UI5Pages4MenuFv(); void afterEntranceAnimations__Q22UI4PageFv(); void beforeExitAnimations__Q32UI5Pages4MenuFv(); void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv(); void VSTeamsView_afterControlUpdate(); void onUpdate__Q22UI4PageFv(); void onResume__Q32UI5Pages4MenuFv();
void onSectionChange__Q22UI4PageFv(); void vf5C__Q22UI4PageFv(); u32 VSTeamsView_GetRuntimeTypeInfo(); void VSTeamsView_onExternalButtonSelect(u8* self, u8* arg);
u32 VSTeamsView_getActivePlayerBitfield(u8* self); u32 VSTeamsView_getPlayerBitfield(u8* self); u32 VSTeamsView_getManipulatorManager(u32 self); void selectExternObject__Q32UI5Pages4MenuFUl();
void selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton(); void onStartPress__Q32UI5Pages4MenuFUl(); void onControlsInitialized__Q32UI5Pages4MenuFv(); u32 VSTeamsView_createExternalControl(VSTeamsViewPage* self);
void* VSTeamsView_createControl(VSTeamsViewPage* self, s32 idx); void VSTeamsView_setButtonHandlers(u8* self, u32 button); void getTextInfo__Q32UI5Pages4MenuFv(); void onMoviesActivate__Q32UI5Pages4MenuFUl();
void* __vt__Q32UI5Pages11VSTeamsView[] = {
    0, 0, (void*)VSTeamsView_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)VSTeamsView_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)VSTeamsView_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)VSTeamsView_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)VSTeamsView_GetRuntimeTypeInfo, (void*)VSTeamsView_onExternalButtonSelect, (void*)VSTeamsView_getActivePlayerBitfield, (void*)VSTeamsView_getPlayerBitfield,
    (void*)VSTeamsView_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)VSTeamsView_createExternalControl, (void*)VSTeamsView_createControl, (void*)VSTeamsView_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
