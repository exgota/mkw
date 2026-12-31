// Pages shown while connecting to the online service, the two data statements before it and the page that leaves it.
// Class layouts adapted from Pulsar (MIT License, Copyright (c) 2023 MelgMKW)

#include <rk_types.h>

#ifdef __MWERKS__
#define CALL_CTOR(ptr, Type) (ptr)->Type::__ct()
#else
inline void* operator new(size_t, void* p) { return p; }
#define CALL_CTOR(ptr, Type) new (ptr) Type()
#endif
#include <string.h>
#include <net/FriendManager.hpp>
#include <net/NetManager.hpp>
#include <sound/SinglePlayer.hpp>
#include <system/Nwc24Manager.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/FriendList.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/page/Other/ActionLess.hpp>
#include <ui/page/Other/Disconnect.hpp>
#include <ui/page/Other/GhostManager.hpp>
#include <ui/page/Other/Globe.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/page/Other/WFCConnect.hpp>
#include <ui/page/Other/YesNo.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/text/Text.hpp>

using nw4r::ut::detail::RuntimeTypeInfo;
using System::DwcUserData;
using System::SaveDataManager;
using UI::ControlsManipulatorManager;
using UI::CtrlMenuBackButton;
using UI::CtrlMenuPageTitleText;
using UI::FriendList;
using UI::ManipulatorManager;
using UI::MessageWindowControl;
using UI::Page;
using UI::PushButton;
using UI::Section;
using UI::SectionId;
using UI::SectionMgr;
using UI::Pages::AutoEnding;
using UI::Pages::DisconnectMgr;
using UI::Pages::GhostManager;
using UI::Pages::Globe;
using UI::Pages::MessageBox;
using UI::Pages::WFCAllowData;
using UI::Pages::WFCConnect;
using UI::Pages::WFCDataStatement;
using UI::Pages::WFCDisconnect;
using UI::Pages::YesNo;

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

typedef void (HandlerTarget::*ButtonFunction)(void*, u32);

struct ButtonHandlerCall {
    void* vtable;
    HandlerTarget* subject;
    ButtonFunction function;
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

// Temporary layout view until SaveDataManager.hpp exposes inline setDwcUserData with DWCUserData fields.
struct DwcLoginId {
    u32 userId[2]; // 0x00
    u32 password;  // 0x08
}; // 0x0c

struct DwcUserDataLayout {
    u32 size;           // 0x00
    DwcLoginId pseudo;  // 0x04
    DwcLoginId account; // 0x10
    s32 profileId;      // 0x1c
    u32 flags;          // 0x20
    u32 gameCode;       // 0x24
    s32 reserved[5];    // 0x28
    u32 checksum;       // 0x3c
}; // 0x40

struct LicenseDwcLayout {
    void setUserData(const DwcUserDataLayout& data) { dwcUserData = data; }

    u8 _00[0x8fb8];
    DwcUserDataLayout dwcUserData; // 0x8fb8
};

namespace UI {
namespace Pages {
NW4R_UT_RTTI_DEF_DERIVED(WFCConnect, Page);
} // namespace Pages
} // namespace UI

extern "C" {
extern RuntimeTypeInfo lbl_1_bss_47EC; // WFCDataStatement
extern RuntimeTypeInfo lbl_1_bss_47F0; // WFCAllowData
extern RuntimeTypeInfo lbl_1_bss_47F4; // WFCDisconnect

extern void* lbl_1_data_CD54[];
extern void* lbl_1_data_CDB8[];
extern void* lbl_1_data_CDC4[];
extern void* lbl_1_data_CE28[];
extern void* lbl_1_data_CE40[];
extern void* lbl_1_data_CE4C[];
extern void* lbl_1_data_CE58[];
extern void* lbl_1_data_CEBC[];
extern void* lbl_1_data_CEC8[];
extern void* lbl_1_data_CED4[];
extern void* lbl_1_data_CF38[];

void __dt__Q22UI4PageFv(Page*, s32);

s32 SCGetWwwRestriction();
void fn_1_C2628(FriendList* friendList); // start the friend list task
void NetManager_init(Net::NetManager*, u32 localPlayerCount);
bool FriendMgr_isAccUserDataDirt(Net::FriendManager*);
void FriendMgr_clearAccUserDataDirtyFlag(Net::FriendManager*);
bool fn_1_162A60(System::Nwc24Manager*, bool* isScheduleChanged);

void WFCConnectPage_setText(WFCConnect* self);
void WFCConnectPage_onDisconnect();
void fn_1_138014(WFCDataStatement* self, s32 type);
void WFCDataStatementPage_onButtonClick(WFCDataStatement* self, PushButton* button);
void fn_1_1380CC(WFCDataStatement* self);
void WFCAllowDataPage_onButtonClick(WFCAllowData* self, PushButton* button);
void WFCAllowDataPage_onBackButtonClick(WFCAllowData* self);
void WFCAllowDataPage_onBackPress(WFCAllowData* self, s32 index, PushButton* button);
void WFCDisconnectPage_onYesNoYesClick(WFCDisconnect* self, s32 index, PushButton* button);

// Base virtuals referenced by manual vtables below.
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q22UI4PageCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q22UI4PageFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv();
void afterControlUpdate__Q22UI4PageFv();
void onUpdate__Q22UI4PageFv();
void onSectionChange__Q22UI4PageFv();
void vf5C__Q22UI4PageFv();
void onDeactivate__Q22UI4PageFv();
void beforeEntranceAnimations__Q22UI4PageFv();
void beforeExitAnimations__Q22UI4PageFv();
void onResume__Q22UI4PageFv();
}

template <class T>
static inline T* castPageByInfo(Page* page, const RuntimeTypeInfo* wanted) {
    if (page == 0) {
        return 0;
    }
    const RuntimeTypeInfo* type = wanted;
    if (page && page->GetRuntimeTypeInfo()->IsDerivedFrom(type)) {
        return static_cast<T*>(page);
    }
    return 0;
}

template <class T>
static inline T* dynamicCastByInfo(Page* page, const RuntimeTypeInfo* wanted) {
    if (page == 0) {
        return 0;
    }
    const RuntimeTypeInfo* type = wanted;
    if (page && page->GetRuntimeTypeInfo()->IsDerivedFrom(type)) {
        return static_cast<T*>(page);
    }
    return 0;
}

template <class T>
static inline T* castPageLocal(Page* page) {
    T* result = UI::dynamicCast<T>(page);
    return result;
}

static inline WFCConnect* getConnectPage() {
    return UI::dynamicCast<WFCConnect>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_WFC_CONNECT]);
}

