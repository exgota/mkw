#include <sound/SinglePlayer.hpp>
#include <system/RaceConfig.hpp>
#include <ui/ctrl/Menu/CtrlMenuMovie.hpp>
#include <ui/ctrl/Menu/CtrlMenuText.hpp>
#include <ui/page/Menu/SinglePlayer.hpp>
#include <ui/page/Other/BackModel.hpp>
#include <ui/page/Other/Message.hpp>
#include <ui/section/SectionMgr.hpp>

namespace UI {
namespace Pages {

NW4R_UT_RTTI_DEF_DERIVED(SinglePlayer, Menu);

} // namespace Pages
} // namespace UI

extern "C" {
void Menu_loadMovies(UI::Pages::Menu*, const char**, s32);
void Menu_unloadMovies(UI::Pages::Menu*);
void __dt__Q22UI26ControlsManipulatorManagerFv(void*, s32);
void __dt__Q22UI10PushButtonFv(void*, s32);
void __dt__Q22UI4PageFv(void*, s32);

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

static const char sButtonGP[] __attribute__((aligned(4))) = "ButtonGP";
static const char sButtonTA[] __attribute__((aligned(4))) = "ButtonTA";
static const char sButtonVS[] __attribute__((aligned(4))) = "ButtonVS";
static const char sButtonBT[] __attribute__((aligned(4))) = "ButtonBT";
static const char sButtonMR[] __attribute__((aligned(4))) = "ButtonMR";

const char* lbl_1_data_27318[] = {
    sButtonGP,
    sButtonTA,
    sButtonVS,
    sButtonBT,
    sButtonMR,
    0,
};
}

static const u32 sMsgIds[5] = {
    0x0BEA, 0x0BEB, 0x0BEC, 0x0BEE, 0x0BF0,
};

