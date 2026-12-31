#include <rk_types.h>
#include <ui/page/Menu/Mission.hpp>
#include <ui/section/SectionMgr.hpp>

extern "C" {
s32 IsOnlineSection(UI::SectionId);
void Menu_unloadMovies(UI::Pages::Menu*);
void __destroy_arr(void*, void (*)(void*, int), u32, u32);
void __dt__Q22UI15LayoutUIControlFv(void*, int);
void __dt__Q22UI13MRStageButtonFv(void*, int);
void __dt__Q22UI29CtrlMenuMRStageSelectLevelSubFv(void*, int);
void __dt__Q22UI26ControlsManipulatorManagerFv(void*, int);
void __dt__Q22UI10PushButtonFv(void*, int);
void __dt__Q22UI4PageFv(void*, int);
}

using namespace UI;
using namespace UI::Pages;

static inline Page* getSectionPage(PageId id) {
    return SectionMgr::sInstance->mCurSection->mPages[id];
}

template <int N>
static inline Page* castByTypeT(Page* p, const nw4r::ut::detail::RuntimeTypeInfo* type) {
    if (p == 0) return 0;
    const nw4r::ut::detail::RuntimeTypeInfo* t = type;
    if (p && p->GetRuntimeTypeInfo()->IsDerivedFrom(t)) return p;
    return 0;
}