static inline WFCDataStatement* getDataStatementPage() {
    return castPageByInfo<WFCDataStatement>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_WFC_DATA_STATEMENT], &lbl_1_bss_47EC);
}

static inline WFCAllowData* getAllowDataPage() {
    return dynamicCastByInfo<WFCAllowData>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_WFC_DATA_ALLOW], &lbl_1_bss_47F0);
}

static inline DisconnectMgr* getDisconnectManagerPage() {
    return UI::dynamicCast<DisconnectMgr>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_DISCONNECT_MGR]);
}

static inline AutoEnding* getBusyPage() {
    return UI::castPage<AutoEnding>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_AUTO_ENDING2]);
}

static inline YesNo* getQuestionPage() {
    return UI::castPage<YesNo>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_VOTERANDOM_MESSAGE_BOX]);
}

static inline s32 getTitleMessage() {
    switch (SectionMgr::sInstance->getSectionId()) {
    case 0x55:
    case 0x56:
    case 0x57:
        return 0x7f1;
    case 0x5b:
    case 0x5c:
    case 0x5d:
        return 0x7f2;
    case 0x83:
    case 0x84:
    case 0xa5:
        return 0x13ba;
    case 0x7d:
    case 0x7e:
    case 0xa1:
    case 0xa2:
        return 0;
    case 0x80:
    case 0x81:
        return 0xfa3;
    case 0x87:
        return 0x19cd;
    default:
        return 0;
    }
}

// the section to return to when the connection failed or was refused
static inline s32 getPreviousSection() {
    s32 section = -1;
    switch (SectionMgr::sInstance->getSectionId()) {
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x5b:
    case 0x5c:
    case 0x5d:
        section = 0x41;
        break;
    case 0x83:
    case 0x84:
        section = 0x7a;
        break;
    case 0xa5:
        section = 0x9e;
        break;
    case 0x7d:
    case 0xa1:
        section = -1;
        break;
    case 0x7e:
    case 0x80:
    case 0x81:
    case 0x87:
        section = 0x7a;
        break;
    case 0xa2:
        section = 0x9e;
        break;
    }
    return section;
}

static inline void setStatementType(WFCDataStatement* self, s32 type) {
    self->mType = type;
    switch (type) {
    case 0:
        self->mExplanationBox.setMessage(0x1ce9, 0);
        break;
    case 1:
        self->mExplanationBox.setMessage(0x1cf0, 0);
        break;
    }
}

static inline void resumeDisconnectManager() {
    DisconnectMgr* page = getDisconnectManagerPage();
    if (page != 0) {
        page->setDisabled(false);
    }
}

static inline void showError(WFCConnect* self, MessageBox* page, u32 message) {
    page->reset();
    page->setTitleText(getTitleMessage(), 0);
    page->setMessageWindowText(message, 0);
    page->mOnCloseHandler = &self->mOnDisconnectHandler;
    self->addPageLayer(UI::PAGE_MESSAGEBOX, 0);
}

