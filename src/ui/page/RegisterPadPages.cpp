// The pages that sign in the controllers of all players: the list of the players (page 0x61), the page that asks each
// player to press a button (0x62), the page that connects new Wii Remotes (0x63) and the question whether everything is
// right (0x64).
// Class layouts adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW), names informed by mkw-sp (MIT, Copyright (c)
// 2021-2023 Pablo Stebler).

#pragma legacy_struct_alignment off

#include <stdio.h>

#include <system/KPadDirector.hpp>
#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/PadControl.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Other/BackModel.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/section/SectionPad.hpp>
#include <ui/text/Text.hpp>


#define TICKS_PER_SECOND (*(u32*)0x800000f8 >> 2)

using nw4r::ut::detail::RuntimeTypeInfo;

extern "C" {
void OSSleepTicks(s64);

u8 GetLocalPlayerCount(); // number of local players in an online race

void requestPad__Q22UI10SectionPadFUc(UI::SectionPad*, s32 playerId);          // symbols.txt has FUc, binary passes s32 without clrlwi
void SectionPad_resetPadsStatus(UI::SectionPad*);                              // resetPadsStatus
u32 fn_1_10B6CC(const UI::SectionPad*, u32 padId);              // is this controller connected
bool SectionPad_has4WiimotePads(const UI::SectionPad*);                        // has4WiimotePads

void PageInputManager_setHandler(
    UI::PageManipulatorManager*, s32 action, const UI::PtmfHolderBase_1A<void, u32>& handler, bool isTriggered);
}

namespace UI {

template <typename T, const RuntimeTypeInfo* TYPE> static inline T* castDerivedPage(Page* page) {
    const RuntimeTypeInfo* type = TYPE;
    if (page && page->GetRuntimeTypeInfo()->IsDerivedFrom(type)) {
        return static_cast<T*>(page);
    }
    return nullptr;
}

// The page, if it is of this class.
template <typename T, const RuntimeTypeInfo* TYPE> static inline T* castPage(Page* page) {
    if (page == nullptr) {
        return nullptr;
    }
    return castDerivedPage<T, TYPE>(page);
}

static inline Section* getSection() { return SectionMgr::sInstance->mCurSection; }

static inline Page* getAnyPage(Section* section, PageId pageId) { return section->mPages[pageId]; }

static inline SectionPad* getPads() { return &SectionMgr::sInstance->pad; }

// Every local player has a bit. Two play at least.
static inline u32 getPlayerFlags(s32 playerCount) {
    return 3 | (playerCount >= 3 ? 4 : 0) | (playerCount >= 4 ? 8 : 0);
}

// The last digit of a controller's id says what it is.
enum { CONTROLLER_KIND_GC = 4 };

static inline bool isGameCubePad(s32 padId) { return (padId & 0xf) == CONTROLLER_KIND_GC; }

namespace Pages {


// The page behind the others: one control for each player.
class RegisteredPads : public Page {
public:
    RegisteredPads();
    ~RegisteredPads() override;
    PageId getNextPage() const override;
    void onInit() override;
    void onActivate() override;
    void beforeEntranceAnimations() override;
    void afterEntranceAnimations() override;
    void afterExitAnimations() override;
    void afterControlUpdate() override;
    NW4R_UT_RTTI_DECL(RegisteredPads);

    void registerPad(s32 playerId);
    void leave(s32 animDirection, f32 delay);

    PadControl mPads[4]; // 0x044
    ManipulatorManager mManipulatorManager; // 0x654
    s32 mPlayerCount; // 0x664
    bool mIsLeaving; // 0x668
    s32 mLeaveDirection; // 0x66c
    f32 mLeaveDelay; // 0x670
}; // 0x674

// The picture of a Wii Remote with the number of its light.
class ConnectController : public LayoutUIControl {
public:
    ConnectController();
    ~ConnectController() override;
    void initSelf() override;
    void onUpdate() override;
    NW4R_UT_RTTI_DECL(ConnectController);
    const char* getTypeName() const override;

    void load(s32 idx);

