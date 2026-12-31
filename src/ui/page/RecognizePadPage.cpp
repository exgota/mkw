// The pages that open when a controller is missing or was swapped for another kind: one for the menus, one for local
// races and one for online races.
// Class layouts and names from Pulsar (MIT, Copyright (c) 2023 MelgMKW).
#include <rk_types.h>
#include <host_system/RKSystem.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/PadControl.hpp>
#include <ui/page/System/RecognizePad.hpp>
#include <ui/section/SectionMgr.hpp>

using nw4r::ut::detail::RuntimeTypeInfo;
using System::RKSystem;
using UI::BlackBackControlForMessage;
using UI::ManipulatorManager;
using UI::PadControl;
using UI::Page;
using UI::PageState;
using UI::RecognizePadWindow;
using UI::SectionMgr;
using UI::SectionPad;
using UI::STATE_ACTIVE;
using UI::STATE_ENTERING;
using UI::STATE_EXITING;
using UI::Pages::RecognizePad;

enum {
    REQUEST_ANY_PAD,   // connect a controller
    REQUEST_OTHER_PAD, // the kind of controller has changed
};

static inline void setVtable(void* object, void** vtable) {
    *(void***)object = vtable;
}

extern "C" {
void __ct__Q32UI5Pages10SystemPageFv(void*);
void __dt__Q32UI5Pages10SystemPageFv(void*, int);
void __ct__Q22UI10PadControlFv(PadControl*);
void __dt__Q22UI10PadControlFv(PadControl*, int);
void __ct__Q22UI18RecognizePadWindowFv(RecognizePadWindow*);
void __dt__Q22UI18RecognizePadWindowFv(RecognizePadWindow*, int);
void __ct__Q22UI26BlackBackControlForMessageFv(BlackBackControlForMessage*);
void __dt__Q22UI26BlackBackControlForMessageFv(BlackBackControlForMessage*, int);
void fn_1_1E9AC4(void*, s32, f32, s32); // fades the volume of a sound stream
extern void* lbl_1_bss_4C4C; // sound manager
void SectionPad_setPadDisconnected(SectionPad*, s32);
void SectionPad_disconnectPad(SectionPad*, s32);
void SectionPad_resetPadsStatus(SectionPad*);
s32 SectionPad_getFirstDeactivatedPad(SectionPad*);
s32 SectionPad_hasControllerChanged(s32 newPadId, s32 oldPadId);
// Community symbol name has FUc (u8), but original callers pass s32 without masking.
void requestPad__Q22UI10SectionPadFUc(SectionPad*, s32);
extern void* lbl_1_data_8880[];
extern void* lbl_1_data_88EC[];
extern void* lbl_1_data_8958[];
extern void* lbl_1_data_89C4[];
extern const RuntimeTypeInfo typeInfo__Q22UI4Page;
extern const RuntimeTypeInfo typeInfo__Q32UI5Pages12RecognizePad(&typeInfo__Q22UI4Page);
extern const RuntimeTypeInfo lbl_1_bss_472C(&typeInfo__Q32UI5Pages12RecognizePad);
extern const RuntimeTypeInfo lbl_1_bss_4730(&typeInfo__Q32UI5Pages12RecognizePad);
extern const RuntimeTypeInfo typeInfo__Q32UI5Pages20RecognizePadWifiRace(&typeInfo__Q32UI5Pages12RecognizePad);
extern char lbl_1_data_8A30[];
extern char lbl_1_data_8A4C[];
extern char lbl_1_data_8A70[];
}

static inline PageState getState(const Page* page) {
    return page->mCurrentState;
}

static inline Page* getVisiblePage() {
    return SectionMgr::sInstance->mCurSection->getTopLayerPage();
}

static inline bool isPageActive(const Page* page) {
    return page->mCurrentState == STATE_ACTIVE && !page->mUpdateState;
}

// Whether a player lost the controller while a page is open.
static inline bool isPadMissing() {
    return SectionPad_getFirstDeactivatedPad(&SectionMgr::sInstance->pad) != -1 && getVisiblePage() != 0;
}

static inline void resetManipulators(Page* page) {
    if (page != 0) {
        page->mManipulatorManager->onReset();
    }
}

