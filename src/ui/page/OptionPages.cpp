// The pages of the options menu: the first list (page 0xc0), the list for the network (0xc1), the page that explains an
// option (0xc2), the pages with two or three choices (0xc3 and 0xc4), the page for the region (0xc5) and the page
// without controls that leads through all of them and saves the result (0xc6).
// Class layouts adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW).

#pragma legacy_struct_alignment off

#include <stdio.h>

#include <sound/SinglePlayer.hpp>
#include <system/Nwc24Manager.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/page/Other/ActionLess.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/page/Other/YesNo.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/text/Text.hpp>


extern "C" {
bool fn_1_1613BC(System::Nwc24Manager*); // starts to register the console at the message service
bool fn_1_160FDC(System::Nwc24Manager*, bool isPublic); // starts to change the setting of the message service
void SinglePlayer_preventActiveSoundStop(Audio::SinglePlayer*); // the music goes on in the next section
}

namespace UI {
namespace Pages {

using ::System::Nwc24Manager;
using ::System::SaveDataManager;

class MasterOptions;

// What the function gets: the player who pressed the button, or the message that was closed.
template <class T> struct EventArgument {
    typedef u32 Type;
};
template <> struct EventArgument<MasterOptions> {
    typedef Click& Type;
};

// Calls a member function of the page.
template <class T> struct EventHandler : public PtmfHolderBase_1A<void, typename EventArgument<T>::Type> {
    typedef typename EventArgument<T>::Type Argument;
    typedef void (T::*Function)(Argument argument);
    EventHandler(T* page, Function function) : mPage(page), mFunction(function) {}
    void operator()(Argument argument) const override { (mPage->*mFunction)(argument); }
    T* mPage;
    Function mFunction;
    PTMF_PADDING(mFunction)
}; // 0x14

// Calls a member function of the page when one of its buttons is pressed.
template <class T> struct ButtonHandler : public PtmfHolderBase_2A<void, PushButton&, u32> {
    typedef void (T::*Function)(PushButton& button, u32 playerId);
    ButtonHandler(T* page, Function function) : mPage(page), mFunction(function) {}
    void operator()(PushButton& button, u32 playerId) const override { (mPage->*mFunction)(button, playerId); }
    T* mPage;
    Function mFunction;
    PTMF_PADDING(mFunction)
}; // 0x14

class Options : public Page {
public:
    enum {
        BUTTON_RUMBLE = 1,
        BUTTON_NETWORK = 2,
        BUTTON_BACK = 3,
        BUTTON_CHANNEL = 4,
    };

    Options();
    ~Options() override;
    void onInit() override;
    void onDispose() override;
    void onActivate() override;
    NW4R_UT_RTTI_DECL(Options);
    PageId getNextPage() const override { return mNextPage; }

    void onButtonClick(PushButton& button, u32 playerId);
    void onBackPress(u32 playerId);

    ButtonHandler<Options> mOnButtonClick; // 0x044
    EventHandler<Options> mOnBackPress; // 0x058
    ControlsManipulatorManager mManipulatorManager; // 0x06c
    CtrlMenuPageTitleText mTitle; // 0x290
    PushButton mRumbleButton; // 0x404
    PushButton mNetworkButton; // 0x658
    PushButton mChannelButton; // 0x8ac
    CtrlMenuBackButton mBackButton; // 0xb00
    PageId mNextPage; // 0xd64
}; // 0xd68
static_assert(sizeof(Options) == 0xd68);

class WiFiOptions : public Page {
public:
    enum {
        BUTTON_REGION = 1,
        BUTTON_SEND_ADDRESS = 2,
        BUTTON_MESSAGE_SERVICE = 3,
        BUTTON_UPLOAD_DATA = 4,
        BUTTON_DISPLAY_MII = 5,
        BUTTON_BACK = 6,
    };

    WiFiOptions();
    ~WiFiOptions() override;
    void onInit() override;
    void onActivate() override;
    NW4R_UT_RTTI_DECL(WiFiOptions);
    PageId getNextPage() const override { return mNextPage; }

    void onButtonClick(PushButton& button, u32 playerId);
    void onBackPress(u32 playerId);

    ButtonHandler<WiFiOptions> mOnButtonClick; // 0x0044
    EventHandler<WiFiOptions> mOnBackPress; // 0x0058
    ControlsManipulatorManager mManipulatorManager; // 0x006c
    CtrlMenuPageTitleText mTitle; // 0x0290
    PushButton mRegionButton; // 0x0404
    PushButton mSendAddressButton; // 0x0658
    PushButton mMessageServiceButton; // 0x08ac
    PushButton mUploadDataButton; // 0x0b00
    PushButton mDisplayMiiButton; // 0x0d54
    CtrlMenuBackButton mBackButton; // 0x0fa8
    PageId mNextPage; // 0x120c
}; // 0x1210
static_assert(sizeof(WiFiOptions) == 0x1210);

class OptionExplanation : public Page {
public:
    enum {
        BUTTON_NEXT = 2,
        BUTTON_BACK = 3,
    };
    enum Choice {
        CHOICE_NEXT = 0,
        CHOICE_BACK = 1,
    };

    OptionExplanation();
    ~OptionExplanation() override;
    void onInit() override;
    void onActivate() override;
    NW4R_UT_RTTI_DECL(OptionExplanation);

    void setTitleText(u32 messageId);
    void setMessageWindowText(u32 messageId);
    void onButtonClick(PushButton& button, u32 playerId);
    void onBackPress(u32 playerId);

    ButtonHandler<OptionExplanation> mOnButtonClick; // 0x044
    EventHandler<OptionExplanation> mOnBackPress; // 0x058
    ControlsManipulatorManager mManipulatorManager; // 0x06c
    CtrlMenuPageTitleText mTitle; // 0x290
    MessageWindowControl mMessageWindow; // 0x404
    PushButton mNextButton; // 0x578
    CtrlMenuBackButton mBackButton; // 0x7cc
    Choice mChoice; // 0xa30
}; // 0xa34
static_assert(sizeof(OptionExplanation) == 0xa34);

class OptionChoice : public Page {
public:
    enum {
        CHOICE_NONE = -1,
        MAX_CHOICE_COUNT = 3,
    };