// copies what the online library changed into the license and saves it
static inline void saveFriends() {
    if (FriendMgr_isAccUserDataDirt(lbl_1_bss_4A30)) {
        FriendMgr_clearAccUserDataDirtyFlag(lbl_1_bss_4A30);
        LicenseDwcLayout* license = reinterpret_cast<LicenseDwcLayout*>(SaveDataManager::spInstance->getCurrentLicense());
        license->setUserData(*reinterpret_cast<const DwcUserDataLayout*>(lbl_1_bss_4A30->m_userDataCopy));
    }
    memcpy(SaveDataManager::spInstance->getCurrentLicense()->getDwcFriends(), lbl_1_bss_4A30->m_friendListCopy, sizeof(lbl_1_bss_4A30->m_friendListCopy));
    SectionMgr::sInstance->mRksysRequester->requestSaveLicense();
}

static inline void requestSceneChange(SectionMgr* manager, PushButton* button) {
    manager->requestSceneChange(button->getAnimationFrameSize(), 0xff);
}

extern "C" {
HandlerFunctionWords lbl_1_data_CD00 = {0, -1, (void*)WFCConnectPage_onDisconnect};
HandlerFunctionWords lbl_1_data_CD0C = {0, -1, (void*)WFCDataStatementPage_onButtonClick};
HandlerFunctionWords lbl_1_data_CD18 = {0, -1, (void*)fn_1_1380CC};
HandlerFunctionWords lbl_1_data_CD24 = {0, -1, (void*)WFCAllowDataPage_onButtonClick};
HandlerFunctionWords lbl_1_data_CD30 = {0, -1, (void*)WFCAllowDataPage_onBackButtonClick};
HandlerFunctionWords lbl_1_data_CD3C = {0, -1, (void*)WFCAllowDataPage_onBackPress};
HandlerFunctionWords lbl_1_data_CD48 = {0, -1, (void*)WFCDisconnectPage_onYesNoYesClick};

// WFCConnect constructor
WFCConnect* __ct__Q32UI5Pages10WFCConnectFv(WFCConnect* self) {
    CALL_CTOR(self, Page);
    setVtable(self, lbl_1_data_CED4);
    setHandler(self->mOnDisconnectHandler, lbl_1_data_CF38, self, lbl_1_data_CD00);
    CALL_CTOR(&self->mManipulatorManager, ManipulatorManager);
    return self;
}

// WFCConnect destructor
WFCConnect* WFCConnectPage_destroy(WFCConnect* self, s32 shouldDelete) {
    if (self != 0) {
        self->mManipulatorManager.ManipulatorManager::~ManipulatorManager();
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// WFCConnect::onInit
void WFCConnectPage_onInit(WFCConnect* self) {
    self->mManipulatorManager.init(0, false);
    self->setManipulatorManager(&self->mManipulatorManager);
    self->initControlGroup(0);
    SectionMgr::sInstance->mCurSection->createFriendList();
}

// WFCConnect::onActivate
void WFCConnectPage_onActivate(WFCConnect* self) {
    self->mIsConnected = false;
    self->mIsScheduleChanged = false;
    self->mIsDataAllowed = false;
    if (Net::NetManager::spInstance->isConnectionStateIdleOrInMM()) {
        self->mIsConnected = true;
        self->mStatus = 0;
    } else if (SectionMgr::sInstance->mSectionParams->mNetworkStatus == 2) {
        self->mStatus = 1;
        showError(self, castPageLocal<MessageBox>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_MESSAGEBOX]), 0x18ae);
    } else if (SCGetWwwRestriction() == 1) {
        self->mStatus = 2;
        showError(self, UI::castPage<MessageBox>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_MESSAGEBOX]), 0x18ad);
    } else if ((SaveDataManager::spInstance->getGlobalSave().mRaw->mGlobal.mFlags.m[0] & 0x10) == 0) {
        setStatementType(castPageByInfo<WFCDataStatement>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_WFC_DATA_STATEMENT], &lbl_1_bss_47EC), 0);
        self->mStatus = 3;
        self->addPageLayer(UI::PAGE_WFC_DATA_STATEMENT, 0);
    } else {
        WFCConnectPage_setText(self);
    }
}

// WFCConnect::beforeEntranceAnimations
void WFCConnectPage_beforeEntranceAnimations(WFCConnect* self) {
    self->endState();
}

// WFCConnect::afterEntranceAnimations
void fn_1_136A24(WFCConnect* self) {
    if (self->mStatus == 0) {
        self->endStateAnimated(0, 0.0f);
    }
}

// WFCConnect::beforeExitAnimations
void WFCConnectPage_beforeExitAnimations(WFCConnect* self) {
    self->endExitState();
}

// WFCConnect::afterExitAnimations
void WFCConnectPage_afterExitAnimations() {}

// WFCConnect::onDeactivate
void WFCConnectPage_onDeactivate() {
    resumeDisconnectManager();
}

