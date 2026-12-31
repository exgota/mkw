// The three menu pages that invite a Wii friend to Mario Kart Wii by a letter: the explanation, the list of the friends
// (five per sheet) and the page that sends the letter.
#include <stdio.h>
#include <rk_types.h>
#include <system/GameScene.hpp>
#include <system/Nwc24Manager.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/Animation.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/SheetSelect.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/mii/MiiGroup.hpp>
#include <ui/page/Other/ActionLess.hpp>
#include <ui/page/Other/Approve.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/section/RKSYSRequester.hpp>
#include <ui/section/SectionMgr.hpp>

using nw4r::ut::detail::RuntimeTypeInfo;
using System::GameScene;
using System::Nwc24Manager;
using System::SaveDataManager;
using UI::Action;
using UI::AnimationGroup;
using UI::ControlLoader;
using UI::ControlsManipulatorManager;
using UI::CtrlMenuBackButton;
using UI::CtrlMenuInstructionText;
using UI::CtrlMenuPageTitleText;
using UI::LayoutUIControl;
using UI::LayoutUIControlScaleFade;
using UI::ManipulatorManager;
using UI::MessageWindowControl;
using UI::MiiGroup;
using UI::Page;
using UI::PageId;
using UI::PtmfHolderBase_1A;
using UI::PtmfHolderBase_2A;
using UI::PushButton;
using UI::SectionId;
using UI::SectionMgr;
using UI::SheetSelectControl;
using UI::SheetSelectControlScaleFade;
using UI::Pages::ActionLess;
using UI::Pages::Approve;
using UI::Pages::AutoEnding;
using UI::Pages::MessageBox;

enum { ANIMATION_FORWARD = 0, ANIMATION_BACK = 1, PAGE_STATE_ACTIVE = 4 };
enum { FRIENDS_PER_SHEET = 5 };

// A pointer to a member function, and an event handler that calls it on a page
struct MemberPointer {
    int thisOffset;
    int tableOffset; // -1: not virtual
    void* function;
};
struct Handler {
    const void* functions;
    void* page;
    MemberPointer function;
    void set(const void* table, void* target, MemberPointer pointer) {
        functions = table;
        page = target;
        function = pointer;
    }
};
struct HandlerTarget;
struct HandlerCall {
    const void* functions;
    HandlerTarget* page;
    void (HandlerTarget::*function)(void*, u32);
};
struct ShortHandlerCall {
    const void* functions;
    HandlerTarget* page;
    void (HandlerTarget::*function)(u32);
};

// Five buttons that slide in and out together
struct WiiFriendSelectControl : LayoutUIControl {
    PushButton buttons[FRIENDS_PER_SHEET];

    void setHandler(const Handler* handler);
    void activate();
    void deactivate(u32 animation);
    void playAnimation(u32 animation);
    void selectDefault(u32 player, int slot);
};

struct InvitationExplanationPage : Page {
    Handler buttonHandler;
    Handler backHandler;
    ControlsManipulatorManager input;
    CtrlMenuPageTitleText title;
    MessageWindowControl window;
    PushButton nextButton;
    CtrlMenuBackButton backButton;
};
struct WiiFriendSelectPage : Page {
    Handler friendHandler;
    Handler rightHandler;
    Handler leftHandler;
    Handler backButtonHandler;
    Handler backHandler;
    ControlsManipulatorManager input;
    CtrlMenuPageTitleText title;
    WiiFriendSelectControl sheets[2];
    SheetSelectControlScaleFade arrows;
    LayoutUIControlScaleFade sheetNumber;
    CtrlMenuBackButton backButton;
    CtrlMenuInstructionText instruction;
    WiiFriendSelectControl* currentSheet;
    WiiFriendSelectControl* otherSheet;
    int friendCount;
    int sheetCount;
    int sheetIndex;
    int selectedSlot;
    MiiGroup miis;
    MiiGroup unusedMiis;
};
struct InvitationSendPage : Page {
    ManipulatorManager input;
    int step;
    int friendIndex;
    int nextPage;
    void* letterBuffer;
    u32 unk64;
    u8 letterText[0x38];
    u8 letterContent[0x10];
};

struct WiiFriend {
    u64 wiiNumber;
    RFLCreateID miiId;
    wchar_t name[12];
};
struct WiiFriendList {
    int count;
    WiiFriend friends[100];
};

enum {
    SHEET_HIDE = 0,
    SHEET_SLIDE_IN_FROM_LEFT = 1,
    SHEET_SLIDE_IN_FROM_RIGHT = 2,
    SHEET_SHOW = 3,
    SHEET_SLIDE_OUT_TO_LEFT = 4,
    SHEET_SLIDE_OUT_TO_RIGHT = 5
};
enum { STEP_NONE = 0, STEP_CONFIRM = 1, STEP_SEND = 2, STEP_RESULT = 3, STEP_DONE = 4 };
enum { BUTTON_NEXT = 2, BUTTON_BACK = 3, RESULT_SUCCESS = 1, REQUEST_RUNNING = 1 };
enum {
    SECTION_CHANNEL = 0x7A,
    PAGE_WAIT = 0x4F,
    PAGE_MESSAGE = 0x51,
    PAGE_CONFIRM = 0x52,
    PAGE_EXPLANATION = 0xBD,
    PAGE_SELECT = 0xBE,
    PAGE_SEND = 0xBF
};