    OptionChoice();
    ~OptionChoice() override;
    void onInit() override;
    void onActivate() override;
    void onResume() override;
    NW4R_UT_RTTI_DECL(OptionChoice);

    void setTitleText(u32 messageId);
    void setMessageWindowText(u32 messageId);
    // The player has to confirm the choice if there is a question for it.
    void setButtonText(s32 choice, u32 messageId, u32 questionId);
    void setInitialButton(u8 choice);
    void onButtonClick(PushButton& button, u32 playerId);
    void onBackPress(u32 playerId);

    ButtonHandler<OptionChoice> mOnButtonClick; // 0x044
    EventHandler<OptionChoice> mOnBackPress; // 0x058
    ControlsManipulatorManager mManipulatorManager; // 0x06c
    CtrlMenuPageTitleText mTitle; // 0x290
    MessageWindowControl mMessageWindow; // 0x404
    PushButton mButtons[MAX_CHOICE_COUNT]; // 0x578
    CtrlMenuBackButton mBackButton; // 0xc74
    u32 mQuestionIds[MAX_CHOICE_COUNT]; // 0xed8
    s32 mChoiceCount; // 0xee4
    s32 mChoice; // 0xee8
    u8 mInitialButton; // 0xeec
}; // 0xef0
static_assert(sizeof(OptionChoice) == 0xef0);

class RegionOptions : public Page {
public:
    RegionOptions();
    ~RegionOptions() override;
    PageId getNextPage() const override;
    void onInit() override;
    void onActivate() override;
    NW4R_UT_RTTI_DECL(RegionOptions);

    void onButtonClick(PushButton& button, u32 playerId);
    void onBackButtonClick(PushButton& button, u32 playerId);
    void onBackPress(u32 playerId);

    ButtonHandler<RegionOptions> mOnButtonClick; // 0x044
    ButtonHandler<RegionOptions> mOnBackButtonClick; // 0x058
    EventHandler<RegionOptions> mOnBackPress; // 0x06c
    ControlsManipulatorManager mManipulatorManager; // 0x080
    CtrlMenuPageTitleText mTitle; // 0x2a4
    MessageWindowControl mMessageWindow; // 0x418
    PushButton mOkButton; // 0x58c
    CtrlMenuBackButton mBackButton; // 0x7e0
}; // 0xa44
static_assert(sizeof(RegionOptions) == 0xa44);

class MasterOptions : public Page {
public:
    enum Type {
        TYPE_RUMBLE = 0,
        TYPE_SEND_ADDRESS = 1,
        TYPE_REGISTER_MESSAGE_SERVICE = 2,
        TYPE_MESSAGE_SERVICE = 3,
        TYPE_UPLOAD_DATA = 4,
        TYPE_DISPLAY_MII = 5,
    };
    enum State {
        STATE_EXPLANATION = 0,
        STATE_SECOND_EXPLANATION = 1,
        STATE_CHOICE = 2,
        STATE_REGISTERING = 3,
        STATE_REGISTERED = 4,
        STATE_REGISTER_FAILED = 5,
        STATE_CHANGING = 6,
        STATE_CHANGED = 7,
        STATE_CHANGE_FAILED = 8,
        STATE_SAVED = 9,
    };

    MasterOptions();
    ~MasterOptions() override;
    void onInit() override;
    void onActivate() override;
    void beforeEntranceAnimations() override;
    void beforeExitAnimations() override;
    void afterControlUpdate() override;
    void onResume() override;
    NW4R_UT_RTTI_DECL(MasterOptions);
    PageId getNextPage() const override { return mNextPage; }

    void setType(Type type);
    void showExplanation(u32 animDirection);
    void showSecondExplanation(u32 animDirection);
    void showChoice(u32 animDirection);
    void registerMessageService();
    void changeMessageService(bool isPublic);
    void showSaved();
    void showError();
    void onClick(Click& page);