// WFCConnect::afterControlUpdate
void WFCConnectPage_afterControlUpdate(WFCConnect* self) {
    if (self->mCurrentState != UI::STATE_ACTIVE) {
        return;
    }
    switch (self->mStatus) {
    case 6:
        if (!SectionMgr::sInstance->mCurSection->mFriendList->isUpdating()) {
            NetManager_init(Net::NetManager::spInstance, SectionMgr::sInstance->mSectionParams->mLocalPlayerCount);
            self->mStatus = 7;
        }
        break;
    case 7: {
        Net::DisconnectInfo info = Net::NetManager::spInstance->getDisconnectInfo();
        if (Net::NetManager::spInstance->isConnectionStateIdleOrInMM()) {
            self->mIsConnected = true;
            fn_1_C2628(SectionMgr::sInstance->mCurSection->mFriendList);
            self->mStatus = 8;
        } else if (info.type != 0) {
            getBusyPage()->requestEnd();
            self->mStatus = 13;
        }
        break;
    }
    case 8:
        if (!SectionMgr::sInstance->mCurSection->mFriendList->isUpdating()) {
            self->mStatus = 9;
        }
        break;
    case 9: {
        GhostManager* page = UI::castPage<GhostManager>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_GHOST_MANAGER]);
        if (page != 0 && page->mState) {
            break;
        }
        if (fn_1_162A60(System::ptr_Nwc24Manager, &self->mIsScheduleChanged)) {
            self->mStatus = 10;
        } else {
            if (self->mIsScheduleChanged || self->mIsDataAllowed || FriendMgr_isAccUserDataDirt(lbl_1_bss_4A30)) {
                saveFriends();
            }
            self->mStatus = 11;
        }
        break;
    }
    case 10:
        if (System::ptr_Nwc24Manager->getJobState() == 1) {
            break;
        }
        switch (System::ptr_Nwc24Manager->getJobResult()) {
        case 3:
        case 4:
            self->mIsScheduleChanged = false;
            break;
        case 5:
            self->mIsScheduleChanged = false;
            break;
        }
        if (self->mIsScheduleChanged || self->mIsDataAllowed || FriendMgr_isAccUserDataDirt(lbl_1_bss_4A30)) {
            saveFriends();
        }
        self->mStatus = 11;
        break;
    case 11:
        if (!SectionMgr::sInstance->mRksysRequester->checkRequests()) {
            self->mStatus = 12;
            UI::castPage<AutoEnding>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_AUTO_ENDING2])->requestEnd();
        }
        break;
    }
}

// WFCConnect::onResume
void WFCConnectPage_onResume(WFCConnect* self) {
    switch (self->mStatus) {
    case 1:
    case 2:
        self->endStateAnimated(0, 0.0f);
        break;
    case 3:
        setStatementType(getDataStatementPage(), 1);
        self->addPageLayer(UI::PAGE_WFC_DATA_STATEMENT, 0);
        self->mStatus = 4;
        break;
    case 4: {
        WFCDataStatement* page = getDataStatementPage();
        if (page->mResult == 0) {
            self->addPageLayer(UI::PAGE_WFC_DATA_ALLOW, 0);
            self->mStatus = 5;
        } else {
            setStatementType(page, 0);
            self->addPageLayer(UI::PAGE_WFC_DATA_STATEMENT, 1);
            self->mStatus = 3;
        }
        break;
    }
    case 5:
        switch (getAllowDataPage()->mResult) {
        case 0:
            self->mIsDataAllowed = true;
            WFCConnectPage_setText(self);
            break;
        case 1:
            self->endStateAnimated(0, 0.0f);
            break;
        case 2:
            setStatementType(getDataStatementPage(), 1);
            self->addPageLayer(UI::PAGE_WFC_DATA_STATEMENT, 1);
            self->mStatus = 4;
            break;
        }
        break;
    case 13:
        self->mStatus = 14;
        self->addPageLayer(UI::PAGE_DISCONNECT_ERROR, 0);
        break;
    case 12:
        self->endStateAnimated(0, 0.0f);
        self->playSound(0x51, -1);
        break;
    }
}

// WFCConnect::getNextPage
s32 WFCConnectPage_getNextPage(WFCConnect* self) {
    switch (self->mStatus) {
    case 0:
    case 12:
        switch (SectionMgr::sInstance->getSectionId()) {
        case 0x55:
        case 0x56:
        case 0x57:
        case 0x5b:
        case 0x5c:
        case 0x5d:
            return UI::PAGE_WFC_MAIN;
        case 0x83:
            return UI::PAGE_MKCHANNEL_FRIENDS_MENU;
        case 0x84:
            return UI::PAGE_FRIEND_JOIN_MGR;
        case 0x80:
        case 0x81:
            return 0xa0;
        case 0x87:
            return 0xb9;
        default:
            return -1;
        }
    case 1:
    case 2:
    case 14:
        return -1;
    default:
        return -1;
    }
}

// WFCConnect::isHomeMenuWorking
s32 WFCConnectPage_isHomeMenuWorking(WFCConnect* self) {
    switch (self->mStatus) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        return 0;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
        return 3;
    case 14:
        return 0;
    default:
        return 3;
    }
}

