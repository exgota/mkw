// Menu page that asks the player for permission, downloads one large file from the online service and shows the result.
#include <rk_types.h>
#include <system/Nwc24Manager.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/page/Other/ActionLess.hpp>
#include <ui/page/Other/Approve.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/text/Text.hpp>

using nw4r::ut::detail::RuntimeTypeInfo;
using System::Nwc24Manager;
using UI::ManipulatorManager;
using UI::Page;
using UI::SectionMgr;
using UI::Pages::Approve;
using UI::Pages::AutoEnding;
using UI::Pages::MessageBox;

enum DownloadStep { STEP_CONFIRM, STEP_WAIT, STEP_DONE, STEP_LEAVE };
enum { FILE_BUFFER_SIZE = 0xBC00 };

struct DownloadPage : Page {
    ManipulatorManager mManipulatorManager; // 0x44
    s32 mStep;                              // 0x54
    void* mFileBuffer;                      // 0x58
};

#ifdef __MWERKS__
#pragma use_simple_stdpnew on
#endif
inline void* operator new(size_t, void* p) { return p; }

static inline void setVtable(void* object, void** vtable) {
    *(void***)object = vtable;
}

extern "C" {
RuntimeTypeInfo typeInfo__Q32UI5Pages15NetworkDownload(&Page::typeInfo);
extern void* lbl_1_data_E2EC[]; // function table of this page

void* __nwa__FUli(u32 size, int alignment);
void __dt__Q22UI4PageFv(Page* self, int freeMemory);
bool fn_1_15D380(Nwc24Manager* manager, void* buffer); // starts the download

// Base virtuals referenced by manual vtable below.
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onDeactivate__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
}

extern "C" {

DownloadPage* __ct__Q32UI5Pages6PageBCFv(DownloadPage* self) {
    new (static_cast<Page*>(self)) Page();
    setVtable(self, lbl_1_data_E2EC);
    new (&self->mManipulatorManager) ManipulatorManager();
    return self;
}

DownloadPage* fn_1_16A890(DownloadPage* self, int freeMemory) {
    if (self) {
        self->mManipulatorManager.ManipulatorManager::~ManipulatorManager();
        __dt__Q22UI4PageFv(self, 0);
        if (freeMemory > 0) ::operator delete(self);
    }
    return self;
}

// onInit
void fn_1_16A8F8(DownloadPage* self) {
    self->mManipulatorManager.init(0, false);
    self->setManipulatorManager(&self->mManipulatorManager);
    self->initControlGroup(0);
    self->mFileBuffer = __nwa__FUli(FILE_BUFFER_SIZE, 0x20);
    self->mStep = STEP_CONFIRM;
    self->setTransitionSound(0, 0);
}

// onDispose
void fn_1_16A980(DownloadPage* self) { ::operator delete[](self->mFileBuffer); }

// onActivate: asks for permission first
void fn_1_16A988(DownloadPage* self) {
    self->mStep = STEP_CONFIRM;
    Approve* confirm = UI::dynamicCast<Approve>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_APPROVE]);
    confirm->reset();
    confirm->setTitleMessage(6900, 0);
    confirm->setMessageWindowMessage(6901, 0);
    self->addPageLayer(UI::PAGE_APPROVE, 0);
}

// beforeEntranceAnimations
void Page_endExitState_8067AE40(DownloadPage* self) { self->endState(); }

// beforeExitAnimations
void fn_1_16AA90(DownloadPage* self) { self->endExitState(); }

// onResume: runs when the page on top of this one has closed
void fn_1_16AA94(DownloadPage* self) {
    switch (self->mStep) {
    case STEP_CONFIRM: {
        Approve* confirm = UI::dynamicCast<Approve>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_APPROVE]);
        if (confirm->mResult == Approve::RESULT_APPROVED) {
            AutoEnding* wait = UI::castPage<AutoEnding>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_AUTO_ENDING2]);
            wait->resetText();
            wait->setTitleText(6900, 0);
            wait->setMessageWindowText(6902, 0);
            fn_1_15D380(System::ptr_Nwc24Manager, self->mFileBuffer);
            self->mStep = STEP_WAIT;
            self->addPageLayer(UI::PAGE_AUTO_ENDING2, 0);
        } else {
            self->changeSectionBySceneChange(UI::SECTION_CHANNEL_FROM_MENU, 1, 0.0f);
        }
        break;
    }
    case STEP_DONE: {
        MessageBox* message = UI::castPage<MessageBox>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_MESSAGEBOX]);
        message->reset();
        message->setTitleText(6900, 0);
        if (System::ptr_Nwc24Manager->getJobResult() == Nwc24Manager::JOB_RESULT_SUCCESS) {
            message->setMessageWindowText(6903, 0);
            self->playSound(0x50, -1);
        } else {
            UI::Text::Info info;
            info.mIntToPass[0] = System::ptr_Nwc24Manager->getShownErrorCode();
            int text;
            switch (System::ptr_Nwc24Manager->getFailure()) {
            case 1: text = 6310; break;
            case 2: text = 6311; break;
            case 3: text = 6312; break;
            case 4: text = 6313; break;
            case 5: text = 6314; break;
            case 6: text = 6315; break;
            case 8: text = 6317; break;
            case Nwc24Manager::FAILURE_SYSTEM_MEMORY:
                SectionMgr::sInstance->mRksysRequester->showMemoryError();
                self->endStateAnimated(-1, 0.0f);
                return;
            default: text = 6310; break;
            }
            message->setMessageWindowText(text, &info);
        }
        self->mStep = STEP_LEAVE;
        self->addPageLayer(UI::PAGE_MESSAGEBOX, 0);
        break;
    }
    case STEP_LEAVE:
        self->changeSectionBySceneChange(UI::SECTION_CHANNEL_FROM_MENU, 0, 0.0f);
        break;
    }
}

// afterControlUpdate: closes the "please wait" page when the download is over
void fn_1_16AE5C(DownloadPage* self) {
    if (self->mCurrentState == UI::STATE_ACTIVE && self->mStep == STEP_WAIT &&
        System::ptr_Nwc24Manager->getJobState() != Nwc24Manager::JOB_STATE_RUNNING) {
        AutoEnding* wait = UI::dynamicCast<AutoEnding>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_AUTO_ENDING2]);
        self->mStep = STEP_DONE;
        wait->requestEnd();
    }
}

const RuntimeTypeInfo* EffectMgr_GetRuntimeTypeInfo() { return &typeInfo__Q32UI5Pages15NetworkDownload; }

void* lbl_1_data_E2EC[] = {
    0, 0, (void*)fn_1_16A890, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)fn_1_16A8F8, (void*)fn_1_16A980,
    (void*)fn_1_16A988, (void*)onDeactivate__Q22UI4PageFv, (void*)Page_endExitState_8067AE40, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)fn_1_16AA90, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)fn_1_16AE5C,
    (void*)onUpdate__Q22UI4PageFv, (void*)fn_1_16AA94, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)EffectMgr_GetRuntimeTypeInfo,
};
}
