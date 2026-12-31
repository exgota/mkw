// Yes/no pages: a question with two answers as a pop-up window or as a full page.
// Class layouts adapted from Pulsar (MIT License, Copyright (c) 2023 MelgMKW)
#include <rk_types.h>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Other/YesNo.hpp>

using namespace UI;
using namespace UI::Pages;

struct HandlerTarget {};

struct HandlerFunctionWords {
    s32 thisOffset;
    s32 vtableOffset;
    void* function;
};

struct Handler {
    void* vtable;
    void* subject;
    HandlerFunctionWords function;
}; // 0x14

typedef void (HandlerTarget::*ButtonFunction)(PushButton*, u32);

struct ButtonHandlerCall {
    void* vtable;
    HandlerTarget* subject;
    ButtonFunction function;
};

struct AnswerHandler {
    virtual void call(s32 option, PushButton* button);
};

struct PageSoundDirector;

extern "C" {
extern const nw4r::ut::detail::RuntimeTypeInfo typeInfo__Q22UI15LayoutUIControl;
extern const nw4r::ut::detail::RuntimeTypeInfo typeInfo__Q22UI4Page;
extern nw4r::ut::detail::RuntimeTypeInfo lbl_1_bss_4850;               // YesNoPage
extern nw4r::ut::detail::RuntimeTypeInfo typeInfo__Q32UI5Pages5YesNo;  // YesNoPopupPage
extern nw4r::ut::detail::RuntimeTypeInfo lbl_1_bss_4858;               // YesNoPopupContainer
extern const char* lbl_1_bss_4860[2] __attribute__((aligned(8)));      // no animations
extern nw4r::ut::detail::RuntimeTypeInfo typeInfo__Q32UI5Pages9YesNoFull; // YesNoFullPage
extern PageSoundDirector* lbl_1_bss_4C4C;

extern void* __vt__Q22UI21CtrlMenuPageTitleText[];
extern void* lbl_1_data_DC08[];
extern void* lbl_1_data_DC70[];
extern void* lbl_1_data_DCD8[];
extern void* lbl_1_data_DD18[];
extern void* lbl_1_data_DD80[];

void __ct__Q22UI15LayoutUIControlFv(void*);
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void __ct__Q22UI4PageFv(void*);
void __dt__Q22UI4PageFv(void*, s32);
void __ct__Q22UI26ControlsManipulatorManagerFv(void*);
void __dt__Q22UI26ControlsManipulatorManagerFv(void*, s32);
void __ct__Q22UI10PushButtonFv(void*);
void __dt__Q22UI10PushButtonFv(void*, s32);
void __ct__Q22UI20MessageWindowControlFv(void*);
void __dt__Q22UI20MessageWindowControlFv(void*, s32);
void __construct_array(void*, void*, void*, u32, u32);
void __destroy_arr(void*, void*, u32, u32);
void __dl__FPv(void*);
void __ct__Q22UI26BlackBackControlForMessageFv(void*);
void __dt__Q22UI26BlackBackControlForMessageFv(void*, s32);
void fn_1_1E9AC4(PageSoundDirector*, s32 group, s32 frames, f32 volume);

void YesNoPage_onButtonClick(YesNo* self, PushButton* button, u32 player);
YesNoPopUp::Container* ContainerPage_construct(YesNoPopUp::Container* self);
void beforeControlUpdate__Q22UI4PageFv();
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q22UI4PageCFv();
void onDeactivate__Q22UI4PageFv();
void onDispose__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void draw__Q22UI15LayoutUIControlFi();
void vf5C__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void beforeEntranceAnimations__Q22UI4PageFv();
void initSelf__Q22UI9UIControlFv();
void init__Q22UI15LayoutUIControlFv();
void loadLayout__Q22UI15LayoutUIControlFPCcPCc();
void onPlayAnimSound__Q22UI9UIControlFUlUl();
void onUpdate__Q22UI9UIControlFv();
void update__Q22UI15LayoutUIControlFv();
void vf30__Q22UI15LayoutUIControlFv();
void vf34__Q22UI9UIControlFv();
}