    u32 mPadId; // 0x174: the channel and kind of the controller
}; // 0x178

// Calls a member function of the page when somebody presses a button.
template <class T> struct PressHandler : public PtmfHolderBase_1A<void, u32> {
    typedef void (T::*Function)(u32 playerId);
    PressHandler(T* page, Function function) : mPage(page), mFunction(function) {}
    void operator()(u32 playerId) const override { (mPage->*mFunction)(playerId); }
    T* mPage;
    Function mFunction;
}; // 0x14

class RegisterPad : public Page {
public:
    RegisterPad();
    ~RegisterPad() override;
    PageId getNextPage() const override;
    bool isDVDEnabled() override;
    void onInit() override;
    void onActivate() override;
    void afterControlUpdate() override;
    NW4R_UT_RTTI_DECL(RegisterPad);
    int isHomeMenuWorking() const override { return 1; }

    void onBackPress(u32 playerId);
    void onStartPress(u32 playerId);

    PressHandler<RegisterPad> mOnBackPress; // 0x044
    PressHandler<RegisterPad> mOnStartPress; // 0x058
    PageManipulatorManager mManipulatorManager; // 0x06c
    CtrlMenuPageTitleText mTitle; // 0x1b0
    LayoutUIControl mConnectMessage; // 0x324
    ConnectController mControllers[4]; // 0x498
    CtrlMenuInstructionText mInstruction; // 0xa78
    CtrlMenuDummyBack mBackButton; // 0xbec
    s32 mPlayerCount; // 0xd64
    s32 mPlayerId; // 0xd68: the player who has to press a button now, or -1
    bool mIsCancelled; // 0xd6c
}; // 0xd70

// The same picture on the page that connects new Wii Remotes, with a text below it.
class EasyPairingController : public LayoutUIControl {
public:
    EasyPairingController();
    ~EasyPairingController() override;
    void initSelf() override;
    void onUpdate() override;
    NW4R_UT_RTTI_DECL(EasyPairingController);
    const char* getTypeName() const override;

    void load(u8 idx);
    f32 getEnterLength() const;

    u32 mPadId; // 0x174
    u8 mIdx; // 0x178
}; // 0x17c

class PairWiimotes : public Page {
public:
    enum Status {
        STATUS_DONE = 0,
        STATUS_START = 1,
        STATUS_SEARCHING = 2,
        STATUS_STOP = 3,
    };

    PairWiimotes();
    ~PairWiimotes() override;
    void onInit() override;
    void onActivate() override;
    void onDeactivate() override;
    void beforeEntranceAnimations() override;
    void afterEntranceAnimations() override;
    void beforeExitAnimations() override;
    void afterControlUpdate() override;
    NW4R_UT_RTTI_DECL(PairWiimotes);

    void sync();
    void onBackAndStartPress(u32 playerId);

    PressHandler<PairWiimotes> mOnBackAndStartPress; // 0x044
    PageManipulatorManager mManipulatorManager; // 0x058
    LayoutUIControl mWindow; // 0x19c
    LayoutUIControl mTitle; // 0x310
    LayoutUIControl mMessage; // 0x484
    EasyPairingController mControllers[4]; // 0x5f8
    s32 mStatus; // 0xbe8
    f32 mLeaveDelay; // 0xbec
}; // 0xbf0

class ConfirmPads;

// Calls a member function of the page when a button of the page is used.
template <class T> struct ButtonHandler : public PtmfHolderBase_2A<void, PushButton&, s32> {
    typedef void (T::*Function)(PushButton& button, s32 playerId);
    ButtonHandler(T* page, Function function) : mPage(page), mFunction(function) {}
    void operator()(PushButton& button, s32 playerId) const override { (mPage->*mFunction)(button, playerId); }
    T* mPage;
    Function mFunction;
}; // 0x14

// The header of PushButton has the number of the player as u32.
static inline const PtmfHolderBase_2A<void, PushButton&, u32>& toHandler(const ButtonHandler<ConfirmPads>& handler) {
    return reinterpret_cast<const PtmfHolderBase_2A<void, PushButton&, u32>&>(handler);
}

class ConfirmPads : public Page {
public:
    enum {
        BUTTON_CHANGE = 1,
        BUTTON_OK = 2,
        BUTTON_BACK = 3,
    };

