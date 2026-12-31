#include <rk_types.h>
#include <ui/Page.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/page/Menu/MissionTutorial.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>

using nw4r::ut::detail::RuntimeTypeInfo;
using UI::ControlLoader;
using UI::ControlsManipulatorManager;
using UI::CtrlMenuBackButton;
using UI::LayoutUIControl;
using UI::MessageWindowControl;
using UI::Page;
using UI::PushButton;
using UI::SectionMgr;
using UI::Pages::Menu;
using UI::Pages::MissionTutorial;

namespace UI {
namespace Pages {
NW4R_UT_RTTI_DEF_DERIVED(MissionTutorial, Menu);
} // namespace Pages
} // namespace UI

extern "C" {
void __dt__Q22UI4PageFv(Page*, s32);

void Menu_loadMovies(Menu*, const char* const*, s32);
void Menu_unloadMovies(Menu*);

// Base virtuals referenced by manual vtable below.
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

static inline Page* getPage(s32 id) {
    return SectionMgr::sInstance->mCurSection->mPages[id];
}

extern "C" {

static const char sCurve[] __attribute__((aligned(4))) = "thp/tutorial/00_curve.thp";
static const char sDrift[] __attribute__((aligned(4))) = "thp/tutorial/01_drift.thp";
static const char sMiniturbo[] __attribute__((aligned(4))) = "thp/tutorial/02_miniturbo.thp";
static const char sAutodrift[] __attribute__((aligned(4))) = "thp/tutorial/03_autodrift.thp";
static const char sJumpaction[] __attribute__((aligned(4))) = "thp/tutorial/04_jumpaction.thp";
static const char sHalfpipejump[] __attribute__((aligned(4))) = "thp/tutorial/05_halfpipejump.thp";
static const char sWheelie[] __attribute__((aligned(4))) = "thp/tutorial/06_wheelie.thp";
static const char sSpinturn[] __attribute__((aligned(4))) = "thp/tutorial/07_spinturn.thp";
static const char sBack[] __attribute__((aligned(4))) = "thp/tutorial/08_back.thp";
static const char sStartdush[] __attribute__((aligned(4))) = "thp/tutorial/09_startdush.thp";
static const char sJugemdush[] __attribute__((aligned(4))) = "thp/tutorial/10_jugemdush.thp";
static const char sSlipstream[] __attribute__((aligned(4))) = "thp/tutorial/11_slipstream.thp";
static const char sItemthrow[] __attribute__((aligned(4))) = "thp/tutorial/12_itemthrow.thp";
static const char sItemequip[] __attribute__((aligned(4))) = "thp/tutorial/13_itemequip.thp";

const char* lbl_1_data_27568[] = {
    sCurve, sDrift, sMiniturbo, sAutodrift,
    sJumpaction, sHalfpipejump, sWheelie, sSpinturn,
    sBack, sStartdush, sJugemdush, sSlipstream,
    sItemthrow, sItemequip,
};

Page* fn_1_341998(s32 id) {
    Menu* page = UI::castPage<Menu>(getPage(id));
    return UI::castPage<MissionTutorial>(page);
}

void fn_1_341AA8(MissionTutorial* self) {
    self->mHasBackButton = true;
    self->Menu::onInit();
}

PushButton* fn_1_341AB4() {
    return 0;
}

LayoutUIControl* fn_1_341ABC(MissionTutorial* self, s32 index) {
    if (index == 0) {
        self->addControl(self->mControlCount++, &self->mMessageWindow, 0);
        self->mMessageWindow.load("message_window", "MessageWindowQuarter", "MessageWindowQuarterTutorial");
        self->mMessageWindow.setMessage(0, 0);
        return &self->mMessageWindow;
    }
    LayoutUIControl* movie = new LayoutUIControl();
    self->addControl(self->mControlCount++, movie, 0);
    ControlLoader loader(movie);
    const char* animations[] = {0, 0};
    loader.load("control", "TutorialMovie", "MovieTest", animations);
    return movie;
}

void fn_1_341BBC(MissionTutorial* self) {
    self->mMessageWindow.setMessage(self->mMessageId + 50, 0);
    s32 message = self->mMessageId;
    self->mTitleBmg = message;
    Menu_loadMovies(self, &lbl_1_data_27568[message - 0xf3c], 1);
    self->Menu::onActivate();
}

void fn_1_341C28() {
}
}

namespace UI {
namespace Pages {

void MissionTutorial::onButtonClick(PushButton& button, u32) {
    if (button.mButtonId == -100) {
        loadPrevPage(button);
    }
}

} // namespace Pages
} // namespace UI

extern "C" void fn_1_341C40() {
}

namespace UI {
namespace Pages {

void MissionTutorial::onButtonDeselect(PushButton&, u32) {
}

void MissionTutorial::onBackPress(u32) {
    loadPrevPageWithDelay(0.0f);
}

} // namespace Pages
} // namespace UI

extern "C" {

void fn_1_341C54(MissionTutorial* self) {
    Menu_unloadMovies(self);
}

s32 fn_1_341C58(MissionTutorial* self) {
    return self->mPlayerBitfield;
}

s32 fn_1_341C60(MissionTutorial* self) {
    return self->mActivePlayerBitfield;
}

void fn_1_341C68(MissionTutorial* self, PushButton* button) {
    button->setOnClickHandler(self->mOnButtonClickHandler, false);
    button->setOnSelectHandler(self->mOnButtonSelectHandler);
    button->setOnDeselectHandler(self->mOnButtonDeselectHandler);
}

ControlsManipulatorManager* fn_1_341CC4(MissionTutorial* self) {
    return &self->mControlsManipulatorManager;
}

MissionTutorial* fn_1_341CCC(MissionTutorial* self, s32 type) {
    if (self != 0) {
        self->mMessageWindow.MessageWindowControl::~MessageWindowControl();
        self->mControlsManipulatorManager.ControlsManipulatorManager::~ControlsManipulatorManager();
        if (self != 0) {
            self->mBackButton.CtrlMenuBackButton::~CtrlMenuBackButton();
            __dt__Q22UI4PageFv(self, 0);
        }
        if (type > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

const RuntimeTypeInfo* fn_1_341D58() {
    return &MissionTutorial::typeInfo;
}

void* __vt__Q32UI5Pages15MissionTutorial[] = {
    0, 0, (void*)fn_1_341CCC, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)fn_1_341AA8, (void*)onDispose__Q22UI4PageFv,
    (void*)fn_1_341BBC, (void*)fn_1_341C54, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)fn_1_341C28,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)fn_1_341D58, (void*)fn_1_341C40, (void*)fn_1_341C60, (void*)fn_1_341C58,
    (void*)fn_1_341CC4, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)fn_1_341AB4, (void*)fn_1_341ABC, (void*)fn_1_341C68,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
