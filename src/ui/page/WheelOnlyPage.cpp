// The page that asks the player to pick up a Wii Wheel, and the controller picture on it.
// Class layouts adapted from Pulsar (MIT)
#include <rk_types.h>
#include <ui/ctrl/Animation.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Other/WheelOnlyComp.hpp>
#include <ui/section/SectionMgr.hpp>

using namespace UI;
using namespace UI::Pages;

extern "C" {
extern const nw4r::ut::detail::RuntimeTypeInfo typeInfo__Q22UI15LayoutUIControl;
extern const nw4r::ut::detail::RuntimeTypeInfo typeInfo__Q22UI4Page;
nw4r::ut::detail::RuntimeTypeInfo lbl_1_bss_4520(&typeInfo__Q22UI15LayoutUIControl);
nw4r::ut::detail::RuntimeTypeInfo lbl_1_bss_4524(&typeInfo__Q22UI4Page);
extern void* lbl_1_data_5C50[];
extern void* lbl_1_data_5CB4[];

void __ct__Q22UI4PageFv(void*);
void __dt__Q22UI4PageFv(void*, s32);
void __ct__Q22UI18ManipulatorManagerFv(void*);
void __dt__Q22UI18ManipulatorManagerFv(void*, s32);
void __ct__Q22UI15LayoutUIControlFv(void*);
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void SectionPad_resetPad(SectionPad*, s32);
}

static const char loopGroup[] __attribute__((aligned(4))) = "Loop";
static const char loop[] __attribute__((aligned(4))) = "Loop";
static const char playerGroup[] __attribute__((aligned(4))) = "Player";
static const char player1[] __attribute__((aligned(4))) = "1P";
static const char padTypeGroup[] __attribute__((aligned(8))) = "PadType";
static const char core[] __attribute__((aligned(4))) = "Core";
static const char validityGroup[] __attribute__((aligned(4))) = "Validity";
static const char valid[] __attribute__((aligned(4))) = "Valid";
static const char invalid[] __attribute__((aligned(8))) = "Invalid";
static const char okGroup[] __attribute__((aligned(4))) = "OK";
static const char ok[] __attribute__((aligned(4))) = "OK";
static const char okStop[] __attribute__((aligned(4))) = "OKStop";

