// Page that is shown while the next live race of other players is being prepared.
// Class layouts adapted from Pulsar (MIT License, Copyright (c) 2023 MelgMKW)

#include <system/RaceManager.hpp>

struct TypeInfo {
    TypeInfo(const TypeInfo* parentType) : parent(parentType) {}

    const TypeInfo* parent;

    bool isDerivedFrom(const TypeInfo* other) const {
        for (const TypeInfo* type = this; type != 0; type = type->parent) {
            if (type == other) {
                return true;
            }
        }
        return false;
    }
};
namespace UI {

namespace Text {
struct Info;
}

struct UIControl {
    void* vtable;  // 0x00
    u8 pad04[0x78];
    f32 depth;     // 0x7c
    bool isHidden; // 0x80
    u8 pad81[0x17];
}; // 0x98

struct LayoutUIControl : UIControl {
    void setMessage(u32 message, const Text::Info* info);

    u8 animator[0xdc]; // 0x98
}; // 0x174

struct ManipulatorManager {
    virtual void v08();
    virtual void v0c();
    virtual void setGlobalHandlers(s32 arg0, s32 arg1);

    u8 pad04[0xc];
}; // 0x10

enum SectionId { SECTION_NONE = -1 };

struct Page {
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void changeSectionBySceneChange(s32 section, s32 animation, f32 delay);
    virtual void v20();
    virtual void addPageLayer(s32 page, u32 flags);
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
    virtual const TypeInfo* getTypeInfo() const;

    void initControlGroup(s32 count);
    void addControl(s32 index, UIControl* control, u32 flags);
    void setManipulatorManager(ManipulatorManager* manager);
    void setTransitionSound(u32 entrance, u32 exit);
    void playSound(u32 sound, u32 player);
    void endState();
    void endExitState();
    void endStateAnimated(s32 direction, f32 delay);

    u32 pageId;     // 0x04
    s32 state;      // 0x08
    u8 pad0c[0x10];
    s32 stateTimer; // 0x1c
    s32 totalTimer; // 0x20
    u8 pad24[0x20];
}; // 0x44
struct Section {
    s32 id; // 0x00
};

struct SectionMgr {
    s32 getSectionId() const { return currentSection->id; }

    Section* currentSection; // 0x00

    static SectionMgr* sInstance;
};

} // namespace UI

struct LiveViewWaitingPage : UI::Page {
    UI::LayoutUIControl busySymbol;      // 0x044
    UI::LayoutUIControl messageWindow;   // 0x1b8
    UI::LayoutUIControl background;      // 0x32c
    UI::ManipulatorManager inputManager; // 0x4a0
}; // 0x4b0

