#include <rk_types.h>
#include <stdio.h>
#include <sound/SinglePlayer.hpp>
#include <system/Friend.hpp>
#include <system/SaveDataManager.hpp>
#include <ui/FriendList.hpp>
#include <ui/Page.hpp>
#include <ui/ctrl/Manipulator.hpp>
#include <ui/ctrl/PushButton.hpp>
#include <ui/ctrl/UIControl.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Menu/LicenseRecords.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/section/Section.hpp>
#include <ui/section/SectionMgr.hpp>
#include <ui/text/Text.hpp>

using nw4r::ut::detail::RuntimeTypeInfo;
using System::Friend;
using System::License;
using System::Rating;
using System::SaveDataManager;
using UI::ControlLoader;
using UI::ControlsManipulatorManager;
using UI::CtrlMenuBackButton;
using UI::FriendList;
using UI::LayoutUIControl;
using UI::Page;
using UI::PageId;
using UI::PushButton;
using UI::SectionMgr;
using UI::Pages::LicenseRecords;
using UI::Pages::Menu;

namespace UI {
namespace Pages {
NW4R_UT_RTTI_DEF_DERIVED(LicenseRecords, Menu);
} // namespace Pages
} // namespace UI

// Temporary layout view until SaveDataManager.hpp (held in switch_and_held) inlines these License getters.
struct LicenseStatsLayout {
    const License::Cup* getCup(s32 engineClass, s32 cup) const {
        const License::Cup* row = cups[engineClass];
        return row + cup;
    }

    u8 _0000[0x20];
    License::Cup cups[4][8];  // 0x0020
    u8 _0e20[0x81f4];
    Rating vr;                // 0x9014
    Rating br;                // 0x901c
    u8 _9024[0x248];
    u32 offlineVsWins;        // 0x926c
    u32 offlineVsLosses;      // 0x9270
    u32 offlineBattleWins;    // 0x9274
    u32 offlineBattleLosses;  // 0x9278
    u32 wifiVsWins;           // 0x927c
    u32 wifiVsLosses;         // 0x9280
    u32 wifiBattleWins;       // 0x9284
    u32 wifiBattleLosses;     // 0x9288
    u32 ghostRaceWins;        // 0x928c
    u32 ghostRaceLosses;      // 0x9290
    u32 raceCount;            // 0x9294
    u32 battleCount;          // 0x9298
    u32 wheelRaceCount;       // 0x929c
    u32 wheelBattleCount;     // 0x92a0
    u32 sentChallengeCount;   // 0x92a4
    u32 receivedChallengeCount; // 0x92a8
    u32 deliveredHitCount;    // 0x92ac
    u32 receivedHitCount;     // 0x92b0
    u32 trickCount;           // 0x92b4
    u32 firstPlaceCount;      // 0x92b8
    f32 distance;             // 0x92bc
    f32 firstPlaceDistance;   // 0x92c0
    f32 vsDistance;           // 0x92c4
    u16 competitionCount;     // 0x92c8
};