    EventHandler<MasterOptions> mOnClick; // 0x44
    ManipulatorManager mManipulatorManager; // 0x58
    Type mType; // 0x68
    State mState; // 0x6c
    PageId mNextPage; // 0x70
    s32 mChoice; // 0x74
}; // 0x78
static_assert(sizeof(MasterOptions) == 0x78);

// The options that belong to the whole save file and not to a license.
enum SavedOption {
    OPTION_RUMBLE = ::System::RawGlobalSave::FLAG_GC_RUMBLE,
    OPTION_SEND_ADDRESS = ::System::RawGlobalSave::FLAG_SHARE_LOCATION,
    OPTION_MESSAGE_SERVICE = 1 << 3,
    OPTION_UPLOAD_DATA = 1 << 4,
    OPTION_DISPLAY_MII = ::System::RawGlobalSave::FLAG_SHOW_MIIS,
};

static inline u32& getOptions() {
    return SaveDataManager::spInstance->getGlobalSave().mRaw->mGlobal.mFlags.m[0];
}

static inline bool isEnabled(u32 option) {
    return (getOptions() & option) != 0;
}

static inline Section* getSection() {
    return SectionMgr::sInstance->mCurSection;
}

static inline Page* getPage(PageId id) {
    return getSection()->mPages[id];
}

// The page, if it is of this class.
template <typename T> static inline T* findPage(PageId id) {
    return castPage<T>(getPage(id));
}

NW4R_UT_RTTI_DEF_DERIVED(Options, Page);
NW4R_UT_RTTI_DEF_DERIVED(WiFiOptions, Page);
NW4R_UT_RTTI_DEF_DERIVED(OptionExplanation, Page);
NW4R_UT_RTTI_DEF_DERIVED(OptionChoice, Page);
NW4R_UT_RTTI_DEF_DERIVED(RegionOptions, Page);
NW4R_UT_RTTI_DEF_DERIVED(MasterOptions, Page);

Options::Options() : mOnButtonClick(this, &Options::onButtonClick), mOnBackPress(this, &Options::onBackPress) {}

Options::~Options() {}

void Options::onInit() {
    mNextPage = PAGE_NONE;
    mManipulatorManager.init(1, false);
    setManipulatorManager(&mManipulatorManager);
    mManipulatorManager.setDistanceFunc(1);
    mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPress, false, false);
    initControlGroup(5);
    addControl(0, &mTitle, 0);
    mTitle.load(1);
    mTitle.setMessage(0x1b5a, nullptr);
    addControl(1, &mRumbleButton, 0);
    mRumbleButton.load("button", "OptionTopButton", "Rumble", 1, false, false);
    mRumbleButton.mButtonId = BUTTON_RUMBLE;
    mRumbleButton.setOnClickHandler(mOnButtonClick, false);
    addControl(2, &mNetworkButton, 0);
    mNetworkButton.load("button", "OptionTopButton", "Network", 1, false, false);
    mNetworkButton.mButtonId = BUTTON_NETWORK;
    mNetworkButton.setOnClickHandler(mOnButtonClick, false);
    addControl(4, &mChannelButton, 0);
    mChannelButton.load("button", "OptionTopButton", "ChannelInstall", 1, false, false);
    mChannelButton.mButtonId = BUTTON_CHANNEL;
    mChannelButton.setOnClickHandler(mOnButtonClick, false);
    addControl(3, &mBackButton, 0);
    mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    mBackButton.mButtonId = BUTTON_BACK;
    mBackButton.setOnClickHandler(mOnButtonClick, false);
    mRumbleButton.selectInitial(0);
}

void Options::onDispose() {}

void Options::onActivate() {
    mNextPage = PAGE_NONE;
    if (mAnimDirection == ANIM_NEXT) {
        mRumbleButton.selectInitial(0);
    }
}

void Options::onButtonClick(PushButton& button, u32) {
    switch (button.mButtonId) {
    case BUTTON_RUMBLE:
        findPage<MasterOptions>(PAGE_MASTER_OPTIONS)->mType = MasterOptions::TYPE_RUMBLE;
        mNextPage = PAGE_MASTER_OPTIONS;
        endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
        break;
    case BUTTON_NETWORK:
        mNextPage = PAGE_WIFI_OPTIONS;
        endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
        break;
    case BUTTON_CHANNEL:
        mNextPage = PAGE_MKCHANNEL_EXPLANATION;
        endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
        break;
    case BUTTON_BACK:
        mNextPage = PAGE_NONE;
        changeSectionBySceneChange(SECTION_MAIN_MENU_FROM_LICENSE, ANIM_BACK, button.getAnimationFrameSize());
        break;
    }
}

void Options::onBackPress(u32) {
    mNextPage = PAGE_NONE;
    changeSectionBySceneChange(SECTION_MAIN_MENU_FROM_LICENSE, ANIM_BACK, 0.0f);
}

WiFiOptions::WiFiOptions()
    : mOnButtonClick(this, &WiFiOptions::onButtonClick), mOnBackPress(this, &WiFiOptions::onBackPress) {}

WiFiOptions::~WiFiOptions() {}

void WiFiOptions::onInit() {
    mNextPage = PAGE_NONE;
    mManipulatorManager.init(1, false);
    setManipulatorManager(&mManipulatorManager);
    mManipulatorManager.setDistanceFunc(1);
    mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPress, false, false);
    initControlGroup(7);
    addControl(0, &mTitle, 0);
    mTitle.load(1);
    mTitle.setMessage(0x1b59, nullptr);
    addControl(1, &mRegionButton, 0);
    mRegionButton.load("button", "NetworkOptionButton", "ChangeAddress", 1, false, false);
    mRegionButton.mButtonId = BUTTON_REGION;
    mRegionButton.setOnClickHandler(mOnButtonClick, false);
    addControl(2, &mSendAddressButton, 0);
    mSendAddressButton.load("button", "NetworkOptionButton", "SendAddress", 1, false, false);
    mSendAddressButton.mButtonId = BUTTON_SEND_ADDRESS;
    mSendAddressButton.setOnClickHandler(mOnButtonClick, false);
    addControl(3, &mMessageServiceButton, 0);
    mMessageServiceButton.load("button", "NetworkOptionButton", "MessageService", 1, false, false);
    mMessageServiceButton.mButtonId = BUTTON_MESSAGE_SERVICE;
    mMessageServiceButton.setOnClickHandler(mOnButtonClick, false);
    addControl(4, &mUploadDataButton, 0);
    mUploadDataButton.load("button", "NetworkOptionButton", "UploadData", 1, false, false);
    mUploadDataButton.mButtonId = BUTTON_UPLOAD_DATA;
    mUploadDataButton.setOnClickHandler(mOnButtonClick, false);
    addControl(5, &mDisplayMiiButton, 0);
    mDisplayMiiButton.load("button", "NetworkOptionButton", "DisplayMii", 1, false, false);
    mDisplayMiiButton.mButtonId = BUTTON_DISPLAY_MII;
    mDisplayMiiButton.setOnClickHandler(mOnButtonClick, false);
    addControl(6, &mBackButton, 0);
    mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    mBackButton.mButtonId = BUTTON_BACK;
    mBackButton.setOnClickHandler(mOnButtonClick, false);
    mRegionButton.selectInitial(0);
}

void WiFiOptions::onActivate() {
    mNextPage = PAGE_NONE;
    if (mAnimDirection == ANIM_NEXT) {
        mRegionButton.selectInitial(0);
    }
}

