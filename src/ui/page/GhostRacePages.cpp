// The pages of the race against a ghost from the Mario Kart Channel: the explanation (page 0x9f), the page that fetches
// the ghost and prepares the race (0xa0) and the page that shows the ghost (0xa1).
// Class layouts adapted from Pulsar (MIT, Copyright (c) 2023 MelgMKW), names informed by mkw-sp (MIT, Copyright (c)
// 2021-2023 Pablo Stebler).

#pragma legacy_struct_alignment off
// The original loads each number on its own, instead of all of them through one address.
#pragma merge_float_consts on

#include <rvl/os/os.h>

#include <system/GhostFile.hpp>
#include <system/Nwc24Manager.hpp>
#include <system/RaceConfig.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/Page.hpp>
#include <ui/UITypes.hpp>
#include <ui/ctrl/GhostInfoControl.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/ctrl/MessageWindowControl.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/page/Menu/CharacterSelect.hpp>
#include <ui/page/Menu/DriftSelect.hpp>
#include <ui/page/Menu/KartSelect.hpp>
#include <ui/page/Other/ActionLess.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/text/Text.hpp>
#include <util/Random.hpp>


extern "C" void* __vt__Q26System4Time[];

// The same as System::Time. The real class would put another copy of its virtual table into this file.
struct RaceTime {
    RaceTime() : mTable(__vt__Q26System4Time), mIsValid(false) {
        mMinutes = 0;
        mSeconds = 0;
        mMilliseconds = 0;
    }
    RaceTime(u16 minutes, u8 seconds, u16 milliseconds) : mTable(__vt__Q26System4Time), mIsValid(true) {
        mMinutes = minutes;
        mSeconds = seconds;
        mMilliseconds = milliseconds;
    }
    void operator=(const RaceTime& other) {
        mMinutes = other.mMinutes;
        mSeconds = other.mSeconds;
        mMilliseconds = other.mMilliseconds;
        mIsValid = other.mIsValid;
    }

    const void* mTable; // 0x0
    u16 mMinutes; // 0x4
    u8 mSeconds; // 0x6
    u16 mMilliseconds; // 0x8
    bool mIsValid; // 0xa
}; // 0xc

extern "C" {
bool IsCupUnlocked(s32 cupId, s32 engineClass, bool isMirror, bool isBattle); // is this cup unlocked
bool ServerMgr_getRKG(System::Nwc24Manager*, System::RawGhostFile* ghost, u8 licenseId); // the ghost that waits for this license, if any
bool fn_1_16351C(System::Nwc24Manager*, s32 courseId, const RaceTime* time, System::RawGhostFile* ghost);
RaceTime __ml__Q26System4TimeCFf(const RaceTime* time, f32 factor);
u32 fn_1_1665C8(s32 courseId); // a usual time on this course in milliseconds
s32 getCupForCourseId(s32 courseId);
void loadMii__Q22UI8MiiGroupFlPC12RFLStoreData(UI::MiiGroup*, s32 idx, const System::RawMii* mii);
void copyMiisToRaceConfig__Q22UI13SectionParamsFv(UI::SectionParams*);
UI::Page* getPageById__Q32UI5Pages15CharacterSelectFQ22UI6PageId(UI::PageId id); // CharacterSelect::getPageById
UI::Page* getPageById__Q32UI5Pages10KartSelectFQ22UI6PageId(UI::PageId id); // KartSelect::getPageById
UI::Page* DriftSelectPage_GetPageById(UI::PageId id); // DriftSelect::getPageById
}

