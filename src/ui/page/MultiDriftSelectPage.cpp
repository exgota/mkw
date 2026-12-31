#include <ui/RuntimeTypeInfo.hpp>

typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef unsigned long size_t;

struct ManipMgr {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c(u32 a, u32 b, u32 c);
};

struct UIControl {
    u8 pad00[0x80];
    u8 f80;         // 0x80
    u8 pad81[0x1bf];
    s32 f240;       // 0x240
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
    virtual void v64(UIControl*, s32);
    virtual u32 v68();
    virtual u32 v6c();
    virtual ManipMgr* v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual UIControl* v84(s32);
    virtual void v88(s32);
    virtual void v8c(void*);
};

struct Container;

struct MultiDriftSelect : PageBase {
    u8 pad04[0x4];
    s32 f08;            // 0x08
    u8 pad0C[0x3c];
    UIControl** controls; // 0x48
    s32 f4C;            // 0x4c
    u8 pad50[0x4];
    u8 f54[0x7c];       // 0x54
    f32 fD0;            // 0xd0
    u8 padD4[0x1c0];
    s32 f294;           // 0x294
    u8 pad298[0x20];
    UIControl* f2B8;    // 0x2b8
    UIControl* f2BC;    // 0x2bc
    u8 pad2C0[0x118];
    s32 f3D8;           // 0x3d8
    u8 f3DC;            // 0x3dc
    u8 f3DD;            // 0x3dd
    u8 pad3DE[0x2];
    u8* f3E0;           // 0x3e0
    u8 pad3E4[0x4];
    s32 f3E8;           // 0x3e8
    u8 pad3EC[0x44];
    u8 f430[0x224];     // 0x430
    s32 f654;           // 0x654
    u8 f658[0x14];      // 0x658
    u8 f66C[0x14];      // 0x66c
    u8 f680[0x3c];      // 0x680
    u32 f6BC;           // 0x6bc
    u32 f6C0;           // 0x6c0
    f32* f6C4;          // 0x6c4
    Container* f6C8;    // 0x6c8
    s32 f6CC;           // 0x6cc
};

struct Section {
    u32 f00;
    u8 pad04[0x4];
    PageBase* pages[1];
};

struct SectionParams {
    u8 pad00[0x78];
    u32 f78;
    u8 pad7C[0x80];
    u32 fFC;
    u8 pad100[0x64];
    s32 f164[4];
};

struct SectionMgr {
    Section* curSection;
    u8 pad04[0x8];
    s32 f0C;            // 0x0c
    u8 pad10[0x80];
    u32 f90;            // 0x90
    u8 pad94[0x4];
    SectionParams* params; // 0x98
};

struct RaceConfig {
    u8 pad00[0x1758];
    u32 f1758;
    u8 pad175C[0x4];
    s32 f1760;
};