extern "C" {
extern const nw4r::ut::detail::RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu;
nw4r::ut::detail::RuntimeTypeInfo typeInfo__Q32UI5Pages16MissionSelectSub(&typeInfo__Q32UI5Pages4Menu);

/* getPageById__Q32UI5Pages16MissionSelectSubFQ22UI6PageId */
MissionSelectSub* getPageById__Q32UI5Pages16MissionSelectSubFQ22UI6PageId(PageId id) {
    Page* p = castByTypeT<0>(getSectionPage(id), &typeInfo__Q32UI5Pages4Menu);
    return (MissionSelectSub*)castByTypeT<1>(p, &typeInfo__Q32UI5Pages16MissionSelectSub);
}

/* fn_1_334014 */
void fn_1_334014(MissionSelectSub* self) {
    self->mHasBackButton = true;
    self->_2b10[0] = 0;
    self->Menu::onInit();
}

/* fn_1_334028 */
UIControl* fn_1_334028() {
    return 0;
}

/* fn_1_334030 */
UIControl* fn_1_334030(MissionSelectSub* self, s32 which) {
    if (which == 0) {
        self->addControl((s32)self->mControlCount++, &self->mLevelSelect, 0);
        self->mLevelSelect.load();
        return &self->mLevelSelect;
    } else if (which == 1) {
        self->addControl((s32)self->mControlCount++, &self->mStageSelect, 0);
        self->mStageSelect.load(1, false);
        return &self->mStageSelect;
    }
    return 0;
}

/* Menu_onActivate */
void Menu_onActivate(MissionSelectSub* self) {
    self->Menu::onActivate();
}

/* fn_1_3340C8 */
void fn_1_3340C8(MissionSelectSub* self) {
    if (self->mPrevPageId == PAGE_MISSION_LEVEL_SELECT_UNUSED && self->mAnimDirection == ANIM_NEXT) {
        self->endState();
    }
}

/* fn_1_3340E8 */
void fn_1_3340E8() {
}

/* updateBottomText__Q32UI5Pages16MissionSelectSubFRQ22UI26CtrlMenuMRStageSelectStageRQ22UI10PushButtonUl */
void updateBottomText__Q32UI5Pages16MissionSelectSubFRQ22UI26CtrlMenuMRStageSelectStageRQ22UI10PushButtonUl() {
}

/* loadNextPage__Q32UI5Pages16MissionSelectSubFRQ22UI26CtrlMenuMRStageSelectStageRQ22UI10PushButtonUl */
void loadNextPage__Q32UI5Pages16MissionSelectSubFRQ22UI26CtrlMenuMRStageSelectStageRQ22UI10PushButtonUl(
    MissionSelectSub* self, CtrlMenuMRStageSelectStage*, PushButton& button) {
    s32 v = button.mButtonId;
    MissionInformationPrompt* page = MissionInformationPrompt::getPageById(PAGE_MISSION_INFORMATION_PROMPT);
    page->mMissionId = v;
    self->loadNextPageById(PAGE_MISSION_INFORMATION_PROMPT, button);
}

/* onButtonClick__Q32UI5Pages16MissionSelectSubFRQ22UI10PushButtonUl */
void onButtonClick__Q32UI5Pages16MissionSelectSubFRQ22UI10PushButtonUl(MissionSelectSub* self, PushButton& button) {
    if (button.mButtonId != -100) return;
    f32 v = 300.0f;
    for (int i = 0; i < 8; i++) {
        self->mLevelSelect.mLevelIcons[i].mIsLeaving = true;
        self->mLevelSelect.mLevelIcons[i].mSelectFrame = v;
    }
}

/* fn_1_3341A8 */
void fn_1_3341A8() {
}

/* onButtonDeselect__Q32UI5Pages16MissionSelectSubFRQ22UI10PushButtonUl */
void onButtonDeselect__Q32UI5Pages16MissionSelectSubFRQ22UI10PushButtonUl() {
}

/* onBackPress__Q32UI5Pages16MissionSelectSubFUl */
void onBackPress__Q32UI5Pages16MissionSelectSubFUl(MissionSelectSub* self) {
    f32 v = 300.0f;
    for (int i = 0; i < 8; i++) {
        self->mLevelSelect.mLevelIcons[i].mIsLeaving = true;
        self->mLevelSelect.mLevelIcons[i].mSelectFrame = v;
    }
}

/* fn_1_334200 */
void fn_1_334200(MissionSelectSub* self) {
    if (self->getNextPage() == PAGE_MISSION_LEVEL_SELECT_UNUSED && self->mAnimDirection == ANIM_BACK) {
        self->endExitState();
    }
}

/* fn_1_334254 */
void fn_1_334254(MissionSelectSub* self) {
    if (IsOnlineSection(SectionMgr::sInstance->mCurSection->getSectionId()) == 0) {
        Menu_unloadMovies(self);
    }
}

// 0x80844654 (0x8B)
u32 fn_1_3342A0(MissionSelectSub* self) {
    return self->mPlayerBitfield;
}

// 0x8084465c (0x8B)
u32 fn_1_3342A8(MissionSelectSub* self) {
    return self->mActivePlayerBitfield;
}

// 0x80844664 (0x5CB)
void fn_1_3342B0(MissionSelectSub* self, PushButton& button) {
    button.setOnClickHandler(self->mOnButtonClickHandler, false);
    button.setOnSelectHandler(self->mOnButtonSelectHandler);
    button.setOnDeselectHandler(self->mOnButtonDeselectHandler);
}

// 0x808446c0 (0xECB)
MissionSelectSub* fn_1_33430C(MissionSelectSub* self, s32 flags) {
    if (self != 0) {
        CtrlMenuMRStageSelectStage* c1 = &self->mStageSelect;
        if (c1 != 0) {
            __dt__Q22UI15LayoutUIControlFv(&c1->_14d4, -1);
            __destroy_arr(c1->mStageButtons, __dt__Q22UI13MRStageButtonFv, sizeof(MRStageButton), 8);
            __dt__Q22UI15LayoutUIControlFv(c1, 0);
        }
        CtrlMenuMRStageSelectLevel* c0 = &self->mLevelSelect;
        if (c0 != 0) {
            __destroy_arr(c0->mLevelIcons, __dt__Q22UI29CtrlMenuMRStageSelectLevelSubFv, sizeof(CtrlMenuMRStageSelectLevelSub), 8);
            __dt__Q22UI15LayoutUIControlFv(c0, 0);
        }
        __dt__Q22UI26ControlsManipulatorManagerFv(&self->mControlsManipulatorManager, -1);
        if (self != 0) {
            CtrlMenuBackButton* pb = &self->mBackButton;
            if (pb != 0) {
                __dt__Q22UI10PushButtonFv(pb, 0);
            }
            __dt__Q22UI4PageFv(self, 0);
        }
        if (flags > 0) {
            ::operator delete(self);
        }
    }
    return self;
}

// 0x808447ac (0xCB)
const nw4r::ut::detail::RuntimeTypeInfo* fn_1_3343F8() {
    return &typeInfo__Q32UI5Pages16MissionSelectSub;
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
void getManipulatorManager__Q32UI5Pages16MissionSelectSubFv();
void selectExternObject__Q32UI5Pages4MenuFUl();
void selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton();
void onStartPress__Q32UI5Pages4MenuFUl();
void onControlsInitialized__Q32UI5Pages4MenuFv();
void getTextInfo__Q32UI5Pages4MenuFv();
void onMoviesActivate__Q32UI5Pages4MenuFUl();

void* __vt__Q32UI5Pages16MissionSelectSub[] = {
    0, 0, (void*)fn_1_33430C, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)fn_1_334014, (void*)onDispose__Q22UI4PageFv,
    (void*)Menu_onActivate, (void*)fn_1_334254, (void*)fn_1_3340C8, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)fn_1_334200, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)fn_1_3340E8,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)fn_1_3343F8, (void*)fn_1_3341A8, (void*)fn_1_3342A8, (void*)fn_1_3342A0,
    (void*)getManipulatorManager__Q32UI5Pages16MissionSelectSubFv, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)fn_1_334028, (void*)fn_1_334030, (void*)fn_1_3342B0,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl,
};
}