static inline void constructHandler(void* control, void* vtable, void* subject, HandlerFunctionWords function) {
    Handler* handler = (Handler*)control;
    handler->vtable = vtable;
    handler->subject = subject;
    handler->function = function;
}

static inline void constructQuestion(YesNo* self, const HandlerFunctionWords& function) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_DD18;
    __ct__Q22UI26ControlsManipulatorManagerFv(&self->mControlsManipulatorManager);
    constructHandler(&self->mOnClickHandler, lbl_1_data_DD80, self, function);
    __construct_array(self->mButtons, (void*)__ct__Q22UI10PushButtonFv, (void*)__dt__Q22UI10PushButtonFv, sizeof(PushButton), 2);
    __ct__Q22UI20MessageWindowControlFv(&self->mVoteForNextCourse);
}

static inline void destroyQuestion(YesNo* self) {
    if (self != 0) {
        __dt__Q22UI20MessageWindowControlFv(&self->mVoteForNextCourse, -1);
        __destroy_arr(self->mButtons, (void*)__dt__Q22UI10PushButtonFv, sizeof(PushButton), 2);
        __dt__Q22UI26ControlsManipulatorManagerFv(&self->mControlsManipulatorManager, -1);
        __dt__Q22UI4PageFv(self, 0);
    }
}

static inline void destroyControl(LayoutUIControl* control) {
    if (control != 0) {
        __dt__Q22UI15LayoutUIControlFv(control, 0);
    }
}

static inline void constructContainer(YesNoPopUp::Container* self) {
    YesNoPopUp::Container* container = self;
    __ct__Q22UI15LayoutUIControlFv(container);
    *(void**)container = lbl_1_data_DCD8;
}

static inline void constructTitle(CtrlMenuPageTitleText* self) {
    CtrlMenuPageTitleText* title = self;
    __ct__Q22UI15LayoutUIControlFv(title);
    *(void**)title = __vt__Q22UI21CtrlMenuPageTitleText;
}

template <class T>
static inline void initQuestion(T* self) {
    self->mLocalPlayerBitfield = 1;
    self->mClickedButtonId = (u32)-1;
    self->mOnButtonClickObj[0] = 0;
    self->mEndAnimDir[0] = (u32)-1;
    self->mOnButtonClickObj[1] = 0;
    self->mEndAnimDir[1] = (u32)-1;
    self->mInitialButtonIdx = 0;
    self->mIsClosing = false;
    self->mControlsManipulatorManager.init(1, false);
    self->setManipulatorManager(&self->mControlsManipulatorManager);
    self->mControlsManipulatorManager.setDistanceFunc(2);
    self->setTransitionSound(0, 0);
}

static inline void resetQuestion(YesNo* self) {
    self->mVoteForNextCourse.setMessage(0, 0);
    self->mLocalPlayerBitfield = 1;
    for (s32 i = 0; i < 2; i++) {
        self->mOnButtonClickObj[i] = 0;
        self->mEndAnimDir[i] = (u32)-1;
    }
    self->mInitialButtonIdx = 0;
}

template <class T>
static inline void selectDefaultOption(T* self) {
    for (s32 i = 0; i < 5; i++) {
        if (self->mLocalPlayerBitfield & (1 << i)) {
            self->mButtons[self->mInitialButtonIdx].selectInitial(i);
        }
    }
}

static inline void loadContainer(YesNoPopUp::Container* self, const char* folder, const char* file, const char* variant) {
    ControlLoader loader(self);
    loader.load(folder, file, variant, lbl_1_bss_4860);
}