// WFCConnect::setText
void WFCConnectPage_setText(WFCConnect* self) {
    DisconnectMgr* disconnectManager = castPageLocal<DisconnectMgr>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_DISCONNECT_MGR]);
    if (disconnectManager != 0) {
        disconnectManager->setDisabled(true);
    }
    SectionMgr::sInstance->mCurSection->mFriendList->sendFriendCodes();
    self->mStatus = 6;
    Section* current = SectionMgr::sInstance->mCurSection;
    SectionId section = current->mSectionId;
    if (section >= 0x7d && 0x7e >= section) goto showBusyPage;
    if (section >= 0xa1 && 0xa2 >= section) goto showBusyPage;
    {
        Globe* roster = UI::castPage<Globe>(current->mPages[UI::PAGE_GLOBE]);
        if (roster != 0) {
            roster->setView0();
        }
    }
showBusyPage:
    AutoEnding* page = UI::castPage<AutoEnding>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_AUTO_ENDING2]);
    page->resetText();
    page->setTitleText(getTitleMessage(), 0);
    page->setMessageWindowText(0xfaa, 0);
    self->addPageLayer(UI::PAGE_AUTO_ENDING2, 0);
}

// WFCConnect::getTitleBMGId
s32 WFCConnectPage_getTitleBMGId() {
    return getTitleMessage();
}

// WFCConnect::onDisconnect
void WFCConnectPage_onDisconnect() {
    s32 section = getPreviousSection();
    if (section != -1) {
        SectionMgr::sInstance->setNextSection((SectionId)section, 0);
        SectionMgr::sInstance->requestSceneChange(0, 0xff);
    }
}

// WFCDataStatement constructor
WFCDataStatement* __ct__Q32UI5Pages16WFCDataStatementFv(WFCDataStatement* self) {
    CALL_CTOR(self, Page);
    setVtable(self, lbl_1_data_CE58);
    setHandler(self->mOnButtonClickHandler, lbl_1_data_CEC8, self, lbl_1_data_CD0C);
    setHandler(self->mOnBackPressHandler, lbl_1_data_CEBC, self, lbl_1_data_CD18);
    CALL_CTOR(&self->mManipulatorManager, ControlsManipulatorManager);
    CALL_CTOR(&self->mTitleText, CtrlMenuPageTitleText);
    CALL_CTOR(&self->mExplanationBox, MessageWindowControl);
    CALL_CTOR(&self->mNextButton, PushButton);
    CALL_CTOR(&self->mBackButton, CtrlMenuBackButton);
    return self;
}