    ConfirmPads();
    ~ConfirmPads() override;
    void onInit() override;
    void onActivate() override;
    void onDeactivate() override;
    NW4R_UT_RTTI_DECL(ConfirmPads);
    PageId getNextPage() const override { return mNextPage; }

    void onChangeButtonClick(PushButton& button, s32 playerId);
    void onOkButtonClick(PushButton& button, s32 playerId);
    void onBackButtonClick(PushButton& button, s32 playerId);
    void onButtonSelect(PushButton& button, s32 playerId);
    void onBackPress(u32 playerId);

    ButtonHandler<ConfirmPads> mOnChangeButtonClick; // 0x044
    ButtonHandler<ConfirmPads> mOnOkButtonClick; // 0x058
    ButtonHandler<ConfirmPads> mOnBackButtonClick; // 0x06c
    ButtonHandler<ConfirmPads> mOnButtonSelect; // 0x080
    PressHandler<ConfirmPads> mOnBackPress; // 0x094
    ControlsManipulatorManager mManipulatorManager; // 0x0a8
    CtrlMenuPageTitleText mTitle; // 0x2cc
    PushButton mChangeButton; // 0x440
    PushButton mOkButton; // 0x694
    CtrlMenuBackButton mBackButton; // 0x8e8
    CtrlMenuInstructionText mInstruction; // 0xb4c
    PageId mNextPage; // 0xcc0
}; // 0xcc4

static inline RegisteredPads* getRegisteredPads() {
    return castPage<RegisteredPads, &RegisteredPads::typeInfo>(getAnyPage(getSection(), PAGE_REGISTERED_PADS));
}

RegisteredPads::RegisteredPads() {}

RegisteredPads::~RegisteredPads() {}

void RegisteredPads::onInit() {
    mPlayerCount = GetLocalPlayerCount();
    mManipulatorManager.init(0, false);
    setManipulatorManager(&mManipulatorManager);
    initControlGroup(mPlayerCount);
    for (s32 i = 0; i < mPlayerCount; i++) {
        addControl(i, &mPads[i], 0);
        char variant[16];
        snprintf(variant, sizeof(variant) - 1, "Pad%dP_Div%d", i + 1, mPlayerCount == 2 ? 2 : 4);
        mPads[i].load("pad_recognize", "EntryPlayerPad", variant, i, true, PadControl::PAD_FIXED, 0);
    }
}

void RegisteredPads::onActivate() {
    BackModel* backModel = castPage<BackModel, &BackModel::typeInfo>(getAnyPage(getSection(), PAGE_BACKMODEL));
    if (backModel != nullptr) {
        backModel->mBackgroundModel.requestModel(static_cast<BackModelType>(-1));
    }
    mIsLeaving = false;
    mLeaveDirection = ANIM_NEXT;
    mLeaveDelay = 0.0f;
    SectionPad* pads = getPads();
    bool isComplete = true;
    for (s32 i = 0; i < mPlayerCount; i++) {
        mPads[i].setPadID(pads->getCurrentID(i));
        if (pads->getCurrentID(i) == 0) {
            isComplete = false;
        }
    }
    if (isComplete) {
        addPageLayer(PAGE_CONFIRM_PAD, mAnimDirection);
    } else {
        addPageLayer(PAGE_REGISTER_PAD, mAnimDirection);
    }
}

void RegisteredPads::beforeEntranceAnimations() {}

void RegisteredPads::afterEntranceAnimations() {}

void RegisteredPads::afterControlUpdate() {
    SectionPad* pads = getPads();
    for (s32 i = 0; i < mPlayerCount; i++) {
        mPads[i].setPadID(pads->getCurrentID(i));
    }
    if (mCurrentState == STATE_ACTIVE && mIsLeaving) {
        endStateAnimated(mLeaveDirection, mLeaveDelay);
    }
}

void RegisteredPads::afterExitAnimations() {}

PageId RegisteredPads::getNextPage() const {
    if (getSection()->mSectionId == SECTION_P2_WIFI_SELECT_MII) {
        return mAnimDirection == ANIM_NEXT ? PAGE_MII_SELECT : PAGE_NONE;
    }
    return mAnimDirection == ANIM_NEXT ? PAGE_MULTIPLAYER_MENU : PAGE_NONE;
}

void RegisteredPads::registerPad(s32 playerId) {
    mPads[playerId].registerPad();
    playSound(0x20, playerId);
}

void RegisteredPads::leave(s32 animDirection, f32 delay) {
    mIsLeaving = true;
    mLeaveDirection = animDirection;
    mLeaveDelay = delay;
}

const char* ConnectController::getTypeName() const { return "ConnectController"; }

ConnectController::ConnectController() {}

ConnectController::~ConnectController() {}

void ConnectController::load(s32 idx) {
    switch (idx) {
    case 0:
        mPadId = 0x110;
        break;
    case 1:
        mPadId = 0x210;
        break;
    case 2:
        mPadId = 0x310;
        break;
    case 3:
        mPadId = 0x410;
        break;
    }
    ControlLoader loader(this);
    char variant[16];
    snprintf(variant, sizeof(variant) - 1, "Controller%d", idx);
    const char* animations[] = {
        "Accept",
        "Disacceptable",
        nullptr,
        "Connect",
        "Disconnect",
        "Connect",
        nullptr,
        "Enter",
        "Stable",
        nullptr,
        nullptr,
    };
    loader.load("control", "ControllerConnect", variant, animations);
    mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
    mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
    mAnimator.getAnimationGroupById(2).playAnimationAtFrame(0, 0.0f);
}

void ConnectController::initSelf() {
    mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
    if (fn_1_10B6CC(getPads(), mPadId) == 1) {
        mAnimator.getAnimationGroupById(1).playAnimationAtFrame(1, 0.0f);
    } else {
        mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
    }
    mAnimator.getAnimationGroupById(2).playAnimationAtFrame(0, 0.0f);
}

void ConnectController::onUpdate() {
    if (mAnimator.getAnimationGroupById(1).mCurAnimation == 0) {
        if (fn_1_10B6CC(getPads(), mPadId) == 1) {
            mAnimator.getAnimationGroupById(1).playAnimationAtFrame(1, 0.0f);
            playSound(0x4a, -1);
        }
    } else {
        if (fn_1_10B6CC(getPads(), mPadId) == 0) {
            mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
            playSound(0x4b, -1);
        }
    }
}

RegisterPad::RegisterPad()
    : mOnBackPress(this, &RegisterPad::onBackPress), mOnStartPress(this, &RegisterPad::onStartPress) {}

RegisterPad::~RegisterPad() {}

void RegisterPad::onInit() {
    mPlayerCount = GetLocalPlayerCount();
    mManipulatorManager.init(getPlayerFlags(mPlayerCount), true);
    setManipulatorManager(&mManipulatorManager);
    mManipulatorManager.updatePlayerBitfield2(0);
    PageInputManager_setHandler(&mManipulatorManager, BACK_PRESS, mOnBackPress, false);
    PageInputManager_setHandler(&mManipulatorManager, START_PRESS, mOnStartPress, false);
    initControlGroup(8);
    addControl(0, &mTitle, 0);
    mTitle.load(0);
    mTitle.setMessage(0x961);
    addControl(1, &mConnectMessage, 0);
    {
        ControlLoader loader(&mConnectMessage);
        const char* animations[] = {nullptr, nullptr};
        loader.load("control", "ControllerConnectTitle", "Title", animations);
    }
    for (s32 i = 0; i < 4; i++) {
        addControl(i + 2, &mControllers[i], 0);
        mControllers[i].load((u8)i);
    }
    addControl(6, &mInstruction, 0);
    mInstruction.load();
    addControl(7, &mBackButton, 0);
    mBackButton.load("button", "Back", "ButtonBack", 1);
}

void RegisterPad::onActivate() {
    mIsCancelled = false;
    mPlayerId = -1;
}

void RegisterPad::afterControlUpdate() {
    SectionPad* pads = getPads();
    if (mCurrentState == STATE_ACTIVE && getSection()->isPageTopLayer(this)) {
        if (mIsCancelled) {
            endStateAnimated(ANIM_BACK, 0.0f);
            getRegisteredPads()->leave(ANIM_BACK, 0.0f);
            SectionPad_resetPadsStatus(pads);
            SectionId sectionId = getSection()->mSectionId;
            if (sectionId == SECTION_P2_WIFI_SELECT_MII || sectionId == SECTION_LOCAL_MULTIPLAYER) {
                SectionMgr::sInstance->setNextSection(SECTION_MAIN_MENU_FROM_MENU, ANIM_BACK);
                SectionMgr::sInstance->requestSceneChange(0, 0xff);
            }
        }
        if (mPlayerId != -1 && pads->getCurrentID(mPlayerId) != 0) {
            getRegisteredPads()->registerPad(mPlayerId);
            mPlayerId = -1;
            mInstruction.setMessage(0);
        }
        if (mPlayerId == -1) {
            for (s32 i = 0; i < mPlayerCount; i++) {
                if (pads->getCurrentID(i) == 0) {
                    mPlayerId = i;
                    break;
                }
            }
            if (mPlayerId != -1) {
                requestPad__Q22UI10SectionPadFUc(pads, mPlayerId);
                mInstruction.setMessage(mPlayerId + 0x9c6);
            } else {
                endStateAnimated(ANIM_NEXT, 0.0f);
            }
        }
    }
    // More Wii Remotes can be added while somebody can press + and one of the four is still missing.
    bool canPress = false;
    u32 playerFlags = mManipulatorManager.mActiveLocalPlayerBitfield;
    for (s32 i = 0; i <= 8; i++) {
        if ((playerFlags & (1 << i)) && getPads()->hasAController(i)) {
            canPress = true;
            break;
        }
    }
    bool isVisible = canPress && !SectionPad_has4WiimotePads(getPads()) ? true : false;
    mConnectMessage.mIsHidden = !isVisible;
    if (isVisible) {
        Text::Info info;
        if (!isGameCubePad(getPads()->getCurrentID(0))) {
            info.mBmgToPass[0] = 0x901;
        } else {
            info.mBmgToPass[0] = 0x902;
        }
        mConnectMessage.setMessage(0x9cc, &info);
    }
}

PageId RegisterPad::getNextPage() const { return mAnimDirection == ANIM_NEXT ? PAGE_CONFIRM_PAD : PAGE_NONE; }

bool RegisterPad::isDVDEnabled() { return getSection()->getTopLayerPage() != this; }

void RegisterPad::onBackPress(u32) {
    if (getSection()->isPageTopLayer(this)) {
        mIsCancelled = true;
    }
}

void RegisterPad::onStartPress(u32) {
    if (getSection()->isPageTopLayer(this) && mIsCancelled != true && mPlayerId != -1 &&
        !SectionPad_has4WiimotePads(getPads())) {
        mPlayerId = -1;
        SectionPad_resetPadsStatus(getPads());
        addPageLayer(PAGE_PAIR_WII_REMOTES, ANIM_NEXT);
        mInstruction.setMessage(0);
    }
}

const char* EasyPairingController::getTypeName() const { return "EasyPairingController"; }

EasyPairingController::EasyPairingController() {}

EasyPairingController::~EasyPairingController() {}

void EasyPairingController::load(u8 idx) {
    mIdx = idx;
    switch (idx) {
    case 0:
        mPadId = 0x110;
        break;
    case 1:
        mPadId = 0x210;
        break;
    case 2:
        mPadId = 0x310;
        break;
    case 3:
        mPadId = 0x410;
        break;
    }
    ControlLoader loader(this);
    char variant[16];
    snprintf(variant, sizeof(variant) - 1, "Controller%d", idx);
    const char* animations[] = {
        "Accept",
        "Disacceptable",
        "Acceptable",
        nullptr,
        "Connect",
        "Disconnect",
        "Connect",
        nullptr,
        "Enter",
        "Stable",
        "Enter",
        nullptr,
        nullptr,
    };
    loader.load("control", "EasyPairing", variant, animations);
    mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
    mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
    mAnimator.getAnimationGroupById(2).playAnimationAtFrame(0, 0.0f);
}

void EasyPairingController::initSelf() {
    if (fn_1_10B6CC(getPads(), mPadId) == 1) {
        mAnimator.getAnimationGroupById(1).playAnimationAtFrame(1, 0.0f);
        mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
        setTextBoxMessage("indicator_set_p", mIdx + 0x9f7);
    } else {
        mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
        mAnimator.getAnimationGroupById(0).playAnimationAtFrame(1, 0.0f);
        setTextBoxMessage("indicator_set_p", 0x9f6);
    }
    mAnimator.getAnimationGroupById(2).playAnimationAtFrame(0, 0.0f);
}

void EasyPairingController::onUpdate() {
    if (mAnimator.getAnimationGroupById(1).mCurAnimation == 0) {
        if (fn_1_10B6CC(getPads(), mPadId) == 1) {
            mAnimator.getAnimationGroupById(1).playAnimationAtFrame(1, 0.0f);
            mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
            mAnimator.getAnimationGroupById(2).playAnimationAtFrame(1, 0.0f);
            setTextBoxMessage("indicator_set_p", mIdx + 0x9f7);
            playSound(0x4e, -1);
        }
    } else {
        if (fn_1_10B6CC(getPads(), mPadId) == 0) {
            mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
            mAnimator.getAnimationGroupById(0).playAnimationAtFrame(1, 0.0f);
            setTextBoxMessage("indicator_set_p", 0x9f6);
            playSound(0x4f, -1);
        }
    }
}

f32 EasyPairingController::getEnterLength() const {
    const AnimationGroup& group = mAnimator.getAnimationGroupById(2);
    return group.mAnimations[1].mTransform->GetFrameSize() / group.mAnimations[1].mSpeed;
}

PairWiimotes::PairWiimotes() : mOnBackAndStartPress(this, &PairWiimotes::onBackAndStartPress) {}

PairWiimotes::~PairWiimotes() {}

void PairWiimotes::onInit() {
    mStatus = STATUS_DONE;
    mManipulatorManager.init(getPlayerFlags(GetLocalPlayerCount()), true);
    setManipulatorManager(&mManipulatorManager);
    mManipulatorManager.updatePlayerBitfield2(1);
    PageInputManager_setHandler(&mManipulatorManager, START_PRESS, mOnBackAndStartPress, false);
    PageInputManager_setHandler(&mManipulatorManager, BACK_PRESS, mOnBackAndStartPress, false);
    initControlGroup(7);
    addControl(0, &mWindow, 0);
    {
        ControlLoader loader(&mWindow);
        const char* animations[] = {nullptr, nullptr};
        loader.load("control", "EasyPairingWindow", "Window", animations);
    }
    addControl(1, &mTitle, 0);
    {
        ControlLoader loader(&mTitle);
        const char* animations[] = {
            "Fade",
            "Show",
            nullptr,
            "Loop",
            "Loop",
            nullptr,
            nullptr,
        };
        loader.load("control", "EasyPairingTitle", "Title", animations);
        mTitle.mAnimator.getAnimationGroupById(0).playAnimationAtFrame(0, 0.0f);
        mTitle.mAnimator.getAnimationGroupById(1).playAnimationAtFrame(0, 0.0f);
    }
    addControl(2, &mMessage, 0);
    {
        ControlLoader loader(&mMessage);
        const char* animations[] = {nullptr, nullptr};
        loader.load("control", "EasyPairingMessage", "Message", animations);
    }
    for (s32 i = 0; i < 4; i++) {
        addControl(i + 3, &mControllers[i], 0);
        mControllers[i].load(i);
    }
}

void PairWiimotes::onActivate() {
    mLeaveDelay = 0.0f;
    Text::Info info;
    if (!isGameCubePad(getPads()->getCurrentID(0))) {
        info.mBmgToPass[0] = 0x901;
    } else {
        info.mBmgToPass[0] = 0x902;
    }
    mMessage.setMessage(0x9ce, &info);
}

void PairWiimotes::afterEntranceAnimations() { mStatus = STATUS_START; }

void PairWiimotes::beforeEntranceAnimations() { playSound(0x4c, -1); }

void PairWiimotes::beforeExitAnimations() { playSound(0x4d, -1); }

// The search has to be over before the page is gone.
void PairWiimotes::onDeactivate() {
    while (mStatus != STATUS_DONE) {
        sync();
        if (mStatus == STATUS_SEARCHING && !SectionPad_has4WiimotePads(getPads())) {
            mStatus = STATUS_STOP;
        }
        OSSleepTicks((s64)(TICKS_PER_SECOND / 1000) * 10);
    }
}

void PairWiimotes::afterControlUpdate() {
    if (mCurrentState == STATE_ACTIVE) {
        sync();
        if (mStatus == STATUS_DONE) {
            const Page* padPage = getSection()->mSystemPages[0]; // about a missing controller
            if (padPage->getState() < STATE_ACTIVATING || padPage->getState() > STATE_EXITING) {
                endStateAnimated(ANIM_NEXT, mLeaveDelay);
            }
        }
    }
}

void PairWiimotes::sync() {
    switch (mStatus) {
    case STATUS_START:
        if (SectionPad_has4WiimotePads(getPads())) {
            mStatus = STATUS_DONE;
        }
        switch (::System::KPadDirector::spInstance->startSync()) {
        case 0:
            mStatus = STATUS_SEARCHING;
            break;
        case 2:
            mStatus = STATUS_SEARCHING;
            break;
        }
        break;
    case STATUS_SEARCHING:
        if (SectionPad_has4WiimotePads(getPads())) {
            mStatus = STATUS_DONE;
            mLeaveDelay = mControllers[0].getEnterLength();
        } else {
            const Page* padPage = getSection()->mSystemPages[0]; // about a missing controller
            if (padPage->getState() >= STATE_ACTIVATING && padPage->getState() <= STATE_EXITING) {
                mStatus = STATUS_STOP;
                mLeaveDelay = 0.0f;
            }
        }
        break;
    case STATUS_STOP:
        switch (::System::KPadDirector::spInstance->stopSync()) {
        case 0:
            mStatus = STATUS_DONE;
            break;
        case 2:
            mStatus = STATUS_DONE;
            break;
        }
        break;
    }
}

void PairWiimotes::onBackAndStartPress(u32) {
    if (mStatus == STATUS_SEARCHING && !SectionPad_has4WiimotePads(getPads())) {
        mStatus = STATUS_STOP;
    }
}

ConfirmPads::ConfirmPads()
    : mOnChangeButtonClick(this, &ConfirmPads::onChangeButtonClick),
      mOnOkButtonClick(this, &ConfirmPads::onOkButtonClick),
      mOnBackButtonClick(this, &ConfirmPads::onBackButtonClick), mOnButtonSelect(this, &ConfirmPads::onButtonSelect),
      mOnBackPress(this, &ConfirmPads::onBackPress) {}

ConfirmPads::~ConfirmPads() {}

void ConfirmPads::onInit() {
    mManipulatorManager.init(1, true);
    setManipulatorManager(&mManipulatorManager);
    mManipulatorManager.setDistanceFunc(2);
    mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPress, false, false);
    mManipulatorManager.updatePlayerBitfield2(getPlayerFlags(GetLocalPlayerCount()));
    initControlGroup(5);
    addControl(0, &mTitle, 0);
    mTitle.load(0);
    mTitle.setMessage(0x961);
    addControl(1, &mChangeButton, 0);
    mChangeButton.load("button", "PlayerEntryButton", "Reset", 1, false, false);
    mChangeButton.mButtonId = BUTTON_CHANGE;
    mChangeButton.setOnClickHandler(toHandler(mOnChangeButtonClick), false);
    mChangeButton.setOnSelectHandler(toHandler(mOnButtonSelect));
    addControl(2, &mOkButton, 0);
    mOkButton.load("button", "PlayerEntryButton", "OK", 1, false, false);
    mOkButton.mButtonId = BUTTON_OK;
    mOkButton.setOnClickHandler(toHandler(mOnOkButtonClick), false);
    mOkButton.setOnSelectHandler(toHandler(mOnButtonSelect));
    addControl(3, &mBackButton, 0);
    mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    mBackButton.mButtonId = BUTTON_BACK;
    mBackButton.setOnClickHandler(toHandler(mOnBackButtonClick), false);
    mBackButton.setOnSelectHandler(toHandler(mOnButtonSelect));
    addControl(4, &mInstruction, 0);
    mInstruction.load();
    mOkButton.selectInitial(0);
    mInstruction.setMessage(0x9ca);
}

void ConfirmPads::onActivate() {
    mNextPage = PAGE_NONE;
    mOkButton.selectInitial(0);
    mInstruction.setMessage(0x9ca);
}

void ConfirmPads::onDeactivate() {
    if (mNextPage == PAGE_REGISTER_PAD) {
        getPads()->resetAllPads();
    }
}

void ConfirmPads::onChangeButtonClick(PushButton& button, s32) {
    endStateAnimated(ANIM_BACK, button.getAnimationFrameSize());
    mNextPage = PAGE_REGISTER_PAD;
    button.setClickSoundId(6);
}

void ConfirmPads::onOkButtonClick(PushButton& button, s32) {
    endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
    getRegisteredPads()->leave(ANIM_NEXT, button.getAnimationFrameSize());
}

void ConfirmPads::onBackButtonClick(PushButton& button, s32) {
    endStateAnimated(ANIM_BACK, button.getAnimationFrameSize());
    getRegisteredPads()->leave(ANIM_BACK, button.getAnimationFrameSize());
    SectionId sectionId = getSection()->mSectionId;
    if (sectionId == SECTION_P2_WIFI_SELECT_MII || sectionId == SECTION_LOCAL_MULTIPLAYER) {
        SectionMgr::sInstance->setNextSection(SECTION_MAIN_MENU_FROM_MENU, ANIM_BACK);
        SectionMgr* manager = SectionMgr::sInstance;
        manager->requestSceneChange((s32)button.getAnimationFrameSize(), 0xff);
    }
}

void ConfirmPads::onButtonSelect(PushButton& button, s32) {
    switch (button.mButtonId) {
    case BUTTON_OK:
        mInstruction.setMessage(0x9ca);
        break;
    case BUTTON_CHANGE:
        mInstruction.setMessage(0x9cb);
        break;
    case BUTTON_BACK:
        mInstruction.setMessage(0);
        break;
    }
}

void ConfirmPads::onBackPress(u32) {
    endStateAnimated(ANIM_BACK, 0.0f);
    getRegisteredPads()->leave(ANIM_BACK, 0.0f);
    SectionId sectionId = getSection()->mSectionId;
    if (sectionId == SECTION_P2_WIFI_SELECT_MII || sectionId == SECTION_LOCAL_MULTIPLAYER) {
        SectionMgr::sInstance->setNextSection(SECTION_MAIN_MENU_FROM_MENU, ANIM_BACK);
        SectionMgr::sInstance->requestSceneChange(0, 0xff);
    }
}

NW4R_UT_RTTI_DEF_DERIVED(RegisteredPads, Page);
NW4R_UT_RTTI_DEF_DERIVED(ConnectController, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(RegisterPad, Page);
NW4R_UT_RTTI_DEF_DERIVED(EasyPairingController, LayoutUIControl);
NW4R_UT_RTTI_DEF_DERIVED(PairWiimotes, Page);
NW4R_UT_RTTI_DEF_DERIVED(ConfirmPads, Page);

} // namespace Pages
} // namespace UI