extern "C" {
HandlerFunctionWords lbl_1_data_DBE0 = {0, -1, (void*)YesNoPage_onButtonClick};
HandlerFunctionWords lbl_1_data_DBEC = {0, -1, (void*)YesNoPage_onButtonClick};
HandlerFunctionWords lbl_1_data_DBF8 = {0, -1, (void*)YesNoPage_onButtonClick};

// YesNoPage constructor
YesNo* YesNoPage_construct(YesNo* self) {
    constructQuestion(self, lbl_1_data_DBE0);
    return self;
}

// YesNoPage destructor
YesNo* YesNoPage_destroy(YesNo* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI20MessageWindowControlFv(&self->mVoteForNextCourse, -1);
        __destroy_arr(self->mButtons, (void*)__dt__Q22UI10PushButtonFv, sizeof(PushButton), 2);
        __dt__Q22UI26ControlsManipulatorManagerFv(&self->mControlsManipulatorManager, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// YesNoPage::onInit
void YesNoPage_onInit(YesNo* self) {
    initQuestion(self);
}

// YesNoPage::onActivate
void YesNoPage_onActivate(YesNo* self) {
    self->mClickedButtonId = (u32)-1;
    self->mIsClosing = false;
    self->mControlsManipulatorManager.activate(self->mLocalPlayerBitfield, self->mLocalPlayerBitfield, false);
    selectDefaultOption(self);
}

// YesNoPage::afterCalc
void fn_1_1421B0(YesNo* self) {
    if (self->mCurrentState == STATE_ACTIVE && self->mIsClosing) {
        self->mClickedButtonId = self->mInitialButtonIdx;
        self->endStateAnimated((s32)self->mEndAnimDir[self->mInitialButtonIdx], 0.0f);
    }
}

// YesNoPage::reset
void YesNoPage_reset(YesNo* self) {
    resetQuestion(self);
}

// YesNoPage::setMessage
void YesNo::setMessageBoxMsg(u32 bmgId, Text::Info* text) {
    mVoteForNextCourse.setMessage(bmgId, text);
}

void YesNo::prepareButton(u32 buttonId, u32 bmgId, Text::Info* text, u32 endAnimDir,
                          PtmfHolderBase_2A<void, s32, PushButton&>* onClickHandler) {
    mButtons[buttonId].setMessage(bmgId, text);
    mEndAnimDir[buttonId] = endAnimDir;
    mOnButtonClickObj[buttonId] = onClickHandler;
}

// YesNoPage::handleButtonClick
void YesNoPage_onButtonClick(YesNo* self, PushButton* button, u32 player) {
    self->mClickedButtonId = (u32)button->mButtonId;
    self->endStateAnimated((s32)self->mEndAnimDir[self->mClickedButtonId], button->getAnimationFrameSize());
    if (self->mOnButtonClickObj[self->mClickedButtonId] != 0) {
        ((AnswerHandler*)self->mOnButtonClickObj[self->mClickedButtonId])->call((s32)self->mClickedButtonId, button);
    }
}

// YesNoPage::selectDefaultOption
void YesNoPage_selectInitialButton(YesNo* self) {
    selectDefaultOption(self);
}

// YesNoPopupPage constructor
YesNoPopUp* __ct__Q32UI5Pages10YesNoPopUpFv(YesNoPopUp* self) {
    constructQuestion(self, lbl_1_data_DBEC);
    *(void**)self = lbl_1_data_DC70;
    __ct__Q22UI26BlackBackControlForMessageFv(&self->mBlackMsgBoxBg);
    constructContainer(&self->mContainer);
    return self;
}

// YesNoPopupPage destructor
YesNoPopUp* YesNoPopUpPage_destroy(YesNoPopUp* self, s32 shouldDelete) {
    if (self != 0) {
        destroyControl(&self->mContainer);
        __dt__Q22UI26BlackBackControlForMessageFv(&self->mBlackMsgBoxBg, -1);
        destroyQuestion(self);
        if (shouldDelete > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// YesNoPopupPage::onInit
void YesNoPage_init(YesNoPopUp* self) {
    initQuestion(self);
    self->initControlGroup(2);
    self->addControl(0, &self->mBlackMsgBoxBg, 0);
    self->mBlackMsgBoxBg.load("message_window", "BlackBack", "BlackBack");
    self->mBlackMsgBoxBg.mDrawPriority = -1.0f;
    self->addControl(1, &self->mContainer, 0);
    loadContainer(&self->mContainer, "message_window", "YesNoPopupContainer", "YesNoPopupContainer");
    self->mContainer.initControlGroup(3);
    self->mContainer.addControl(0, &self->mVoteForNextCourse);
    self->mVoteForNextCourse.load("message_window", "MessageWindowFrame", "MessageWindowFramePopup");
    self->mVoteForNextCourse.setRootPane("MessageWindow");
    self->mContainer.addControl(1, &self->mButtons[0]);
    self->mButtons[0].load("message_window", "YesNoButton", "Option0Popup", 0x1f, false, false);
    self->mButtons[0].setRootPane("Option0");
    self->mButtons[0].mButtonId = 0;
    self->mButtons[0].setOnClickHandler(self->mOnClickHandler, false);
    self->mContainer.addControl(2, &self->mButtons[1]);
    self->mButtons[1].load("message_window", "YesNoButton", "Option1Popup", 0x1f, false, false);
    self->mButtons[1].setRootPane("Option1");
    self->mButtons[1].mButtonId = 1;
    self->mButtons[1].setOnClickHandler(self->mOnClickHandler, false);
    selectDefaultOption(self);
}

// YesNoPopupPage::playEntranceSound
void YesNoPopUpPage_beforeEntranceAnimations(YesNoPopUp* self) {
    self->playSound(0x1e, (u32)-1);
    fn_1_1E9AC4(lbl_1_bss_4C4C, 3, 30, 0.55f);
}

// YesNoPopupPage::playExitSound
void YesNoPopUpPage_afterExitAnimations(YesNoPopUp* self) {
    self->playSound(0x1f, (u32)-1);
    fn_1_1E9AC4(lbl_1_bss_4C4C, 3, 10, 1.0f);
}

// YesNoPopupContainer::getTypeName
const char* ContainerPage_getTypeName() {
    return "YesNoPagePopup::Container";
}

// YesNoPopupContainer constructor
YesNoPopUp::Container* ContainerPage_construct(YesNoPopUp::Container* self) {
    constructContainer(self);
    return self;
}

// YesNoPopupContainer destructor
YesNoPopUp::Container* ContainerPage_destroy(YesNoPopUp::Container* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI15LayoutUIControlFv(self, 0);
        if (shouldDelete > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// YesNoPopupContainer::load
void ContainerPage_load(YesNoPopUp::Container* self, const char* folder, const char* file, const char* variant) {
    loadContainer(self, folder, file, variant);
}

// YesNoPopupPage::reset
void YesNoPopUpPage_reset(YesNoPopUp* self) {
    resetQuestion(self);
}

// YesNoPopupContainer::setPositionAnim: grow or shrink the window
void ContainerPage_setPositionAnim(YesNoPopUp::Container* self, Element* element, f32 position) {
    f32 scale;
    if (position > 0.0f) {
        scale = 1.0f - position;
    } else {
        scale = 1.0f + position;
    }
    element->scale.x = scale;
    element->scale.y = scale;
    self->solve_screenSpace();
}

// YesNoFullPage constructor
YesNoFull* __ct__Q32UI5Pages9YesNoFullFv(YesNoFull* self) {
    constructQuestion(self, lbl_1_data_DBF8);
    *(void**)self = lbl_1_data_DC08;
    constructTitle(&self->mTitleText);
    return self;
}

// YesNoFullPage destructor
YesNoFull* YesNoFullPage_destroy(YesNoFull* self, s32 shouldDelete) {
    if (self != 0) {
        destroyControl(&self->mTitleText);
        destroyQuestion(self);
        if (shouldDelete > 0) {
            __dl__FPv(self);
        }
    }
    return self;
}

// YesNoFullPage::onInit
void YesNoFullPage_onInit(YesNoFull* self) {
    initQuestion(self);
    self->initControlGroup(4);
    self->addControl(0, &self->mTitleText, 0);
    self->mTitleText.load(0);
    self->addControl(1, &self->mButtons[0], 0);
    self->mButtons[0].load("message_window", "YesNoButton", "Option0", 0x1f, false, false);
    self->mButtons[0].mButtonId = 0;
    self->mButtons[0].setOnClickHandler(self->mOnClickHandler, false);
    self->addControl(2, &self->mButtons[1], 0);
    self->mButtons[1].load("message_window", "YesNoButton", "Option1", 0x1f, false, false);
    self->mButtons[1].mButtonId = 1;
    self->mButtons[1].setOnClickHandler(self->mOnClickHandler, false);
    self->addControl(3, &self->mVoteForNextCourse, 0);
    self->mVoteForNextCourse.load("message_window", "MessageWindowHalf", "MessageWindowHalf");
    selectDefaultOption(self);
    self->setTransitionSound(5, 0);
}

// YesNoFullPage::reset
void YesNoFullPage_reset(YesNoFull* self) {
    resetQuestion(self);
    self->mTitleText.setMessage(0, 0);
}

// YesNoFullPage::setTitle
void YesNoFullPage_setTitleMsg(YesNoFull* self, s32 message, const Text::Info* info) {
    self->mTitleText.setMessage(message, info);
}

// YesNoFullPage::playEntranceSound
void YesNoFullPage_beforeEntranceAnimations(YesNoFull* self) {
    fn_1_1E9AC4(lbl_1_bss_4C4C, 3, 30, 0.55f);
}

// YesNoFullPage::playExitSound
void YesNoFullPage_afterExitAnimations(YesNoFull* self) {
    fn_1_1E9AC4(lbl_1_bss_4C4C, 3, 30, 1.0f);
}

// YesNoFullPage::getTypeInfo
const void* YesNoFullPage_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages9YesNoFull;
}

// YesNoPopupPage::getTypeInfo
const void* YesNoPopUpPage_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages5YesNo;
}

// YesNoPopupContainer::getTypeInfo
const void* ContainerPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_4858;
}

// YesNoPage::getTypeInfo
const void* YesNoPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_4850;
}

void YesNoPage_triggerPtmf(ButtonHandlerCall* self, PushButton* button, u32 player) {
    (self->subject->*(self->function))(button, player);
}

void* lbl_1_data_DC08[] __attribute__((aligned(8))) = {
    0, 0, (void*)YesNoFullPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)YesNoFullPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)YesNoPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)YesNoFullPage_beforeEntranceAnimations, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)YesNoFullPage_afterExitAnimations, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)fn_1_1421B0,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)YesNoFullPage_GetRuntimeTypeInfo, (void*)YesNoFullPage_reset,
};

