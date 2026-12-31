#include <system/RaceConfig.hpp>
#include <ui/RuntimeTypeInfo.hpp>

struct Page {
    virtual void v08(); virtual void v0C(); virtual s32 v10(); virtual void v14();
    virtual void v18(); virtual void v1C(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2C(); virtual void v30(); virtual void v34();
    virtual void v38(); virtual void v3C(); virtual void v40(); virtual void v44();
    virtual void v48(); virtual void v4C(); virtual void v50(); virtual void v54();
    virtual void v58(); virtual void v5C();
    virtual const RuntimeTypeInfo* getRuntimeTypeInfo() const; // 0x60
};

struct Section {
    s32 sectionId;
    u8 pad04[0x1F4];
    u32 unk1F8;
};

struct SectionMgr {
    Section* curSection;
    u8 pad04[0x30];
    u8 field34[0x64];
};

extern "C" {
extern SectionMgr* sInstance__Q22UI10SectionMgr;
extern RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu;
RuntimeTypeInfo typeInfo__Q32UI5Pages18MissionDriftSelect(&typeInfo__Q32UI5Pages4Menu);
void SectionPad_setDriftType(void*, s32, s32);
void createMoviePlayer__Q22UI7SectionFv(Section*);
void onInit__Q32UI5Pages4MenuFv(u32);
void onActivate__Q32UI5Pages4MenuFv(u32);
void MenuPage_requestChangeSection(u32, s32, u32);
void addControl__Q22UI4PageFlPQ22UI9UIControlUl(u32, s32, u32, u32);
void load__Q22UI10PushButtonFPCcPCcPCcUlbb(u32, const char*, const char*, const char*, u32, u32, u32);
void load__Q22UI20MessageWindowControlFPCcPCcPCc(u32, const char*, const char*, const char*);
void setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info(u32, u32, u32);
void cropMovie__Q22UI15LayoutUIControlFPCcffff(u32, const char*, f32, f32, f32, f32);
void setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(u32, u32, u32);
void loadPrevPageWithDelay__Q32UI5Pages4MenuFf(u32, f32);
void loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton(u32, u32);
void Menu_loadMovies(u32, const void*, s32);
void Menu_unloadMovies(u32);
u8* getPageById__Q32UI5Pages24MissionInformationPromptFQ22UI6PageId(s32);
void PushButton_setFrontHandler(u32, u32, u32);
void PushButton_setSelectHandler(u32, u32);
void PushButton_setDeselectHandler(u32, u32);
void __dt__Q22UI20MessageWindowControlFv(u32, s32);
void __dt__Q22UI10PushButtonFv(u32, u32);
void __dt__Q22UI26ControlsManipulatorManagerFv(u32, s32);
void __dt__Q22UI4PageFv(u32, u32);
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q32UI5Pages4MenuCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void beforeEntranceAnimations__Q32UI5Pages4MenuFv();
void afterEntranceAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q32UI5Pages4MenuFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onResume__Q32UI5Pages4MenuFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
void selectExternObject__Q32UI5Pages4MenuFUl();
void selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton();
void onStartPress__Q32UI5Pages4MenuFUl();
void onControlsInitialized__Q32UI5Pages4MenuFv();
void getTextInfo__Q32UI5Pages4MenuFv();
void onMoviesActivate__Q32UI5Pages4MenuFUl();
}

static const u32 msgIds[] = { 0xD17, 0xD16 };
static const char* const thpNames[] = { "thp/button/drift_select.thp" };
static const f32 cropStep = 0.5f;
static const f32 cropZero = 0.0f;
static const f32 cropOne = 1.0f;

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

// 0x80843cf0 (0x110B)
Page* fn_1_33393C(s32 id) {
    Page* p = *(Page**)((u8*)sInstance__Q22UI10SectionMgr->curSection + id * 4 + 8);
    p = castPage(p, &typeInfo__Q32UI5Pages4Menu);
    return castPage(p, &typeInfo__Q32UI5Pages18MissionDriftSelect);
}

// 0x80843e00 (0x70B)
void fn_1_333A4C(u8* self) {
    *(u32*)(self + 0x6BC) = 1;
    *(u32*)(self + 0x6C0) = 1;
    createMoviePlayer__Q22UI7SectionFv(sInstance__Q22UI10SectionMgr->curSection);
    if (sInstance__Q22UI10SectionMgr->curSection->sectionId == 0x4A)
        *(s32*)(self + 0x3EC) = 0x6C;
    onInit__Q32UI5Pages4MenuFv((u32)self);
}

// 0x80843e70 (0x8CB)
u32 fn_1_333ABC(u8* self, s32 id) {
    u8* sub = self + 0x6C4;
    u32 p = (u32)sub;
    if (sub != 0)
        p += 0x18;
    addControl__Q22UI4PageFlPQ22UI9UIControlUl((u32)self, id, p, 0);
    s32 old = *(s32*)(self + 0x654);
    *(s32*)(self + 0x654) = old + 1;
    u32 mask = *(u32*)(self + 0x6BC);
    load__Q22UI10PushButtonFPCcPCcPCcUlbb((u32)(sub + 0x18), "button", "PadEasy", "ButtonPadMR", mask, 0, 0);
    if (sub != 0)
        sub += 0x18;
    return (u32)sub;
}

// 0x80843efc (0x70B)
u8* fn_1_333B48(u8* self) {
    s32 id = *(s32*)(self + 0x654);
    *(s32*)(self + 0x654) = id + 1;
    addControl__Q22UI4PageFlPQ22UI9UIControlUl((u32)self, id, (u32)(self + 0x934), 0);
    load__Q22UI20MessageWindowControlFPCcPCcPCc((u32)(self + 0x934), "message_window", "MessageWindowHalf", "MessageWindowHalfMRPad");
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info((u32)(self + 0x934), 0, 0);
    return self + 0x934;
}

// 0x80843f6c (0xE4B)
void fn_1_333BB8(u8* self) {
    onActivate__Q32UI5Pages4MenuFv((u32)self);
    const char* name = thpNames[0];
    Menu_loadMovies((u32)self, &name, 1);
    s32 v = *(s32*)(self + 0x930) - 1;
    cropMovie__Q22UI15LayoutUIControlFPCcffff((u32)(self + 0x6DC), "black_base", cropStep * (f32)v, cropStep * (f32)(v + 1), cropZero, cropOne);
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info((u32)(self + 0x6DC), 0xCEB - v, 0);
    *(s32*)(self + 0x91C) = v;
    setMessage__Q22UI15LayoutUIControlFUlPCQ32UI4Text4Info((u32)(self + 0x934), 0xE79 - v, 0);
}

// 0x80844050 (0x4B)
void fn_1_333C9C() {
}

// 0x80844054 (0xE4B)
void onButtonClick__Q32UI5Pages18MissionDriftSelectFRQ22UI10PushButtonUl(u8* self, u8* btn) {
    SectionPad_setDriftType(sInstance__Q22UI10SectionMgr->field34, 0, *(s32*)(btn + 0x240) == 1);
    s32 id = *(s32*)(btn + 0x240);
    if ((u32)id > 1) {
        if (id == -0x64) {
            loadPrevPage__Q32UI5Pages4MenuFRQ22UI10PushButton((u32)self, (u32)btn);
        }
        return;
    }
    s32 v = 0;
    if (sInstance__Q22UI10SectionMgr->curSection->unk1F8 != 0) {
        v = *(s32*)(getPageById__Q32UI5Pages24MissionInformationPromptFQ22UI6PageId(0x7C) + 0x83C);
    }
    if (v == 7) {
        System::RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode = System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO;
        MenuPage_requestChangeSection((u32)self, 0x1C, (u32)btn);
    } else {
        MenuPage_requestChangeSection((u32)self, 0x2C, (u32)btn);
    }
}

// 0x80844138 (0x38B)
void fn_1_333D84(u8* self, u8* arg) {
    s32 v = *(s32*)(arg + 0x240);
    if (v == -100)
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(*(u32*)(self + 0x2BC), 0, 0);
    else
        setMessage__Q22UI23CtrlMenuInstructionTextFlPCQ32UI4Text4Info(*(u32*)(self + 0x2BC), msgIds[v], 0);
}

// 0x80844170 (0x4B)
void onButtonDeselect__Q32UI5Pages18MissionDriftSelectFRQ22UI10PushButtonUl() {
}

// 0x80844174 (0xCB) | Pages::Menu::UnloadVideoSource
void onBackPress__Q32UI5Pages18MissionDriftSelectFUl(u32 self) {
    loadPrevPageWithDelay__Q32UI5Pages4MenuFf(self, cropZero);
}

// 0x80844180 (0x4B)
void fn_1_333DCC(u32 self) {
    Menu_unloadMovies(self);
}

// 0x80844184 (0x8B)
u32 fn_1_333DD0(u8* self) {
    return *(u32*)(self + 0x6C0);
}

// 0x8084418c (0x8B)
u32 fn_1_333DD8(u8* self) {
    return *(u32*)(self + 0x6BC);
}

// 0x80844194 (0x5CB)
void fn_1_333DE0(u8* self, u32 button) {
    PushButton_setFrontHandler(button, (u32)(self + 0x658), 0);
    PushButton_setSelectHandler(button, (u32)(self + 0x66C));
    PushButton_setDeselectHandler(button, (u32)(self + 0x680));
}

// 0x808441f0 (0x8B)
u32 fn_1_333E3C(u32 self) {
    return self + 0x430;
}

// 0x808441f8 (0xA0B)
u32 fn_1_333E44(u8* self, s32 flag) {
    if (self != 0) {
        __dt__Q22UI20MessageWindowControlFv((u32)(self + 0x934), -1);
        u8* sub = self + 0x6C4;
        if (sub != 0)
            __dt__Q22UI10PushButtonFv((u32)(sub + 0x18), 0);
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

// 0x80844298 | Pages::MissionDriftSelect::GetRuntimeTypeInfo
const RuntimeTypeInfo* fn_1_333EE4() {
    return &typeInfo__Q32UI5Pages18MissionDriftSelect;
}

void* __vt__Q32UI5Pages18MissionDriftSelect[] = {
    0, 0, (void*)fn_1_333E44, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)fn_1_333A4C, (void*)onDispose__Q22UI4PageFv,
    (void*)fn_1_333BB8, (void*)fn_1_333DCC, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)fn_1_333C9C,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)fn_1_333EE4, (void*)fn_1_333D84, (void*)fn_1_333DD8, (void*)fn_1_333DD0,
    (void*)fn_1_333E3C, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)fn_1_333ABC, (void*)fn_1_333B48, (void*)fn_1_333DE0,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};

}