extern "C" {
extern void __dt__Q22UI26ControlsManipulatorManagerFv(u32, s32);
extern void __dt__Q22UI10PushButtonFv(u32, u32);
extern void __dt__Q22UI4PageFv(u32, u32);
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern u8* spInstance__Q26System15SaveDataManager;
extern RaceConfig* spInstance__Q26System10RaceConfig;
extern const RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu;
RuntimeTypeInfo typeInfo__Q32UI5Pages16MultiDriftSelect(&typeInfo__Q32UI5Pages4Menu);
extern void* __vt__Q22UI23CtrlMenuInstructionText[];
extern void* __vt__Q22UI21CtrlMenuPageTitleText[];

extern void* __construct_new_array(void*, void (*)(void*), void (*)(void*, int), size_t, s32);
extern void __ct__Q22UI12MultiKartBoxFv(void*);
extern void __dt__Q22UI12MultiKartBoxFv(void*, int);
extern void __ct__Q22UI16NoteModelControlFv(void*);
extern void __dt__Q22UI16NoteModelControlFv(void*, int);
extern void load__Q22UI16NoteModelControlFPCcUc(void*, const char*, s32);
extern void __ct__Q22UI15LayoutUIControlFv(void*);
extern void load__Q22UI21CtrlMenuPageTitleTextFl(void*, s32);
extern void load__Q22UI23CtrlMenuInstructionTextFv(void*);
extern void* __ct__Q22UI10PushButtonFv(void*);
extern void load__Q22UI10PushButtonFPCcPCcPCcUlbb(void*, const char*, const char*, const char*, u32, u32, u32);
extern void selectInitial__Q22UI10PushButtonFUl(void*, s32);
extern void setPlayerBitfield__Q22UI10PushButtonFUl(void*, u32);
extern f32 getAnimationFrameSize__Q22UI10PushButtonCFv(void*);
extern void PushButton_setFrontHandler(void*, void*, u32);
extern void PushButton_setSelectHandler(void*, void*);
extern void PushButton_setDeselectHandler(void*, void*);
extern s32 isSelected__Q22UI10PushButtonCFv(void*);
extern void selectFocus__Q22UI10PushButtonFv(void*);

extern u8 GetLocalPlayerCount();
extern u8 getModelCount__Q32UI5Pages13ModelRendererFQ22UI9SectionId(u32);
extern s32 IsOnlineSection(u32);
extern s32 fn_1_350674();
extern void initControlGroup__Q22UI4PageFl(void*, s32);
extern void initControlGroup__Q22UI9UIControlFUl(void*, u32);
extern void addControl__Q22UI4PageFlPQ22UI9UIControlUl(void*, s32, void*, u32);
extern void addControl__Q22UI9UIControlFUlPQ22UI9UIControl(void*, u32, void*);
extern void __ct__Q22UI13ControlLoaderFPQ22UI15LayoutUIControl(void*, void*);
extern void load__Q22UI13ControlLoaderFPCcPCcPCcPPCc(void*, const char*, const char*, const char*, const char**);
extern void __dt__Q22UI13ControlLoaderFv(void*, int);
extern s32 snprintf(char*, size_t, const char*, ...);

extern void onActivate__Q32UI5Pages4MenuFv(void*);
extern void MenuPage_requestChangeSection(void*, s32, void*);
extern void endStateAnimated__Q22UI4PageFlf(void*, s32, f32);
extern void playSound__Q22UI4PageFUlUl(void*, u32, s32);
extern void setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(void*, s32);
extern void initHolders__Q22UI26ControlsManipulatorManagerFib(void*, s32, bool);
extern void notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(u32);
extern void SectionPad_setDriftType(void*, s32, bool);
extern void loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(void*, s32, void*);
extern void loadPrevPageWithDelay__Q32UI5Pages4MenuFf(void*, f32);
extern void loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(void*, void*, s32);
extern void onResume__Q32UI5Pages4MenuFv(void*);
extern u32 isMultiplayer__Q32UI5Pages4MenuFv(void*);
extern s32 areAllPlayersActive__Q32UI5Pages4MenuFv(void*);
extern void SectionParams_randomizeVSTracks(SectionParams*);
extern void SectionParams_randomizeBattleArenas(SectionParams*);
}

struct ControlLoader {
    u8 pad00[0x28];
};

struct Container {
    u8 pad00[0x174];
};

inline s32 getPosition(s32 count, s32 index) {
    return count <= 2 ? index : index + 2;
}

// The frame of one player, shared with the kart selection page (see ui/ctrl/Menu/CtrlMenuMultiKartBox.hpp).
namespace UI {
class MultiKartBox {
public:
    // The two player layout has another file than the four player one.
    void load(long count, long index) {
        const char* variant = getPosition(count, index) < 2 ? "MultiNULL2S" : "MultiNULL4S";
        char name[8];
        snprintf(name, 4, "%dP", (getPosition(count, index) < 2 ? getPosition(count, index) : getPosition(count, index) - 2) + 1);
        ControlLoader loader;
        __ct__Q22UI13ControlLoaderFPQ22UI15LayoutUIControl(&loader, reinterpret_cast<Container*>(this));
        load__Q22UI13ControlLoaderFPCcPCcPCcPPCc(&loader, "control", variant, name, 0);
        __dt__Q22UI13ControlLoaderFv(&loader, -1);
    }

private:
    u8 pad00[0x174];
};
} // namespace UI