void WiFiOptions::onButtonClick(PushButton& button, u32) {
    switch (button.mButtonId) {
    case BUTTON_REGION:
        mNextPage = PAGE_REGION_OPTIONS;
        endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
        break;
    case BUTTON_SEND_ADDRESS:
    case BUTTON_MESSAGE_SERVICE:
    case BUTTON_UPLOAD_DATA:
    case BUTTON_DISPLAY_MII: {
        MasterOptions* page = findPage<MasterOptions>(PAGE_MASTER_OPTIONS);
        mNextPage = PAGE_MASTER_OPTIONS;
        switch (button.mButtonId) {
        case BUTTON_SEND_ADDRESS:
            page->setType(MasterOptions::TYPE_SEND_ADDRESS);
            break;
        case BUTTON_MESSAGE_SERVICE:
            page->setType(MasterOptions::TYPE_MESSAGE_SERVICE);
            break;
        case BUTTON_UPLOAD_DATA:
            page->setType(MasterOptions::TYPE_UPLOAD_DATA);
            break;
        case BUTTON_DISPLAY_MII:
            page->setType(MasterOptions::TYPE_DISPLAY_MII);
            break;
        }
        endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
        break;
    }
    case BUTTON_BACK:
        mNextPage = PAGE_OPTIONS;
        endStateAnimated(ANIM_BACK, button.getAnimationFrameSize());
        break;
    }
}

void WiFiOptions::onBackPress(u32) {
    mNextPage = PAGE_OPTIONS;
    endStateAnimated(ANIM_BACK, 0.0f);
}

OptionExplanation::OptionExplanation()
    : mOnButtonClick(this, &OptionExplanation::onButtonClick), mOnBackPress(this, &OptionExplanation::onBackPress) {}

OptionExplanation::~OptionExplanation() {}

void OptionExplanation::onInit() {
    mChoice = CHOICE_NEXT;
    mManipulatorManager.init(1, false);
    setManipulatorManager(&mManipulatorManager);
    mManipulatorManager.setDistanceFunc(1);
    mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPress, false, false);
    initControlGroup(4);
    addControl(0, &mTitle, 0);
    mTitle.load(1);
    addControl(1, &mMessageWindow, 0);
    mMessageWindow.load("message_window", "MessageWindow", "MessageWindow");
    addControl(2, &mNextButton, 0);
    mNextButton.load("button", "OptionExplanationButton", "Next", 1, false, false);
    mNextButton.mButtonId = BUTTON_NEXT;
    mNextButton.setOnClickHandler(mOnButtonClick, false);
    addControl(3, &mBackButton, 0);
    mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    mBackButton.mButtonId = BUTTON_BACK;
    mBackButton.setOnClickHandler(mOnButtonClick, false);
    mNextButton.selectInitial(0);
}

void OptionExplanation::onActivate() {
    mChoice = CHOICE_NEXT;
    mNextButton.selectInitial(0);
}

void OptionExplanation::setTitleText(u32 messageId) {
    mTitle.setMessage(messageId, nullptr);
}

void OptionExplanation::setMessageWindowText(u32 messageId) {
    mMessageWindow.setMessage(messageId, nullptr);
}

void OptionExplanation::onButtonClick(PushButton& button, u32) {
    switch (button.mButtonId) {
    case BUTTON_NEXT:
        mChoice = CHOICE_NEXT;
        endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
        break;
    case BUTTON_BACK:
        mChoice = CHOICE_BACK;
        switch ((s32)getSection()->mSectionId) {
        case SECTION_JOIN_MESSAGE_SERVICE:
            changeSectionBySceneChange(SECTION_CHANNEL_FROM_MENU, ANIM_BACK, button.getAnimationFrameSize());
            break;
        case 0xac:
            changeSectionBySceneChange((SectionId)0x9e, ANIM_BACK, button.getAnimationFrameSize());
            break;
        default:
            endStateAnimated(ANIM_BACK, button.getAnimationFrameSize());
            break;
        }
        break;
    }
}

void OptionExplanation::onBackPress(u32) {
    mChoice = CHOICE_BACK;
    switch ((s32)getSection()->mSectionId) {
    case SECTION_JOIN_MESSAGE_SERVICE:
        changeSectionBySceneChange(SECTION_CHANNEL_FROM_MENU, ANIM_BACK, 0.0f);
        break;
    case 0xac:
        changeSectionBySceneChange((SectionId)0x9e, ANIM_BACK, 0.0f);
        break;
    default:
        endStateAnimated(ANIM_BACK, 0.0f);
        break;
    }
}

OptionChoice::OptionChoice()
    : mOnButtonClick(this, &OptionChoice::onButtonClick), mOnBackPress(this, &OptionChoice::onBackPress) {}

OptionChoice::~OptionChoice() {}

void OptionChoice::onInit() {
    switch (mPageId) {
    case PAGE_OPTIONS_2CHOICES:
        mChoiceCount = 2;
        break;
    case PAGE_OPTIONS_3CHOICES:
        mChoiceCount = 3;
        break;
    }
    mManipulatorManager.init(1, false);
    setManipulatorManager(&mManipulatorManager);
    switch (mPageId) {
    case PAGE_OPTIONS_2CHOICES:
        mManipulatorManager.setDistanceFunc(2);
        break;
    case PAGE_OPTIONS_3CHOICES:
        mManipulatorManager.setDistanceFunc(1);
        break;
    }
    mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPress, false, false);
    switch (mPageId) {
    case PAGE_OPTIONS_2CHOICES:
        initControlGroup(5);
        break;
    case PAGE_OPTIONS_3CHOICES:
        initControlGroup(6);
        break;
    }
    addControl(0, &mTitle, 0);
    mTitle.load(1);
    addControl(1, &mMessageWindow, 0);
    switch (mPageId) {
    case PAGE_OPTIONS_2CHOICES:
        mMessageWindow.load("message_window", "OptionMessageWindowHalf", "MessageWindowHalf");
        break;
    case PAGE_OPTIONS_3CHOICES:
        mMessageWindow.load("message_window", "OptionMessageWindowQuarter", "MessageWindowQuarter");
        break;
    }
    for (s32 i = 0; i < mChoiceCount; ++i) {
        addControl(i + 3, &mButtons[i], 0);
        char variant[15];
        snprintf(variant, sizeof(variant), "Option%d_%d", i, mChoiceCount);
        mButtons[i].load("button", "OptionSelectButton", variant, 1, false, false);
        mButtons[i].mButtonId = i;
        mButtons[i].setOnClickHandler(mOnButtonClick, false);
    }
    addControl(2, &mBackButton, 0);
    mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    mBackButton.mButtonId = CHOICE_NONE;
    mBackButton.setOnClickHandler(mOnButtonClick, false);
    mInitialButton = 0;
    mButtons[mInitialButton].selectInitial(0);
}