extern "C" {
extern const TypeInfo typeInfo__Q22UI4Page;
extern TypeInfo typeInfo__Q32UI5Pages15LiveViewWaiting; // LiveViewWaitingPage
extern void* sInstance__Q25Audio12SinglePlayer; // sound manager
extern void* lbl_1_bss_4C4C; // music manager

extern void* __vt__Q32UI5Pages15LiveViewWaiting[];

void __ct__Q22UI15LayoutUIControlFv(void*);
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void __ct__Q22UI4PageFv(void*);
void __dt__Q22UI4PageFv(void*, s32);
void __dl__FPv(void*);
void __ct__Q22UI18ManipulatorManagerFv(void*);
void __dt__Q22UI18ManipulatorManagerFv(void*, s32);
void __ct__Q22UI29MessageWindowControlScaleFadeFv(void*);
void __dt__Q22UI29MessageWindowControlScaleFadeFv(void*, s32);
void __ct__Q22UI26BlackBackControlForMessageFv(void*);
void __dt__Q22UI26BlackBackControlForMessageFv(void*, s32);
void load__Q22UI26BlackBackControlForMessageFPCcPCcPCc(UI::LayoutUIControl*, const char* folder, const char* file, const char* variant);
void __ct__Q22UI10BusySymbolFv(void*);
void __dt__Q22UI10BusySymbolFv(void*, s32);
void load__Q22UI10BusySymbolFPCcPCcPCc(UI::LayoutUIControl*, const char* folder, const char* file, const char* variant);
void load__Q22UI20MessageWindowControlFPCcPCcPCc(UI::LayoutUIControl*, const char* folder, const char* file, const char* variant);
void playSound__Q25Audio12SinglePlayerFUls(void* manager, s32 sound, s32 arg);
void fn_1_1E9AC4(void* manager, s32 track, s32 frames, f32 volume);

void getTypeName__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void onActivate__Q22UI4PageFv();
void onDeactivate__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();

// LiveViewWaitingPage constructor
LiveViewWaitingPage* __ct__Q32UI5Pages15LiveViewWaitingFv(LiveViewWaitingPage* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = __vt__Q32UI5Pages15LiveViewWaiting;
    __ct__Q22UI10BusySymbolFv(&self->busySymbol);
    __ct__Q22UI29MessageWindowControlScaleFadeFv(&self->messageWindow);
    __ct__Q22UI26BlackBackControlForMessageFv(&self->background);
    __ct__Q22UI18ManipulatorManagerFv(&self->inputManager);
    return self;
}

// LiveViewWaitingPage destructor
LiveViewWaitingPage* __dt__Q32UI5Pages15LiveViewWaitingFv(LiveViewWaitingPage* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI18ManipulatorManagerFv(&self->inputManager, -1);
        __dt__Q22UI26BlackBackControlForMessageFv(&self->background, -1);
        __dt__Q22UI29MessageWindowControlScaleFadeFv(&self->messageWindow, -1);
        __dt__Q22UI10BusySymbolFv(&self->busySymbol, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// LiveViewWaitingPage::onInit
void onInit__Q32UI5Pages15LiveViewWaitingFv(LiveViewWaitingPage* self) {
    self->inputManager.setGlobalHandlers(0, 0);
    self->setManipulatorManager(&self->inputManager);
    self->initControlGroup(3);
    self->addControl(0, &self->busySymbol, 0);
    load__Q22UI10BusySymbolFPCcPCcPCc(&self->busySymbol, "message_window", "BusySymbol", "BusySymbol");
    self->addControl(1, &self->messageWindow, 0);
    load__Q22UI20MessageWindowControlFPCcPCcPCc(&self->messageWindow, "message_window", "MessageWindow", "MessageWindowPopup");
    self->addControl(2, &self->background, 0);
    load__Q22UI26BlackBackControlForMessageFPCcPCcPCc(&self->background, "game_image", "HideBack", "HideBack");
    self->background.depth = -1.0f;
    self->messageWindow.setMessage(0x10cd, 0);
}

// LiveViewWaitingPage::afterCalc
void afterControlUpdate__Q32UI5Pages15LiveViewWaitingFv(LiveViewWaitingPage* self) {
    if (self->state != 4) {
        return;
    }
    if (self->stateTimer <= 60) {
        return;
    }
    if (System::RaceManager::spInstance->spectatorMode) {
        return;
    }
    self->endStateAnimated(-1, 0.0f);
}

// LiveViewWaitingPage::getNextPage
s32 getNextPage__Q32UI5Pages15LiveViewWaitingCFv() {
    s32 section = UI::SectionMgr::sInstance->getSectionId();
    if (section >= 0x6a && 0x6b >= section) goto versus;
    if (section >= 0x6e && 0x6f >= section) goto battle;
    goto none;
versus:
    return 0x49;
battle:
    return 0x4a;
none:
    return -1;
}

// LiveViewWaitingPage::beforeExitAnimations
void beforeExitAnimations__Q32UI5Pages15LiveViewWaitingFv() {
    playSound__Q25Audio12SinglePlayerFUls(sInstance__Q25Audio12SinglePlayer, 0xcf, 0);
    fn_1_1E9AC4(lbl_1_bss_4C4C, 3, 30, 1.0f);
}

// LiveViewWaitingPage::beforeEntranceAnimations
void beforeEntranceAnimations__Q32UI5Pages15LiveViewWaitingFv(LiveViewWaitingPage* self) {
    self->playSound(0x1e, -1);
    playSound__Q25Audio12SinglePlayerFUls(sInstance__Q25Audio12SinglePlayer, 0xcf, 0);
    fn_1_1E9AC4(lbl_1_bss_4C4C, 3, 0, 0.4f);
}

// LiveViewWaitingPage::afterExitAnimations
void afterExitAnimations__Q32UI5Pages15LiveViewWaitingFv(LiveViewWaitingPage* self) {
    self->playSound(0x1f, -1);
}

// LiveViewWaitingPage::getTypeInfo
const void* GetRuntimeTypeInfo__Q32UI5Pages15LiveViewWaitingCFv() {
    return &typeInfo__Q32UI5Pages15LiveViewWaiting;
}

void* __vt__Q32UI5Pages15LiveViewWaiting[] = {
    0, 0, (void*)__dt__Q32UI5Pages15LiveViewWaitingFv, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages15LiveViewWaitingCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)onInit__Q32UI5Pages15LiveViewWaitingFv, (void*)onDispose__Q22UI4PageFv,
    (void*)onActivate__Q22UI4PageFv, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q32UI5Pages15LiveViewWaitingFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages15LiveViewWaitingFv, (void*)afterExitAnimations__Q32UI5Pages15LiveViewWaitingFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q32UI5Pages15LiveViewWaitingFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)GetRuntimeTypeInfo__Q32UI5Pages15LiveViewWaitingCFv, 0,
};

TypeInfo typeInfo__Q32UI5Pages15LiveViewWaiting(&typeInfo__Q22UI4Page);
}