// WFCDataStatement destructor
WFCDataStatement* WFCDataStatementPage_destroy(WFCDataStatement* self, s32 shouldDelete) {
    if (self != 0) {
        self->mBackButton.CtrlMenuBackButton::~CtrlMenuBackButton();
        self->mNextButton.PushButton::~PushButton();
        self->mExplanationBox.MessageWindowControl::~MessageWindowControl();
        self->mTitleText.CtrlMenuPageTitleText::~CtrlMenuPageTitleText();
        self->mManipulatorManager.ControlsManipulatorManager::~ControlsManipulatorManager();
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// WFCDataStatement::onInit
void WFCDataStatementPage_onInit(WFCDataStatement* self) {
    self->mManipulatorManager.init(1, false);
    self->setManipulatorManager(&self->mManipulatorManager);
    self->mManipulatorManager.setDistanceFunc(1);
    self->mManipulatorManager.setGlobalHandler(UI::BACK_PRESS, self->mOnBackPressHandler, false, false);
    self->initControlGroup(4);
    self->addControl(0, &self->mTitleText, 0);
    self->mTitleText.load(0);
    self->addControl(1, &self->mExplanationBox, 0);
    self->mExplanationBox.load("message_window", "MessageWindow", "MessageWindow");
    self->mExplanationBox.setMessage(0x1ce9, 0);
    self->addControl(2, &self->mNextButton, 0);
    self->mNextButton.load("button", "OptionExplanationButton", "Next", 1, false, false);
    self->mNextButton.mButtonId = 2;
    self->mNextButton.setOnClickHandler(self->mOnButtonClickHandler, false);
    self->addControl(3, &self->mBackButton, 0);
    self->mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    self->mBackButton.mButtonId = 3;
    self->mBackButton.setOnClickHandler(self->mOnButtonClickHandler, false);
    self->mNextButton.selectInitial(0);
    self->mType = 0;
    self->mResult = -1;
}

// WFCDataStatement::onActivate
void WFCDataStatementPage_onActivate(WFCDataStatement* self) {
    getConnectPage();
    self->mTitleText.LayoutUIControl::setMessage(getTitleMessage(), 0);
    self->mNextButton.selectInitial(0);
    switch (self->mType) {
    case 0:
        self->mBackButton.setPlayerBitfield(0);
        self->mBackButton.mIsHidden = true;
        break;
    case 1:
        self->mBackButton.setPlayerBitfield(1);
        self->mBackButton.mIsHidden = false;
        break;
    }
    self->mResult = -1;
}

// WFCDataStatement::setType
void fn_1_138014(WFCDataStatement* self, s32 type) {
    setStatementType(self, type);
}

// WFCDataStatement::onButtonClick
void WFCDataStatementPage_onButtonClick(WFCDataStatement* self, PushButton* button) {
    switch (button->mButtonId) {
    case 2:
        self->mResult = 0;
        self->endStateAnimated(0, button->getAnimationFrameSize());
        break;
    case 3:
        self->mResult = 1;
        self->endStateAnimated(1, button->getAnimationFrameSize());
        break;
    }
}

// WFCDataStatement::onBackPress
void fn_1_1380CC(WFCDataStatement* self) {
    if (self->mType == 1) {
        self->mResult = 1;
        self->endStateAnimated(1, 0.0f);
    }
}

// WFCAllowData constructor
WFCAllowData* __ct__Q32UI5Pages12WFCAllowDataFv(WFCAllowData* self) {
    CALL_CTOR(self, Page);
    setVtable(self, lbl_1_data_CDC4);
    setHandler(self->mOnButtonClickHandler, lbl_1_data_CE4C, self, lbl_1_data_CD24);
    setHandler(self->mOnBackPressHandler, lbl_1_data_CE40, self, lbl_1_data_CD30);
    setHandler(self->mOnRefuseHandler, lbl_1_data_CE28, self, lbl_1_data_CD3C);
    CALL_CTOR(&self->mManipulatorManager, ControlsManipulatorManager);
    CALL_CTOR(&self->mTitleText, CtrlMenuPageTitleText);
    CALL_CTOR(&self->mExplanationBox, MessageWindowControl);
    CALL_CTOR(&self->mAllowButton, PushButton);
    CALL_CTOR(&self->mRefuseButton, PushButton);
    CALL_CTOR(&self->mBackButton, CtrlMenuBackButton);
    return self;
}

// WFCAllowData destructor
WFCAllowData* WFCAllowDataPage_destroy(WFCAllowData* self, s32 shouldDelete) {
    if (self != 0) {
        self->mBackButton.CtrlMenuBackButton::~CtrlMenuBackButton();
        self->mRefuseButton.PushButton::~PushButton();
        self->mAllowButton.PushButton::~PushButton();
        self->mExplanationBox.MessageWindowControl::~MessageWindowControl();
        self->mTitleText.CtrlMenuPageTitleText::~CtrlMenuPageTitleText();
        self->mManipulatorManager.ControlsManipulatorManager::~ControlsManipulatorManager();
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// WFCAllowData::onInit
void WFCAllowDataPage_onInit(WFCAllowData* self) {
    self->mManipulatorManager.init(1, false);
    self->setManipulatorManager(&self->mManipulatorManager);
    self->mManipulatorManager.setDistanceFunc(1);
    self->mManipulatorManager.setGlobalHandler(UI::BACK_PRESS, self->mOnBackPressHandler, false, false);
    self->initControlGroup(5);
    self->addControl(0, &self->mTitleText, 0);
    self->mTitleText.load(0);
    self->addControl(1, &self->mExplanationBox, 0);
    self->mExplanationBox.load("message_window", "OptionMessageWindowHalf", "MessageWindowHalf");
    self->mExplanationBox.setMessage(0x1cea, 0);
    self->addControl(2, &self->mAllowButton, 0);
    self->mAllowButton.load("button", "OptionSelectButton", "Option0_2_Popup", 1, false, false);
    self->mAllowButton.mButtonId = 2;
    self->mAllowButton.setOnClickHandler(self->mOnButtonClickHandler, false);
    self->mAllowButton.setMessage(0x1ceb, 0);
    self->addControl(3, &self->mRefuseButton, 0);
    self->mRefuseButton.load("button", "OptionSelectButton", "Option1_2_Popup", 1, false, false);
    self->mRefuseButton.mButtonId = 3;
    self->mRefuseButton.setOnClickHandler(self->mOnButtonClickHandler, false);
    self->mRefuseButton.setMessage(0x1cec, 0);
    self->addControl(4, &self->mBackButton, 0);
    self->mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    self->mBackButton.mButtonId = 4;
    self->mBackButton.setOnClickHandler(self->mOnButtonClickHandler, false);
    self->mRefuseButton.selectInitial(0);
}

// WFCAllowData::onActivate
void WFCAllowDataPage_onActivate(WFCAllowData* self) {
    getConnectPage();
    self->mTitleText.LayoutUIControl::setMessage(getTitleMessage(), 0);
    self->mResult = 2;
    if (self->mAnimDirection == 0) {
        self->mRefuseButton.selectInitial(0);
    }
}

// WFCAllowData::onResume
void WFCAllowDataPage_onResume(WFCAllowData* self) {
    if (getQuestionPage()->mClickedButtonId == 0) {
        self->endStateAnimated(0, 0.0f);
    } else {
        self->mResult = 2;
    }
}

// WFCAllowData::onButtonClick
void WFCAllowDataPage_onButtonClick(WFCAllowData* self, PushButton* button) {
    switch (button->mButtonId) {
    case 2:
        self->mResult = 0;
        self->endStateAnimated(0, button->getAnimationFrameSize());
        SaveDataManager::spInstance->getGlobalSave().mRaw->mGlobal.mFlags.m[0] |= 0x10;
        break;
    case 3: {
        self->mResult = 1;
        YesNo* page = getQuestionPage();
        page->setMessageBoxMsg(0x1cee, 0);
        page->prepareButton(0, 0x7d2, 0, 0, &self->mOnRefuseHandler);
        page->prepareButton(1, 0x7d3, 0, 0, 0);
        page->mInitialButtonIdx = 1;
        self->addPageLayer(UI::PAGE_VOTERANDOM_MESSAGE_BOX, 0);
        break;
    }
    case 4:
        self->mResult = 2;
        self->endStateAnimated(1, button->getAnimationFrameSize());
        break;
    }
}

// WFCAllowData::onBackButtonClick
void WFCAllowDataPage_onBackButtonClick(WFCAllowData* self) {
    self->mResult = 2;
    self->endStateAnimated(1, 0.0f);
}

// WFCAllowData::onBackPress
void WFCAllowDataPage_onBackPress(WFCAllowData* self, s32 index, PushButton* button) {
    s32 section = getPreviousSection();
    if (section != -1) {
        SectionMgr::sInstance->setNextSection((SectionId)section, 0);
        requestSceneChange(SectionMgr::sInstance, button);
    }
}

// WFCDisconnect constructor
WFCDisconnect* __ct__Q32UI5Pages13WFCDisconnectFv(WFCDisconnect* self) {
    CALL_CTOR(self, Page);
    setVtable(self, lbl_1_data_CD54);
    CALL_CTOR(&self->mManipulatorManager, ManipulatorManager);
    setHandler(self->mOnYesNoYesClickHandler, lbl_1_data_CDB8, self, lbl_1_data_CD48);
    return self;
}

// WFCDisconnect destructor
WFCDisconnect* WFCDisconnectPage_destroy(WFCDisconnect* self, s32 shouldDelete) {
    if (self != 0) {
        self->mManipulatorManager.ManipulatorManager::~ManipulatorManager();
        __dt__Q22UI4PageFv(self, 0);
        if (shouldDelete > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// WFCDisconnect::onInit
void WFCDisconnectPage_onInit(WFCDisconnect* self) {
    self->mManipulatorManager.init(0, false);
    self->setManipulatorManager(&self->mManipulatorManager);
    self->initControlGroup(0);
}

// WFCDisconnect::onActivate
void WFCDisconnectPage_onActivate(WFCDisconnect* self) {
    if (Net::NetManager::spInstance->isConnectionStateIdleOrInMM()) {
        self->mIsConnected = 1;
        DisconnectMgr* disconnectManager = castPageLocal<DisconnectMgr>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_DISCONNECT_MGR]);
        if (disconnectManager != 0) {
            disconnectManager->setDisabled(true);
        }
        YesNo* page = UI::castPage<YesNo>(SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_VOTERANDOM_MESSAGE_BOX]);
        page->reset();
        page->setMessageBoxMsg(0xfab, 0);
        page->prepareButton(0, 0xfac, 0, 1, &self->mOnYesNoYesClickHandler);
        page->prepareButton(1, 0xfad, 0, -1, 0);
        page->mInitialButtonIdx = 1;
        self->addPageLayer(UI::PAGE_VOTERANDOM_MESSAGE_BOX, 0);
    } else {
        self->mIsConnected = 0;
        SectionMgr::sInstance->setNextSection((SectionId)0x3f, 1);
        SectionMgr::sInstance->requestSceneChange(0, 0xff);
    }
}

// WFCDisconnect::beforeEntranceAnimations
void WFCDisconnectPage_beforeEntranceAnimations(WFCDisconnect* self) {
    self->endState();
}

// WFCDisconnect::beforeExitAnimations
void WFCDisconnectPage_beforeExitAnimations(WFCDisconnect* self) {
    self->endExitState();
}

// WFCDisconnect::onDeactivate
void WFCDisconnectPage_onDeactivate() {
    resumeDisconnectManager();
}

// WFCDisconnect::onResume
void WFCDisconnectPage_onResume(WFCDisconnect* self) {
    self->endStateAnimated(0, 0.0f);
}

static inline void changeMusic(Audio::SinglePlayer* soundManager, SectionId section) {
    soundManager->prepareSound(Section::getSoundId(section), false);
}

// WFCDisconnect::onYesNoYesClick
void WFCDisconnectPage_onYesNoYesClick(WFCDisconnect* self, s32 index, PushButton* button) {
    SectionMgr::sInstance->mCurSection->scheduleDisconnection();
    SectionMgr* manager = SectionMgr::sInstance;
    SectionId section = manager->getSectionId();
    if (section >= 0x83 && 0x84 >= section) {
        manager->setNextSection((SectionId)0x7a, 1);
        changeMusic(Audio::SinglePlayer::sInstance, (SectionId)0x7a);
    } else {
        manager->setNextSection((SectionId)0x41, 1);
        changeMusic(Audio::SinglePlayer::sInstance, (SectionId)0x41);
    }
    requestSceneChange(SectionMgr::sInstance, button);
}

// WFCDisconnect::GetRuntimeTypeInfo
const RuntimeTypeInfo* WFCDisconnectPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_47F4;
}

// WFCAllowData::GetRuntimeTypeInfo
const RuntimeTypeInfo* WFCAllowDataPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_47F0;
}

// WFCDataStatement::GetRuntimeTypeInfo
const RuntimeTypeInfo* WFCDataStatementPage_GetRuntimeTypeInfo() {
    return &lbl_1_bss_47EC;
}

// WFCConnect::GetRuntimeTypeInfo
const RuntimeTypeInfo* WFCConnectPage_GetRuntimeTypeInfo() {
    return &WFCConnect::typeInfo;
}

void TriggerPtmf_806492FC(ButtonHandlerCall* self, void* index, u32 button) {
    (self->subject->*(self->function))(index, button);
}

void TriggerPtmf_8064932C(ButtonHandlerCall* self, void* index, u32 button) {
    (self->subject->*(self->function))(index, button);
}

void TriggerPtmf_8064935C(ButtonHandlerCall* self, void* button, u32 player) {
    (self->subject->*(self->function))(button, player);
}

void TriggerPtmf_8064938C(ButtonHandlerCall* self, void* button, u32 player) {
    (self->subject->*(self->function))(button, player);
}

void TriggerPtmf_806493BC(PadHandlerCall* self, u32 player) {
    (self->subject->*(self->function))(player);
}

void TriggerPtmf_806493EC(PadHandlerCall* self, u32 player) {
    (self->subject->*(self->function))(player);
}

void TriggerPtmf_8064941C(PadHandlerCall* self, u32 player) {
    (self->subject->*(self->function))(player);
}

void* lbl_1_data_CD54[] = {
    0, 0, (void*)WFCDisconnectPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)WFCDisconnectPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)WFCDisconnectPage_onActivate, (void*)WFCDisconnectPage_onDeactivate, (void*)WFCDisconnectPage_beforeEntranceAnimations, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)WFCDisconnectPage_beforeExitAnimations, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)WFCDisconnectPage_onResume, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)WFCDisconnectPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_CDB8[] = {
    0, 0, (void*)TriggerPtmf_806492FC,
};