extern "C" {

/* HandleDisplayControl_getTypeName */
const char* HandleDisplayControl_getTypeName() {
    return "HandleDisplayControl";
}

/* HandleDisplayControl_construct: HandleDisplayControl::HandleDisplayControl */
HandleDisplayControl* HandleDisplayControl_construct(HandleDisplayControl* self) {
    __ct__Q22UI15LayoutUIControlFv(self);
    *(void**)self = lbl_1_data_5CB4;
    return self;
}

/* HandleDisplayControl_destroy: HandleDisplayControl::~HandleDisplayControl */
HandleDisplayControl* HandleDisplayControl_destroy(HandleDisplayControl* self, s32 flags) {
    if (self != 0) {
        __dt__Q22UI15LayoutUIControlFv(self, 0);
        if (flags > 0) ::operator delete(self);
    }
    return self;
}

/* HandleDisplayControl_load: HandleDisplayControl::load */
void HandleDisplayControl_load(HandleDisplayControl* self) {
    ControlLoader loader(self);
    const char* animations[] = {
        loopGroup, loop, 0,
        playerGroup, player1, 0,
        padTypeGroup, core, 0,
        validityGroup, valid, invalid, 0,
        okGroup, ok, okStop, 0,
        0
    };
    loader.load("pad_recognize", "ForceHandle", "HandleDisplay", animations);
}

/* fn_1_C15F4: shows the controller as recognised */
void fn_1_C15F4(HandleDisplayControl* self) {
    self->mAnimator.getAnimationGroupById(3).playAnimationAtFrame(0, 0.0f);
    self->mAnimator.getAnimationGroupById(4).playAnimationAtFrame(0, 0.0f);
}

/* HandleDisplayControl_initSelf: HandleDisplayControl::initSelf */
void HandleDisplayControl_initSelf(HandleDisplayControl* self) {
    self->mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
    self->mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
    self->mAnimator.getAnimationGroupById(2).playAnimationAtFrame(0, 0.0f);
    self->mAnimator.getAnimationGroupById(3).playAnimationAtFrame(1, 0.0f);
    self->mAnimator.getAnimationGroupById(4).playAnimationAtFrame(1, 0.0f);
}

/* __ct__Q32UI5Pages13WheelOnlyCompFv: WheelOnlyPage::WheelOnlyPage */
WheelOnlyComp* __ct__Q32UI5Pages13WheelOnlyCompFv(WheelOnlyComp* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_5C50;
    __ct__Q22UI18ManipulatorManagerFv(&self->mManipulatorManager);
    __ct__Q22UI15LayoutUIControlFv(&self->mForceHandleWindow);
    HandleDisplayControl* display = &self->mHandleDisplayControl;
    __ct__Q22UI15LayoutUIControlFv(display);
    *(void**)display = lbl_1_data_5CB4;
    return self;
}

/* WheelOnlyCompPage_destroy: WheelOnlyPage::~WheelOnlyPage */
WheelOnlyComp* WheelOnlyCompPage_destroy(WheelOnlyComp* self, s32 flags) {
    if (self != 0) {
        HandleDisplayControl_destroy(&self->mHandleDisplayControl, -1);
        __dt__Q22UI15LayoutUIControlFv(&self->mForceHandleWindow, -1);
        __dt__Q22UI18ManipulatorManagerFv(&self->mManipulatorManager, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (flags > 0) ::operator delete(self);
    }
    return self;
}

/* WheelOnlyCompPage_onInit: WheelOnlyPage::onInit */
void WheelOnlyCompPage_onInit(WheelOnlyComp* self) {
    self->mManipulatorManager.init(0, false);
    self->setManipulatorManager(&self->mManipulatorManager);
    self->initControlGroup(1);
    self->addControl(0, &self->mForceHandleWindow, 0);
    {
        ControlLoader loader(&self->mForceHandleWindow);
        loader.load("pad_recognize", "ForceHandleWindow", "ForceHandleWindow", 0);
    }
    self->mForceHandleWindow.initControlGroup(1);
    self->mForceHandleWindow.addControl(0, &self->mHandleDisplayControl);
    HandleDisplayControl_load(&self->mHandleDisplayControl);
}

/* WheelOnlyCompPage_onActivate: WheelOnlyPage::onActivate */
void WheelOnlyCompPage_onActivate() {
    SectionPad_resetPad(&SectionMgr::sInstance->pad, 0);
}

/* WheelOnlyCompPage_afterEntranceAnimations: WheelOnlyPage::afterEntranceAnimations */
void WheelOnlyCompPage_afterEntranceAnimations() {
    SectionMgr::sInstance->pad.requestPad(0);
}

/* WheelOnlyCompPage_afterControlUpdate: WheelOnlyPage::afterCalc */
void WheelOnlyCompPage_afterControlUpdate(WheelOnlyComp* self) {
    if (self->mCurrentState != STATE_ACTIVE) return;
    s32 flags = (s32)SectionMgr::sInstance->pad.getCurrentID(0);
    if (flags == 0) return;
    if ((flags & 0xf) == 1) {
        fn_1_C15F4(&self->mHandleDisplayControl);
        switch (SectionMgr::sInstance->mCurSection->getSectionId()) {
        case 0x88:
            self->changeSectionBySceneChange((SectionId)0x2d, 0, 120.0f);
            break;
        case 0x89:
            self->changeSectionBySceneChange((SectionId)0x1d, 0, 120.0f);
            break;
        }
        self->playSound(0x20, 0);
    } else {
        self->playSound(0xf3, (u32)-1);
        SectionPad_resetPad(&SectionMgr::sInstance->pad, 0);
        SectionMgr::sInstance->pad.requestPad(0);
    }
}

/* WheelOnlyCompPage_GetRuntimeTypeInfo: WheelOnlyPage::getRuntimeTypeInfo */
nw4r::ut::detail::RuntimeTypeInfo* WheelOnlyCompPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_4524;
}

/* HandleDisplayControl_GetRuntimeTypeInfo: HandleDisplayControl::getRuntimeTypeInfo */
nw4r::ut::detail::RuntimeTypeInfo* HandleDisplayControl_GetRuntimeTypeInfo() {
    return &lbl_1_bss_4520;
}

// functions of the base classes that the tables point to
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void onDeactivate__Q22UI4PageFv();
void beforeEntranceAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
void init__Q22UI15LayoutUIControlFv();
void update__Q22UI15LayoutUIControlFv();
void draw__Q22UI15LayoutUIControlFi();
void onUpdate__Q22UI9UIControlFv();
void setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf();
void onPlayAnimSound__Q22UI9UIControlFUlUl();
void vf30__Q22UI15LayoutUIControlFv();
void vf34__Q22UI9UIControlFv();
void loadLayout__Q22UI15LayoutUIControlFPCcPCc();

void* lbl_1_data_5C50[] = {
    0, 0, (void*)WheelOnlyCompPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)WheelOnlyCompPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)WheelOnlyCompPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)WheelOnlyCompPage_afterEntranceAnimations,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)WheelOnlyCompPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)WheelOnlyCompPage_GetRuntimeTypeInfo
};
void* lbl_1_data_5CB4[] = {
    0, 0, (void*)HandleDisplayControl_destroy, (void*)init__Q22UI15LayoutUIControlFv,
    (void*)update__Q22UI15LayoutUIControlFv, (void*)draw__Q22UI15LayoutUIControlFi, (void*)HandleDisplayControl_initSelf, (void*)onUpdate__Q22UI9UIControlFv,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf, (void*)onPlayAnimSound__Q22UI9UIControlFUlUl, (void*)HandleDisplayControl_GetRuntimeTypeInfo, (void*)HandleDisplayControl_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv, (void*)vf34__Q22UI9UIControlFv, (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc
};

}
