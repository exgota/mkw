#include <rk_types.h>
#include <ui/page/Menu/Mission.hpp>
#include <ui/section/SectionMgr.hpp>

extern "C" {
s32 IsOnlineSection(UI::SectionId section);
void Menu_unloadMovies(UI::Pages::Menu*);
void __destroy_arr(void*, void (*)(void*, s32), u32, u32);
void __dt__Q22UI15LayoutUIControlFv(void*, s32);
void __dt__Q22UI4PageFv(void*, s32);
void __dt__Q22UI10PushButtonFv(void*, s32);
void __dt__Q22UI26ControlsManipulatorManagerFv(void*, s32);
}

using namespace UI;
using namespace UI::Pages;

template <class To, const nw4r::ut::detail::RuntimeTypeInfo* Type, class From>
static inline To* dynamicCast(From* object) {
    if (object == 0) {
        return 0;
    }
    const nw4r::ut::detail::RuntimeTypeInfo* type = Type;
    if (object && object->GetRuntimeTypeInfo()->IsDerivedFrom(type)) {
        return (To*)object;
    }
    return 0;
}

static inline Page* getSectionPage(PageId id) {
    return SectionMgr::sInstance->mCurSection->mPages[id];
}

extern "C" {
extern const nw4r::ut::detail::RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu;
nw4r::ut::detail::RuntimeTypeInfo typeInfo__Q32UI5Pages18MissionLevelSelect(&typeInfo__Q32UI5Pages4Menu);

MissionLevelSelect* getPageById__Q32UI5Pages18MissionLevelSelectFQ22UI6PageId(PageId id) {
    Page* page = dynamicCast<Page, &typeInfo__Q32UI5Pages4Menu>(getSectionPage(id));
    return dynamicCast<MissionLevelSelect, &typeInfo__Q32UI5Pages18MissionLevelSelect>(page);
}

void fn_1_333510(MissionLevelSelect* self) {
    self->mHasBackButton = true;
    self->Menu::onInit();
    SectionMgr::sInstance->mCurSection->createMoviePlayer();
}

PushButton* fn_1_333548() {
    return 0;
}

UIControl* fn_1_333550(MissionLevelSelect* self, s32 index) {
    if (index == 0) {
        self->addControl((s32)self->mControlCount++, &self->mLevelSelect, 0);
        self->mLevelSelect.load(1, false);
        return &self->mLevelSelect;
    } else if (index == 1) {
        self->addControl((s32)self->mControlCount++, &self->mStageList, 0);
        self->mStageList.load();
        return &self->mStageList;
    }
    return 0;
}

void fn_1_3335E4(MissionLevelSelect* self) {
    self->Menu::onActivate();
    self->mLevelSelect.init();
    self->mPrevPageId = PAGE_SINGLE_PLAYER_MENU;
}

void fn_1_33362C() {
}

void updateStageList__Q32UI5Pages18MissionLevelSelectFRQ22UI26CtrlMenuMRLevelSelectLevelRQ22UI10PushButtonUl(
    MissionLevelSelect* self, CtrlMenuMRLevelSelectLevel& levels) {
    self->mStageList.updateStageList(levels.mCurrentLevelId);
}

void loadNextPage__Q32UI5Pages18MissionLevelSelectFRQ22UI26CtrlMenuMRLevelSelectLevelRQ22UI10PushButtonUl(
    MissionLevelSelect* self, CtrlMenuMRLevelSelectLevel& levels, PushButton& button) {
    s32 level = levels.mCurrentLevelId;
    MissionInformationPrompt::getPageById(PAGE_MISSION_INFORMATION_PROMPT)->mLevelId = level;
    self->loadNextPageById(PAGE_MISSION_SELECT_SUB, button);
}

void onButtonClick__Q32UI5Pages18MissionLevelSelectFRQ22UI10PushButtonUl(MissionLevelSelect* self, PushButton& button) {
    if (button.mButtonId != -100) {
        return;
    }
    self->loadPrevPage(button);
}

void fn_1_3336AC() {
}

void onButtonDeselect__Q32UI5Pages18MissionLevelSelectFRQ22UI10PushButtonUl() {
}

void onBackPress__Q32UI5Pages18MissionLevelSelectFUl(MissionLevelSelect* self) {
    self->loadPrevPageWithDelay(0.0f);
}

void fn_1_3336C0(MissionLevelSelect* self) {
    if (IsOnlineSection(SectionMgr::sInstance->mCurSection->getSectionId()) == 0) {
        Menu_unloadMovies(self);
    }
}

void fn_1_33370C(MissionLevelSelect* self) {
    if (self->getNextPage() == PAGE_MISSION_SELECT_SUB && self->mAnimDirection == ANIM_BACK) {
        self->endState();
    }
}

void fn_1_333760(MissionLevelSelect* self) {
    if (self->getNextPage() == PAGE_MISSION_SELECT_SUB && self->mAnimDirection == ANIM_NEXT) {
        self->endExitState();
    }
}

s32 fn_1_3337B4(MissionLevelSelect* self) {
    return (s32)self->mPlayerBitfield;
}

s32 fn_1_3337BC(MissionLevelSelect* self) {
    return (s32)self->mActivePlayerBitfield;
}

void fn_1_3337C4(MissionLevelSelect* self, PushButton& button) {
    button.setOnClickHandler(self->mOnButtonClickHandler, false);
    button.setOnSelectHandler(self->mOnButtonSelectHandler);
    button.setOnDeselectHandler(self->mOnButtonDeselectHandler);
}

ControlsManipulatorManager* fn_1_333820(MissionLevelSelect* self) {
    return &self->mControlsManipulatorManager;
}

MissionLevelSelect* fn_1_333828(MissionLevelSelect* self, s32 type) {
    if (self != 0) {
        CtrlMenuMRLevelSelectStage* missions = &self->mStageList;
        if (missions != 0) {
            __destroy_arr(missions->mStageNames, __dt__Q22UI15LayoutUIControlFv, sizeof(LayoutUIControl), 8);
            __dt__Q22UI15LayoutUIControlFv(missions, 0);
        }
        CtrlMenuMRLevelSelectLevel* levels = &self->mLevelSelect;
        if (levels != 0) {
            CtrlMenuMovieLayout* extra = &levels->mMovieLayout;
            if (extra != 0) {
                __dt__Q22UI15LayoutUIControlFv((u8*)extra + 0x18, 0);
            }
            __destroy_arr(levels->mLevelButtons, __dt__Q22UI10PushButtonFv, sizeof(PushButton), 8);
            __dt__Q22UI15LayoutUIControlFv(levels, 0);
        }
        __dt__Q22UI26ControlsManipulatorManagerFv(&self->mControlsManipulatorManager, -1);
        if (self != 0) {
            CtrlMenuBackButton* backButton = &self->mBackButton;
            if (backButton != 0) {
                __dt__Q22UI10PushButtonFv(backButton, 0);
            }
            __dt__Q22UI4PageFv(self, 0);
        }
        if (type > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

const nw4r::ut::detail::RuntimeTypeInfo* fn_1_33391C() {
    return &typeInfo__Q32UI5Pages18MissionLevelSelect;
}

void getTypeName__Q22UI4PageCFv();
void getNextPage__Q32UI5Pages4MenuCFv();
void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv();
void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf();
void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf();
void addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl();
void onDispose__Q22UI4PageFv();
void afterEntranceAnimations__Q22UI4PageFv();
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

void* __vt__Q32UI5Pages18MissionLevelSelect[] = {
    0, 0, (void*)fn_1_333828, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)fn_1_333510, (void*)onDispose__Q22UI4PageFv,
    (void*)fn_1_3335E4, (void*)fn_1_3336C0, (void*)fn_1_33370C, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)fn_1_333760, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)fn_1_33362C,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)fn_1_33391C, (void*)fn_1_3336AC, (void*)fn_1_3337BC, (void*)fn_1_3337B4,
    (void*)fn_1_333820, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)fn_1_333548, (void*)fn_1_333550, (void*)fn_1_3337C4,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