extern "C" {
void __dt__Q22UI4PageFv(Page*, s32);

bool FriendList_isFriendStatusLessThan25(FriendList*, s32);
void MenuPage_requestChangeSection(Menu*, s32, PushButton*);
void SinglePlayer_preventActiveSoundStop(Audio::SinglePlayer*);
bool isMii(s32 character);
s32 fn_1_3233C0(s32 character, bool);
s32 fn_1_32312C(s32 vehicle);
s32 getTrackBmgId(s32 course);
s32 getArenaBmgId(s32 arena);

// Base virtuals referenced by manual vtable below.
void getTypeName__Q22UI4PageCFv();
void getNextPage__Q32UI5Pages4MenuCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void onDeactivate__Q22UI4PageFv();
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

template <class T>
static inline T min(T a, T b) {
    return a < b ? a : b;
}

static inline u32 limit(u32 value) {
    return value < 99999 ? value : 99999;
}

static inline Page* getPage(s32 id) {
    return SectionMgr::sInstance->mCurSection->mPages[id];
}

extern "C" {
void fn_1_34F238(LicenseRecords* self, s32 row, LayoutUIControl* control);
void fn_1_34F580(LicenseRecords* self, s32 row, LayoutUIControl* control);
void fn_1_34F6BC(LicenseRecords* self, s32 row, LayoutUIControl* control);
void fn_1_34F858(LicenseRecords* self, s32 row, LayoutUIControl* control);
void fn_1_34F970(LicenseRecords* self, s32 row, LayoutUIControl* control);

Page* LicenseRecordsPage_getPageById(s32 id) {
    Menu* page = UI::castPage<Menu>(getPage(id));
    return UI::castPage<LicenseRecords>(page);
}

void RecordsPage_onInit(LicenseRecords* self) {
    switch (self->mPageId) {
    case UI::PAGE_OVERALL_RECORDS:
        self->mInternControlCount = 6;
        break;
    case UI::PAGE_FAVOURITES:
        self->mInternControlCount = 4;
        break;
    case UI::PAGE_FRIEND_RECORDS:
        self->mInternControlCount = 3;
        break;
    case UI::PAGE_WFC_RECORDS:
        self->mInternControlCount = 4;
        break;
    case UI::PAGE_OTHER_RECORDS:
        self->mInternControlCount = 6;
        break;
    }
    self->Menu::onInit();
    self->setTransitionSound(0, 6);
}

PushButton* LicenseRecordsPage_createExternalControl(LicenseRecords* self) {
    PushButton* button = new PushButton();
    self->addControl(self->mControlCount++, button, 0);
    button->load("button", "NextRecordButton", "Next", self->mActivePlayerBitfield, false, false);
    if (self->mPageId == UI::PAGE_OTHER_RECORDS) {
        button->setMessage(0x857, 0);
    }
    return button;
}

LayoutUIControl* LicenseRecordsPage_createControl(LicenseRecords* self, s32 row) {
    LayoutUIControl* control = new LayoutUIControl;
    self->addControl(self->mControlCount++, control, 0);
    char name[16];
    snprintf(name, sizeof(name), "Record_%d", row);
    ControlLoader loader(control);
    loader.load("control", "Record", name, 0);
    switch (self->mPageId) {
    case UI::PAGE_OVERALL_RECORDS:
        fn_1_34F238(self, row, control);
        break;
    case UI::PAGE_FAVOURITES:
        fn_1_34F580(self, row, control);
        break;
    case UI::PAGE_FRIEND_RECORDS:
        fn_1_34F6BC(self, row, control);
        break;
    case UI::PAGE_WFC_RECORDS:
        fn_1_34F858(self, row, control);
        break;
    case UI::PAGE_OTHER_RECORDS:
        fn_1_34F970(self, row, control);
        break;
    }
    return control;
}

void LicenseRecordsPage_onActivate(LicenseRecords* self) {
    switch (self->mPageId) {
    case UI::PAGE_OVERALL_RECORDS:
        self->mTitleBmg = 0x2008;
        break;
    case UI::PAGE_FAVOURITES:
        self->mTitleBmg = 0x2009;
        break;
    case UI::PAGE_FRIEND_RECORDS:
        self->mTitleBmg = 0x200a;
        break;
    case UI::PAGE_WFC_RECORDS:
        self->mTitleBmg = 0x200b;
        break;
    case UI::PAGE_OTHER_RECORDS:
        self->mTitleBmg = 0x200c;
        break;
    }
    self->Menu::onActivate();
}

void LicenseRecordsPage_afterControlUpdate() {
}
}

namespace UI {
namespace Pages {

void LicenseRecords::onButtonClick(PushButton& button, u32) {
    if (button.mButtonId == -100) {
        if (mPageId == PAGE_OVERALL_RECORDS) {
            loadPrevPageById(PAGE_LICENSE_SETTINGS, button);
        } else {
            loadPrevPageWithDelay(0.0f);
        }
        return;
    }
    switch (mPageId) {
    case PAGE_OVERALL_RECORDS:
        loadNextPageById(PAGE_FAVOURITES, button);
        break;
    case PAGE_FAVOURITES:
        loadNextPageById(PAGE_FRIEND_RECORDS, button);
        break;
    case PAGE_FRIEND_RECORDS:
        loadNextPageById(PAGE_WFC_RECORDS, button);
        break;
    case PAGE_WFC_RECORDS:
        loadNextPageById(PAGE_OTHER_RECORDS, button);
        break;
    case PAGE_OTHER_RECORDS:
        MenuPage_requestChangeSection(this, 0x47, &button);
        SinglePlayer_preventActiveSoundStop(Audio::SinglePlayer::sInstance);
        break;
    }
}

} // namespace Pages
} // namespace UI

extern "C" void LicenseRecordsPage_onExternalButtonSelect() {
}

namespace UI {
namespace Pages {

void LicenseRecords::onButtonDeselect(PushButton&, u32) {
}

void LicenseRecords::onBackPress(u32) {
    if (mPageId == PAGE_OVERALL_RECORDS) {
        loadPrevPageWithDelayById(PAGE_LICENSE_SETTINGS, 0.0f);
    } else {
        loadPrevPageWithDelay(0.0f);
    }
}

} // namespace Pages
} // namespace UI

extern "C" {

void fn_1_34F238(LicenseRecords* self, s32 row, LayoutUIControl* control) {
    UI::Text::Info info;
    License* license = SaveDataManager::spInstance->getCurrentLicense();
    const LicenseStatsLayout* stats = reinterpret_cast<const LicenseStatsLayout*>(license);
    switch (row) {
    case 0: {
        s32 sum = 0;
        s32 completed = 0;
        s32 rank = 7;
        for (s32 engineClass = 0; engineClass < 4; engineClass++) {
            for (s32 cup = 0; cup < 8; cup++) {
                if (stats->getCup(engineClass, cup)->mTime.isValid()) {
                    completed++;
                    sum += 8 - stats->getCup(engineClass, cup)->mRank;
                }
            }
        }
        if (completed != 0) {
            rank = 8 - sum / completed;
        }
        if (rank >= 3) {
            info.mBmgToPass[0] = rank + 0xd2d;
        } else {
            s32 worst = 0;
            for (s32 engineClass = 0; engineClass < 4; engineClass++) {
                for (s32 cup = 0; cup < 8; cup++) {
                    if (!stats->getCup(engineClass, cup)->mTime.isValid()) {
                        worst = 7;
                    } else if (stats->getCup(engineClass, cup)->mRank > worst) {
                        worst = stats->getCup(engineClass, cup)->mRank;
                    }
                }
            }
            info.mBmgToPass[0] = (worst > 3 ? 3 : worst) + 0xd2d;
        }
        break;
    }
    case 1:
        info.mIntToPass[0] = static_cast<s32>(min(stats->distance, 1000000000.0f));
        break;
    case 2:
        info.mIntToPass[0] = license->raceCount();
        break;
    case 3:
        info.mIntToPass[0] = license->battleCount();
        break;
    case 4:
        info.mIntToPass[0] = static_cast<s32>(license->getWheelPercentage());
        break;
    case 5:
        info.mIntToPass[0] = limit(stats->trickCount);
        break;
    }
    control->setTextBoxMessage("menu_text", row + 0x2012, 0);
    control->setTextBoxMessage("score", row + 0x2044, &info);
}

void fn_1_34F580(LicenseRecords* self, s32 row, LayoutUIControl* control) {
    UI::Text::Info info;
    License* license = SaveDataManager::spInstance->getCurrentLicense();
    switch (row) {
    case 0:
        if (isMii(license->getFavoriteCharacter())) {
            info.mBmgToPass[0] = 0x2340;
        } else {
            info.mBmgToPass[0] = fn_1_3233C0(license->getFavoriteCharacter(), true);
        }
        break;
    case 1:
        info.mBmgToPass[0] = fn_1_32312C(license->getFavoriteVehicle());
        break;
    case 2:
        info.mBmgToPass[0] = getTrackBmgId(license->getFavoriteCourse());
        break;
    case 3:
        info.mBmgToPass[0] = getArenaBmgId(license->getFavoriteArena());
        break;
    }
    control->setTextBoxMessage("menu_text", row + 0x2018, 0);
    control->setTextBoxMessage("score", row + 0x204a, &info);
}

void fn_1_34F6BC(LicenseRecords* self, s32 row, LayoutUIControl* control) {
    UI::Text::Info info;
    License* license = SaveDataManager::spInstance->getCurrentLicense();
    const LicenseStatsLayout* stats = reinterpret_cast<const LicenseStatsLayout*>(license);
    switch (row) {
    case 0:
        info.mIntToPass[0] = 0;
        info.mIntToPass[1] = 0;
        SectionMgr::sInstance->mCurSection->createFriendList();
        for (s32 i = 0; i < 30; i++) {
            if (FriendList_isFriendStatusLessThan25(SectionMgr::sInstance->mCurSection->mFriendList, i)) {
                Friend* friendData = SectionMgr::sInstance->mCurSection->mFriendList->getFriend(i);
                info.mIntToPass[0] += friendData->mData.mWins;
                info.mIntToPass[1] += friendData->mData.mLosses;
            }
        }
        break;
    case 1:
        info.mIntToPass[0] = limit(stats->sentChallengeCount);
        break;
    case 2:
        info.mIntToPass[0] = limit(stats->receivedChallengeCount);
        break;
    }
    if (row != 0) {
        row++;
    }
    control->setTextBoxMessage("menu_text", row + 0x201c, 0);
    control->setTextBoxMessage("score", row + 0x204e, &info);
}

void fn_1_34F858(LicenseRecords* self, s32 row, LayoutUIControl* control) {
    UI::Text::Info info;
    License* license = SaveDataManager::spInstance->getCurrentLicense();
    const LicenseStatsLayout* stats = reinterpret_cast<const LicenseStatsLayout*>(license);
    switch (row) {
    case 0:
        info.mIntToPass[0] = stats->vr.getPoints();
        break;
    case 1:
        info.mIntToPass[0] = stats->wifiVsWins;
        info.mIntToPass[1] = stats->wifiVsLosses;
        break;
    case 2:
        info.mIntToPass[0] = stats->br.getPoints();
        break;
    case 3:
        info.mIntToPass[0] = stats->wifiBattleWins;
        info.mIntToPass[1] = stats->wifiBattleLosses;
        break;
    }
    control->setTextBoxMessage("menu_text", row + 0x2020, 0);
    control->setTextBoxMessage("score", row + 0x2052, &info);
}

void fn_1_34F970(LicenseRecords* self, s32 row, LayoutUIControl* control) {
    UI::Text::Info info;
    License* license = SaveDataManager::spInstance->getCurrentLicense();
    const LicenseStatsLayout* stats = reinterpret_cast<const LicenseStatsLayout*>(license);
    switch (row) {
    case 0:
        info.mIntToPass[0] = limit(stats->firstPlaceCount);
        break;
    case 1:
        info.mIntToPass[0] = static_cast<s32>(license->getFirstPlacePercentage());
        break;
    case 2:
        info.mIntToPass[0] = limit(stats->deliveredHitCount);
        break;
    case 3:
        info.mIntToPass[0] = limit(stats->receivedHitCount);
        break;
    case 4:
        info.mIntToPass[0] = license->ghostRaceWins();
        info.mIntToPass[1] = stats->ghostRaceLosses;
        break;
    case 5:
        info.mIntToPass[0] = min<u16>(stats->competitionCount, 0xffff);
        break;
    }
    control->setTextBoxMessage("menu_text", row + 0x2024, 0);
    control->setTextBoxMessage("score", row + 0x2056, &info);
}

s32 LicenseRecordsPage_getPlayerBitfield(LicenseRecords* self) {
    return self->mPlayerBitfield;
}

s32 LicenseRecordsPage_getActivePlayerBitfield(LicenseRecords* self) {
    return self->mActivePlayerBitfield;
}

void LicenseRecordsPage_setButtonHandlers(LicenseRecords* self, PushButton* button) {
    button->setOnClickHandler(self->mOnButtonClickHandler, false);
    button->setOnSelectHandler(self->mOnButtonSelectHandler);
    button->setOnDeselectHandler(self->mOnButtonDeselectHandler);
}

ControlsManipulatorManager* LicenseRecordsPage_getManipulatorManager(LicenseRecords* self) {
    return &self->mControlsManipulatorManager;
}

LicenseRecords* LicenseRecordsPage_destroy(LicenseRecords* self, s32 type) {
    if (self != 0) {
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

const RuntimeTypeInfo* LicenseRecordsPage_GetRuntimeTypeInfo() {
    return &LicenseRecords::typeInfo;
}

void* __vt__Q32UI5Pages14LicenseRecords[] = {
    0, 0, (void*)LicenseRecordsPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)RecordsPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)LicenseRecordsPage_onActivate, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)LicenseRecordsPage_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)LicenseRecordsPage_GetRuntimeTypeInfo, (void*)LicenseRecordsPage_onExternalButtonSelect, (void*)LicenseRecordsPage_getActivePlayerBitfield, (void*)LicenseRecordsPage_getPlayerBitfield,
    (void*)LicenseRecordsPage_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)LicenseRecordsPage_createExternalControl, (void*)LicenseRecordsPage_createControl, (void*)LicenseRecordsPage_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