void OptionChoice::onActivate() {
    mChoice = CHOICE_NONE;
    if (mAnimDirection == ANIM_NEXT) {
        mButtons[mInitialButton].selectInitial(0);
    }
}

void OptionChoice::onResume() {
    if (findPage<YesNo>(PAGE_VOTERANDOM_MESSAGE_BOX)->mClickedButtonId == 0) {
        endStateAnimated(ANIM_NEXT, 0.0f);
    } else {
        mChoice = CHOICE_NONE;
    }
}

void OptionChoice::setTitleText(u32 messageId) {
    mTitle.setMessage(messageId, nullptr);
}

void OptionChoice::setMessageWindowText(u32 messageId) {
    mMessageWindow.setMessage(messageId, nullptr);
}

void OptionChoice::setButtonText(s32 choice, u32 messageId, u32 questionId) {
    mButtons[choice].setMessage(messageId, nullptr);
    mQuestionIds[(u8)choice] = questionId;
}

void OptionChoice::setInitialButton(u8 choice) {
    mInitialButton = choice;
}

void OptionChoice::onButtonClick(PushButton& button, u32) {
    mChoice = button.mButtonId;
    if (button.mButtonId >= 0) {
        if (mQuestionIds[mChoice] != 0) {
            YesNo* page = findPage<YesNo>(PAGE_VOTERANDOM_MESSAGE_BOX);
            page->reset();
            page->setMessageBoxMsg(mQuestionIds[mChoice], nullptr);
            page->prepareButton(0, 0x7d2, nullptr, (u32)-1, nullptr);
            page->prepareButton(1, 0x7d3, nullptr, (u32)-1, nullptr);
            page->mInitialButtonIdx = 1;
            addPageLayer(PAGE_VOTERANDOM_MESSAGE_BOX, ANIM_NEXT);
            button.setClickSoundId(0);
        } else {
            endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
        }
    } else {
        endStateAnimated(ANIM_BACK, button.getAnimationFrameSize());
    }
}

void OptionChoice::onBackPress(u32) {
    mChoice = CHOICE_NONE;
    endStateAnimated(ANIM_BACK, 0.0f);
}

RegionOptions::RegionOptions()
    : mOnButtonClick(this, &RegionOptions::onButtonClick),
      mOnBackButtonClick(this, &RegionOptions::onBackButtonClick),
      mOnBackPress(this, &RegionOptions::onBackPress) {}

RegionOptions::~RegionOptions() {}

void RegionOptions::onInit() {
    mManipulatorManager.init(1, false);
    setManipulatorManager(&mManipulatorManager);
    mManipulatorManager.setDistanceFunc(1);
    mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPress, false, false);
    initControlGroup(4);
    addControl(0, &mTitle, 0);
    mTitle.load(1);
    mTitle.setMessage(0x1c20, nullptr);
    addControl(1, &mMessageWindow, 0);
    mMessageWindow.load("message_window", "MessageWindowHalf", "MessageWindowHalf");
    mMessageWindow.setMessage(0x1c21, nullptr);
    addControl(2, &mOkButton, 0);
    mOkButton.load("button", "ConfirmOK", "OK", 1, false, false);
    mOkButton.setOnClickHandler(mOnButtonClick, false);
    addControl(3, &mBackButton, 0);
    mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    mBackButton.setOnClickHandler(mOnBackButtonClick, false);
    mOkButton.selectInitial(0);
}

void RegionOptions::onActivate() {
    mOkButton.selectInitial(0);
}

PageId RegionOptions::getNextPage() const {
    if (mAnimDirection == ANIM_NEXT) {
        return PAGE_NONE;
    }
    switch ((s32)getSection()->mSectionId) {
    case SECTION_OPTIONS:
    case 0xaa:
        return PAGE_WIFI_OPTIONS;
    case SECTION_CHOOSE_REGION:
    case 0xab:
        return PAGE_NONE;
    }
    return PAGE_NONE;
}

void RegionOptions::onButtonClick(PushButton& button, u32) {
    changeSectionBySceneChange((SectionId)3, ANIM_NEXT, button.getAnimationFrameSize());
}

void RegionOptions::onBackButtonClick(PushButton& button, u32) {
    switch ((s32)getSection()->mSectionId) {
    case SECTION_OPTIONS:
    case 0xaa:
        endStateAnimated(ANIM_BACK, button.getAnimationFrameSize());
        break;
    case SECTION_CHOOSE_REGION:
        changeSectionBySceneChange(SECTION_CHANNEL_FROM_MENU, ANIM_BACK, button.getAnimationFrameSize());
        break;
    case 0xab:
        changeSectionBySceneChange((SectionId)0x9e, ANIM_BACK, button.getAnimationFrameSize());
        break;
    }
}

void RegionOptions::onBackPress(u32) {
    switch ((s32)getSection()->mSectionId) {
    case SECTION_OPTIONS:
    case 0xaa:
        endStateAnimated(ANIM_BACK, 0.0f);
        break;
    case SECTION_CHOOSE_REGION:
        changeSectionBySceneChange(SECTION_CHANNEL_FROM_MENU, ANIM_BACK, 0.0f);
        break;
    case 0xab:
        changeSectionBySceneChange((SectionId)0x9e, ANIM_BACK, 0.0f);
        break;
    }
}

