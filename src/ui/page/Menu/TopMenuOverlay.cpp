#include <rk_types.h>
#include <ui/ctrl/UIControl.hpp>
#include <ui/layout/ControlLoader.hpp>
#include <ui/page/Menu/Menu.hpp>
#include <ui/section/SectionMgr.hpp>

using namespace UI;
using namespace UI::Pages;

struct TopMenuOverlayPage : public Menu {
    u8 pad430[4];
    ManipulatorManager mManipulatorManager; // 0x434
};

extern "C" {
extern const nw4r::ut::detail::RuntimeTypeInfo typeInfo__Q32UI5Pages4Menu;
nw4r::ut::detail::RuntimeTypeInfo typeInfo__Q32UI5Pages14TopMenuOverlay(&typeInfo__Q32UI5Pages4Menu);

void __dt__Q22UI18ManipulatorManagerFv(void*, s32);
void __dt__Q22UI10PushButtonFv(void*, s32);
void __dt__Q22UI4PageFv(void*, s32);
}

template <const nw4r::ut::detail::RuntimeTypeInfo* Type>
static inline Page* derivedCast(Page* object) {
    const nw4r::ut::detail::RuntimeTypeInfo* type = Type;
    if (object && object->GetRuntimeTypeInfo()->IsDerivedFrom(type)) {
        return object;
    }
    return 0;
}

template <const nw4r::ut::detail::RuntimeTypeInfo* Type>
static inline Page* dynamicCast(Page* object) {
    if (object == 0) {
        return 0;
    }
    return derivedCast<Type>(object);
}

extern "C" {

// TopMenuOverlayPage_getPageById
Page* TopMenuOverlayPage_getPageById(PageId pageId) {
    Page* p = dynamicCast<&typeInfo__Q32UI5Pages4Menu>(SectionMgr::sInstance->mCurSection->mPages[pageId]);
    return dynamicCast<&typeInfo__Q32UI5Pages14TopMenuOverlay>(p);
}

// TopMenuOverlayPage_createControl
LayoutUIControl* TopMenuOverlayPage_createControl(TopMenuOverlayPage* self, s32 id) {
    self->setTransitionSound(0, 0);
    switch (id) {
    case 0: {
        LayoutUIControl* ctrl = new LayoutUIControl();
        self->addControl(id, ctrl, 0);
        ControlLoader loader(ctrl);
        switch (SectionMgr::sInstance->mCurSection->getSectionId()) {
        case 0x93:
            loader.load("control", "Course_MenuObiTop", "MenuObiTop", 0);
            break;
        case 0x90:
            loader.load("control", "Driver_MenuObiTop", "MenuObiTop", 0);
            break;
        case 0x92:
            loader.load("control", "Mii_MenuObiTop", "MenuObiTop", 0);
            break;
        case 0x91:
            loader.load("control", "Vehicle_MenuObiTop", "MenuObiTop", 0);
            break;
        default:
            switch (self->mPageId) {
            case 0x5e:
                loader.load("bg", "MenuObiTop", "MenuObiTop", 0);
                break;
            case 0xab:
                loader.load("ranking", "RankingObiTop", "RankingObiTop", 0);
                break;
            case 0xcc:
                loader.load("bg", "MenuObiTopOption", "MenuObiTopOption", 0);
                break;
            case 0xbb:
                loader.load("bg", "EventObiTop", "MenuObiTop", 0);
                break;
            }
            break;
        }
        ctrl->mDrawPriority = 100.0f;
        return ctrl;
    }
    case 1: {
        LayoutUIControl* ctrl = new LayoutUIControl();
        self->addControl(id, ctrl, 0);
        ControlLoader loader(ctrl);
        switch (SectionMgr::sInstance->mCurSection->getSectionId()) {
        case 0x93:
            loader.load("control", "Course_MenuObiBottom", "MenuObiBottom", 0);
            break;
        case 0x90:
            loader.load("control", "Driver_MenuObiBottom", "MenuObiBottom", 0);
            break;
        case 0x92:
            loader.load("control", "Mii_MenuObiBottom", "MenuObiBottom", 0);
            break;
        case 0x91:
            loader.load("control", "Vehicle_MenuObiBottom", "MenuObiBottom", 0);
            break;
        default:
            switch (self->mPageId) {
            case 0x5e:
            case 0xcc:
                loader.load("bg", "MenuObiBottom", "MenuObiBottom", 0);
                break;
            case 0xab:
                loader.load("ranking", "RankingObiBottom", "RankingObiBottom", 0);
                break;
            case 0xbb:
                loader.load("bg", "EventObiBottom", "MenuObiBottom", 0);
                break;
            }
            break;
        }
        ctrl->mDrawPriority = 100.0f;
        return ctrl;
    }
    }
    return 0;
}

// TopMenuOverlayPage_vf_0x98
u32 TopMenuOverlayPage_vf_0x98() {
    return 0;
}

// TopMenuOverlayPage_getPlayerBitfield
u32 TopMenuOverlayPage_getPlayerBitfield() {
    return 0;
}

// TopMenuOverlayPage_getActivePlayerBitfield
u32 TopMenuOverlayPage_getActivePlayerBitfield() {
    return 0x10;
}

// TopMenuOverlayPage_getManipulatorManager
ManipulatorManager* TopMenuOverlayPage_getManipulatorManager(TopMenuOverlayPage* self) {
    return &self->mManipulatorManager;
}

// 0x8084ed6c (0x80B) | Pages::TopMenuOverlay::__dt
TopMenuOverlayPage* TopMenuOverlayPage_destroy(TopMenuOverlayPage* self, s32 flag) {
    if (self != 0) {
        __dt__Q22UI18ManipulatorManagerFv(&self->mManipulatorManager, -1);
        if (self != 0) {
            CtrlMenuBackButton* back = &self->mBackButton;
            if (back != 0)
                __dt__Q22UI10PushButtonFv(back, 0);
            __dt__Q22UI4PageFv(self, 0);
        }
        if (flag > 0)
            ::operator delete(self);
    }
    return self;
}

// 0x8084edec (0xCB) | Pages::TopMenuOverlay::GetRuntimeTypeInfo
const nw4r::ut::detail::RuntimeTypeInfo* TopMenuOverlayPage_GetRuntimeTypeInfo() {
    return &typeInfo__Q32UI5Pages14TopMenuOverlay;
}

}