void* lbl_1_data_DC70[] = {
    0, 0, (void*)YesNoPopUpPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)YesNoPage_init, (void*)onDispose__Q22UI4PageFv,
    (void*)YesNoPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)YesNoPopUpPage_beforeEntranceAnimations, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)YesNoPopUpPage_afterExitAnimations, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)fn_1_1421B0,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)YesNoPopUpPage_GetRuntimeTypeInfo, (void*)YesNoPopUpPage_reset,
};

void* lbl_1_data_DCD8[] = {
    0, 0, (void*)ContainerPage_destroy, (void*)init__Q22UI15LayoutUIControlFv,
    (void*)update__Q22UI15LayoutUIControlFv, (void*)draw__Q22UI15LayoutUIControlFi, (void*)initSelf__Q22UI9UIControlFv, (void*)onUpdate__Q22UI9UIControlFv,
    (void*)ContainerPage_setPositionAnim, (void*)onPlayAnimSound__Q22UI9UIControlFUlUl, (void*)ContainerPage_GetRuntimeTypeInfo, (void*)ContainerPage_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv, (void*)vf34__Q22UI9UIControlFv, (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc, 0,
};

void* lbl_1_data_DD18[] __attribute__((aligned(8))) = {
    0, 0, (void*)YesNoPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)YesNoPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)YesNoPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)fn_1_1421B0,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)YesNoPage_GetRuntimeTypeInfo, (void*)YesNoPage_reset,
};

void* lbl_1_data_DD80[] = {
    0, 0, (void*)YesNoPage_triggerPtmf, 0,
};

nw4r::ut::detail::RuntimeTypeInfo lbl_1_bss_4850(&typeInfo__Q22UI4Page);
nw4r::ut::detail::RuntimeTypeInfo typeInfo__Q32UI5Pages5YesNo(&typeInfo__Q22UI4Page);
nw4r::ut::detail::RuntimeTypeInfo lbl_1_bss_4858(&typeInfo__Q22UI15LayoutUIControl);
const char* lbl_1_bss_4860[2] __attribute__((aligned(8)));
nw4r::ut::detail::RuntimeTypeInfo typeInfo__Q32UI5Pages9YesNoFull(&typeInfo__Q22UI4Page);
}