MasterOptions::MasterOptions() : mOnClick(this, &MasterOptions::onClick) {}

MasterOptions::~MasterOptions() {}

void MasterOptions::onInit() {
    mManipulatorManager.init(0, false);
    setManipulatorManager(&mManipulatorManager);
    initControlGroup(0);
    setTransitionSound(0, 0);
}

void MasterOptions::onActivate() {
    switch ((s32)getSection()->mSectionId) {
    case SECTION_JOIN_MESSAGE_SERVICE:
    case 0xac:
        mType = TYPE_REGISTER_MESSAGE_SERVICE;
        break;
    }
    mNextPage = PAGE_NONE;
    mChoice = OptionChoice::CHOICE_NONE;
    switch (mType) {
    case TYPE_RUMBLE:
        showChoice(ANIM_NEXT);
        break;
    case TYPE_SEND_ADDRESS:
    case TYPE_REGISTER_MESSAGE_SERVICE:
    case TYPE_MESSAGE_SERVICE:
    case TYPE_UPLOAD_DATA:
    case TYPE_DISPLAY_MII:
        showExplanation(ANIM_NEXT);
        break;
    }
}

void MasterOptions::beforeEntranceAnimations() {
    endState();
}

void MasterOptions::beforeExitAnimations() {
    endExitState();
}

void MasterOptions::afterControlUpdate() {
    switch (mState) {
    case STATE_REGISTERING:
        if (::System::ptr_Nwc24Manager->getJobState() != Nwc24Manager::JOB_STATE_RUNNING) {
            switch (::System::ptr_Nwc24Manager->getJobResult()) {
            case Nwc24Manager::JOB_RESULT_SUCCESS:
                mState = STATE_REGISTERED;
                break;
            case Nwc24Manager::JOB_RESULT_FAILED:
                mState = STATE_REGISTER_FAILED;
                break;
            default:
                mState = STATE_REGISTER_FAILED;
                break;
            }
            findPage<AutoEnding>(PAGE_LARGE_INFO_BOX_WITH_SPINNER)->requestEnd();
        }
        break;
    case STATE_CHANGING:
        if (::System::ptr_Nwc24Manager->getJobState() != Nwc24Manager::JOB_STATE_RUNNING) {
            switch (::System::ptr_Nwc24Manager->getJobResult()) {
            case Nwc24Manager::JOB_RESULT_SUCCESS:
                mState = STATE_CHANGED;
                break;
            case Nwc24Manager::JOB_RESULT_FAILED:
                mState = STATE_CHANGE_FAILED;
                break;
            default:
                mState = STATE_CHANGE_FAILED;
                break;
            }
            findPage<AutoEnding>(PAGE_LARGE_INFO_BOX_WITH_SPINNER)->requestEnd();
        }
        break;
    }
}

void MasterOptions::onResume() {
    switch (mState) {
    case STATE_EXPLANATION:
        if (findPage<OptionExplanation>(PAGE_OPTION_EXPLANATION)->mChoice == OptionExplanation::CHOICE_NEXT) {
            if (mType == TYPE_UPLOAD_DATA) {
                showSecondExplanation(ANIM_NEXT);
            } else {
                showChoice(ANIM_NEXT);
            }
        } else {
            switch ((s32)getSection()->mSectionId) {
            case SECTION_JOIN_MESSAGE_SERVICE:
            case 0xac:
                mNextPage = PAGE_NONE;
                break;
            default:
                mNextPage = PAGE_WIFI_OPTIONS;
                break;
            }
            endStateAnimated(ANIM_BACK, 0.0f);
        }
        break;
    case STATE_SECOND_EXPLANATION:
        if (findPage<OptionExplanation>(PAGE_OPTION_EXPLANATION)->mChoice == OptionExplanation::CHOICE_NEXT) {
            showChoice(ANIM_NEXT);
        } else {
            showExplanation(ANIM_BACK);
        }
        break;
    case STATE_CHOICE: {
        PageId pageId = mType == TYPE_MESSAGE_SERVICE ? PAGE_OPTIONS_3CHOICES : PAGE_OPTIONS_2CHOICES;
        OptionChoice* page = findPage<OptionChoice>(pageId);
        if (mType == TYPE_RUMBLE) {
            if (page->mChoice >= 0) {
                mChoice = page->mChoice;
                switch (mChoice) {
                case 0:
                    getOptions() |= OPTION_RUMBLE;
                    break;
                case 1:
                    getOptions() &= ~OPTION_RUMBLE;
                    break;
                }
                showSaved();
            } else {
                mNextPage = PAGE_OPTIONS;
                endStateAnimated(ANIM_BACK, 0.0f);
            }
        } else if (page->mChoice >= 0) {
            mChoice = page->mChoice;
            switch (mType) {
            case TYPE_SEND_ADDRESS:
                switch (mChoice) {
                case 0:
                    getOptions() |= OPTION_SEND_ADDRESS;
                    showSaved();
                    break;
                case 1:
                    getOptions() &= ~OPTION_SEND_ADDRESS;
                    showSaved();
                    break;
                }
                break;
            case TYPE_REGISTER_MESSAGE_SERVICE:
                switch (mChoice) {
                case 0:
                    registerMessageService();
                    break;
                case 1:
                    getOptions() &= ~OPTION_MESSAGE_SERVICE;
                    showSaved();
                    break;
                }
                break;
            case TYPE_MESSAGE_SERVICE:
                switch (mChoice) {
                case 0:
                    changeMessageService(false);
                    break;
                case 1:
                    changeMessageService(true);
                    break;
                case 2:
                    getOptions() |= OPTION_MESSAGE_SERVICE;
                    showSaved();
                    break;
                }
                break;
            case TYPE_UPLOAD_DATA:
                switch (mChoice) {
                case 0:
                    getOptions() |= OPTION_UPLOAD_DATA;
                    showSaved();
                    break;
                case 1:
                    getOptions() &= ~OPTION_UPLOAD_DATA;
                    showSaved();
                    break;
                }
                break;
            case TYPE_DISPLAY_MII:
                switch (mChoice) {
                case 0:
                    getOptions() |= OPTION_DISPLAY_MII;
                    showSaved();
                    break;
                case 1:
                    getOptions() &= ~OPTION_DISPLAY_MII;
                    showSaved();
                    break;
                }
                break;
            }
        } else if (mType == TYPE_UPLOAD_DATA) {
            showSecondExplanation(ANIM_BACK);
        } else {
            showExplanation(ANIM_BACK);
        }
        break;
    }
    case STATE_REGISTERED:
        getOptions() |= OPTION_MESSAGE_SERVICE;
        showSaved();
        break;
    case STATE_REGISTER_FAILED:
        showError();
        break;
    case STATE_CHANGED:
        getOptions() &= ~OPTION_MESSAGE_SERVICE;
        showSaved();
        break;
    case STATE_CHANGE_FAILED:
        showError();
        break;
    case STATE_SAVED:
        endStateAnimated(ANIM_NEXT, 0.0f);
        break;
    }
}