extern "C" {
void getTypeName__Q22UI4PageCFv(); void getNextPage__Q32UI5Pages4MenuCFv(); void isHomeMenuWorking__Q22UI4PageCFv();
void isDVDEnabled__Q22UI4PageFv(); void changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf(); void changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf(); void addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl();
void onInit__Q32UI5Pages4MenuFv(); void onDispose__Q22UI4PageFv(); void onActivate__Q32UI5Pages4MenuFv(); void onDeactivate__Q22UI4PageFv();
void beforeEntranceAnimations__Q32UI5Pages4MenuFv(); void afterEntranceAnimations__Q22UI4PageFv(); void beforeExitAnimations__Q32UI5Pages4MenuFv(); void afterExitAnimations__Q22UI4PageFv();
void beforeControlUpdate__Q22UI4PageFv(); void afterControlUpdate__Q22UI4PageFv(); void onUpdate__Q22UI4PageFv(); void onResume__Q32UI5Pages4MenuFv();
void onSectionChange__Q22UI4PageFv(); void vf5C__Q22UI4PageFv(); void onExternalButtonSelect__Q32UI5Pages4MenuFRQ22UI10PushButtonUl();
void selectExternObject__Q32UI5Pages4MenuFUl();
void selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton(); void onStartPress__Q32UI5Pages4MenuFUl(); void onControlsInitialized__Q32UI5Pages4MenuFv(); void createExternalControl__Q32UI5Pages4MenuFUl();
void setButtonHandlers__Q32UI5Pages4MenuFRQ22UI10PushButton(); void getTextInfo__Q32UI5Pages4MenuFv(); void onMoviesActivate__Q32UI5Pages4MenuFUl();
void* __vt__Q32UI5Pages14TopMenuOverlay[] = {
    0, 0, (void*)TopMenuOverlayPage_destroy, (void*)getTypeName__Q22UI4PageCFv,
    (void*)getNextPage__Q32UI5Pages4MenuCFv, (void*)isHomeMenuWorking__Q22UI4PageCFv, (void*)isDVDEnabled__Q22UI4PageFv, (void*)changeSectionBySceneChange__Q22UI4PageFQ22UI9SectionIdlf,
    (void*)changeSectionByReinit__Q22UI4PageFQ22UI9SectionIdlf, (void*)addPageLayer__Q32UI5Pages4MenuFQ22UI6PageIdUl, (void*)onInit__Q32UI5Pages4MenuFv, (void*)onDispose__Q22UI4PageFv,
    (void*)onActivate__Q32UI5Pages4MenuFv, (void*)onDeactivate__Q22UI4PageFv, (void*)beforeEntranceAnimations__Q32UI5Pages4MenuFv, (void*)afterEntranceAnimations__Q22UI4PageFv,
    (void*)beforeExitAnimations__Q32UI5Pages4MenuFv, (void*)afterExitAnimations__Q22UI4PageFv, (void*)beforeControlUpdate__Q22UI4PageFv, (void*)afterControlUpdate__Q22UI4PageFv,
    (void*)onUpdate__Q22UI4PageFv, (void*)onResume__Q32UI5Pages4MenuFv, (void*)onSectionChange__Q22UI4PageFv, (void*)vf5C__Q22UI4PageFv,
    (void*)TopMenuOverlayPage_GetRuntimeTypeInfo, (void*)onExternalButtonSelect__Q32UI5Pages4MenuFRQ22UI10PushButtonUl, (void*)TopMenuOverlayPage_getActivePlayerBitfield, (void*)TopMenuOverlayPage_getPlayerBitfield,
    (void*)TopMenuOverlayPage_getManipulatorManager, (void*)selectExternObject__Q32UI5Pages4MenuFUl, (void*)selectButton__Q32UI5Pages4MenuFRQ22UI10PushButton, (void*)onStartPress__Q32UI5Pages4MenuFUl,
    (void*)onControlsInitialized__Q32UI5Pages4MenuFv, (void*)createExternalControl__Q32UI5Pages4MenuFUl, (void*)TopMenuOverlayPage_createControl, (void*)setButtonHandlers__Q32UI5Pages4MenuFRQ22UI10PushButton,
    (void*)getTextInfo__Q32UI5Pages4MenuFv, (void*)onMoviesActivate__Q32UI5Pages4MenuFUl, (void*)TopMenuOverlayPage_vf_0x98, 0,
};
}