static inline u8* getCurLicense() {
    u8* mgr = spInstance__Q26System15SaveDataManager;
    s16 idx = *(s16*)(mgr + 0x36);
    if (idx >= 0) {
        u32 p = (u32)mgr + (u32)(u8)idx * 0x93F0;
        return (u8*)(p + 0x38);
    }
    return 0;
}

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

extern "C" {

void onButtonClick__Q32UI5Pages16MultiDriftSelectFRQ22UI10PushButtonUl(MultiDriftSelect* self, UIControl* btn, s32 p);

PageBase* MultiDriftSelect_getPageById(s32 id) {
    PageBase* p = castByTypeT<0>(getPage(id), &typeInfo__Q32UI5Pages4Menu);
    return castByTypeT<1>(p, &typeInfo__Q32UI5Pages16MultiDriftSelect);
}

void MultiDriftSelect_onInit(MultiDriftSelect* self) {
    self->f6C4 = 0;
    s32 count = GetLocalPlayerCount();
    self->f3DD = 1;
    s32 extra = getModelCount__Q32UI5Pages13ModelRendererFQ22UI9SectionId(sInstance__Q22UI10SectionMgr->curSection->f00);
    self->f3D8 = count;
    self->f4C = count * 2;
    initControlGroup__Q22UI4PageFl(self, (s32)(count + self->f3DC) + 2 + extra);
    self->f6C8 = (Container*)__construct_new_array(
        ::operator new[](count * 0x174 + 0x10), __ct__Q22UI12MultiKartBoxFv, __dt__Q22UI12MultiKartBoxFv, 0x174, count);
    self->f6BC = 0;
    for (s32 i = 0; i < count; i++) {
        self->f6BC |= (1 << i);
    }
    self->f6C0 = self->f6BC;
    self->v70()->v1c(self->v68(), self->v6c(), isMultiplayer__Q32UI5Pages4MenuFv(self));
    setDistanceFunc__Q22UI26ControlsManipulatorManagerFUl(self->v70(), 2);
    for (s32 i = 0; i < self->f3D8; i++) {
        self->v88(i);
    }
    self->controls = (UIControl**)::operator new[](self->f4C * 4);
    for (s32 i = 0; i < self->f4C; i++) {
        self->controls[i] = self->v84(i);
        self->controls[i]->f240 = i;
        self->v8c(self->controls[i]);
    }
    if (self->f3DD && extra > 0) {
        self->f3E0 = (u8*)__construct_new_array(
            ::operator new[](extra * 0x180 + 0x10), __ct__Q22UI16NoteModelControlFv, __dt__Q22UI16NoteModelControlFv, 0x180, extra);
        for (s32 i = 0; i < extra; i++) {
            s32 slot = self->f654;
            self->f654 = slot + 1;
            addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, slot, self->f3E0 + i * 0x180, 0);
            load__Q22UI16NoteModelControlFPCcUc(self->f3E0 + i * 0x180, "PadEasyModel", i);
        }
    }
    if (self->f3DC) {
        s32 slot = self->f654;
        self->f654 = slot + 1;
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, slot, self->f54, 0);
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(
            self->f54,
            "button",
            "Back",
            "ButtonBack",
            self->v68(), 0, 1);
        self->f294 = -100;
        self->fD0 = 400.0f;
        self->v8c(self->f54);
    }
    UIControl* title = (UIControl*)::operator new(0x174);
    if (title != 0) {
        __ct__Q22UI15LayoutUIControlFv(title);
        *(void***)title = __vt__Q22UI21CtrlMenuPageTitleText;
    }
    self->f2B8 = title;
    {
        s32 slot = self->f654;
        self->f654 = slot + 1;
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, slot, self->f2B8, 0);
    }
    load__Q22UI21CtrlMenuPageTitleTextFl(self->f2B8, 0);

    UIControl* instr = (UIControl*)::operator new(0x174);
    if (instr != 0) {
        __ct__Q22UI15LayoutUIControlFv(instr);
        *(void***)instr = __vt__Q22UI23CtrlMenuInstructionText;
    }
    self->f2BC = instr;
    {
        s32 slot = self->f654;
        self->f654 = slot + 1;
        addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, slot, self->f2BC, 0);
    }
    load__Q22UI23CtrlMenuInstructionTextFv(self->f2BC);
    self->f2BC->f80 = 1;
    self->v80();
}