void MasterOptions::setType(Type type) {
    switch (type) {
    case TYPE_RUMBLE:
    case TYPE_SEND_ADDRESS:
    case TYPE_UPLOAD_DATA:
    case TYPE_DISPLAY_MII:
        mType = type;
        break;
    case TYPE_REGISTER_MESSAGE_SERVICE:
    case TYPE_MESSAGE_SERVICE:
        if (getOptions() & OPTION_MESSAGE_SERVICE) {
            mType = TYPE_MESSAGE_SERVICE;
        } else {
            mType = TYPE_REGISTER_MESSAGE_SERVICE;
        }
        break;
    }
}

void MasterOptions::showExplanation(u32 animDirection) {
    OptionExplanation* page = findPage<OptionExplanation>(PAGE_OPTION_EXPLANATION);
    switch (mType) {
    case TYPE_SEND_ADDRESS:
        page->setTitleText(0x1c52);
        page->setMessageWindowText(0x1c53);
        break;
    case TYPE_REGISTER_MESSAGE_SERVICE:
        page->setTitleText(0x1c84);
        page->setMessageWindowText(0x1c85);
        break;
    case TYPE_MESSAGE_SERVICE:
        page->setTitleText(0x1c84);
        page->setMessageWindowText(0x1cb6);
        break;
    case TYPE_UPLOAD_DATA:
        page->setTitleText(0x1ce8);
        page->setMessageWindowText(0x1ce9);
        break;
    case TYPE_DISPLAY_MII:
        page->setTitleText(0x1d4c);
        page->setMessageWindowText(0x1d4d);
        break;
    }
    addPageLayer(PAGE_OPTION_EXPLANATION, animDirection);
    mState = STATE_EXPLANATION;
}

void MasterOptions::showSecondExplanation(u32 animDirection) {
    OptionExplanation* page = findPage<OptionExplanation>(PAGE_OPTION_EXPLANATION);
    page->setTitleText(0x1ce8);
    page->setMessageWindowText(0x1cf0);
    addPageLayer(PAGE_OPTION_EXPLANATION, animDirection);
    mState = STATE_SECOND_EXPLANATION;
}

void MasterOptions::showChoice(u32 animDirection) {
    PageId pageId = mType == TYPE_MESSAGE_SERVICE ? PAGE_OPTIONS_3CHOICES : PAGE_OPTIONS_2CHOICES;
    OptionChoice* page = findPage<OptionChoice>(pageId);
    switch (mType) {
    case TYPE_RUMBLE:
        page->setTitleText(0x1bbc);
        page->setMessageWindowText(0x1bbd);
        page->setButtonText(0, 0x1bbe, 0);
        page->setButtonText(1, 0x1bbf, 0);
        page->setInitialButton(isEnabled(OPTION_RUMBLE) ? 0 : 1);
        break;
    case TYPE_SEND_ADDRESS:
        page->setTitleText(0x1c52);
        page->setMessageWindowText(0x1c54);
        page->setButtonText(0, 0x1c55, 0);
        page->setButtonText(1, 0x1c56, 0);
        page->setInitialButton(isEnabled(OPTION_SEND_ADDRESS) ? 0 : 1);
        break;
    case TYPE_REGISTER_MESSAGE_SERVICE:
        page->setTitleText(0x1c84);
        page->setMessageWindowText(0x1c86);
        page->setButtonText(0, 0x1c87, 0);
        page->setButtonText(1, 0x1c88, 0x1c8a);
        page->setInitialButton(1);
        break;
    case TYPE_MESSAGE_SERVICE:
        page->setTitleText(0x1c84);
        page->setMessageWindowText(0x1cb7);
        page->setButtonText(0, 0x1cb8, 0x1cbb);
        page->setButtonText(1, 0x1cb9, 0x1cbc);
        page->setButtonText(2, 0x1cba, 0);
        page->setInitialButton(2);
        break;
    case TYPE_UPLOAD_DATA:
        page->setTitleText(0x1ce8);
        page->setMessageWindowText(0x1cea);
        page->setButtonText(0, 0x1ceb, 0);
        page->setButtonText(1, 0x1cec, 0x1cee);
        page->setInitialButton(isEnabled(OPTION_UPLOAD_DATA) ? 0 : 1);
        break;
    case TYPE_DISPLAY_MII:
        page->setTitleText(0x1d4c);
        page->setMessageWindowText(0x1d4e);
        page->setButtonText(0, 0x1d4f, 0);
        page->setButtonText(1, 0x1d50, 0x1d53);
        page->setInitialButton(isEnabled(OPTION_DISPLAY_MII) ? 0 : 1);
        break;
    }
    addPageLayer(pageId, animDirection);
    mState = STATE_CHOICE;
}