extern "C" {

// SinglePlayer_getPageById
UI::Pages::SinglePlayer* SinglePlayer_getPageById(UI::PageId pageId) {
    UI::Pages::Menu* p = UI::castPage<UI::Pages::Menu>(
        UI::SectionMgr::sInstance->mCurSection->mPages[pageId]);
    return UI::castPage<UI::Pages::SinglePlayer>(p);
}

// SingleMenuPage_onInit
void SingleMenuPage_onInit(UI::Pages::SinglePlayer* self) {
    self->mHasBackButton = true;
    self->UI::Pages::Menu::onInit();
    UI::SectionMgr::sInstance->mCurSection->createMoviePlayer();
    static_cast<UI::ControlsManipulatorManager&>(self->getManipulatorManager()).setDistanceFunc(1);
    UI::SectionId state = UI::SectionMgr::sInstance->mCurSection->mSectionId;
    if (state == UI::SECTION_SINGLE_P_TT_CHANGE_CHARA) goto Lsel;
    if (state != UI::SECTION_SINGLE_P_TT_CHANGE_COURSE) return;
Lsel:
    self->selectButton(*self->mExternControls[1]);
}

// SinglePlayer_getManipulatorManager
UI::ManipulatorManager* SinglePlayer_getManipulatorManager(UI::Pages::SinglePlayer* self) {
    return &self->mControlsManipulatorManager;
}

// SinglePlayer_createExternalControl
UI::PushButton* SinglePlayer_createExternalControl(UI::Pages::SinglePlayer* self, s32 id) {
    UI::CtrlMenuSingleTopMovieButton* btn = new UI::CtrlMenuSingleTopMovieButton;
    self->addControl(self->mControlCount++, btn, 0);
    btn->load("button", "SingleTop", lbl_1_data_27318[id], self->mActivePlayerBitfield, false, false);
    btn->cropMovie("black_base", 0.2f * (f32)id, 0.2f * (f32)(id + 1), 0.0f, 1.0f);
    return btn;
}

// SinglePlayer_createControl
UI::UIControl* SinglePlayer_createControl() {
    return nullptr;
}

// SingleMenuPage_onActivate
void SingleMenuPage_onActivate(UI::Pages::SinglePlayer* self) {
    UI::SectionMgr::sInstance->mSectionParams->mKartsDisplayType = 2;
    self->UI::Pages::Menu::onActivate();
    const char* names[1] = { "thp/button/single_top.thp" };
    Menu_loadMovies(self, names, 1);
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
        static_cast<System::RaceConfig::Settings::ModeFlags>(
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
            ~System::RaceConfig::Settings::MODE_FLAG_TEAMS);
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
        static_cast<System::RaceConfig::Settings::ModeFlags>(
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
            ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
    for (u8 i = 0; i < 12; i++) {
        System::RaceConfig::spInstance->mMenuScenario.mPlayers[i].mTeam = System::BATTLE_TEAM_NONE;
    }
    for (s32 i = 0; i < 4; i++) {
        if (self->mExternControls[i]->isSelected()) {
            self->onExternalButtonSelect(*self->mExternControls[i], 0);
        }
    }
}

// SinglePlayer_afterControlUpdate
void SinglePlayer_afterControlUpdate() {
}

// onButtonClick__Q32UI5Pages12SinglePlayerFRQ22UI10PushButtonUl
void onButtonClick__Q32UI5Pages12SinglePlayerFRQ22UI10PushButtonUl(UI::Pages::SinglePlayer* self, UI::PushButton* btn) {
    UI::SectionMgr::sInstance->mSectionParams->mKartsDisplayType = 2;
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
        static_cast<System::RaceConfig::Settings::ModeFlags>(
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
            ~System::RaceConfig::Settings::MODE_FLAG_TEAMS);
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
        static_cast<System::RaceConfig::Settings::ModeFlags>(
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
            ~System::RaceConfig::Settings::MODE_FLAG_MIRROR);
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags =
        static_cast<System::RaceConfig::Settings::ModeFlags>(
            System::RaceConfig::spInstance->mMenuScenario.mSettings.mModeFlags &
            ~System::RaceConfig::Settings::MODE_FLAG_TEAMS);
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mItemMode = 0;
    System::RaceConfig::Settings::GameMode gameModes[5] = {
        System::RaceConfig::Settings::GAMEMODE_GRAND_PRIX,
        System::RaceConfig::Settings::GAMEMODE_TIME_TRIAL,
        System::RaceConfig::Settings::GAMEMODE_VS_RACE,
        System::RaceConfig::Settings::GAMEMODE_BATTLE,
        System::RaceConfig::Settings::GAMEMODE_MISSION_TOURNAMENT,
    };
    System::RaceConfig::Settings::CameraMode camModes[5] = {
        System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO,
        System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_NO_INTRO,
        System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO,
        System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_INTRO,
        System::RaceConfig::Settings::CAMERA_MODE_GAMEPLAY_NO_INTRO,
    };
    u8 playerCounts[5] = { 12, 1, 12, 12, 1 };
    UI::PageId nextPages[5] = {
        UI::PAGE_GP_CLASS_SELECT,
        UI::PAGE_CHARACTER_SELECT,
        UI::PAGE_VS_MODE_SELECT,
        UI::PAGE_BATTLE_MODE_SELECT,
        UI::PAGE_MISSION_LEVEL_SELECT_UNUSED,
    };
    s32 btnId = btn->mButtonId;
    if (UI::SectionMgr::sInstance->mRksysRequester->isDisabled() && btnId == 1) {
        UI::Pages::MessageBoxTransparent* p = UI::dynamicCast<UI::Pages::MessageBoxTransparent>(
            UI::SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_MESSAGE_BOX_TRANSPARENT]);
        p->reset();
        p->setMessageWindowText(0x816, nullptr);
        self->addPageLayer(UI::PAGE_MESSAGE_BOX_TRANSPARENT, 0);
        btn->setClickSoundId(0);
        return;
    }
    switch (btnId) {
    case -100: {
        self->forceChangeSectionById(UI::SECTION_MAIN_MENU_FROM_MENU, *btn);
        Audio::SinglePlayer* obj = Audio::SinglePlayer::sInstance;
        obj->prepareSound(UI::Section::getSoundId(UI::SECTION_MAIN_MENU_FROM_MENU), false);
        return;
    }
    case 1:
    case 3: {
        System::RaceConfig* rc = System::RaceConfig::spInstance;
        s32 cc = 0;
        if (btnId == 1) cc = 2;
        rc->mMenuScenario.mSettings.mEngineClass = cc;
        break;
    }
    }
    for (u8 i = 0; i < playerCounts[btnId]; i++) {
        System::RaceConfig::Player& player = System::RaceConfig::spInstance->mMenuScenario.playerAt(i);
        player.mPlayerType =
            (i == 0) ? System::RaceConfig::Player::TYPE_REAL_LOCAL : System::RaceConfig::Player::TYPE_CPU;
    }
    for (u8 i = playerCounts[btnId]; i < 12; i++) {
        System::RaceConfig::spInstance->mMenuScenario.playerAt(i).mPlayerType =
            System::RaceConfig::Player::TYPE_NONE;
    }
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mGameMode = gameModes[btnId];
    System::RaceConfig::spInstance->mMenuScenario.mSettings.mCameraMode = camModes[btnId];
    self->loadNextPageById(nextPages[btnId], *btn);
}

// SinglePlayer_onExternalButtonSelect
void SinglePlayer_onExternalButtonSelect(UI::Pages::SinglePlayer* self, UI::PushButton* btn) {
    s32 btnId = btn->mButtonId;
    if (btnId == -100) {
        self->mBottomText->setMessage(0, nullptr);
        return;
    }
    self->mBottomText->setMessage(sMsgIds[btnId], nullptr);
    for (s32 i = 0; i < 4; i++) {
        s32 id = btn->mButtonId;
        self->mExternControls[i]->cropMovie("black_base",
            0.125f * (f32)i + 0.5f * (f32)(id % 2),
            0.125f * (f32)(i + 1) + 0.5f * (f32)(id % 2),
            0.5f * (f32)(id / 2),
            0.5f * (0.25f + (f32)(id / 2)));
        id = btn->mButtonId;
        self->mExternControls[i]->cropMovie("black_base_00",
            0.125f * (f32)i + 0.5f * (f32)(id % 2),
            0.125f * (f32)(i + 1) + 0.5f * (f32)(id % 2),
            0.5f * (0.25f + (f32)(id / 2)),
            0.5f * (0.5f + (f32)(id / 2)));
        id = btn->mButtonId;
        self->mExternControls[i]->cropMovie("black_base_01",
            0.125f * (f32)i + 0.5f * (f32)(id % 2),
            0.125f * (f32)(i + 1) + 0.5f * (f32)(id % 2),
            0.5f * (0.5f + (f32)(id / 2)),
            0.5f * (0.75f + (f32)(id / 2)));
        id = btn->mButtonId;
        self->mExternControls[i]->cropMovie("black_base_02",
            0.125f * (f32)i + 0.5f * (f32)(id % 2),
            0.125f * (f32)(i + 1) + 0.5f * (f32)(id % 2),
            0.5f * (0.75f + (f32)(id / 2)),
            0.5f * (1.0f + (f32)(id / 2)));
    }
    UI::Pages::BackModel* p178 = UI::dynamicCast<UI::Pages::BackModel>(
        UI::SectionMgr::sInstance->mCurSection->mPages[UI::PAGE_BACKMODEL]);
    switch (btn->mButtonId) {
    case 0:
        p178->mBackgroundModel.requestModel(UI::BACKMODEL_TROPHY);
        break;
    case 1:
        p178->mBackgroundModel.requestModel(UI::BACKMODEL_STOPWATCH);
        break;
    case 2:
        p178->mBackgroundModel.requestModel(UI::BACKMODEL_FLAG);
        break;
    case 3:
        p178->mBackgroundModel.requestModel(UI::BACKMODEL_BALLOON);
        break;
    }
}

// onButtonDeselect__Q32UI5Pages12SinglePlayerFRQ22UI10PushButtonUl
void onButtonDeselect__Q32UI5Pages12SinglePlayerFRQ22UI10PushButtonUl() {
}

// onBackPress__Q32UI5Pages12SinglePlayerFUl
void onBackPress__Q32UI5Pages12SinglePlayerFUl(UI::Pages::SinglePlayer* self) {
    self->forceChangeSectionWithDelayById(UI::SECTION_MAIN_MENU_FROM_MENU, 0.0f);
    Audio::SinglePlayer* obj = Audio::SinglePlayer::sInstance;
    u32 tmp = UI::Section::getSoundId(UI::SECTION_MAIN_MENU_FROM_MENU);
    obj->prepareSound(tmp, false);
}

// SinglePlayer_onDeactivate
void SinglePlayer_onDeactivate(UI::Pages::SinglePlayer* self) {
    Menu_unloadMovies(self);
}

// SinglePlayer_getPlayerBitfield
u32 SinglePlayer_getPlayerBitfield(UI::Pages::SinglePlayer* self) {
    return self->mPlayerBitfield;
}

// SinglePlayer_getActivePlayerBitfield
u32 SinglePlayer_getActivePlayerBitfield(UI::Pages::SinglePlayer* self) {
    return self->mActivePlayerBitfield;
}

// SinglePlayer_setButtonHandlers
void SinglePlayer_setButtonHandlers(UI::Pages::SinglePlayer* self, UI::PushButton* button) {
    button->setOnClickHandler(self->mOnButtonClickHandler, false);
    button->setOnSelectHandler(self->mOnButtonSelectHandler);
    button->setOnDeselectHandler(self->mOnButtonDeselectHandler);
}

// SinglePlayer_destroy_8084FBFC
UI::Pages::SinglePlayer* SinglePlayer_destroy_8084FBFC(UI::Pages::SinglePlayer* self, s32 dt) {
    if (self != nullptr) {
        __dt__Q22UI26ControlsManipulatorManagerFv(&self->mControlsManipulatorManager, -1);
        if (self != nullptr) {
            UI::PushButton* pb = &self->mBackButton;
            if (pb != nullptr) {
                __dt__Q22UI10PushButtonFv(pb, 0);
            }
            __dt__Q22UI4PageFv(self, 0);
        }
        if (dt > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// SinglePlayer_GetRuntimeTypeInfo
const nw4r::ut::detail::RuntimeTypeInfo* SinglePlayer_GetRuntimeTypeInfo() {
    return &UI::Pages::SinglePlayer::typeInfo;
}

void* __vt__Q32UI5Pages12SinglePlayer[] = {
    0, 0, (void*)SinglePlayer_destroy_8084FBFC, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)SingleMenuPage_onInit, (void*)onDispose__Q22UI4PageFv,
    (void*)SingleMenuPage_onActivate, (void*)SinglePlayer_onDeactivate, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)SinglePlayer_afterControlUpdate,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)SinglePlayer_GetRuntimeTypeInfo, (void*)SinglePlayer_onExternalButtonSelect, (void*)SinglePlayer_getActivePlayerBitfield, (void*)SinglePlayer_getPlayerBitfield,
    (void*)SinglePlayer_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)SinglePlayer_createExternalControl, (void*)SinglePlayer_createControl, (void*)SinglePlayer_setButtonHandlers,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};

}