u32 MultiDriftSelect_getManipulatorManager(u32 self) {
    return self + 0x430;
}

u32 MultiDriftSelect_getActivePlayerBitfield(u8* self) {
    return *(u32*)(self + 0x6bc);
}

u32 MultiDriftSelect_getPlayerBitfield(u8* self) {
    return *(u32*)(self + 0x6c0);
}

void MultiDriftSelect_setButtonHandlers(u8* self, void* button) {
    PushButton_setFrontHandler(button, self + 0x658, 0);
    PushButton_setSelectHandler(button, self + 0x66c);
    PushButton_setDeselectHandler(button, self + 0x680);
}

void MultiDriftSelect_onControlsInitialized() {
}

void* MultiDriftSelect_createExternalControl(MultiDriftSelect* self, s32 idx) {
    s32 count = GetLocalPlayerCount();
    if (idx < count * 2) {
        void* btn = ::operator new(0x254);
        if (btn != 0) {
            btn = __ct__Q22UI10PushButtonFv(btn);
        }
        s32 side = idx % 2;
        s32 player = idx / 2;
        addControl__Q22UI9UIControlFUlPQ22UI9UIControl(&self->f6C8[player], side, btn);
        const char* variant = (side == 0) ? "ButtonAuto" : "ButtonManual";
        const char* ctr = (count <= 2) ? "drift_2" : "drift_4";
        load__Q22UI10PushButtonFPCcPCcPCcUlbb(btn, "button", ctr, variant, 1 << player, 0, 0);
        if (side == 0 && sInstance__Q22UI10SectionMgr->params->f164[player] == 2) {
            selectInitial__Q22UI10PushButtonFUl(btn, player);
        } else {
            selectInitial__Q22UI10PushButtonFUl(btn, (u32)player);
        }
        SectionPad_setDriftType((u8*)sInstance__Q22UI10SectionMgr + 0x34, player, side == 0);
        return btn;
    }
    return 0;
}

Container* MultiDriftSelect_createControl(MultiDriftSelect* self, s32 idx) {
    s32 count = GetLocalPlayerCount();
    addControl__Q22UI4PageFlPQ22UI9UIControlUl(self, self->f654++, &self->f6C8[idx], 0);
    reinterpret_cast<UI::MultiKartBox*>(&self->f6C8[idx])->load(count, idx);
    initControlGroup__Q22UI9UIControlFUl(&self->f6C8[idx], 2);
    return &self->f6C8[idx];
}

void MultiDriftSelect_onActivate(MultiDriftSelect* self) {
    onActivate__Q32UI5Pages4MenuFv(self);
    for (s32 i = 0; i < self->f4C; i++) {
        self->controls[i]->f80 = 0;
    }
    s32 count = GetLocalPlayerCount();
    for (s32 p = 0; p < count; p++) {
        s32 wantSide = sInstance__Q22UI10SectionMgr->params->f164[p] != 2;
        for (s32 i = 0; i < self->f4C; i++) {
            UIControl* c = self->controls[i];
            s32 id = c->f240;
            s32 side = id % 2;
            s32 pl = id / 2;
            if (p == pl && side == wantSide) {
                selectInitial__Q22UI10PushButtonFUl(c, pl);
            }
        }
    }
    setPlayerBitfield__Q22UI10PushButtonFUl(self->f54, 1);
}

static inline bool isTimerDone(f32* t) {
    return *t <= 0.0f;
}

