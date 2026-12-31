// Online main menu: two player confirmation, region choice, race or battle choice and the friends menu.
// Class layouts adapted from Pulsar (MIT License, Copyright (c) 2023 MelgMKW)

#include <rk_types.h>

#ifdef __MWERKS__
#define CALL_CTOR(ptr, Type) (ptr)->Type::__ct()
#else
inline void* operator new(size_t, void* p) { return p; }
#define CALL_CTOR(ptr, Type) new (ptr) Type()
#endif
#include <net/NetManager.hpp>
#include <sound/RaceRSARPlayer.hpp>
#include <sound/SinglePlayer.hpp>
#include <ui/FriendList.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/page/Other/Approve.hpp>
#include <ui/page/Other/FriendRoom.hpp>
#include <ui/page/Other/Globe.hpp>
#include <ui/page/Other/GlobeSearch.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/page/Other/WFCMenu.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/text/Text.hpp>

using nw4r::ut::detail::RuntimeTypeInfo;
using UI::ControlsManipulatorManager;
using UI::CtrlMenuBackButton;
using UI::CtrlMenuInstructionText;
using UI::CtrlMenuPageTitleText;
using UI::FriendList;
using UI::FriendStatusButton;
using UI::LayoutUIControl;
using UI::ManipulatorManager;
using UI::Page;
using UI::PageId;
using UI::PushButton;
using UI::SectionId;
using UI::SectionMgr;
using UI::Pages::Approve;
using UI::Pages::Approve2PWFC;
using UI::Pages::FriendRoomWaiting;
using UI::Pages::Globe;
using UI::Pages::GlobeSearch;
using UI::Pages::MessageBoxTransparent;
using UI::Pages::WFCFriendsMenu;
using UI::Pages::WFCMainMenu;
using UI::Pages::WFCModeSelect;

using System::SaveDataManager;

struct HandlerTarget {};

struct HandlerFunctionWords {
    s32 thisOffset;
    s32 vtableOffset;
    void* function;
};

struct HandlerLayout {
    void* vtable;
    void* subject;
    HandlerFunctionWords function;
}; // 0x14

typedef void (HandlerTarget::*PadFunction)(u32);

struct PadHandlerCall {
    void* vtable;
    HandlerTarget* subject;
    PadFunction function;
};

typedef void (HandlerTarget::*ButtonFunction)(PushButton*, u32);

struct ButtonHandlerCall {
    void* vtable;
    HandlerTarget* subject;
    ButtonFunction function;
};

typedef void (HandlerTarget::*ConfirmFunction)(Approve*, f32);

struct ConfirmHandlerCall {
    void* vtable;
    HandlerTarget* subject;
    ConfirmFunction function;
};

static inline void setVtable(void* object, void** vtable) {
    *(void***)object = vtable;
}

template <class H>
static inline void setHandler(H& handler, void* vtable, void* subject, HandlerFunctionWords function) {
    HandlerLayout* raw = reinterpret_cast<HandlerLayout*>(&handler);
    raw->vtable = vtable;
    raw->subject = subject;
    raw->function = function;
}

extern "C" {
extern RuntimeTypeInfo lbl_1_bss_4810; // Approve2PWFC
extern RuntimeTypeInfo lbl_1_bss_4814; // FriendStatusButton
extern RuntimeTypeInfo lbl_1_bss_4818; // WFCMainMenu
extern RuntimeTypeInfo lbl_1_bss_481C; // WFCModeSelect
extern RuntimeTypeInfo lbl_1_bss_4820; // WFCFriendsMenu

extern void* lbl_1_data_D27C[];
extern void* lbl_1_data_D2E0[];
extern void* lbl_1_data_D2EC[];
extern void* lbl_1_data_D2F8[];
extern void* lbl_1_data_D35C[];
extern void* lbl_1_data_D368[];
extern void* lbl_1_data_D374[];
extern void* lbl_1_data_D3D8[];
extern void* lbl_1_data_D3E4[];
extern void* lbl_1_data_D3F0[];
extern void* lbl_1_data_D43C[];
extern void* lbl_1_data_D4A0[];

void __dt__Q22UI4PageFv(Page*, s32);
void __dt__Q22UI10PushButtonFv(PushButton*, s32);

s32 FriendList_getFriendCount(FriendList* friendList);
s32 FriendList_getFriendStatus(FriendList* friendList, s32 index);
void FriendList_updateStatuses(FriendList* friendList);
void SinglePlayer_preventActiveSoundStop(Audio::SinglePlayer* manager);

void FriendsStatusButton_updateFriendStatus(FriendStatusButton* self);
void Approve2PWFCPage_onApprove(Approve2PWFC* self, Approve* page, f32 delay);
void WFCMainMenuPage_onWorldwideButtonClick(WFCMainMenu* self, PushButton* button);
void WFCMainMenuPage_onRegionalButtonClick(WFCMainMenu* self, PushButton* button);
void WFCMainMenuPage_onFriendsButtonClick(WFCMainMenu* self, PushButton* button);
void WFCMainMenuPage_onBackButtonClick(WFCMainMenu* self, PushButton* button);
void fn_1_13BB98(WFCMainMenu* self, PushButton* button);
void WFCMainMenuPage_onBackPress(WFCMainMenu* self);
void WFCModeSelectPage_onModeButtonClick(WFCModeSelect* self, PushButton* button);
void WFCModeSelectPage_onBackButtonClick(WFCModeSelect* self, PushButton* button);
void fn_1_13C3A8(WFCModeSelect* self, PushButton* button);
void WFCModeSelectPage_onBackPress(WFCModeSelect* self);
void WFCFriendsMenuPage_onRosterButtonClick(WFCFriendsMenu* self, PushButton* button);
void WFCFriendsMenuPage_onRegisterButtonClick(WFCFriendsMenu* self, PushButton* button);
void WFCFriendsMenuPage_onCreateRoomClick(WFCFriendsMenu* self, PushButton* button);
void WFCFriendsMenuPage_onBackButtonClick(WFCFriendsMenu* self, PushButton* button);
void fn_1_13D1EC(WFCFriendsMenu* self, PushButton* button);
void fn_1_13D258(WFCFriendsMenu* self);

// Base virtuals referenced by manual vtables below.
void getTypeName__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void beforeEntranceAnimations__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void afterControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
void onDeactivate__Q22UI4PageFv();
void init__Q22UI10PushButtonFv();
void update__Q22UI10PushButtonFv();
void draw__Q22UI15LayoutUIControlFi();
void setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf();
void onPlayAnimSound__Q22UI9UIControlFUlUl();
void vf30__Q22UI15LayoutUIControlFv();
void vf34__Q22UI9UIControlFv();
void loadLayout__Q22UI15LayoutUIControlFPCcPCc();
void onLoad__Q22UI10PushButtonFv();
void onClick__Q22UI10PushButtonFUlUl();
}