extern "C" {
extern const RuntimeTypeInfo typeInfo__Q22UI4Page;
extern const RuntimeTypeInfo typeInfo__Q22UI15LayoutUIControl;
RuntimeTypeInfo lbl_1_bss_4A50(&typeInfo__Q22UI4Page); // type of the explanation page
RuntimeTypeInfo lbl_1_bss_4A54(&typeInfo__Q22UI15LayoutUIControl); // type of the sheet with the five buttons
RuntimeTypeInfo lbl_1_bss_4A58(&typeInfo__Q22UI4Page); // type of the page that selects a friend
RuntimeTypeInfo lbl_1_bss_4A5C(&typeInfo__Q22UI4Page); // type of the page that sends the letter

void __ct__Q22UI4PageFv(void* self);
void __dt__Q22UI4PageFv(void* self, int freeMemory);
void __ct__Q22UI18ManipulatorManagerFv(ManipulatorManager* self);
void __dt__Q22UI18ManipulatorManagerFv(ManipulatorManager* self, int freeMemory);
void __ct__Q22UI26ControlsManipulatorManagerFv(ControlsManipulatorManager* self);
void __dt__Q22UI26ControlsManipulatorManagerFv(ControlsManipulatorManager* self, int freeMemory);
void __ct__Q22UI15LayoutUIControlFv(void* self);
void __dt__Q22UI15LayoutUIControlFv(void* self, int freeMemory);
void __ct__Q22UI20MessageWindowControlFv(void* self);
void __dt__Q22UI20MessageWindowControlFv(void* self, int freeMemory);
void __ct__Q22UI10PushButtonFv(void* self);
void __dt__Q22UI10PushButtonFv(void* self, int freeMemory);
void* __nwa__FUli(u32 size, int alignment);
void __construct_array(void* array, void* construct, void* destroy, u32 size, u32 count);
void __destroy_arr(void* array, void* destroy, u32 size, u32 count);
void __ct__Q22UI24LayoutUIControlScaleFadeFv(void* self);
void __dt__Q22UI24LayoutUIControlScaleFadeFv(void* self, int freeMemory);
void __ct__Q22UI18SheetSelectControlFv(void* self);
void __dt__Q22UI18SheetSelectControlFv(void* self, int freeMemory);
void __ct__Q22UI8MiiGroupFv(MiiGroup* self);
void __dt__Q22UI8MiiGroupFv(MiiGroup* self, int freeMemory);
void MiiNameMsgPrinter_construct(void* letterText);
void MiiNameMsgPrinter_destroy(void* letterText, int freeMemory);
void MiiNameMsgPrinter_load(void* letterText);
void MiiNameMsgPrinter_printMessage(void* letterText, int message);
WiiFriendList* fn_1_158D4C(Nwc24Manager* manager); // the Wii friends who can be invited
void fn_1_161798(Nwc24Manager* manager, u64 wiiNumber, const void* content, void* buffer); // sends the letter

void fn_1_156764(InvitationExplanationPage* self, PushButton* button);
void fn_1_1567E0(InvitationExplanationPage* self);
void fn_1_15769C(WiiFriendSelectPage* self);
void fn_1_157800(WiiFriendSelectPage* self, PushButton* button);
void fn_1_1578F8(WiiFriendSelectPage* self);
void fn_1_157A04(WiiFriendSelectPage* self);
void fn_1_157B0C(WiiFriendSelectPage* self, PushButton* button);
void fn_1_157B48(WiiFriendSelectPage* self);

extern MemberPointer lbl_1_data_DF48, lbl_1_data_DF54;
extern void *lbl_1_data_DFC0[], *lbl_1_data_E024[], *lbl_1_data_E088[], *lbl_1_data_E094[], *lbl_1_data_E0AC[], *lbl_1_data_E0B8[];
extern void *lbl_1_data_E0F4[], *lbl_1_data_E158[], *lbl_1_data_E164[];
// tables of the arrows, the instruction text, the page title and the back button
extern void *__vt__Q22UI27SheetSelectControlScaleFade[], *__vt__Q22UI23CtrlMenuInstructionText[], *__vt__Q22UI21CtrlMenuPageTitleText[], *__vt__Q22UI18CtrlMenuBackButton[];
}

struct TextInfo : UI::Text::Info {};
static inline bool hasMii(const MiiGroup* miis, u32 index) {
    return const_cast<MiiGroup*>(miis)->getMii(index) != nullptr;
}

template <typename T, const RuntimeTypeInfo* Type> static inline T* derivedCast(Page* page) {
    const RuntimeTypeInfo* type = Type;
    if (page && page->GetRuntimeTypeInfo()->IsDerivedFrom(type)) return (T*)page;
    return 0;
}
template <typename T, const RuntimeTypeInfo* Type> static inline T* dynamicCast(Page* page) {
    if (page == 0) return 0;
    return derivedCast<T, Type>(page);
}
template <typename T, const RuntimeTypeInfo* Type> static inline T* getPage(Page* page) {
    if (page == 0) return 0;
    const RuntimeTypeInfo* type = Type;
    if (page && page->GetRuntimeTypeInfo()->IsDerivedFrom(type)) return (T*)page;
    return 0;
}