void MultiDriftSelect_afterControlUpdate(MultiDriftSelect* self) {
    if (self->f08 == 4 && self->f6C4 != 0 && isTimerDone(self->f6C4)) {
        s32 count = GetLocalPlayerCount();
        for (s32 p = 0; p < count; p++) {
            if (*((u8*)self->v70() + p * 0x5c + 0xa4) != 0) {
                UIControl* btn;
                if (isSelected__Q22UI10PushButtonCFv(self->controls[p * 2])) {
                    btn = self->controls[p * 2];
                } else if (isSelected__Q22UI10PushButtonCFv(self->controls[p * 2 + 1])) {
                    btn = self->controls[p * 2 + 1];
                } else {
                    s32 index = sInstance__Q22UI10SectionMgr->params->f164[p] != 2;
                    index += p * 2;
                    btn = self->controls[index];
                }
                self->v64(btn, p);
                selectFocus__Q22UI10PushButtonFv(btn);
                onButtonClick__Q32UI5Pages16MultiDriftSelectFRQ22UI10PushButtonUl(self, btn, p);
            }
        }
    }
}

struct LicenseData {
    u8 pad00[0x9158];
    s32 f9158[1];
    inline s32 getVal(s32 i) const { return f9158[i]; }
};

void onButtonClick__Q32UI5Pages16MultiDriftSelectFRQ22UI10PushButtonUl(MultiDriftSelect* self, UIControl* btn, s32 p) {
    if (btn->f240 == -100) {
        if (p == 0) {
            loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(self, btn, p);
        }
    } else {
        initHolders__Q22UI26ControlsManipulatorManagerFib(self->v70(), p, false);
        s32 id = btn->f240;
        s32 side = id % 2;
        s32 player = id / 2;
        SectionPad_setDriftType((u8*)sInstance__Q22UI10SectionMgr + 0x34, player, side == 0);
        if (p == 0) {
            u8* lic = getCurLicense();
            s32 val = 1;
            if (side == 0) val = 2;
            *(s32*)(lic + 0x9124) = val;
            notifyNewLicenseContent__Q22UI14RKSYSRequesterFv(sInstance__Q22UI10SectionMgr->f90);
        }
        s32 val = 1;
        if (side == 0) val = 2;
        sInstance__Q22UI10SectionMgr->params->f164[p] = val;
        UIControl* c = self->controls[id + ((side == 0) ? 1 : -1)];
        c->f80 = 1;
    }
    if (areAllPlayersActive__Q32UI5Pages4MenuFv(self)) {
        if (IsOnlineSection(sInstance__Q22UI10SectionMgr->curSection->f00)) {
            if (self->f6CC == -1) {
                self->f3E8 = -1;
                endStateAnimated__Q22UI4PageFlf(self, 0, getAnimationFrameSize__Q22UI10PushButtonCFv(btn));
            } else {
                MenuPage_requestChangeSection(self, self->f6CC, btn);
            }
        } else {
            LicenseData* lic = (LicenseData*)getCurLicense();
            s32 mode = spInstance__Q26System10RaceConfig->f1760;
            if ((mode == 1 || mode == 3) && lic->getVal(fn_1_350674()) == 1) {
                switch (spInstance__Q26System10RaceConfig->f1760) {
                case 3:
                    SectionParams_randomizeBattleArenas(sInstance__Q22UI10SectionMgr->params);
                    spInstance__Q26System10RaceConfig->f1758 = sInstance__Q22UI10SectionMgr->params->fFC;
                    MenuPage_requestChangeSection(self, 0x1b, btn);
                    return;
                case 1:
                    SectionParams_randomizeVSTracks(sInstance__Q22UI10SectionMgr->params);
                    spInstance__Q26System10RaceConfig->f1758 = sInstance__Q22UI10SectionMgr->params->f78;
                    MenuPage_requestChangeSection(self, 0x1a, btn);
                    return;
                }
            }
            if (spInstance__Q26System10RaceConfig->f1760 == 3) {
                loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x78, btn);
            } else {
                loadNextPageById__Q32UI5Pages4MenuFQ22UI6PageIdRQ22UI10PushButton(self, 0x6e, btn);
            }
        }
    }
}

void MultiDriftSelect_onExternalButtonSelect() {
}

void onButtonDeselect__Q32UI5Pages16MultiDriftSelectFRQ22UI10PushButtonUl() {
}