static inline Approve* getApprovePage() {
    return UI::dynamicCast<Approve>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_APPROVE]);
}

static inline GlobeSearch* getGlobeSearchPage() {
    return UI::dynamicCast<GlobeSearch>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_GLOBE_SEARCH]);
}

static inline bool isTwoPlayerSection() {
    bool result = false;
    SectionId section = SectionMgr::sInstance->getSectionId();
    if (section >= UI::SECTION_P2_WIFI && UI::SECTION_P2_WIFI_FROM_FIND_FRIEND >= section) {
        result = true;
    }
    return result;
}

// Temporary layout view until SaveDataManager.hpp (held in switch_and_held) inlines License::getVr/getBr.
struct LicenseRatings {
    u8 _00[0x9018];
    u16 vr; // 0x9018
    u8 _901a[6];
    u16 br; // 0x9020
};

struct FriendsButtonInit {
    PushButton mBase;
    FriendsButtonInit() {
        setVtable(this, lbl_1_data_D3F0);
    }
};

static inline void constructFriendsButton(FriendStatusButton* control) {
    CALL_CTOR(reinterpret_cast<FriendsButtonInit*>(control), FriendsButtonInit);
}

static inline void destroyButton(PushButton* button) {
    if (button != 0) {
        __dt__Q22UI10PushButtonFv(button, 0);
    }
}