namespace UI {
namespace Pages {

using ::System::GhostFile;
using ::System::Nwc24Manager;
using ::System::RaceConfig;
using ::System::RawGhostFile;
using ::System::SaveDataManager;
typedef ::System::RaceConfig::Settings Settings;
typedef ::System::RaceConfig::Player Player;

class GhostRaceMgr;

// What the function gets: the player who pressed the button, or the message that was closed.
template <class T> struct EventArgument {
    typedef u32 Type;
};
template <> struct EventArgument<GhostRaceMgr> {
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

// Named here, so that the compiler puts the table of the handler of a closed message behind those of the pages.
static_assert(sizeof(PtmfHolderBase_1A<void, Click&>) == 4);

class GhostRaceExplanation : public Page {
public:
    enum {
        BUTTON_NEXT = 2,
        BUTTON_BACK = 3,
    };

    GhostRaceExplanation();
    ~GhostRaceExplanation() override;
    PageId getNextPage() const override;
    void onInit() override;
    void onActivate() override;
    NW4R_UT_RTTI_DECL(GhostRaceExplanation);

    void onButtonClick(PushButton& button, u32 playerId);
    void onBackPress(u32 playerId);

    ButtonHandler<GhostRaceExplanation> mOnButtonClick; // 0x044
    EventHandler<GhostRaceExplanation> mOnBackPress; // 0x058
    ControlsManipulatorManager mManipulatorManager; // 0x06c
    CtrlMenuPageTitleText mTitle; // 0x290
    MessageWindowControl mMessageWindow; // 0x404
    PushButton mNextButton; // 0x578
    CtrlMenuBackButton mBackButton; // 0x7cc
}; // 0xa30
static_assert(sizeof(GhostRaceExplanation) == 0xa30);

class GhostRaceInfo;

class GhostRaceMgr : public Page {
public:
    enum State {
        STATE_DOWNLOADING = 0,
        STATE_SAVING = 1,
        STATE_LOADING = 2,
        STATE_DOWNLOADED = 3,
        STATE_FAILED = 4,
        STATE_ERROR = 5,
        STATE_INFO = 6,
        STATE_MENU = 7,
    };

    GhostRaceMgr();
    ~GhostRaceMgr() override;
    void onInit() override;
    void onActivate() override;
    void beforeEntranceAnimations() override;
    void beforeExitAnimations() override;
    void afterControlUpdate() override;
    void onResume() override;
    NW4R_UT_RTTI_DECL(GhostRaceMgr);
    PageId getNextPage() const override { return mNextPage; }

    void downloadGhost();
    void showGhost(u32 animDirection);
    void showError();
    void prepareRace();
    void onErrorClose(Click& page);

    EventHandler<GhostRaceMgr> mOnErrorClose; // 0x0044
    ManipulatorManager mManipulatorManager; // 0x0058
    State mState; // 0x0068
    bool mHasGhost; // 0x006c
    u8 unk_0x006d[3];
    RawGhostFile mGhost; // 0x0070
    PageId mNextPage; // 0x2870
}; // 0x2874
static_assert(sizeof(GhostRaceMgr) == 0x2874);

class GhostRaceInfo : public Page {
public:
    enum {
        BUTTON_RACE = 2,
        BUTTON_BACK = 3,
    };
    enum Choice {
        CHOICE_RACE = 0,
        CHOICE_BACK = 1,
    };
    static const PageId id = PAGE_GHOST_RACE_INFO;

    GhostRaceInfo();
    ~GhostRaceInfo() override;
    void onInit() override;
    void onActivate() override;
    NW4R_UT_RTTI_DECL(GhostRaceInfo);

    void updateInfo(const RawGhostFile& ghost);
    void onButtonClick(PushButton& button, u32 playerId);
    void onBackPress(u32 playerId);

    ButtonHandler<GhostRaceInfo> mOnButtonClick; // 0x044
    EventHandler<GhostRaceInfo> mOnBackPress; // 0x058
    ControlsManipulatorManager mManipulatorManager; // 0x06c
    CtrlMenuPageTitleText mTitle; // 0x290
    GhostInfoControl mGhostInfo; // 0x404
    PushButton mRaceButton; // 0x650
    CtrlMenuBackButton mBackButton; // 0x8a4
    Choice mChoice; // 0xb08
}; // 0xb0c
static_assert(sizeof(GhostRaceInfo) == 0xb0c);

// How often the player beat the ghost, a part of the save file.
struct GhostRaceRecord {
    u8 unk_0x0000[0x928c];
    s32 mWins; // 0x928c
    s32 mLosses; // 0x9290
};

static inline const GhostRaceRecord* getRecord() {
    return reinterpret_cast<const GhostRaceRecord*>(SaveDataManager::spInstance->getCurrentLicense());
}

static inline Section* getSection() {
    return SectionMgr::sInstance->mCurSection;
}

static inline void changeSection(SectionId sectionId, s32 delay) {
    SectionMgr::sInstance->setNextSection(sectionId, ANIM_NEXT);
    SectionMgr::sInstance->requestSceneChange(delay, 0xff);
}

// The page, if it is of this class.
template <typename T> static inline T* findPage(PageId id) {
    return castPage<T>(getSection()->mPages[id]);
}

NW4R_UT_RTTI_DEF_DERIVED(GhostRaceExplanation, Page);
NW4R_UT_RTTI_DEF_DERIVED(GhostRaceMgr, Page);
NW4R_UT_RTTI_DEF_DERIVED(GhostRaceInfo, Page);

GhostRaceExplanation::GhostRaceExplanation()
    : mOnButtonClick(this, &GhostRaceExplanation::onButtonClick),
      mOnBackPress(this, &GhostRaceExplanation::onBackPress) {}

GhostRaceExplanation::~GhostRaceExplanation() {}

void GhostRaceExplanation::onInit() {
    mManipulatorManager.init(1, false);
    setManipulatorManager(&mManipulatorManager);
    mManipulatorManager.setDistanceFunc(1);
    mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPress, false, false);
    initControlGroup(4);
    addControl(0, &mTitle, 0);
    mTitle.load(0);
    addControl(1, &mMessageWindow, 0);
    mMessageWindow.load("message_window", "MessageWindow", "MessageWindow");
    addControl(2, &mNextButton, 0);
    mNextButton.load("button", "GhostBattleExplanationButton", "Next", 1, false, false);
    mNextButton.mButtonId = BUTTON_NEXT;
    mNextButton.setOnClickHandler(mOnButtonClick, false);
    addControl(3, &mBackButton, 0);
    mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    mBackButton.mButtonId = BUTTON_BACK;
    mBackButton.setOnClickHandler(mOnButtonClick, false);
    mNextButton.selectInitial(0);
}

void GhostRaceExplanation::onActivate() {
    mNextButton.selectInitial(0);
    mTitle.LayoutUIControl::setMessage(0xfa3, nullptr);
    s32 wins = getRecord()->mWins;
    u32 bmgId;
    if ((u32)wins <= 1) {
        bmgId = 0x1397;
    } else {
        switch (wins) {
        case 0 ... 10:
            bmgId = 0x1399;
            break;
        case 11 ... 20:
            bmgId = 0x139a;
            break;
        case 21 ... 50:
            bmgId = 0x139b;
            break;
        case 51 ... 100:
            bmgId = 0x139c;
            break;
        case 101 ... 200:
            bmgId = 0x139d;
            break;
        case 201 ... 500:
            bmgId = 0x139e;
            break;
        case 501 ... 1000:
            bmgId = 0x139f;
            break;
        default:
            bmgId = 0x13a0;
            break;
        }
    }
    Text::Info info;
    info.mIntToPass[0] = wins;
    info.mIntToPass[1] = getRecord()->mLosses;
    mMessageWindow.setMessage(bmgId, &info);
}

PageId GhostRaceExplanation::getNextPage() const {
    if (mAnimDirection == ANIM_NEXT) {
        switch (getSection()->mSectionId) {
        case SECTION_GHOST_RACE_WITH_DATA:
            return PAGE_GHOST_RACE_MGR;
        case SECTION_GHOST_RACE_WITHOUT_DATA:
            return PAGE_WFC_CONNECT;
        default:
            return PAGE_NONE;
        }
    }
    return PAGE_NONE;
}

void GhostRaceExplanation::onButtonClick(PushButton& button, u32 playerId) {
    switch (button.mButtonId) {
    case BUTTON_NEXT:
        endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
        break;
    case BUTTON_BACK:
        changeSectionBySceneChange(SECTION_CHANNEL_FROM_DOWNLOADS, ANIM_BACK, button.getAnimationFrameSize());
        getSection()->scheduleDisconnection();
        break;
    }
}

void GhostRaceExplanation::onBackPress(u32 playerId) {
    changeSectionBySceneChange(SECTION_CHANNEL_FROM_DOWNLOADS, ANIM_BACK, 0.0f);
    getSection()->scheduleDisconnection();
}

GhostRaceMgr::GhostRaceMgr() : mOnErrorClose(this, &GhostRaceMgr::onErrorClose) {
    mGhost.reset();
}

GhostRaceMgr::~GhostRaceMgr() {}

void GhostRaceMgr::onInit() {
    mManipulatorManager.init(0, false);
    setManipulatorManager(&mManipulatorManager);
    initControlGroup(0);
    SectionMgr::sInstance->mRksysRequester->requestGetDLdGhost(GROUP_GHOST_RACE, 0, (CourseId)-1, false);
    SectionMgr::sInstance->mRksysRequester->handleAllRequests();
    if (SaveDataManager::spInstance->hasRawGhostFile()) {
        mGhost = *SaveDataManager::spInstance->getRawGhostFile();
        mHasGhost = true;
    } else {
        mHasGhost = false;
    }
    setTransitionSound(0, 0);
}

void GhostRaceMgr::onActivate() {
    mNextPage = PAGE_NONE;
    if (mHasGhost) {
        showGhost(ANIM_NEXT);
    } else {
        downloadGhost();
    }
}

void GhostRaceMgr::beforeEntranceAnimations() {
    endState();
}

void GhostRaceMgr::beforeExitAnimations() {
    endExitState();
}

void GhostRaceMgr::afterControlUpdate() {
    if (mCurrentState != ::UI::STATE_ACTIVE) {
        return;
    }
    switch (mState) {
    case STATE_DOWNLOADING:
        if (::System::ptr_Nwc24Manager->getJobState() == Nwc24Manager::JOB_STATE_RUNNING) {
            break;
        }
        switch (::System::ptr_Nwc24Manager->getJobResult()) {
        case Nwc24Manager::JOB_RESULT_SUCCESS: {
            GhostFile ghost(mGhost);
            SectionMgr::sInstance->mRksysRequester->requestSaveGhost(GROUP_GHOST_RACE, 0, &ghost);
            mState = STATE_SAVING;
            break;
        }
        case 3:
        case 4:
        case 5:
            findPage<AutoEnding>(PAGE_AUTO_ENDING2)->requestEnd();
            mState = STATE_FAILED;
            break;
        }
        break;
    case STATE_SAVING:
        if (!SectionMgr::sInstance->mRksysRequester->checkRequests()) {
            SectionMgr::sInstance->mRksysRequester->requestGetDLdGhost(GROUP_GHOST_RACE, 0, (CourseId)-1, true);
            mState = STATE_LOADING;
        }
        break;
    case STATE_LOADING:
        if (!SectionMgr::sInstance->mRksysRequester->checkRequests()) {
            mHasGhost = true;
            castPage<AutoEnding>(getSection()->mPages[PAGE_AUTO_ENDING2])->requestEnd();
            mState = STATE_DOWNLOADED;
        }
        break;
    }
}

void GhostRaceMgr::onResume() {
    switch (mState) {
    case STATE_DOWNLOADED:
        showGhost(ANIM_NEXT);
        playSound(80, -1);
        break;
    case STATE_FAILED:
        showError();
        break;
    case STATE_ERROR:
        mNextPage = PAGE_NONE;
        endStateAnimated(ANIM_NEXT, 0.0f);
        break;
    case STATE_INFO: {
        GhostRaceInfo* page = castPage<GhostRaceInfo>(getSection()->mPages[PAGE_GHOST_RACE_INFO]);
        switch (page->mChoice) {
        case GhostRaceInfo::CHOICE_RACE:
            prepareRace();
            break;
        case GhostRaceInfo::CHOICE_BACK:
            switch (SectionMgr::sInstance->getSectionId()) {
            case SECTION_GHOST_RACE_WITH_DATA:
            case SECTION_GHOST_RACE_WITHOUT_DATA:
                mNextPage = PAGE_GHOST_RACE_EXPLANATION;
                break;
            case SECTION_GHOST_RACE_NEXT_RACE:
                mNextPage = PAGE_NONE;
                break;
            }
            endStateAnimated(ANIM_BACK, 0.0f);
            break;
        }
        break;
    }
    case STATE_MENU:
        if (SectionMgr::sInstance->mFadeSceneAction == 0) {
            GhostRaceInfo* page = castPage<GhostRaceInfo>(getSection()->mPages[PAGE_GHOST_RACE_INFO]);
            page->updateInfo(mGhost);
            addPageLayer(PAGE_GHOST_RACE_INFO, ANIM_BACK);
            mState = STATE_INFO;
        }
        break;
    }
}

#pragma push
#pragma merge_float_consts off
void GhostRaceMgr::downloadGhost() {
    RawGhostFile sentGhost;
    s32 courses[66];
    OSCalendarTime date;
    ::Util::Random random;
    s32 selectedCourse;
    s32 courseCount = 0;
    s32* nextCourse = courses;
    for (s32 course = 0; course < 32; ++course) {
        s32 cup = getCupForCourseId(course);
        bool isPossible = false;
        if (IsCupUnlocked(cup, 0, false, false) || IsCupUnlocked(cup, 1, false, false) ||
            IsCupUnlocked(cup, 2, false, false) || IsCupUnlocked(cup, 2, true, false)) {
            isPossible = true;
        }
        // not the same course again
        if (course == RaceConfig::spInstance->mRaceScenario.mSettings.mCourseId) {
            isPossible = false;
        }
        if (isPossible) {
            *nextCourse++ = course;
            ++courseCount;
        }
    }

    // Courses with a record of the player and the course of the day are more likely.
    s32 possibleCount = courseCount;
    sentGhost.reset();
    s32 courseOfDay;
    if (ServerMgr_getRKG(::System::ptr_Nwc24Manager, &sentGhost, SaveDataManager::spInstance->getCurrentLicenseId())) {
        GhostFile ghost(sentGhost);
        courseOfDay = ghost.mCourseId;
    } else {
        OSTicksToCalendarTime(OSGetTime(), &date);
        courseOfDay = courses[(date.yday + date.year * 365) % courseCount];
    }
    for (s32 i = 0; i < possibleCount; ++i) {
        s32 course = courses[i];
        s32 weight = 1;
        if (SaveDataManager::spInstance->getCurrentLicense()
                ->getCourseLeaderboardEntry(0, (::System::CourseId)course)
                ->mTime.mIsValid) {
            weight = 2;
        }
        if (course == courseOfDay) {
            weight *= 2;
        }
        for (s32 j = 1; j < weight; ++j) {
            courses[courseCount] = course;
            ++courseCount;
        }
    }

    selectedCourse = courses[random.nextU32(courseCount)];
    const ::System::License::LeaderboardEntry* record =
        SaveDataManager::spInstance->getCurrentLicense()->getCourseLeaderboardEntry(0, (::System::CourseId)selectedCourse);
    RaceTime time;
    if (record->mTime.mIsValid) {
        time = __ml__Q26System4TimeCFf(reinterpret_cast<const RaceTime*>(&record->mTime), 1.02f + random.nextF32(0.05f));
    } else {
        u32 milliseconds = fn_1_1665C8(selectedCourse);
        RaceTime usualTime(milliseconds / 60000, milliseconds / 1000 % 60, milliseconds % 1000);
        const GhostRaceRecord* losses = getRecord();
        const GhostRaceRecord* wins = getRecord();
        s32 difference = losses->mLosses - wins->mWins;
        if (difference < -10) {
            difference = -10;
        } else if (difference > 10) {
            difference = 10;
        }
        time = __ml__Q26System4TimeCFf(&usualTime, (110.0f + difference) / 100.0f);
    }
    if (fn_1_16351C(::System::ptr_Nwc24Manager, selectedCourse, &time, &mGhost)) {
        AutoEnding* page = findPage<AutoEnding>(PAGE_AUTO_ENDING2);
        page->resetText();
        page->setTitleText(0xfa3, nullptr);
        page->setMessageWindowText(0x17de, nullptr);
        addPageLayer(PAGE_AUTO_ENDING2, ANIM_NEXT);
        mState = STATE_DOWNLOADING;
    } else {
        MessageBox* page = findPage<MessageBox>(PAGE_MESSAGEBOX);
        page->reset();
        page->setTitleText(0xfa3, nullptr);
        page->mOnCloseHandler = &mOnErrorClose;
        Text::Info info;
        info.mIntToPass[0] = ::System::ptr_Nwc24Manager->getErrorCode();
        page->setMessageWindowText(0x17e0, &info);
        addPageLayer(PAGE_MESSAGEBOX, ANIM_NEXT);
        mState = STATE_ERROR;
        getSection()->scheduleDisconnection();
    }
}
#pragma pop


void GhostRaceMgr::showGhost(u32 animDirection) {
    GhostRaceInfo* page = dynamicCast<GhostRaceInfo>(getSection()->mPages[PAGE_GHOST_RACE_INFO]);
    page->updateInfo(mGhost);
    addPageLayer(PAGE_GHOST_RACE_INFO, animDirection);
    mState = STATE_INFO;
}

void GhostRaceMgr::showError() {
    MessageBox* page = findPage<MessageBox>(PAGE_MESSAGEBOX);
    page->reset();
    page->setTitleText(0xfa3, nullptr);
    page->mOnCloseHandler = &mOnErrorClose;
    Text::Info info;
    info.mIntToPass[0] = ::System::ptr_Nwc24Manager->getErrorCode();
    page->setMessageWindowText(0x17e0, &info);
    addPageLayer(PAGE_MESSAGEBOX, ANIM_NEXT);
    mState = STATE_ERROR;
    getSection()->scheduleDisconnection();
}

void GhostRaceMgr::prepareRace() {
    CharacterSelect* characterPage = static_cast<CharacterSelect*>(getPageById__Q32UI5Pages15CharacterSelectFQ22UI6PageId(PAGE_CHARACTER_SELECT));
    characterPage->mTimer = nullptr;
    characterPage->mCtrlMenuCharSelect.mTimer = nullptr;
    static_cast<KartSelect*>(getPageById__Q32UI5Pages10KartSelectFQ22UI6PageId(PAGE_KART_SELECT))->mTimer = nullptr;
    DriftSelect* driftPage = static_cast<DriftSelect*>(DriftSelectPage_GetPageById(PAGE_DRIFT_SELECT));
    driftPage->mTimer = nullptr;
    switch (SectionMgr::sInstance->getSectionId()) {
    case SECTION_GHOST_RACE_WITHOUT_DATA:
    case SECTION_GHOST_RACE_NEXT_RACE:
        driftPage->mSectionId = SECTION_GHOST_RACE_2;
        break;
    case SECTION_GHOST_RACE_WITH_DATA:
        driftPage->mSectionId = SECTION_GHOST_RACE_1;
        break;
    }

    GhostFile ghost(mGhost);
    RaceConfig::spInstance->clear();
    RaceConfig::spInstance->mMenuScenario.mSettings.mEngineClass = 2;
    (u32&)RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &= ~Settings::MODE_FLAG_MIRROR;
    (u32&)RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &= ~Settings::MODE_FLAG_TEAMS;
    RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode = Settings::GAMEMODE_GHOST_RACE;
    RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode = Settings::CAMERA_MODE_GAMEPLAY_NO_INTRO;
    RaceConfig::spInstance->mMenuScenario.mPlayers[1].mPlayerType = Player::TYPE_GHOST;
    RaceConfig::spInstance->setGhost(&mGhost);
    loadMii__Q22UI8MiiGroupFlPC12RFLStoreData(&SectionMgr::sInstance->mSectionParams->mPlayerMiis, 1, &ghost.mMii);
    for (u8 i = 2; i < 12; ++i) {
        RaceConfig::spInstance->mMenuScenario.mPlayers[i].mPlayerType = Player::TYPE_NONE;
    }
    RaceConfig::spInstance->mMenuScenario.mSettings.mCourseId = (::System::CourseId)ghost.mCourseId;
    copyMiisToRaceConfig__Q22UI13SectionParamsFv(SectionMgr::sInstance->mSectionParams);
    addPageLayer(PAGE_CHARACTER_SELECT, ANIM_NEXT);
    mState = STATE_MENU;
}

void GhostRaceMgr::onErrorClose(Click& page) {
    changeSection(SECTION_CHANNEL_FROM_DOWNLOADS, 0);
}

GhostRaceInfo::GhostRaceInfo()
    : mOnButtonClick(this, &GhostRaceInfo::onButtonClick), mOnBackPress(this, &GhostRaceInfo::onBackPress) {}

GhostRaceInfo::~GhostRaceInfo() {}

void GhostRaceInfo::onInit() {
    mManipulatorManager.init(1, false);
    setManipulatorManager(&mManipulatorManager);
    mManipulatorManager.setGlobalHandler(BACK_PRESS, mOnBackPress, false, false);
    initControlGroup(4);
    addControl(0, &mTitle, 0);
    mTitle.load(0);
    mTitle.setMessage(0xfa3, nullptr);
    addControl(1, &mGhostInfo, 0);
    mGhostInfo.load("GhostBattleInfo");
    addControl(2, &mRaceButton, 0);
    mRaceButton.load("button", "DisplayGhostBattle", "ButtonRun", 1, false, false);
    mRaceButton.mButtonId = BUTTON_RACE;
    mRaceButton.setOnClickHandler(mOnButtonClick, false);
    addControl(3, &mBackButton, 0);
    mBackButton.load("button", "Back", "ButtonBack", 1, false, true);
    mBackButton.mButtonId = BUTTON_BACK;
    mBackButton.setOnClickHandler(mOnButtonClick, false);
    mRaceButton.selectInitial(0);
}

void GhostRaceInfo::onActivate() {
    mChoice = CHOICE_RACE;
}

void GhostRaceInfo::updateInfo(const RawGhostFile& ghost) {
    mGhostInfo.updateInfo(GhostFile(ghost), false);
}

void GhostRaceInfo::onButtonClick(PushButton& button, u32 playerId) {
    switch (button.mButtonId) {
    case BUTTON_RACE:
        mChoice = CHOICE_RACE;
        endStateAnimated(ANIM_NEXT, button.getAnimationFrameSize());
        break;
    case BUTTON_BACK:
        mChoice = CHOICE_BACK;
        switch (SectionMgr::sInstance->mCurSection->mSectionId) {
        case SECTION_GHOST_RACE_NEXT_RACE: {
            SectionMgr::sInstance->setNextSection(SECTION_CHANNEL_FROM_DOWNLOADS, ANIM_NEXT);
            SectionMgr* sectionMgr = SectionMgr::sInstance;
            sectionMgr->requestSceneChange(button.getAnimationFrameSize(), 0xff);
            getSection()->scheduleDisconnection();
            break;
        }
        case 0xa3: {
            SectionMgr::sInstance->setNextSection((SectionId)0xa0, ANIM_NEXT);
            SectionMgr* sectionMgr = SectionMgr::sInstance;
            sectionMgr->requestSceneChange(button.getAnimationFrameSize(), 0xff);
            break;
        }
        }
        endStateAnimated(ANIM_BACK, button.getAnimationFrameSize());
        break;
    }
}

void GhostRaceInfo::onBackPress(u32 playerId) {
    mChoice = CHOICE_BACK;
    switch (SectionMgr::sInstance->mCurSection->mSectionId) {
    case SECTION_GHOST_RACE_NEXT_RACE:
        changeSection(SECTION_CHANNEL_FROM_DOWNLOADS, 0);
        getSection()->scheduleDisconnection();
        break;
    case 0xa3:
        changeSection((SectionId)0xa0, 0);
        break;
    }
    endStateAnimated(ANIM_BACK, 0.0f);
}

// Nothing reads these. The original has them from the inline product of System::Time and a number: minutes and seconds
// per millisecond.
extern const f32 sTimeFactors[];
const f32 sTimeFactors[] = {1.0f / 60000.0f, 0.001f};

} // namespace Pages
} // namespace UI