void MasterOptions::registerMessageService() {
    if (fn_1_1613BC(::System::ptr_Nwc24Manager)) {
        AutoEnding* page = findPage<AutoEnding>(PAGE_LARGE_INFO_BOX_WITH_SPINNER);
        page->resetText();
        page->setTitleText(0x1c84, nullptr);
        page->setMessageWindowText(0x10cd, nullptr);
        addPageLayer(PAGE_LARGE_INFO_BOX_WITH_SPINNER, ANIM_NEXT);
        mState = STATE_REGISTERING;
    } else {
        showError();
    }
}

void MasterOptions::changeMessageService(bool isPublic) {
    if (fn_1_160FDC(::System::ptr_Nwc24Manager, isPublic)) {
        AutoEnding* page = findPage<AutoEnding>(PAGE_LARGE_INFO_BOX_WITH_SPINNER);
        page->resetText();
        page->setTitleText(0x1c84, nullptr);
        page->setMessageWindowText(0x10cd, nullptr);
        addPageLayer(PAGE_LARGE_INFO_BOX_WITH_SPINNER, ANIM_NEXT);
        mState = STATE_CHANGING;
    } else {
        showError();
    }
}

void MasterOptions::showSaved() {
    SectionMgr::sInstance->mRksysRequester->requestSaveLicense();
    MessageBox* page = findPage<MessageBox>(PAGE_OPTIONS_MESSAGEBOX);
    page->reset();
    switch (mType) {
    case TYPE_RUMBLE:
        page->setTitleText(0x1bbc, nullptr);
        switch (mChoice) {
        case 0:
            page->setMessageWindowText(0x1bc0, nullptr);
            break;
        case 1:
            page->setMessageWindowText(0x1bc1, nullptr);
            break;
        }
        break;
    case TYPE_SEND_ADDRESS:
        page->setTitleText(0x1c52, nullptr);
        switch (mChoice) {
        case 0:
            page->setMessageWindowText(0x1c57, nullptr);
            break;
        case 1:
            page->setMessageWindowText(0x1c58, nullptr);
            break;
        }
        break;
    case TYPE_REGISTER_MESSAGE_SERVICE:
        page->setTitleText(0x1c84, nullptr);
        switch (mChoice) {
        case 0:
            page->setMessageWindowText(0x1c89, nullptr);
            break;
        case 1:
            page->setMessageWindowText(0x1cbe, nullptr);
            break;
        }
        break;
    case TYPE_MESSAGE_SERVICE:
        page->setTitleText(0x1c84, nullptr);
        switch (mChoice) {
        case 0:
            page->setMessageWindowText(0x1cbf, nullptr);
            break;
        case 1:
            page->setMessageWindowText(0x1cc0, nullptr);
            break;
        case 2:
            page->setMessageWindowText(0x1cbd, nullptr);
            break;
        }
        break;
    case TYPE_UPLOAD_DATA:
        page->setTitleText(0x1ce8, nullptr);
        switch (mChoice) {
        case 0:
            page->setMessageWindowText(0x1ced, nullptr);
            break;
        case 1:
            page->setMessageWindowText(0x1cef, nullptr);
            break;
        }
        break;
    case TYPE_DISPLAY_MII:
        page->setTitleText(0x1d4c, nullptr);
        switch (mChoice) {
        case 0:
            page->setMessageWindowText(0x1d51, nullptr);
            break;
        case 1:
            page->setMessageWindowText(0x1d52, nullptr);
            break;
        }
        break;
    }
    page->mOnCloseHandler = &mOnClick;
    addPageLayer(PAGE_OPTIONS_MESSAGEBOX, ANIM_NEXT);
    mState = STATE_SAVED;
}

void MasterOptions::showError() {
    MessageBox* page = findPage<MessageBox>(PAGE_OPTIONS_MESSAGEBOX);
    page->reset();
    u32 messageId = 0;
    switch (::System::ptr_Nwc24Manager->getFailure()) {
    case 1:
        messageId = 0x18a6;
        break;
    case 2:
        messageId = 0x18a7;
        break;
    case 3:
        messageId = 0x18a8;
        break;
    case 4:
        messageId = 0x18a9;
        break;
    case 5:
        messageId = 0x18aa;
        break;
    case 6:
        messageId = 0x18ab;
        break;
    case 8:
        messageId = 0x18ad;
        break;
    case 9:
        messageId = 0x815;
        break;
    case Nwc24Manager::FAILURE_SYSTEM_MEMORY:
        SectionMgr::sInstance->mRksysRequester->showMemoryError();
        endStateAnimated(-1, 0.0f);
        return;
    }
    Text::Info info;
    info.mIntToPass[0] = ::System::ptr_Nwc24Manager->getShownErrorCode();
    page->setTitleText(0x1c84, nullptr);
    page->setMessageWindowText(messageId, &info);
    page->mOnCloseHandler = &mOnClick;
    addPageLayer(PAGE_OPTIONS_MESSAGEBOX, ANIM_NEXT);
    mState = STATE_SAVED;
}

void MasterOptions::onClick(Click&) {
    SectionMgr* sectionMgr = SectionMgr::sInstance;
    switch ((s32)sectionMgr->mCurSection->mSectionId) {
    case SECTION_JOIN_MESSAGE_SERVICE:
        sectionMgr->setNextSection(SECTION_CHANNEL_FROM_MENU, ANIM_NEXT);
        break;
    case 0xac:
        sectionMgr->setNextSection((SectionId)0x9e, ANIM_NEXT);
        break;
    default:
        sectionMgr->setNextSection(SECTION_OPTIONS, ANIM_NEXT);
        SinglePlayer_preventActiveSoundStop(Audio::SinglePlayer::sInstance);
        break;
    }
    SectionMgr::sInstance->requestSceneChange(0, 0xff);
}

} // namespace Pages
} // namespace UI