extern "C" {
HandlerFunctionWords lbl_1_data_D1B0 = {0, -1, (void*)Approve2PWFCPage_onApprove};
HandlerFunctionWords lbl_1_data_D1BC = {0, -1, (void*)WFCMainMenuPage_onWorldwideButtonClick};
HandlerFunctionWords lbl_1_data_D1C8 = {0, -1, (void*)WFCMainMenuPage_onRegionalButtonClick};
HandlerFunctionWords lbl_1_data_D1D4 = {0, -1, (void*)WFCMainMenuPage_onFriendsButtonClick};
HandlerFunctionWords lbl_1_data_D1E0 = {0, -1, (void*)WFCMainMenuPage_onBackButtonClick};
HandlerFunctionWords lbl_1_data_D1EC = {0, -1, (void*)fn_1_13BB98};
HandlerFunctionWords lbl_1_data_D1F8 = {0, -1, (void*)WFCMainMenuPage_onBackPress};
HandlerFunctionWords lbl_1_data_D204 = {0, -1, (void*)WFCModeSelectPage_onModeButtonClick};
HandlerFunctionWords lbl_1_data_D210 = {0, -1, (void*)WFCModeSelectPage_onBackButtonClick};
HandlerFunctionWords lbl_1_data_D21C = {0, -1, (void*)fn_1_13C3A8};
HandlerFunctionWords lbl_1_data_D228 = {0, -1, (void*)WFCModeSelectPage_onBackPress};
HandlerFunctionWords lbl_1_data_D234 = {0, -1, (void*)WFCFriendsMenuPage_onRosterButtonClick};
HandlerFunctionWords lbl_1_data_D240 = {0, -1, (void*)WFCFriendsMenuPage_onRegisterButtonClick};
HandlerFunctionWords lbl_1_data_D24C = {0, -1, (void*)WFCFriendsMenuPage_onCreateRoomClick};
HandlerFunctionWords lbl_1_data_D258 = {0, -1, (void*)WFCFriendsMenuPage_onBackButtonClick};
HandlerFunctionWords lbl_1_data_D264 = {0, -1, (void*)fn_1_13D1EC};
HandlerFunctionWords lbl_1_data_D270 = {0, -1, (void*)fn_1_13D258};

// Approve2PWFC constructor
Approve2PWFC* __ct__Q32UI5Pages12Approve2PWFCFv(Approve2PWFC* self) {
    CALL_CTOR(self, Page);
    setVtable(self, lbl_1_data_D43C);
    setHandler(self->mOnApproveHandler, lbl_1_data_D4A0, self, lbl_1_data_D1B0);
    CALL_CTOR(&self->mManipulatorManager, ManipulatorManager);
    return self;
}

// Approve2PWFC destructor
Approve2PWFC* Approve2PWFCPage_destroy(Approve2PWFC* self, s32 shouldDelete) {
    if (self != 0) {
        self->mManipulatorManager.ManipulatorManager::~ManipulatorManager();
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// Approve2PWFC::onInit
void Approve2PWFCPage_onInit(Approve2PWFC* self) {
    self->mManipulatorManager.init(0, false);
    self->setManipulatorManager(&self->mManipulatorManager);
    self->initControlGroup(0);
    self->setTransitionSound(0, 0);
}

// Approve2PWFC::onActivate
void Approve2PWFCPage_onActivate(Approve2PWFC* self) {
    Approve* confirm = getApprovePage();
    confirm->setTitleMessage(0x7f2, 0);
    UI::Text::Info info;
    info.mMiis[0] = SectionMgr::sInstance->mSectionParams->mLocalPlayerMiis.getMii(1);
    confirm->setMessageWindowMessage(0x841, &info);
    confirm->mOnApproveHandler = &self->mOnApproveHandler;
    self->addPageLayer(UI::PAGE_APPROVE, 0);
}

// Approve2PWFC::beforeEntranceAnimations
void Approve2PWFCPage_beforeEntranceAnimations(Approve2PWFC* self) {
    self->endState();
}

// Approve2PWFC::beforeExitAnimations
void Approve2PWFCPage_beforeExitAnimations(Approve2PWFC* self) {
    self->endExitState();
}

// Approve2PWFC::onResume
void Approve2PWFCPage_onResume(Approve2PWFC* self) {
    self->endStateAnimated(getApprovePage()->mAnimDirection, 0.0f);
}

// Approve2PWFC::getNextPage
s32 Approve2PWFCPage_getNextPage(Approve2PWFC* self) {
    return self->mAnimDirection == 0 ? -1 : UI::PAGE_MII_SELECT;
}

// Approve2PWFC::onApprove
void Approve2PWFCPage_onApprove(Approve2PWFC* self, Approve* page, f32 delay) {
    SectionMgr::sInstance->setNextSection(UI::SECTION_P2_WIFI, 0);
    SectionMgr::sInstance->requestSceneChange((s32)delay, 0xff);
    SinglePlayer_preventActiveSoundStop(Audio::SinglePlayer::sInstance);
    Audio::RaceRSARPlayer::sInstance->_0c = true;
}

static const char stateGroup[12] __attribute__((aligned(4))) = "State";
static const char offline[] __attribute__((aligned(4))) = "Offline";
static const char randomMatching[] __attribute__((aligned(4))) = "RandomMatching";
static const char friendParent[] __attribute__((aligned(4))) = "FriendParent";
static const char stateGroup2[] __attribute__((aligned(4))) = "State2";
static const char offline2[16] __attribute__((aligned(4))) = "Offline2";
static const char randomMatching2[] __attribute__((aligned(4))) = "RandomMatching2";
static const char friendParent2[] __attribute__((aligned(4))) = "FriendParent2";

static inline void setFriendsStatus(FriendStatusButton* self, u32 animation) {
    self->mAnimator.getAnimationGroupById(4).playAnimationAtFrame(animation, 0.0f);
    self->mAnimator.getAnimationGroupById(5).playAnimationAtFrame(animation, 0.0f);
}

static inline void loadFriendsButton(FriendStatusButton* self, const char* folder, const char* file, const char* variant) {
    const char* animations[] = {
        stateGroup, offline, randomMatching, friendParent, 0,
        stateGroup2, offline2, randomMatching2, friendParent2, 0,
        0,
    };
    self->loadWithAnims(animations, folder, file, variant, 1, false);
    setFriendsStatus(self, 0);
    self->mFrames = 0;
    self->mCurStatus = -1;
}

// FriendStatusButton::getTypeName
const char* FriendsStatusButton_getTypeName() {
    return "FriendStatusButton";
}

// FriendStatusButton constructor
FriendStatusButton* FriendsStatusButton_construct(FriendStatusButton* self) {
    CALL_CTOR(self, PushButton);
    setVtable(self, lbl_1_data_D3F0);
    return self;
}

// FriendStatusButton destructor
FriendStatusButton* FriendsStatusButton_destroy(FriendStatusButton* self, s32 shouldDelete) {
    if (self != 0) {
        __dt__Q22UI10PushButtonFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// FriendStatusButton::load
void FriendsStatusButton_load(FriendStatusButton* self, const char* folder, const char* file, const char* variant) {
    loadFriendsButton(self, folder, file, variant);
}

// FriendStatusButton::initSelf
void FriendsStatusButton_initSelf(FriendStatusButton* self) {
    self->mCurStatus = -1;
    FriendsStatusButton_updateFriendStatus(self);
}

// FriendStatusButton::onUpdate
void FriendsStatusButton_onUpdate(FriendStatusButton* self) {
    if (++self->mFrames > 300) {
        FriendsStatusButton_updateFriendStatus(self);
    }
    if ((self->mCurStatus == 1 || self->mCurStatus == 2) && self->isSelected()) {
        self->holdSound(0x40, -1);
    }
}

// FriendStatusButton::onSelect
void FriendsStatusButton_onSelect() {}

// FriendStatusButton::onDeselect
void FriendsStatusButton_onDeselect() {}

// FriendStatusButton::updateButtonStatus
void FriendsStatusButton_updateFriendStatus(FriendStatusButton* self) {
    FriendList_updateStatuses(SectionMgr::sInstance->mCurSection->mFriendList);
    self->mFrames = 0;
    s32 best = 0;
    for (s32 i = 0; i < 30; i++) {
        s32 status = 0;
        switch (FriendList_getFriendStatus(SectionMgr::sInstance->mCurSection->mFriendList, i)) {
        case 0x15:
        case 0x16:
        case 0x17:
        case 0x18:
            status = 1;
            break;
        case 3:
            status = 2;
            break;
        }
        if (status > best) {
            best = status;
        }
    }
    if (self->mCurStatus != best) {
        switch (best) {
        case 0:
            setFriendsStatus(self, 0);
            break;
        case 1:
            setFriendsStatus(self, 1);
            break;
        case 2:
            setFriendsStatus(self, 2);
            break;
        }
        self->mCurStatus = best;
    }
}

// WFCMainMenu constructor
WFCMainMenu* __ct__Q32UI5Pages11WFCMainMenuFv(WFCMainMenu* self) {
    CALL_CTOR(self, Page);
    setVtable(self, lbl_1_data_D374);
    setHandler(self->mOnWorldwideClick, lbl_1_data_D3E4, self, lbl_1_data_D1BC);
    setHandler(self->mOnRegionalClick, lbl_1_data_D3E4, self, lbl_1_data_D1C8);
    setHandler(self->mOnFriendsClick, lbl_1_data_D3E4, self, lbl_1_data_D1D4);
    setHandler(self->mOnBackButtonClick, lbl_1_data_D3E4, self, lbl_1_data_D1E0);
    setHandler(self->mOnButtonSelectHandler, lbl_1_data_D3E4, self, lbl_1_data_D1EC);
    setHandler(self->mOnBackPress, lbl_1_data_D3D8, self, lbl_1_data_D1F8);
    CALL_CTOR(&self->mCtrlMenuPageTitleText, CtrlMenuPageTitleText);
    CALL_CTOR(&self->mWorldwideButton, PushButton);
    CALL_CTOR(&self->mRegionalButton, PushButton);
    constructFriendsButton(&self->mFriendsButton);
    CALL_CTOR(&self->mBackButton, CtrlMenuBackButton);
    CALL_CTOR(&self->mBottomText, CtrlMenuInstructionText);
    CALL_CTOR(&self->mManipulatorManager, ControlsManipulatorManager);
    return self;
}

// WFCMainMenu destructor
WFCMainMenu* WFCMainMenuPage_destroy(WFCMainMenu* self, s32 shouldDelete) {
    if (self != 0) {
        self->mManipulatorManager.ControlsManipulatorManager::~ControlsManipulatorManager();
        self->mBottomText.CtrlMenuInstructionText::~CtrlMenuInstructionText();
        self->mBackButton.CtrlMenuBackButton::~CtrlMenuBackButton();
        destroyButton(&self->mFriendsButton);
        self->mRegionalButton.PushButton::~PushButton();
        self->mWorldwideButton.PushButton::~PushButton();
        self->mCtrlMenuPageTitleText.CtrlMenuPageTitleText::~CtrlMenuPageTitleText();
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// WFCMainMenu::onInit
void WFCMainMenuPage_onInit(WFCMainMenu* self) {
    bool hasTwoPlayers = isTwoPlayerSection();
    self->mManipulatorManager.init(1, hasTwoPlayers);
    self->setManipulatorManager(&self->mManipulatorManager);
    self->mManipulatorManager.setDistanceFunc(1);
    self->initControlGroup(6);
    self->addControl(0, &self->mCtrlMenuPageTitleText, 0);
    self->mCtrlMenuPageTitleText.load(0);
    SectionId section = SectionMgr::sInstance->getSectionId();
    if (section >= UI::SECTION_P1_WIFI && UI::SECTION_P1_WIFI_FROM_FIND_FRIEND >= section) goto onePlayer;
    if (section >= UI::SECTION_P2_WIFI && UI::SECTION_P2_WIFI_FROM_FIND_FRIEND >= section) goto twoPlayers;
    goto titleDone;
onePlayer:
    self->mCtrlMenuPageTitleText.setMessage(0x7f1, 0);
    goto titleDone;
twoPlayers:
    self->mCtrlMenuPageTitleText.setMessage(0x7f2, 0);
titleDone:
    self->addControl(1, &self->mWorldwideButton, 0);
    self->mWorldwideButton.load("button", "WifiMenuSingleTop", "ButtonWorld", 1, false, false);
    self->mWorldwideButton.mButtonId = 1;
    self->mWorldwideButton.setOnClickHandler(self->mOnWorldwideClick, false);
    self->mWorldwideButton.setOnSelectHandler(self->mOnButtonSelectHandler);
    self->addControl(2, &self->mRegionalButton, 0);
    self->mRegionalButton.load("button", "WifiMenuSingleTop", "ButtonRegion", 1, false, false);
    self->mRegionalButton.mButtonId = 2;
    self->mRegionalButton.setOnClickHandler(self->mOnRegionalClick, false);
    self->mRegionalButton.setOnSelectHandler(self->mOnButtonSelectHandler);
    self->addControl(3, &self->mFriendsButton, 0);
    loadFriendsButton(&self->mFriendsButton, "button", "WifiMenuSingleTopFriendButton", "ButtonFriend");
    self->mFriendsButton.mButtonId = 3;
    self->mFriendsButton.setOnClickHandler(self->mOnFriendsClick, false);
    self->mFriendsButton.setOnSelectHandler(self->mOnButtonSelectHandler);
    self->addControl(4, &self->mBackButton, 0);
    self->mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    self->mBackButton.mButtonId = 4;
    self->mBackButton.setOnClickHandler(self->mOnBackButtonClick, false);
    self->mBackButton.setOnSelectHandler(self->mOnButtonSelectHandler);
    self->addControl(5, &self->mBottomText, 0);
    self->mBottomText.load();
    self->mManipulatorManager.setGlobalHandler(UI::BACK_PRESS, self->mOnBackPress, false, false);
    self->mWorldwideButton.selectInitial(0);
    self->mBottomText.setMessage(0x10d6, 0);
    SectionMgr::sInstance->mCurSection->createFriendList();
    self->setTransitionSound(0, 0);
}

// WFCMainMenu::onActivate
void WFCMainMenuPage_onActivate(WFCMainMenu* self) {
    if (self->mAnimDirection == 0) {
        self->mWorldwideButton.selectInitial(0);
        self->mBottomText.setMessage(0x10d6, 0);
    }
    self->mNextPageId = UI::PAGE_NONE;
}

// WFCMainMenu::onWorldwideButtonClick
void WFCMainMenuPage_onWorldwideButtonClick(WFCMainMenu* self, PushButton* button) {
    getGlobeSearchPage()->mSearchMode = GlobeSearch::SEARCH_MODE_WORLDWIDE;
    self->mNextPageId = UI::PAGE_WFC_MODE_SELECT;
    self->endStateAnimated(0, button->getAnimationFrameSize());
}

// WFCMainMenu::onRegionalButtonClick
void WFCMainMenuPage_onRegionalButtonClick(WFCMainMenu* self, PushButton* button) {
    getGlobeSearchPage()->mSearchMode = GlobeSearch::SEARCH_MODE_REGIONAL;
    self->mNextPageId = UI::PAGE_WFC_MODE_SELECT;
    self->endStateAnimated(0, button->getAnimationFrameSize());
}

// WFCMainMenu::onFriendsButtonClick
void WFCMainMenuPage_onFriendsButtonClick(WFCMainMenu* self, PushButton* button) {
    self->mNextPageId = UI::PAGE_WFC_FRIENDS_MENU;
    self->endStateAnimated(0, button->getAnimationFrameSize());
}

// WFCMainMenu::onBackButtonClick
void WFCMainMenuPage_onBackButtonClick(WFCMainMenu* self, PushButton* button) {
    self->mNextPageId = UI::PAGE_NONE;
    self->addPageLayer(UI::PAGE_WFC_DISCONNECT, 0);
    if (Net::NetManager::spInstance->isConnectionStateIdleOrInMM()) {
        button->setClickSoundId(0);
    }
}

// WFCMainMenu::onButtonSelect
void fn_1_13BB98(WFCMainMenu* self, PushButton* button) {
    switch (button->mButtonId) {
    case 1:
        self->mBottomText.setMessage(0x10d6, 0);
        break;
    case 2:
        self->mBottomText.setMessage(0x10d7, 0);
        break;
    case 3:
        self->mBottomText.setMessage(0x10d8, 0);
        break;
    case 4:
        self->mBottomText.setMessage(0, 0);
        break;
    }
}

// WFCMainMenu::onBackPress
void WFCMainMenuPage_onBackPress(WFCMainMenu* self) {
    self->mNextPageId = UI::PAGE_NONE;
    self->addPageLayer(UI::PAGE_WFC_DISCONNECT, 0);
}

// WFCModeSelect constructor
WFCModeSelect* __ct__Q32UI5Pages13WFCModeSelectFv(WFCModeSelect* self) {
    CALL_CTOR(self, Page);
    setVtable(self, lbl_1_data_D2F8);
    setHandler(self->mOnModeButtonClickHandler, lbl_1_data_D368, self, lbl_1_data_D204);
    setHandler(self->mOnBackButtonClickHandler, lbl_1_data_D368, self, lbl_1_data_D210);
    setHandler(self->mOnButtonSelectHandler, lbl_1_data_D368, self, lbl_1_data_D21C);
    setHandler(self->mOnBackPressHandler, lbl_1_data_D35C, self, lbl_1_data_D228);
    CALL_CTOR(&self->mTitleText, CtrlMenuPageTitleText);
    CALL_CTOR(&self->mVsButton, PushButton);
    CALL_CTOR(&self->mBattleButton, PushButton);
    CALL_CTOR(&self->mBackButton, CtrlMenuBackButton);
    CALL_CTOR(&self->mBottomText, CtrlMenuInstructionText);
    CALL_CTOR(&self->mManipulatorManager, ControlsManipulatorManager);
    return self;
}

// WFCModeSelect destructor
WFCModeSelect* WFCModeSelectPage_destroy(WFCModeSelect* self, s32 shouldDelete) {
    if (self != 0) {
        self->mManipulatorManager.ControlsManipulatorManager::~ControlsManipulatorManager();
        self->mBottomText.CtrlMenuInstructionText::~CtrlMenuInstructionText();
        self->mBackButton.CtrlMenuBackButton::~CtrlMenuBackButton();
        self->mBattleButton.PushButton::~PushButton();
        self->mVsButton.PushButton::~PushButton();
        self->mTitleText.CtrlMenuPageTitleText::~CtrlMenuPageTitleText();
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// WFCModeSelect::onInit
void WFCModeSelectPage_onInit(WFCModeSelect* self) {
    bool hasTwoPlayers = isTwoPlayerSection();
    self->mManipulatorManager.init(1, hasTwoPlayers);
    self->setManipulatorManager(&self->mManipulatorManager);
    self->mManipulatorManager.setDistanceFunc(2);
    self->initControlGroup(5);
    self->addControl(0, &self->mTitleText, 0);
    self->mTitleText.load(0);
    self->addControl(1, &self->mVsButton, 0);
    self->mVsButton.load("button", "WifiMenuModeSelect", "ButtonRankMatch", 1, false, false);
    self->mVsButton.mButtonId = 1;
    self->mVsButton.setOnClickHandler(self->mOnModeButtonClickHandler, false);
    self->mVsButton.setOnSelectHandler(self->mOnButtonSelectHandler);
    UI::Text::Info raceInfo;
    raceInfo.mIntToPass[0] = reinterpret_cast<const LicenseRatings*>(SaveDataManager::spInstance->getCurrentLicense())->vr;
    self->mVsButton.setTextBoxMessage("go", 0x106a, &raceInfo);
    self->addControl(2, &self->mBattleButton, 0);
    self->mBattleButton.load("button", "WifiMenuModeSelect", "ButtonBattle", 1, false, false);
    self->mBattleButton.mButtonId = 2;
    self->mBattleButton.setOnClickHandler(self->mOnModeButtonClickHandler, false);
    self->mBattleButton.setOnSelectHandler(self->mOnButtonSelectHandler);
    UI::Text::Info battleInfo;
    battleInfo.mIntToPass[0] = reinterpret_cast<const LicenseRatings*>(SaveDataManager::spInstance->getCurrentLicense())->br;
    self->mBattleButton.setTextBoxMessage("go", 0x106b, &battleInfo);
    self->addControl(3, &self->mBackButton, 0);
    self->mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    self->mBackButton.mButtonId = 3;
    self->mBackButton.setOnClickHandler(self->mOnBackButtonClickHandler, false);
    self->mBackButton.setOnSelectHandler(self->mOnButtonSelectHandler);
    self->addControl(4, &self->mBottomText, 0);
    self->mBottomText.load();
    self->mManipulatorManager.setGlobalHandler(UI::BACK_PRESS, self->mOnBackPressHandler, false, false);
    self->mVsButton.selectInitial(0);
    self->mBottomText.setMessage(0x10da, 0);
}

// WFCModeSelect::onActivate
void WFCModeSelectPage_onActivate(WFCModeSelect* self) {
    switch (getGlobeSearchPage()->mSearchMode) {
    case GlobeSearch::SEARCH_MODE_WORLDWIDE:
        self->mTitleText.setMessage(0xfa0, 0);
        break;
    case GlobeSearch::SEARCH_MODE_REGIONAL:
        self->mTitleText.setMessage(0xfa1, 0);
        break;
    }
    if (self->mAnimDirection == 0) {
        self->mVsButton.selectInitial(0);
        self->mBottomText.setMessage(0x10da, 0);
    }
    self->mNextPage = UI::PAGE_NONE;
}

// WFCModeSelect::onModeButtonClick
void WFCModeSelectPage_onModeButtonClick(WFCModeSelect* self, PushButton* button) {
    GlobeSearch* matching = getGlobeSearchPage();
    switch (button->mButtonId) {
    case 1:
        matching->setGameMode(GlobeSearch::GAME_MODE_VS);
        break;
    case 2:
        matching->setGameMode(GlobeSearch::GAME_MODE_BATTLE);
        break;
    }
    self->mNextPage = UI::PAGE_GLOBE_SEARCH;
    self->endStateAnimated(0, button->getAnimationFrameSize());
}

// WFCModeSelect::onBackButtonClick
void WFCModeSelectPage_onBackButtonClick(WFCModeSelect* self, PushButton* button) {
    self->mNextPage = UI::PAGE_WFC_MAIN;
    self->endStateAnimated(1, button->getAnimationFrameSize());
}

// WFCModeSelect::onModeButtonSelect
void fn_1_13C3A8(WFCModeSelect* self, PushButton* button) {
    switch (button->mButtonId) {
    case 1:
        self->mBottomText.setMessage(0x10da, 0);
        break;
    case 2:
        self->mBottomText.setMessage(0x10db, 0);
        break;
    case 3:
        self->mBottomText.setMessage(0, 0);
        break;
    }
}

// WFCModeSelect::onBackPress
void WFCModeSelectPage_onBackPress(WFCModeSelect* self) {
    self->mNextPage = UI::PAGE_WFC_MAIN;
    self->endStateAnimated(1, 0.0f);
}

// WFCFriendsMenu constructor
WFCFriendsMenu* __ct__Q32UI5Pages14WFCFriendsMenuFv(WFCFriendsMenu* self) {
    CALL_CTOR(self, Page);
    setVtable(self, lbl_1_data_D27C);
    setHandler(self->mOnRosterButtonClick, lbl_1_data_D2EC, self, lbl_1_data_D234);
    setHandler(self->mOnRegisterButtonClick, lbl_1_data_D2EC, self, lbl_1_data_D240);
    setHandler(self->mOnCreateRoomButtonClick, lbl_1_data_D2EC, self, lbl_1_data_D24C);
    setHandler(self->mOnBackButtonClick, lbl_1_data_D2EC, self, lbl_1_data_D258);
    setHandler(self->mOnButtonSelectHandler, lbl_1_data_D2EC, self, lbl_1_data_D264);
    setHandler(self->mOnBackPress, lbl_1_data_D2E0, self, lbl_1_data_D270);
    CALL_CTOR(&self->mTitleText, CtrlMenuPageTitleText);
    constructFriendsButton(&self->mRosterButton);
    CALL_CTOR(&self->mRegisterButton, PushButton);
    CALL_CTOR(&self->mCreateRoomButton, PushButton);
    CALL_CTOR(&self->mBackButton, CtrlMenuBackButton);
    CALL_CTOR(&self->mBottomText, CtrlMenuInstructionText);
    CALL_CTOR(&self->mManipulatorManager, ControlsManipulatorManager);
    return self;
}

// WFCFriendsMenu destructor
WFCFriendsMenu* WFCFriendsMenuPage_destroy(WFCFriendsMenu* self, s32 shouldDelete) {
    if (self != 0) {
        self->mManipulatorManager.ControlsManipulatorManager::~ControlsManipulatorManager();
        self->mBottomText.CtrlMenuInstructionText::~CtrlMenuInstructionText();
        self->mBackButton.CtrlMenuBackButton::~CtrlMenuBackButton();
        self->mCreateRoomButton.PushButton::~PushButton();
        self->mRegisterButton.PushButton::~PushButton();
        destroyButton(&self->mRosterButton);
        self->mTitleText.CtrlMenuPageTitleText::~CtrlMenuPageTitleText();
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// WFCFriendsMenu::onInit
void WFCFriendsMenuPage_onInit(WFCFriendsMenu* self) {
    self->mManipulatorManager.init(1, false);
    self->setManipulatorManager(&self->mManipulatorManager);
    switch (self->mPageId) {
    case UI::PAGE_WFC_FRIENDS_MENU:
        self->mManipulatorManager.setDistanceFunc(1);
        self->initControlGroup(6);
        self->addControl(1, &self->mRosterButton, 0);
        loadFriendsButton(&self->mRosterButton, "button", "WifiFriendMenuListButton", "ButtonList");
        self->addControl(2, &self->mRegisterButton, 0);
        self->mRegisterButton.load("button", "WifiFriendMenu", "ButtonRegister", 1, false, false);
        self->addControl(5, &self->mCreateRoomButton, 0);
        self->mCreateRoomButton.load("button", "WifiFriendMenu", "ButtonNewRoom", 1, false, false);
        self->mCreateRoomButton.mButtonId = 5;
        self->mCreateRoomButton.setOnClickHandler(self->mOnCreateRoomButtonClick, false);
        self->mCreateRoomButton.setOnSelectHandler(self->mOnButtonSelectHandler);
        break;
    case UI::PAGE_MKCHANNEL_FRIENDS_MENU:
        self->mManipulatorManager.setDistanceFunc(2);
        self->initControlGroup(5);
        self->addControl(1, &self->mRosterButton, 0);
        loadFriendsButton(&self->mRosterButton, "button", "ChannelFriendMenuListButton", "ButtonList");
        self->addControl(2, &self->mRegisterButton, 0);
        self->mRegisterButton.load("button", "ChannelFriendMenu", "ButtonRegister", 1, false, false);
        break;
    }
    self->mRosterButton.mButtonId = 1;
    self->mRosterButton.setOnClickHandler(self->mOnRosterButtonClick, false);
    self->mRosterButton.setOnSelectHandler(self->mOnButtonSelectHandler);
    self->mRegisterButton.mButtonId = 2;
    self->mRegisterButton.setOnClickHandler(self->mOnRegisterButtonClick, false);
    self->mRegisterButton.setOnSelectHandler(self->mOnButtonSelectHandler);
    self->addControl(0, &self->mTitleText, 0);
    self->mTitleText.load(0);
    switch (self->mPageId) {
    case UI::PAGE_WFC_FRIENDS_MENU:
        self->mTitleText.setMessage(0xfa2, 0);
        break;
    case UI::PAGE_MKCHANNEL_FRIENDS_MENU:
        self->mTitleText.setMessage(0x13ba, 0);
        self->setTransitionSound(0, 0);
        break;
    }
    self->addControl(3, &self->mBackButton, 0);
    self->mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    self->mBackButton.mButtonId = 3;
    self->mBackButton.setOnClickHandler(self->mOnBackButtonClick, false);
    self->mBackButton.setOnSelectHandler(self->mOnButtonSelectHandler);
    self->addControl(4, &self->mBottomText, 0);
    self->mBottomText.load();
    self->mManipulatorManager.setGlobalHandler(UI::BACK_PRESS, self->mOnBackPress, false, false);
    self->mRosterButton.selectInitial(0);
    self->mBottomText.setMessage(0x10dd, 0);
}

static inline Globe* getGlobePage() {
    return UI::dynamicCast<Globe>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_GLOBE]);
}

static inline FriendRoomWaiting* getRoomPage() {
    return UI::dynamicCast<FriendRoomWaiting>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_FRIEND_ROOM_WAITING]);
}

static inline void showMessage(WFCFriendsMenu* self, PushButton* button, u32 message) {
    MessageBoxTransparent* page = UI::dynamicCast<MessageBoxTransparent>(
        SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_MESSAGE_BOX_TRANSPARENT]);
    page->reset();
    page->setMessageWindowText(message, 0);
    self->addPageLayer(UI::PAGE_MESSAGE_BOX_TRANSPARENT, 0);
    button->setClickSoundId(0);
}

// WFCFriendsMenu::onActivate
void WFCFriendsMenuPage_onActivate(WFCFriendsMenu* self) {
    if (self->mAnimDirection == 0) {
        self->mRosterButton.selectInitial(0);
        self->mBottomText.setMessage(0x10dd, 0);
    }
    self->mNextPage = UI::PAGE_NONE;
    getGlobePage()->showSelf(0);
}

// WFCFriendsMenu::onDeactivate
void WFCFriendsMenuPage_onDeactivate() {
    getGlobePage()->setView0();
}

// WFCFriendsMenu::onRosterButtonClick
void WFCFriendsMenuPage_onRosterButtonClick(WFCFriendsMenu* self, PushButton* button) {
    if (FriendList_getFriendCount(SectionMgr::sInstance->mCurSection->mFriendList) > 0) {
        self->mNextPage = UI::PAGE_FRIEND_LIST;
        self->endStateAnimated(0, button->getAnimationFrameSize());
    } else {
        showMessage(self, button, 0xfa8);
    }
}

// WFCFriendsMenu::onRegisterButtonClick
void WFCFriendsMenuPage_onRegisterButtonClick(WFCFriendsMenu* self, PushButton* button) {
    if (SectionMgr::sInstance->mCurSection->mFriendList->isFull()) {
        showMessage(self, button, 0x13f7);
    } else {
        self->mNextPage = UI::PAGE_REGISTERING_FRIEND;
        self->endStateAnimated(0, button->getAnimationFrameSize());
    }
}

// WFCFriendsMenu::onCreateRoomButtonClick
void WFCFriendsMenuPage_onCreateRoomClick(WFCFriendsMenu* self, PushButton* button) {
    if (FriendList_getFriendCount(SectionMgr::sInstance->mCurSection->mFriendList) > 0) {
        getRoomPage()->setRole(FriendRoomWaiting::ROLE_HOST);
        self->mNextPage = UI::PAGE_FRIEND_ROOM_WAITING;
        self->endStateAnimated(0, button->getAnimationFrameSize());
    } else {
        MessageBoxTransparent* page = UI::castPage<MessageBoxTransparent>(
            SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_MESSAGE_BOX_TRANSPARENT]);
        page->reset();
        page->setMessageWindowText(0xfa8, 0);
        self->addPageLayer(UI::PAGE_MESSAGE_BOX_TRANSPARENT, 0);
        button->setClickSoundId(0);
    }
}

// WFCFriendsMenu::onBackButtonClick
void WFCFriendsMenuPage_onBackButtonClick(WFCFriendsMenu* self, PushButton* button) {
    switch (self->mPageId) {
    case UI::PAGE_WFC_FRIENDS_MENU:
        self->mNextPage = UI::PAGE_WFC_MAIN;
        self->endStateAnimated(1, button->getAnimationFrameSize());
        break;
    case UI::PAGE_MKCHANNEL_FRIENDS_MENU:
        self->mNextPage = UI::PAGE_NONE;
        self->addPageLayer(UI::PAGE_WFC_DISCONNECT, 0);
        if (Net::NetManager::spInstance->isConnectionStateIdleOrInMM()) {
            button->setClickSoundId(0);
        }
        break;
    }
}

// WFCFriendsMenu::onButtonSelect
void fn_1_13D1EC(WFCFriendsMenu* self, PushButton* button) {
    switch (button->mButtonId) {
    case 1:
        self->mBottomText.setMessage(0x10dd, 0);
        break;
    case 2:
        self->mBottomText.setMessage(0x10de, 0);
        break;
    case 5:
        self->mBottomText.setMessage(0x10dc, 0);
        break;
    case 3:
        self->mBottomText.setMessage(0, 0);
        break;
    }
}

// WFCFriendsMenu::onBackPress
void fn_1_13D258(WFCFriendsMenu* self) {
    switch (self->mPageId) {
    case UI::PAGE_WFC_FRIENDS_MENU:
        self->mNextPage = UI::PAGE_WFC_MAIN;
        self->endStateAnimated(1, 0.0f);
        break;
    case UI::PAGE_MKCHANNEL_FRIENDS_MENU:
        self->mNextPage = UI::PAGE_NONE;
        self->addPageLayer(UI::PAGE_WFC_DISCONNECT, 0);
        break;
    }
}

// WFCFriendsMenu::getNextPage
s32 WFCFriendsMenuPage_getNextPage(WFCFriendsMenu* self) {
    return self->mNextPage;
}

// WFCFriendsMenu::GetRuntimeTypeInfo
const void* WFCFriendsMenuPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_4820;
}

// WFCModeSelect::getNextPage
s32 WFCModeSelectPage_getNextPage(WFCModeSelect* self) {
    return self->mNextPage;
}

// WFCModeSelect::GetRuntimeTypeInfo
const void* WFCModeSelectPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_481C;
}

// WFCMainMenu::getNextPage
s32 WFCMainMenuPage_getNextPage(WFCMainMenu* self) {
    return self->mNextPageId;
}

// WFCMainMenu::GetRuntimeTypeInfo
const void* WFCMainMenuPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_4818;
}

// FriendStatusButton::GetRuntimeTypeInfo
const void* FriendsStatusButton_GetRuntimeTypeInfo() {
    return &lbl_1_bss_4814;
}

// Approve2PWFC::GetRuntimeTypeInfo
const void* Approve2PWFCPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_4810;
}

void TriggerPtmf_8064D6B4(ButtonHandlerCall* self, PushButton* button, u32 player) {
    (self->subject->*(self->function))(button, player);
}

void TriggerPtmf_8064D6E4(ButtonHandlerCall* self, PushButton* button, u32 player) {
    (self->subject->*(self->function))(button, player);
}

void TriggerPtmf_8064D714(ButtonHandlerCall* self, PushButton* button, u32 player) {
    (self->subject->*(self->function))(button, player);
}

void TriggerPtmf_8064D744(ConfirmHandlerCall* self, Approve* page, f32 delay) {
    (self->subject->*(self->function))(page, delay);
}

void TriggerPtmf_8064D774(PadHandlerCall* self, u32 player) {
    (self->subject->*(self->function))(player);
}

void TriggerPtmf_8064D7A4(PadHandlerCall* self, u32 player) {
    (self->subject->*(self->function))(player);
}

void TriggerPtmf_8064D7D4(PadHandlerCall* self, u32 player) {
    (self->subject->*(self->function))(player);
}

void* lbl_1_data_D27C[] = {
    0, 0, (void*)WFCFriendsMenuPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)WFCFriendsMenuPage_getNextPage, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)WFCFriendsMenuPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)WFCFriendsMenuPage_onActivate, (void*)WFCFriendsMenuPage_onDeactivate, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)WFCFriendsMenuPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_D2E0[] = {
    0, 0, (void*)TriggerPtmf_8064D774,
};