extern "C" {
// RecognizePad::RecognizePad
RecognizePad* RecognizePadPage_construct(RecognizePad* self) {
    __ct__Q32UI5Pages10SystemPageFv(self);
    setVtable(self, lbl_1_data_89C4);
    __ct__Q22UI10PadControlFv(&self->padControl);
    __ct__Q22UI18RecognizePadWindowFv(&self->mRecognizePadWindow);
    __ct__Q22UI26BlackBackControlForMessageFv(&self->mBackground);
    self->mHudSlotId = 0;
    return self;
}

// RecognizePad::~RecognizePad
RecognizePad* RecognizePadPage_destroy(RecognizePad* self, int del) {
    if (self != 0) {
        __dt__Q22UI26BlackBackControlForMessageFv(&self->mBackground, -1);
        __dt__Q22UI18RecognizePadWindowFv(&self->mRecognizePadWindow, -1);
        __dt__Q22UI10PadControlFv(&self->padControl, -1);
        __dt__Q32UI5Pages10SystemPageFv(self, 0);
        if (del > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// RecognizePad::onInit
void RecognizePadPage_onInit(RecognizePad* self) {
    self->initControlGroup(2);
    self->addControl(0, &self->mRecognizePadWindow, 0);
    self->mRecognizePadWindow.load("pad_recognize", "RecognizePadWindow", "RecognizePadWindow");
    self->addControl(1, &self->mBackground, 0);
    self->mBackground.load("message_window", "BlackBack", "SystemBlackBack");
    self->mBackground.mDrawPriority = -1.0f;
    self->mRecognizePadWindow.initControlGroup(1);
    self->mRecognizePadWindow.addControl(0, &self->padControl);
    self->padControl.load("pad_recognize", "RecognizePad", "RecognizePad", 0, false, 0, 0);
    self->padControl.setRootPane("icon_set_null");
}

// RecognizePad::onActivate
void RecognizePadPage_onActivate(RecognizePad* self) {
    SectionMgr::sInstance->mCurSection->mHidepointer = true;
    Page* page = getVisiblePage();
    resetManipulators(page);
    SectionPad* pads = &SectionMgr::sInstance->pad;
    SectionPad_resetPadsStatus(pads);
    self->mHudSlotId = SectionPad_getFirstDeactivatedPad(pads);
    self->padID = pads->getCurrentID(self->mHudSlotId);
    if (page != 0) {
        self->mIsMultiplayer = page->mManipulatorManager->mIsMultiplayer;
    } else {
        self->mIsMultiplayer = false;
    }
}

// RecognizePad::onDeactivate
void RecognizePadPage_onDeactivate(RecognizePad* self) {
    resetManipulators(getVisiblePage());
    SectionMgr::sInstance->mCurSection->mHidepointer = false;
}

// RecognizePad::afterControlUpdate
void RecognizePadPage_afterControlUpdate(RecognizePad* self) {
    SectionPad* pads = &SectionMgr::sInstance->pad;
    if (self->mCurrentState == STATE_ACTIVE && pads->hasAController(self->mHudSlotId)) {
        self->padControl.setPadID(pads->getCurrentID(self->mHudSlotId));
        self->padControl.registerPad();
        self->endStateAnimated(0, 120.0f);
        self->playSound(0x20, self->mHudSlotId);
    }
}

// RecognizePad::beforeEntranceAnimations
void RecognizePadPage_beforeEntranceAnimations(RecognizePad* self) {
    self->playSound(0x1e, -1);
    fn_1_1E9AC4(lbl_1_bss_4C4C, 5, 0.4f, 30);
}

// RecognizePad::afterExitAnimations
void RecognizePadPage_afterExitAnimations(RecognizePad* self) {
    self->playSound(0x1f, -1);
    fn_1_1E9AC4(lbl_1_bss_4C4C, 5, 1.0f, 10);
}

static inline bool isFading() {
    return static_cast<EGG::Fader*>(RKSystem::spInstance->mSceneMgr->getCurrentFader())->getStatus() != EGG::Fader::ESTATUS_HIDDEN;
}

// RecognizePad::checkForConditions
bool RecognizePadPage_checkForConditions(RecognizePad* self) {
    bool isOpen = false;
    bool isAllowed = false;
    bool isPageReady = false;
    if (isPadMissing() && isPageActive(getVisiblePage())) {
        isPageReady = true;
    }
    if (isPageReady && SectionMgr::sInstance->mFadeSceneAction == SectionMgr::SCENE_ACTION_NONE) {
        isAllowed = true;
    }
    if (isAllowed && !isFading()) {
        isOpen = true;
    }
    return isOpen;
}

// RecognizePad::isVisible
bool RecognizePadPage_isVisible(RecognizePad* self) {
    switch (getState(self)) {
    case STATE_ENTERING:
    case STATE_ACTIVE:
    case STATE_EXITING:
        return true;
    }
    return false;
}

// RecognizePadMenu::RecognizePadMenu
RecognizePad* __ct__Q32UI5Pages16RecognizePadMenuFv(RecognizePad* self) {
    RecognizePadPage_construct(self);
    setVtable(self, lbl_1_data_8958);
    return self;
}

// RecognizePadMenu::~RecognizePadMenu
RecognizePad* RecognizePadMenuPage_destroy(RecognizePad* self, int del) {
    if (self != 0) {
        RecognizePadPage_destroy(self, 0);
        if (del > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// RecognizePadMenu::beforeEntranceAnimations
void RecognizePadMenuPage_beforeEntranceAnimations(RecognizePad* self) {
    if ((s32)self->mHudSlotId == -1) {
        self->endState();
        return;
    }
    s32 newPadId = SectionMgr::sInstance->pad.getNewID(self->mHudSlotId);
    self->padControl.setParams(self->mHudSlotId, self->mIsMultiplayer, 0);
    if (SectionPad_hasControllerChanged(newPadId, self->padID)) {
        self->unk_0x4bc = REQUEST_OTHER_PAD;
        self->mRecognizePadWindow.setMessage(0x26ad, 0);
        self->padControl.setPadID(newPadId);
    } else {
        self->unk_0x4bc = REQUEST_ANY_PAD;
        self->mRecognizePadWindow.setMessage(0x26ac, 0);
        self->padControl.setPadID(self->padID);
    }
    RecognizePadPage_beforeEntranceAnimations(self);
}

// RecognizePadMenu::afterEntranceAnimations
void fn_1_10C36C(RecognizePad* self) {
    if ((s32)self->mHudSlotId == -1) {
        self->endStateAnimated(-1, 0.0f);
        return;
    }
    SectionPad* pads = &SectionMgr::sInstance->pad;
    switch (self->unk_0x4bc) {
    case REQUEST_OTHER_PAD:
        SectionPad_setPadDisconnected(pads, self->mHudSlotId);
        break;
    case REQUEST_ANY_PAD:
        requestPad__Q22UI10SectionPadFUc(pads, self->mHudSlotId);
        break;
    }
}

// RecognizePadMenu::beforeExitAnimations
void fn_1_10C3B8(RecognizePad* self) {
    if ((s32)self->mHudSlotId == -1) {
        self->endExitState();
    }
}

// RecognizePadMenu::afterExitAnimations
void RecognizePadMenuPage_afterExitAnimations(RecognizePad* self) {
    RecognizePadPage_afterExitAnimations(self);
}

// RecognizePadMenu::beforeControlUpdate
void RecognizePadMenuPage_beforeControlUpdate(RecognizePad* self) {
    SectionPad* pads = &SectionMgr::sInstance->pad;
    s32 newPadId = pads->getNewID(self->mHudSlotId);
    if (self->unk_0x4bc == REQUEST_OTHER_PAD && !(self->mCurrentState != STATE_ENTERING && self->mCurrentState != STATE_ACTIVE)
        && !SectionPad_hasControllerChanged(newPadId, self->padID)) {
        self->unk_0x4bc = REQUEST_ANY_PAD;
        self->mRecognizePadWindow.setMessage(0x26ac, 0);
        if (self->mCurrentState == STATE_ACTIVE) {
            requestPad__Q22UI10SectionPadFUc(pads, self->mHudSlotId);
        }
    }
}

// RecognizePadMenu::isDvdEnabled
bool RecognizePadMenuPage_isDVDEnabled(RecognizePad* self) {
    return self->unk_0x4bc != REQUEST_ANY_PAD;
}

// RecognizePadLocalRace::RecognizePadLocalRace
RecognizePad* __ct__Q32UI5Pages21RecognizePadLocalRaceFv(RecognizePad* self) {
    RecognizePadPage_construct(self);
    setVtable(self, lbl_1_data_88EC);
    return self;
}

// RecognizePadLocalRace::~RecognizePadLocalRace
RecognizePad* fn_1_10C534(RecognizePad* self, int del) {
    if (self != 0) {
        RecognizePadPage_destroy(self, 0);
        if (del > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// RecognizePadLocalRace::onActivate
void fn_1_10C5B8(RecognizePad* self) {
    SectionMgr::sInstance->mCurSection->mControllerDcPause = true;
    RecognizePadPage_onActivate(self);
}

// RecognizePadLocalRace::onDeactivate
void fn_1_10C68C(RecognizePad* self) {
    RecognizePadPage_onDeactivate(self);
    SectionMgr::sInstance->mCurSection->mControllerDcPause = false;
}

// RecognizePadLocalRace::beforeEntranceAnimations
void fn_1_10C6F4(RecognizePad* self) {
    if ((s32)self->mHudSlotId == -1) {
        self->endState();
        return;
    }
    s32 newPadId = SectionMgr::sInstance->pad.getNewID(self->mHudSlotId);
    self->padControl.setParams(self->mHudSlotId, self->mIsMultiplayer, 0);
    self->padControl.setPadID(self->padID);
    if (SectionPad_hasControllerChanged(newPadId, self->padID)) {
        self->unk_0x4bc = REQUEST_OTHER_PAD;
        self->mRecognizePadWindow.setMessage(0x26ae, 0);
    } else {
        self->unk_0x4bc = REQUEST_ANY_PAD;
        self->mRecognizePadWindow.setMessage(0x26ac, 0);
    }
    RecognizePadPage_beforeEntranceAnimations(self);
}

// RecognizePadLocalRace::afterEntranceAnimations
void fn_1_10C7E0(RecognizePad* self) {
    if ((s32)self->mHudSlotId == -1) {
        self->endStateAnimated(-1, 0.0f);
        return;
    }
    SectionPad* pads = &SectionMgr::sInstance->pad;
    switch (self->unk_0x4bc) {
    case REQUEST_OTHER_PAD:
        SectionPad_disconnectPad(pads, self->mHudSlotId);
        break;
    case REQUEST_ANY_PAD:
        SectionPad_disconnectPad(pads, self->mHudSlotId);
        break;
    }
}

// RecognizePadLocalRace::beforeExitAnimations
void fn_1_10C82C(RecognizePad* self) {
    if ((s32)self->mHudSlotId == -1) {
        self->endExitState();
    }
}

// RecognizePadLocalRace::afterExitAnimations
void fn_1_10C840(RecognizePad* self) {
    RecognizePadPage_afterExitAnimations(self);
}

// RecognizePadLocalRace::beforeControlUpdate
void fn_1_10C884(RecognizePad* self) {
    SectionPad* pads = &SectionMgr::sInstance->pad;
    s32 newPadId = pads->getNewID(self->mHudSlotId);
    if (!(self->mCurrentState != STATE_ENTERING && self->mCurrentState != STATE_ACTIVE)) {
        switch (self->unk_0x4bc) {
        case REQUEST_OTHER_PAD:
            if (!SectionPad_hasControllerChanged(newPadId, self->padID)) {
                self->unk_0x4bc = REQUEST_ANY_PAD;
                self->mRecognizePadWindow.setMessage(0x26ac, 0);
                if (self->mCurrentState == STATE_ACTIVE) {
                    SectionPad_disconnectPad(pads, self->mHudSlotId);
                }
            }
            break;
        case REQUEST_ANY_PAD:
            if ((self->padID == 0 || newPadId != self->padID) && pads->hasAController(self->mHudSlotId)) {
                SectionPad_disconnectPad(pads, self->mHudSlotId);
            }
            break;
        }
    }
}

// RecognizePadLocalRace::isDvdEnabled
bool fn_1_10C970(RecognizePad* self) {
    return (self->padID & 0xf) != 4;
}

// RecognizePadWifiRace::RecognizePadWifiRace
RecognizePad* __ct__Q32UI5Pages20RecognizePadWifiRaceFv(RecognizePad* self) {
    RecognizePadPage_construct(self);
    setVtable(self, lbl_1_data_8880);
    return self;
}

// RecognizePadWifiRace::~RecognizePadWifiRace
RecognizePad* fn_1_10C9F4(RecognizePad* self, int del) {
    if (self != 0) {
        RecognizePadPage_destroy(self, 0);
        if (del > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// RecognizePadWifiRace::onActivate
void fn_1_10CA78(RecognizePad* self) {
    SectionMgr::sInstance->pad.applyPads();
    RecognizePadPage_onActivate(self);
}

// RecognizePadWifiRace::beforeEntranceAnimations
void fn_1_10CB4C(RecognizePad* self) {
    if ((s32)self->mHudSlotId == -1) {
        self->endState();
        return;
    }
    s32 newPadId = SectionMgr::sInstance->pad.getNewID(self->mHudSlotId);
    self->padControl.setParams(self->mHudSlotId, self->mIsMultiplayer, 0);
    self->padControl.setPadID(self->padID);
    if (SectionPad_hasControllerChanged(newPadId, self->padID)) {
        self->unk_0x4bc = REQUEST_OTHER_PAD;
        self->mRecognizePadWindow.setMessage(0x26af, 0);
    } else {
        self->unk_0x4bc = REQUEST_ANY_PAD;
        self->mRecognizePadWindow.setMessage(0x26ac, 0);
    }
    RecognizePadPage_beforeEntranceAnimations(self);
}

// RecognizePadWifiRace::afterEntranceAnimations
void fn_1_10CC38(RecognizePad* self) {
    if ((s32)self->mHudSlotId == -1) {
        self->endStateAnimated(-1, 0.0f);
        return;
    }
    SectionPad* pads = &SectionMgr::sInstance->pad;
    switch (self->unk_0x4bc) {
    case REQUEST_OTHER_PAD:
        SectionPad_disconnectPad(pads, self->mHudSlotId);
        break;
    case REQUEST_ANY_PAD:
        SectionPad_disconnectPad(pads, self->mHudSlotId);
        break;
    }
}

// RecognizePadWifiRace::beforeExitAnimations
void fn_1_10CC84(RecognizePad* self) {
    if ((s32)self->mHudSlotId == -1) {
        self->endExitState();
    }
}

// RecognizePadWifiRace::afterExitAnimations
void fn_1_10CC98(RecognizePad* self) {
    RecognizePadPage_afterExitAnimations(self);
}

// RecognizePadWifiRace::beforeControlUpdate
void fn_1_10CCDC(RecognizePad* self) {
    SectionPad* pads = &SectionMgr::sInstance->pad;
    s32 newPadId = pads->getNewID(self->mHudSlotId);
    if (!(self->mCurrentState != STATE_ENTERING && self->mCurrentState != STATE_ACTIVE)) {
        switch (self->unk_0x4bc) {
        case REQUEST_OTHER_PAD:
            if (!SectionPad_hasControllerChanged(newPadId, self->padID)) {
                self->unk_0x4bc = REQUEST_ANY_PAD;
                self->mRecognizePadWindow.setMessage(0x26ac, 0);
                if (self->mCurrentState == STATE_ACTIVE) {
                    SectionPad_disconnectPad(pads, self->mHudSlotId);
                }
            }
            break;
        case REQUEST_ANY_PAD:
            if ((self->padID == 0 || newPadId != self->padID) && pads->hasAController(self->mHudSlotId)) {
                SectionPad_disconnectPad(pads, self->mHudSlotId);
            }
            break;
        }
    }
}

// RecognizePadWifiRace::isDvdEnabled
bool fn_1_10CDC8(RecognizePad* self) {
    return (self->padID & 0xf) != 4;
}

// RecognizePadWifiRace::getClassName
const char* RecognizePadWifiRace_getName() {
    return lbl_1_data_8A30;
}

// RecognizePadWifiRace::getRuntimeTypeInfo
const RuntimeTypeInfo* fn_1_10CDF0() {
    return &typeInfo__Q32UI5Pages20RecognizePadWifiRace;
}

// RecognizePadLocalRace::getClassName
const char* RecognizePadLocalRace_getName() {
    return lbl_1_data_8A4C;
}

// RecognizePadLocalRace::getRuntimeTypeInfo
const RuntimeTypeInfo* fn_1_10CE08() {
    return &lbl_1_bss_4730;
}

// RecognizePadMenu::getClassName
const char* RecognizePadMenu_getName() {
    return lbl_1_data_8A70;
}

// RecognizePadMenu::getRuntimeTypeInfo
const RuntimeTypeInfo* RecognizePadMenuPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_472C;
}

// RecognizePad::getRuntimeTypeInfo
const RuntimeTypeInfo* RecognizePadPage_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages12RecognizePad;
}

}

extern "C" {
void getNextPage__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void changeSectionBySceneChange__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf();
void addPageLayer__Q32UI5Pages10SystemPageFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
void getTypeName__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();

// RecognizePadWifiRace
void* lbl_1_data_8880[] = {
    0, 0,
    (void*)fn_1_10C9F4,
    (void*)RecognizePadWifiRace_getName,
    (void*)getNextPage__Q22UI4PageCFv,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)fn_1_10CDC8,
    (void*)changeSectionBySceneChange__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q32UI5Pages10SystemPageFQ22UI6PageIdUl,
    (void*)RecognizePadPage_onInit,
    (void*)onDispose__Q22UI4PageFv,
    (void*)fn_1_10CA78,
    (void*)RecognizePadPage_onDeactivate,
    (void*)fn_1_10CB4C,
    (void*)fn_1_10CC38,
    (void*)fn_1_10CC84,
    (void*)fn_1_10CC98,
    (void*)fn_1_10CCDC,
    (void*)RecognizePadPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)fn_1_10CDF0,
    (void*)RecognizePadPage_checkForConditions,
    (void*)RecognizePadPage_isVisible,
};

// RecognizePadLocalRace
void* lbl_1_data_88EC[] = {
    0, 0,
    (void*)fn_1_10C534,
    (void*)RecognizePadLocalRace_getName,
    (void*)getNextPage__Q22UI4PageCFv,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)fn_1_10C970,
    (void*)changeSectionBySceneChange__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q32UI5Pages10SystemPageFQ22UI6PageIdUl,
    (void*)RecognizePadPage_onInit,
    (void*)onDispose__Q22UI4PageFv,
    (void*)fn_1_10C5B8,
    (void*)fn_1_10C68C,
    (void*)fn_1_10C6F4,
    (void*)fn_1_10C7E0,
    (void*)fn_1_10C82C,
    (void*)fn_1_10C840,
    (void*)fn_1_10C884,
    (void*)RecognizePadPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)fn_1_10CE08,
    (void*)RecognizePadPage_checkForConditions,
    (void*)RecognizePadPage_isVisible,
};

// RecognizePadMenu
void* lbl_1_data_8958[] = {
    0, 0,
    (void*)RecognizePadMenuPage_destroy,
    (void*)RecognizePadMenu_getName,
    (void*)getNextPage__Q22UI4PageCFv,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)RecognizePadMenuPage_isDVDEnabled,
    (void*)changeSectionBySceneChange__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q32UI5Pages10SystemPageFQ22UI6PageIdUl,
    (void*)RecognizePadPage_onInit,
    (void*)onDispose__Q22UI4PageFv,
    (void*)RecognizePadPage_onActivate,
    (void*)RecognizePadPage_onDeactivate,
    (void*)RecognizePadMenuPage_beforeEntranceAnimations,
    (void*)fn_1_10C36C,
    (void*)fn_1_10C3B8,
    (void*)RecognizePadMenuPage_afterExitAnimations,
    (void*)RecognizePadMenuPage_beforeControlUpdate,
    (void*)RecognizePadPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)RecognizePadMenuPage_GetRuntimeTypeInfo,
    (void*)RecognizePadPage_checkForConditions,
    (void*)RecognizePadPage_isVisible,
};

// RecognizePad
void* lbl_1_data_89C4[] = {
    0, 0,
    (void*)RecognizePadPage_destroy,
    (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv,
    (void*)isHomeMenuWorking__Q22UI4PageCFv,
    (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q32UI5Pages10SystemPageFQ22UI9SectionIdlf,
    (void*)addPageLayer__Q32UI5Pages10SystemPageFQ22UI6PageIdUl,
    (void*)RecognizePadPage_onInit,
    (void*)onDispose__Q22UI4PageFv,
    (void*)RecognizePadPage_onActivate,
    (void*)RecognizePadPage_onDeactivate,
    (void*)RecognizePadPage_beforeEntranceAnimations,
    (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv,
    (void*)RecognizePadPage_afterExitAnimations,
    (void*)beforeControlUpdate__Q22UI4PageFv,
    (void*)RecognizePadPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv,
    (void*)onResume__Q22UI4PageFv,
    (void*)onSectionChange__Q22UI4PageFv,
    (void*)vf5C__Q22UI4PageFv,
    (void*)RecognizePadPage_GetRuntimeTypeInfo,
    (void*)RecognizePadPage_checkForConditions,
    (void*)RecognizePadPage_isVisible,
};
}

extern "C" {
char lbl_1_data_8A30[] = "system_RecognizePadWifiRace";
char lbl_1_data_8A4C[] = "system_RecognizePadLocalRace";
char lbl_1_data_8A70[] __attribute__((aligned(8))) = "system_RecognizePadMenu";
}