void* lbl_1_data_CDC4[] = {
    0, 0, (void*)WFCAllowDataPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)WFCAllowDataPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)WFCAllowDataPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)WFCAllowDataPage_onResume, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)WFCAllowDataPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_CE28[] = {
    0, 0, (void*)TriggerPtmf_8064932C, 0,
    0, 0,
};

void* lbl_1_data_CE40[] = {
    0, 0, (void*)TriggerPtmf_806493BC,
};

void* lbl_1_data_CE4C[] = {
    0, 0, (void*)TriggerPtmf_8064935C,
};

void* lbl_1_data_CE58[] = {
    0, 0, (void*)WFCDataStatementPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q22UI4PageCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)WFCDataStatementPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)WFCDataStatementPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q22UI4PageFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q22UI4PageFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q22UI4PageFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)WFCDataStatementPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_CEBC[] = {
    0, 0, (void*)TriggerPtmf_806493EC,
};

void* lbl_1_data_CEC8[] = {
    0, 0, (void*)TriggerPtmf_8064938C,
};

void* lbl_1_data_CED4[] = {
    0, 0, (void*)WFCConnectPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)WFCConnectPage_getNextPage, (void*)WFCConnectPage_isHomeMenuWorking, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q22UI4PageFQ22UI6PageIdUl, (void*)WFCConnectPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)WFCConnectPage_onActivate, (void*)WFCConnectPage_onDeactivate, (void*)WFCConnectPage_beforeEntranceAnimations, (void*)fn_1_136A24,
    (void*)WFCConnectPage_beforeExitAnimations, (void*)WFCConnectPage_afterExitAnimations, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)WFCConnectPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)WFCConnectPage_onResume, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)WFCConnectPage_GetRuntimeTypeInfo,
};

void* lbl_1_data_CF38[] = {
    0, 0, (void*)TriggerPtmf_8064941C, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
};

RuntimeTypeInfo lbl_1_bss_47EC(&Page::typeInfo);
RuntimeTypeInfo lbl_1_bss_47F0(&Page::typeInfo);
RuntimeTypeInfo lbl_1_bss_47F4(&Page::typeInfo);
}