inline void WiiFriendSelectControl::setHandler(const Handler* handler) {
    for (int i = 0; i < FRIENDS_PER_SHEET; i++) {
        buttons[i].setOnClickHandler(
            *reinterpret_cast<const PtmfHolderBase_2A<void, PushButton&, u32>*>(handler), false);
    }
}
inline void WiiFriendSelectControl::playAnimation(u32 animation) {
    mAnimator.getAnimationGroupById(0).playAnimationAtFrame(animation, 0.0f);
}
inline void WiiFriendSelectControl::activate() {
    playAnimation(SHEET_SHOW);
    for (int i = 0; i < FRIENDS_PER_SHEET; i++) {
        if (buttons[i].mButtonId >= 0) buttons[i].setPlayerBitfield(1);
        else buttons[i].setPlayerBitfield(0);
    }
}
inline void WiiFriendSelectControl::deactivate(u32 animation) {
    playAnimation(animation);
    for (int i = 0; i < FRIENDS_PER_SHEET; i++) buttons[i].setPlayerBitfield(0);
}
inline void WiiFriendSelectControl::selectDefault(u32 player, int slot) { buttons[slot].selectInitial(player); }

extern "C" {
void* __ct__Q32UI5Pages6PageBDFv(InvitationExplanationPage* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_E0F4;
    self->buttonHandler.set(lbl_1_data_E164, self, lbl_1_data_DF48);
    self->backHandler.set(lbl_1_data_E158, self, lbl_1_data_DF54);
    __ct__Q22UI26ControlsManipulatorManagerFv(&self->input);
    CtrlMenuPageTitleText* title = &self->title;
    __ct__Q22UI15LayoutUIControlFv(title);
    *(void**)title = __vt__Q22UI21CtrlMenuPageTitleText;
    __ct__Q22UI20MessageWindowControlFv(&self->window);
    __ct__Q22UI10PushButtonFv(&self->nextButton);
    CtrlMenuBackButton* back = &self->backButton;
    __ct__Q22UI10PushButtonFv(back);
    *(void**)back = __vt__Q22UI18CtrlMenuBackButton;
    back->mBmgId = 2001;
    back->mIsFading = 0;
    back->mFade = 0.0f;
    return self;
}

void* fn_1_1564CC(InvitationExplanationPage* self, int freeMemory) {
    if (self) {
        CtrlMenuBackButton* back = &self->backButton;
        if (back) __dt__Q22UI10PushButtonFv(back, 0);
        __dt__Q22UI10PushButtonFv(&self->nextButton, -1);
        __dt__Q22UI20MessageWindowControlFv(&self->window, -1);
        CtrlMenuPageTitleText* title = &self->title;
        if (title) __dt__Q22UI15LayoutUIControlFv(title, 0);
        __dt__Q22UI26ControlsManipulatorManagerFv(&self->input, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (freeMemory > 0) ::operator delete(self);
    }
    return self;
}

void fn_1_15656C(InvitationExplanationPage* self) {
    self->input.init(1, false);
    self->setManipulatorManager(&self->input);
    self->input.setDistanceFunc(1);
    self->input.setGlobalHandler(
        (Action)1, *reinterpret_cast<const PtmfHolderBase_1A<void, u32>*>(&self->backHandler), false, false);
    self->initControlGroup(4);
    self->addControl(0, &self->title, 0);
    self->title.load(false);
    self->addControl(1, &self->window, 0);
    self->window.load("message_window", "MessageWindow", "MessageWindow");
    self->addControl(2, &self->nextButton, 0);
    self->nextButton.load("button", "InvitationExplanationButton", "Next", 1, 0, false);
    self->nextButton.setMessage(7003, 0);
    self->nextButton.mButtonId = BUTTON_NEXT;
    self->nextButton.setOnClickHandler(
        *reinterpret_cast<const PtmfHolderBase_2A<void, PushButton&, u32>*>(&self->buttonHandler), false);
    self->addControl(3, &self->backButton, 0);
    self->backButton.load("button", "Back", "ButtonBack", 1, 0, true);
    self->backButton.mButtonId = BUTTON_BACK;
    self->backButton.setOnClickHandler(
        *reinterpret_cast<const PtmfHolderBase_2A<void, PushButton&, u32>*>(&self->buttonHandler), false);
    self->nextButton.selectInitial(0);
}

void fn_1_1566F8(InvitationExplanationPage* self) {
    self->nextButton.selectInitial(0);
    self->title.LayoutUIControl::setMessage(6700, 0);
    self->window.setMessage(6701, 0);
}

int fn_1_15674C(const InvitationExplanationPage* self) {
    int page = -1;
    if (self->mAnimDirection == ANIMATION_FORWARD) page = PAGE_SELECT;
    return page;
}

void fn_1_156764(InvitationExplanationPage* self, PushButton* button) {
    switch (button->mButtonId) {
    case BUTTON_NEXT: self->endStateAnimated(ANIMATION_FORWARD, button->getAnimationFrameSize()); break;
    case BUTTON_BACK: self->changeSectionBySceneChange((SectionId)SECTION_CHANNEL, ANIMATION_BACK, button->getAnimationFrameSize()); break;
    }
}

void fn_1_1567E0(InvitationExplanationPage* self) { self->changeSectionBySceneChange((SectionId)SECTION_CHANNEL, ANIMATION_BACK, 0.0f); }

const char* WiiFriendSelectControl_getTypeName() { return "WiiFriendSelectControl"; }

void* fn_1_156810(WiiFriendSelectControl* self) {
    __ct__Q22UI15LayoutUIControlFv(self);
    *(void**)self = lbl_1_data_E0B8;
    __construct_array(self->buttons, (void*)__ct__Q22UI10PushButtonFv, (void*)__dt__Q22UI10PushButtonFv, sizeof(PushButton), FRIENDS_PER_SHEET);
    return self;
}

void* fn_1_15686C(WiiFriendSelectControl* self, int freeMemory) {
    if (self) {
        __destroy_arr(self->buttons, (void*)__dt__Q22UI10PushButtonFv, sizeof(PushButton), FRIENDS_PER_SHEET);
        __dt__Q22UI15LayoutUIControlFv(self, 0);
        if (freeMemory > 0) ::operator delete(self);
    }
    return self;
}

static const char __attribute__((aligned(4))) slideGroup[] = "Slide";
static const char __attribute__((aligned(4))) hideName[] = "Hide";
static const char __attribute__((aligned(8))) slideInFromLeftName[] = "SlideInFromLeft";
static const char __attribute__((aligned(4))) slideInFromRightName[] = "SlideInFromRight";
static const char __attribute__((aligned(4))) showName[] = "Show";
static const char __attribute__((aligned(4))) slideOutToLeftName[] = "SlideOutToLeft";
static const char __attribute__((aligned(8))) slideOutToRightName[] = "SlideOutToRight";

void fn_1_1568E0(WiiFriendSelectControl* self) {
    {
        ControlLoader loader(self);
        const char* animations[] = {slideGroup, hideName, slideInFromLeftName, slideInFromRightName, showName, slideOutToLeftName, slideOutToRightName, 0, 0};
        loader.load("globe", "WiiFriendSelectBase", "CommentSelect", animations);
        AnimationGroup& slide = self->mAnimator.getAnimationGroupById(0);
        slide.playAnimationAtFrame(SHEET_HIDE, 0.0f);
    }
    self->initControlGroup(FRIENDS_PER_SHEET);
    for (int i = 0; i < FRIENDS_PER_SHEET; i++) {
        self->addControl(i, &self->buttons[i]);
        self->buttons[i].load("button", "WiiFriendSelectOption", "Option", 1, 0, false);
        char pane[16];
        snprintf(pane, 15, "Option%d", i);
        self->buttons[i].setRootPane(pane);
        self->buttons[i].mButtonId = i;
    }
}

void fn_1_156A34() {}

// Shows the sheet for good when it has slid in
void fn_1_156A38(WiiFriendSelectControl* self) {
    AnimationGroup& slide = self->mAnimator.getAnimationGroupById(0);
    if (slide.mCurAnimation == SHEET_SLIDE_IN_FROM_LEFT || slide.mCurAnimation == SHEET_SLIDE_IN_FROM_RIGHT) {
        if (self->mAnimator.getAnimationGroupById(0).mIsActive == false) {
            for (int i = 0; i < FRIENDS_PER_SHEET; i++) {
                if (self->buttons[i].mButtonId >= 0) {
                    self->buttons[i].setPlayerBitfield(1);
                    if (i == 0) self->buttons[i].select(0);
                }
            }
            self->playAnimation(SHEET_SHOW);
        }
    }
    self->mIsHidden = self->mAnimator.getAnimationGroupById(0).mCurAnimation == SHEET_HIDE;
}

void fn_1_156B30(WiiFriendSelectControl* self) {
    self->playAnimation(SHEET_SHOW);
    for (int i = 0; i < FRIENDS_PER_SHEET; i++) {
        if (self->buttons[i].mButtonId >= 0) self->buttons[i].setPlayerBitfield(1);
        else self->buttons[i].setPlayerBitfield(0);
    }
}

void fn_1_156BC8(WiiFriendSelectControl* self) {
    self->playAnimation(SHEET_HIDE);
    for (int i = 0; i < FRIENDS_PER_SHEET; i++) self->buttons[i].setPlayerBitfield(0);
}

void fn_1_156C38(WiiFriendSelectControl* self, bool fromRight) {
    if (fromRight) self->playAnimation(SHEET_SLIDE_IN_FROM_RIGHT);
    else self->playAnimation(SHEET_SLIDE_IN_FROM_LEFT);
}

void fn_1_156C98(WiiFriendSelectControl* self, bool toLeft) {
    if (toLeft) self->playAnimation(SHEET_SLIDE_OUT_TO_LEFT);
    else self->playAnimation(SHEET_SLIDE_OUT_TO_RIGHT);
    for (int i = 0; i < FRIENDS_PER_SHEET; i++) self->buttons[i].setPlayerBitfield(0);
}

bool fn_1_156D30(const WiiFriendSelectControl* self) { return self->mAnimator.getAnimationGroupById(0).mCurAnimation == SHEET_SHOW; }

bool fn_1_156D68(const WiiFriendSelectControl* self) { return self->mAnimator.getAnimationGroupById(0).mCurAnimation == SHEET_HIDE; }

void fn_1_156D9C(WiiFriendSelectControl* self, int slot, int id, u32 message, const UI::Text::Info* info, const MiiGroup* miis, u8 mii) {
    self->buttons[slot].mButtonId = id;
    if (id >= 0) {
        self->buttons[slot].mIsHidden = false;
        self->buttons[slot].setMessage(message, info);
        if (miis && hasMii(miis, mii)) {
            self->buttons[slot].setMiiPane("mii", *miis, mii, 0);
            self->buttons[slot].setPaneVisibility("mii", true);
        } else {
            self->buttons[slot].setPaneVisibility("mii", false);
        }
    } else {
        self->buttons[slot].mIsHidden = true;
    }
}

void fn_1_156E80(WiiFriendSelectControl* self, const Handler* handler) {
    for (int i = 0; i < FRIENDS_PER_SHEET; i++) {
        self->buttons[i].setOnClickHandler(
            *reinterpret_cast<const PtmfHolderBase_2A<void, PushButton&, u32>*>(handler), false);
    }
}

void fn_1_156EE0(WiiFriendSelectControl* self, u32 player, int slot) { self->selectDefault(player, slot); }

MemberPointer lbl_1_data_DF48 = {0, -1, (void*)fn_1_156764};
MemberPointer lbl_1_data_DF54 = {0, -1, (void*)fn_1_1567E0};
static MemberPointer friendPointer = {0, -1, (void*)fn_1_157800};
static MemberPointer rightPointer = {0, -1, (void*)fn_1_1578F8};
static MemberPointer leftPointer = {0, -1, (void*)fn_1_157A04};
static MemberPointer backButtonPointer = {0, -1, (void*)fn_1_157B0C};
static MemberPointer backPointer = {0, -1, (void*)fn_1_157B48};

void* __ct__Q32UI5Pages6PageBEFv(WiiFriendSelectPage* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_E024;
    self->friendHandler.set(lbl_1_data_E0AC, self, friendPointer);
    self->rightHandler.set(lbl_1_data_E094, self, rightPointer);
    self->leftHandler.set(lbl_1_data_E094, self, leftPointer);
    self->backButtonHandler.set(lbl_1_data_E0AC, self, backButtonPointer);
    self->backHandler.set(lbl_1_data_E088, self, backPointer);
    __ct__Q22UI26ControlsManipulatorManagerFv(&self->input);
    CtrlMenuPageTitleText* title = &self->title;
    __ct__Q22UI15LayoutUIControlFv(title);
    *(void**)title = __vt__Q22UI21CtrlMenuPageTitleText;
    __construct_array(self->sheets, (void*)fn_1_156810, (void*)fn_1_15686C, sizeof(WiiFriendSelectControl), 2);
    SheetSelectControlScaleFade* arrows = &self->arrows;
    __ct__Q22UI18SheetSelectControlFv(arrows);
    *(void**)arrows = __vt__Q22UI27SheetSelectControlScaleFade;
    __ct__Q22UI24LayoutUIControlScaleFadeFv(&self->sheetNumber);
    CtrlMenuBackButton* back = &self->backButton;
    __ct__Q22UI10PushButtonFv(back);
    *(void**)back = __vt__Q22UI18CtrlMenuBackButton;
    back->mBmgId = 2001;
    back->mIsFading = 0;
    back->mFade = 0.0f;
    CtrlMenuInstructionText* instruction = &self->instruction;
    __ct__Q22UI15LayoutUIControlFv(instruction);
    *(void**)instruction = __vt__Q22UI23CtrlMenuInstructionText;
    __ct__Q22UI8MiiGroupFv(&self->miis);
    __ct__Q22UI8MiiGroupFv(&self->unusedMiis);
    return self;
}

void* fn_1_157100(WiiFriendSelectPage* self, int freeMemory) {
    if (self) {
        __dt__Q22UI8MiiGroupFv(&self->unusedMiis, -1);
        __dt__Q22UI8MiiGroupFv(&self->miis, -1);
        if (&self->instruction) __dt__Q22UI15LayoutUIControlFv(&self->instruction, 0);
        if (&self->backButton) __dt__Q22UI10PushButtonFv(&self->backButton, 0);
        __dt__Q22UI24LayoutUIControlScaleFadeFv(&self->sheetNumber, -1);
        if (&self->arrows) __dt__Q22UI18SheetSelectControlFv(&self->arrows, 0);
        __destroy_arr(self->sheets, (void*)fn_1_15686C, sizeof(WiiFriendSelectControl), 2);
        if (&self->title) __dt__Q22UI15LayoutUIControlFv(&self->title, 0);
        __dt__Q22UI26ControlsManipulatorManagerFv(&self->input, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (freeMemory > 0) ::operator delete(self);
    }
    return self;
}

void fn_1_1571E4(WiiFriendSelectPage* self) {
    int count = fn_1_158D4C(System::ptr_Nwc24Manager)->count;
    self->friendCount = count;
    self->sheetCount = (count - 1) / FRIENDS_PER_SHEET + 1;
    self->sheetIndex = 0;
    GameScene* scene = getGameScene();
    self->miis.init(self->friendCount, 1, scene->mStructHeaps.mpHeaps[HeapCollection::HEAP_ID_MEM1]);
    if (SaveDataManager::spInstance->getShowMiisFlag()) {
        for (int i = 0; i < self->friendCount; i++) {
            WiiFriendList* list = fn_1_158D4C(System::ptr_Nwc24Manager);
            self->miis.loadMii(i, &list->friends[i].miiId);
        }
    }
    self->input.init(1, false);
    self->setManipulatorManager(&self->input);
    self->input.setDistanceFunc(1);
    self->initControlGroup(7);
    self->addControl(0, &self->title, 0);
    self->title.load(false);
    self->addControl(1, &self->sheets[0], 0);
    fn_1_1568E0(&self->sheets[0]);
    self->addControl(2, &self->sheets[1], 0);
    fn_1_1568E0(&self->sheets[1]);
    self->addControl(3, &self->arrows, 0);
    self->arrows.load("button", "WiiFriendSelectArrowRight", "ButtonArrowRight", "WiiFriendSelectArrowLeft", "ButtonArrowLeft", 1, false, false);
    self->addControl(4, &self->sheetNumber, 0);
    {
        ControlLoader loader(&self->sheetNumber);
        loader.load("control", "WiiFriendSelectPageNum", "MessageSelectPageNum", 0);
    }
    self->addControl(5, &self->backButton, 0);
    self->backButton.load("button", "Back", "ButtonBack", 1, 0, true);
    self->arrows.setRightArrowHandler(
        *reinterpret_cast<const PtmfHolderBase_2A<void, SheetSelectControl&, u32>*>(&self->rightHandler));
    self->arrows.setLeftArrowHandler(
        *reinterpret_cast<const PtmfHolderBase_2A<void, SheetSelectControl&, u32>*>(&self->leftHandler));
    self->backButton.setOnClickHandler(
        *reinterpret_cast<const PtmfHolderBase_2A<void, PushButton&, u32>*>(&self->backButtonHandler), false);
    self->input.setGlobalHandler(
        (Action)1, *reinterpret_cast<const PtmfHolderBase_1A<void, u32>*>(&self->backHandler), false, false);
    self->backButton.selectInitial(0);
    self->unusedMiis.init(10, 0, nullptr);
    self->addControl(6, &self->instruction, 0);
    self->instruction.load();
    self->instruction.setMessage(6702, 0);
}

void fn_1_1574BC(WiiFriendSelectPage* self) {
    if (self->mAnimDirection == ANIMATION_FORWARD) {
        self->sheetIndex = 0;
        self->selectedSlot = 0;
    }
    self->title.LayoutUIControl::setMessage(6700, 0);
    self->backButton.selectInitial(0);
    self->currentSheet = &self->sheets[0];
    self->otherSheet = &self->sheets[1];
    self->sheets[0].setHandler(&self->friendHandler);
    self->sheets[1].setHandler(&self->friendHandler);
    self->arrows.setArrowsEnabled(self->sheetCount > 1, self->sheetCount > 1);
    fn_1_15769C(self);
    self->currentSheet->activate();
    self->otherSheet->deactivate(SHEET_HIDE);
    if (self->friendCount > 0) self->currentSheet->selectDefault(0, self->selectedSlot);
}

void fn_1_157694() {}
void fn_1_157698() {}

// Fills the current sheet with the friends that belong on it
void fn_1_15769C(WiiFriendSelectPage* self) {
    int index;
    int first = self->sheetIndex * FRIENDS_PER_SHEET;
    int i = 0;
    while (i < FRIENDS_PER_SHEET) {
        index = i + first;
        if (index < self->friendCount) {
            TextInfo info;
            info.mStrings[0] = fn_1_158D4C(System::ptr_Nwc24Manager)->friends[index].name;
            WiiFriendSelectControl* sheet = self->currentSheet;
            sheet->buttons[i].mButtonId = index;
            if (index >= 0) {
                sheet->buttons[i].mIsHidden = false;
                sheet->buttons[i].setMessage(6602, &info);
                if (&self->miis && hasMii(&self->miis, index)) {
                    sheet->buttons[i].setMiiPane("mii", self->miis, index, 0);
                    sheet->buttons[i].setPaneVisibility("mii", true);
                } else {
                    sheet->buttons[i].setPaneVisibility("mii", false);
                }
            } else {
                sheet->buttons[i].mIsHidden = true;
            }
        } else {
            PushButton* button = &self->currentSheet->buttons[i];
            button->mButtonId = -1;
            button->mIsHidden = true;
        }
        i++;
    }
    TextInfo info;
    info.mIntToPass[0] = self->sheetIndex + 1;
    info.mIntToPass[1] = self->sheetCount;
    self->sheetNumber.setMessage(2009, &info);
}

void fn_1_157800(WiiFriendSelectPage* self, PushButton* button) {
    InvitationSendPage* page = dynamicCast<InvitationSendPage, &lbl_1_bss_4A5C>(
        SectionMgr::sInstance->mCurSection->mPages[PAGE_SEND]);
    int index = button->mButtonId;
    page->friendIndex = index;
    self->selectedSlot = index % FRIENDS_PER_SHEET;
    self->endStateAnimated(ANIMATION_FORWARD, button->getAnimationFrameSize());
}

void fn_1_1578F8(WiiFriendSelectPage* self) {
    if (static_cast<const WiiFriendSelectControl*>(self->currentSheet)->mAnimator.getAnimationGroupById(0).mCurAnimation != SHEET_SHOW) return;
    if (static_cast<const WiiFriendSelectControl*>(self->otherSheet)->mAnimator.getAnimationGroupById(0).mCurAnimation != SHEET_HIDE) return;
    self->currentSheet->deactivate(SHEET_SLIDE_OUT_TO_LEFT);
    self->sheetIndex++;
    if (self->sheetIndex >= self->sheetCount) self->sheetIndex = 0;
    WiiFriendSelectControl* sheet = self->currentSheet;
    self->currentSheet = self->otherSheet;
    self->otherSheet = sheet;
    fn_1_15769C(self);
    self->currentSheet->playAnimation(SHEET_SLIDE_IN_FROM_RIGHT);
}

void fn_1_157A04(WiiFriendSelectPage* self) {
    if (static_cast<const WiiFriendSelectControl*>(self->currentSheet)->mAnimator.getAnimationGroupById(0).mCurAnimation != SHEET_SHOW) return;
    if (static_cast<const WiiFriendSelectControl*>(self->otherSheet)->mAnimator.getAnimationGroupById(0).mCurAnimation != SHEET_HIDE) return;
    self->currentSheet->deactivate(SHEET_SLIDE_OUT_TO_RIGHT);
    self->sheetIndex--;
    if (self->sheetIndex < 0) self->sheetIndex = self->sheetCount - 1;
    WiiFriendSelectControl* sheet = self->currentSheet;
    self->currentSheet = self->otherSheet;
    self->otherSheet = sheet;
    fn_1_15769C(self);
    self->currentSheet->playAnimation(SHEET_SLIDE_IN_FROM_LEFT);
}

void fn_1_157B0C(WiiFriendSelectPage* self, PushButton* button) {
    float delay = button->getAnimationFrameSize();
    self->endStateAnimated(ANIMATION_BACK, delay);
}

void fn_1_157B48(WiiFriendSelectPage* self) { self->endStateAnimated(ANIMATION_BACK, 0.0f); }

int fn_1_157B58(const WiiFriendSelectPage* self) {
    int page = PAGE_EXPLANATION;
    if (self->mAnimDirection == ANIMATION_FORWARD) page = PAGE_SEND;
    return page;
}

void* __ct__Q32UI5Pages22MessageBoardInvitationFv(InvitationSendPage* self) {
    __ct__Q22UI4PageFv(self);
    *(void**)self = lbl_1_data_DFC0;
    __ct__Q22UI18ManipulatorManagerFv(&self->input);
    MiiNameMsgPrinter_construct(self->letterText);
    return self;
}

void* fn_1_157BBC(InvitationSendPage* self, int freeMemory) {
    if (self) {
        MiiNameMsgPrinter_destroy(self->letterText, -1);
        __dt__Q22UI18ManipulatorManagerFv(&self->input, -1);
        __dt__Q22UI4PageFv(self, 0);
        if (freeMemory > 0) ::operator delete(self);
    }
    return self;
}

void fn_1_157C30(InvitationSendPage* self) {
    self->input.init(0, false);
    self->setManipulatorManager(&self->input);
    self->initControlGroup(0);
    MiiNameMsgPrinter_load(self->letterText);
    self->letterBuffer = __nwa__FUli(0x2C4B8, 0x20);
    self->friendIndex = 0;
    self->step = STEP_NONE;
    self->setTransitionSound(0, 0);
}

void fn_1_157CC4(InvitationSendPage* self) { ::operator delete[](self->letterBuffer); }

void fn_1_157CCC(InvitationSendPage* self) {
    Approve* page = dynamicCast<Approve, &Approve::typeInfo>(SectionMgr::sInstance->mCurSection->mPages[PAGE_CONFIRM]);
    page->reset();
    page->setTitleMessage(6700, 0);
    TextInfo info;
    info.mStrings[0] = fn_1_158D4C(System::ptr_Nwc24Manager)->friends[self->friendIndex].name;
    page->setMessageWindowMessage(6703, &info);
    self->step = STEP_CONFIRM;
    self->addPageLayer((PageId)PAGE_CONFIRM, 0);
    self->nextPage = -1;
}

void Page_endExitState_806681B4(InvitationSendPage* self) { self->endState(); }

void fn_1_157E04(InvitationSendPage* self) { self->endExitState(); }

// The page that was opened on top of this one has been closed
void fn_1_157E08(InvitationSendPage* self) {
    switch (self->step) {
    case STEP_CONFIRM: {
        Approve* confirmPage = dynamicCast<Approve, &Approve::typeInfo>(SectionMgr::sInstance->mCurSection->mPages[PAGE_CONFIRM]);
        if (confirmPage->mResult == Approve::RESULT_APPROVED) {
            AutoEnding* waitPage = getPage<AutoEnding, &AutoEnding::typeInfo>(SectionMgr::sInstance->mCurSection->mPages[PAGE_WAIT]);
            waitPage->resetText();
            waitPage->setTitleText(6700, 0);
            waitPage->setMessageWindowText(6704, 0);
            MiiNameMsgPrinter_printMessage(self->letterText, 8492);
            Nwc24Manager* manager = System::ptr_Nwc24Manager;
            fn_1_161798(manager, fn_1_158D4C(manager)->friends[self->friendIndex].wiiNumber, self->letterContent, self->letterBuffer);
            self->step = STEP_SEND;
            self->addPageLayer((PageId)PAGE_WAIT, 0);
        } else {
            self->nextPage = PAGE_SELECT;
            self->step = STEP_NONE;
            self->endStateAnimated(ANIMATION_BACK, 0.0f);
        }
        break;
    }
    case STEP_RESULT: {
        MessageBox* page = getPage<MessageBox, &MessageBox::typeInfo>(SectionMgr::sInstance->mCurSection->mPages[PAGE_MESSAGE]);
        page->reset();
        page->setTitleText(6700, 0);
        if (System::ptr_Nwc24Manager->getJobResult() == RESULT_SUCCESS) {
            TextInfo info;
            info.mStrings[0] = fn_1_158D4C(System::ptr_Nwc24Manager)->friends[self->friendIndex].name;
            page->setMessageWindowText(6705, &info);
            self->playSound(0x50, -1);
        } else {
            TextInfo info;
            info.mIntToPass[0] = System::ptr_Nwc24Manager->getShownErrorCode();
            int message;
            switch (System::ptr_Nwc24Manager->getFailure()) {
            case 1: message = 6310; break;
            case 2: message = 6311; break;
            case 3: message = 6312; break;
            case 4: message = 6313; break;
            case 5: message = 6314; break;
            case 6: message = 6315; break;
            case 8: message = 6317; break;
            case 7:
                SectionMgr::sInstance->mRksysRequester->showMemoryError();
                self->endStateAnimated(-1, 0.0f);
                return;
            default: message = 6310; break;
            }
            page->setMessageWindowText(message, &info);
        }
        self->step = STEP_DONE;
        self->addPageLayer((PageId)PAGE_MESSAGE, 0);
        break;
    }
    case STEP_DONE: self->changeSectionBySceneChange((SectionId)SECTION_CHANNEL, 0, 0.0f); break;
    }
}

void fn_1_158224(InvitationSendPage* self) {
    if (self->mCurrentState == PAGE_STATE_ACTIVE && self->step == STEP_SEND && System::ptr_Nwc24Manager->getJobState() != REQUEST_RUNNING) {
        AutoEnding* waitPage = dynamicCast<AutoEnding, &AutoEnding::typeInfo>(SectionMgr::sInstance->mCurSection->mPages[PAGE_WAIT]);
        self->step = STEP_RESULT;
        waitPage->requestEnd();
    }
}

int fn_1_15830C(const InvitationSendPage* self) { return self->nextPage; }

const RuntimeTypeInfo* fn_1_158314() { return &lbl_1_bss_4A5C; }
const RuntimeTypeInfo* fn_1_158320() { return &lbl_1_bss_4A58; }
const RuntimeTypeInfo* fn_1_15832C() { return &lbl_1_bss_4A54; }
const RuntimeTypeInfo* fn_1_158338() { return &lbl_1_bss_4A50; }

void fn_1_158344(HandlerCall* self, void* sender, u32 player) { (self->page->*self->function)(sender, player); }
void fn_1_158374(HandlerCall* self, void* sender, u32 player) { (self->page->*self->function)(sender, player); }
void fn_1_1583A4(HandlerCall* self, void* sender, u32 player) { (self->page->*self->function)(sender, player); }
void fn_1_1583D4(ShortHandlerCall* self, u32 player) { (self->page->*self->function)(player); }
void fn_1_158404(ShortHandlerCall* self, u32 player) { (self->page->*self->function)(player); }

// The function tables of the pages and handlers
void getTypeName__Q22UI4PageCFv(); void isHomeMenuWorking__Q22UI4PageCFv(); void isDVDEnabled__Q22UI4PageFv(); void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf(); void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onDeactivate__Q22UI4PageFv(); void afterEntranceAnimations__Q22UI4PageFv(); void afterExitAnimations__Q22UI4PageFv(); void beforeControlUpdate__Q22UI4PageFv(); void onUpdate__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv(); void vf5C__Q22UI4PageFv(); void onDispose__Q22UI4PageFv(); void beforeEntranceAnimations__Q22UI4PageFv(); void beforeExitAnimations__Q22UI4PageFv();
void onResume__Q22UI4PageFv(); void init__Q22UI15LayoutUIControlFv(); void update__Q22UI15LayoutUIControlFv();
void draw__Q22UI15LayoutUIControlFi(); void setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf();
void onPlayAnimSound__Q22UI9UIControlFUlUl(); void vf30__Q22UI15LayoutUIControlFv(); void vf34__Q22UI9UIControlFv();
void loadLayout__Q22UI15LayoutUIControlFPCcPCc(); void afterControlUpdate__Q22UI4PageFv();
void* lbl_1_data_DFC0[] = {
    0, 0, (void*)fn_1_157BBC, (void*)getTypeName__Q22UI4PageCFv, (void*)fn_1_15830C, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)fn_1_157C30, (void*)fn_1_157CC4, (void*)fn_1_157CCC, (void*)onDeactivate__Q22UI4PageFv, (void*)Page_endExitState_806681B4,
    (void*)afterEntranceAnimations__Q22UI4PageFv, (void*)fn_1_157E04, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)fn_1_158224,
    (void*)onUpdate__Q22UI4PageFv, (void*)fn_1_157E08, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv, (void*)fn_1_158314
};
void* lbl_1_data_E024[] = {
    0, 0, (void*)fn_1_157100, (void*)getTypeName__Q22UI4PageCFv, (void*)fn_1_157B58, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)fn_1_1571E4, (void*)onDispose__Q22UI4PageFv, (void*)fn_1_1574BC, (void*)fn_1_157694, (void*)beforeEntranceAnimations__Q22UI4PageFv,
    (void*)afterEntranceAnimations__Q22UI4PageFv, (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)fn_1_157698,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv, (void*)fn_1_158320
};
void* lbl_1_data_E088[] = {
    0, 0, (void*)fn_1_1583D4
};
void* lbl_1_data_E094[] = {
    0, 0, (void*)fn_1_158344, 0, 0, 0
};
void* lbl_1_data_E0AC[] = {
    0, 0, (void*)fn_1_158374
};
void* lbl_1_data_E0B8[] = {
    0, 0, (void*)fn_1_15686C, (void*)init__Q22UI15LayoutUIControlFv, (void*)update__Q22UI15LayoutUIControlFv,
    (void*)draw__Q22UI15LayoutUIControlFi, (void*)fn_1_156A34, (void*)fn_1_156A38,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf, (void*)onPlayAnimSound__Q22UI9UIControlFUlUl,
    (void*)fn_1_15832C, (void*)WiiFriendSelectControl_getTypeName, (void*)vf30__Q22UI15LayoutUIControlFv,
    (void*)vf34__Q22UI9UIControlFv, (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc
};
void* lbl_1_data_E0F4[] = {
    0, 0, (void*)fn_1_1564CC, (void*)getTypeName__Q22UI4PageCFv, (void*)fn_1_15674C, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv,
    (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl,
    (void*)fn_1_15656C, (void*)onDispose__Q22UI4PageFv, (void*)fn_1_1566F8, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv,
    (void*)afterEntranceAnimations__Q22UI4PageFv, (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv, (void*)fn_1_158338
};
void* lbl_1_data_E158[] = {
    0, 0, (void*)fn_1_158404
};
void* lbl_1_data_E164[] = {
    0, 0, (void*)fn_1_1583A4, 0, 0, 0, 0, 0, 0
};
}