void* lbl_1_data_D2EC[] = {
    0, 0, (void*)TriggerPtmf_8064D6B4,
};

void* lbl_1_data_D2F8[] = {
    0, 0, (void*)WFCModeSelectPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)WFCModeSelectPage_getNextPage, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)WFCModeSelectPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)WFCModeSelectPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)WFCModeSelectPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_D35C[] = {
    0, 0, (void*)TriggerPtmf_8064D7A4,
};

void* lbl_1_data_D368[] = {
    0, 0, (void*)TriggerPtmf_8064D6E4,
};

void* lbl_1_data_D374[] = {
    0, 0, (void*)WFCMainMenuPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)WFCMainMenuPage_getNextPage, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)WFCMainMenuPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)WFCMainMenuPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)WFCMainMenuPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_D3D8[] = {
    0, 0, (void*)TriggerPtmf_8064D7D4,
};

void* lbl_1_data_D3E4[] = {
    0, 0, (void*)TriggerPtmf_8064D714,
};

void* lbl_1_data_D3F0[] = {
    0, 0, (void*)FriendsStatusButton_destroy, (void*)init__Q22UI10PushButtonFv,
    (void*)update__Q22UI10PushButtonFv, (void*)draw__Q22UI15LayoutUIControlFi, (void*)FriendsStatusButton_initSelf, (void*)FriendsStatusButton_onUpdate,
    (void*)setPositionAnim__Q22UI9UIControlFRQ22UI7Elementf, (void*)onPlayAnimSound__Q22UI9UIControlFUlUl, (void*)FriendsStatusButton_GetRuntimeTypeInfo, (void*)FriendsStatusButton_getTypeName,
    (void*)vf30__Q22UI15LayoutUIControlFv, (void*)vf34__Q22UI9UIControlFv, (void*)loadLayout__Q22UI15LayoutUIControlFPCcPCc, (void*)onLoad__Q22UI10PushButtonFv,
    (void*)FriendsStatusButton_onSelect, (void*)FriendsStatusButton_onDeselect, (void*)onClick__Q22UI10PushButtonFUlUl,
};

void* lbl_1_data_D43C[] = {
    0, 0, (void*)Approve2PWFCPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)Approve2PWFCPage_getNextPage, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)Approve2PWFCPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)Approve2PWFCPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)Approve2PWFCPage_beforeEntranceAnimations, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)Approve2PWFCPage_beforeExitAnimations, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)Approve2PWFCPage_onResume, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)Approve2PWFCPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_D4A0[] = {
    0, 0, (void*)TriggerPtmf_8064D744, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
};

RuntimeTypeInfo lbl_1_bss_4810(&Page::typeInfo);
RuntimeTypeInfo lbl_1_bss_4814(&PushButton::typeInfo);
RuntimeTypeInfo lbl_1_bss_4818(&Page::typeInfo);
RuntimeTypeInfo lbl_1_bss_481C(&Page::typeInfo);
RuntimeTypeInfo lbl_1_bss_4820(&Page::typeInfo);
}