void onBackPress__Q32UI5Pages16MultiDriftSelectFUl(MultiDriftSelect* self, s32 p) {
    if (*((u8*)self->v70() + p * 0x5c + 0xa4) == 0) {
        initHolders__Q22UI26ControlsManipulatorManagerFib(self->v70(), p, true);
        self->controls[p * 2]->f80 = 0;
        self->controls[p * 2 + 1]->f80 = 0;
        playSound__Q22UI4PageFUlUl(self, 6, -1);
    } else if (p == 0) {
        loadPrevPageWithDelay__Q32UI5Pages4MenuFf(self, 0.0f);
    }
}

void MultiDriftSelect_onResume(MultiDriftSelect* self) {
    onResume__Q32UI5Pages4MenuFv(self);
    if (sInstance__Q22UI10SectionMgr->f0C == -1) {
        for (s32 i = 0; i < self->f4C; i++) {
            self->controls[i]->f80 = 0;
        }
        s32 count = GetLocalPlayerCount();
        for (u8 i = 0; i < count; i++) {
            initHolders__Q22UI26ControlsManipulatorManagerFib(self->v70(), i, true);
        }
    }
}


// 0x8084b984 (0x80B) | Pages::MultiDriftSelect::__dt
u32 MultiDriftSelect_destroy(u8* self, s32 flag) {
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

// 0x8084ba04 (0xCB) | Pages::MultiDriftSelect::GetRuntimeTypeInfo
u32 MultiDriftSelect_GetRuntimeTypeInfo() {
    return (u32)&typeInfo__Q32UI5Pages16MultiDriftSelect;
}

}

extern "C" {
u32 MultiDriftSelect_destroy(u8* self, s32 flag); void getTypeName__Q22UI4PageCFv(); void getNextPage__Q32UI5Pages4MenuCFv(); void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv(); void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf(); void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf(); void addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl();
void MultiDriftSelect_onInit(MultiDriftSelect* self); void onDispose__Q22UI4PageFv(); void MultiDriftSelect_onActivate(MultiDriftSelect* self); void onDeactivate__Q22UI4PageFv();
void beforeEntranceAnimations__Q32UI5Pages4MenuFv(); void afterEntranceAnimations__Q22UI4PageFv(); void beforeExitAnimations__Q32UI5Pages4MenuFv(); void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv(); void MultiDriftSelect_afterControlUpdate(MultiDriftSelect* self); void onUpdate__Q22UI4PageFv(); void MultiDriftSelect_onResume(MultiDriftSelect* self);
void onSectionChange__Q22UI4PageFv(); void vf5C__Q22UI4PageFv(); u32 MultiDriftSelect_GetRuntimeTypeInfo(); void MultiDriftSelect_onExternalButtonSelect();
u32 MultiDriftSelect_getActivePlayerBitfield(u8* self); u32 MultiDriftSelect_getPlayerBitfield(u8* self); u32 MultiDriftSelect_getManipulatorManager(u32 self); void selectExternObject__Q32UI5Pages4MenuFUl();
void selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton(); void onStartPress__Q32UI5Pages4MenuFUl(); void MultiDriftSelect_onControlsInitialized(); void* MultiDriftSelect_createExternalControl(MultiDriftSelect* self, s32 idx);
Container* MultiDriftSelect_createControl(MultiDriftSelect* self, s32 idx); void MultiDriftSelect_setButtonHandlers(u8* self, void* button); void getTextInfo__Q32UI5Pages4MenuFv(); void onMoviesActivate__Q32UI5Pages4MenuFUl();
void* __vt__Q32UI5Pages16MultiDriftSelect[] = {
    0, 0, (void*)MultiDriftSelect_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)MultiDriftSelect_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)MultiDriftSelect_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)MultiDriftSelect_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)MultiDriftSelect_onResume, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)MultiDriftSelect_GetRuntimeTypeInfo, (void*)MultiDriftSelect_onExternalButtonSelect, (void*)MultiDriftSelect_getActivePlayerBitfield, (void*)MultiDriftSelect_getPlayerBitfield,
    (void*)MultiDriftSelect_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)MultiDriftSelect_onControlsInitialized, (void*)MultiDriftSelect_createExternalControl, (void*)MultiDriftSelect_createControl, (void*)MultiDriftSelect_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
